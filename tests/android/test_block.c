/* Blocks across the x86_64 guest and the arm64 host, on the Android bridge:
     - a guest stack block (captures an int) handed to host_apply: the host
       calls the native wrapper, which runs the guest invoke as x86 code -> 17
     - a native global block returned by host_make_block: the guest calls the
       guest view's invoke trampoline, which runs the host invoke -> 15
   The guest exits with 17 + 15 = 32. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

#define BLK_NEEDS_FREE (1 << 24)
#define BLK_HAS_COPY_DISPOSE (1 << 25)
#define BLK_IS_GLOBAL (1 << 28)
#define BLK_REFCOUNT_MASK 0xfffe

struct HostBlock {
    void *isa;
    int32_t flags;
    int32_t reserved;
    void *invoke;
    const void *desc;
};
struct HostDesc {
    uint64_t reserved;
    uint64_t size;
    void (*copy)(void *, const void *);
    void (*dispose)(const void *);
};

/* The three block classes: distinct objects, as the host runtime has them. */
static char g_class_stack[64];
static char g_class_malloc[64];
static char g_class_global[64];

static void *host_block_copy(const void *raw)
{
    if (!raw) return NULL;
    struct HostBlock *b = (struct HostBlock *)raw;
    int32_t f = __atomic_load_n(&b->flags, __ATOMIC_RELAXED);
    if (f & BLK_IS_GLOBAL) return (void *)b;
    if (f & BLK_NEEDS_FREE) {
        __atomic_add_fetch(&b->flags, 2, __ATOMIC_RELAXED);
        return (void *)b;
    }
    const struct HostDesc *d = (const struct HostDesc *)b->desc;
    size_t size = d ? d->size : sizeof *b;
    struct HostBlock *c = (struct HostBlock *)malloc(size);
    if (!c) return NULL;
    memcpy(c, b, size);
    __atomic_store_n(&c->flags, (f & ~(BLK_REFCOUNT_MASK | 1)) | BLK_NEEDS_FREE | 2, __ATOMIC_RELAXED);
    c->isa = g_class_malloc;
    if ((f & BLK_HAS_COPY_DISPOSE) && d && d->copy) d->copy(c, b);
    return c;
}

static void host_block_release(const void *raw)
{
    if (!raw) return;
    struct HostBlock *b = (struct HostBlock *)raw;
    int32_t f = __atomic_load_n(&b->flags, __ATOMIC_RELAXED);
    if ((f & BLK_IS_GLOBAL) || !(f & BLK_NEEDS_FREE)) return;
    int32_t nf = __atomic_sub_fetch(&b->flags, 2, __ATOMIC_RELAXED);
    if ((nf & BLK_REFCOUNT_MASK) == 0) {
        const struct HostDesc *d = (const struct HostDesc *)b->desc;
        if ((nf & BLK_HAS_COPY_DISPOSE) && d && d->dispose) d->dispose(b);
        free(b);
    }
}

static void host_block_object_assign(void *dst, const void *src, int flags)
{
    (void)flags;
    if (dst) *(void **)dst = host_block_copy(src);
}

/* The host's native global block: x * 3, no signature (the declaration says i(i)). */
static int host_block_invoke(struct HostBlock *b, int x)
{
    printf("host_block_invoke b=%p x=%d\n", (void*)b, x);
    return x * 3;
}
static const struct HostDesc g_host_desc = { 0, sizeof(struct HostBlock), NULL, NULL };
static struct HostBlock g_host_block = { NULL, BLK_IS_GLOBAL, 0, (void *)host_block_invoke, &g_host_desc };

/* host_apply(block, x): call the block the guest handed over.  The wrapper is an
   arm64 block (isa is the malloc class, invoke is the callback slot bound to the
   guest's x86 invoke). */
static int host_apply(void *block, int x)
{
    if (!block) return -1;
    struct HostBlock *b = (struct HostBlock *)block;
    int (*invoke)(void *, int) = (int (*)(void *, int))b->invoke;
    int r = invoke(block, x);
    printf("host_apply: block=%p isa=%p flags=%#x -> %d\n", block, b->isa, (unsigned)b->flags, r);
    return r;
}

static void *host_make_block(void)
{
    printf("host_make_block -> %p\n", (void*)&g_host_block);
    return &g_host_block;
}

int main(int argc, char **argv)
{
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_blk.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_block";
    setbuf(stdout, NULL);
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    setenv("OCERZ_IDENTITY", "1", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*regn)(const char *, const void *, const char *) = dlsym(h, "ocerz_android_bridge_register_named");
    int (*regdat)(const char *, const void *) = dlsym(h, "ocerz_android_bridge_register_data");
    int (*run)(const char *, int, char **, char **) = dlsym(h, "ocerz_android_run");
    if (!regn || !regdat || !run) { printf("dlsym FAIL\n"); return 1; }

    g_host_block.isa = g_class_global;
    regdat("__NSConcreteStackBlock", g_class_stack);
    regdat("__NSConcreteMallocBlock", g_class_malloc);
    regdat("__NSConcreteGlobalBlock", g_class_global);
    regn("__Block_copy", (const void *)host_block_copy, "p(p)");
    regn("__Block_release", (const void *)host_block_release, "v(p)");
    regn("__Block_object_assign", (const void *)host_block_object_assign, "v(ppi)");
    regn("_host_apply", (const void *)host_apply, "i(k{i(i)}i)");
    regn("_host_make_block", (const void *)host_make_block, "k{i(i)}()");

    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit code %d] want 32\n", rc);
    if (rc != 32) { printf("BLOCK FAIL\n"); return 1; }
    printf("BLOCK OK\n");
    return 0;
}
