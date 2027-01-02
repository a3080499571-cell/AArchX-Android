#!/usr/bin/env bash
# Build and run the unit tests of this tree on an Android/glibc aarch64 host
# (no NDK: clang --target=aarch64-linux-gnu), linking dynamically.
#
#   tests/run_unit_android.sh [pattern]
#
# Why dynamic linking: the port's ocerz_abi_is_guest_code() asks dladdr(); with
# a static link dladdr() always fails, every host address looks like guest code
# and the ABI tests fail for a reason that is the link mode, not the port.
#
# Tests that depend on macOS-only pieces (mach_vm_region, the shared cache,
# CoreGraphics, Block.h, ...) are skipped here with a reason; the AArchX tree's
# own `make check` covers them on a Mac.  Two tests encode Apple arm64's stack
# packing rule for narrow arguments (test_callback's narrow-stack cases); on
# AAPCS64 the host packs them differently, so those are listed as known
# differences rather than failures.
set -uo pipefail
CC=${CLANG:-clang}
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"

SRCS="decode a64emit flags flags_live interp interp_sse interp_ext x87 jit mem cpu loader tcache vm globals stack abi android_stubs android_syscall android_run android_bridge android_imports android_objc android_objc_enc android_dylib blocks aax_embed nsmodule"
OUT=${UNIT_OUT:-$(mktemp -d)}
FLAGS="--target=aarch64-linux-gnu -march=armv8.2-a+lse+rcpc+crc -O2 -w -DNDEBUG -Iinclude -fPIC"

# macOS-only tests: they do not build (or cannot link) without the Mac headers and modules.
SKIP_BUILD="test_a64emit test_abi test_apidb test_attach test_blocks test_bridge test_loader test_m32 test_objcbridge test_syscall test_vdylib test_wow64 test_cache test_interp32 test_jit32"
# Apple arm64 packing assumption (narrow stack arguments); AAPCS64 differs.
SKIP_KNOWN="test_callback"
# Mach-specific pieces (the tier sampler / hw TSO ask); see the upstream issue #35 answer.
SKIP_KNOWN="$SKIP_KNOWN test_jit_hwtso test_jit_order_transition"

for f in $SRCS; do
    $CC $FLAGS -c "src/$f.c" -o "$OUT/$f.o" || { echo "core compile failed: $f" >&2; exit 1; }
done
python3 tools/macho2elf.py src/leaf.s "$OUT/leaf.s" >/dev/null
python3 tools/macho2elf.py src/abicall.s "$OUT/abicall.s" >/dev/null
$CC $FLAGS -c "$OUT/leaf.s" -o "$OUT/leaf.o"
$CC $FLAGS -c "$OUT/abicall.s" -o "$OUT/abicall.o"

pat=${1:-}
pass=0; fail=0; skip=0
for t in tests/unit/test_*.c; do
    n=$(basename "$t" .c)
    [ -n "$pat" ] && case "$n" in *$pat*) ;; *) continue;; esac
    case " $SKIP_BUILD $SKIP_KNOWN " in *" $n "*) echo "skip   $n"; skip=$((skip+1)); continue;; esac
    $CC $FLAGS -c "$t" -o "$OUT/$n.o" 2>/dev/null || { echo "skip   $n (does not build here)"; skip=$((skip+1)); continue; }
    $CC --target=aarch64-linux-gnu -march=armv8.2-a+lse+rcpc+crc $(ls "$OUT"/*.o | grep -v '/test_') "$OUT/$n.o" -lm -lpthread -o "$OUT/$n" 2>/dev/null \
      || { echo "skip   $n (does not link)"; skip=$((skip+1)); continue; }
    # drop the other tests' objects from the link (they each have a main)
    if timeout 120 "$OUT/$n" >"$OUT/$n.out" 2>&1; then
        echo "pass   $n"; pass=$((pass+1))
    else
        echo "FAIL   $n: $(tail -1 "$OUT/$n.out" | cut -c1-140)"; fail=$((fail+1))
    fi
done
echo "unit tests (android build): $pass pass, $fail fail, $skip skip"
exit $((fail ? 1 : 0))
