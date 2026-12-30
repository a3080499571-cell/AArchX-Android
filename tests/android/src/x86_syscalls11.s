# x86_64 guest: Darwin ioctl(FIONBIO) + fcntl(F_GETFL/F_SETFL) flag values.
#   socket(AF_INET=2, SOCK_STREAM=1, 0) -> fd
#   ioctl(fd, FIONBIO=0x8004667e, &one) -> 0
#   fcntl(fd, F_GETFL=3, 0) -> flags has Darwin O_NONBLOCK (0x4)
#   fcntl(fd, F_SETFL=4, 0) -> clears
#   fcntl(fd, F_GETFL=3, 0) -> O_NONBLOCK clear
# exit 0 ok, 1 socket fail, 2 ioctl fail, 3 nonblock not set, 4 F_SETFL fail,
# 5 nonblock not cleared.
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
    movq $0x2000000|54, %rax
    movq %rbx, %rdi
    movq $0x8004667e, %rsi
    leaq 0(%rsp), %rdx
    syscall
    testq %rax, %rax
    jnz fail2

    movq $0x2000000|92, %rax
    movq %rbx, %rdi
    movq $3, %rsi
    xorq %rdx, %rdx
    syscall
    testq $4, %rax
    jz fail3

    movq $0x2000000|92, %rax
    movq %rbx, %rdi
    movq $4, %rsi
    xorq %rdx, %rdx
    syscall
    testq %rax, %rax
    js fail4

    movq $0x2000000|92, %rax
    movq %rbx, %rdi
    movq $3, %rsi
    xorq %rdx, %rdx
    syscall
    testq $4, %rax
    jnz fail5

    xorq %rdi, %rdi
    movq $0x2000000|1, %rax
    syscall
    hlt
fail1: movq $1, %rdi; jmp exit
fail2: movq $2, %rdi; jmp exit
fail3: movq $3, %rdi; jmp exit
fail4: movq $4, %rdi; jmp exit
fail5: movq $5, %rdi
exit:
    movq $0x2000000|1, %rax
    syscall
    hlt
