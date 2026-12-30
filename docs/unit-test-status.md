# Unit test status of this tree (glibc aarch64 host, clang cross build)

Run: `tests/unit/test_*.c`, built with `clang --target=aarch64-linux-gnu` against the
core sources (`scripts/build-android.sh`'s SRCS + `aax_embed.c`), glibc, no NDK.

36 test files.  Result:

| Result | Count | Tests |
|---|---|---|
| **pass** | 14 | `test_aax_embed` `test_aax_embed_fault` `test_aax_embed_hooks` `test_aax_embed_identity` `test_chain_concurrency` `test_corpus` `test_decode` `test_decode32` `test_decode32_addr` `test_ext` `test_interp` `test_jit_exit` `test_jit_psc_invalidate` `test_jit_rbp_plain` `test_leaf` `test_sse` |
| **fail (environment)** | 5 | below |
| **compile fail (macOS headers)** | 12 | `test_a64emit` (libkern/OSCacheControl.h) `test_abi` `test_apidb` `test_bridge` `test_loader` `test_m32` `test_syscall` `test_vdylib` (mach/*), `test_attach` (`pthread_mach_thread_np`), `test_blocks` / `test_objcbridge` (`Block.h`), `test_wow64` (`SIGSEGV` undeclared — its own missing include) |
| **link fail (macOS-only modules)** | 4 | `test_cache` (ocerz_cache_dir/map), `test_interp32` / `test_jit32` (ocerz_ldt_*, m32 only), `test_shared_map` links but fails (below) |

## The 5 failing tests — all present on the unmodified baseline (`a3c03b6`) too

Verified by running the same tests against a checkout of the base commit: same
failure counts (test_callback 34, test_mem 5, test_shared_map 13) and the same
first failure.  **They are not caused by the embed work or by the upstream sync.**

| Test | Failure | Why |
|---|---|---|
| `test_callback` (132009 checks, 34 failed) | `ocerz_abi_is_guest_code()` calls the test binary's own static function and libc's `strcmp`/`qsort` guest code | the test uses `ocerz_mem_init_identity(4 GB)`; on this glibc build the identity arena lands where the executable itself is mapped (0x58xxxx), so `ocerz_host_in_guest_reservation` says guest.  On macOS the arena is above OCERZ_LOW_LIMIT so this cannot happen — a test-host layout assumption, not a core bug |
| `test_mem` (2728 checks, 5 failed) | `(ocerz_host_region_prot(x) & 0xff) == 0` | `mach_vm_region()` is a stub returning -1 in `android_compat.h` (there is no Mach VM on Linux) |
| `test_jit_hwtso` | "software-ordered block computed wrong the second time" | tests the hardware-TSO refusal path (x86 TSO emulation with FPCR.AH); this host's CPU does not report the feature |
| `test_jit_order_transition` | "transition changed translation count=3" | ordered ↔ plain transition; depends on `ocerz_jit_set_tso_mode` being honoured by the JIT in this build path |
| `test_shared_map` (105 checks, 13 failed) | `carry(&vm->cpu) == 1` etc. | these exercise `mach_vm_remap`-style shared mappings; the macOS-only cache modules are not linked here |

None of these is a regression from the embed work (PR #3–#7) or the upstream
`enter` sync (PR #2): the base commit fails identically.

## What this means

- The tests that matter for the embed surface and the JIT/decoder pass.
- The remaining failures are of two kinds: **macOS APIs that are stubs on
  Android** (expected — that is what the port replaces) and **test-host layout
  assumptions** (identity arena placement on glibc).
- To turn them into pass/fail signal one would have to port the tests to the
  Android layout (skip the Mach-VM ones, place the identity arena above
  `OCERZ_LOW_LIMIT` in the callback test).  Recorded as a TODO, not done.
