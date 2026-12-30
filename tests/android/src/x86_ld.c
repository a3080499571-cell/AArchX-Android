/* x86_64 guest: call a bridged host function that takes and returns a long
   double (class D).  host_ld(x) returns x + 1.0L; compared in long double
   arithmetic here so the x87 conversion path is not mixed in. */
extern long double host_ld(long double x);
extern void _start(void);
void _start(void)
{
    long double r = host_ld(3.5L);
    long v = (r > 4.4L && r < 4.6L) ? 4 : 9;
    __asm__ volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt"
                     :: "r"(v) : "rax", "rdi");
    __builtin_unreachable();
}
