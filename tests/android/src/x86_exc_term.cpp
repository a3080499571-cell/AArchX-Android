/* std::set_terminate: a guest-installed terminate handler must run when
   std::terminate is reached (the bridge entry ANDROID_EXC_SET_TERM stores it).
   The handler exits 77; the default path ends the process with 125. */
namespace std {
using TermHandler = void (*)();
TermHandler set_terminate(TermHandler);
[[noreturn]] void terminate();
}
static void my_term()
{
    __asm__ volatile("movq $0x2000001, %rax\nmovq $77, %rdi\nsyscall\nhlt");
}
extern "C" void _start()
{
    std::set_terminate(my_term);
    std::terminate();
    __asm__ volatile("movq $0x2000001, %rax\nmovq $1, %rdi\nsyscall\nhlt");
    __builtin_unreachable();
}
