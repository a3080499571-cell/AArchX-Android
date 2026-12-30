/* Foreign exception (_Unwind_RaiseException with a non-C++ class): catch(int)
   must not match, catch(...) must.  Expect exit 42. */
#include <stdio.h>
#include <stdint.h>
#include <dlfcn.h>
#include <stdlib.h>
int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_exc3.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_exc_foreign";
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*run)(const char*, int, char**, char**) = dlsym(h, "ocerz_android_run");
    if (!run) { printf("dlsym FAIL\n"); return 1; }
    char *av[] = { (char*)img, NULL }; char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit %d] want 42 (foreign exception caught by catch(...))\n", rc);
    return rc == 42 ? 0 : 1;
}
