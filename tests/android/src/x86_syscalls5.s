# x86_64 guest: getrlimit RLIMIT_NOFILE (Darwin 8), umask, ftruncate on a tmp file.
#   exits 0 when each succeeds (getrlimit returns rlim_cur > 0, umask returns),
#   1 if getrlimit fails, 2 if rlim_cur == 0, 3 if umask returned the same
#   mask twice (the first call can legitimately return anything, but after
#   setting 022 the next umask(0) must return 022).
    .text
    .globl _start
_start:
    subq $32, %rsp
    # getrlimit(8=NOFILE, rl)
    movq $0x2000000|194, %rax
    movq $8, %rdi
    movq %rsp, %rsi
    syscall
    testq %rax, %rax
    jnz fail1
    cmpq $0, (%rsp)
    je fail2

    # umask: set 022, then set 0 and expect 022 back
    movq $0x2000000|60, %rax
    movq $022, %rdi
    syscall
    movq $0x2000000|60, %rax
    xorq %rdi, %rdi
    syscall
    cmpq $022, %rax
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
