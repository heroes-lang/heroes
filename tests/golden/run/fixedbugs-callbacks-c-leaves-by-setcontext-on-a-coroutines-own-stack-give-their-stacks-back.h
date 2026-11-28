/* One coroutine (`makecontext`, a `malloc`'d stack of 256 KiB) saves a context, calls the program's callback, which
 * calls C, and C `setcontext`s back to the context saved above the callback ON THE SAME COROUTINE STACK, then calls the
 * next: each left callback's frames are overwritten by the next call and never resumed, a jump out by `setcontext`
 * as `longjmp` out of a callback is one. When the loop is done the coroutine returns to the main context by
 * `uc_link` (panel 263's critic, fifth reading, `hmc.h`, its count and its stack's size fixed here). */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#include <stdlib.h>
#include <ucontext.h>
typedef int64_t (*hmc_cb)(int64_t);
static ucontext_t hmc_main, hmc_co, hmc_back;
static volatile int64_t hmc_i, hmc_n;
static hmc_cb hmc_fn;
static inline void hmc_leave(void) { setcontext(&hmc_back); }
static void hmc_body(void) {
    hmc_i = 0;
    getcontext(&hmc_back);
    if (hmc_i < hmc_n) {
        hmc_i = hmc_i + 1;
        hmc_fn(hmc_i);
    }
}
__attribute__((noinline)) static int64_t hmc_run_(hmc_cb cb, int64_t n) {
    void *stack = malloc((size_t)256 << 10);
    if (stack == NULL) return -1;
    hmc_fn = cb;
    hmc_n = n;
    getcontext(&hmc_co);
    hmc_co.uc_stack.ss_sp = stack;
    hmc_co.uc_stack.ss_size = (size_t)256 << 10;
    hmc_co.uc_link = &hmc_main;
    makecontext(&hmc_co, hmc_body, 0);
    swapcontext(&hmc_main, &hmc_co);
    free(stack);
    return hmc_i;
}
static inline int64_t hmc_run(hmc_cb cb, int64_t n) { return hmc_run_(cb, n); }
