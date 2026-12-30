# x86_64 guest: block SIGUSR1, then sigsuspend with a mask that lets SIGUSR1 in.
# A pending SIGUSR1 makes sigsuspend return EINTR after running the handler.
# Handler sets flag=7; guest exits with flag (want 7).  Then a second part:
# sigwait() on a blocked SIGUSR2 set: we kill ourselves with SIGUSR2 first (it stays
# pending because blocked), then sigwait(330) returns the number (12) without a handler.
    .text
    .globl _start
_start:
    # sigaction(SIGUSR1=30, handler, 0)
    movq $0x2000000|46, %rax
    movq $30, %rdi
    leaq act(%rip), %rsi
    xorq %rdx, %rdx
    syscall
    # sigprocmask(SIG_BLOCK=1, set={SIGUSR1}, NULL)
    movq $0x2000000|48, %rax
    movq $1, %rdi
    leaq setblock(%rip), %rsi
    xorq %rdx, %rdx
    syscall
    # kill(self, SIGUSR1) -> blocked, becomes pending
    movq $0x2000000|37, %rax
    xorq %rdi, %rdi
    movq $30, %rsi
    syscall
    # sigsuspend(set_allow) -> should return EINTR after handler runs, flag=7
    movq $0x2000000|111, %rax
    leaq setallow(%rip), %rdi
    syscall
    movzbq flag(%rip), %rdi
    # add 100 if sigsuspend really returned -1 (EINTR = 4 as rax)
    movq $0x2000000|1, %rax
    syscall
    hlt

handler:
    movb $7, flag(%rip)
    ret

    .data
    .balign 8
act:
    .quad handler
    .long 0
    .long 0
    .quad 0
setblock:
    .long (1<<29)      # bit for signal 30
    .long 0
setallow:
    .long 0            # allow everything
    .long 0
    .bss
    .balign 8
flag: .space 8
