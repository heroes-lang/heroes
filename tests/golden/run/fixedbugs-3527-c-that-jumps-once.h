/* fixedbugs-3527-c-that-jumps-once.h: C's own jump out of the callback that calls this, the first time alone, to the
 * place its thread's end called it from (`f3512_throw`); and how many signals the thread holds off in its rounds. */
#include "fixedbugs-3512-c-that-calls-back-as-a-thread-ends.h"
static void f3527_jumps_once(void) {
    static _Atomic int jumped = 0;
    if (atomic_exchange(&jumped, 1) == 0) f3512_throw();
}
/* `f3512_held`, but in the last round where AddressSanitizer, leaving the thread there, holds every signal off itself on
 * Linux: a thread of C alone reads 21 of the first 31 held then, and none before (run, 2026-12-27). */
static int64_t f3527_held(void) {
#if defined(__linux__) && defined(__has_feature)
#if __has_feature(address_sanitizer)
    if (f3512_count == f3512_rounds() - 1) return 0;
#endif
#endif
    return f3512_held();
}
