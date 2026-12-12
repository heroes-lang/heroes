/* Defect d-lane-stalerange-1 (lane stalerange): a C library's save point around a callback that jumps over the
 * callback's frames (`unwind-catch.h`), its guard called with C's stack pointer 64 KiB over a block a helper carved
 * from `main`'s own stack and handed `makecontext` (`cu_carve(kind)`: kind 1 runs the coroutine to its end, kind 2
 * enters it and is switched back to, the coroutine abandoned, kind 3 makes the context and never switches to it;
 * `cu_twice` calls the carving helper twice from one call site at one depth, the second time carving nothing and
 * making the 1,000 jumps where the block was), the helper then returning. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <alloca.h>
#include <ucontext.h>
#include "unwind-catch.h"
int64_t hero_runtime_live(void);
static inline int64_t cu_live(void) { return hero_runtime_live(); }

#define CU_SIZE ((size_t)256 << 10)
static ucontext_t cu_home, cu_made;
static uintptr_t cu_lo;
static volatile int cu_ran;

static int cu_kind;
static void cu_entry(void) {
    cu_ran = 1;
    if (cu_kind == 2) swapcontext(&cu_made, &cu_home);
}

__attribute__((noinline, unused)) static int64_t cu_carve_in_kept(int64_t kind) {
    unsigned char *block = alloca(CU_SIZE);
    memset(block, 0, 64);
    cu_lo = (uintptr_t)block;
    cu_ran = 0;
    cu_kind = (int)kind;
    if (getcontext(&cu_made) != 0) return -1;
    cu_made.uc_stack.ss_sp = block;
    cu_made.uc_stack.ss_size = CU_SIZE;
    cu_made.uc_link = &cu_home;
    makecontext(&cu_made, cu_entry, 0);
    if (kind == 3) return 3;
    if (swapcontext(&cu_home, &cu_made) != 0) return -2;
    return cu_ran;
}
int64_t nf3012_carve(int64_t kind);
uintptr_t nf3012_lo(void);
/* Task 3012, item 1: the carving helper and the coroutine body built apart with no frame record
 * (`nf3012.c`, `-fomit-frame-pointer`); the case's own helper kept above, unused. */
__attribute__((noinline)) static int64_t cu_carve_in(int64_t kind) {
    int64_t r = nf3012_carve(kind);
    cu_lo = nf3012_lo();
    return r;
}
static inline int64_t cu_carve(int64_t kind) { return cu_carve_in(kind); }

__attribute__((noinline)) static int64_t cu_guard_at_in(uw_cb_t cb, int64_t n) {
    uintptr_t here = (uintptr_t)__builtin_frame_address(0), want = cu_lo + ((uintptr_t)64 << 10);
    if (cu_lo == 0 || here <= want + 1024) return -100;
    volatile unsigned char *pad = alloca(here - want);
    pad[0] = 1;
    return uw_guard(cb, n) + pad[0] - 1;
}
static inline int64_t cu_guard_at(uw_cb_t cb, int64_t n) { return cu_guard_at_in(cb, n); }

/* The carving helper called twice from one call site at one depth (defect d-lane-stalerange-2). */
__attribute__((noinline)) static int64_t cu_again_in(int carve, uw_cb_t cb) {
    if (carve) return cu_carve_in(2);
    int64_t jumped = 0;
    for (int i = 0; i < 1000; i++) jumped += cu_guard_at_in(cb, i) == -1;
    return jumped;
}

__attribute__((noinline)) static int64_t cu_twice_in(uw_cb_t cb) {
    int64_t got = 0;
    for (int round = 0; round < 2; round++) got = cu_again_in(round == 0, cb);
    return got;
}
static inline int64_t cu_twice(uw_cb_t cb) { return cu_twice_in(cb); }
