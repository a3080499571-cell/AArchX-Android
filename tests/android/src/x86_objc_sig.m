/* x86_64 guest: a guest class method with an argument, sent through
   objc_msgSend from the guest.  Host runtime's method_getTypeEncoding is
   faked to answer the fixed "v@:" (what Machlator's runtime does), so only the
   encoding remembered at class registration gives the real signature
   l(ppl): objc_msgSend(obj, "add:", 5) must reach -add: with 5 and exit 8. */
__attribute__((objc_root_class))
@interface SigObj {
    Class isa;
}
- (long)add:(long)x;
@end
@implementation SigObj
- (long)add:(long)x { return x + 3; }
@end

extern void *sel_registerName(const char *);
extern long objc_msgSend(void *, void *, long);

void start(void)
{
    void *sel = sel_registerName("add:");
    long r = objc_msgSend((void *)0x1000, sel, 5);
    __asm__ volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt"
                     :: "r"(r) : "rax", "rdi");
    __builtin_unreachable();
}
