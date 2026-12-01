/* Defect 2913, panel 263's R26 (lane sysv): C calling the program's callbacks that take by value a record of 16 bytes
 * or less, whose class on System V its members decide and its C type does not tell: two doubles (`SD2`), a double
 * and an integer (`SDI`), a union of an integer and a double (`SU8`), a 16-aligned record of two integers (`SA16`),
 * eight doubles and then two doubles, which go in memory once the floating point registers run out (`late`), and a
 * packed record whose integer stands misplaced, which goes in memory whole (`SPK`). Each is called with exactly `room`
 * bytes of a `makecontext` coroutine's stack left below C's stack pointer, the 64 KiB below that stack filled with
 * 0xA5 and counted where the run returns (`sr_below`); and `late` and `SPK` again from `room` bytes under the top of a
 * block C mapped and switched to by its own assembly, a page of no access right above it, whose range the runtime
 * does not know, so its copy of what C passed in memory is bounded by what can be read. Where C is handed the
 * callback's trampoline its call writes nothing below its stack pointer but, on x86-64, its return address; where it
 * is handed the thunk, the thunk's frame takes that room before the runtime decides anything. `sr_call_*` are
 * System V's and AArch64's, outside Windows; elsewhere C calls where it stands, and the count is 0 by construction. */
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

#include "fixedbugs-2913-calls-small-records-types.h"
typedef SD2 (*sr_d2_cb)(SD2);
typedef SDI (*sr_di_cb)(SDI);
typedef SU8 (*sr_u8_cb)(SU8);
typedef SA16 (*sr_a16_cb)(SA16);
typedef SD2 (*sr_late_cb)(double, double, double, double, double, double, double, double, SD2);
typedef int64_t (*sr_pk_cb)(SPK);
#define SR_SIZE ((size_t)64 << 10)
static ucontext_t sr_home, sr_co;
static sr_d2_cb sr_d2_fn;
static sr_di_cb sr_di_fn;
static sr_u8_cb sr_u8_fn;
static sr_a16_cb sr_a16_fn;
static sr_late_cb sr_late_fn;
static sr_pk_cb sr_pk_fn;
static int64_t sr_kind, sr_arg, sr_out, sr_room;
static unsigned char *sr_block;

/* `fn(...)` called with the stack pointer at `sp`, 16-aligned, the arguments where the callback's convention takes
 * them, the caller's frame kept on the stack it was called on. `sr_call_late`: the eight doubles from `d`, the record
 * from `r` into the 16 bytes at `sp`, where both conventions put it once the floating point registers are used up.
 * `sr_call_pk`: the packed record from `r` into the 16 bytes at `sp` on System V, which passes it in memory, and into
 * two integer registers on AArch64, which passes it by its size. */
SD2 sr_call_d2(sr_d2_cb fn, uintptr_t sp, SD2 r);
SDI sr_call_di(sr_di_cb fn, uintptr_t sp, SDI r);
SU8 sr_call_u8(sr_u8_cb fn, uintptr_t sp, SU8 r);
SA16 sr_call_a16(sr_a16_cb fn, uintptr_t sp, SA16 r);
SD2 sr_call_late(sr_late_cb fn, uintptr_t sp, const double *d, const SD2 *r);
int64_t sr_call_pk(sr_pk_cb fn, uintptr_t sp, const SPK *r);
#if defined(__aarch64__) && !defined(_WIN32)
#if defined(__APPLE__)
#define SR_SYM(x) "_" #x
#else
#define SR_SYM(x) #x
#endif
/* Each: the frame record and x19 kept, `fn` into x9 and `sp` into x10, the arguments moved (`SD2` in d0 and d1
 * already; `SDI` and `SA16` from x2 and x3 to x0 and x1; `SU8` from x2 to x0), the stack pointer set, the call. */
#define SR_CALL(name, moves)                                                                                       \
    __asm__(".text\n.p2align 2\n.globl " SR_SYM(name) "\n" SR_SYM(name) ":\n"                                     \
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
SR_CALL(sr_call_d2, "");
SR_CALL(sr_call_di, "mov x0, x2\nmov x1, x3\n");
SR_CALL(sr_call_u8, "mov x0, x2\n");
SR_CALL(sr_call_a16, "mov x0, x2\nmov x1, x3\n");
SR_CALL(sr_call_late, "ldp d0, d1, [x2]\nldp d2, d3, [x2, #16]\nldp d4, d5, [x2, #32]\nldp d6, d7, [x2, #48]\n"
                      "ldp x11, x12, [x3]\nstp x11, x12, [x10]\n");
SR_CALL(sr_call_pk, "ldp x0, x1, [x2]\n");
#elif defined(__x86_64__) && !defined(_WIN32)
#if defined(__APPLE__)
#define SR_SYM(x) "_" #x
#else
#define SR_SYM(x) #x
#endif
/* Each: rbp kept and naming the frame, `fn` (rdi) into r11 and `sp` (rsi) into r10, the arguments moved (`SD2` in
 * xmm0 and xmm1 already; `SDI`'s integer from rdx to rdi; `SU8` from rdx to rdi; `SA16` from rdx and rcx to rdi and
 * rsi), the stack pointer set, the call, which pushes its return address just below `sp`, and the way back by rbp. */
#define SR_CALL(name, moves)                                                                                       \
    __asm__(".text\n.p2align 4\n.globl " SR_SYM(name) "\n" SR_SYM(name) ":\n"                                     \
            ".cfi_startproc\n"                                                                                     \
            "pushq %rbp\n.cfi_def_cfa_offset 16\n.cfi_offset %rbp, -16\n"                                          \
            "movq %rsp, %rbp\n.cfi_def_cfa_register %rbp\n"                                                        \
            "movq %rdi, %r11\n"                                                                                    \
            "movq %rsi, %r10\n" moves "movq %r10, %rsp\n"                                                          \
            "callq *%r11\n"                                                                                        \
            "movq %rbp, %rsp\n"                                                                                    \
            "popq %rbp\n.cfi_def_cfa %rsp, 8\n"                                                                    \
            "retq\n"                                                                                               \
            ".cfi_endproc\n")
SR_CALL(sr_call_d2, "");
SR_CALL(sr_call_di, "movq %rdx, %rdi\n");
SR_CALL(sr_call_u8, "movq %rdx, %rdi\n");
SR_CALL(sr_call_a16, "movq %rdx, %rdi\nmovq %rcx, %rsi\n");
SR_CALL(sr_call_late, "movsd 0(%rdx), %xmm0\nmovsd 8(%rdx), %xmm1\nmovsd 16(%rdx), %xmm2\nmovsd 24(%rdx), %xmm3\n"
                      "movsd 32(%rdx), %xmm4\nmovsd 40(%rdx), %xmm5\nmovsd 48(%rdx), %xmm6\nmovsd 56(%rdx), %xmm7\n"
                      "movups (%rcx), %xmm8\nmovups %xmm8, (%r10)\n");
SR_CALL(sr_call_pk, "movups (%rdx), %xmm8\nmovups %xmm8, (%r10)\n");
#else
SD2 sr_call_d2(sr_d2_cb fn, uintptr_t sp, SD2 r) {
    (void)sp;
    return fn(r);
}
SDI sr_call_di(sr_di_cb fn, uintptr_t sp, SDI r) {
    (void)sp;
    return fn(r);
}
SU8 sr_call_u8(sr_u8_cb fn, uintptr_t sp, SU8 r) {
    (void)sp;
    return fn(r);
}
SA16 sr_call_a16(sr_a16_cb fn, uintptr_t sp, SA16 r) {
    (void)sp;
    return fn(r);
}
SD2 sr_call_late(sr_late_cb fn, uintptr_t sp, const double *d, const SD2 *r) {
    (void)sp;
    return fn(d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7], *r);
}
int64_t sr_call_pk(sr_pk_cb fn, uintptr_t sp, const SPK *r) {
    (void)sp;
    return fn(*r);
}
#endif

/* Each callback gives back what C checks here: 1 where right. `SD2`, `SDI` and `SA16`: the first member doubled and
 * the second plus one; `SU8`: the integer doubled; `late`: the record's first member plus the doubles' sum, and its
 * second; `SPK`: its integer doubled plus its byte. */
static int64_t sr_once(uintptr_t sp, int64_t k) {
    if (sr_kind == 0) {
        SD2 got = sr_call_d2(sr_d2_fn, sp, (SD2){(double)k, 0.5});
        return got.a == 2.0 * (double)k && got.b == 1.5;
    }
    if (sr_kind == 1) {
        SDI got = sr_call_di(sr_di_fn, sp, (SDI){(double)k, 7});
        return got.a == 2.0 * (double)k && got.b == 8;
    }
    if (sr_kind == 2) {
        SU8 got = sr_call_u8(sr_u8_fn, sp, (SU8){.n = k});
        return got.n == 2 * k;
    }
    if (sr_kind == 3) {
        SA16 got = sr_call_a16(sr_a16_fn, sp, (SA16){k, 7});
        return got.a == 2 * k && got.b == 8;
    }
    if (sr_kind == 4) {
        double d[8] = {1, 2, 3, 4, 5, 6, 7, 8};
        SD2 r = {(double)k, 0.5};
        SD2 got = sr_call_late(sr_late_fn, sp, d, &r);
        return got.a == (double)k + 36.0 && got.b == 0.5;
    }
    SPK r;
    memset(&r, 0, sizeof r);
    r.c = 3;
    r.x = k;
    return sr_call_pk(sr_pk_fn, sp, &r) == 2 * k + 3;
}

static void sr_entry(void) { sr_out = sr_once((uintptr_t)sr_block + SR_SIZE + (uintptr_t)sr_room, sr_arg); }

static int64_t sr_run(int64_t kind, int64_t k, int64_t room) {
    sr_block = malloc(2 * SR_SIZE);
    if (sr_block == NULL) return -2;
    memset(sr_block, 0xA5, SR_SIZE);
    sr_kind = kind;
    sr_arg = k;
    sr_room = room;
    sr_out = 0;
    if (getcontext(&sr_co) != 0) return -4;
    sr_co.uc_stack.ss_sp = sr_block + SR_SIZE;
    sr_co.uc_stack.ss_size = SR_SIZE;
    sr_co.uc_link = &sr_home;
    makecontext(&sr_co, sr_entry, 0);
    if (swapcontext(&sr_home, &sr_co) != 0) return -5;
    return sr_out;
}

static inline int64_t sr_d2(sr_d2_cb cb, int64_t k, int64_t room) {
    sr_d2_fn = cb;
    return sr_run(0, k, room);
}
static inline int64_t sr_di(sr_di_cb cb, int64_t k, int64_t room) {
    sr_di_fn = cb;
    return sr_run(1, k, room);
}
static inline int64_t sr_u8(sr_u8_cb cb, int64_t k, int64_t room) {
    sr_u8_fn = cb;
    return sr_run(2, k, room);
}
static inline int64_t sr_a16(sr_a16_cb cb, int64_t k, int64_t room) {
    sr_a16_fn = cb;
    return sr_run(3, k, room);
}
static inline int64_t sr_late(sr_late_cb cb, int64_t k, int64_t room) {
    sr_late_fn = cb;
    return sr_run(4, k, room);
}
static inline int64_t sr_pk(sr_pk_cb cb, int64_t k, int64_t room) {
    sr_pk_fn = cb;
    return sr_run(5, k, room);
}

/* How many of the 64 KiB below the coroutine's stack the last run wrote, its block given back. */
static inline int64_t sr_below(void) {
    int64_t written = 0;
    for (size_t i = 0; i < SR_SIZE; i++) written += sr_block[i] != 0xA5;
    free(sr_block);
    sr_block = NULL;
    return written;
}

/* `kind`'s callback called from `room` bytes under the top of a block of 64 KiB C mapped, a page of no access right
 * above it, switched to by C's own assembly, never named to `makecontext`: 1 where right. */
static int64_t sr_unknown(int64_t kind, int64_t k, int64_t room) {
    size_t page = (size_t)sysconf(_SC_PAGESIZE), size = SR_SIZE;
    unsigned char *block = mmap(NULL, size + page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (block == MAP_FAILED || mprotect(block + size, page, PROT_NONE) != 0) return -1;
    sr_kind = kind;
    int64_t right = sr_once((uintptr_t)block + size - (uintptr_t)room, k);
    munmap(block, size + page);
    return right;
}
static inline int64_t sr_late_unknown(sr_late_cb cb, int64_t k, int64_t room) {
    sr_late_fn = cb;
    return sr_unknown(4, k, room);
}
static inline int64_t sr_pk_unknown(sr_pk_cb cb, int64_t k, int64_t room) {
    sr_pk_fn = cb;
    return sr_unknown(5, k, room);
}
