/* Task 3004's `HERO_CB_DIRECT 2` road (`runtime/heroes_runtime.h`,
 * `compiler/emit/callback_fold.hero`): a callback whose parameters hold two
 * record types each of floating point leaves alone, which the fold cannot
 * count, so C is handed the trampoline and its stub bounds its copy by C's
 * stack. The loop and the markers are `wcost.h`'s. */
#include "wcost.h"

typedef struct { double x; double y; } WP;
typedef struct { float u; float v; } WQ;
typedef int64_t (*w_cb2_t)(WP, WQ, int64_t);

static inline int64_t w_loop2(w_cb2_t cb, int64_t n) {
    int64_t s = 0;
    WP p = {1.0, 2.0};
    WQ q = {3.0f, 4.0f};
    w_mark_a();
    for (int64_t i = 0; i < n; i++) s += cb(p, q, i);
    w_mark_b();
    return s;
}
