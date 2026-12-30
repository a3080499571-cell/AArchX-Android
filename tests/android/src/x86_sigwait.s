# x86_64 guest: block SIGUSR2 (31), kill self with it -> pending, then sigwait(330)
# on that set: returns the signal number in *sigp (want 31) and 0 as the syscall result.
# exit with the number read back (want 31).
    .text
    .globl _start
_start:
    # sigprocmask(SIG_BLOCK, set={SIGUSR2}, NULL)
    movq $0x2000000|48, %rax
    movq $1, %rdi
    leaq setb(%rip), %rsi
    xorq %rdx, %rdx
    syscall
    # kill(self, SIGUSR2=31)
    movq $0x2000000|37, %rax
    xorq %rdi, %rdi
    movq $31, %rsi
    syscall
    # sigwait(set, &out)
    movq $0x2000000|330, %rax
    leaq setb(%rip), %rdi
    leaq out(%rip), %rsi
    syscall
    movl out(%rip), %edi
    movq $0x2000000|1, %rax
    syscall
    hlt
    .data
    .balign 4
setb: .long (1<<30)      # bit for signal 31
      .long 0
    .bss
    .balign 8
out: .space 8
