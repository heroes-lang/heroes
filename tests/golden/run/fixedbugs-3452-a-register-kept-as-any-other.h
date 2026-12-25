/* The header of defect 3452's three cases (2026-12-25): routines of C that no
 * frame description covers and that keep in the FRAME REGISTER an address of
 * their own room, as C compiled with `-fomit-frame-pointer` and without
 * unwind tables may keep anything there. They never write that room, so what
 * the address points at is what an earlier call left: here the frame record
 * of `heroes_mark`, whose return address names the program's `under`, which
 * has returned. The report's walk read those two words as a frame record and
 * named `under` where `leaf` had called.
 *
 * THE PLACE IS NOT LEFT TO CHANCE. The program descends 100 calls of `under`,
 * the last of which calls `heroes_mark`, and that keeps the address of its
 * own record in `heroes_left`; once they have returned, a routine called from
 * `leaf` takes a room that reaches below that address, writes nothing in it
 * above the address, and holds the address in the frame register while it
 * faults. Should the record not stand below the routine (`heroes_room`), the
 * routine is not called, 0 is answered, and the case, which expects a report,
 * is red. The link register is zeroed, as defect 3324's header zeroes it,
 * so on AArch64 nothing else names `leaf` either.
 *
 * `heroes_scratch` reads the address it is given; `heroes_runs_out` writes at
 * the bottom of its room, 8 KiB below the record, so of a recursion that
 * calls both `under` and it at each level, it is the one that meets the end
 * of the stack; `heroes_between` calls `heroes_inner`, a function of C the
 * table DOES describe, so the walk steps out of that one and stops at the
 * frame the table does not describe.
 *
 * ON DARWIN the ABI reserves the frame register for a valid record, so C may
 * not do this and the routines zero it, as defect 3324's does: the report
 * names no function there before the repair and after. On Windows, whose
 * reports of these faults name no function, plain C. */
#include <stdint.h>

/* How deep `under` goes: read from memory, so no level of optimisation
 * unfolds the descent. */
static __attribute__((noinline)) int64_t heroes_deep(void) {
    static volatile int64_t deep = 100;
    return deep;
}

#if defined(_WIN32)

static __attribute__((noinline)) int64_t heroes_mark(int64_t n) {
    volatile int64_t kept = n;
    return kept;
}

static __attribute__((noinline)) int64_t heroes_reads(int64_t n) {
    return *(volatile int64_t *)(uintptr_t)(n * 16);
}

static __attribute__((noinline)) int64_t heroes_reads_between(int64_t n) {
    return *(volatile int64_t *)(uintptr_t)(n * 16);
}

static __attribute__((noinline)) int64_t heroes_descends(int64_t n) {
    volatile int64_t room[384];
    room[0] = n;
    return room[0];
}

#else

/* Where `heroes_mark`'s frame record stood. */
static uintptr_t heroes_left;

static __attribute__((noinline)) int64_t heroes_mark(int64_t n) {
    heroes_left = (uintptr_t)__builtin_frame_address(0);
    return n;
}

int64_t heroes_inner(uintptr_t at);
int64_t heroes_scratch(uintptr_t at, uintptr_t kept, uintptr_t room);
int64_t heroes_between(uintptr_t at, uintptr_t kept, uintptr_t room);
int64_t heroes_runs_out(uintptr_t n, uintptr_t kept, uintptr_t room);

__attribute__((noinline, used, visibility("hidden"))) int64_t heroes_inner(uintptr_t at) {
    return *(volatile int64_t *)at;
}

/* The room a routine called from the frame `here` takes to reach `below`
 * bytes under the record, a multiple of 16; 0 where the record is not at
 * least 1 KiB under `here`, clear of what the calls between write. */
static uintptr_t heroes_room(uintptr_t here, uintptr_t below) {
    if (heroes_left >= here || here - heroes_left < 1024) return 0;
    return (here - heroes_left + below + 15) & ~(uintptr_t)15;
}

static __attribute__((noinline)) int64_t heroes_reads(int64_t n) {
    uintptr_t room = heroes_room((uintptr_t)__builtin_frame_address(0), 64);
    if (room == 0) return 0;
    return heroes_scratch((uintptr_t)(n * 16), heroes_left, room) + 1;
}

static __attribute__((noinline)) int64_t heroes_reads_between(int64_t n) {
    uintptr_t room = heroes_room((uintptr_t)__builtin_frame_address(0), 64);
    if (room == 0) return 0;
    return heroes_between((uintptr_t)(n * 16), heroes_left, room) + 1;
}

static __attribute__((noinline)) int64_t heroes_descends(int64_t n) {
    uintptr_t room = heroes_room((uintptr_t)__builtin_frame_address(0), 8192);
    if (room == 0) return 0;
    return heroes_runs_out((uintptr_t)n, heroes_left, room);
}

/* The three routines, `at` (or `n`), `kept` and `room` in the first three
 * argument registers: the frame register saved, the room taken, the register
 * made `kept`, the body, all given back. */
#if defined(__APPLE__) && defined(__aarch64__)

#define HEROES_ROUTINE(name, body)                                                   \
    __asm__(".text\n.p2align 2\n.globl _" name "\n_" name ":\n"                      \
            "stp x29, x30, [sp, #-16]!\nsub sp, sp, x2\nmov x29, xzr\nmov x30, xzr\n" \
            body "add sp, sp, x2\nldp x29, x30, [sp], #16\nret\n")

HEROES_ROUTINE("heroes_scratch", "ldr x0, [x0]\n");
HEROES_ROUTINE("heroes_between", "str x2, [sp, #-16]!\nbl _heroes_inner\nldr x2, [sp], #16\n");
HEROES_ROUTINE("heroes_runs_out", "str x0, [sp]\nldr x0, [sp]\n");

#elif defined(__aarch64__)

#define HEROES_ROUTINE(name, body)                                                  \
    __asm__(".text\n.p2align 4\n.globl " name "\n.hidden " name "\n"                \
            ".type " name ",%function\n" name ":\n"                                 \
            "stp x29, x30, [sp, #-16]!\nsub sp, sp, x2\nmov x29, x1\nmov x30, xzr\n" \
            body "add sp, sp, x2\nldp x29, x30, [sp], #16\nret\n"                   \
            ".size " name ", .-" name "\n")

HEROES_ROUTINE("heroes_scratch", "ldr x0, [x0]\n");
HEROES_ROUTINE("heroes_between", "str x2, [sp, #-16]!\nbl heroes_inner\nldr x2, [sp], #16\n");
HEROES_ROUTINE("heroes_runs_out", "str x0, [sp]\nldr x0, [sp]\n");

#elif defined(__x86_64__) && !defined(__APPLE__)

#define HEROES_ROUTINE(name, body)                                       \
    __asm__(".text\n.p2align 4\n.globl " name "\n.hidden " name "\n"     \
            ".type " name ",@function\n" name ":\n"                      \
            "pushq %rbp\nsubq %rdx, %rsp\nmovq %rsi, %rbp\n"             \
            body "addq %rdx, %rsp\npopq %rbp\nretq\n"                    \
            ".size " name ", .-" name "\n")

HEROES_ROUTINE("heroes_scratch", "movq (%rdi), %rax\n");
HEROES_ROUTINE("heroes_between", "pushq %rdx\nsubq $8, %rsp\ncallq heroes_inner\naddq $8, %rsp\npopq %rdx\n");
HEROES_ROUTINE("heroes_runs_out", "movq %rdi, (%rsp)\nmovq (%rsp), %rax\n");

#else
#error "defect 3452's cases write their routines of C for Linux on x86-64 and AArch64 and for Darwin on AArch64"
#endif

#endif
