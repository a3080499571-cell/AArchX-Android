/*
 * Coupling self-check: the x86_64 guest imports 600 distinct host functions
 * (_host_0 .. _host_599) and calls _host_500 from its entry.  Every import must
 * be bound to a host stub through the bridge + android_imports.c; the old
 * 256-stub page stopped binding after 256 and left the rest on __stub_helper
 * (-> [dyld_stub_binder]=0 -> rip 0, the Hue crash).
 *
 * The guest exits with host_val(7) = 8.
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

static int64_t host_val(int64_t x) { return x + 1; }

int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_so.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_many_imp";
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*reg)(const char*, const void*, const char*) =
        (int (*)(const char*, const void*, const char*))dlsym(h, "ocerz_android_bridge_register_named");
    int (*run)(const char*, int, char**, char**) =
        (int (*)(const char*, int, char**, char**))dlsym(h, "ocerz_android_run");
    if (!reg || !run) { printf("missing symbol\n"); return 2; }
    for (int i = 0; i < 600; i++) {
        char name[32];
        snprintf(name, sizeof name, "_host_%d", i);
        int n = reg(name, (const void *)host_val, "l(l)");
        if (n < 0) { printf("register %s FAIL\n", name); return 3; }
    }
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit code %d] (want 8 = 7+1 from _host_500)\n", rc);
    if (rc != 8) { printf("MANY IMPORTS FAIL\n"); return 1; }
    printf("MANY IMPORTS OK\n");
    return 0;
}
