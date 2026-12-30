/* test_aax_embed.c -- the embed surface: create, map a page of guest code,
   run one x86 instruction through it, invalidate. */
#include "ocerz/aax_embed.h"
#include "ocerz/mem.h"
#include "ocerz/vm.h"
#include "ocerz/cpu.h"

#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

static int failed;

#define CHECK(c, ...) do { \
    if (!(c)) { failed++; fprintf(stderr, "FAIL: "); fprintf(stderr, __VA_ARGS__); fprintf(stderr, "\n"); } \
} while (0)

int main(void)
{
    aax_context *ctx = NULL;
    aax_host_ops ops;
    memset(&ops, 0, sizeof ops);
    ops.abi_version = AAX_ABI_VERSION;
    ops.struct_size = (uint32_t)sizeof ops;

    int rc = aax_create(&ops, AAX_MODE_ARENA, 0x200000000ull, (uint64_t)1 << 30, &ctx);
    CHECK(rc == AAX_OK, "aax_create returned %d", rc);
    if (rc != AAX_OK)
        return 1;
    CHECK(aax_abi_version() == AAX_ABI_VERSION, "abi version");
    CHECK(aax_version() != NULL, "no version string");

    /* a page of guest code: `mov eax, 42; ret` */
    uint64_t code = 0x200100000ull;
    rc = ocerz_map_fixed(code, 0x1000, PROT_READ | PROT_WRITE);
    CHECK(rc == 0, "ocerz_map_fixed returned %d", rc);
    static const unsigned char prog[] = { 0xb8, 42, 0, 0, 0, 0xc3 };
    memcpy(ocerz_g2h(code), prog, sizeof prog);   /* write the code first ... */
    rc = aax_guest_pages(ctx, code, 0x1000, PROT_READ | PROT_EXEC);   /* ... then mark it as guest code */
    CHECK(rc == AAX_OK, "aax_guest_pages returned %d", rc);

    rc = aax_invalidate_all(ctx);
    CHECK(rc == AAX_OK, "aax_invalidate_all returned %d", rc);
    rc = aax_invalidate_range(ctx, code, 1);
    CHECK(rc == AAX_OK, "aax_invalidate_range returned %d", rc);

    rc = aax_thread_attach(ctx);
    CHECK(rc == AAX_OK, "aax_thread_attach returned %d", rc);

    OcerzGuestCall call;
    memset(&call, 0, sizeof call);
    uint64_t stack_top = 0x200200000ull;
    ocerz_map_fixed(stack_top - 0x1000, 0x2000, PROT_READ | PROT_WRITE);
    rc = aax_guest_call(ctx, code, &call, stack_top);
    CHECK(rc == AAX_OK, "aax_guest_call returned %d", rc);
    CHECK(call.rax == 42, "rax is %llu, wanted 42", (unsigned long long)call.rax);

    aax_destroy(ctx);
    printf("test_aax_embed: %s\n", failed ? "FAILED" : "OK");
    return failed ? 1 : 0;
}
