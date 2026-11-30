/* Defect d-lane-fakestack-1 (lane push3): a context loaded on one thread
 * gives the mask it keeps to that thread alone. Two shapes. A thread holding
 * SIGUSR1 waits while another switches contexts 1,000 times, by
 * `swapcontext` into a coroutine and back, then by `setcontext` back to a
 * point it saved, each context keeping a mask that lets SIGUSR1 through; the
 * holder then reads its own mask. And every thread its own watchdog, as lane
 * route-sig2's case (`fixedbugs-a-watchdog-on-each-of-four-threads-jumps-
 * back-into-its-own-loop`), its handler leaving by `setcontext` to the point
 * the thread's loop saved by `getcontext`: one timer of the process's, every
 * 100 microseconds (1 millisecond under Linux's sanitizer, whose jumps take
 * longer: that case says why), and on whichever thread takes the alarm its
 * handler loads that thread's own context, or returns where the thread is not
 * in its loop. A thread whose round has ended holds the alarm, so the others
 * take it; one that took none for 30 seconds gives its round up and returns
 * the jumps it had, so a wrong runtime ends rather than hangs. Each handler
 * runs on its thread's own stack: Darwin's `setcontext` leaves the kernel's
 * on-the-alternate-stack flag as it was, never as the context saved it, so
 * a handler on an alternate stack left by it leaves its thread flagged there,
 * the stack never given back (`sigaltstack` refuses `SS_DISABLE`), and the
 * sanitizer's thread end stops at its own check (measured on this Mac, C
 * alone: three such loads, `SS_ONSTACK` read after, `SS_DISABLE` refused). */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <ucontext.h>
#if defined(__linux__) && defined(__has_feature)
#if __has_feature(address_sanitizer)
#define MKS_PERIOD_US 1000
#endif
#endif
#ifndef MKS_PERIOD_US
#define MKS_PERIOD_US 100
#endif
#define MKS_GIVE_UP_NS ((int64_t)30 * 1000 * 1000 * 1000)

typedef int64_t (*mks_cb_t)(int64_t);

/* ---- a thread holding SIGUSR1 while another switches ---- */

static atomic_int mks_ready, mks_done;

static void *mks_holder(void *arg) {
    sigset_t s, now;
    sigemptyset(&s);
    sigaddset(&s, SIGUSR1);
    pthread_sigmask(SIG_BLOCK, &s, NULL);
    atomic_store(&mks_ready, 1);
    while (!atomic_load(&mks_done)) {
        struct timespec t = {0, 100000};
        nanosleep(&t, NULL);
    }
    pthread_sigmask(SIG_BLOCK, NULL, &now);
    *(int *)arg = sigismember(&now, SIGUSR1);
    return NULL;
}

static ucontext_t mks_main_ctx, mks_co_ctx;
static _Alignas(16) char mks_co_stack[64 << 10];

static void mks_co(void) {
    for (;;) swapcontext(&mks_co_ctx, &mks_main_ctx);
}

/* `n` switches on the calling thread, SIGUSR1 let through there: `how` 0 by
 * `swapcontext` into a coroutine and back, 1 by `setcontext` back to a point
 * saved by `getcontext`. 1 where the holder still holds SIGUSR1 after them, 0
 * where it does not, negative where a call failed. */
static inline int64_t mks_hold_across(int64_t how, int64_t n) {
    sigset_t open;
    sigemptyset(&open);
    sigaddset(&open, SIGUSR1);
    pthread_sigmask(SIG_UNBLOCK, &open, NULL);
    atomic_store(&mks_ready, 0);
    atomic_store(&mks_done, 0);
    int held = -1;
    pthread_t t;
    if (pthread_create(&t, NULL, mks_holder, &held) != 0) return -1;
    while (!atomic_load(&mks_ready)) {
        struct timespec w = {0, 100000};
        nanosleep(&w, NULL);
    }
    if (how == 0) {
        if (getcontext(&mks_co_ctx) != 0) return -2;
        mks_co_ctx.uc_stack.ss_sp = mks_co_stack;
        mks_co_ctx.uc_stack.ss_size = sizeof mks_co_stack;
        mks_co_ctx.uc_link = NULL;
        makecontext(&mks_co_ctx, mks_co, 0);
        for (int64_t i = 0; i < n; i += 1) swapcontext(&mks_main_ctx, &mks_co_ctx);
    } else {
        static volatile int64_t done;
        done = 0;
        getcontext(&mks_main_ctx);
        if (done < n) {
            done = done + 1;
            setcontext(&mks_main_ctx);
        }
    }
    atomic_store(&mks_done, 1);
    pthread_join(t, NULL);
    return held;
}

/* ---- every thread its own watchdog, leaving by `setcontext` ---- */

static _Thread_local ucontext_t mks_loop;
static _Thread_local volatile int mks_armed;
static _Thread_local volatile int64_t mks_jumps;

static void mks_alarm(int sig) {
    (void)sig;
    if (!mks_armed) return;
    mks_armed = 0;
    setcontext(&mks_loop);
}

/* C a callback calls, a frame of its own on C's stack. */
__attribute__((noinline)) static int64_t mks_touch(int64_t n) {
    volatile int64_t pad[64];
    for (int i = 0; i < 64; i += 1) pad[i] = n + i;
    return pad[0] * 2 + pad[63] - 63;
}

static inline void mks_held(int held) {
    sigset_t s;
    sigemptyset(&s);
    sigaddset(&s, SIGALRM);
    pthread_sigmask(held ? SIG_BLOCK : SIG_UNBLOCK, &s, NULL);
}

static int64_t mks_now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int64_t)t.tv_sec * 1000000000 + (int64_t)t.tv_nsec;
}

/* The handler installed, SIGALRM held on the calling thread and on every
 * thread it starts after, and the timer started. */
static inline int64_t mks_start(void) {
    mks_held(1);
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = mks_alarm;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -1;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = MKS_PERIOD_US;
    t.it_interval.tv_usec = MKS_PERIOD_US;
    return setitimer(ITIMER_REAL, &t, NULL) == 0 ? 1 : -2;
}

static inline int64_t mks_stop(void) {
    struct itimerval t;
    memset(&t, 0, sizeof t);
    return setitimer(ITIMER_REAL, &t, NULL) == 0 ? 1 : -1;
}

/* This thread's watchdog: `want` loads of the point its loop saved; the
 * jumps it had where no alarm came for 30 seconds. */
static inline int64_t mks_run(mks_cb_t cb, int64_t want) {
    static volatile uint64_t sum;
    mks_jumps = 0;
    mks_held(0);
    getcontext(&mks_loop);
    int64_t since = mks_now();
    /* Asked before it is counted, so an alarm taken before the handler is
     * disarmed and the signal held lands here again and ends the round the
     * same way, counting nothing. */
    if (mks_jumps >= want) {
        mks_armed = 0;
        mks_held(1);
        return mks_jumps;
    }
    mks_jumps = mks_jumps + 1;
    mks_armed = 1;
    for (;;) {
        sum = sum + (uint64_t)cb(mks_jumps);
        if (mks_now() - since > MKS_GIVE_UP_NS) {
            mks_armed = 0;
            mks_held(1);
            return mks_jumps - 1;
        }
    }
}
