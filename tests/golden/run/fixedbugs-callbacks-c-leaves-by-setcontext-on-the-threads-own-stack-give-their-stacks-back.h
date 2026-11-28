/* Callbacks entered from the main thread's own stack and left for good by C, which `setcontext`s back to a context
 * it saved above them and calls the next one: each left callback's frames are overwritten by the next call and never
 * resumed, a jump out by `setcontext` as `longjmp` out of a callback is one (panel 263's critic, fourth reading,
 * `hm.h`, its count fixed here). */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#include <ucontext.h>
typedef int64_t (*hm_cb)(int64_t);
static ucontext_t hm_back;
static volatile int64_t hm_i;
static hm_cb hm_fn;
static inline void hm_leave(void) { setcontext(&hm_back); }
__attribute__((noinline)) static int64_t hm_run_(hm_cb cb, int64_t n) {
    hm_fn = cb;
    hm_i = 0;
    getcontext(&hm_back);
    if (hm_i < n) {
        hm_i = hm_i + 1;
        hm_fn(hm_i);
    }
    return hm_i;
}
static inline int64_t hm_run(hm_cb cb, int64_t n) { return hm_run_(cb, n); }
