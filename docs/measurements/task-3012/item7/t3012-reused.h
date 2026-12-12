/* Task 3012, item 7: an abandoned coroutine's `malloc`'d block reused by C's
 * own switch. `rb_abandon(mode, cb)` mallocs a 256 KiB block, makes a
 * coroutine on it and enters it: mode 0, the coroutine switches back at once;
 * mode 1, it calls `cb` and the callback's C call `rb_leave` switches back
 * from inside it, the callback suspended. The coroutine is never resumed and
 * its block is freed. `rb_again(cb, n)` then mallocs a block of the same
 * size, which `malloc` may hand back at the same address (`rb_same` counts
 * the blocks made where the block before had been freed), makes a new
 * coroutine on it by C's own `makecontext`,
 * and runs it to its end: it calls `cb(n)` plainly, then under a C save
 * point (`uw_guard`) the callback leaving by C's `longjmp`. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include "unwind-catch.h"
int64_t hero_runtime_live(void);
static inline int64_t rb_live(void) { return hero_runtime_live(); }

#define RB_SIZE ((size_t)256 << 10)
static ucontext_t rb_home, rb_co;
static uw_cb_t rb_cb;
static int64_t rb_n, rb_got;
static int rb_mode;
static void *rb_last;
static int64_t rb_same_count;

static void rb_first(void) {
    if (rb_mode == 1) rb_got = rb_cb(-1);
    swapcontext(&rb_co, &rb_home);
}

static inline int64_t rb_leave(void) {
    swapcontext(&rb_co, &rb_home);
    return -7;
}

static void rb_second(void) {
    int64_t a = rb_cb(rb_n);
    int64_t b = uw_guard(rb_cb, rb_n + 1000000);
    rb_got = a * 10 + (b == -1 ? 1 : 0);
}

__attribute__((noinline)) static int64_t rb_make(void (*fn)(void)) {
    void *block = malloc(RB_SIZE);
    if (block == NULL) return -1;
    if (getcontext(&rb_co) != 0) return -2;
    rb_co.uc_stack.ss_sp = block;
    rb_co.uc_stack.ss_size = RB_SIZE;
    rb_co.uc_link = &rb_home;
    makecontext(&rb_co, fn, 0);
    if (swapcontext(&rb_home, &rb_co) != 0) return -3;
    if (block == rb_last) rb_same_count += 1;
    rb_last = block;
    free(block);
    return 0;
}

static inline int64_t rb_abandon(int64_t mode, uw_cb_t cb) {
    rb_mode = (int)mode;
    rb_cb = cb;
    rb_last = NULL;
    return rb_make(rb_first);
}

static inline int64_t rb_again(uw_cb_t cb, int64_t n) {
    rb_cb = cb;
    rb_n = n;
    rb_got = 0;
    int64_t r = rb_make(rb_second);
    return r != 0 ? r : rb_got;
}

static inline int64_t rb_same(void) { return rb_same_count; }
