/* Defect 3180: a door writes nine bytes into its own eight-byte array, panel
 * 268's ffi-pragmatist's `q7`. Apple's clang compiles a stack protector into
 * it by default, so the return finds the guard value changed and calls
 * `__stack_chk_fail`, which Darwin's C library ends with exit 134 and nothing
 * said, no handler run. The writes go through a `volatile` pointer so `-O2`
 * keeps every one, and `noinline` keeps the array in the door's own frame. */
#include <stdint.h>

static __attribute__((noinline)) int64_t fixedbugs_3180_overflow(int64_t n) {
    char buf[8];
    volatile char *p = buf;
    for (int64_t i = 0; i <= n; i++) p[i] = 'x';
    return p[0];
}
