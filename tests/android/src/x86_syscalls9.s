# x86_64 guest: Darwin socket option numbers on raw syscalls.
#   socket(AF_INET=2, SOCK_STREAM=1, 0)
#   setsockopt(fd, SOL_SOCKET=0xffff, SO_REUSEADDR=4, &one, 4) -> 0
#   getsockopt(fd, SOL_SOCKET=0xffff, SO_TYPE=0x1008, &v, &len) -> 0, v=1
# (Linux numbers differ: SO_REUSEADDR=2, SO_TYPE=3; without the mapping the
#  getsockopt fails or answers the wrong thing).  exit 0 ok, 1 socket fail,
#  2 setsockopt fail, 3 getsockopt fail/wrong type.
    .text
    .globl _start
_start:
    subq $64, %rsp
    movq $0x2000000|97, %rax
    movq $2, %rdi
    movq $1, %rsi
    xorq %rdx, %rdx
    syscall
    testq %rax, %rax
    js fail1
    movq %rax, %rbx

    movl $1, 0(%rsp)
    movq $0x2000000|105, %rax
    movq %rbx, %rdi
    movq $0xffff, %rsi
    movq $4, %rdx
    leaq 0(%rsp), %r10
    movq $4, %r8
    syscall
    testq %rax, %rax
    jnz fail2

    movl $0, 8(%rsp)
    movl $4, 16(%rsp)
    movq $0x2000000|118, %rax
    movq %rbx, %rdi
    movq $0xffff, %rsi
    movq $0x1008, %rdx
    leaq 8(%rsp), %r10
    leaq 16(%rsp), %r8
    syscall
    testq %rax, %rax
    jnz fail3
    cmpl $1, 8(%rsp)
    jne fail3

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
