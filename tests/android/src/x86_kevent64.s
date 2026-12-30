# x86_64 guest: kqueue() + kevent64(369) with EVFILT_READ on a pipe.
#   kq = kqueue(); pipe(fds); write(fds[1], "A", 1);
#   kevent64(kq, {ident=fds[0], EVFILT_READ, EV_ADD}, 1, NULL, 0, IMMEDIATE, 0)
#   kevent64(kq, NULL, 0, ev, 1, IMMEDIATE, 0) -> 1 event, ident = fds[0]
# (event records are the 48-byte struct kevent64_s; timeout is argument 7 at
#  [rsp+8]).  exit 0 ok, 1 kq fail, 2 pipe fail, 3 first kevent64 fail,
#  4 second != 1, 5 wrong ident.
    .text
    .globl _start
_start:
    subq $256, %rsp
    movq $0x2000000|362, %rax
    syscall
    testq %rax, %rax
    js fail1
    movq %rax, %r13

    movq $0x2000000|42, %rax
    movq %rsp, %rdi
    syscall
    testq %rax, %rax
    jnz fail2
    movl 0(%rsp), %r12d
    movl 4(%rsp), %ebx

    movq $0x2000000|4, %rax
    movl %ebx, %edi
    leaq ch(%rip), %rsi
    movq $1, %rdx
    syscall

    # zero the 48-byte change record at rsp+48
    movq $0, 48(%rsp)
    movq $0, 56(%rsp)
    movq $0, 64(%rsp)
    movq $0, 72(%rsp)
    movq $0, 80(%rsp)
    movq $0, 88(%rsp)
    movl %r12d, 48(%rsp)      # ident
    movw $-1, 56(%rsp)        # filter EVFILT_READ
    movw $1, 58(%rsp)         # flags EV_ADD

    movq $0, 8(%rsp)          # timeout argument (7th, at [rsp+8]) = NULL
    movq $0x2000000|369, %rax
    movq %r13, %rdi
    leaq 48(%rsp), %rsi
    movq $1, %rdx
    xorq %r10, %r10           # eventlist NULL
    xorq %r8, %r8             # nevents 0
    movq $1, %r9              # KEVENT_FLAG_IMMEDIATE
    syscall
    testq %rax, %rax
    js fail3

    movq $0, 8(%rsp)
    movq $0x2000000|369, %rax
    movq %r13, %rdi
    xorq %rsi, %rsi
    xorq %rdx, %rdx
    leaq 112(%rsp), %r10
    movq $1, %r8
    movq $1, %r9
    syscall
    cmpq $1, %rax
    jne fail4
    movl 112(%rsp), %eax
    cmpl %r12d, %eax
    jne fail5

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
ch: .asciz "A"
