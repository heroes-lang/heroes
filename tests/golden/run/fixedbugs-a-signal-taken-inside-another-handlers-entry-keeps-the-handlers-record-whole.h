/* Defect d-lane-ci17triage-4 (lane ci17triage, step 265d): each round leaves
 * an alarm's handler by a jump out of it, `TKR_LEFT` frames down, so its frames
 * are kept as left, then takes a SIGPROF `TKR_BELOW` frames down, below them,
 * whose handler's entry walks the left frames and removes them; meanwhile a
 * thread of the program's own C sends SIGPROF to the round's thread again and
 * again, and its handler, installed with `SA_NODEFER`, counts and returns, so
 * it is taken inside other handlers' entries and returns, the runtime's
 * bookkeeping of them among them. The sender waits `TKR_GAP_NS` between
 * sends: on Darwin 5 microseconds, longer than a handler whose record is kept
 * with signals held takes there (2.4 to 2.6 microseconds; sent every 2, they
 * outran it and nested until the stack ended, exit 132), elsewhere 2 at
 * `-O0` and 3 at `-O2`, which Linux arm64's handler keeps up with, and 20
 * under the sanitizer; at `-O2` the rounds are three times as many, since
 * there each is short. POSIX's signals and
 * threads, which a platform without them lacks: such a platform is told the
 * header is missing and skips the case. Nothing here allocates or prints.
 *
 * Added 2026-12-03, defect 3043: the pace above bet on the host. Where a
 * host takes longer than the gap to handle one send, the sends nest without
 * bound and the case's own C runs off its stack: this header driven by a C
 * `main` with no Heroes runtime died so 10 runs of 10 in an x86-64
 * container this Mac emulates, exit 139 with nothing said, the signature
 * of the case's one red at `-O0` on the CI's Linux x86-64 leg, whose host
 * was not measured. So the sender now holds one
 * send in flight, waiting until it is counted before the gap, and holds
 * while the handler last ran more than `TKR_DEEP` below `tkr_run`'s frame,
 * which it notes at every count: a host of any speed nests a bounded depth.
 * The case keeps its power: on this Mac at `-O0`, the same sender in a copy
 * that reports the depth ran the handler 15 KiB deep at most, and the
 * runtime before step 265d was refused by this case as by its first sender. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#define TKR_LEFT 8
#define TKR_BELOW 64
#define TKR_DEEP ((uintptr_t)256 << 10)
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define TKR_GAP_NS 20000
#define TKR_SCALE 1
#endif
#endif
#ifndef TKR_GAP_NS
#if defined(__APPLE__)
#define TKR_GAP_NS 5000
#elif defined(__OPTIMIZE__)
#define TKR_GAP_NS 3000
#else
#define TKR_GAP_NS 2000
#endif
#if defined(__OPTIMIZE__)
#define TKR_SCALE 3
#else
#define TKR_SCALE 1
#endif
#endif
static sigjmp_buf tkr_env;
static atomic_long tkr_prof = 0;
static atomic_int tkr_done = 0;
static pthread_t tkr_target;
/* Where the SIGPROF handler last ran, and `tkr_run`'s frame, which the
 * sender reads the depth against. */
static _Atomic uintptr_t tkr_at = 0;
static uintptr_t tkr_top = 0;

static void tkr_alarm(int sig) {
    (void)sig;
    siglongjmp(tkr_env, 1);
}

static void tkr_count(int sig) {
    (void)sig;
    volatile char here = 0;
    atomic_store(&tkr_at, (uintptr_t)&here);
    atomic_fetch_add(&tkr_prof, 1);
}

static int64_t tkr_now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int64_t)t.tv_sec * 1000000000 + t.tv_nsec;
}

static void *tkr_send(void *unused) {
    (void)unused;
    while (!atomic_load(&tkr_done)) {
        for (uintptr_t at = atomic_load(&tkr_at); at < tkr_top && tkr_top - at > TKR_DEEP && !atomic_load(&tkr_done);
             at = atomic_load(&tkr_at)) {
        }
        long seen = atomic_load(&tkr_prof);
        if (pthread_kill(tkr_target, SIGPROF) != 0) break;
        while (atomic_load(&tkr_prof) == seen && !atomic_load(&tkr_done)) {
        }
        if (TKR_GAP_NS > 0) {
            int64_t until = tkr_now() + TKR_GAP_NS;
            while (tkr_now() < until) {
            }
        }
    }
    return 0;
}

/* `n` frames down, then `sig` raised. */
__attribute__((noinline)) static int64_t tkr_deep(int n, int sig) {
    volatile char pad[128];
    pad[0] = (char)n;
    if (n > 0) return tkr_deep(n - 1, sig) + pad[0];
    raise(sig);
    return pad[0];
}

/* `rounds` rounds (three times as many at `-O2` without the sanitizer): 1 where
 * every one ran and the sender's signals were taken, 0 where they were not,
 * -1 where a handler or the sender could not be had. */
static inline int64_t tkr_run(int64_t rounds) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = tkr_alarm;
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -1;
    sa.sa_handler = tkr_count;
    sa.sa_flags = SA_NODEFER;
    if (sigaction(SIGPROF, &sa, NULL) != 0) return -1;
    tkr_target = pthread_self();
    volatile char top = 0;
    tkr_top = (uintptr_t)&top;
    atomic_store(&tkr_at, tkr_top);
    sigset_t prof, was;
    sigemptyset(&prof);
    sigaddset(&prof, SIGPROF);
    pthread_sigmask(SIG_BLOCK, &prof, &was);
    pthread_t sender;
    int made = pthread_create(&sender, NULL, tkr_send, NULL);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    if (made != 0) return -1;
    static volatile int64_t done;
    const int64_t want = rounds * TKR_SCALE;
    done = 0;
    while (done < want) {
        if (sigsetjmp(tkr_env, 1) == 0) (void)tkr_deep(TKR_LEFT, SIGALRM);
        (void)tkr_deep(TKR_BELOW, SIGPROF);
        done = done + 1;
    }
    atomic_store(&tkr_done, 1);
    pthread_sigmask(SIG_BLOCK, &prof, NULL);
    pthread_join(sender, NULL);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    return atomic_load(&tkr_prof) > want ? 1 : 0;
}
