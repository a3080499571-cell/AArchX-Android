# x86_64 guest: getrusage(117) for RUSAGE_SELF (Darwin 0) -> ru_maxrss > 0.
# exit 1 if getrusage fails, 2 if ru_maxrss == 0 (struct offset 32), else 0.
    .text
    .globl _start
_start:
    subq $160, %rsp
    movq $0x2000000|117, %rax
    xorq %rdi, %rdi          # RUSAGE_SELF
    movq %rsp, %rsi
    syscall
    testq %rax, %rax
    jnz fail1
    cmpq $0, 32(%rsp)        # ru_maxrss (after two 16-byte timevals)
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
