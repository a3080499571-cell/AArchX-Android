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

## Embedding surface (`aax_embed.h`)

`include/ocerz/aax_embed.h` is a small, versioned C API for a host runtime that
wants to run x86-64 guest code inside its own process (a game platform, a
compatibility layer, a test harness).  It is a **thin** header: every function
calls what the core already exports; nothing in the translator is duplicated.

| Function | What it does |
|---|---|
| `aax_create(ops, mode, lo, size, &ctx)` | create the one context; `AAX_MODE_ARENA` (the core reserves the window, `guest_base` translates) or `AAX_MODE_IDENTITY` (guest address == host address, `ocerz_guest_base = 0`) |
| `aax_destroy(ctx)` | drop the context |
| `aax_set_host_ops(ctx, ops)` | replace the hooks |
| `aax_guest_map(ctx, addr, len, prot)` | commit guest pages (`ocerz_map_fixed`) |
| `aax_guest_pages(ctx, addr, len, prot)` | change a range's protection (`ocerz_protect`) + the host's `protect_guest_code` hook |
| `aax_host_function_add(ctx, name, fn, notation)` | a host function the guest may call (its ABI notation from `ocerz/abi.h`) |
| `aax_host_data_add(ctx, name, addr)` | a host data symbol (an ObjC class object, a constant) |
| `aax_thread_attach(ctx)` | give the calling thread a guest CPU |
| `aax_guest_callable(ctx, guest_fn, notation)` | a trampoline the host can call |
| `aax_guest_call(ctx, guest_fn, call, stack_top)` | call a guest function with an explicit register/stack frame |
| `aax_invalidate_all(ctx)` / `aax_invalidate_range(ctx, a, n)` | drop translations |
| `aax_handle_fault(ctx, sig, siginfo, ucontext)` | hand a host fault to the host hook, then the core's handler |
| `aax_version()` / `aax_abi_version()` | strings and the ABI number (`AAX_ABI_VERSION 1`) |

### Host hooks (`aax_host_ops`)

All optional; `abi_version` and `struct_size` let fields be appended later.

| Hook | When it is called |
|---|---|
| `log(level, text, user)` | the core's `OCERZ_LOG` / `OCERZ_TRACE` / `OCERZ_FATAL` go through `ocerz_log_emit` and then this hook (levels 1/2/3); with no hook they go to stderr as before |
| `protect_guest_code(addr, len, prot, user)` | after the core changes guest page protection (`aax_guest_pages`) |
| `invalidate_host_code(addr, len, user)` | chained on the core's invalidate slot (`ocerz_engine_invalidate`) |
| `fault(sig, siginfo, ucontext, user)` | chained on `ocerz_engine_fault`, which the core's signal path asks **before** its own crash handling; `aax_handle_fault` calls it too.  Return 1 = handled |

### Limits (in the header, not bugs)

- **ONE context per process.**  The core keeps singleton state (caches, tables)
  that is not per-context yet; `aax_create` twice returns `AAX_ESTATE`.  For
  several isolated instances use several processes.
- No loader / Objective-C / syscall policy: a host that wants those uses the
  `ocerz` headers (`loader.h`, the `android_*` API in `android_run.c`) directly.
- `aax_handle_fault` with no `siginfo`/`ucontext` is a probe (returns 0) and
  does not reach the core.

The first tests are `tests/unit/test_aax_embed.c`, `test_aax_embed_hooks.c`,
`test_aax_embed_identity.c` and `test_aax_embed_fault.c`.
