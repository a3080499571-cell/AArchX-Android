/* A dylib's Objective-C +load and C++ static constructor must run before main
   (dependency first).  libdinit.dylib's +load sets 20 and its constructor sets
   22; dinit_get() returns 42 only when both ran.  Wants exit 42. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
static char g_cls[64], g_meta[64], g_sel[64], g_ns[64], g_nsmeta[64], g_cache[64];
static void *rt_alloc(void *sup, const char *name, size_t extra) { (void)sup; (void)extra; (void)name; return g_cls; }
static void rt_reg(void *c) { (void)c; }
static int rt_addm(void *c, void *s, void *imp, const char *t) { (void)c; (void)s; (void)imp; (void)t; return 1; }
static void *rt_sel(const char *n) { (void)n; return g_sel; }
static void *rt_getclass(void *o) { (void)o; return g_meta; }
static void *rt_getim(void *c, void *s) { (void)c; (void)s; return NULL; }
static const char *rt_gettype(void *m) { (void)m; return ""; }
int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_dinit.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/dinittest/main_dinit";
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
    regn("_object_getClass", (const void *)rt_getclass, "p(p)");
    regn("_class_getInstanceMethod", (const void *)rt_getim, "p(pp)");
    regn("_method_getTypeEncoding", (const void *)rt_gettype, "p(p)");
    regn("_sel_registerName", (const void *)rt_sel, "p(p)");
    regn("_objc_allocateClassPair", (const void *)rt_alloc, "p(ppL)");
    regn("_objc_registerClassPair", (const void *)rt_reg, "v(p)");
    regn("_class_addMethod", (const void *)rt_addm, "b(pppp)");
    regdat("_OBJC_CLASS_$_NSObject", (const void *)g_ns);
    regdat("_OBJC_METACLASS_$_NSObject", (const void *)g_nsmeta);
    regdat("__objc_empty_cache", (const void *)g_cache);
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit code %d] want 42 (dylib +load + ctor)\n", rc);
    return rc == 42 ? 0 : 1;
}
