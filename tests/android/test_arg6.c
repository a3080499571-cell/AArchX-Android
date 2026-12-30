/* Regression: a bridged host function with six integer arguments (the 4th is
 * rcx, which the x86 `syscall` instruction overwrites with the return address).
 * The import stub saves rcx in r10 and the bridge reads it back; want 1+2+3+4+5+6
 * = 21 as the guest's exit code. */
#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>

static long host_sum6(long a, long b, long c, long d, long e, long f)
{
    printf("host_sum6(%ld,%ld,%ld,%ld,%ld,%ld)\n", a, b, c, d, e, f);
    return a + b + c + d + e + f;
}

int main(int argc, char **argv)
{
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_arg6.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_arg6";
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    if (argc > 3) setenv("OCERZ_TCACHE", "off", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*regn)(const char *, const void *, const char *) = dlsym(h, "ocerz_android_bridge_register_named");
    int (*run)(const char *, int, char **, char **) = dlsym(h, "ocerz_android_run");
    if (!regn || !run) { printf("dlsym FAIL\n"); return 1; }
    regn("_host_sum6", (const void *)host_sum6, "l(llllll)");
    char *av[] = { (char *)img, NULL }; char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[arg6 exit %d] want 21\n", rc);
    return rc == 21 ? 0 : 1;
}
