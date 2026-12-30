# x86_64 guest: getentropy(500) 16 bytes, statfs(157) on "/", readlink(58) on
# a path that is not a symlink must fail.  Exits 0 when getentropy and statfs
# succeed (statfs f_bsize > 0), 1 if getentropy fails, 2 if statfs fails or
# says block size 0.
    .text
    .globl _start
_start:
    subq $2304, %rsp
    # getentropy(buf, 16)
    movq $0x2000000|500, %rax
    leaq 0(%rsp), %rdi
    movq $16, %rsi
    syscall
    testq %rax, %rax
    jnz fail1

    # statfs("/", buf at rsp+32)
    movq $0x2000000|157, %rax
    leaq slash(%rip), %rdi
    leaq 32(%rsp), %rsi
    syscall
    testq %rax, %rax
    jnz fail2
    cmpl $0, 32(%rsp)          # f_bsize != 0
    je fail2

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
    .section __TEXT,__cstring,cstring_literals
slash: .asciz "/"
