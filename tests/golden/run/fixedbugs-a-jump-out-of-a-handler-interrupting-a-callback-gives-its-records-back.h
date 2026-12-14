/* Defect d-lane-sig5-1 (lane route-sig, step 232a): a watchdog whose alarm
 * repeats every 100 microseconds and whose handler, installed by `sigaction`,
 * `siglongjmp`s out of whatever it interrupted back to the head of a loop of C
 * calling a Heroes function back: the function calls C through its door
 * (`jgb_touch`), or calls C that calls another function back (`jgb_nest`).
 * Sooner or later an alarm lands while the function's own frames run on the
 * stack this runtime gave it, or while the runtime decides, opens or closes a
 * door, or ends the callback; every jump lands back in the loop's function,
 * which the signal interrupted, so each ends its handler (panel 262's R1).
 *
 * IT ENDS ON THE ALARMS IT TOOK, NEVER ON THE JUMPS THAT LANDED (defect
 * 3290): the handler counts its entries, and at the `want`th stops the timer,
 * so the jump then under way lands whatever a jump costs, and the round ends
 * there. The alarm stays periodic until then, since with `SA_NODEFER` this
 * case's subject includes an alarm that comes inside the handler before its
 * jump. Counted by landings, a jump whose way out took at least the period
 * was overtaken by the next alarm before it landed, every time, and the
 * round never ended: defect 3248's case, the same watchdog with a slower
 * handler, ended so at the CI's 600 s limit on Linux arm64 at
 * `--sanitize -O0`. */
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
typedef int64_t (*jgb_cb_t)(int64_t);
static sigjmp_buf jgb_env;
static volatile int64_t jgb_entries, jgb_want;
static void jgb_alarm(int sig) {
    (void)sig;
    jgb_entries = jgb_entries + 1;
    if (jgb_entries >= jgb_want) {
        struct itimerval none;
        memset(&none, 0, sizeof none);
        setitimer(ITIMER_REAL, &none, NULL);
    }
    siglongjmp(jgb_env, 1);
}
/* The C a callback calls through its door, a frame of its own on C's stack. */
__attribute__((noinline)) static int64_t jgb_touch(int64_t n) {
    volatile int64_t pad[64];
    for (int i = 0; i < 64; i += 1) pad[i] = n + i;
    return pad[0] * 2 + pad[63] - 63;
}
/* C calling `cb` back from inside a door's C call. */
static inline int64_t jgb_nest(jgb_cb_t cb, int64_t n) { return cb(n) + 1; }
/* Calls `cb` until `want` alarms have jumped, the handler installed with
 * `SA_NODEFER` where `nodefer`, and returns `want`. An alarm pending
 * from an earlier loop is dropped before this one's handler is installed,
 * and the alarm is held once the count is reached, so none jumps into a loop
 * that has returned. */
static inline int64_t jgb_run(jgb_cb_t cb, int64_t want, int64_t nodefer) {
    static volatile int64_t jumps;
    static volatile uint64_t sum;
    sigset_t alarm;
    sigemptyset(&alarm);
    sigaddset(&alarm, SIGALRM);
    signal(SIGALRM, SIG_IGN);
    sigprocmask(SIG_UNBLOCK, &alarm, NULL);
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = jgb_alarm;
    sa.sa_flags = nodefer ? SA_NODEFER : 0;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -2;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = 100;
    t.it_interval.tv_usec = 100;
    jumps = 0;
    jgb_entries = 0;
    jgb_want = want;
    sigsetjmp(jgb_env, 1);
    jumps = jumps + 1;
    if (jumps == 1 && setitimer(ITIMER_REAL, &t, NULL) != 0) return -3;
    if (jgb_entries >= want) {
        sigprocmask(SIG_BLOCK, &alarm, NULL);
        memset(&t, 0, sizeof t);
        setitimer(ITIMER_REAL, &t, NULL);
        return want;
    }
    for (;;) sum = sum + (uint64_t)cb(jumps);
}
