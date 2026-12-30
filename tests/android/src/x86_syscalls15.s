# x86_64 guest: Darwin stat64(338), fstat64(339), lstat64(340),
# statfs64(345), fstatfs64(346) -- the 10.4-era names of stat/fstat/lstat/statfs.
#   open("/tmp/x86_stat64.txt", O_RDWR|O_CREAT|O_TRUNC, 0644); write "hello";
#   stat64 -> 0; fstat64 -> 0, st_size (offset 96) == 5; lstat64 -> 0;
#   statfs64("/") -> 0; fstatfs64(fd) -> 0.
# exit 0 ok, 1 open fail, 2 write fail, 3 stat64, 4 fstat64/size,
# 5 lstat64, 6 statfs64, 7 fstatfs64.
    .text
    .globl _start
_start:
    subq $2600, %rsp
    movq $0x2000000|5, %rax
    leaq path(%rip), %rdi
    movq $0x602, %rsi
    movq $0644, %rdx
    syscall
    testq %rax, %rax
    js fail1
    movq %rax, %rbx

    movq $0x2000000|4, %rax
    movq %rbx, %rdi
    leaq msg(%rip), %rsi
    movq $5, %rdx
    syscall
    cmpq $5, %rax
    jne fail2

    movq $0x2000000|338, %rax
    leaq path(%rip), %rdi
    leaq 16(%rsp), %rsi
    syscall
    testq %rax, %rax
    jnz fail3

    movq $0, 16(%rsp)
    movq $0, 112(%rsp)
    movq $0x2000000|339, %rax
    movq %rbx, %rdi
    leaq 16(%rsp), %rsi
    syscall
    testq %rax, %rax
    jnz fail4
    cmpq $5, 112(%rsp)
    jne fail4

    movq $0x2000000|340, %rax
    leaq path(%rip), %rdi
    leaq 16(%rsp), %rsi
    syscall
    testq %rax, %rax
    jnz fail5

    movq $0x2000000|345, %rax
    leaq slash(%rip), %rdi
    leaq 160(%rsp), %rsi
    syscall
    testq %rax, %rax
    jnz fail6

    movq $0x2000000|346, %rax
    movq %rbx, %rdi
    leaq 160(%rsp), %rsi
    syscall
    testq %rax, %rax
    jnz fail7

    xorq %rdi, %rdi
    movq $0x2000000|1, %rax
    syscall
    hlt
fail1: movq $1, %rdi; jmp exit
fail2: movq $2, %rdi; jmp exit
fail3: movq $3, %rdi; jmp exit
fail4: movq $4, %rdi; jmp exit
fail5: movq $5, %rdi; jmp exit
fail6: movq $6, %rdi; jmp exit
fail7: movq $7, %rdi
exit:
    movq $0x2000000|1, %rax
    syscall
    hlt
    .section __TEXT,__cstring,cstring_literals
path: .asciz "/tmp/x86_stat64.txt"
slash: .asciz "/"
msg: .asciz "hello"
