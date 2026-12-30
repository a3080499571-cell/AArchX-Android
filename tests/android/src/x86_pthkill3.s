# x86_64 guest: main installs SIGUSR1 handler, creates a thread with bsdthread_create
# (its pthread_t comes back in rax), then main calls __pthread_kill(that pth, SIGUSR1).
# The child's handler sets flag=9; the child sets done=1 and terminates; main waits for
# done then exits with flag (want 9).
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
    addq $360, %rax               # bsdthread_create(func=thr_entry, arg=0, stack, pth_blk, 0)
    leaq thr_entry(%rip), %rdi
    xorq %rsi, %rsi
    leaq stack_top(%rip), %rdx
    leaq pth_blk(%rip), %r10
    xorq %r8, %r8
    syscall
    movq %rax, %rbx               # child pth
    # wait until the child is running (child sets started=1)
1:  movzbq started(%rip), %r9
    testq %r9, %r9
    jz 1b
    # __pthread_kill(child pth, SIGUSR1)
    movq $0x2000000, %rax
    addq $328, %rax
    movq %rbx, %rdi
    movq $30, %rsi
    syscall
    # wait for the child to finish
2:  movzbq done(%rip), %r9
    testq %r9, %r9
    jz 2b
    movzbq flag(%rip), %rdi
    movq $0x2000000|1, %rax
    syscall
    hlt

thr_start:
    pushq %rcx
    call *%rdx
    movq $0x2000000, %rax
    addq $361, %rax
    xorq %rdi, %rdi
    syscall
    hlt

thr_entry:
    movb $1, started(%rip)
    # Wait for the handler's flag; the loop makes a syscall each round so the
    # emulator's per-step signal check runs (a tight JIT loop would never leave
    # the translated block).
3:  movzbq flag(%rip), %r9
    testq %r9, %r9
    jnz 4f
    movq $0x2000000|6, %rax
    movq $-1, %rdi
    syscall
    jmp 3b
4:  movb $1, done(%rip)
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
started: .space 8
done: .space 8
pth_blk: .space 2048
stack_buf: .space 65536
stack_top: .space 8
