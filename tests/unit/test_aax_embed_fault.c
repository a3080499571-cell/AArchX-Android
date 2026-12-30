/* test_aax_embed_fault.c -- aax_handle_fault hands a host's fault to the core's
   handler, and to the host's own `fault` hook first when one is set. */
#include "ocerz/aax_embed.h"
#include "ocerz/mem.h"
#include "ocerz/vm.h"

#include <signal.h>
#include <stdio.h>
#include <string.h>

static int failed;
#define CHECK(c, ...) do { if (!(c)) { failed++; fprintf(stderr, "FAIL: "); fprintf(stderr, __VA_ARGS__); fprintf(stderr, "\n"); } } while (0)

static int n_host_fault;
static int host_fault(int sig, void *si, void *uc, void *user)
{
    (void)user; (void)si; (void)uc;
    if (sig == SIGSEGV) n_host_fault++;
    return 0;                       /* not handled by the host: the core may take it */
}

int main(void)
{
    aax_context *ctx = NULL;
    aax_host_ops ops;
    memset(&ops, 0, sizeof ops);
    ops.abi_version = AAX_ABI_VERSION;
    ops.struct_size = (uint32_t)sizeof ops;
    ops.fault = host_fault;
    ops.user = (void *)0xabcdef;

    int rc = aax_create(&ops, AAX_MODE_ARENA, 0x200000000ull, (uint64_t)1 << 30, &ctx);
    CHECK(rc == AAX_OK, "aax_create returned %d", rc);
    if (rc != AAX_OK) return 1;

    /* a fault the core cannot fix, handed from the host's own handler: the host
       hook sees it first; the core's handler then runs and ends the process (it
       reports a guest crash) -- so only check that the host hook was reached.
       A sigwith no siginfo/ucontext is a probe and must not reach the core. */
    CHECK(aax_handle_fault(ctx, SIGSEGV, NULL, NULL) == 0, "probe not handled");
    CHECK(n_host_fault == 1, "host fault hook called %d times, want 1", n_host_fault);

    aax_destroy(ctx);
    printf("test_aax_embed_fault: %s\n", failed ? "FAILED" : "OK");
    return failed ? 1 : 0;
}
