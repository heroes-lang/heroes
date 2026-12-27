/* fixedbugs-3512-c-that-calls-back-as-a-thread-ends-on-a-small-stack.h: as a thread ends, C calls a function of the
 * program's on a small stack of its own (`f3502_run`, whose header says how it counts what is written below it). */
#include "fixedbugs-3502-c-with-a-small-stack-on-a-thread.h"
#include "fixedbugs-3512-c-that-calls-back-as-a-thread-ends.h"
static f3512_cb f3512_small_cb;
static _Atomic int64_t f3512_small_below = 0;
/* What the thread's end calls: C's, so the runtime sees the program's function called from the small stack alone. */
static int64_t f3512_small_gone(int64_t n) {
    int64_t answer = f3502_run(f3512_small_cb, n);
    f3512_small_below += f3502_written();
    return answer;
}
static int64_t f3512_small_at_end(f3512_cb cb, int64_t n) {
    f3512_small_cb = cb;
    return f3512_at_end(f3512_small_gone, n, 1);
}
static int64_t f3512_small_answered(void) { return f3512_answered(); }
static int64_t f3512_small_wrote(void) { return f3512_small_below; }
