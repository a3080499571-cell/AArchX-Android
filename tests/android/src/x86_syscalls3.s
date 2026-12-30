# x86_64 guest: GETCWD (326) into a buffer, POLL (230) on fd 1 with timeout 0,
# issetugid (327).  Exit: 1 cwd empty, 2 poll returned negative, 3 issetugid
# non-zero; else 0.
    .text
    .globl _start
_start:
    subq $1104, %rsp
    # __getcwd(buf, 1024)
    movq $0x2000000|326, %rax
    movq %rsp, %rdi
    movq $1024, %rsi
    syscall
    testq %rax, %rax
    jnz fail1
    cmpb $0, (%rsp)
    je fail1

    # poll({fd=1, events=POLLOUT=4}, 1, 0)
    movl $1, 1024(%rsp)
    movw $4, 1028(%rsp)
    movw $0, 1030(%rsp)
    movq $0x2000000|230, %rax
    leaq 1024(%rsp), %rdi
    movq $1, %rsi
    xorq %rdx, %rdx
    syscall
    testq %rax, %rax
    js fail2

    # issetugid
    movq $0x2000000|327, %rax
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
