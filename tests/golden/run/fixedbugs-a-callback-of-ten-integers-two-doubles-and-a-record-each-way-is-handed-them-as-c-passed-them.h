/* The ffi-pragmatist's `wide` signature (panel 263, cbs.c): ten integers, two doubles and a 24-byte record each way,
 * so C passes two integers and the record's address on its stack and the result comes back through x8 (AArch64) or
 * a hidden pointer (x86-64). C calls the callback `n` times, checking every argument it hands and every field back. */
#include <stdint.h>
typedef struct W24 { int64_t a, b, c; } W24;
typedef W24 (*wide_fn)(int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t,
                       double, double, W24);
static inline int64_t wide_call(wide_fn f, int64_t n) {
    int64_t bad = 0;
    for (int64_t i = 0; i < n; i++) {
        W24 r = {i, i * 2, i * 3};
        W24 got = f(i + 1, i + 2, i + 3, i + 4, i + 5, i + 6, i + 7, i + 8, i + 9, i + 10, 0.5, 0.25, r);
        int64_t sum = 10 * i + 55;
        if (got.a != i + sum || got.b != i * 2 + 50 || got.c != i * 3 - sum) bad += 1;
    }
    return bad;
}
