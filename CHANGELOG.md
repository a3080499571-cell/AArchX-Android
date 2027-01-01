# Changelog

## v1.0.8-android — upstream AArchX 1.0.8 sync

The Android port is now on **upstream AArchX 1.0.8**.

### Synced from upstream 1.0.8

- `src/nsmodule.c`, `include/ocerz/nsmodule.h` — dyld's first API:
  `NSIsSymbolNameDefined`, `NSLookupAndBindSymbol`, `NSAddImage`,
  `NSLinkModule` and the rest of the family
- x86 `ENTER` (`0xc8`) decode / interpret / JIT (`emit_enter`)
- `flags_live`, `interp`, `jit` direct-call patches, `vm` diagnostics,
  `dlopen` TLV, m32 initializers

### Android layer

- `include/mach-o/*.h`, `include/libkern/OSByteOrder.h` — bionic shims so
  `nsmodule.c` compiles on Android/Linux
- `src/android_dylib.c` — answers `ocerz_dyld_flat_symbol`,
  `ocerz_dyld_image_symbol`, `ocerz_dyld_image_holding`,
  `ocerz_dyld_loaded_library` from the export table; C wrappers
  `ocerz_android_ns_is_defined` / `ocerz_android_ns_symbol`
- `src/android_stubs.c` — weak stubs for the dyld functions this port leaves out
- `scripts/build-android.sh` — `nsmodule` added to `SRCS`

### Repository

- README badges (CI, LGPL-2.1, upstream version) and a normal project layout
- CI: `.github/workflows/android-compile.yml` runs on push to `main` and on
  pull requests
- `CODEOWNERS` and issue templates now point at this repository

## 2026-12-30

- Android port created from the `android-port` tree: translation core + the
  Android layer, 77 Android-side tests
