# The Android port

This tree is AArchX (an x86-64 → arm64 translator) ported to Android arm64.
AArchX itself targets Apple silicon and macOS: its loader knows Mach-O, its
syscall layer is Darwin's, and its runtime is built on Apple's APIs. The port
keeps the translation core and adds the Android side.

## What the port adds

| Area | Files |
|---|---|
| Apple API shims | `include/ocerz/android_compat.h` |
| ABI bridge (x86 guest ↔ arm64 host) | `src/android_bridge.c` |
| Darwin syscalls on Android/Linux | `src/android_syscall.c` |
| x86-64 Mach-O dylib loading / binding | `src/android_dylib.c`, `src/android_imports.c` |
| Objective-C message bridge | `src/android_objc.c`, `src/android_objc_enc.c` |
| entry helpers, weak stubs | `src/android_run.c`, `src/android_stubs.c` |
| build | `scripts/build-android.sh` |
| tests | `tests/android/` (about 75 programs) |

### apple API shims

`include/ocerz/android_compat.h` is included when `!__APPLE__` and is a no-op on
macOS. It provides:

- ucontext accessors: Linux `uc_mcontext` is a value, not a pointer
  (`OCERZ_MC(u)`); `pc`/`sp`/`lr`/`fp` and the `x[]` registers come from
  `mcontext_t`; ESR and FPSIMD records are found in `mcontext.__reserved`
  (`ESR_MAGIC`, `FPSIMD_MAGIC`)
- JIT write protection: `pthread_jit_write_protect_np` and `MAP_JIT` become
  no-ops
- instruction cache: `sys_icache_invalidate` → `__builtin___clear_cache`
- time: `clock_gettime_nsec_np` → `clock_gettime`
- locks: `os_unfair_lock_*` → pthread mutexes
- Mach VM / thread stubs (paths that do not happen on Android)
- Mach-O structure and constant definitions for the loader
- assorted C library bits: `SIGINFO`, `SIGEMT`, `MINCORE_INCORE`, `statfs`,
  `reallocf`, `Dl_info`, `kinfo_proc`, `minherit`, LZ4 raw `compression_*` stubs

### The Darwin syscall layer

`src/android_syscall.c` implements the Darwin syscalls an x86-64 Mac program
makes, on Android/Linux: file and directory calls, sockets, signals, threads,
time, fcntl, ioctl, poll, `kqueue`/`kevent64`, and the common Mach traps. The
Darwin syscall/flag/`struct` layouts are mapped to the Linux ones.

### The ABI bridge

`src/android_bridge.c` carries arguments between an x86 guest and an arm64 host,
including floating point, small structures, variadics, and call-backs (from
native code into a guest function, and the other way).

### The Objective-C bridge

`src/android_objc.c` and `src/android_objc_enc.c`: `objc_msgSend`, super, stret,
fpret, `__objc_classlist` registration, categories and protocols, `+load`,
blocks, and the forwarding path.

## Building

```sh
scripts/build-android.sh <android-ndk-root> <out-dir>
# -> <out-dir>/libocerz.so
```

The macOS-only modules (dyld, syscall, bridge, objc bridge, translation cache)
are not built into that library; `src/android_stubs.c` supplies weak stubs so
the core links.

## Tests

`tests/android/` has the Android-side programs. Each test has an x86-64
assembly or C source (in `tests/android/src/`) and a host-side driver (in
`tests/android/test_*.c`), with the built x86-64 binaries in `tests/android/data/`.
The AArchX unit, guest, 32-bit and dynamic test trees are also included.

## What is not done yet

See `docs/android-status.md` for the current state (what runs, what is missing).
In short: the core and the Android layer are in the tree, and the test programs
exist for syscalls, signals, threads, dylibs, exceptions, TSO, ObjC and the
bridge; the port is a work in progress and not every macOS-specific path has an
Android equivalent.
