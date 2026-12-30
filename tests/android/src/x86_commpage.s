# x86_64 guest: read the commpage's cpu_count byte at 0x7fffffe00012 and exit
# with a nonzero code (takes its low bit).  Without the commpage mapped, the
# load faults.
    .text
    .globl _start
_start:
    movq $0x7fffffe00000, %rax
    movzbl 0x12(%rax), %edi
    testq %rdi, %rdi
    jnz ok
    movq $9, %rdi
ok:
    movq $0x2000001, %rax
    syscall
    hlt
