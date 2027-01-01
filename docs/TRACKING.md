# Port tracking / hand-off

Status notes for the Android port: what works, what is measured, and what is
left.

## In one line

The Android (arm64) port of AArchX (mont127/AArchX, x86-64 to arm64 translator,
LGPL-2.1). The translation core is AArchX's (decoder, interpreter, JIT, Mach-O
loader, Darwin syscalls, translation cache); the Android layer is the
`src/android_*.c` files listed in the README.

## Repository map

| Repository | Branch | Role |
|---|---|---|
| `a3080499571-cell/AArchX-Android` | `main` | this repository: source + docs of the Android port (public, LGPL-2.1) |
| `mont127/AArchX` | `main` | AArchX itself (upstream of this port, LGPL-2.1) |
| `K1rAQu/Machlator` | `main` | the runtime that embeds this port as `runtime/third_party/aarchx/` (libocerz.so) |

## What is in the tree

- `docs/android.md` — the Android layer (compat shims, syscalls, ABI, ObjC,
  build, tests)
- `docs/android-strip-list.md` — what was kept and what was dropped from AArchX
- `docs/compatibility.md`, `docs/architecture.md`, `docs/testing.md` — upstream
  AArchX documentation, still accurate for the core

## Licence

LGPL-2.1-or-later, same as AArchX. See `LICENSE`, `THIRD_PARTY_NOTICES.md` and
`NOTICE`.
