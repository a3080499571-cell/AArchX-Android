#!/bin/bash
# CoreMark comparison on an aarch64 Linux box:
#   AArchX (x86_64 Mach-O guest via libocerz.so) | qemu-x86_64-static (x86_64 ELF) | native aarch64 gcc
# Builds all three from the same CoreMark sources with the same ITERATIONS.
#   bench_local.sh <iterations> <path/to/libocerz.so>
set -e
IT=${1:-1000}
LIB=${2:?usage: bench_local.sh <iterations> <libocerz.so>}
HERE=$(cd "$(dirname "$0")" && pwd)
ROOT=$(cd "$HERE/../../.." && pwd)
# tools: the repo's CI uses LLVM 18's ld64/ld.lld; locally they may be on PATH
CL=${CLANG:-clang}
LD64=${LD64:-ld64.lld}
if [ -x /opt/tools/llvm-18/bin/ld64.lld ]; then LD64=/opt/tools/llvm-18/bin/ld64.lld; fi
if [ -x /opt/tools/llvm-18/bin/ld.lld ]; then LDLLD=/opt/tools/llvm-18/bin/ld.lld; else LDLLD=ld.lld; fi
OUT=${OUT:-$PWD/bench-out}
mkdir -p "$OUT"

# ---- 1) our translator: CoreMark as an x86_64 Mach-O, run under libocerz.so
M=$OUT/macho; rm -rf "$M"; mkdir -p "$M"
for f in core_main core_list_join core_matrix core_state core_util; do
  "$CL" -target x86_64-apple-macos11 -O2 -I"$HERE/macho/inc" -I"$HERE/macho" -I"$HERE/shared" \
      -DITERATIONS=$IT -fno-stack-protector -fno-builtin -c "$HERE/shared/$f.c" -o "$M/$f.o"
done
"$CL" -target x86_64-apple-macos11 -O2 -I"$HERE/macho/inc" -I"$HERE/macho" -I"$HERE/shared" \
    -DITERATIONS=$IT -fno-stack-protector -fno-builtin -c "$HERE/macho/portme.c" -o "$M/portme.o"
"$CL" -target x86_64-apple-macos11 -c "$HERE/macho/start.s" -o "$M/start.o"
"$LD64" -arch x86_64 -platform_version macos 11.0 11.0 -e _start -undefined dynamic_lookup \
    "$M/start.o" "$M/core_main.o" "$M/core_list_join.o" "$M/core_matrix.o" "$M/core_state.o" \
    "$M/core_util.o" "$M/portme.o" -o "$M/x86_coremark"
"$CL" -O2 -o "$M/test_coremark" "$HERE/macho/test_coremark.c" -ldl
echo "=== [1] AArchX: x86_64 Mach-O guest via libocerz.so (default JIT) ==="
"$M/test_coremark" "$LIB" "$M/x86_coremark" 2>/dev/null | grep -E "CoreMark Size|Total time|Iterations/Sec|crcstate|Errors|Correct" || true
echo "=== [1b] AArchX with OCERZ_NO_SUPERBLOCK=1 (known-good JIT path) ==="
OCERZ_NO_SUPERBLOCK=1 "$M/test_coremark" "$LIB" "$M/x86_coremark" 2>/dev/null | grep -E "CoreMark Size|Total time|Iterations/Sec|crcstate|Errors|Correct" || true

# ---- 2) qemu-x86_64-static on an x86_64 Linux ELF (same sources, freestanding)
Q=$OUT/qemu; rm -rf "$Q"; mkdir -p "$Q"
for f in core_main core_list_join core_matrix core_state core_util; do
  "$CL" -target x86_64-linux-gnu -O2 -ffreestanding -fno-stack-protector -fno-builtin -nostdlib \
      -I"$HERE/qemu/inc" -I"$HERE/qemu" -I"$HERE/shared" -DITERATIONS=$IT -c "$HERE/shared/$f.c" -o "$Q/$f.o"
done
for f in ee_printf cvt modf; do
  "$CL" -target x86_64-linux-gnu -O2 -ffreestanding -fno-stack-protector -fno-builtin -nostdlib \
      -I"$HERE/qemu/inc" -I"$HERE/qemu" -I"$HERE/shared" -DITERATIONS=$IT -c "$HERE/qemu/$f.c" -o "$Q/$f.o"
done
"$CL" -target x86_64-linux-gnu -O2 -ffreestanding -fno-stack-protector -fno-builtin -nostdlib \
    -I"$HERE/qemu/inc" -I"$HERE/qemu" -I"$HERE/shared" -DITERATIONS=$IT -c "$HERE/qemu/portme.c" -o "$Q/portme.o"
"$CL" -target x86_64-linux-gnu -c "$HERE/qemu/start.S" -o "$Q/start.o"
"$LDLLD" -m elf_x86_64 -o "$Q/coremark_x86" "$Q/start.o" "$Q"/core_main.o "$Q"/core_list_join.o \
    "$Q"/core_matrix.o "$Q"/core_state.o "$Q"/core_util.o "$Q"/portme.o "$Q"/ee_printf.o "$Q"/cvt.o "$Q"/modf.o
echo "=== [2] qemu-x86_64-static: x86_64 Linux ELF ==="
qemu-x86_64-static "$Q/coremark_x86" | grep -E "CoreMark Size|Total time|Iterations/Sec|crcstate"

# ---- 2b) the same CoreMark as a normal glibc-linked x86_64 ELF: what box64, FEX
#          and cross86 expect (they wrap the host's libc rather than emulate syscalls)
G=$OUT/x86_elf; rm -rf "$G"; mkdir -p "$G"
if command -v x86_64-linux-gnu-gcc >/dev/null 2>&1; then
  x86_64-linux-gnu-gcc -O2 -I"$HERE/shared" -I"$HERE/native" -DITERATIONS=$IT \
      -DFLAGS_STR=\"-O2\" -DPERFORMANCE_RUN=1 -DVALIDATION_RUN=0 -DPROFILE_RUN=0 \
      "$HERE/shared/core_main.c" "$HERE/shared/core_list_join.c" "$HERE/shared/core_matrix.c" \
      "$HERE/shared/core_state.c" "$HERE/shared/core_util.c" "$HERE/native/core_portme.c" \
      -o "$G/coremark_glibc_x86" 2>/dev/null || rm -f "$G/coremark_glibc_x86"
fi

# ---- 3) native aarch64 (gcc, CoreMark's own posix port)
N=$OUT/native; rm -rf "$N"; mkdir -p "$N"
if command -v gcc >/dev/null 2>&1; then
  gcc -O2 -I"$HERE/shared" -I"$HERE/native" -I"$HERE/shared" -DITERATIONS=$IT \
      -DFLAGS_STR=\"-O2\" -DPERFORMANCE_RUN=1 -DVALIDATION_RUN=0 -DPROFILE_RUN=0 \
      "$HERE/shared/core_main.c" "$HERE/shared/core_list_join.c" "$HERE/shared/core_matrix.c" \
      "$HERE/shared/core_state.c" "$HERE/shared/core_util.c" "$HERE/native/core_portme.c" \
      -o "$N/coremark_native" 2>/dev/null || true
  if [ -x "$N/coremark_native" ]; then
    echo "=== [3] native aarch64: gcc -O2 ==="
    # the posix port is SEED_ARG: the seeds and the iteration count come from
    # argv (0x0 0x0 0x66 <IT> = the 2K performance seed).  Without argv the
    # count is 0 and CoreMark picks its own (about 600000) -- not comparable.
    "$N/coremark_native" 0x0 0x0 0x66 "$IT" | grep -E "CoreMark Size|Total time|Iterations/Sec|crcstate"
  fi
fi
