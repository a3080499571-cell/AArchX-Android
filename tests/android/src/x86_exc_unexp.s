# x86_64 guest: call __cxa_call_unexpected with no active exception.  The
# bridge entry (ANDROID_EXC_UNEXPECTED) rethrows what is active and, with
# nothing active, stops the program (OCERZ_STEP_FATAL -> exit 125).  Without
# the entry the import would fall into an empty stub and return, and the guest
# would exit 3 (its "made it back" path).
    .text
    .globl _start
_start:
    callq ___cxa_call_unexpected
    movq $3, %rdi
    movq $0x2000001, %rax
    syscall
    hlt
