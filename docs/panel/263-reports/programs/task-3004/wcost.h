/* Task 3004's instrument, rebuilt on 2026-12-11 from panel 263's records,
 * whose files lived in lanes' scratch folders the sweep removed: lane
 * wincost's definition (the second amendment's R18), the instructions the
 * thread executes per callback between this header's markers at -O2,
 * (pair 2 - pair 1) / 100, pair 1 a loop of 100 callbacks and pair 2 one of
 * 200, so what a loop costs once (its entry, its exit, the markers' calls)
 * cancels. The loop is the critic's (`co_loop`, panel 259's cost_cb), with
 * no clock: the count is lldb's (`mcount.py`), from the instruction after
 * `w_mark_a` returns to the call that enters `w_mark_b`, that call not
 * counted. */
#include <stdint.h>

typedef int64_t (*w_cb_t)(int64_t);

__attribute__((noinline, used)) static void w_mark_a(void) { __asm__ volatile("" ::: "memory"); }
__attribute__((noinline, used)) static void w_mark_b(void) { __asm__ volatile("nop" ::: "memory"); }

static inline int64_t w_loop(w_cb_t cb, int64_t n) {
    int64_t s = 0;
    w_mark_a();
    for (int64_t i = 0; i < n; i++) s += cb(i);
    w_mark_b();
    return s;
}
