# AArchX for Android

[![android-compile](https://github.com/a3080499571-cell/AArchX-Android/actions/workflows/android-compile.yml/badge.svg?branch=main)](https://github.com/a3080499571-cell/AArchX-Android/actions/workflows/android-compile.yml)
[![license: LGPL-2.1](https://img.shields.io/badge/license-LGPL--2.1-blue.svg)](LICENSE)
[![upstream](https://img.shields.io/badge/upstream-AArchX%20v1.0.8-blue.svg)](https://github.com/mont127/AArchX)

An Android (arm64) port of [AArchX](https://github.com/mont127/AArchX): an
x86-64 → arm64 translator (decoder, interpreter, JIT, Mach-O loader, Darwin
syscall layer) plus the Android layer that runs x86-64 Mach-O programs on
Android.

## Building

```sh
scripts/build-android.sh <android-ndk-root> <out-dir>   # -> libocerz.so
```

## Testing

```sh
ls tests/android/   # ~75 Android-side programs
ls tests/unit/      # AArchX unit tests
```

CI (`.github/workflows/android-compile.yml`) builds with the NDK and runs the
tests on every push to `main` and every pull request.

## Used by

[Machlator](https://github.com/K1rAQu/Machlator) vendors this port as
`runtime/third_party/aarchx/`.

## Documentation

- [`docs/android.md`](docs/android.md) — the Android layer: shims, syscalls, ABI, ObjC, build, tests
- [`docs/TRACKING.md`](docs/TRACKING.md) — status notes and repository map
- [`docs/`](docs/) — the upstream AArchX documentation (architecture, compatibility, testing, …)

## Licence

LGPL-2.1-or-later, same as AArchX. See `LICENSE`, `THIRD_PARTY_NOTICES.md` and
`NOTICE`.
