#!/bin/bash
# CoreMark: six-way comparison on an aarch64 Linux box.
#   [1] AArchX        x86_64 Mach-O guest through libocerz.so  (this project)
#   [2] qemu-x86_64   x86_64 Linux ELF under qemu-user
#   [3] native        same sources built for aarch64 (gcc)
#   [4] box64         x86_64 Linux ELF under box64
#   [5] FEX           x86_64 Linux ELF under FEX (FEX-static single binary)
#   [6] cross86       x86_64 Linux ELF under cross86's loader-linux (Rust)
#
# usage: bench6.sh <iterations> <path/to/libocerz.so>
#   BOX64=/path/to/box64       (skip [4] when unset)
#   FEX=/path/to/FEX           (skip [5] when unset)
#   CROSS86=/path/to/loader-linux (skip [6] when unset)
# [1]-[3] are built and run by bench_local.sh; [4]-[6] run the same
# freestanding x86_64 ELF that [2] runs, so all six execute the same CoreMark
# source with the same ITERATIONS and the same seed (0x0 0x0 0x66).
set -e
IT=${1:-1000}
LIB=${2:?usage: bench6.sh <iterations> <libocerz.so>}
HERE=$(cd "$(dirname "$0")" && pwd)
export OUT=${OUT:-$PWD/bench-out}
mkdir -p "$OUT"

sh "$HERE/bench_local.sh" "$IT" "$LIB"
ELF=$OUT/x86_elf/coremark_glibc_x86   # glibc-linked: what box64/FEX/cross86 wrap
[ -x "$ELF" ] || ELF=$OUT/qemu/coremark_x86

show() { grep -E "CoreMark Size|Total time|Iterations/Sec|crcstate" || true; }

if [ -n "${BOX64:-}" ] && [ -x "$BOX64" ]; then
  echo "=== [4] box64: $("$BOX64" --version 2>&1 | head -1) ==="
  timeout 600 env BOX64_DYNAREC=1 "$BOX64" "$ELF" 2>/dev/null | show || echo "box64: FAILED/TIMEOUT"
else
  echo "=== [4] box64: SKIPPED (BOX64=$BOX64) ==="
fi

if [ -n "${FEX:-}" ] && [ -x "$FEX" ]; then
  echo "=== [5] FEX (FEXCore): $("$FEX" --version 2>&1 | head -1) ==="
  timeout 600 "$FEX" "$ELF" 2>/dev/null | show || echo "FEX: FAILED/TIMEOUT"
else
  echo "=== [5] FEX: SKIPPED (FEX=$FEX) ==="
fi

if [ -n "${CROSS86:-}" ] && [ -x "$CROSS86" ]; then
  echo "=== [6] cross86: $(basename "$CROSS86") ==="
  timeout 600 "$CROSS86" "$ELF" 2>/dev/null | show || echo "cross86: FAILED/TIMEOUT"
else
  echo "=== [6] cross86: SKIPPED (CROSS86=$CROSS86) ==="
fi
