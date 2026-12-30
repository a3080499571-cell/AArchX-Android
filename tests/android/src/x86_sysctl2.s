# x86_64 guest: sysctl(202) for hw.machine (6,1) -> expects a non-empty string
# and hw.pagesize (6,7) -> a positive int.  exit 1 if hw.machine fails/empty,
# 2 if pagesize fails or is 0, else 0.
    .text
    .globl _start
_start:
    subq $256, %rsp
    # sysctl({6,1}, 2, buf, &len, NULL, 0)
    movl $6, 0(%rsp)
    movl $1, 4(%rsp)
    movq $64, 8(%rsp)          # len = 64
    movq $0x2000000|202, %rax
    leaq 0(%rsp), %rdi          # name
    movq $2, %rsi               # namelen
    leaq 16(%rsp), %rdx         # oldp = buf
    leaq 8(%rsp), %r10          # oldlenp
    xorq %r8, %r8               # newp = NULL
    xorq %r9, %r9               # newlen = 0
    syscall
    testq %rax, %rax
    jnz fail1
    cmpb $0, 16(%rsp)
    je fail1

    # sysctl({6,7}, 2, &int, &len)
    movl $6, 0(%rsp)
    movl $7, 4(%rsp)
    movq $4, 8(%rsp)
    movq $0x2000000|202, %rax
    leaq 0(%rsp), %rdi
    movq $2, %rsi
    leaq 80(%rsp), %rdx
    leaq 8(%rsp), %r10
    xorq %r8, %r8
    xorq %r9, %r9
    syscall
    testq %rax, %rax
    jnz fail2
    cmpl $0, 80(%rsp)
    je fail2

    xorq %rdi, %rdi
    movq $0x2000000|1, %rax
    syscall
    hlt
fail1: movq $1, %rdi; jmp exit
fail2: movq $2, %rdi
exit:
    movq $0x2000000|1, %rax
    syscall
    hlt
