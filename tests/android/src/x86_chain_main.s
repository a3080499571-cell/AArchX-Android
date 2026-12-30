# x86_64 guest: main -> libmid.dylib -> libleaf.dylib (two-level dependency).
# mid_compute(10,20) = leaf_add(10,20)+1 = 10+20+100+1 = 131.
    .text
    .globl _start
_start:
    movq $10, %rdi
    movq $20, %rsi
    call _mid_compute
    movq %rax, %rdi
    movq $0x2000001, %rax
    syscall
    hlt
