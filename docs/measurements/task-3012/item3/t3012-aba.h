/* Task 3012, item 3: an ABA whose second call at the same depth does not
 * write over the base. `ab_twice(mode, cb, n)` calls `ab_both` twice from one
 * call site at one depth. Both calls take an `alloca` whose top stands in the
 * same place, so the second call's frame writes the helper's record again
 * with the same two words. The first takes 256 KiB, makes a coroutine on it,
 * enters it and is switched back to, the coroutine abandoned. The second
 * takes 64 KiB less and writes none of it, so the block's top, where the
 * coroutine's own outermost frame stood, is never written over; its stack
 * pointer then stands 64 KiB over the block's lowest byte, inside the range
 * the runtime learned, where it calls the program back: mode 0 once
 * (`cb(n)`), mode 1 a thousand times under a C save point the callback
 * leaves by `longjmp` (`uw_guard`), counting the jumps. -50 where the second
 * call's block did not stand where the first's did. */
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
#include "unwind-catch.h"
int64_t hero_runtime_live(void);
static inline int64_t ab_live(void) { return hero_runtime_live(); }

#define AB_SIZE ((size_t)256 << 10)
#define AB_OVER ((size_t)64 << 10)
static ucontext_t ab_home, ab_made;
static uintptr_t ab_lo;
static volatile int ab_ran;

static void ab_entry(void) {
    ab_ran = 1;
    swapcontext(&ab_made, &ab_home);
}

__attribute__((noinline)) static int64_t ab_call(uw_cb_t cb, int64_t n, int64_t mode) {
    if (mode == 0) return cb(n);
    int64_t jumped = 0;
    for (int i = 0; i < 1000; i++) jumped += uw_guard(cb, n + i) == -1;
    return jumped;
}

__attribute__((noinline)) static int64_t ab_both(int carve, int64_t mode, uw_cb_t cb, int64_t n) {
    unsigned char *block = alloca(carve ? AB_SIZE : AB_SIZE - AB_OVER);
    if (carve) {
        ab_lo = (uintptr_t)block;
        ab_ran = 0;
        if (getcontext(&ab_made) != 0) return -1;
        ab_made.uc_stack.ss_sp = block;
        ab_made.uc_stack.ss_size = AB_SIZE;
        ab_made.uc_link = &ab_home;
        makecontext(&ab_made, ab_entry, 0);
        if (swapcontext(&ab_home, &ab_made) != 0) return -2;
        return ab_ran;
    }
    if ((uintptr_t)block != ab_lo + AB_OVER) return -50;
    return ab_call(cb, n, mode);
}

__attribute__((noinline)) static int64_t ab_twice_in(int64_t mode, uw_cb_t cb, int64_t n) {
    int64_t got = 0;
    for (int round = 0; round < 2; round++) got = ab_both(round == 0, mode, cb, n);
    return got;
}
static inline int64_t ab_twice(int64_t mode, uw_cb_t cb, int64_t n) { return ab_twice_in(mode, cb, n); }
