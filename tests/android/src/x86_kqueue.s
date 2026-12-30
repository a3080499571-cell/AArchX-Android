# x86_64 guest: kqueue() + kevent(363) with EVFILT_READ on a pipe.
#   kq = kqueue(); pipe(fds); write(fds[1], "A", 1);
#   kevent(kq, NULL, 0, ev, 1, {0,0}) must return 1 with ident = fds[0].
#   exit 0 ok, 1 no kq, 2 pipe failed, 3 kevent != 1, 4 wrong ident.
    .text
    .globl _start
_start:
    subq $128, %rsp
    # kqueue()
    movq $0x2000000|362, %rax
    syscall
    testq %rax, %rax
    js fail1
    movq %rax, %r13            # kq fd
    # pipe(fds at rsp)
    movq $0x2000000|42, %rax
    movq %rsp, %rdi
    syscall
    testq %rax, %rax
    jnz fail2
    movl 0(%rsp), %r12d        # read fd
    movl 4(%rsp), %ebx         # write fd
    # write(fds[1], "A", 1)
    movq $0x2000000|4, %rax
    movl %ebx, %edi
    leaq ch(%rip), %rsi
    movq $1, %rdx
    syscall
    # kevent(kq, NULL, 0, ev, 1, &tv{0,0})
    movq $0, 32(%rsp)          # tv_sec
    movq $0, 40(%rsp)          # tv_nsec
    # register the read filter: changelist at rsp+48 {ident=read fd, filter=-1, flags=EV_ADD(1)}
    movq $0, 48(%rsp)          # clear
    movl %r12d, 48(%rsp)       # ident
    movw $-1, 56(%rsp)         # filter EVFILT_READ = -1
    movw $1, 58(%rsp)          # flags EV_ADD
    movq $0x2000000|363, %rax
    movq %r13, %rdi            # kq
    leaq 48(%rsp), %rsi        # changelist
    movq $1, %rdx              # nchanges
    leaq 80(%rsp), %r10        # eventlist
    movq $1, %r8               # nevents
    leaq 32(%rsp), %r9         # timeout
    syscall
    # return value: events returned (0 expected since timeout 0 and may be the change return)
    # second kevent call: poll for events with timeout 0
    movq $0x2000000|363, %rax
    movq %r13, %rdi
    xorq %rsi, %rsi
    xorq %rdx, %rdx
    leaq 80(%rsp), %r10
    movq $1, %r8
    leaq 32(%rsp), %r9
    syscall
    cmpq $1, %rax
    jne fail3
    movl 80(%rsp), %eax        # event ident
    cmpl %r12d, %eax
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
    .section __TEXT,__cstring,cstring_literals
ch: .asciz "A"
