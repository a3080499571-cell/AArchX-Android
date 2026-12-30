# main: call rebase_check() from the bundled dylib and exit with its result.
    .text
    .globl _start
_start:
    call _rebase_check
    movq %rax, %rdi
    movq $0x2000001, %rax
    syscall
    hlt
