# x86_64 guest calling objc_msgSendSuper_stret and msgSendSuper2_stret:
#   rdi = hidden result buffer, rsi = struct objc_super* (receiver,
#   super_class), rdx = sel, rcx = arg.
#   Super_stret(7)  -> 5-long struct, 5th long 11
#   Super2_stret(20) -> 5-long struct, 5th long 24
# Exits with 11+24 = 35.
    .text
    .globl _start
_start:
    leaq stret_buf(%rip), %rdi
    leaq super_ptr(%rip), %rsi
    movq _selref_big(%rip), %rdx
    movq $7, %rcx
    call _objc_msgSendSuper_stret
    movq stret_buf+32(%rip), %r12

    leaq stret_buf(%rip), %rdi
    leaq super_ptr(%rip), %rsi
    movq _selref_big(%rip), %rdx
    movq $20, %rcx
    call _objc_msgSendSuper2_stret
    movq stret_buf+32(%rip), %rax
    addq %r12, %rax
    movq %rax, %rdi
    movq $0x2000001, %rax
    syscall
    hlt

    .section __DATA,__data
    .align 3
super_ptr:
    .quad 0x1000
    .quad 0x3000

    .section __DATA,__bss
    .align 3
stret_buf:
    .space 40

    .section __DATA,__objc_selrefs,literal_pointers,no_dead_strip
    .align 3
_selref_big:
    .quad _selstr_big

    .section __TEXT,__cstring,cstring_literals
_selstr_big: .asciz "makeBig:"
