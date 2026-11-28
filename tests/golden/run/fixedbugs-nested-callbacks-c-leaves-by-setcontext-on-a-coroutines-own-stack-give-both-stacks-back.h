/* One coroutine (`makecontext`, a `malloc`'d stack of 256 KiB) saves a context, calls the program's `outer` callback,
 * which calls C (`nc_mid`), which calls the program's `inner` callback, which calls C (`nc_leave`): C leaves both
 * callbacks for good by `setcontext` back to the context saved above them ON THE SAME COROUTINE STACK, then calls the
 * next. Each left callback's frames are overwritten by the next call and never resumed. When the loop is done the
 * coroutine returns to the main context by `uc_link` (lane bpp-hmc's shape 2). */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#include <stdlib.h>
#include <ucontext.h>
typedef int64_t (*nc_cb)(int64_t);
static ucontext_t nc_main, nc_co, nc_back;
static volatile int64_t nc_i, nc_n;
static nc_cb nc_outer, nc_inner;
static inline void nc_leave(void) { setcontext(&nc_back); }
static inline int64_t nc_mid(int64_t k) { return nc_inner(k); }
static void nc_body(void) {
    nc_i = 0;
    getcontext(&nc_back);
    if (nc_i < nc_n) {
        nc_i = nc_i + 1;
        nc_outer(nc_i);
    }
}
__attribute__((noinline)) static int64_t nc_run_(nc_cb outer, nc_cb inner, int64_t n) {
    void *stack = malloc((size_t)256 << 10);
    if (stack == NULL) return -1;
    nc_outer = outer;
    nc_inner = inner;
    nc_n = n;
    getcontext(&nc_co);
    nc_co.uc_stack.ss_sp = stack;
    nc_co.uc_stack.ss_size = (size_t)256 << 10;
    nc_co.uc_link = &nc_main;
    makecontext(&nc_co, nc_body, 0);
    swapcontext(&nc_main, &nc_co);
    free(stack);
    return nc_i;
}
static inline int64_t nc_run(nc_cb outer, nc_cb inner, int64_t n) { return nc_run_(outer, inner, n); }
