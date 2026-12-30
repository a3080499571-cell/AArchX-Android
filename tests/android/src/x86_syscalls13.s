# x86_64 guest: raw Darwin writev(121) / readv(120) with a pipe.
#   pipe(fds); writev(fds[1], [{"AB",2},{"CD",2}]) -> 4
#   readv(fds[0], [buf1,2],[buf2,2]) -> 4, buf1=="AB", buf2=="CD"
# exit 0 ok, 1 pipe fail, 2 writev != 4, 3 readv != 4, 4 bytes wrong.
    .text
    .globl _start
_start:
    subq $192, %rsp
    movq $0x2000000|42, %rax
    movq %rsp, %rdi
    syscall
    testq %rax, %rax
    jnz fail1
    movl 0(%rsp), %ebx
    movl 4(%rsp), %r12d

    movl $0x4241, 8(%rsp)        # "AB"
    movl $0x4443, 12(%rsp)       # "CD"
    # iovec array for writev at 32(%rsp)
    leaq 8(%rsp), %rax
    movq %rax, 32(%rsp)
    movq $2, 40(%rsp)
    leaq 12(%rsp), %rax
    movq %rax, 48(%rsp)
    movq $2, 56(%rsp)
    movq $0x2000000|121, %rax
    movl %r12d, %edi
    leaq 32(%rsp), %rsi
    movq $2, %rdx
    syscall
    cmpq $4, %rax
    jne fail2

    movl $0, 16(%rsp)
    movl $0, 20(%rsp)
    # iovec array for readv at 64(%rsp)
    leaq 16(%rsp), %rax
    movq %rax, 64(%rsp)
    movq $2, 72(%rsp)
    leaq 20(%rsp), %rax
    movq %rax, 80(%rsp)
    movq $2, 88(%rsp)
    movq $0x2000000|120, %rax
    movl %ebx, %edi
    leaq 64(%rsp), %rsi
    movq $2, %rdx
    syscall
    cmpq $4, %rax
    jne fail3
    cmpl $0x4241, 16(%rsp)
    jne fail4
    cmpl $0x4443, 20(%rsp)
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
