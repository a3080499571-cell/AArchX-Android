/*
 * aax_embed.h -- the small embedding surface of this AArchX Android port (v1).
 *
 * A thin header: it names the entry points a host runtime needs to run x86-64
 * guest code inside its own process, and wraps nothing the ocerz core does not
 * already provide.  It is versioned and deliberately small.
 *
 * v1 limitations (real, not bugs)
 *   - ONE context per process.  The core keeps singleton state that is not
 *     per-context yet; aax_create returns a handle to that one context and a
 *     second call returns AAX_ESTATE.
 *   - Address mode is chosen by the host at create time: ARENA (the core
 *     reserves a window and guest addresses are translated by guest_base) or
 *     IDENTITY (the host has mapped guest pages at their guest addresses).
 *   - No loader / Objective-C / syscall policy.  A host that wants those uses
 *     the ocerz headers (loader.h, android_run.c's android_* API) directly.
 *
 * ABI is C.  Functions return 0 on success or an AAX_* code (negative).
 */
#ifndef OCERZ_AAX_EMBED_H
#define OCERZ_AAX_EMBED_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define AAX_ABI_VERSION 1u

#define AAX_OK       0
#define AAX_EINVAL  -22
#define AAX_ENOMEM  -12
#define AAX_ENOTSUP -95
#define AAX_ESTATE   -2

typedef struct aax_context aax_context;

enum { AAX_MODE_ARENA = 0, AAX_MODE_IDENTITY = 1 };

/* Optional host hooks.  Fields are appended over time; the host sets
   abi_version and struct_size so older structs stay valid. */
typedef struct aax_host_ops {
    uint32_t abi_version;
    uint32_t struct_size;
    void (*log)(int level, const char *text, void *user);            /* 0..3 */
    int (*protect_guest_code)(uint64_t addr, size_t len, int prot, void *user);
    void (*invalidate_host_code)(uint64_t addr, size_t size, void *user);
    /* called from the core's signal path before the core handles SIGSEGV/SIGBUS:
       return 1 if the host dealt with the fault (the core then returns), 0 to
       let the core continue.  Uses the -fex fault hook slot (ocerz_engine_fault). */
    int (*fault)(int sig, void *siginfo, void *ucontext, void *user);
    void *user;
} aax_host_ops;

/* Create (or fetch) the one context.
   ARENA: arena_lo/arena_size is the guest window the core may map; pass 0 for
          the port's default window (0x100000000, 8 GB).
   IDENTITY: arena_lo/arena_size is a range the host has already mapped at its
          guest addresses. */
int aax_create(const aax_host_ops *ops, int mode, uint64_t arena_lo,
               uint64_t arena_size, aax_context **out);
void aax_destroy(aax_context *ctx);
int aax_set_host_ops(aax_context *ctx, const aax_host_ops *ops);

/* ---- guest memory ------------------------------------------------------------------------------------------- */
/* Tell the core which pages hold guest code, and how they are protected
   (PROT_READ/WRITE/EXEC as the guest asked).  Mirrors what the syscall layer
   does on mmap/mprotect. */
int aax_guest_pages(aax_context *ctx, uint64_t addr, size_t len, int prot);
/* Map a guest range at a fixed guest address (ARENA mode) with the given
   protection; returns 0 on success. */
int aax_guest_map(aax_context *ctx, uint64_t addr, size_t len, int prot);

/* ---- host functions ----------------------------------------------------------------------------------------- */
/* Register a host function the guest may call.  `name` is the guest symbol
   name as the guest's import table spells it; `notation` is the ocerz ABI
   notation (see ocerz/abi.h).  The JIT emits a direct call for simple
   signatures. */
int aax_host_function_add(aax_context *ctx, const char *name, const void *fn,
                          const char *notation);
/* A host data symbol (an ObjC class object, a constant). */
int aax_host_data_add(aax_context *ctx, const char *name, const void *addr);

/* ---- host -> guest ------------------------------------------------------------------------------------------ */
/* Give the calling thread a guest CPU (idempotent). */
int aax_thread_attach(aax_context *ctx);
/* A guest function the host may call through a generated ABI trampoline.
   Returns NULL if the notation does not parse or the trampoline bank is full. */
void *aax_guest_callable(aax_context *ctx, uint64_t guest_fn, const char *notation);
/* Call a guest function with an explicit register/stack frame (OcerzGuestCall
   from ocerz/vm.h).  stack_top is the lowest stack address to use. */
struct OcerzGuestCall;
int aax_guest_call(aax_context *ctx, uint64_t guest_fn, struct OcerzGuestCall *call,
                   uint64_t stack_top);

/* ---- translation cache -------------------------------------------------------------------------------------- */
int aax_invalidate_all(aax_context *ctx);
int aax_invalidate_range(aax_context *ctx, uint64_t addr, size_t size);

/* ---- faults ------------------------------------------------------------------------------------------------- */
/* Hand a signal context to the core before the host's own handler.  Returns 1
   if handled (the caller returns from the signal), 0 if the core has no
   opinion about this fault. */
int aax_handle_fault(aax_context *ctx, int sig, void *siginfo, void *ucontext);

/* ---- thread / process --------------------------------------------------------------------------------------- */
void aax_thread_detach(void);
const char *aax_version(void);
uint32_t aax_abi_version(void);

#ifdef __cplusplus
}
#endif
#endif /* OCERZ_AAX_EMBED_H */
