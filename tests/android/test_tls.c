/* TLS/TLV: the guest's __thread variables (__thread_data template, __thread_bss
   zero fill) are reached through their TLV descriptors; the loader gives the
   descriptors a per-thread accessor and the template is copied on first use. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <dlfcn.h>
int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_ldr.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/tls/main_tls";
    setbuf(stdout, NULL);
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*run)(const char *, int, char **, char **) = dlsym(h, "ocerz_android_run");
    if (!run) { printf("dlsym FAIL\n"); return 1; }
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit %d] want 42 (TLS template + bss + writes)\n", rc);
    if (rc != 42) { printf("TLS FAIL\n"); return 1; }
    printf("TLS OK\n");
    return 0;
}
