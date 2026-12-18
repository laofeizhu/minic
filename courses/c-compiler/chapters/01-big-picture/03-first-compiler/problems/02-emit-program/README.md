In `src/codegen.c`, implement

```c
void emit_program(StrBuf *out, long value);
```

It **appends** this exact text to `out` (4-space indents, a newline after every line):

```
    .globl main
main:
    movq $42, %rax
    ret
```

with `42` replaced by `value`. For this chapter `0 ≤ value ≤ 2147483647`.

**Example**

```
StrBuf out = {0};
emit_program(&out, 7);
sb_cstr(&out)  →  "    .globl main\nmain:\n    movq $7, %rax\n    ret\n"
```

`sb_appendf` (you wrote it in 0.3-04) does the formatting. `%ld` prints a `long`, and `%%` prints a
literal `%` (you need it for `%rax`).

**Trace these before you submit**

| case | expect |
|---|---|
| `value = 0` | `movq $0, %rax` |
| `out` already holds text | your program goes **after** it |
