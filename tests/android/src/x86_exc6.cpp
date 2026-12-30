/* exc6: an exception escaping a throw() function (exception-spec corner).
   Clang lowers `throw()` to a landing pad that calls std::terminate, so a
   catch(...) around the call must NOT catch it: the runtime has to reach the
   terminate bridge entry (ANDROID_EXC_TERMINATE) instead of silently letting
   the caller continue.  Exit 7 when terminate was reached (our runtime maps
   it to a fatal stop), 1 when the catch was (wrongly) entered. */
struct Tag { int v; };
static volatile int caught;

static void thrower() throw() { throw Tag{7}; }

extern "C" void _start() {
    try {
        thrower();
    } catch (...) {
        caught = 7;
    }
    asm volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt" :: "r"((long)caught) : "rax", "rdi");
    __builtin_unreachable();
}
