extern "C" int printf(const char *, ...);
struct A { int a; }; struct B { int b; };
static void __attribute__((noinline)) f(int k) {
    if (k == 1) throw B{9};
    if (k == 2) { try { throw 3; } catch (int x) { throw; } }
    throw A{4};
}
extern "C" void _start() {
    int r = 0;
    try { f(1); } catch (const A &) { r |= 1; } catch (const B &b) { r |= 2 | (b.b == 9 ? 4 : 0); }
    try { f(2); } catch (int x) { r |= (x == 3 ? 8 : 0); }
    try { f(3); } catch (...) { r |= 16; }
    asm volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt" :: "r"((long)r) : "rax", "rdi");
    __builtin_unreachable();
}
