/* Defect d-lane-sig4-3 (lane sig5, step 229a): a watchdog whose alarm repeats
 * every 100 microseconds and whose handler, installed by `sigaction`,
 * `siglongjmp`s out of whatever it interrupted back to the head of a loop of
 * C calling a Heroes function back that never allocates, 20,000 times. The
 * alarm lands sooner or later while the runtime decides where the callback
 * runs, on the thread's decision stack (`runtime/parts/cbstack.c`), and the
 * jump back into C's loop ends that handler as it ends every other. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/time.h>
typedef int64_t (*wdd_cb_t)(int64_t);
static sigjmp_buf wdd_env;
static void wdd_alarm(int sig) {
    (void)sig;
    siglongjmp(wdd_env, 1);
}
/* Calls cb until `want` alarms have jumped, and returns how many did. */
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
    jumps = 0;
    sigsetjmp(wdd_env, 1);
    jumps = jumps + 1;
    if (jumps == 1 && setitimer(ITIMER_REAL, &t, NULL) != 0) return -3;
    if (jumps > want) {
        memset(&t, 0, sizeof t);
        setitimer(ITIMER_REAL, &t, NULL);
        return jumps - 1;
    }
    for (;;) sum = sum + (uint64_t)cb(jumps);
}
