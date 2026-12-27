/* fixedbugs-3474-callbacks-c-leaves-by-a-jump-of-its-own-are-kept-by-the-pages-they-hold.h: C that leaves callbacks of
 * the program's for good, by the jump of the header it includes, a few instructions no hook of the runtime's hears:
 * many times inside one call of C's own. */
#include "fixedbugs-3419-callbacks.h"

/* Calls `cb` `n` times from one loop, each left by `f3419_leap`: how many were. */
static __attribute__((noinline)) int64_t kept_loop(f3419_cb cb, int64_t n) {
    volatile int64_t left = 0;
    for (volatile int64_t i = 0; i < n; i++) {
        if (f3419_mark_at(f3419_marked) == 0) f3419_through(cb, i);
        else left++;
    }
    return left;
}
