#include "mcc.h"

// 1.3-02: append the whole program for `int main() { return value; }` to out.
void emit_program(StrBuf *out, long value) {
    sb_append(out, "    .globl main\n");
    sb_append(out, "main:\n");
    sb_appendf(out, "    movq $%ld, %%rax\n", value);
    sb_append(out, "    ret\n");
}
