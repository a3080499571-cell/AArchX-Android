# AArchX for Android

[![android-compile](https://github.com/a3080499571-cell/AArchX-Android/actions/workflows/android-compile.yml/badge.svg?branch=main)](https://github.com/a3080499571-cell/AArchX-Android/actions/workflows/android-compile.yml)
[![license: LGPL-2.1](https://img.shields.io/badge/license-LGPL--2.1-blue.svg)](LICENSE)
[![upstream](https://img.shields.io/badge/upstream-AArchX%20v1.0.8-blue.svg)](https://github.com/mont127/AArchX)

An **Android (arm64) port of [AArchX](https://github.com/mont127/AArchX)**: an
x86-64 → arm64 translator written from scratch (decoder, interpreter, JIT,
dynamic linker, syscall layer), plus the Android layer that lets it load and
run x86-64 **Mach-O** programs on Android.

The translation core is AArchX's, under the LGPL-2.1; everything added for
Android is in this tree as well, under the same licence. See [`LICENSE`](LICENSE)
and [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md).

## What it does

- Loads x86-64 Mach-O executables, bundles and dylibs (including chained
  fixups and the classic bind opcode stream)
- Runs them on Android arm64: decode, interpret, JIT to arm64, cached and
  chained blocks
- Bridges Objective-C messages, blocks, exceptions and C/C++ calls
- Serves Darwin syscalls against bionic (files, sockets, threads, signals,
  kqueue/kevent64, Mach traps)
- Runs real Intel Mac games: 77 Android-side test programs plus the upstream
  AArchX suites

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

Needs an Android NDK (r27c or newer). Builds the translation core as a shared
library:

```sh
scripts/build-android.sh <android-ndk-root> <out-dir>
# -> <out-dir>/libocerz.so
```

The macOS-only modules (dyld, syscall, bridge, objc bridge, translation cache)
are left out of that build; `src/android_stubs.c` supplies weak stubs so the
core links. The Android-side modules are built by the same script (see `SRCS`
in it).

## Testing

Every push to `main` and every pull request runs `.github/workflows/android-compile.yml`
on GitHub-hosted runners:

- `android-build` — cross-compiles `libocerz.so` with the Android NDK (r27c)
  and every `tests/android` program
- `linux-arm-run` — builds and runs the x86-64 smoke tests and the Android-side
  test programs on ARM64 Linux
- `binit-check` (4 shards) — the BiNit single-instruction differential
- `bintests-check` — the decode differential against the bintests PE subset
- `focaccia-check` — the Focaccia symbolic check
- `coremark-bench` — the six-way CoreMark comparison

Locally:

```sh
ls tests/android/      # the Android-side programs (source in tests/android/src/)
ls tests/unit/         # the AArchX unit tests
```

The AArchX test trees (`tests/guest`, `tests/m32`, `tests/dynamic`) come with
the upstream tree; the expected binaries and data are in git (with the
exceptions listed in `.gitignore`).

## Downstream

- **[K1rAQu/Machlator](https://github.com/K1rAQu/Machlator)** — an Android
  runtime for Intel Mac games — vendors this port as
  `runtime/third_party/aarchx/` and builds it into `libocerz.so`.

## Documentation

| Page | What it covers |
|---|---|
| [`docs/android.md`](docs/android.md) | the Android layer: file table, shims, syscalls, ABI, ObjC, build, tests |
| [`docs/android-strip-list.md`](docs/android-strip-list.md) | what was kept and what was dropped from AArchX |
| [`docs/architecture.md`](docs/architecture.md) | how a guest program is loaded, decoded, translated and run (upstream) |
| [`docs/compatibility.md`](docs/compatibility.md) | what runs today and what does not (upstream) |
| [`docs/testing.md`](docs/testing.md) | the gates, and what each one proves (upstream) |
| [`docs/TRACKING.md`](docs/TRACKING.md) | short status notes and the repository map |
| [`docs/README.md`](docs/README.md) | the full AArchX documentation index (upstream) |

## Contributing

See [`CONTRIBUTING.md`](CONTRIBUTING.md). Small, single-purpose pull requests;
test data is not committed.

## Security

See [`SECURITY.md`](SECURITY.md).

## Licence

AArchX is under the **LGPL-2.1-or-later**. This port is a modified version of
it and is under the same licence; see `LICENSE`, `THIRD_PARTY_NOTICES.md` and
`NOTICE`.

- Upstream: <https://github.com/mont127/AArchX>
- This port: <https://github.com/a3080499571-cell/AArchX-Android>
