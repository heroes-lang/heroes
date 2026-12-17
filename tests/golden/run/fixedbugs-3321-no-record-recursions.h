/* The header of defect 3321's two recursions of C (the review of its repair,
 * item B1, 2026-12-17): `heroes_roomy` and `heroes_tight` each call
 * themselves `n` deep, through a local label, so no platform's prefix of a
 * symbol's name enters them. Written in assembly with the call frame
 * information every compiler writes, by the directives `.cfi_*`, so no word
 * of the program's build can give them a frame record or fold the recursion
 * into a loop.
 *
 * ON LINUX THEY KEEP NO FRAME RECORD and zero the frame register at every
 * level, the shape of MemorySanitizer's `__interceptor_memset` repeated,
 * which only the table steps out of. `heroes_roomy` takes 224 bytes a level,
 * so with the case's 40 the stack runs out inside its deepest levels on
 * every run: each level of the case's own recursion moves the stack by less
 * than one of these, and every one before it came back from all 40.
 * `heroes_tight` takes 16 bytes a level, the least a call and a saved
 * register leave, and the case asks 2^20 levels, 16 MiB, so an 8 MiB stack
 * runs out about half a million levels inside it. The runtime of
 * `619479345`, whose climb out of C stopped after 16 frames, named the C
 * function at both depths, as did `dc5d1f4b1`'s, whose walk had no climb.
 *
 * ON DARWIN THEY KEEP ONE, since Darwin's ABI keeps a frame record in every
 * function (`runtime/parts/stack.c`, `hero_stack_up_through_c`), so there
 * the walk up the records climbs them, and the half a million levels are
 * defect 3322's shape, which named the C function before its repair.
 *
 * On Windows, where the cases are skipped (its guard names no function,
 * `tests/harness/platform_skips.hero`) and every suite still builds them,
 * plain C. */
#include <stdint.h>

#if defined(_WIN32)

static inline int64_t heroes_roomy(int64_t n) {
    volatile int64_t room[26];
    room[0] = n;
    return room[0];
}

static inline int64_t heroes_tight(int64_t n) {
    volatile int64_t room[2];
    room[0] = n;
    return room[0];
}

#elif defined(__x86_64__)

__attribute__((naked, noinline)) static int64_t heroes_roomy(int64_t n) {
    __asm__("0:\n"
            "pushq %rbp\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset %rbp, -16\n"
            "xorl %ebp, %ebp\n"
            "subq $208, %rsp\n"
            ".cfi_def_cfa_offset 224\n"
            "movq %rdi, (%rsp)\n"
            "decq %rdi\n"
            "jz 1f\n"
            "callq 0b\n"
            "1:\n"
            "movq (%rsp), %rax\n"
            "addq $208, %rsp\n"
            ".cfi_def_cfa_offset 16\n"
            "popq %rbp\n"
            ".cfi_def_cfa_offset 8\n"
            ".cfi_restore %rbp\n"
            "retq\n");
}

__attribute__((naked, noinline)) static int64_t heroes_tight(int64_t n) {
    __asm__("0:\n"
            "pushq %rbp\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset %rbp, -16\n"
            "xorl %ebp, %ebp\n"
            "movq %rdi, %rax\n"
            "decq %rdi\n"
            "jz 1f\n"
            "callq 0b\n"
            "1:\n"
            "popq %rbp\n"
            ".cfi_def_cfa_offset 8\n"
            ".cfi_restore %rbp\n"
            "retq\n");
}

#elif defined(__aarch64__) && defined(__APPLE__)

__attribute__((naked, noinline)) static int64_t heroes_roomy(int64_t n) {
    __asm__("0:\n"
            "stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, sp\n"
            ".cfi_def_cfa w29, 16\n"
            "sub sp, sp, #208\n"
            "str x0, [sp]\n"
            "subs x0, x0, #1\n"
            "b.eq 1f\n"
            "bl 0b\n"
            "1:\n"
            "ldr x0, [sp]\n"
            "mov sp, x29\n"
            ".cfi_def_cfa sp, 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

__attribute__((naked, noinline)) static int64_t heroes_tight(int64_t n) {
    __asm__("0:\n"
            "stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, sp\n"
            ".cfi_def_cfa w29, 16\n"
            "subs x0, x0, #1\n"
            "b.eq 1f\n"
            "bl 0b\n"
            "1:\n"
            ".cfi_def_cfa sp, 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

#elif defined(__aarch64__)

__attribute__((naked, noinline)) static int64_t heroes_roomy(int64_t n) {
    __asm__("0:\n"
            "stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, xzr\n"
            "sub sp, sp, #208\n"
            ".cfi_def_cfa_offset 224\n"
            "str x0, [sp]\n"
            "subs x0, x0, #1\n"
            "b.eq 1f\n"
            "bl 0b\n"
            "1:\n"
            "ldr x0, [sp]\n"
            "add sp, sp, #208\n"
            ".cfi_def_cfa_offset 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

__attribute__((naked, noinline)) static int64_t heroes_tight(int64_t n) {
    __asm__("0:\n"
            "stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, xzr\n"
            "subs x0, x0, #1\n"
            "b.eq 1f\n"
            "bl 0b\n"
            "1:\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

#else
#error "defect 3321's recursions write their functions of C for x86-64 and AArch64"
#endif
