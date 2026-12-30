/* Foreign exception through _Unwind_RaiseException: the unwind header's
   exception_class is not C++'s and there is no type_info, so catch(int) must
   NOT match and catch(...) must.  Exit 42 when catch(...) ran, 2 when catch(int)
   ran, 1 when the raise returned without a handler. */
struct UwException {
    unsigned long exception_class;
    void (*exception_cleanup)(void);
    unsigned long private_1, private_2;
};
extern "C" int _Unwind_RaiseException(UwException *);
static volatile int g_caught;

static void thrower()
{
    UwException ue;
    ue.exception_class = 0x666f726569676e00ul;   /* "foreign\0" */
    ue.exception_cleanup = 0;
    ue.private_1 = 0;
    ue.private_2 = 0;
    int rc = _Unwind_RaiseException(&ue);
    if (rc == 5)
        g_caught = 1;      /* _URC_END_OF_STACK: no handler */
}

extern "C" void _start()
{
    try {
        thrower();
    } catch (int) {
        g_caught = 2;
    } catch (...) {
        g_caught = 42;
    }
    __asm__ volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt"
                     :: "r"((long)g_caught) : "rax", "rdi");
    __builtin_unreachable();
}
