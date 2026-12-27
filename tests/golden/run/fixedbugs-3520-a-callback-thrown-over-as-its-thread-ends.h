/* fixedbugs-3520-a-callback-thrown-over-as-its-thread-ends.h: C runs the program's function on a coroutine, where it
 * waits inside C; the thread ends, and C resumes it from the destructor of a thread key, where it throws. What called
 * it on the coroutine catches, and calls the program again there: defect 3527's library, entered through `th_catch`. */
#include "fixedbugs-3527-c-that-resumes-a-callback-as-its-thread-ends.h"
#include "fixedbugs-3520-thrown.h"
#include <time.h>
static th_call_t xe_fn, xe_after;
static _Atomic int64_t xe_sum = 0, xe_count = 0;
TH_C int64_t xe_caught(int64_t n) {
    int64_t got = th_catch(xe_fn, n);
    got += th_catch(xe_after, n);
    atomic_fetch_add(&xe_sum, got);
    atomic_fetch_add(&xe_count, 1);
    return got;
}
/* `call(n)` on a coroutine, which waits; the thread's end resumes it in round `round`, and `after(n)` follows. */
TH_C int64_t xe_start(th_call_t call, th_call_t after, int64_t n, int64_t round) {
    xe_fn = call;
    xe_after = after;
    return f3527_start(xe_caught, n, round);
}
TH_C int64_t xe_waits_and_raises(int64_t n) { return th_raise(f3527_wait(n)); }
/* What was answered in all once `n` were, since last asked; -1 where they are not in 20 seconds. */
TH_C int64_t xe_answered(int64_t n) {
    for (int i = 0; atomic_load(&xe_count) < n; i += 1) {
        if (i == 20000) return -1;
        nanosleep(&(struct timespec){0, 1000000}, NULL);
    }
    atomic_store(&xe_count, 0);
    return atomic_exchange(&xe_sum, 0);
}
