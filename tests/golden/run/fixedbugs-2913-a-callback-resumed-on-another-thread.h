/* Defect 2913, panel 263's R16 (its R13 item 12): a callback C suspends inside a call it made and resumes from
 * another thread. A coroutine (`makecontext`, a `malloc`'d stack of 256 KiB) is entered from the main thread; the
 * program's callback calls `xr_yield`, which `swapcontext`s back to the main thread inside that C call; then a thread
 * of C's own (`pthread_create`) switches to the coroutine's context again, where the C call returns into the
 * callback and the callback goes on and returns, on that thread; the coroutine's end lands on the thread by
 * `uc_link`, which returns and is joined. The critic's fourth reading's `xr.h`, word for word but for this comment
 * (`docs/panel/263-reports/evidence-fourth.tar.xz`, `p/xr/xr.h`). */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <ucontext.h>
typedef int64_t (*xr_cb)(int64_t);
static ucontext_t xr_main, xr_co, xr_other;
static xr_cb xr_fn;
static int64_t xr_out = -1;
static void xr_entry(void) { xr_out = xr_fn(7); }
static inline void xr_yield(void) { swapcontext(&xr_co, &xr_main); }
static void *xr_thread(void *unused) {
    (void)unused;
    swapcontext(&xr_other, &xr_co);
    return NULL;
}
static inline int64_t xr_run(xr_cb f) {
    xr_fn = f;
    char *stack = malloc((size_t)256 << 10);
    getcontext(&xr_co);
    xr_co.uc_stack.ss_sp = stack;
    xr_co.uc_stack.ss_size = (size_t)256 << 10;
    xr_co.uc_link = &xr_other;
    makecontext(&xr_co, xr_entry, 0);
    swapcontext(&xr_main, &xr_co);
    pthread_t t;
    pthread_create(&t, NULL, xr_thread, NULL);
    pthread_join(t, NULL);
    return xr_out;
}
