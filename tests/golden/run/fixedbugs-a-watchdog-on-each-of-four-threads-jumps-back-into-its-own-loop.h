/* Defect d-lane-route-sig-1 (lane route-sig2): every thread its own watchdog.
 * One timer of the process's, every 100 microseconds (1 millisecond under
 * Linux's sanitizer, below); on whichever thread
 * takes the alarm, its handler `siglongjmp`s back to the head of that
 * thread's own loop of C calling a Heroes function back, by a buffer of the
 * thread's own, or returns where the thread is not in its loop. Each jump so
 * lands in the function the signal interrupted, on its own thread. With
 * `onstack`, each thread's handler runs on an alternate stack of its own. */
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
#include <sys/mman.h>
#include <sys/time.h>
/* The alarm's period: 100 microseconds, and 1 millisecond in Linux under
 * AddressSanitizer, where a jump from the handler's `siglongjmp` to its
 * landing took 47 to 334 microseconds on average a thread (lane route-sig2's
 * probe, Linux arm64, 2,000 jumps a thread; about 1 plain): on an alternate
 * stack the sanitizer's `__asan_handle_no_return` clears the shadow of the
 * thread's whole stack and, on `main`, reads `/proc/self/maps` through
 * `pthread_getattr_np` (lldb's backtrace of a run that never ended), so with
 * the shorter period every jump took the next alarm before it landed and the
 * round never ended.
 *
 * SINCE DEFECT 3290 THE PERIOD DECIDES HOW OFTEN, NEVER WHETHER: a thread's
 * round ends on the alarms its handler took, and at the `want`th the handler
 * disarms itself before it jumps, so a later alarm on that thread returns,
 * the jump then under way lands whatever a jump costs, and the round ends
 * there, returning `want`. One timer serves every thread, so no thread can
 * stop it for itself, and its alarms stay periodic. The period now says how
 * often an alarm finds a loop rather than a jump still under way, and stays a
 * millisecond under Linux's sanitizer for that. Counted by landings, a round
 * whose every jump took at least the period never ended on any core: defect
 * 3248's case, a watchdog at 100 microseconds, ended so at the CI's 600 s
 * limit on Linux arm64 at `--sanitize -O0`. */
#if defined(__linux__) && defined(__has_feature)
#if __has_feature(address_sanitizer)
#define WDE_PERIOD_US 1000
#endif
#endif
#ifndef WDE_PERIOD_US
#define WDE_PERIOD_US 100
#endif
typedef int64_t (*wde_cb_t)(int64_t);
static _Thread_local sigjmp_buf wde_env;
static _Thread_local volatile int wde_armed;
static _Thread_local volatile int64_t wde_jumps, wde_entries, wde_want;
static void wde_alarm(int sig) {
    (void)sig;
    if (!wde_armed) return;
    wde_entries = wde_entries + 1;
    if (wde_entries >= wde_want) wde_armed = 0;
    siglongjmp(wde_env, 1);
}
/* C a callback calls, a frame of its own on C's stack. */
__attribute__((noinline)) static int64_t wde_touch(int64_t n) {
    volatile int64_t pad[64];
    for (int i = 0; i < 64; i += 1) pad[i] = n + i;
    return pad[0] * 2 + pad[63] - 63;
}
static inline void wde_held(int held) {
    sigset_t s;
    sigemptyset(&s);
    sigaddset(&s, SIGALRM);
    pthread_sigmask(held ? SIG_BLOCK : SIG_UNBLOCK, &s, NULL);
}
/* The handler installed, SIGALRM held on the calling thread and on every
 * thread it starts after, and the timer started. */
static inline int64_t wde_start(int64_t onstack) {
    wde_held(1);
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = wde_alarm;
    sa.sa_flags = onstack ? SA_ONSTACK : 0;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -1;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = WDE_PERIOD_US;
    t.it_interval.tv_usec = WDE_PERIOD_US;
    return setitimer(ITIMER_REAL, &t, NULL) == 0 ? 1 : -2;
}
static inline int64_t wde_stop(void) {
    struct itimerval t;
    memset(&t, 0, sizeof t);
    return setitimer(ITIMER_REAL, &t, NULL) == 0 ? 1 : -1;
}
/* This thread's watchdog: `want` jumps back into its loop, on an alternate
 * stack of its own where `onstack`, the thread's own given back after. */
static inline int64_t wde_run(wde_cb_t cb, int64_t want, int64_t onstack) {
    static volatile uint64_t sum;
    size_t alt_size = (size_t)1 << 18;
    void *alt = NULL;
    stack_t before;
    memset(&before, 0, sizeof before);
    if (onstack) {
        alt = mmap(NULL, alt_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
        if (alt == MAP_FAILED) return -1;
        stack_t s;
        memset(&s, 0, sizeof s);
        s.ss_sp = alt;
        s.ss_size = alt_size;
        if (sigaltstack(&s, &before) != 0) return -2;
    }
    wde_jumps = 0;
    wde_entries = 0;
    wde_want = want;
    wde_held(0);
    sigsetjmp(wde_env, 1);
    /* Asked before it is counted, so an alarm taken before the handler is
     * disarmed and the signal held lands here again and ends the round the
     * same way, counting nothing (the shape that read one jump more in the
     * watchdog beside two threads, Linux arm64 `--sanitize`). */
    if (wde_entries >= want) {
        wde_armed = 0;
        wde_held(1);
        if (onstack) {
            sigaltstack(&before, NULL);
            munmap(alt, alt_size);
        }
        return want;
    }
    wde_jumps = wde_jumps + 1;
    wde_armed = 1;
    for (;;) sum = sum + (uint64_t)cb(wde_jumps);
}
