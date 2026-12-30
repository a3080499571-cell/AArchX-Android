# x86_64 guest: call _objc_msgSend_fpret(receiver, sel) for a method returning
# long double (the host returns 3.5 as a double via the D class, which must end
# up on ST0).  Compares the x87 top with 3.5 and exits 3 when equal, 0 if not.
    .text
    .globl _start
_start:
    movq $0x1000, %rdi          # receiver
    movq _selref_val(%rip), %rsi
    callq _objc_msgSend_fpret
    # ST0 holds the long double result; convert to a double via fstpl and check
    subq $16, %rsp
    fstpl (%rsp)
    movsd (%rsp), %xmm0
    addq $16, %rsp
    # compare with 3.5 via bit pattern (double 3.5 = 0x400c000000000000)
    movq %xmm0, %rax
    movabsq $0x400c000000000000, %rcx
    cmpq %rcx, %rax
    jne fail1
    movq $3, %rdi
    movq $0x2000001, %rax
    syscall
    hlt
fail1: xorq %rdi, %rdi
    movq $0x2000001, %rax
    syscall
    hlt

    .section __DATA,__objc_selrefs,literal_pointers,no_dead_strip
    .align 3
_selref_val:
    .quad _selstr_val
    .section __TEXT,__cstring,cstring_literals
_selstr_val: .asciz "val"
