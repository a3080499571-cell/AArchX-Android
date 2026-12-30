#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <dlfcn.h>
struct Aarch64VaList { void *stack; void *gr_top; void *vr_top; int gr_offs; int vr_offs; };
int host_printf(const char *fmt, ...);
extern int host_printf_impl(const char *fmt, void *stk);
__asm__(".text\n.globl host_printf\n.type host_printf, %function\nhost_printf:\n  mov x1, sp\n  b host_printf_impl\n");
int host_printf_impl(const char *fmt, void *stk){
    struct Aarch64VaList v = { stk, NULL, NULL, 0, 0 };
    va_list ap; memcpy(&ap, &v, sizeof ap);
    int n = vprintf(fmt, ap); fflush(stdout); return n;
}
static int host_clock_gettime(int clk, struct timespec *ts){ (void)clk; return clock_gettime(CLOCK_REALTIME, ts); }
int main(int argc, char **argv){
    const char *so = argv[1], *img = argv[2];
    setenv("OCERZ_JIT_CODE_KB","65536",1); setenv("OCERZ_TCACHE","off",1);
    void *h = dlopen(so, RTLD_NOW|RTLD_LOCAL); if(!h){printf("dlopen FAIL: %s\n", dlerror());return 1;}
    int (*regn)(const char*,const void*,const char*) = dlsym(h,"ocerz_android_bridge_register_named");
    int (*regv)(const char*,const void*,const char*,int) = dlsym(h,"ocerz_android_bridge_register_variadic");
    int (*run)(const char*,int,char**,char**) = dlsym(h,"ocerz_android_run");
    if(!regn||!regv||!run){printf("dlsym FAIL\n");return 1;}
    regn("_clock_gettime",(const void*)host_clock_gettime,"i(ip)");
    regv("_printf",(const void*)host_printf,"i(p)",2);
    char *av[16]; int k=0; av[k++]=(char*)img;
    for(int i=3;i<argc && k<15;i++) av[k++]=argv[i];
    av[k]=NULL;
    char *ev[]={NULL};
    int rc = run(img,k,av,ev);
    fprintf(stderr,"[guest exit %d]\n", rc);
    return 0;
}
