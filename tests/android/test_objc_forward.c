/* Slow forwarding: a message the receiver does not implement goes through
   -methodSignatureForSelector: and -forwardInvocation: with an NSInvocation.
   The fake host runtime dispatches to the IMPs the bridge registered and
   answers method_getTypeEncoding with the fixed "v@:" (Machlator's answer).
   Guest sends [proxy calc:21]; forwardInvocation: reads the argument and sets
   the return value to 42 -> expect exit 42. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

struct FC { void *isa; void *super; char name[64]; };
struct FM { void *cls; void *sel; void *imp; };
static struct FC g_pool[32];
static int g_npool;
static struct FM g_m[64];
static int g_nm;
static char g_sel[32][64];
static int g_nsel;

static void *rt_sel(const char *n)
{
    for (int i = 0; i < g_nsel; i++)
        if (strcmp(g_sel[i], n) == 0) return g_sel[i];
    strncpy(g_sel[g_nsel], n, 63);
    return g_sel[g_nsel++];
}
static int g_pool_n(void);
static struct FC *find_class(const char *name)
{
    for (int i = 0; i < g_pool_n(); i++)
        if (strcmp(g_pool[i].name, name) == 0) return &g_pool[i];
    return NULL;
}
static int g_pool_n(void) { return g_npool; }
static void *rt_alloc(void *super, const char *name, size_t extra)
{
    (void)extra;
    if (g_npool + 2 > (int)(sizeof g_pool / sizeof g_pool[0])) return NULL;
    struct FC *meta = &g_pool[g_npool++];
    struct FC *cls = &g_pool[g_npool++];
    memset(meta, 0, sizeof *meta);
    memset(cls, 0, sizeof *cls);
    cls->isa = meta;
    cls->super = super;
    strncpy(cls->name, name ? name : "", 63);
    meta->super = super ? ((struct FC *)super)->isa : NULL;
    meta->isa = meta;
    snprintf(meta->name, sizeof meta->name, "%s meta", name ? name : "");
    return cls;
}
static void rt_reg(void *c) { (void)c; }
static int rt_addm(void *cls, void *sel, void *imp, const char *types)
{
    (void)types;
    if (g_nm >= (int)(sizeof g_m / sizeof g_m[0])) return 0;
    g_m[g_nm].cls = cls; g_m[g_nm].sel = sel; g_m[g_nm].imp = imp;
    g_nm++;
    return 1;
}
static void *rt_getclass(void *o)
{
    if ((uintptr_t)o == 0x1000) return find_class("FwdProxy");
    if (!o) return NULL;
    return *(void **)o;   /* our objects and class/metaclass records start with isa */
}
static struct FM *rt_getm(void *cls, void *sel)
{
    for (struct FC *c = cls; c; c = c->super)
        for (int i = 0; i < g_nm; i++)
            if (g_m[i].cls == c && g_m[i].sel == sel) return &g_m[i];
    return NULL;
}
static void *rt_getm_fn(void *cls, void *sel) { return rt_getm(cls, sel); }
static const char *rt_types(void *m) { (void)m; return "v@:"; }
static void *rt_getsuper(void *c) { return c ? ((struct FC *)c)->super : NULL; }
static void *rt_objcgetclass(const char *name) { return find_class(name); }
static long rt_msgsend(void *recv, void *sel, long a, long b, long c, long d)
{
    void *cls = rt_getclass(recv);
    struct FM *m = cls ? rt_getm(cls, sel) : NULL;
    if (!m) return 0;
    long (*f)(void *, void *, long, long, long, long) = (long (*)(void *, void *, long, long, long, long))m->imp;
    return f(recv, sel, a, b, c, d);
}
int main(int argc, char **argv)
{
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_fwd.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_objc_forward";
    setbuf(stdout, NULL);
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    setenv("OCERZ_IDENTITY", "1", 1);
    void *root = rt_alloc(NULL, "NSObject", 0);
    rt_sel("NSObject");
    (void)root;
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*regn)(const char *, const void *, const char *) = dlsym(h, "ocerz_android_bridge_register_named");
    int (*run)(const char *, int, char **, char **) = dlsym(h, "ocerz_android_run");
    if (!regn || !run) { printf("dlsym FAIL\n"); return 1; }
    regn("_object_getClass", (const void *)rt_getclass, "p(p)");
    regn("_class_getInstanceMethod", (const void *)rt_getm_fn, "p(pp)");
    regn("_method_getTypeEncoding", (const void *)rt_types, "p(p)");
    regn("_sel_registerName", (const void *)rt_sel, "p(p)");
    regn("_objc_allocateClassPair", (const void *)rt_alloc, "p(ppL)");
    regn("_objc_registerClassPair", (const void *)rt_reg, "v(p)");
    regn("_class_addMethod", (const void *)rt_addm, "b(pppp)");
    regn("_class_getSuperclass", (const void *)rt_getsuper, "p(p)");
    regn("_objc_getClass", (const void *)rt_objcgetclass, "p(p)");
    regn("_objc_msgSend", (const void *)rt_msgsend, "l(ppl)");
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit %d] want 42 (forwardInvocation: doubling 21)\n", rc);
    return rc == 42 ? 0 : 1;
}
