# Entry for x86_block: call main, then exit(rax) through the Darwin exit syscall.
    .text
    .globl _start
_start:
    call _main
    movq %rax, %rdi
    movq $0x2000001, %rax
    syscall
    hlt
