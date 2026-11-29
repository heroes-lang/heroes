/* Defect d-lane-route-sig-1 (lane route-sig2), the shape beside it: a buffer
 * saved on `main` (`sigsetjmp`), and a signal raised on a second thread whose
 * handler jumps to it, which C leaves undefined: the second thread would run
 * on `main`'s stack, over its live frames. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
typedef int64_t (*xj_cb_t)(int64_t);
static sigjmp_buf xj_env;
static void xj_leave(int sig) {
    (void)sig;
    siglongjmp(xj_env, 1);
}
/* The handler installed, the buffer saved here, on the calling thread, and
 * `cb` called; -1 where a jump came back to it. */
static inline int64_t xj_run(xj_cb_t cb) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = xj_leave;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -2;
    if (sigsetjmp(xj_env, 1) != 0) return -1;
    return cb(0);
}
/* SIGUSR1 raised on the calling thread. */
static inline int64_t xj_raise(int64_t n) {
    raise(SIGUSR1);
    return n;
}
