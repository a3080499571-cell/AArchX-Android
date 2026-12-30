/* Guest class method signature: the host runtime's method_getTypeEncoding is
   the fixed "v@:" (Machlator's answer), so the bridge must take the encoding
   remembered at class registration.  Guest sends [obj add:5] -> expect 8
   (5+3); with the wrong v(pp) signature the argument arrives as 0 and the
   guest exits 3. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

struct FC { char name[64]; void *super; };
struct FM { void *cls; void *sel; void *imp; };
static struct FC g_cls[8];
static int g_ncls;
static struct FM g_m[16];
static int g_nm;
static char g_sel[16][64];
static int g_nsel;

static void *rt_sel(const char *n)
{
    for (int i = 0; i < g_nsel; i++)
        if (strcmp(g_sel[i], n) == 0) return g_sel[i];
    strncpy(g_sel[g_nsel], n, 63);
    return g_sel[g_nsel++];
}
static void *rt_alloc(void *sup, const char *name, size_t extra)
{
    (void)extra;
    struct FC *c = &g_cls[g_ncls++];
    memset(c, 0, sizeof *c);
    strncpy(c->name, name ? name : "", 63);
    c->super = sup;
    return c;
}
static void rt_reg(void *c) { (void)c; }
static int rt_addm(void *cls, void *sel, void *imp, const char *types)
{
    (void)types;
    struct FM *m = &g_m[g_nm++];
    m->cls = cls; m->sel = sel; m->imp = imp;
    return 1;
}
static void *rt_getclass(void *o)
{
    if ((uintptr_t)o == 0x1000 && g_ncls > 0) return &g_cls[0];
    return NULL;
}
static void *rt_getm(void *cls, void *sel)
{
    for (int i = 0; i < g_nm; i++)
        if (g_m[i].cls == cls && g_m[i].sel == sel) return &g_m[i];
    return NULL;
}
static const char *rt_types(void *m) { (void)m; return "v@:"; }   /* what Machlator answers */
static long rt_msgsend(void *recv, void *sel, long a)
{
    void *cls = rt_getclass(recv);
    void *m = rt_getm(cls, sel);
    if (!m) return 0;
    long (*f)(void *, void *, long) = (long (*)(void *, void *, long))((struct FM *)m)->imp;
    return f(recv, sel, a);
}
int main(int argc, char **argv)
{
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_osig.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_objc_sig";
    setbuf(stdout, NULL);
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    setenv("OCERZ_IDENTITY", "1", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*regn)(const char *, const void *, const char *) = dlsym(h, "ocerz_android_bridge_register_named");
    int (*run)(const char *, int, char **, char **) = dlsym(h, "ocerz_android_run");
    if (!regn || !run) { printf("dlsym FAIL\n"); return 1; }
    regn("_object_getClass", (const void *)rt_getclass, "p(p)");
    regn("_class_getInstanceMethod", (const void *)rt_getm, "p(pp)");
    regn("_method_getTypeEncoding", (const void *)rt_types, "p(p)");
    regn("_sel_registerName", (const void *)rt_sel, "p(p)");
    regn("_objc_allocateClassPair", (const void *)rt_alloc, "p(ppL)");
    regn("_objc_registerClassPair", (const void *)rt_reg, "v(p)");
    regn("_class_addMethod", (const void *)rt_addm, "b(pppp)");
    regn("_objc_msgSend", (const void *)rt_msgsend, "l(ppl)");
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit %d] want 8 (add:5 with signature from the registrar cache)\n", rc);
    return rc == 8 ? 0 : 1;
}
