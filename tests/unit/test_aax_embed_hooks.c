/* test_aax_embed_hooks.c -- the host hooks are really called: protect on a
   protection change, invalidate on an invalidation, fault from the signal path. */
#include "ocerz/aax_embed.h"
#include "ocerz/mem.h"
#include "ocerz/jit.h"
#include "ocerz/vm.h"
#include "ocerz/cpu.h"
#include "ocerz/types.h"

#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

static int failed;
#define CHECK(c, ...) do { if (!(c)) { failed++; fprintf(stderr, "FAIL: "); fprintf(stderr, __VA_ARGS__); fprintf(stderr, "\n"); } } while (0)

static int n_protect, n_invalidate, n_fault, n_log;
static int host_protect(uint64_t a, size_t n, int prot, void *user)
{ (void)user; n_protect++; (void)a; (void)n; (void)prot; return 0; }
static void host_invalidate(uint64_t a, size_t n, void *user)
{ (void)user; (void)a; (void)n; n_invalidate++; }
static void host_log(int level, const char *text, void *user)
{ (void)level; (void)text; (void)user; n_log++; }
static int host_fault(int sig, void *si, void *uc, void *user)
{ (void)user; (void)si; (void)uc; if (sig == SIGSEGV) n_fault++; return 0; }

int main(void)
{
    aax_context *ctx = NULL;
    aax_host_ops ops;
    memset(&ops, 0, sizeof ops);
    ops.abi_version = AAX_ABI_VERSION;
    ops.struct_size = (uint32_t)sizeof ops;
    ops.log = host_log;
    ops.protect_guest_code = host_protect;
    ops.invalidate_host_code = host_invalidate;
    ops.fault = host_fault;
    ops.user = (void *)0x1234;

    int rc = aax_create(&ops, AAX_MODE_ARENA, 0x200000000ull, (uint64_t)1 << 30, &ctx);
    CHECK(rc == AAX_OK, "aax_create returned %d", rc);
    if (rc != AAX_OK) return 1;

    uint64_t page = 0x200100000ull;
    CHECK(ocerz_map_fixed(page, 0x1000, PROT_READ | PROT_WRITE) == 0, "map_fixed");
    rc = aax_guest_pages(ctx, page, 0x1000, PROT_READ | PROT_EXEC);
    CHECK(rc == AAX_OK, "aax_guest_pages returned %d", rc);
    CHECK(n_protect == 1, "protect_guest_code called %d times, want 1", n_protect);

    aax_invalidate_range(ctx, page, 0x1000);
    CHECK(n_invalidate == 1, "invalidate_host_code called %d times, want 1", n_invalidate);

    CHECK(aax_handle_fault(ctx, SIGSEGV, NULL, NULL) == 0, "aax_handle_fault result");
    CHECK(n_fault == 1, "fault hook called %d times, want 1", n_fault);

    ocerz_verbose = 1;
    OCERZ_LOG("embed log hook test %d\n", 7);
    CHECK(n_log == 1, "log hook called %d times, want 1", n_log);

    aax_destroy(ctx);
    printf("test_aax_embed_hooks: %s\n", failed ? "FAILED" : "OK");
    return failed ? 1 : 0;
}
