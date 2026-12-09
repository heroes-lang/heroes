/* Defect 3211's door (2026-12-09, lane c-runtime): a coroutine made by
 * Boost.Context's own switch, transcribed (`fixedbugs-2919-a-transcription-
 * of-boost-contexts-own-switch.h`), on a stack carved from an array in a frame
 * of C's, whose first frame record names a word of that frame.
 *
 * WHY THE RECORD NAMES IT. On arm64 `make_fcontext` writes the context's
 * function and its return, and leaves unwritten the frame pointer the first
 * jump loads (at 0x90 of the context), so the coroutine's first function
 * saves, as the next record up, whatever the stack's bytes held there. In
 * `run/fixedbugs-2919-a-timer-whose-handler-switches-into-its-own-transcribed-
 * boost-coroutine-carved-from-the-runners-frame-that-recovers-by-a-local-jump-
 * runs` those bytes held a frame pointer an earlier call had left, 0x80 above
 * the carved array (the CI's Linux arm64 leg, run 48180538197, and the Linux
 * arm64 image), where AddressSanitizer keeps the array's right redzone, and
 * the runtime's walk of frame records stopped the program reading it. Here
 * the word is written before the context is made, the same every run: an
 * address in the carving frame 0x40 above the array, which the carved bytes
 * held before as an address of that frame. On x86-64 the transcription's
 * `make_fcontext` writes that slot itself, with a code address, so the walk
 * ends there and the cases ask nothing (read, unrun there).
 *
 * `cf_run` carves the stack and makes the context; `cf_door`, which C or a
 * callback calls, switches into it and back. In it `cf_work` makes a local
 * jump of C's own (shape 1) or calls the program's function (the others),
 * with -1 where it must panic (shape 4). Shapes 1 and 3 enter the coroutine
 * from inside the callback, through `cf_door` bound as a door. */
#ifndef FIXEDBUGS_3211_CARVED_H
#define FIXEDBUGS_3211_CARVED_H

#include "fixedbugs-2919-a-transcription-of-boost-contexts-own-switch.h"
#include <setjmp.h>
#include <stdint.h>
#include <string.h>

typedef int64_t (*cf_cb_t)(int64_t);

static cf_cb_t cf_f;
static int cf_shape;
static bk_fctx cf_ctx, cf_back;
static bk_stack cf_st, cf_back_st;
static volatile int64_t cf_got;
static volatile int cf_recovered;

static __attribute__((noinline)) void cf_work(void) {
    sigjmp_buf rec;
    if (sigsetjmp(rec, 0) == 0) {
        if (cf_shape == 1) siglongjmp(rec, 1); /* an error recovery of C's own */
        cf_got = cf_f(cf_shape == 4 ? -1 : 1);
    } else {
        cf_recovered += 1;
    }
}

static void cf_fn(bk_transfer t) {
    bk_entered(&cf_back_st);
    cf_back = t.fctx;
    cf_work();
    bk_switch(cf_back, NULL, cf_back_st, NULL);
}

/* Into the coroutine and back: what its function got, and its recoveries. */
static inline int64_t cf_door(void) {
    bk_switch(cf_ctx, NULL, cf_st, &cf_back_st);
    return cf_got + cf_recovered;
}

/* Larger than AddressSanitizer's largest fake frame (64 KiB), so the carved
 * array stands on the thread's own stack under every build. */
#define CF_STACK ((size_t)128 << 10)

static __attribute__((noinline)) int64_t cf_run(int32_t shape, cf_cb_t cb) {
    _Alignas(16) char carve[CF_STACK];
    cf_f = cb;
    cf_shape = shape;
    cf_got = 0;
    cf_recovered = 0;
    cf_st.lo = carve;
    cf_st.size = sizeof carve;
    uintptr_t top = ((uintptr_t)carve + sizeof carve) & ~(uintptr_t)15;
    uintptr_t named = (uintptr_t)carve + sizeof carve + 0x40;
    memcpy((void *)(top - 0xb0 + 0x90), &named, sizeof named);
    cf_ctx = bk_make(cf_st, cf_fn);
    int64_t got = shape == 1 || shape == 3 ? cb(0) : cf_door();
    __asm__ volatile("" ::"r"(carve) : "memory");
    return got;
}

#endif
