/* Defect 3043 (lane r3043): a storm of `SA_NODEFER` signals whose sends a
 * host could not follow nested its handlers far past the eight entries the
 * runtime keeps of the handlers a thread stands in (`HERO_SIG_DEPTH`,
 * `parts/sigguard.c`), every deeper one counted as lost, and nested so on a
 * host no case can choose. Here a handler makes that depth itself, with no
 * thread and no pace: each round leaves an alarm's handler by a jump out of
 * it, `TN_LEFT` frames down, then raises SIGPROF `TN_BELOW` frames down,
 * whose handler, installed with `SA_NODEFER`, raises SIGPROF again from
 * inside itself until `TN_NEST` handlers stand, eight recorded and the rest
 * lost, and each returns in turn. Every level's entry and return go through
 * the runtime's bookkeeping, and the call back into the program after the
 * rounds asks that no handler stands. POSIX's signals and jumps, not C11's:
 * the Windows target's C refuses this header at its first `sigjmp_buf`, so
 * the net builds the case nowhere there (`tests/harness/platform_skips.hero`,
 * `unbuildable_on_windows`; defect 3048). Nothing here allocates or prints. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#define TN_LEFT 8
#define TN_BELOW 16
#define TN_NEST 64
static sigjmp_buf tn_env;
static volatile sig_atomic_t tn_depth = 0;
static volatile sig_atomic_t tn_deepest = 0;
static volatile int64_t tn_returned = 0;

static void tn_alarm(int sig) {
    (void)sig;
    siglongjmp(tn_env, 1);
}

static void tn_nest(int sig) {
    tn_depth = tn_depth + 1;
    if (tn_depth > tn_deepest) tn_deepest = tn_depth;
    if (tn_depth < TN_NEST) raise(sig);
    tn_returned = tn_returned + 1;
    tn_depth = tn_depth - 1;
}

/* `n` frames down, then `sig` raised. */
__attribute__((noinline)) static int64_t tn_deep(int n, int sig) {
    volatile char pad[128];
    pad[0] = (char)n;
    if (n > 0) return tn_deep(n - 1, sig) + pad[0];
    raise(sig);
    return pad[0];
}

/* `rounds` rounds: 1 where every one ran and every level of every nest
 * returned, 0 where not, -1 where a handler could not be had. */
static inline int64_t tn_run(int64_t rounds) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = tn_alarm;
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -1;
    sa.sa_handler = tn_nest;
    sa.sa_flags = SA_NODEFER;
    if (sigaction(SIGPROF, &sa, NULL) != 0) return -1;
    static volatile int64_t done;
    done = 0;
    tn_returned = 0;
    while (done < rounds) {
        if (sigsetjmp(tn_env, 1) == 0) (void)tn_deep(TN_LEFT, SIGALRM);
        (void)tn_deep(TN_BELOW, SIGPROF);
        done = done + 1;
    }
    return tn_returned == rounds * TN_NEST && tn_deepest == TN_NEST && tn_depth == 0 ? 1 : 0;
}
