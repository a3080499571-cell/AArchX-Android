/* x86_64 guest: a class with a +load method that sets a flag, and main that
   reads the flag.  The host runtime never calls +load for this image (it was
   not loaded by dyld), so the class registrar has to run it: exit 42 when the
   +load ran before main, 1 when it did not. */
__attribute__((objc_root_class))
@interface TagusLoad {
    Class isa;
}
+ (void)load;
@end
static long g_loaded;
@implementation TagusLoad
+ (void)load { g_loaded = 42; }
@end
extern void _start(void);
void _start(void)
{
    long v = g_loaded == 42 ? 42 : 1;
    __asm__ volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt"
                     :: "r"(v) : "rax", "rdi");
    __builtin_unreachable();
}
