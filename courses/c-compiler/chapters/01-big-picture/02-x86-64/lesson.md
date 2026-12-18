## Registers: 16 boxes that hold a number

x86-64 has 16 general-purpose registers, each holding one 64-bit value: `%rax`, `%rcx`, `%rdx`, `%rbx`,
`%rsi`, `%rdi`, `%rsp`, `%rbp`, `%r8` … `%r15`. `%eax` names the low 32 bits of `%rax` (same box,
narrower view). `%rsp` is the stack pointer (chapter 6): leave it alone for now.

**`%rax` is the return value.** When `main` executes `ret`, whatever is in `%rax` becomes the exit code.

## AT&T syntax: source first, destination last

This course uses the syntax GNU `as` and `cc -S` use on Linux (AT&T). Three rules:

- `%` marks a register, `$` marks an **immediate** (a constant inside the instruction).
- The **destination is the last operand**: `movq $5, %rax` reads "move 5 into rax".
- The `q` suffix ("quad word") means a 64-bit operation. Always write it.

Most instructions have **two** operands and update the destination in place, like `+=`:

| instruction | means | |
|---|---|---|
| `movq $5, %rax` | `rax = 5` | |
| `movq %rcx, %rax` | `rax = rcx` | **copies the value**; afterwards they're unrelated |
| `addq %rcx, %rax` | `rax += rcx` | the source may be `$imm` |
| `subq $2, %rax` | `rax -= 2` | `rax − 2`, not `2 − rax` |
| `imulq %rcx, %rax` | `rax *= rcx` | signed multiply; the source may be `$imm` |
| `ret` | return to the caller | `%rax` is the result |

## Trace it like memory: one row per instruction

The same brain simulation you did for pointers works for registers. Keep a table:

```
                    rax  rcx
movq $5, %rax         5    ?
movq $7, %rcx         5    7
addq %rcx, %rax      12    7
ret                 → exit code 12
```

## The whole program

```
    .globl main         # export the symbol: the C runtime calls main
main:                   # a label: the address of the next instruction
    movq $42, %rax
    ret
```

- `#` starts a comment.
- Lines starting with `.` are **directives** (instructions *to the assembler*); the rest become machine code.
- On Linux the symbol is plain `main` (macOS would call it `_main`). Later, calling `putchar` is `call putchar`.

## Contract: an immediate is at most 32 bits

x86 instructions have variable length, but the immediate in `movq $N, %rax` is stored as **32 bits**,
sign-extended to 64: it covers `−2147483648 ≤ N ≤ 2147483647`. A bigger constant needs the special
10-byte instruction `movabsq $N, %rax`. (GNU `as` quietly switches `movq` to `movabsq` for you, but a
compiler should say what it means; it's the ★ problem at the end of this chapter.)

## Try it (optional)

```
$ cat > a.s                  # paste the program above, then ctrl-d
$ cc a.s -o a && ./a; echo $?
42
```

The linker may warn about a missing `.note.GNU-stack` section; that's harmless here (minic passes
`-Wa,--noexecstack` to silence it).
