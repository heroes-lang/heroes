/* Defect 3293 (lane r-3293): a handler installed with `SA_NODEFER` and
 * slower than its signal is entered again before it returns, one level a
 * signal, until the stack ends. Here the handler makes that nest itself, with
 * no timer and no pace, so every host reaches the stack's end: it raises its
 * own signal from inside itself, without bound, on the thread's own stack.
 * POSIX's `sigaction`, not C11's: the net builds the case nowhere on Windows
 * (`tests/harness/platform_skips.hero`). Nothing here allocates or prints. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <signal.h>
#include <stdint.h>
#include <string.h>

static volatile sig_atomic_t nb_depth = 0;

static void nb_nest(int sig) {
    nb_depth = nb_depth + 1;
    raise(sig);
    nb_depth = nb_depth - 1;
}

/* The nest begun on the thread's own stack: -1 where the handler could not
 * be had, and no return otherwise. */
static inline int64_t nb_run(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = nb_nest;
    sa.sa_flags = SA_NODEFER;
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -1;
    raise(SIGUSR1);
    return nb_depth;
}
