/* Rebase: a bundled dylib holds internal pointers (classic LC_DYLD_INFO rebase
   opcodes).  The loader maps the dylib at a chosen region and must add its
   slide to those pointers; rebase_check() returns 0 when they are right. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <dlfcn.h>
int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_ldr.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/rebase_dylib/main_rebase";
    setbuf(stdout, NULL);
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*run)(const char *, int, char **, char **) = dlsym(h, "ocerz_android_run");
    int (*dcount)(void) = dlsym(h, "ocerz_android_dylib_count");
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit %d] want 42 (rebase of the dylib's pointers)  dylibs=%d\n", rc, dcount ? dcount() : -1);
    if (rc != 42) { printf("REBASE FAIL\n"); return 1; }
    printf("REBASE OK\n");
    return 0;
}
