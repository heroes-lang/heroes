/* Defect 2913, panel 263's R26 (lane thunkfree, step 259c): C calling the program's callbacks whose C types do not say
 * how many bytes C passes them in memory, so the fold answers unknown: `pair` takes a record of two doubles and one of
 * two floats, each a homogeneous floating point aggregate or not as members the binding leaves unnamed could decide,
 * and gives back the first; `late` takes eight doubles and then a record of two doubles, which goes on the stack as an
 * aggregate of floating point registers and in two integer registers as one of its size, so the two readings count
 * different bytes. Each is called by C with exactly `room` bytes of a `makecontext` coroutine's stack left (the stack's
 * range known to the runtime), as `fixedbugs-2913-calls-at.h` does; and `late` again from the top of a block C mapped
 * and switched to by its own assembly, a page of no access right above it, so no range is known and the runtime's copy
 * of what C passed in memory is bounded by what can be read. `at_*` are AArch64's, outside Windows; elsewhere C calls
 * where it stands, and the count is 0 by construction. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>
#include "fixedbugs-2913-calls-uncounted-types.h"

typedef UD2 (*un_pair_cb)(UD2, UF2);
typedef UD2 (*un_late_cb)(double, double, double, double, double, double, double, double, UD2);
#define UN_SIZE ((size_t)64 << 10)
static ucontext_t un_home, un_co;
static un_pair_cb un_pair_fn;
static un_late_cb un_late_fn;
static int64_t un_kind, un_arg, un_out, un_room;
static unsigned char *un_block;

/* `fn(...)` called with the stack pointer at `sp`, 16-aligned, the caller's frame record kept on the stack it was
 * called on. `un_call_pair`: the records in v0, v1 and v2, v3 as C's call left them. `un_call_late`: the eight doubles
 * from `d` into d0 to d7, the record from `r` into the 16 bytes at `sp`, where the convention puts it. */
UD2 un_call_pair(un_pair_cb fn, uintptr_t sp, UD2 r, UF2 f);
UD2 un_call_late(un_late_cb fn, uintptr_t sp, const double *d, const UD2 *r);
#if defined(__aarch64__) && !defined(_WIN32)
#if defined(__APPLE__)
#define UN_SYM(x) "_" #x
#else
#define UN_SYM(x) #x
#endif
#define UN_CALL(name, moves)                                                                                       \
    __asm__(".text\n.p2align 2\n.globl " UN_SYM(name) "\n" UN_SYM(name) ":\n"                                     \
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
UN_CALL(un_call_pair, "");
UN_CALL(un_call_late, "ldp d0, d1, [x2]\nldp d2, d3, [x2, #16]\nldp d4, d5, [x2, #32]\nldp d6, d7, [x2, #48]\n"
                      "ldp x11, x12, [x3]\nstp x11, x12, [x10]\n");
#else
UD2 un_call_pair(un_pair_cb fn, uintptr_t sp, UD2 r, UF2 f) {
    (void)sp;
    return fn(r, f);
}
UD2 un_call_late(un_late_cb fn, uintptr_t sp, const double *d, const UD2 *r) {
    (void)sp;
    return fn(d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7], *r);
}
#endif

/* `pair` gives back its first record's members, the second plus the float record's; `late` its record's first member
 * plus the doubles' sum, and its second. Each answer checked here: 1 where right. */
static int64_t un_once(uintptr_t sp, int64_t k) {
    if (un_kind == 0) {
        UD2 got = un_call_pair(un_pair_fn, sp, (UD2){(double)k, 0.25}, (UF2){1.5f, 2.0f});
        return got.a == (double)k && got.b == 3.75;
    }
    double d[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    UD2 r = {(double)k, 0.5};
    UD2 got = un_call_late(un_late_fn, sp, d, &r);
    return got.a == (double)k + 36.0 && got.b == 0.5;
}

static void un_entry(void) { un_out = un_once((uintptr_t)un_block + UN_SIZE + (uintptr_t)un_room, un_arg); }

static inline int64_t un_run(int64_t kind, int64_t k, int64_t room) {
    un_block = malloc(2 * UN_SIZE);
    if (un_block == NULL) return -2;
    memset(un_block, 0xA5, UN_SIZE);
    un_kind = kind;
    un_arg = k;
    un_room = room;
    un_out = 0;
    if (getcontext(&un_co) != 0) return -4;
    un_co.uc_stack.ss_sp = un_block + UN_SIZE;
    un_co.uc_stack.ss_size = UN_SIZE;
    un_co.uc_link = &un_home;
    makecontext(&un_co, un_entry, 0);
    if (swapcontext(&un_home, &un_co) != 0) return -5;
    return un_out;
}

static inline int64_t un_pair(un_pair_cb cb, int64_t k, int64_t room) {
    un_pair_fn = cb;
    return un_run(0, k, room);
}
static inline int64_t un_late(un_late_cb cb, int64_t k, int64_t room) {
    un_late_fn = cb;
    return un_run(1, k, room);
}

/* How many of the 64 KiB below the coroutine's stack the last run wrote, its block given back. */
static inline int64_t un_below(void) {
    int64_t written = 0;
    for (size_t i = 0; i < UN_SIZE; i++) written += un_block[i] != 0xA5;
    free(un_block);
    un_block = NULL;
    return written;
}

/* `late` called from `room` bytes under the top of a block of 64 KiB C mapped, a page of no access right above it,
 * switched to by C's own assembly, never named to `makecontext`: 1 where right. */
static inline int64_t un_late_unknown(un_late_cb cb, int64_t k, int64_t room) {
    size_t page = (size_t)sysconf(_SC_PAGESIZE), size = UN_SIZE;
    unsigned char *block = mmap(NULL, size + page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (block == MAP_FAILED || mprotect(block + size, page, PROT_NONE) != 0) return -1;
    un_late_fn = cb;
    un_kind = 1;
    int64_t right = un_once((uintptr_t)block + size - (uintptr_t)room, k);
    munmap(block, size + page);
    return right;
}
