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
#include "ocerz/fex.h"

#include <stdarg.h>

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
    int (*fault_cb)(int sig, void *siginfo, void *ucontext, void *user);
};
#define AAX_MAGIC 0x41415831u

static struct aax_context g_ctx;
static int g_created;

/* the core's own signal handlers, as installed by ocerz_vm_install_handlers;
   aax_handle_fault forwards a host's fault to them (the core either fixes the
   context and returns, or reports and exits). */
static struct sigaction g_core_sa[6];
static const int g_core_sigs[6] = { SIGSEGV, SIGBUS, SIGILL, SIGTRAP, SIGSYS, SIGABRT };
static int g_core_sa_ok;
static OcerzVM g_vm;          /* the port's one VM; ocerz_vm_process() points at it */

/* the android layer's host-symbol registration */
extern int ocerz_android_bridge_register_named(const char *name, const void *fn, const char *notation);
extern int ocerz_android_bridge_register_data(const char *name, const void *addr);
extern int ocerz_android_mem_init(void);

/* the core's signal path calls ocerez_engine_fault (from fex.h) before its own
   crash handling; we put the host's `fault` there when it gave one. */
static void aax_log_trampoline(int level, const char *text, void *user)
{
    if (g_ctx.ops.log)
        g_ctx.ops.log(level, text, user);
}
static int aax_fault_trampoline(int sig, siginfo_t *si, void *uc)
{
    if (g_ctx.fault_cb)
        return g_ctx.fault_cb(sig, si ? (void *)si : NULL, uc, g_ctx.ops.user);
    return 0;
}
static void aax_invalidate_trampoline(uint64_t addr, uint64_t len)
{
    if (g_ctx.ops.invalidate_host_code)
        g_ctx.ops.invalidate_host_code(addr, (size_t)len, g_ctx.ops.user);
}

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
    } else {
        /* IDENTITY: guest addresses are host addresses (ocerz_guest_base = 0).
           The host said which range it has mapped; the core records it as the
           guest arena without moving anything. */
        if (ocerz_mem_init_identity_at(arena_lo, arena_size) != 0)
            return AAX_ENOMEM;
    }
    memset(&g_vm, 0, sizeof g_vm);
    if (ocerz_vm_init(&g_vm) != 0)
        return AAX_ENOMEM;
    g_vm.jit_plain_mem = 1;            /* plain first (adaptive / relaxed) */
    g_vm.jit_ordered_required = 0;
    ocerz_vm_install_handlers(&g_vm);
    for (int i = 0; i < 6; i++)
        g_core_sa[i].sa_sigaction = NULL;
    g_core_sa_ok = 0;
    for (int i = 0; i < 5; i++) {
        struct sigaction cur;
        memset(&cur, 0, sizeof cur);
        if (sigaction(g_core_sigs[i], NULL, &cur) == 0) {
            g_core_sa[i] = cur;
            if (cur.sa_sigaction)
                g_core_sa_ok = 1;
        }
    }

    memset(&g_ctx, 0, sizeof g_ctx);
    g_ctx.magic = AAX_MAGIC;
    g_ctx.mode = mode;
    g_ctx.lo = arena_lo;
    g_ctx.size = arena_size;
    if (ops)
        g_ctx.ops = *ops;
    g_ctx.fault_cb = g_ctx.ops.fault;
    if (g_ctx.ops.log) {
        ocerz_log_hook = aax_log_trampoline;
        ocerz_log_user = g_ctx.ops.user;
    } else {
        ocerz_log_hook = NULL;
    }
    /* both slots are the core's own optional hooks (fex.h).  Save no old value:
       an embed host is the engine owner. */
    if (g_ctx.ops.fault)
        ocerz_engine_fault = aax_fault_trampoline;
    if (g_ctx.ops.invalidate_host_code)
        ocerz_engine_invalidate = aax_invalidate_trampoline;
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
    ctx->fault_cb = ops->fault;
    ocerz_log_hook = ops->log ? aax_log_trampoline : NULL;
    ocerz_log_user = ops->user;
    ocerz_engine_fault = ops->fault ? aax_fault_trampoline : NULL;
    ocerz_engine_invalidate = ops->invalidate_host_code ? aax_invalidate_trampoline : NULL;
    return AAX_OK;
}

int aax_guest_pages(aax_context *ctx, uint64_t addr, size_t len, int prot)
{
    if (!ctx || ctx->magic != AAX_MAGIC || !len)
        return AAX_EINVAL;
    /* change the protection of pages the host has already committed: NOT
       ocerz_map_fixed, which re-commits them (and wipes their contents) */
    int rc = ocerz_protect(addr, (uint64_t)len, prot);
    if (rc == 0 && ctx->ops.protect_guest_code)
        ctx->ops.protect_guest_code(addr, len, prot, ctx->ops.user);
    return rc == 0 ? AAX_OK : AAX_EINVAL;
}

int aax_guest_map(aax_context *ctx, uint64_t addr, size_t len, int prot)
{
    /* commit (or re-commit) a range: this is what the guest's mmap does, and it
       is the one that creates the page slots a later aax_guest_pages/protect can
       change. */
    if (!ctx || ctx->magic != AAX_MAGIC || !len)
        return AAX_EINVAL;
    return ocerz_map_fixed(addr, (uint64_t)len, prot) == 0 ? AAX_OK : AAX_EINVAL;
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

/* The core's crash_handler asks ocerez_engine_fault first (fex.h) and returns
   when it says it dealt with the fault.  aax_handle_fault sets that hook, so a
   host handler can see every SIGSEGV/SIGBUS before the core does. */
static int aax_host_fault_hook(int sig, siginfo_t *si, void *uc)
{
    aax_host_ops *o = &g_ctx.ops;
    (void)o;
    if (g_ctx.ops.user && g_ctx.fault_cb)
        return g_ctx.fault_cb(sig, si, uc, g_ctx.ops.user);
    return 0;
}
int aax_handle_fault(aax_context *ctx, int sig, void *siginfo, void *ucontext)
{
    if (!ctx || ctx->magic != AAX_MAGIC)
        return 0;
    /* The host's own handler got the signal first.  Two places to hand it on:
       the host's `fault` hook (if it set one), then the core's handler that
       ocerz_vm_install_handlers installed.  The core either fixes the context
       and returns (1) or reports and exits. */
    if (ctx->fault_cb && ctx->fault_cb(sig, siginfo, ucontext, ctx->ops.user))
        return 1;
    /* the core's handler needs a real siginfo and ucontext (it reads si_addr and
       the registers); a call without them is only a probe */
    if (!siginfo || !ucontext)
        return 0;
    if (g_core_sa_ok) {
        for (int i = 0; i < 5; i++) {
            if (g_core_sigs[i] == sig && g_core_sa[i].sa_sigaction) {
                g_core_sa[i].sa_sigaction(sig, (siginfo_t *)siginfo, ucontext);
                return 1;
            }
        }
    }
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
