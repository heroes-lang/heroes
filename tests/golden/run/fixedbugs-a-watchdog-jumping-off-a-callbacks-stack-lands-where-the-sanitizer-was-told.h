/* Defect d-lane-route-1 (lane route-sig, step 232c): a watchdog whose alarm
 * repeats every 100 microseconds and whose handler, installed by `sigaction`,
 * `siglongjmp`s out of whatever it interrupted back to the head of a loop of C
 * calling a Heroes function back: a loop on the thread's own stack, and one on
 * a coroutine's stack `makecontext` made, entered by `swapcontext`. Most alarms
 * land while the function runs on the stack this runtime gave it, so their
 * jumps leave that stack for the loop's, and the alarm that comes while the
 * C library gives the saved mask back runs its handler before the stack
 * pointer moves. Every jump lands back in the loop's function, which the
 * signal interrupted. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <ucontext.h>
typedef int64_t (*jst_cb_t)(int64_t);
static sigjmp_buf jst_env;
static void jst_alarm(int sig) {
    (void)sig;
    siglongjmp(jst_env, 1);
}
/* Calls `cb` until `want` alarms have jumped and returns how many did. An
 * alarm pending from an earlier loop is dropped before this one's handler is
 * installed, and the alarm is held once the count is reached, so none jumps
 * into a loop that has returned. */
static inline int64_t jst_run(jst_cb_t cb, int64_t want) {
    static volatile int64_t jumps;
    static volatile uint64_t sum;
    sigset_t alarm;
    sigemptyset(&alarm);
    sigaddset(&alarm, SIGALRM);
    signal(SIGALRM, SIG_IGN);
    sigprocmask(SIG_UNBLOCK, &alarm, NULL);
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = jst_alarm;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -2;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = 100;
    t.it_interval.tv_usec = 100;
    jumps = 0;
    sigsetjmp(jst_env, 1);
    jumps = jumps + 1;
    if (jumps == 1 && setitimer(ITIMER_REAL, &t, NULL) != 0) return -3;
    if (jumps > want) {
        sigprocmask(SIG_BLOCK, &alarm, NULL);
        memset(&t, 0, sizeof t);
        setitimer(ITIMER_REAL, &t, NULL);
        return want;
    }
    for (;;) sum = sum + (uint64_t)cb(jumps);
}
/* The same loop on a coroutine's stack of 1 MiB from `malloc`, which returns
 * to the caller's context when the loop does. */
static ucontext_t jst_caller, jst_co;
static jst_cb_t jst_co_cb;
static int64_t jst_co_want, jst_co_result;
static void jst_co_body(void) { jst_co_result = jst_run(jst_co_cb, jst_co_want); }
static inline int64_t jst_run_on_coroutine(jst_cb_t cb, int64_t want) {
    size_t size = (size_t)1 << 20;
    char *stack = malloc(size);
    if (stack == NULL) return -4;
    jst_co_cb = cb;
    jst_co_want = want;
    jst_co_result = -6;
    if (getcontext(&jst_co) != 0) return -5;
    jst_co.uc_stack.ss_sp = stack;
    jst_co.uc_stack.ss_size = size;
    jst_co.uc_link = &jst_caller;
    makecontext(&jst_co, jst_co_body, 0);
    if (swapcontext(&jst_caller, &jst_co) != 0) return -5;
    free(stack);
    return jst_co_result;
}
