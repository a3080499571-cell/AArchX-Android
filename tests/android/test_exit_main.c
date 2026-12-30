/* main returning goes through the host bridge's `_exit` entry (Machlator's
   exit() shim, which runs the __cxa_atexit handlers) when one is registered.
   The fake registers one that prints "EXIT SHIM 7" and ends the test. */
#include <stdio.h>
#include <dlfcn.h>
#include <stdlib.h>
#include <unistd.h>
static void rt_exit(long code)
{
    printf("EXIT SHIM %ld\n", code);
    fflush(stdout);
    _exit(0);
}
int main(int argc, char **argv)
{
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_exit.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_exit_main";
    setbuf(stdout, NULL);
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*regn)(const char *, const void *, const char *) = dlsym(h, "ocerz_android_bridge_register_named");
    int (*run)(const char *, int, char **, char **) = dlsym(h, "ocerz_android_run");
    if (!regn || !run) { printf("dlsym FAIL\n"); return 1; }
    regn("_exit", (const void *)rt_exit, "v(l)");
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[result %d] _exit shim was NOT called\n", rc);
    return 1;
}
