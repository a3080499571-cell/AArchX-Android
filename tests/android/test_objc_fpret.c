/* _objc_msgSend_fpret: an ObjC method returning long double.  The fake host
   runtime answers "val" with encoding "D16@0:8" (long double) via the
   class_getInstanceMethod/method_getTypeEncoding reflection; the send must
   come back on the guest's x87 stack (3.5 as a double in ST0). */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
static char g_cls[64], g_sel[64], g_method[64];
static double rt_msgsend_ret_d(void *recv, void *sel)
{
    /* the bridge calls the host's objc_msgSend with the signature it found
       ("D16@0:8" -> D(pp)); the host side returns the double 3.5 in d0, which
       ocerz_abi_write_result pushes on the guest's x87 stack as the long
       double result */
    (void)recv; (void)sel;
    return 3.5;
}
static double rt_val_impl(void *recv, void *sel) { (void)recv; (void)sel; return 3.5; }
static void *rt_getclass(void *o) { (void)o; return g_cls; }
static void *rt_getim(void *c, void *s) { (void)c; (void)s; return g_method; }
static const char *rt_gettype(void *m) { (void)m; return "D16@0:8"; }
static void *rt_sel(const char *n) { (void)n; return g_sel; }
int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_fpret.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_objc_fpret";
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
    regn("_class_getInstanceMethod", (const void *)rt_getim, "p(pp)");
    regn("_method_getTypeEncoding", (const void *)rt_gettype, "p(p)");
    regn("_sel_registerName", (const void *)rt_sel, "p(p)");
    regn("_objc_msgSend", (const void *)rt_msgsend_ret_d, "d(pp)");
    (void)rt_val_impl;
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit %d] want 3 (long double result 3.5)\n", rc);
    return rc == 3 ? 0 : 1;
}
