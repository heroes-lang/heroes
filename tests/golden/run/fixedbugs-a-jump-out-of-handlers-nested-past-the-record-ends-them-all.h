/* Defect d-lane-cposix-2 (lane fakestack): a handler installed `SA_NODEFER`
 * raises its own signal again inside itself, `depth` handlers deep, and the
 * innermost `siglongjmp`s back to the loop that raised the first; then the
 * loop calls a Heroes function back. Every jump lands in the loop's own
 * function, which the first `raise` left: it leaves every handler, the ones
 * the runtime's record of handlers had no room for among them (it holds 8).
 * With `onstack`, the handlers run on an alternate stack of the thread's. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
typedef int64_t (*nr_cb_t)(int64_t);
static sigjmp_buf nr_env;
static volatile int nr_depth;
static volatile int nr_want;
static void nr_handler(int sig) {
    (void)sig;
    nr_depth += 1;
    if (nr_depth < nr_want) raise(SIGUSR1);
    siglongjmp(nr_env, 1);
}
/* `rounds` rounds of handlers `depth` deep, each ended by a jump back here
 * and followed by a call of `cb`; the sum of `cb`'s answers, or a negative
 * number where the handler or the alternate stack could not be installed. */
static inline int64_t nr_run(nr_cb_t cb, int64_t depth, int64_t rounds, int64_t onstack) {
    size_t alt_size = (size_t)1 << 20;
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
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = nr_handler;
    sa.sa_flags = SA_NODEFER | (onstack ? SA_ONSTACK : 0);
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -3;
    static volatile int64_t sum;
    static volatile int64_t round;
    sum = 0;
    for (round = 0; round < rounds; round += 1) {
        nr_depth = 0;
        nr_want = (int)depth;
        if (sigsetjmp(nr_env, 1) == 0) raise(SIGUSR1);
        sum = sum + cb(nr_depth);
    }
    signal(SIGUSR1, SIG_DFL);
    if (onstack) {
        sigaltstack(&before, NULL);
        munmap(alt, alt_size);
    }
    return sum;
}
