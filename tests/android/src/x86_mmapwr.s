# x86_64 guest: writable MAP_SHARED of a file: write 0x5a through the mapping,
# msync(65), munmap(73), then exit 0x5a.  The host checks the file's first
# byte afterwards (test_mmapwr.c), so the write has to have reached the file.
#   open("/tmp/x86_mmwr.txt", O_RDWR) -> mmap(PROT_READ|PROT_WRITE, MAP_SHARED)
#   -> *map = 0x5a -> msync -> munmap -> exit 0x5a
    .text
    .globl _start
_start:
    movq $0x2000000|5, %rax        # open(path, O_RDWR=2, 0)
    leaq path(%rip), %rdi
    movq $2, %rsi
    xorq %rdx, %rdx
    syscall
    testq %rax, %rax
    js fail1
    movq %rax, %rbx                # fd
    movq $0x2000000|197, %rax      # mmap
    xorq %rdi, %rdi
    movq $4096, %rsi
    movq $3, %rdx                  # PROT_READ|PROT_WRITE
    movq $1, %r10                  # MAP_SHARED
    movq %rbx, %r8
    xorq %r9, %r9
    syscall
    testq %rax, %rax
    js fail2
    movq %rax, %r12                # map address
    movb $0x5a, (%r12)
    movq $0x2000000|65, %rax       # msync(addr, len, flags)
    movq %r12, %rdi
    movq $4096, %rsi
    xorq %rdx, %rdx
    syscall
    testq %rax, %rax
    js fail3
    movq $0x2000000|73, %rax       # munmap
    movq %r12, %rdi
    movq $4096, %rsi
    syscall
    movq $0x2000000|6, %rax        # close(fd)
    movq %rbx, %rdi
    syscall
    movq $0x5a, %rdi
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
    .section __TEXT,__cstring,cstring_literals
path: .asciz "/tmp/x86_mmwr.txt"
