What exit code does this produce?

```
main:
    movq $10, %rax
    movq $2, %rcx
    subq %rcx, %rax
    ret
```

Careful: which operand is written, and which is subtracted from which?
