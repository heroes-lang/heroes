/* fixedbugs-3527-c-that-calls-many-times-as-a-thread-ends.h: a library that hands each of many things it kept for a
 * thread to the program's function as the thread ends, by the keys of the header of defect 3512's cases. */
#include "fixedbugs-3512-c-that-calls-back-as-a-thread-ends.h"
static f3512_cb f3527_calls_call;
static int64_t f3527_calls_made(int64_t n) {
    int64_t sum = 0;
    for (int64_t i = 0; i < n; i++) sum += f3527_calls_call(i);
    return sum;
}
static int64_t f3527_calls_at_end(f3512_cb cb, int64_t n) {
    f3527_calls_call = cb;
    return f3512_at_end(f3527_calls_made, n, 1);
}
static int64_t f3527_calls_answered(void) { return f3512_answered(); }
