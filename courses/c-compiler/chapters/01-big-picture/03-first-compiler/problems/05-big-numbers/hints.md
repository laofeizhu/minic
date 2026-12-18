Why the line at 2147483647? In hex it's 0x7FFF_FFFF: the biggest value whose 32-bit pattern, sign-extended
to 64 bits, is still itself. 0x8000_0000 sign-extends to 0xFFFF_FFFF_8000_0000, a negative number.
---
Overflow check before `n = n * 10 + d`: it overflows exactly when `n > (LONG_MAX - d) / 10`
(`LONG_MAX` is in `<limits.h>`). Trace it with n = 922337203685477580 and d = 7, then d = 8.
---
With the bigger range the old `n > 2147483647` check goes away; everything else in compile() stays.
