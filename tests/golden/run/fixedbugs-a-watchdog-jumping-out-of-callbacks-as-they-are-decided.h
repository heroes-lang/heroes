/* Defect d-lane-sig4-3 (lane sig5, step 229a): a watchdog whose alarm repeats
 * every 100 microseconds and whose handler, installed by `sigaction`,
 * `siglongjmp`s out of whatever it interrupted back to the head of a loop of
 * C calling a Heroes function back that never allocates, 20,000 times. The
 * alarm lands sooner or later while the runtime decides where the callback
 * runs, on the thread's decision stack (`runtime/parts/cbstack.c`), and the
 * jump back into C's loop ends that handler as it ends every other.
 *
 * The alarm is held from the landing to the loop's next call back (defect
 * d-lane-ci14-triage-2, the same as d-lane-cposix-1; lane twofibres): let
 * through the whole time, one landing after the count passed `want` and
 * before the timer stopped jumped back once more, and the count returned was
 * one too many, a correct run printing 20001 (once in 10 in Linux arm64 at
 * `--sanitize`, the CI's Linux x86-64 leg once). Held, an alarm can land only
 * while C calls back, never between the count and the stop; one already due
 * at the stop is let go, not delivered.
 *
 * IT ENDS ON THE ALARMS IT TOOK, NEVER ON THE JUMPS THAT LANDED (defect
 * 3290): the handler counts its entries, and at the `want`th stops the timer,
 * so the jump then under way lands whatever a jump costs, and the round ends
 * there, returning `want`. The alarm stays periodic until then, as this case
 * was found under it. Counted by landings, a jump whose way out took at least
 * the period was overtaken by the next alarm before it landed, every time,
 * and the round never ended: defect 3248's case, the same watchdog with a
 * slower handler, ended so at the CI's 600 s limit on Linux arm64 at
 * `--sanitize -O0`. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/time.h>
typedef int64_t (*wdd_cb_t)(int64_t);
static sigjmp_buf wdd_env;
static volatile int64_t wdd_entries, wdd_want;
static void wdd_alarm(int sig) {
    (void)sig;
    wdd_entries = wdd_entries + 1;
    if (wdd_entries >= wdd_want) {
        struct itimerval none;
        memset(&none, 0, sizeof none);
        setitimer(ITIMER_REAL, &none, NULL);
    }
    siglongjmp(wdd_env, 1);
}
/* Calls cb until `want` alarms have jumped, and returns `want`. */
static inline int64_t wdd_run(wdd_cb_t cb, int64_t want) {
    static volatile int64_t jumps;
    static volatile uint64_t sum;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = wdd_alarm;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -2;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = 100;
    t.it_interval.tv_usec = 100;
    sigset_t alarm;
    sigemptyset(&alarm);
    sigaddset(&alarm, SIGALRM);
    jumps = 0;
    wdd_entries = 0;
    wdd_want = want;
    /* The mask the jump gives back is this one, the alarm let through. */
    sigsetjmp(wdd_env, 1);
    pthread_sigmask(SIG_BLOCK, &alarm, NULL);
    jumps = jumps + 1;
    if (jumps == 1 && setitimer(ITIMER_REAL, &t, NULL) != 0) {
        pthread_sigmask(SIG_UNBLOCK, &alarm, NULL);
        return -3;
    }
    if (wdd_entries >= want) {
        memset(&t, 0, sizeof t);
        setitimer(ITIMER_REAL, &t, NULL);
        /* An alarm already due is discarded with the handler set aside, so
         * none lands once it is let through again. */
        sa.sa_handler = SIG_IGN;
        sigaction(SIGALRM, &sa, NULL);
        pthread_sigmask(SIG_UNBLOCK, &alarm, NULL);
        return want;
    }
    pthread_sigmask(SIG_UNBLOCK, &alarm, NULL);
    for (;;) sum = sum + (uint64_t)cb(jumps);
}
