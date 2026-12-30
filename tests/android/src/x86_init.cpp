/* x86_64 guest: a C++ static constructor (__attribute__((constructor)), which
   the compiler puts in __mod_init_func).  It must run before _start; exit 42
   when it did, 1 when it did not. */
static volatile int g_v;
__attribute__((constructor)) static void set_it(void) { g_v = 42; }
extern "C" void _start(void) {
    int rc = (g_v == 42) ? 42 : 1;
    asm volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt" :: "r"((long)rc) : "rax", "rdi");
    __builtin_unreachable();
}
