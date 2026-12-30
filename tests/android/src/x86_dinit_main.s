# x86_64 guest: main calls dinit_get() from libdinit.dylib; exit 42 when the
# dylib's +load (20) and static constructor (22) both ran before main.
    .text
    .globl _start
_start:
    call _dinit_get
    movq %rax, %rdi
    movq $0x2000001, %rax
    syscall
    hlt
