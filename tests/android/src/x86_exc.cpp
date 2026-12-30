extern "C" int printf(const char *, ...);
struct E { int code; };
static void __attribute__((noinline)) deep(int n) {
    if (n == 0) throw E{7};
    deep(n - 1);
}
extern "C" void _start() {
    int r = 0;
    try { deep(3); } catch (const E &e) { r = e.code; } catch (...) { r = 99; }
    asm volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt" :: "r"((long)r) : "rax", "rdi");
    __builtin_unreachable();
}
