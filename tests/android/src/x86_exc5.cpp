extern "C" int printf(const char *, ...);
struct Base { int b; };
struct Derived : Base { int d; };
struct Other { int o; };
static void __attribute__((noinline)) f() { throw Derived{1, 2}; }
extern "C" void _start() {
    int r = 0;
    try { f(); }
    catch (const Other &) { r = 1; }
    catch (const Base &b) { r = 2 + (b.b == 1 ? 4 : 0); }
    asm volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt" :: "r"((long)r) : "rax", "rdi");
    __builtin_unreachable();
}
