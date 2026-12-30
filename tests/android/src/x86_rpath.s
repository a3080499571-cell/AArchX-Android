    .text
    .globl _start
_start:
    movq $5, %rdi
    movq $7, %rsi
    call _rp_add
    movq %rax, %rdi
    movq $0x2000001, %rax
    syscall
    hlt
