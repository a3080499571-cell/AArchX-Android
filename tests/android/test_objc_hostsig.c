/* Host-class method signature: method_getTypeEncoding answers the placeholder
   "v@:" for every host method (Machlator's runtime keeps no encodings), so
   the bridge falls back to the selector's colon count for the argument count.
   Guest sends [host calc:3 with:4]; expect 34 (3*10+4); with the old v(pp)
   signature the arguments arrive as 0 and the guest exits 0. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

static char g_cls[64], g_method[64];
static char g_sels[16][64];
static int g_nsel;
static void *rt_sel(const char *n)
{
    for (int i = 0; i < g_nsel; i++)
        if (strcmp(g_sels[i], n) == 0) return g_sels[i];
    strncpy(g_sels[g_nsel], n, 63);
    return g_sels[g_nsel++];
}
static void *rt_getclass(void *o) { (void)o; return g_cls; }
static void *rt_getm(void *cls, void *sel)
{
    if (cls == g_cls && sel == rt_sel("calc:with:")) return g_method;
    return NULL;
}
static const char *rt_types(void *m) { (void)m; return "v@:"; }
static long rt_msgsend(void *recv, void *sel, long a, long b)
{
    (void)recv; (void)sel;
    printf("host msgsend a=%ld b=%ld\n", a, b);
    return a * 10 + b;
}
int main(int argc, char **argv)
{
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_hostsig.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_objc_hostsig";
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
    regn("_objc_msgSend", (const void *)rt_msgsend, "l(ppll)");
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit %d] want 34 (host method signature from selector colons)\n", rc);
    return rc == 34 ? 0 : 1;
}
