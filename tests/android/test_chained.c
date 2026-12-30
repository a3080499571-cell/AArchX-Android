/* Chained fixups: the guest executable is linked with -fixup_chains, so its
   __DATA pointers are chained rebases and its call to host_add goes through a
   chained bind.  The guest exits with host_add(2, 3) = 5 when the rebased
   pointers are right (100/200 are added for a wrong pointer). */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <dlfcn.h>
static int host_add(int a, int b) { printf("host_add(%d, %d)\n", a, b); return a + b; }
int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_ldr.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/chained/main_chained";
    setbuf(stdout, NULL);
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*run)(const char *, int, char **, char **) = dlsym(h, "ocerz_android_run");
    int (*regn)(const char *, const void *, const char *) = dlsym(h, "ocerz_android_bridge_register_named");
    int (*regdat)(const char *, const void *) = dlsym(h, "ocerz_android_bridge_register_data");
    if (!run || !regn || !regdat) { printf("dlsym FAIL\n"); return 1; }
    regn("_host_add", (const void *)host_add, "i(ii)");
    /* the guest address of its own `g` (vmaddr, main is loaded without slide) */
    regdat("_host_global", (const void *)0x100003000u);
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit %d] want 5 (host_add 2+3, chained rebases right)\n", rc);
    if (rc != 5) { printf("CHAINED FAIL\n"); return 1; }
    printf("CHAINED OK\n");
    return 0;
}
