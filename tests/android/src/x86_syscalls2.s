# x86_64 guest: the newer Darwin syscalls — getpid, gettimeofday, getuid,
# fcntl/F_GETFL on a std fd.  Exits with a small code built from the results:
#   1  getpid() returned 0
#   2  gettimeofday did not return 0 / tv_sec == 0
#   3  getuid() unrealistically large (top 32 bits set)
#   4  fcntl(1, F_GETFL) returned a negative value
#   0  all passed
    .text
    .globl _start
_start:
    # getpid (20)
    movq $0x2000000|20, %rax
    syscall
    testq %rax, %rax
    jz fail1

    # gettimeofday (116) into a 16-byte stack buffer
    subq $32, %rsp
    movq $0x2000000|116, %rax
    movq %rsp, %rdi
    xorq %rsi, %rsi
    syscall
    testq %rax, %rax
    jnz fail2
    cmpq $0, (%rsp)          # tv_sec != 0
    je fail2
    addq $32, %rsp

    # getuid (24)
    movq $0x2000000|24, %rax
    syscall
    shrq $32, %rax
    jnz fail3

    # fcntl(1, F_GETFL=3, 0) (92)
    movq $0x2000000|92, %rax
    movq $1, %rdi
    movq $3, %rsi
    xorq %rdx, %rdx
    syscall
    testq %rax, %rax
    js fail4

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
