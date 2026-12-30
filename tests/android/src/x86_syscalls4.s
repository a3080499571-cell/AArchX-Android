# x86_64 guest: select(93) on fd 1 (write) with a zero timeout.
#   screen = { fd 1 } -> select(2, NULL, &wf, NULL, &tv) >= 1 (stdout writable)
#   exits 0 on success, 1 if select < 0, 2 if not ready.
    .text
    .globl _start
_start:
    subq $144, %rsp
    # fd_set for fd 1: 32-bit words, bit 1 -> byte 0 = 0x02 (Darwin: int fds_bits[32])
    movq $0x2, 0(%rsp)          # writefds
    movq $0, 8(%rsp)
    # timeval {0, 0} just after the set
    movq $0, 128(%rsp)
    movq $0, 136(%rsp)
    movq $0x2000000|93, %rax
    movq $2, %rdi               # nfds
    xorq %rsi, %rsi             # readfds = NULL
    movq %rsp, %rdx             # writefds
    xorq %r10, %r10             # exceptfds = NULL
    leaq 128(%rsp), %r8         # timeout
    syscall
    testq %rax, %rax
    js fail1
    jz fail2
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
