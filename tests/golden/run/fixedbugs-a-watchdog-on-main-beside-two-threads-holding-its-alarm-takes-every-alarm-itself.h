/* Defect d-lane-route-sig-1 (lane route-sig2): the watchdog of d-lane-sig5-1's
 * case on `main`, its alarm repeating every 100 microseconds and each
 * `siglongjmp`ing out of whatever it interrupted back to the head of a loop of
 * C calling a Heroes function back, beside two threads the program started
 * holding SIGALRM, one running C alone and one calling a Heroes function back
 * from C. Every jump lands back in the watchdog's loop, which the signal
 * interrupted on `main`; a handler that runs on another thread counts itself
 * a stray and returns, so the case reads where the alarm went rather than
 * what a jump from there would have broken. Four rounds: on the thread's own
 * stack; on an alternate stack (`SA_ONSTACK`); saved by `setjmp` and left by
 * `longjmp`; and armed by `sigprocmask` rather than `pthread_sigmask`. */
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
#include <unistd.h>
typedef int64_t (*wdt_cb_t)(int64_t);
static sigjmp_buf wdt_env;
static jmp_buf wdt_plain;
static char wdt_alt[1 << 18];
static pthread_t wdt_owner;
static volatile int wdt_how;
static volatile int wdt_ready;
static volatile int wdt_stopping;
static volatile long wdt_stray;
static void wdt_alarm(int sig) {
    (void)sig;
    if (!pthread_equal(pthread_self(), wdt_owner)) {
        wdt_stray = wdt_stray + 1;
        return;
    }
    if (wdt_how & 2) longjmp(wdt_plain, 1);
    siglongjmp(wdt_env, 1);
}
/* C a callback calls, a frame of its own on C's stack. */
__attribute__((noinline)) static int64_t wdt_touch(int64_t n) {
    volatile int64_t pad[64];
    for (int i = 0; i < 64; i += 1) pad[i] = n + i;
    return pad[0] * 2 + pad[63] - 63;
}
/* SIGALRM held on the calling thread, and a thread it starts after. */
static inline int64_t wdt_hold(void) {
    sigset_t s;
    sigemptyset(&s);
    sigaddset(&s, SIGALRM);
    return pthread_sigmask(SIG_BLOCK, &s, NULL);
}
/* A thread beside the watchdog, holding SIGALRM: C alone (`back` 0), or C
 * calling `cb` back, until the watchdog stops; the rounds made. */
static inline int64_t wdt_beside(wdt_cb_t cb, int64_t back) {
    wdt_hold();
    __atomic_fetch_add(&wdt_ready, 1, __ATOMIC_SEQ_CST);
    int64_t rounds = 0;
    volatile int64_t sum = 0;
    while (!wdt_stopping) {
        sum = sum + (back ? cb(rounds) : wdt_touch(rounds));
        rounds += 1;
    }
    return rounds;
}
static inline int64_t wdt_wait_ready(int64_t n) {
    while (__atomic_load_n(&wdt_ready, __ATOMIC_SEQ_CST) < n) usleep(100);
    return n;
}
static inline int64_t wdt_stop(void) {
    wdt_stopping = 1;
    return 1;
}
static inline int64_t wdt_strays(void) { return wdt_stray; }
/* `want` jumps; `how`: 1 on an alternate stack (the thread's own given back
 * after), 2 by `setjmp` and `longjmp`, 4 the alarm let through by
 * `sigprocmask`. With 2 the handler is installed `SA_NODEFER`: glibc's
 * `setjmp` keeps no mask and its `longjmp` gives none back, so a handler that
 * held its own signal would leave it held after the jump, and the loop would
 * wait for an alarm that never comes (Linux arm64, this case's first run). */
static inline int64_t wdt_run(wdt_cb_t cb, int64_t want, int64_t how) {
    static volatile int64_t jumps;
    static volatile uint64_t sum;
    stack_t before;
    memset(&before, 0, sizeof before);
    wdt_owner = pthread_self();
    wdt_how = (int)how;
    if (how & 1) {
        stack_t s;
        memset(&s, 0, sizeof s);
        s.ss_sp = wdt_alt;
        s.ss_size = sizeof wdt_alt;
        if (sigaltstack(&s, &before) != 0) return -1;
    }
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = wdt_alarm;
    sa.sa_flags = ((how & 1) ? SA_ONSTACK : 0) | ((how & 2) ? SA_NODEFER : 0);
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -2;
    sigset_t alarm;
    sigemptyset(&alarm);
    sigaddset(&alarm, SIGALRM);
    if (how & 4) {
        sigprocmask(SIG_UNBLOCK, &alarm, NULL);
    } else {
        pthread_sigmask(SIG_UNBLOCK, &alarm, NULL);
    }
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = 100;
    t.it_interval.tv_usec = 100;
    jumps = 0;
    if (how & 2) {
        setjmp(wdt_plain);
    } else {
        sigsetjmp(wdt_env, 1);
    }
    jumps = jumps + 1;
    if (jumps == 1 && setitimer(ITIMER_REAL, &t, NULL) != 0) return -3;
    if (jumps > want) {
        memset(&t, 0, sizeof t);
        setitimer(ITIMER_REAL, &t, NULL);
        pthread_sigmask(SIG_BLOCK, &alarm, NULL);
        if (how & 1) sigaltstack(&before, NULL);
        return jumps - 1;
    }
    for (;;) sum = sum + (uint64_t)cb(jumps);
}
