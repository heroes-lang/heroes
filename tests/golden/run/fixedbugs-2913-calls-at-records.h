/* Defect 2913, panel 263's R26 (lane thunkfree): C calling the program's callbacks that take and give back by value a
 * record of two doubles (`D2`), a 16-aligned record of two integers (`A16`) and a union of an integer and a double
 * (`U8`), with exactly `room` bytes of a coroutine's stack left below its stack pointer, as `fixedbugs-2913-calls-at.h`
 * calls a callback of one integer (the three types in a header of their own, which every unit naming them
 * includes, where this one's code is compiled into the calling unit alone). A `makecontext` coroutine runs on the upper half of a 64 KiB block C took from
 * `malloc`, its lower half filled with 0xA5 and counted where the run returns (`at_below_r`); its entry calls the
 * callback through `at_call_*`, which sets the stack pointer to the stack's lowest byte plus `room` and calls there.
 * Where C is handed the callback's trampoline its call writes nothing below its stack pointer on AArch64; where it is
 * handed the thunk, the thunk's frame takes that room before the runtime decides anything. `at_call_*` is AArch64's,
 * outside Windows; elsewhere the callback is called where C stands, and the count is 0 by construction. */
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

#include "fixedbugs-2913-calls-at-records-types.h"
typedef D2 (*at_d2_cb)(D2);
typedef A16 (*at_a16_cb)(A16);
typedef U8 (*at_u8_cb)(U8);
#define AT_R_SIZE ((size_t)64 << 10)
static ucontext_t at_r_home, at_r_co;
static at_d2_cb at_d2_fn;
static at_a16_cb at_a16_fn;
static at_u8_cb at_u8_fn;
static int64_t at_r_kind, at_r_arg, at_r_out, at_r_room;
static unsigned char *at_r_block;

/* `fn(r)` called with the stack pointer at `sp`, 16-aligned, the record where the callback's convention takes it; the
 * caller's frame pointer and return address kept on the stack it was called on. */
D2 at_call_d2(at_d2_cb fn, uintptr_t sp, D2 r);
A16 at_call_a16(at_a16_cb fn, uintptr_t sp, A16 r);
U8 at_call_u8(at_u8_cb fn, uintptr_t sp, U8 r);
#if defined(__aarch64__) && !defined(_WIN32)
#if defined(__APPLE__)
#define AT_R_SYM(x) "_" #x
#else
#define AT_R_SYM(x) #x
#endif
/* Each: the frame record and x19 kept, the stack pointer set, the record moved into the registers the callback takes
 * it in (`D2` in d0 and d1 already; `A16` from x2 and x3 to x0 and x1; `U8` from x2 to x0), the call, the way back. */
#define AT_R_CALL(name, moves)                                                                                     \
    __asm__(".text\n.p2align 2\n.globl " AT_R_SYM(name) "\n" AT_R_SYM(name) ":\n"                                     \
            ".cfi_startproc\n"                                                                                     \
            "stp x29, x30, [sp, #-32]!\n.cfi_def_cfa_offset 32\n.cfi_offset w30, -24\n.cfi_offset w29, -32\n"      \
            "str x19, [sp, #16]\n.cfi_offset w19, -16\n"                                                          \
            "mov x29, sp\n.cfi_def_cfa w29, 32\n"                                                                  \
            "mov x19, sp\n"                                                                                        \
            "mov x9, x0\n"                                                                                         \
            "mov x10, x1\n" moves "mov sp, x10\n"                                                                  \
            "blr x9\n"                                                                                             \
            "mov sp, x19\n"                                                                                        \
            "ldr x19, [sp, #16]\n"                                                                                 \
            "ldp x29, x30, [sp], #32\n"                                                                            \
            ".cfi_def_cfa wsp, 0\n.cfi_restore w29\n.cfi_restore w30\n.cfi_restore w19\n"                          \
            "ret\n"                                                                                                \
            ".cfi_endproc\n")
AT_R_CALL(at_call_d2, "");
AT_R_CALL(at_call_a16, "mov x0, x2\nmov x1, x3\n");
AT_R_CALL(at_call_u8, "mov x0, x2\n");
#else
D2 at_call_d2(at_d2_cb fn, uintptr_t sp, D2 r) {
    (void)sp;
    return fn(r);
}
A16 at_call_a16(at_a16_cb fn, uintptr_t sp, A16 r) {
    (void)sp;
    return fn(r);
}
U8 at_call_u8(at_u8_cb fn, uintptr_t sp, U8 r) {
    (void)sp;
    return fn(r);
}
#endif

/* Each callback gives back its argument's first member doubled and its second plus one, checked here. */
static void at_r_entry(void) {
    uintptr_t sp = (uintptr_t)at_r_block + AT_R_SIZE + (uintptr_t)at_r_room;
    int64_t k = at_r_arg;
    if (at_r_kind == 0) {
        D2 got = at_call_d2(at_d2_fn, sp, (D2){(double)k, 0.5});
        at_r_out = got.a == 2.0 * (double)k && got.b == 1.5;
    } else if (at_r_kind == 1) {
        A16 got = at_call_a16(at_a16_fn, sp, (A16){k, 7});
        at_r_out = got.a == 2 * k && got.b == 8;
    } else {
        U8 got = at_call_u8(at_u8_fn, sp, (U8){.n = k});
        at_r_out = got.n == 2 * k;
    }
}

static inline int64_t at_r_run(int64_t kind, int64_t k, int64_t room) {
    at_r_block = malloc(2 * AT_R_SIZE);
    if (at_r_block == NULL) return -2;
    memset(at_r_block, 0xA5, AT_R_SIZE);
    at_r_kind = kind;
    at_r_arg = k;
    at_r_room = room;
    at_r_out = 0;
    if (getcontext(&at_r_co) != 0) return -4;
    at_r_co.uc_stack.ss_sp = at_r_block + AT_R_SIZE;
    at_r_co.uc_stack.ss_size = AT_R_SIZE;
    at_r_co.uc_link = &at_r_home;
    makecontext(&at_r_co, at_r_entry, 0);
    if (swapcontext(&at_r_home, &at_r_co) != 0) return -5;
    return at_r_out;
}

/* `cb(r)` called by C with `room` bytes of the coroutine's stack left, a multiple of 16: 1 where it answered right. */
static inline int64_t at_d2(at_d2_cb cb, int64_t k, int64_t room) {
    at_d2_fn = cb;
    return at_r_run(0, k, room);
}
static inline int64_t at_a16(at_a16_cb cb, int64_t k, int64_t room) {
    at_a16_fn = cb;
    return at_r_run(1, k, room);
}
static inline int64_t at_u8(at_u8_cb cb, int64_t k, int64_t room) {
    at_u8_fn = cb;
    return at_r_run(2, k, room);
}

/* How many of the 64 KiB below the coroutine's stack the last run wrote, its block given back. */
static inline int64_t at_below_r(void) {
    int64_t written = 0;
    for (size_t i = 0; i < AT_R_SIZE; i++) written += at_r_block[i] != 0xA5;
    free(at_r_block);
    at_r_block = NULL;
    return written;
}
