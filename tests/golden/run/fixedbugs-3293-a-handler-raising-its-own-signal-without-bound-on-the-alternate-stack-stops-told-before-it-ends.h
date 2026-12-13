/* Defect 3293 (lane r-3293): the nest of
 * `fixedbugs-3293-a-handler-raising-its-own-signal-without-bound-stops-told-
 * before-the-threads-stack-ends`, on an alternate signal stack: the handler is
 * installed with `SA_ONSTACK` beside `SA_NODEFER`, so its first level runs on
 * the alternate stack and every level after it nests there. The stack is the
 * program's own, 256 KiB, set before the nest, so where it stands and how large
 * it is are the case's on every platform and under every sanitizer, whoever set
 * one before it. No guard page lies below it, so before the repair the nest
 * wrote past its end over the globals beneath, `global-buffer-overflow` to
 * AddressSanitizer on this Mac. POSIX's `sigaltstack` and `sigaction`, not
 * C11's: built nowhere on Windows
 * (`tests/harness/platform_skips.hero`). Nothing here allocates or prints. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <signal.h>
#include <stdint.h>
#include <string.h>

#define NA_ALT_SIZE (256 * 1024)
static char na_alt[NA_ALT_SIZE] __attribute__((aligned(16)));
static volatile sig_atomic_t na_depth = 0;

static void na_nest(int sig) {
    na_depth = na_depth + 1;
    raise(sig);
    na_depth = na_depth - 1;
}

/* The nest begun on the program's own alternate stack: -1 where the stack or
 * the handler could not be had, and no return otherwise. */
static inline int64_t na_run(void) {
    stack_t ss;
    memset(&ss, 0, sizeof ss);
    ss.ss_sp = na_alt;
    ss.ss_size = NA_ALT_SIZE;
    ss.ss_flags = 0;
    if (sigaltstack(&ss, NULL) != 0) return -1;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = na_nest;
    sa.sa_flags = SA_NODEFER | SA_ONSTACK;
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -1;
    raise(SIGUSR1);
    return na_depth;
}
