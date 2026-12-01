/* Defect d-lane-stalerange-1 (lane stalerange): a block a helper carved from `main`'s own stack and handed
 * `makecontext`, the helper then returning, so the range the runtime learned names memory `main`'s own frames
 * stand in afterwards. `co_carve(kind)`: kind 1 runs the coroutine to its end, kind 3 makes the context and never
 * switches to it. Then `co_at` calls the program back with C's stack pointer `above` bytes over the block's lowest
 * byte, on `main`'s own stack, and `co_round` saves a context there by `getcontext` and calls the program back,
 * whose C call `co_leave` switches back to it by `setcontext`, leaving the callback for good. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <alloca.h>
#include <stdint.h>
#include <string.h>
#include <ucontext.h>

typedef int64_t (*co_cb_t)(int64_t);
#define CO_SIZE ((size_t)256 << 10)
static ucontext_t co_home, co_made, co_back;
static uintptr_t co_lo;
static volatile int co_ran;
static volatile int co_left;

static void co_entry(void) { co_ran = 1; }

__attribute__((noinline)) static int64_t co_carve_in(int64_t kind) {
    unsigned char *block = alloca(CO_SIZE);
    memset(block, 0, 64);
    co_lo = (uintptr_t)block;
    co_ran = 0;
    if (getcontext(&co_made) != 0) return -1;
    co_made.uc_stack.ss_sp = block;
    co_made.uc_stack.ss_size = CO_SIZE;
    co_made.uc_link = &co_home;
    makecontext(&co_made, co_entry, 0);
    if (kind == 3) return 3;
    if (swapcontext(&co_home, &co_made) != 0) return -2;
    return co_ran;
}
static inline int64_t co_carve(int64_t kind) { return co_carve_in(kind); }

__attribute__((noinline)) static int64_t co_at_in(co_cb_t cb, int64_t n, int64_t above) {
    uintptr_t here = (uintptr_t)__builtin_frame_address(0), want = co_lo + (uintptr_t)above;
    if (co_lo == 0 || here <= want + 1024) return -100;
    volatile unsigned char *pad = alloca(here - want);
    pad[0] = 1;
    return cb(n) + pad[0] - 1;
}
static inline int64_t co_at(co_cb_t cb, int64_t n, int64_t above) { return co_at_in(cb, n, above); }

static inline int64_t co_leave(void) {
    co_left = 1;
    setcontext(&co_back);
    return -9;
}

/* 1 where the callback left by `co_leave`, its answer + 2 where it returned. */
__attribute__((noinline)) static int64_t co_round_in(co_cb_t cb, int64_t n, int64_t above) {
    uintptr_t here = (uintptr_t)__builtin_frame_address(0), want = co_lo + (uintptr_t)above;
    if (co_lo == 0 || here <= want + 1024) return -100;
    volatile unsigned char *pad = alloca(here - want);
    pad[0] = 1;
    co_left = 0;
    if (getcontext(&co_back) != 0) return -3;
    if (co_left) return 1;
    return cb(n) + 2 + pad[0] - 1;
}
static inline int64_t co_round(co_cb_t cb, int64_t n, int64_t above) { return co_round_in(cb, n, above); }
