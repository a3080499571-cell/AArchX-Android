/* Several ocerz_android_run calls in one process, one image after another.
 *
 * The host runs one game per process, but the translator must survive a second
 * run: the stub page that the first image's imports were bound through has
 * been armed (W^X) by the JIT by then, and binding the second image's imports
 * writes it again.  Without unarming that write faults; with it, each image
 * still exits with the value it exits with on its own.
 */
#include <stdio.h>
#include <dlfcn.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_exc.so";
    const char *dir = argc > 2 ? argv[2] : "/tmp/exc";
    struct { const char *name; int want; } t[] = {
        { "exc", 7 }, { "exc2", 5 }, { "exc3", 30 }, { "exc_objc", 0x34 },
    };
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*run)(const char*, int, char**, char**) = dlsym(h, "ocerz_android_run");
    if (!run) { printf("dlsym FAIL\n"); return 1; }
    int fail = 0;
    for (size_t i = 0; i < sizeof t / sizeof t[0]; i++) {
        char p[1024];
        snprintf(p, sizeof p, "%s/x86_%s", dir, t[i].name);
        char *av[] = { p, NULL }; char *ev[] = { NULL };
        int rc = run(p, 1, av, ev);
        printf("[multi %s] exit %d want %d\n", t[i].name, rc, t[i].want);
        if (rc != t[i].want) fail = 1;
    }
    if (!fail) printf("MULTI OK\n");
    return fail;
}
