# x86_64 guest: raw Darwin sendmsg(28) / recvmsg(27) with struct msghdr.
#   socketpair(AF_UNIX=1, SOCK_STREAM=1, 0) -> sv[0], sv[1]
#   sendmsg(sv[0], msghdr{msg_iov -> {"A",1}}, 0) -> 1
#   recvmsg(sv[1], msghdr{msg_iov -> buf,1}, 0) -> 1, buf == 'A'
# exit 0 ok, 1 socketpair fail, 2 sendmsg fail, 3 recvmsg != 1, 4 wrong byte.
    .text
    .globl _start
_start:
    subq $192, %rsp
    movq $0x2000000|135, %rax
    movq $1, %rdi
    movq $1, %rsi
    xorq %rdx, %rdx
    leaq 0(%rsp), %r10
    syscall
    testq %rax, %rax
    jnz fail1
    movl 0(%rsp), %ebx
    movl 4(%rsp), %r12d

    movb $0x41, 8(%rsp)            # "A"
    # msghdr at rsp+32
    movq $0, 32(%rsp)              # msg_name
    movl $0, 40(%rsp)              # msg_namelen
    leaq 80(%rsp), %rax
    movq %rax, 48(%rsp)            # msg_iov
    movl $1, 56(%rsp)              # msg_iovlen
    movq $0, 64(%rsp)              # msg_control
    movl $0, 72(%rsp)              # msg_controllen
    movl $0, 76(%rsp)              # msg_flags
    # iovec at rsp+80
    leaq 8(%rsp), %rax
    movq %rax, 80(%rsp)            # iov_base
    movq $1, 88(%rsp)              # iov_len

    movq $0x2000000|28, %rax
    movl %ebx, %edi
    leaq 32(%rsp), %rsi
    xorq %rdx, %rdx
    syscall
    cmpq $1, %rax
    jne fail2

    # recvmsg msghdr at rsp+96, iovec at rsp+144
    movq $0, 96(%rsp)
    movl $0, 104(%rsp)
    leaq 144(%rsp), %rax
    movq %rax, 112(%rsp)
    movl $1, 120(%rsp)
    movq $0, 128(%rsp)
    movl $0, 136(%rsp)
    movl $0, 140(%rsp)
    leaq 16(%rsp), %rax
    movq %rax, 144(%rsp)
    movq $1, 152(%rsp)

    movq $0x2000000|27, %rax
    movl %r12d, %edi
    leaq 96(%rsp), %rsi
    xorq %rdx, %rdx
    syscall
    cmpq $1, %rax
    jne fail3
    cmpb $0x41, 16(%rsp)
    jne fail4

    xorq %rdi, %rdi
    movq $0x2000000|1, %rax
    syscall
    hlt
fail1: movq $1, %rdi; jmp exit
fail2: movq $2, %rdi; jmp exit
fail3: movq $3, %rdi; jmp exit
fail4: movq $4, %rdi
exit:
    movq $0x2000000|1, %rax
    syscall
    hlt
