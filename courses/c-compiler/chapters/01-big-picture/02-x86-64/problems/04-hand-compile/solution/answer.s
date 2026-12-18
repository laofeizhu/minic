    .globl main
main:
    movq $4, %rax
    movq $3, %rcx
    addq %rcx, %rax     # rax = 7
    movq $6, %rcx
    imulq %rcx, %rax    # rax = 42
    ret
