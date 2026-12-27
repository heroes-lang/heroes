/* fixedbugs-3527-c-that-calls-many-times-as-a-thread-ends.h: a library that hands each of many things it kept for a
 * thread to the program's function as the thread ends, by the keys of the header of defect 3512's cases. */
#include "fixedbugs-3512-c-that-calls-back-as-a-thread-ends.h"
static f3512_cb f3527_calls_call;
/* One call in twenty under AddressSanitizer, each counted for twenty: on Linux a callback takes 40 to 72 microseconds there,
 * nearly all of them the system's (run, 2026-12-27; no fewer before the repair), so a million may pass a case's time. */
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define F3527_CALLS_STAND_FOR 20
#endif
#endif
#if !defined(F3527_CALLS_STAND_FOR)
#define F3527_CALLS_STAND_FOR 1
#endif
static int64_t f3527_calls_made(int64_t n) {
    int64_t sum = 0;
    for (int64_t i = 0; i < n; i += F3527_CALLS_STAND_FOR) sum += F3527_CALLS_STAND_FOR * f3527_calls_call(i);
    return sum;
}
static int64_t f3527_calls_at_end(f3512_cb cb, int64_t n) {
    f3527_calls_call = cb;
    return f3512_at_end(f3527_calls_made, n, 1);
}
static int64_t f3527_calls_answered(void) { return f3512_answered(); }
