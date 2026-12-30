/* Disk translation cache and loop benchmark runner (Android).
     test_cache <libocerz.so> <guest-image>
   The environment is inherited:
     OCERZ_IDENTITY=1           identity memory: guest_base == 0, which is what
                                lets the cache keep records by guest address
     OCERZ_TCACHE=off           baseline without the disk cache
     OCERZ_TCACHE_DIR=<dir>     the store; the same dir across runs gives the
     OCERZ_TCACHE_LOG=<file>    hit/miss counters in the log's TCACHE lines
   Prints the wall time of ocerz_android_run and the guest's exit code. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <dlfcn.h>
static double now_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}
int main(int argc, char **argv)
{
    if (argc < 3) {
        printf("usage: test_cache <libocerz.so> <guest-image>\n");
        return 2;
    }
    setbuf(stdout, NULL);
    void *h = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 2; }
    int (*run)(const char *, int, char **, char **) = dlsym(h, "ocerz_android_run");
    if (!run) { printf("dlsym FAIL: ocerz_android_run\n"); return 2; }
    char *av[] = { argv[2], NULL };
    char *ev[] = { NULL };
    double t0 = now_ms();
    int rc = run(argv[2], 1, av, ev);
    double t1 = now_ms();
    printf("CACHE-BENCH rc=%d ms=%.2f\n", rc, t1 - t0);
    return rc >= 0 ? 0 : 1;
}
