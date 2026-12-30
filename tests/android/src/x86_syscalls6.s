# x86_64 guest: socketpair(AF_UNIX=1, SOCK_STREAM=1, 0) -> write/read a byte,
# then shutdown(134).  Exits 0 on success, 1 if socketpair fails, 2 if the
# round trip is wrong, 3 if shutdown fails.
    .text
    .globl _start
_start:
    subq $64, %rsp
    # socketpair(1, 1, 0, sv)
    movq $0x2000000|135, %rax
    movq $1, %rdi
    movq $1, %rsi
    xorq %rdx, %rdx
    leaq 0(%rsp), %r10
    syscall
    testq %rax, %rax
    jnz fail1
    movl 0(%rsp), %ebx           # fd0
    movl 4(%rsp), %r12d          # fd1
    # write(fd0, "x", 1)
    movq $0x2000000|4, %rax
    movl %ebx, %edi
    leaq ch(%rip), %rsi
    movq $1, %rdx
    syscall
    cmpq $1, %rax
    jne fail2
    # read(fd1, buf, 1)
    movq $0x2000000|3, %rax
    movl %r12d, %edi
    leaq 16(%rsp), %rsi
    movq $1, %rdx
    syscall
    cmpq $1, %rax
    jne fail2
    cmpb $0x41, 16(%rsp)
    jne fail2
    # shutdown(fd0, SHUT_RDWR=2)
    movq $0x2000000|134, %rax
    movl %ebx, %edi
    movq $2, %rsi
    syscall
    testq %rax, %rax
    jnz fail3
    xorq %rdi, %rdi
    movq $0x2000000|1, %rax
    syscall
    hlt
fail1: movq $1, %rdi; jmp exit
fail2: movq $2, %rdi; jmp exit
fail3: movq $3, %rdi
exit:
    movq $0x2000000|1, %rax
    syscall
    hlt
    .section __TEXT,__cstring,cstring_literals
ch: .asciz "A"
