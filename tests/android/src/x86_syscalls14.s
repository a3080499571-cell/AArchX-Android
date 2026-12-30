# x86_64 guest: Darwin flock(131), chflags(34), fchflags(35), sync(36).
#   open("/tmp/x86_flock.txt", O_RDWR|O_CREAT|O_TRUNC, 0644)
#   flock(fd, LOCK_EX|LOCK_NB=6) -> 0; flock(fd, LOCK_UN=8) -> 0
#   chflags(path, 0) -> 0; fchflags(fd, 0) -> 0; sync() -> 0
# exit 0 ok, 1 open fail, 2 flock fail, 3 chflags fail, 4 fchflags fail,
# 5 sync fail.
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

    movq $0x2000000|131, %rax
    movq %rbx, %rdi
    movq $6, %rsi
    syscall
    testq %rax, %rax
    jnz fail2
    movq $0x2000000|131, %rax
    movq %rbx, %rdi
    movq $8, %rsi
    syscall
    testq %rax, %rax
    jnz fail2

    movq $0x2000000|34, %rax
    leaq path(%rip), %rdi
    xorq %rsi, %rsi
    syscall
    testq %rax, %rax
    jnz fail3

    movq $0x2000000|35, %rax
    movq %rbx, %rdi
    xorq %rsi, %rsi
    syscall
    testq %rax, %rax
    jnz fail4

    movq $0x2000000|36, %rax
    syscall
    testq %rax, %rax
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
    .section __TEXT,__cstring,cstring_literals
path: .asciz "/tmp/x86_flock.txt"
