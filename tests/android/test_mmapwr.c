#include <stdio.h>
#include <stdint.h>
#include <dlfcn.h>
#include <stdlib.h>
int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_sel.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_mmapwr";
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    FILE *f = fopen("/tmp/x86_mmwr.txt", "wb");
    fputs("ABCdef", f); fclose(f);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*run)(const char*, int, char**, char**) = dlsym(h, "ocerz_android_run");
    char *av[] = { (char*)img, NULL }; char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    int b = -1;
    FILE *g = fopen("/tmp/x86_mmwr.txt", "rb");
    if (g) { b = fgetc(g); fclose(g); }
    printf("[exit %d] want 90 (0x5a); file byte 0 = %d want 90\n", rc, b);
    return (rc == 90 && b == 90) ? 0 : 1;
}
