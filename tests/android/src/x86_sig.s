# x86_64 guest: install a SIGUSR1 handler with sigaction(46), then kill(self, SIGUSR1).
# The handler sets a flag (in .bss) and returns; the guest then exits with the flag's
# value (want 42 if the handler ran, 0 if it did not).
# Darwin struct sigaction (x86_64): handler(8), mask(4), flags(4), tramp(8).
    .text
    .globl _start
_start:
    # sigaction(SIGUSR1=30, &act, NULL)
    movq $0x2000000|46, %rax
    movq $30, %rdi
    leaq act(%rip), %rsi
    xorq %rdx, %rdx
    syscall
    # kill(getpid(), SIGUSR1) -- pid: use 0 (self)
    movq $0x2000000|37, %rax
    xorq %rdi, %rdi
    movq $30, %rsi
    syscall
    # after the handler returns (sigreturn restores rip to here), exit with flag
    movzbq flag(%rip), %rdi
    movq $0x2000000|1, %rax
    syscall
    hlt

    # the handler: (%dil = sig) set flag = 42, return
handler:
    movb $42, flag(%rip)
    ret

    .data
    .balign 8
act:
    .quad handler       # sa_handler
    .long 0             # sa_mask
    .long 0             # sa_flags
    .quad 0             # sa_tramp (we let the runtime fill it)
    .space 8

    .bss
    .balign 8
flag: .space 8
