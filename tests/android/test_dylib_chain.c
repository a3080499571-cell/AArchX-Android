/* Two-level dylib dependency: main -> libmid.dylib -> libleaf.dylib.
   mid_compute calls leaf_add (defined only in the leaf, which main does not name),
   so the loader must recurse through mid's own LC_LOAD_DYLIB.  Want exit 131
   (10 + 20 + 100 + 1). */
#include <stdio.h>
#include <stdint.h>
#include <dlfcn.h>
#include <stdlib.h>
int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_dylibrec.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/chaintest/main_chain";
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*run)(const char*, int, char**, char**) = dlsym(h, "ocerz_android_run");
    int (*dcount)(void) = dlsym(h, "ocerz_android_dylib_count");
    if (!run) { printf("dlsym FAIL\n"); return 1; }
    char *av[] = { (char*)img, NULL }; char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit %d] want 131 (mid->leaf chain) dylibs=%d\n", rc, dcount ? dcount() : -1);
    return rc == 131 ? 0 : 1;
}
