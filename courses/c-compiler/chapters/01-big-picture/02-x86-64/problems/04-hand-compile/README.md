Be the compiler. Write, by hand, the x86-64 program that `int main() { return (4 + 3) * 6; }` would
compile to, **computing** the value with `addq` and `imulq` (not `movq $42, %rax`).

Rules from the lesson:

- AT&T order: `op source, destination`. Write the `q` suffix on every instruction.
- the result must end up in `%rax` before `ret`.
- keep `.globl main` and the `main:` label.

`:w` assembles your file with `cc` and runs it. Trace your register table first: what's in `%rax`, `%rcx`
after each line?
