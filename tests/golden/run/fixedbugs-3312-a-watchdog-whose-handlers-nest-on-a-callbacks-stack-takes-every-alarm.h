/* Defect 3312's case: a watchdog whose alarm repeats every 100 microseconds,
 * its handler installed with `SA_NODEFER`, taken while a Heroes function C
 * called back computes on the stack the runtime gave that call, or while the
 * runtime passes between that stack and C's around the function's calls of
 * `wn_done`. Every eighth entry the handler takes at the first level outlasts
 * the period, by a wait of 250 microseconds, so the next alarm is taken inside
 * it, one level deeper, on the stack it stands on: before entering that
 * handler the runtime asks which stack its frame stands on and how much is
 * left of it (defect 3293's floor).
 * Every other entry only counts. The round ends on the entries counted,
 * `want`, so its progress is its own and never the machine's (defect 3290's
 * lesson). Correct C by C11's 7.14.1.1: the handler touches lock-free atomic
 * objects alone and calls `clock_gettime`, which POSIX lists as
 * async-signal-safe; the timer is started and stopped outside it. POSIX's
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
#include <time.h>
typedef int64_t (*wn_cb_t)(int64_t);
static atomic_int wn_taken, wn_want, wn_depth, wn_nested;
static void wn_alarm(int sig) {
    (void)sig;
    int depth = atomic_fetch_add(&wn_depth, 1) + 1;
    if (depth > 1) atomic_fetch_add(&wn_nested, 1);
    int taken = atomic_fetch_add(&wn_taken, 1) + 1;
    if (depth == 1 && taken < atomic_load(&wn_want) && taken % 8 == 0) {
        struct timespec a, b;
        clock_gettime(CLOCK_MONOTONIC, &a);
        do clock_gettime(CLOCK_MONOTONIC, &b);
        while ((b.tv_sec - a.tv_sec) * 1000000000L + (b.tv_nsec - a.tv_nsec) < 250000L);
    }
    atomic_fetch_sub(&wn_depth, 1);
}
/* Whether the round has taken its alarms: what the Heroes function asks
 * between its steps, through its door, on C's stack. */
static inline int64_t wn_done(void) { return atomic_load(&wn_taken) >= atomic_load(&wn_want) ? 1 : 0; }
/* The entries taken inside another handler of the round. */
static inline int64_t wn_nests(void) { return atomic_load(&wn_nested); }
/* `want` alarms taken while `cb`, called back once, runs: `want` where the
 * round took them, a negative number where the handler or the alarm could not
 * be had or `cb` came back before its alarms. */
static inline int64_t wn_run(wn_cb_t cb, int64_t want) {
    if (want < 1 || want > 1000000) return -1;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = wn_alarm;
    sa.sa_flags = SA_NODEFER;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -1;
    atomic_store(&wn_taken, 0);
    atomic_store(&wn_want, (int)want);
    atomic_store(&wn_depth, 0);
    atomic_store(&wn_nested, 0);
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = 100;
    t.it_interval.tv_usec = 100;
    if (setitimer(ITIMER_REAL, &t, NULL) != 0) return -2;
    int64_t steps = cb(want);
    memset(&t, 0, sizeof t);
    setitimer(ITIMER_REAL, &t, NULL);
    if (steps <= 0 || atomic_load(&wn_taken) < want) return -3;
    return want;
}
