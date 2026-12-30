# x86_64 guest: main installs a SIGUSR1 handler, creates a thread with bsdthread_create
# (arg = the thread's own pthread_t block).  The child calls __pthread_kill(its own
# block, SIGUSR1): the self path with a real pthread_t.  Handler sets flag=9; the child
# then sets done; main exits with flag (want 9).
    .text
    .globl _start
_start:
    movq $0x2000000|46, %rax      # sigaction(SIGUSR1=30, handler)
    movq $30, %rdi
    leaq act(%rip), %rsi
    xorq %rdx, %rdx
    syscall
    movq $0x2000000, %rax
    addq $366, %rax               # bsdthread_register(thr_start)
    leaq thr_start(%rip), %rdi
    xorq %rsi, %rsi
    syscall
    movq $0x2000000, %rax
    addq $360, %rax               # bsdthread_create(func=thr_entry, arg=pth_blk, ...)
    leaq thr_entry(%rip), %rdi
    leaq pth_blk(%rip), %rsi
    leaq stack_top(%rip), %rdx
    leaq pth_blk(%rip), %r10
    xorq %r8, %r8
    syscall
1:  movzbq done(%rip), %r9
    testq %r9, %r9
    jz 1b
    movzbq flag(%rip), %rdi
    movq $0x2000000|1, %rax
    syscall
    hlt

thr_start:
    movq %rcx, %rdi              # Darwin: func(funarg); rdi = funarg
    call *%rdx
    movq $0x2000000, %rax
    addq $361, %rax
    xorq %rdi, %rdi
    syscall
    hlt

thr_entry:
    # rdi = funarg = own pthread_t block
    movq $0x2000000, %rax
    addq $328, %rax              # __pthread_kill(own pth, SIGUSR1)
    movq $30, %rsi
    syscall
    movb $1, done(%rip)
    ret

handler:
    movb $9, flag(%rip)
    ret

    .data
    .balign 8
act:
    .quad handler
    .long 0
    .long 0
    .quad 0
    .bss
    .balign 8
flag: .space 8
done: .space 8
pth_blk: .space 2048
stack_buf: .space 65536
stack_top: .space 8
