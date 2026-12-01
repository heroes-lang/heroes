/* Defect d-lane-stalerange-1 (lane stalerange): a C library's save point around a callback that jumps over the
 * callback's frames (`unwind-catch.h`), its guard called with C's stack pointer 64 KiB over a block a helper carved
 * from `main`'s own stack and handed `makecontext` (`cu_carve(kind)`: kind 1 runs the coroutine to its end, kind 3
 * makes the context and never switches to it), the helper then returning. */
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

static void cu_entry(void) { cu_ran = 1; }

__attribute__((noinline)) static int64_t cu_carve_in(int64_t kind) {
    unsigned char *block = alloca(CU_SIZE);
    memset(block, 0, 64);
    cu_lo = (uintptr_t)block;
    cu_ran = 0;
    if (getcontext(&cu_made) != 0) return -1;
    cu_made.uc_stack.ss_sp = block;
    cu_made.uc_stack.ss_size = CU_SIZE;
    cu_made.uc_link = &cu_home;
    makecontext(&cu_made, cu_entry, 0);
    if (kind == 3) return 3;
    if (swapcontext(&cu_home, &cu_made) != 0) return -2;
    return cu_ran;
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
