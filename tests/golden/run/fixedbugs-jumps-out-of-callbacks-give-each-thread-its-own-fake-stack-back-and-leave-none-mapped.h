/* Defect d-lane-route-sig2-3 (lane fakestack): a watchdog whose handler
 * jumps out of callbacks, and what the sanitizer's fake stacks are after each
 * landing. One timer of the process's, every 100 microseconds (1 millisecond
 * in Linux under the sanitizer, whose jumps take longer: the case
 * `fixedbugs-a-watchdog-on-each-of-four-threads-jumps-back-into-its-own-loop`
 * says why); on whichever thread takes the alarm, its handler leaves for the
 * head of that thread's own loop of C calling a Heroes function back, by
 * `siglongjmp` (`how` 0 and 1) or by `setcontext` to a context the loop saved
 * (`how` 2), or returns where the thread is not in its loop. With `how` 1 the
 * function called back calls C that calls a second one back, so a jump leaves
 * two callbacks and the door between them. With `onstack`, each thread's
 * handler runs on an alternate stack of its own.
 *
 * Under AddressSanitizer, with use-after-return detection on (Linux's
 * default, and asked here of Darwin's, whose default is off), each landing
 * reads the thread's current fake stack, which must be the one the thread had
 * when its loop began; and, where `alone` says no other thread runs
 * callbacks, after a `siglongjmp` the fake stack the handler found current,
 * where it was not the thread's own (a callback's runtime stack's), must be
 * mapped no more (`msync` answers ENOMEM for a page mapped by nothing).
 * Where other threads run callbacks, each makes a fake stack for every
 * callback, and one may take the range a landing just gave back before the
 * landing reads it (four threads read it so 30 to 117 times a round of
 * 2,000 landings, Linux arm64, where the runtime counted every abandoned
 * fake stack destroyed): there the landing reads the first alone. `fks_wrong`
 * counts every landing that read otherwise. Without the sanitizer nothing is
 * read and the count is 0. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <errno.h>
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <ucontext.h>
#include <unistd.h>
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define FKS_ASAN 1
#endif
#endif
#if defined(FKS_ASAN)
void *__asan_get_current_fake_stack(void);
/* Use-after-return detection on, on Darwin too, so fake stacks are made. */
const char *__asan_default_options(void);
const char *__asan_default_options(void) { return "detect_stack_use_after_return=1"; }
#define FKS_FAKE() __asan_get_current_fake_stack()
#else
#define FKS_FAKE() ((void *)0)
#endif
#if defined(__linux__) && defined(FKS_ASAN)
#define FKS_PERIOD_US 1000
#else
#define FKS_PERIOD_US 100
#endif
typedef int64_t (*fks_cb_t)(int64_t);
static _Thread_local sigjmp_buf fks_env;
static _Thread_local ucontext_t fks_ctx;
static _Thread_local volatile int fks_armed;
static _Thread_local volatile int fks_how;
static _Thread_local volatile int fks_alone;
static _Thread_local void *volatile fks_seen;
static _Thread_local volatile int64_t fks_jumps;
static atomic_long fks_wrongs;
static void fks_alarm(int sig) {
    (void)sig;
    if (!fks_armed) return;
    fks_armed = 0;
    fks_seen = FKS_FAKE();
    if (fks_how == 2) {
        setcontext(&fks_ctx);
        return;
    }
    siglongjmp(fks_env, 1);
}
/* C a callback calls, a frame of its own on C's stack. */
__attribute__((noinline)) static int64_t fks_touch(int64_t n) {
    volatile int64_t pad[64];
    for (int i = 0; i < 64; i += 1) pad[i] = n + i;
    return pad[0] * 2 + pad[63] - 63;
}
/* C a callback calls that calls a second one back. */
__attribute__((noinline)) static int64_t fks_inner(fks_cb_t cb, int64_t n) {
    volatile int64_t pad[16];
    for (int i = 0; i < 16; i += 1) pad[i] = n + i;
    return cb(pad[3]) - 3;
}
static inline void fks_held(int held) {
    sigset_t s;
    sigemptyset(&s);
    sigaddset(&s, SIGALRM);
    pthread_sigmask(held ? SIG_BLOCK : SIG_UNBLOCK, &s, NULL);
}
/* The handler installed, SIGALRM held on the calling thread and on every
 * thread it starts after, and the timer started. */
static inline int64_t fks_start(int64_t onstack) {
    fks_held(1);
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = fks_alarm;
    sa.sa_flags = onstack ? SA_ONSTACK : 0;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -1;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = FKS_PERIOD_US;
    t.it_interval.tv_usec = FKS_PERIOD_US;
    return setitimer(ITIMER_REAL, &t, NULL) == 0 ? 1 : -2;
}
static inline int64_t fks_stop(void) {
    struct itimerval t;
    memset(&t, 0, sizeof t);
    return setitimer(ITIMER_REAL, &t, NULL) == 0 ? 1 : -1;
}
/* The landings that read otherwise, every thread's, since the program began. */
static inline int64_t fks_wrong(void) { return (int64_t)atomic_load(&fks_wrongs); }
/* What a landing reads: the thread's fake stack its own, and after a
 * `siglongjmp` the one the handler found, if another, mapped no more. */
static void fks_landed(void *own) {
    void *now = FKS_FAKE();
    void *seen = fks_seen;
    fks_seen = NULL;
    if (now != own) atomic_fetch_add(&fks_wrongs, 1);
    if (fks_alone && fks_how != 2 && seen != NULL && seen != own) {
        uintptr_t page = (uintptr_t)sysconf(_SC_PAGESIZE);
        if (msync((void *)((uintptr_t)seen & ~(page - 1)), (size_t)page, MS_ASYNC) == 0 || errno != ENOMEM) {
            atomic_fetch_add(&fks_wrongs, 1);
        }
    }
}
/* This thread's watchdog: `want` jumps back into its loop, by `how`, on an
 * alternate stack of its own where `onstack`, the thread's own given back
 * after; `alone` where no other thread runs callbacks meanwhile. With `how`
 * 1, `cb` calls C that calls a second callback back. */
static inline int64_t fks_run(fks_cb_t cb, int64_t want, int64_t onstack, int64_t how, int64_t alone) {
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
    void *volatile own = FKS_FAKE();
    fks_jumps = 0;
    fks_how = (int)how;
    fks_alone = (int)alone;
    fks_seen = NULL;
    fks_held(0);
    if (how == 2) {
        getcontext(&fks_ctx);
    } else {
        sigsetjmp(fks_env, 1);
    }
    if (fks_jumps > 0) fks_landed(own);
    /* Asked before it is counted, so an alarm taken before the handler is
     * disarmed and the signal held lands here again and ends the round the
     * same way, counting nothing. */
    if (fks_jumps >= want) {
        fks_armed = 0;
        fks_held(1);
        if (onstack) {
            sigaltstack(&before, NULL);
            munmap(alt, alt_size);
        }
        return fks_jumps;
    }
    fks_jumps = fks_jumps + 1;
    fks_armed = 1;
    for (;;) sum = sum + (uint64_t)cb(fks_jumps);
}
