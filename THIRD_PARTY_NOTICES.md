# Third-party notices

This repository is an **Android port of AArchX**. The translation core in
`src/` and `include/ocerz/` (decoder, interpreter, JIT, dynamic linker, syscall
layer, translation cache and their headers) is AArchX's work:

- **AArchX** — <https://github.com/mont127/AArchX> — **LGPL-2.1-or-later**
  (the full licence text is `LICENSE`).
- This port distributes a modified version of it: the changes for Android are
  described in `docs/android.md`, marked in the files they change, and listed
  below.

## Added for Android

These files are not AArchX's; they were written for this port and are under the
same LGPL-2.1-or-later:

| Path | Licence |
|---|---|
| `include/ocerz/android_compat.h` | LGPL-2.1-or-later |
| `src/android_bridge.c` | LGPL-2.1-or-later |
| `src/android_syscall.c` | LGPL-2.1-or-later |
| `src/android_dylib.c` | LGPL-2.1-or-later |
| `src/android_imports.c` | LGPL-2.1-or-later |
| `src/android_objc.c` | LGPL-2.1-or-later |
| `src/android_objc_enc.c` | LGPL-2.1-or-later |
| `src/android_run.c` | LGPL-2.1-or-later |
| `src/android_stubs.c` | LGPL-2.1-or-later |
| `include/ocerz/nsmodule.h` | LGPL-2.1-or-later |
| `scripts/build-android.sh` | LGPL-2.1-or-later |
| `tests/android/` | LGPL-2.1-or-later |

## Changed for Android (AArchX files modified by this port)

The files below are AArchX's, with the changes for Android in place:

`include/ocerz/cpu.h`, `include/ocerz/jit.h`, `include/ocerz/loader.h`,
`include/ocerz/tcache.h`, `include/ocerz/types.h`, `include/ocerz/vm.h`,
`src/abi.c`, `src/blocks.c`, `src/cpu.c`, `src/interp.c`, `src/interp_ext.c`,
`src/jit.c`, `src/loader.c`, `src/mem.c`, `src/tcache.c`, `src/vm.c`.

That list is the diff of `a3080499571-cell/AArchX` branch `android-port`
against `mont127/AArchX` `main` (297 commits ahead, 6 behind at the time of the
port): 16 files modified, 284 added.

Each such file states the modification at its top (a comment saying it is this
port's change) and the history of the change is in the git log.

## Not part of this project

No Apple, game, or other proprietary code is included. AArchX's test fixtures
(`tests/unit/bin/`, `tests/m32/bin/`, `tests/guest/bin/` except what is tracked)
are its own; see the upstream licence.
