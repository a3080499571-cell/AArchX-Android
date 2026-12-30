# x86_64 guest: Mach traps (class 1) — thread_self_trap (27), task_self_trap
# (28), host_self_trap (29) must answer non-zero names; mach_timebase_info_trap
# (89) writes numer/denom; mach_msg_trap (31) send+receive answers
# MACH_SEND_INVALID_DEST (0x10000003).
#   exit 0 on success, 1 if thread_self == 0, 2 if task_self == 0,
#   3 if timebase != 1/1, 4 if mach_msg wrong.
    .text
    .globl _start
_start:
    subq $32, %rsp
    # thread_self_trap: (1<<24)|27
    movq $0x1000000|27, %rax
    syscall
    testq %rax, %rax
    jz fail1

    movq $0x1000000|28, %rax
    syscall
    testq %rax, %rax
    jz fail2

    # mach_timebase_info_trap(30? no 89) with struct at rsp
    movq $0x1000000|89, %rax
    movq %rsp, %rdi
    syscall
    testq %rax, %rax
    jnz fail3
    cmpl $1, 0(%rsp)
    jne fail3
    cmpl $1, 4(%rsp)
    jne fail3

    # mach_msg_trap(msg, option=3(send|recv), ...)
    movq $0x1000000|31, %rax
    leaq 0(%rsp), %rdi
    movq $3, %rsi
    movq $64, %rdx
    movq $64, %r10
    xorq %r8, %r8
    xorq %r9, %r9
    syscall
    movq $0x10000003, %rcx
    cmpq %rcx, %rax
    jne fail4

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
