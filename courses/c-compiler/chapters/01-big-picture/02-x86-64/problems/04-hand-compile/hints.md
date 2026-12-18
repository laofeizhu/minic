Get 4 and 3 into registers (`movq`), add them, then get 6 into a register and multiply.
---
```
movq $4, %rax
movq $3, %rcx
addq %rcx, %rax     # rax = 7
movq $6, %rcx
...                 # rax = rax * rcx
```
---
`imulq %rcx, %rax`, then `ret`.
