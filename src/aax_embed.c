/*
 * aax_embed.c -- the small embedding surface (include/ocerz/aax_embed.h).
 *
 * Thin: every function here calls what the ocerz core already exports.  The
 * single context is the port's OcerzVM singleton (ocerz_vm_process()); the
 * host gets a handle to it and never has to touch the ocerz headers.
 */
#include "ocerz/aax_embed.h"
#include "ocerz/abi.h"
#include "ocerz/cpu.h"
#include "ocerz/jit.h"
#include "ocerz/mem.h"
#include "ocerz/vm.h"
#include "ocerz/version.h"

#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

struct aax_context {
    uint32_t magic;
    int mode;
    uint64_t lo, size;
    aax_host_ops ops;
};
#define AAX_MAGIC 0x41415831u

static struct aax_context g_ctx;
static int g_created;
static OcerzVM g_vm;          /* the port's one VM; ocerz_vm_process() points at it */

/* the android layer's host-symbol registration */
extern int ocerz_android_bridge_register_named(const char *name, const void *fn, const char *notation);
extern int ocerz_android_bridge_register_data(const char *name, const void *addr);
extern int ocerz_android_mem_init(void);

int aax_create(const aax_host_ops *ops, int mode, uint64_t arena_lo,
               uint64_t arena_size, aax_context **out)
{
    if (!out)
        return AAX_EINVAL;
    if (g_created)
        return AAX_ESTATE;
    if (mode != AAX_MODE_ARENA && mode != AAX_MODE_IDENTITY)
        return AAX_EINVAL;
    if (!arena_size)
        arena_size = (uint64_t)8 << 30;
    if (!arena_lo)
        arena_lo = 0x100000000ull;

    if (mode == AAX_MODE_ARENA) {
        if (ocerz_mem_init(arena_lo, arena_lo + arena_size) != 0)
            return AAX_ENOMEM;
    }
    memset(&g_vm, 0, sizeof g_vm);
    if (ocerz_vm_init(&g_vm) != 0)
        return AAX_ENOMEM;
    ocerz_vm_install_handlers(&g_vm);

    memset(&g_ctx, 0, sizeof g_ctx);
    g_ctx.magic = AAX_MAGIC;
    g_ctx.mode = mode;
    g_ctx.lo = arena_lo;
    g_ctx.size = arena_size;
    if (ops)
        g_ctx.ops = *ops;
    g_created = 1;
    *out = &g_ctx;
    return AAX_OK;
}

void aax_destroy(aax_context *ctx)
{
    if (!ctx || ctx->magic != AAX_MAGIC)
        return;
    ctx->magic = 0;
    g_created = 0;
}

int aax_set_host_ops(aax_context *ctx, const aax_host_ops *ops)
{
    if (!ctx || ctx->magic != AAX_MAGIC || !ops)
        return AAX_EINVAL;
    ctx->ops = *ops;
    return AAX_OK;
}

int aax_guest_pages(aax_context *ctx, uint64_t addr, size_t len, int prot)
{
    if (!ctx || ctx->magic != AAX_MAGIC || !len)
        return AAX_EINVAL;
    /* change the protection of pages the host has already committed: NOT
       ocerz_map_fixed, which re-commits them (and wipes their contents) */
    return ocerz_protect(addr, (uint64_t)len, prot) == 0 ? AAX_OK : AAX_EINVAL;
}

int aax_guest_map(aax_context *ctx, uint64_t addr, size_t len, int prot)
{
    return aax_guest_pages(ctx, addr, len, prot);
}

int aax_host_function_add(aax_context *ctx, const char *name, const void *fn,
                          const char *notation)
{
    if (!ctx || ctx->magic != AAX_MAGIC || !fn || !notation)
        return AAX_EINVAL;
    return ocerz_android_bridge_register_named(name, fn, notation) == 0 ? AAX_OK : AAX_EINVAL;
}

int aax_host_data_add(aax_context *ctx, const char *name, const void *addr)
{
    if (!ctx || ctx->magic != AAX_MAGIC || !name || !addr)
        return AAX_EINVAL;
    return ocerz_android_bridge_register_data(name, addr) == 0 ? AAX_OK : AAX_EINVAL;
}

int aax_thread_attach(aax_context *ctx)
{
    if (!ctx || ctx->magic != AAX_MAGIC)
        return AAX_EINVAL;
    return ocerz_thread_attach(&g_vm) ? AAX_OK : AAX_ENOMEM;
}

void *aax_guest_callable(aax_context *ctx, uint64_t guest_fn, const char *notation)
{
    if (!ctx || ctx->magic != AAX_MAGIC || !notation)
        return NULL;
    return ocerz_abi_callback_intern(guest_fn, notation);
}

int aax_guest_call(aax_context *ctx, uint64_t guest_fn, struct OcerzGuestCall *call,
                   uint64_t stack_top)
{
    if (!ctx || ctx->magic != AAX_MAGIC || !call)
        return AAX_EINVAL;
    return ocerz_vm_call_abi(&g_vm, guest_fn, call, stack_top) == 0 ? AAX_OK : AAX_EINVAL;
}

int aax_invalidate_all(aax_context *ctx)
{
    if (!ctx || ctx->magic != AAX_MAGIC)
        return AAX_EINVAL;
    ocerz_jit_invalidate_all(&g_vm);
    return AAX_OK;
}

int aax_invalidate_range(aax_context *ctx, uint64_t addr, size_t size)
{
    if (!ctx || ctx->magic != AAX_MAGIC)
        return AAX_EINVAL;
    ocerz_jit_invalidate_range(&g_vm, addr, (uint64_t)size);
    return AAX_OK;
}

int aax_handle_fault(aax_context *ctx, int sig, void *siginfo, void *ucontext)
{
    (void)ctx; (void)sig; (void)siginfo; (void)ucontext;
    /* v1: the core installs its own handlers (ocerz_vm_install_handlers); a host
       that wants to filter faults first must chain to them itself. */
    return 0;
}

void aax_thread_detach(void)
{
    ocerz_thread_detach();
}

const char *aax_version(void)
{
    return "aarchx-android";
}

uint32_t aax_abi_version(void)
{
    return AAX_ABI_VERSION;
}
