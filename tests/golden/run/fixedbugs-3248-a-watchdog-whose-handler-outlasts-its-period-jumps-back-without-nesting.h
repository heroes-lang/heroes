/* Defect 3248's case: the watchdog of
 * `fixedbugs-a-watchdog-jumping-off-a-callbacks-stack-lands-where-the-sanitizer-was-told`
 * (an alarm every 100 microseconds, `siglongjmp` from its handler back into a
 * loop of C calling a Heroes function), whose handler outlasts the period, by
 * a wait of 200 microseconds, at its first `slow` entries, as every jump did
 * under MemorySanitizer at -O0. Correct C: the wait reads `clock_gettime`,
 * which POSIX lists as async-signal-safe.
 *
 * ITS PROGRESS IS ITS OWN, NEVER THE MACHINE'S (defect 3290). The slow
 * entries keep the periodic alarm, which is this case's subject: each
 * handler outlasts the period, so an alarm is due when the jump gives the
 * mask back, and they end by counting entries. Past them the handler stops
 * the periodic alarm and each landing arms one alarm 100 microseconds away,
 * so no alarm can be due before a jump has landed, whatever a jump costs.
 * With the alarm periodic throughout, a jump whose way out took at least the
 * period was overtaken by the next alarm before it landed, every time: the
 * loop never ran again, no line was printed, and the CI's Linux arm64 leg
 * ended the case at its 600 s limit, exit 124, at `--sanitize -O0` (runs
 * 48873121826 and 49111162945). A copy of this case, timed in Linux arm64
 * in Docker on an Apple Mac, clang 22.1.8: under AddressSanitizer with
 * use-after-return detection on, Linux's default, one jump, from a handler's
 * entry to the next entry or the landing, took 35 microseconds on the
 * thread's stack and 24 on the coroutine's where every jump was overtaken,
 * and 46 to 58 at the median, 75 at most, at this period; at a period of 35
 * the loop on the thread's stack landed 25 times in 50,000 entries, and at
 * 25 and below once. The detection off, 7 to 15; without the sanitizer 2 to
 * 4. So the old form ended at 100 only on a core less than 1.7 to 2.9 times
 * slower than that one, and this one ends on any. */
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
#include <time.h>
#include <ucontext.h>
typedef int64_t (*jst_cb_t)(int64_t);
static sigjmp_buf jst_env;
static volatile int64_t jst_entered, jst_slow;
static void jst_alarm(int sig) {
    (void)sig;
    if (jst_entered >= jst_slow) {
        struct itimerval none;
        memset(&none, 0, sizeof none);
        setitimer(ITIMER_REAL, &none, NULL);
    } else {
        jst_entered = jst_entered + 1;
        struct timespec a, b;
        clock_gettime(CLOCK_MONOTONIC, &a);
        do clock_gettime(CLOCK_MONOTONIC, &b);
        while ((b.tv_sec - a.tv_sec) * 1000000000L + (b.tv_nsec - a.tv_nsec) < 200000L);
    }
    siglongjmp(jst_env, 1);
}
static inline int64_t jst_run(jst_cb_t cb, int64_t want, int64_t slow) {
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
    jst_entered = 0;
    jst_slow = slow;
    sigsetjmp(jst_env, 1);
    jumps = jumps + 1;
    if (jumps == 1 && setitimer(ITIMER_REAL, &t, NULL) != 0) return -3;
    if (jumps > want) {
        sigprocmask(SIG_BLOCK, &alarm, NULL);
        memset(&t, 0, sizeof t);
        setitimer(ITIMER_REAL, &t, NULL);
        return want;
    }
    if (jumps > 1 && jst_entered >= jst_slow) {
        struct itimerval once;
        memset(&once, 0, sizeof once);
        once.it_value.tv_usec = 100;
        setitimer(ITIMER_REAL, &once, NULL);
    }
    for (;;) sum = sum + (uint64_t)cb(jumps);
}
static ucontext_t jst_caller, jst_co;
static jst_cb_t jst_co_cb;
static int64_t jst_co_want, jst_co_slow, jst_co_result;
static void jst_co_body(void) { jst_co_result = jst_run(jst_co_cb, jst_co_want, jst_co_slow); }
static inline int64_t jst_run_on_coroutine(jst_cb_t cb, int64_t want, int64_t slow) {
    size_t size = (size_t)1 << 20;
    char *stack = malloc(size);
    if (stack == NULL) return -4;
    jst_co_cb = cb;
    jst_co_want = want;
    jst_co_slow = slow;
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
