/* Defect d-lane-stalerange-1 (lane stalerange): a block a helper carved from `main`'s own stack and handed
 * `makecontext`, the helper then returning, so the range the runtime learned names memory `main`'s own frames
 * stand in afterwards. `co_carve(kind)`: kind 1 runs the coroutine to its end, kind 2 enters it and is switched back
 * to, the coroutine abandoned, kind 3 makes the context and never switches to it; `co_twice(mode, ...)` calls the
 * carving helper twice from one call site at one depth, the second time carving nothing and calling the program
 * back from where the block was (mode 0 as `co_at`, 1 as `co_round` 20,000 times, counting the callbacks left). Then `co_at` calls the program back with C's stack pointer `above` bytes over the block's lowest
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

static int co_kind;
static void co_entry(void) {
    co_ran = 1;
    if (co_kind == 2) swapcontext(&co_made, &co_home);
}

__attribute__((noinline)) static int64_t co_carve_in(int64_t kind) {
    unsigned char *block = alloca(CO_SIZE);
    memset(block, 0, 64);
    co_lo = (uintptr_t)block;
    co_ran = 0;
    co_kind = (int)kind;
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

/* The carving helper called twice from one call site at one depth (defect d-lane-stalerange-2): the first call
 * carves, enters the coroutine and is switched back to, abandoning it; the second carves nothing, so the frames of
 * its callee stand where the block was, and calls the program back there. The record above the block, the helper's,
 * holds the same two words in both calls. */
__attribute__((noinline)) static int64_t co_again_in(int carve, int64_t mode, co_cb_t cb, int64_t n, int64_t above) {
    if (carve) return co_carve_in(2);
    if (mode == 0) return co_at_in(cb, n, above);
    int64_t left = 0;
    for (int i = 0; i < 20000; i++) left += co_round_in(cb, i, above) == 1;
    return left;
}

__attribute__((noinline)) static int64_t co_twice_in(int64_t mode, co_cb_t cb, int64_t n, int64_t above) {
    int64_t got = 0;
    for (int round = 0; round < 2; round++) got = co_again_in(round == 0, mode, cb, n, above);
    return got;
}
static inline int64_t co_twice(int64_t mode, co_cb_t cb, int64_t n, int64_t above) { return co_twice_in(mode, cb, n, above); }

/* How deep the callback recurses on `main`'s own stack in the two cases that ask for the thread's room
 * (`run/fixedbugs-a-callback-c-calls-where-a-helper-...-has-the-threads-room`), which answers that depth: 20,000 levels
 * at every build, but one. Under MemorySanitizer at `-O0` (task 3171's leg, `tests/harness/msan.hero`) a level of their
 * `rec` takes 1,424 bytes, where plain `-O0` gives it 336 (`-fstack-usage`), and the thread's 8 MiB held 5,679 levels,
 * the 5,755th stopping in *stack exhausted* (Linux arm64, the leg's own route, Debian clang 22.1.8, 2026-12-11), so the
 * depth there is 4,000: 5.4 MiB of frames, where the 64 KiB floor the defect gave holds 46 such levels, and 1,679
 * levels below the deepest, for Linux x86-64's frames, unmeasured. Under the sanitizer at `-O2` 20,000 ran at 8 MiB,
 * and are kept. */
#if defined(__has_feature)
#if __has_feature(memory_sanitizer) && !defined(__OPTIMIZE__)
#define CO_DEEP_N 4000
#endif
#endif
#if !defined(CO_DEEP_N)
#define CO_DEEP_N 20000
#endif
static inline int64_t co_deep_n(void) { return CO_DEEP_N; }
