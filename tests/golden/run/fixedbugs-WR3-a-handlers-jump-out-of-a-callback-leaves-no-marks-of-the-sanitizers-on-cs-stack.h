/* A C watchdog of one alarm, whose handler `siglongjmp`s to where the watch
 * began, over a callback and over frames of C's 100,000 bytes each between the
 * two; and, where it has landed, a C function whose own 900,000 bytes stand
 * where those frames stood. The same jump made from inside a C call the
 * callback makes, by the handler or by C itself, and with the handler on the
 * thread's own stack or on the alternate one. Each frame is larger than the
 * 65,536 bytes past which the sanitizer keeps a local on the stack it belongs
 * to, whatever its settings. */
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

typedef int64_t (*mks_cb)(int64_t);
static sigjmp_buf mks_env;
static volatile sig_atomic_t mks_armed;
static char mks_alternate[131072];
/* Keeps a frame's array standing at every level. */
#define MKS_KEPT(p) __asm__ volatile("" : : "r"(p) : "memory")

static void mks_rang(int sig) {
    (void)sig;
    if (!mks_armed) return;
    mks_armed = 0;
    siglongjmp(mks_env, 1);
}

static __attribute__((noinline)) void mks_arm(void) {
    struct itimerval once = {{0, 0}, {0, 200}};
    mks_armed = 1;
    setitimer(ITIMER_REAL, &once, NULL);
}

/* C, `n` frames deep, in a loop the alarm finds it in. */
static __attribute__((noinline)) int64_t mks_spin(int64_t n) {
    char own[100000];
    MKS_KEPT(own);
    if (n > 0) return mks_spin(n - 1) + own[0];
    mks_arm();
    volatile int64_t at = 0;
    for (;;) at = at + 1;
}

/* C, `n` frames deep, making the jump itself. */
static __attribute__((noinline)) int64_t mks_throw(int64_t n) {
    char own[100000];
    MKS_KEPT(own);
    if (n > 0) return mks_throw(n - 1) + own[0];
    siglongjmp(mks_env, 1);
}

/* Calls `cb(1)` below `n` more frames of its own. */
static __attribute__((noinline)) int64_t mks_deep(mks_cb cb, int64_t n) {
    char own[100000];
    MKS_KEPT(own);
    int64_t answer = n > 0 ? mks_deep(cb, n - 1) : cb(1);
    MKS_KEPT(own);
    return answer;
}

/* Writes and reads 900,000 bytes of C's stack, as a library built without the
 * sanitizer does: its frame clears no mark, and its `memset` is the one the
 * sanitizer watches, which reads them. */
__attribute__((noinline, no_sanitize("address"))) static int64_t mks_fill(void) {
    char room[900000];
    memset(room, 1, sizeof room);
    MKS_KEPT(room);
    return room[7];
}

/* Watches one call; 1 where the jump landed and the bytes there were C's. */
static __attribute__((noinline)) int64_t mks_watch(mks_cb cb, int64_t alternate) {
    stack_t other, before;
    memset(&other, 0, sizeof other);
    other.ss_sp = mks_alternate;
    other.ss_size = sizeof mks_alternate;
    if (alternate) sigaltstack(&other, &before);
    struct sigaction taken;
    memset(&taken, 0, sizeof taken);
    taken.sa_handler = mks_rang;
    taken.sa_flags = alternate ? SA_ONSTACK : 0;
    sigaction(SIGALRM, &taken, NULL);
    if (sigsetjmp(mks_env, 1) == 0) {
        mks_deep(cb, 6);
        return 0;
    }
    if (alternate) sigaltstack(&before, NULL);
    return mks_fill();
}
