/* `mcount.py`'s calibration (R18: three `nop`s read 3; ten calls of a
 * four-instruction function read 40): pair 1 runs three `nop`s between the
 * markers, pair 2 ten calls of `four`, each call four instructions, its `bl`
 * and its three (two `nop`s and `ret`). Built at -O2 by clang. */
#include <stdint.h>
#include "wcost.h"

__attribute__((noinline, naked)) static void four(void) {
#if defined(__aarch64__)
    __asm__ volatile("nop\n\tnop\n\tret");
#else
    __asm__ volatile("nop\n\tnop\n\tret");
#endif
}

int main(void) {
    w_mark_a();
    __asm__ volatile("nop\n\tnop\n\tnop");
    w_mark_b();
    w_mark_a();
    four(); four(); four(); four(); four(); four(); four(); four(); four(); four();
    w_mark_b();
    return 0;
}
