What exit code does this produce?

```
main:
    movq $3, %rcx
    movq %rcx, %rax
    movq $9, %rcx
    addq $1, %rax
    ret
```
