# AArchX for Android

[![android-compile](https://github.com/a3080499571-cell/AArchX-Android/actions/workflows/android-compile.yml/badge.svg?branch=main)](https://github.com/a3080499571-cell/AArchX-Android/actions/workflows/android-compile.yml)
[![license: LGPL-2.1](https://img.shields.io/badge/license-LGPL--2.1-blue.svg)](LICENSE)
[![upstream](https://img.shields.io/badge/upstream-AArchX%20v1.0.8-blue.svg)](https://github.com/mont127/AArchX)



An **Android (arm64) port of [AArchX](https://github.com/mont127/AArchX)**: an
x86-64 → arm64 translator written from scratch (decoder, interpreter, JIT,
dynamic linker, syscall layer), and the Android layer that lets it load and run
x86-64 **Mach-O** programs on Android.

This repository is the upstream of the Android port. The translation core is
AArchX's, under the LGPL-2.1; everything added for Android is in this tree as
well, under the same licence. See `LICENSE` and `THIRD_PARTY_NOTICES.md`.

> Status: work in progress. The core builds for Android arm64 and the Mach-O
> loader, the syscall layer, the ABI bridge and the Objective-C bridge are in
> the tree; see `docs/android.md` for what is covered and what is not.

## What is different from AArchX

AArchX targets Apple silicon (macOS). This port keeps the translation core and
adds:

| File | What it does |
|---|---|
| `include/ocerz/android_compat.h` | the non-Apple shims: ucontext accessors, Mach VM / thread stubs, time, locks, `sys_icache_invalidate`, Mach-O structure definitions |
| `src/android_bridge.c` | the ABI bridge: x86 guest registers <-> arm64 host arguments (incl. floating point, structures, variadics) |
| `src/android_syscall.c` | Darwin syscalls on Android/Linux (file, directory, network, signals, threads, time, fcntl, ioctl, poll, kqueue/kevent64, Mach traps) |
| `src/android_dylib.c` | x86-64 dylib loading and symbol binding on Android |
| `src/android_imports.c` | import resolution: indirect symbol tables, chained fixups, classic rebase, data symbols |
| `src/android_objc.c`, `src/android_objc_enc.c` | the Objective-C message bridge (msgSend / super / stret / fpret, class registration, categories, protocols, blocks) |
| `src/android_run.c`, `src/android_stubs.c` | entry helpers and weak stubs so the core links without the macOS-only modules |
| `scripts/build-android.sh` | builds the core as `libocerz.so` for Android arm64 |
| `tests/android/` | the Android-side tests (about 75 programs): syscalls, signals, threads, ObjC, dylibs, exceptions, TSO, and the rest |

The unchanged AArchX sources are in `src/` and `include/ocerz/`; a file that
has been touched for the port carries the change in place (see the comments at
its top and `THIRD_PARTY_NOTICES.md`).

## Building

The translation core, as a shared library (needs an Android NDK):

```sh
scripts/build-android.sh <android-ndk-root> <out-dir>
# -> <out-dir>/libocerz.so
```

The macOS-only modules (dyld, syscall, bridge, objc bridge, translation cache)
are left out of that build; `src/android_stubs.c` supplies weak stubs so the
core links. The Android-side modules are built by the same script (see `SRCS`
in it).

## Tests

```sh
# the Android-side programs
ls tests/android/
# the AArchX unit tests
ls tests/unit/
```

The AArchX test trees (`tests/guest`, `tests/m32`, `tests/dynamic`) come with
the upstream tree; the expected binaries and data are in git (with the
exceptions listed in `.gitignore`).

## Progress and hand-off

`docs/TRACKING.md` is the project's memory: what is done, the measurements, how
to build and test locally, the decisions taken, and what comes next. Read it
first when picking the work up again.

## Licence

AArchX is under the **LGPL-2.1-or-later**. This port is a modified version of
it and is under the same licence; see `LICENSE`, `THIRD_PARTY_NOTICES.md` and
`NOTICE`.

- Upstream: <https://github.com/mont127/AArchX>
- This port: <https://github.com/a3080499571-cell/AArchX-Android>
