/* The header of defect 3321's two AArch64 cases (the review of its repair,
 * item M1, 2026-12-17): two functions of C that keep no frame record and
 * take 3 KiB of stack below their own, as `fixedbugs-3321-no-record.h`'s
 * `heroes_dig` does, so the stack runs out inside them on every run.
 *
 * ON LINUX AARCH64 THEY ZERO THE LINK REGISTER TOO, after saving it, so
 * neither register a fault leaves names the caller and only the table's rule
 * for the saved return address does: `heroes_unlinked` plainly, and
 * `heroes_signed` with that address signed first (`paciasp`, written `hint
 * #25` so any assembler takes it, and `.cfi_negate_ra_state`), which a step
 * names only once its signature is taken off. `heroes_dig` zeroes the frame
 * register alone, and the link register still named `down` there with the
 * runtime of `dc5d1f4b1`, which climbs no table, 10 runs of 10 at -O0 and at
 * -O2 (the review's `e1-case-arm64.txt`), so no case pinned the AArch64 half of the
 * table's reading.
 *
 * On Linux x86-64, which has no link register, they are `heroes_dig`'s
 * shape; on Darwin they keep the frame record that platform's ABI asks of
 * every function, and zero the link register after it; on Windows, where
 * the cases are skipped (its guard names no function,
 * `tests/harness/platform_skips.hero`) and every suite still builds them,
 * plain C. Written in assembly, with the call frame information every
 * compiler writes, by the directives `.cfi_*`. */
#include <stdint.h>

#if defined(_WIN32)

static inline int64_t heroes_unlinked(int64_t n) {
    volatile int64_t room[384];
    room[0] = n;
    return room[0];
}

static inline int64_t heroes_signed(int64_t n) {
    volatile int64_t room[384];
    room[0] = n;
    return room[0];
}

#elif defined(__x86_64__)

__attribute__((naked, noinline)) static int64_t heroes_unlinked(int64_t n) {
    __asm__("pushq %rbp\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset %rbp, -16\n"
            "xorl %ebp, %ebp\n"
            "subq $3072, %rsp\n"
            ".cfi_def_cfa_offset 3088\n"
            "movq %rdi, (%rsp)\n"
            "movq (%rsp), %rax\n"
            "addq $3072, %rsp\n"
            ".cfi_def_cfa_offset 16\n"
            "popq %rbp\n"
            ".cfi_def_cfa_offset 8\n"
            ".cfi_restore %rbp\n"
            "retq\n");
}

__attribute__((naked, noinline)) static int64_t heroes_signed(int64_t n) {
    __asm__("pushq %rbp\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset %rbp, -16\n"
            "xorl %ebp, %ebp\n"
            "subq $3072, %rsp\n"
            ".cfi_def_cfa_offset 3088\n"
            "movq %rdi, (%rsp)\n"
            "movq (%rsp), %rax\n"
            "addq $3072, %rsp\n"
            ".cfi_def_cfa_offset 16\n"
            "popq %rbp\n"
            ".cfi_def_cfa_offset 8\n"
            ".cfi_restore %rbp\n"
            "retq\n");
}

#elif defined(__aarch64__) && defined(__APPLE__)

__attribute__((naked, noinline)) static int64_t heroes_unlinked(int64_t n) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, sp\n"
            ".cfi_def_cfa w29, 16\n"
            "mov x30, xzr\n"
            "sub sp, sp, #3072\n"
            "str x0, [sp]\n"
            "ldr x0, [sp]\n"
            "mov sp, x29\n"
            ".cfi_def_cfa sp, 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

__attribute__((naked, noinline)) static int64_t heroes_signed(int64_t n) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, sp\n"
            ".cfi_def_cfa w29, 16\n"
            "mov x30, xzr\n"
            "sub sp, sp, #3072\n"
            "str x0, [sp]\n"
            "ldr x0, [sp]\n"
            "mov sp, x29\n"
            ".cfi_def_cfa sp, 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

#elif defined(__aarch64__)

__attribute__((naked, noinline)) static int64_t heroes_unlinked(int64_t n) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, xzr\n"
            "mov x30, xzr\n"
            "sub sp, sp, #3072\n"
            ".cfi_def_cfa_offset 3088\n"
            "str x0, [sp]\n"
            "ldr x0, [sp]\n"
            "add sp, sp, #3072\n"
            ".cfi_def_cfa_offset 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

__attribute__((naked, noinline)) static int64_t heroes_signed(int64_t n) {
    __asm__("hint #25\n"
            ".cfi_negate_ra_state\n"
            "stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, xzr\n"
            "mov x30, xzr\n"
            "sub sp, sp, #3072\n"
            ".cfi_def_cfa_offset 3088\n"
            "str x0, [sp]\n"
            "ldr x0, [sp]\n"
            "add sp, sp, #3072\n"
            ".cfi_def_cfa_offset 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "hint #29\n"
            ".cfi_negate_ra_state\n"
            "ret\n");
}

#else
#error "defect 3321's AArch64 cases write their functions of C for x86-64 and AArch64"
#endif
