/* Defect 3312's second case: the nest of defect 3293's
 * `fixedbugs-3293-a-handler-raising-its-own-signal-without-bound-stops-
 * told-before-the-threads-stack-ends`, begun on the stack the runtime gave a
 * Heroes function C called back. An alarm repeating every millisecond, its
 * handler installed with `SA_NODEFER`, is taken while that function computes
 * there and calls nothing; the first entry taken once the function has said
 * it began, whose frame does not stand on C's own stack, raises its own signal
 * from inside itself without bound, so every level of the nest stands on that
 * stack until it ends. An entry taken before, on C's stack or on the runtime's
 * way into the function, returns at once and waits for the next.
 * Correct C by C11's 7.14.1.1: the handler touches lock-free atomic objects
 * alone and calls `raise`, which POSIX lists as async-signal-safe. POSIX's
 * `sigaction` and `setitimer`, not C11's, and `sys/time.h`, which the Windows
 * box's C library does not hold (`.claude/rules/platforms.md`, read
 * 2026-10-03): there the build is told the header is missing and the net
 * skips the case for it (`tests/harness/absence.hero`), as it does the
 * watchdog cases beside it; inferred, unrun on Windows. Nothing here
 * allocates or prints. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <string.h>
#include <sys/time.h>
typedef int64_t (*nc_cb_t)(int64_t);
static atomic_int nc_depth, nc_begun;
/* An address in C's frame below which the callback was called: a handler
 * whose own frame stands within a mebibyte under it stands on C's stack. */
static _Atomic uintptr_t nc_c_frame;
static void nc_nest(int sig) {
    char here = 0;
    uintptr_t me = (uintptr_t)&here;
    if (atomic_load(&nc_depth) == 0) {
        uintptr_t c = atomic_load(&nc_c_frame);
        if (atomic_load(&nc_begun) == 0) return;
        if (me < c && c - me < ((uintptr_t)1 << 20)) return;
    }
    atomic_fetch_add(&nc_depth, 1);
    raise(sig);
    atomic_fetch_sub(&nc_depth, 1);
    *(volatile char *)&here = 1;
}
/* What the callback calls, through its door, before it computes. */
static inline int64_t nc_begin(void) {
    atomic_store(&nc_begun, 1);
    return 0;
}
/* The nest begun on the stack `cb` runs on: -1 where the handler could not be
 * had, -2 where the alarm could not, -3 where `cb` came back with no nest
 * begun, and no return otherwise. */
static inline int64_t nc_run(nc_cb_t cb) {
    char frame = 0;
    atomic_store(&nc_c_frame, (uintptr_t)&frame);
    atomic_store(&nc_depth, 0);
    atomic_store(&nc_begun, 0);
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = nc_nest;
    sa.sa_flags = SA_NODEFER;
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -1;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = 1000;
    t.it_interval.tv_usec = 1000;
    if (setitimer(ITIMER_REAL, &t, NULL) != 0) return -2;
    int64_t steps = cb(0);
    memset(&t, 0, sizeof t);
    setitimer(ITIMER_REAL, &t, NULL);
    *(volatile char *)&frame = 1;
    return steps < 0 ? steps : -3;
}
