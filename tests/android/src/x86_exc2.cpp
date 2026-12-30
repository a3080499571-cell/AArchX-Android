extern "C" int printf(const char *, ...);
struct G { static int live; int n; G(int n):n(n){live++;} ~G(){ live--; } };
int G::live = 0;
struct E { int code; };
static void __attribute__((noinline)) inner() { G g(1); throw E{5}; }
static void __attribute__((noinline)) outer() { G g(2); inner(); }
extern "C" void _start() {
    int r = 0, live = -1;
    try { outer(); } catch (const E &e) { r = e.code; live = G::live; }
    asm volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt" :: "r"((long)(r + live*10)) : "rax", "rdi");
    __builtin_unreachable();
}
