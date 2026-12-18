★ Lift the 2147483647 limit: support every mini-C literal, `0 … 9223372036854775807` (2⁶³ − 1).

`movq $N, %rax` stores `N` as a 32-bit immediate (sign-extended), so it only works up to 2³¹ − 1.
Above that, x86-64 has exactly one instruction that carries a full 64-bit constant:

```
movabsq $N, %rax          rax = N, any 64-bit N (a 10-byte instruction)
```

Format (unit-tested):

- `value ≤ 2147483647`: keep the `movq $value, %rax` line (so 1.3-02's tests still pass).
- otherwise: `movabsq $value, %rax`.

And in `compile`: accept the bigger numbers, but **reject overflow**. `9223372036854775808` doesn't
fit in a `long`. Check *before* the multiply-add would overflow (signed overflow is undefined behaviour,
and the sanitizer will tell you if you get it wrong).

**Trace these before you submit**

| source | expect |
|---|---|
| `return 2147483648;` (2³¹) | `movabsq`, exit 0 |
| `return 4294967296;` (2³²) | exit 0 |
| `return 9223372036854775807;` | exit 255 (low 8 bits all ones) |
| `return 9223372036854775808;` | error |
| `return 99999999999999999999999;` | error, without overflowing |
