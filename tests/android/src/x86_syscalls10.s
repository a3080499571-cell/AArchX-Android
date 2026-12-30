# x86_64 guest: Darwin fcntl command numbers and struct flock.
#   open("/tmp/x86_fcntl.txt", O_RDWR|O_CREAT|O_TRUNC, 0644)
#   fcntl(fd, F_GETFD=1, 0)  -> 0 (0 means FD_CLOEXEC clear; the old code
#                               answered this with F_DUPFD, returning a new fd)
#   fcntl(fd, F_SETLK=8, &flock{l_type=F_WRLCK=3, l_whence=SEEK_SET, 0, 0})
#   fcntl(fd, F_GETLK=7, &flock{l_type=F_WRLCK=3}) -> l_type=F_UNLCK=2
#   fcntl(fd, F_SETLK=8, &flock{l_type=F_UNLCK=2})
# exit 0 ok, 1 open fail, 2 F_GETFD wrong, 3 F_SETLK fail, 4 F_GETLK wrong.
    .text
    .globl _start
_start:
    subq $64, %rsp
    movq $0x2000000|5, %rax
    leaq path(%rip), %rdi
    movq $0x602, %rsi
    movq $0644, %rdx
    syscall
    testq %rax, %rax
    js fail1
    movq %rax, %rbx

    movq $0x2000000|92, %rax
    movq %rbx, %rdi
    movq $1, %rsi
    xorq %rdx, %rdx
    syscall
    testq %rax, %rax
    js fail2
    cmpq $0, %rax
    jne fail2

    movq $0, 0(%rsp)
    movq $0, 8(%rsp)
    movl $0, 16(%rsp)
    movw $3, 20(%rsp)
    movw $0, 22(%rsp)
    movq $0x2000000|92, %rax
    movq %rbx, %rdi
    movq $8, %rsi
    movq %rsp, %rdx
    syscall
    testq %rax, %rax
    js fail3

    movw $3, 20(%rsp)
    movq $0x2000000|92, %rax
    movq %rbx, %rdi
    movq $7, %rsi
    movq %rsp, %rdx
    syscall
    testq %rax, %rax
    js fail4
    movswl 20(%rsp), %eax
    cmpl $2, %eax
    jne fail4

    movw $2, 20(%rsp)
    movq $0x2000000|92, %rax
    movq %rbx, %rdi
    movq $8, %rsi
    movq %rsp, %rdx
    syscall
    testq %rax, %rax
    js fail3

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
    .section __TEXT,__cstring,cstring_literals
path: .asciz "/tmp/x86_fcntl.txt"
