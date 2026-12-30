/* x86_64 guest: a message to a host-class object (not a guest class) whose
   host runtime answers method_getTypeEncoding with the placeholder "v@:"
   (Machlator's fixed answer).  The bridge must derive the argument count from
   the selector (2 colons -> 2 args): objc_msgSend(obj, "calc:with:", 3, 4)
   must reach the host method with 3 and 4 and get 34 back (3*10+4). */
extern void *sel_registerName(const char *);
extern long objc_msgSend(void *, void *, long, long);

void start(void)
{
    long r = objc_msgSend((void *)0x1000, sel_registerName("calc:with:"), 3, 4);
    __asm__ volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt"
                     :: "r"(r) : "rax", "rdi");
    __builtin_unreachable();
}
