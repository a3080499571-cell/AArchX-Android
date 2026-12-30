/* test_aax_embed_identity.c -- IDENTITY address mode: guest addresses are host
   addresses.  The core records the range, nothing is moved. */
#include "ocerz/aax_embed.h"
#include "ocerz/mem.h"
#include "ocerz/vm.h"

#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

static int failed;
#define CHECK(c, ...) do { if (!(c)) { failed++; fprintf(stderr, "FAIL: "); fprintf(stderr, __VA_ARGS__); fprintf(stderr, "\n"); } } while (0)

int main(void)
{
    aax_context *ctx = NULL;
    aax_host_ops ops;
    memset(&ops, 0, sizeof ops);
    ops.abi_version = AAX_ABI_VERSION;
    ops.struct_size = (uint32_t)sizeof ops;

    /* a range that could hold a guest image: 0x300000000 (above OCERZ_LOW_LIMIT) */
    uint64_t base = 0x300000000ull;
    int rc = aax_create(&ops, AAX_MODE_IDENTITY, base, (uint64_t)1 << 30, &ctx);
    CHECK(rc == AAX_OK, "aax_create(IDENTITY) returned %d", rc);
    if (rc != AAX_OK) return 1;

    /* the range is now the guest arena with guest address == host address */
    CHECK(ocerz_g2h(base) == (void *)(uintptr_t)base, "g2h(%#llx) is %p",
          (unsigned long long)base, ocerz_g2h(base));

    rc = aax_guest_map(ctx, base, 0x1000, PROT_READ | PROT_WRITE);
    CHECK(rc == AAX_OK, "aax_guest_map returned %d", rc);
    rc = ocerz_protect(base, 0x1000, PROT_READ | PROT_WRITE);
    CHECK(rc == 0, "ocerz_protect after map returned %d", rc);

    aax_destroy(ctx);
    printf("test_aax_embed_identity: %s\n", failed ? "FAILED" : "OK");
    return failed ? 1 : 0;
}
