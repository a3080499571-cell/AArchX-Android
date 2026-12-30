/* x86_64 guest: slow forwarding (forwardInvocation:).  FwdProxy does not
   implement -calc:; -methodSignatureForSelector: answers the signature for
   "q24@0:8q16" and -forwardInvocation: reads argument 2 (x) and sets the
   return value to x*2.  [proxy calc:21] must answer 42. */
__attribute__((objc_root_class))
@interface FwdProxy {
    Class isa;
}
- (long)calc:(long)x;
@end
@interface NSMethodSignature {
    Class isa;
}
+ (NSMethodSignature *)signatureWithObjCTypes:(const char *)types;
@end
@interface NSInvocation {
    Class isa;
}
- (void)getArgument:(void *)buf atIndex:(unsigned long)idx;
- (void)setReturnValue:(const void *)buf;
@end

@implementation FwdProxy
- (NSMethodSignature *)methodSignatureForSelector:(SEL)sel
{
    (void)sel;
    return [NSMethodSignature signatureWithObjCTypes:"q24@0:8q16"];
}
- (void)forwardInvocation:(NSInvocation *)inv
{
    long v = 0;
    [inv getArgument:&v atIndex:2];
    long out = v * 2;
    [inv setReturnValue:&out];
}
@end

extern void *sel_registerName(const char *);
extern long objc_msgSend(void *, void *, long);

void start(void)
{
    long r = objc_msgSend((void *)0x1000, sel_registerName("calc:"), 21);
    __asm__ volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt"
                     :: "r"(r) : "rax", "rdi");
    __builtin_unreachable();
}
