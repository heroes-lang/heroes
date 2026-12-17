/* The header of defect 3321's malformed table (the review of its repair,
 * item M2, 2026-12-17): `heroes_trapped` keeps a frame record, carries in its
 * call frame information one rule the format allows and no compiler writes,
 * `DW_CFA_GNU_negative_offset_extended` (0x2f) for a register no step reads
 * with the offset 2^63, written with `.cfi_escape` as ten bytes of unsigned
 * LEB128, and then stops on an instruction that is no instruction (`ud2`,
 * `udf #0`), a SIGILL. The crash handler's walk reads the function's table
 * for that pc on Linux (`runtime/parts/cfi.c`), and the runtime of
 * `619479345` negated the offset as the most negative signed number,
 * undefined behaviour, which the sanitizer a `--sanitize` build compiles the
 * runtime with reports as `runtime error: negation of
 * -9223372036854775808`. On Darwin, whose walk reads no table, the function
 * keeps its record without the rule; on Windows, where the case is skipped
 * (no part of the runtime reads its unwind data, and its trap is told in
 * other words, `tests/harness/platform_skips.hero`) and every suite still
 * builds it, plain C. */
#include <stdint.h>

#if defined(_WIN32)

static inline int64_t heroes_trapped(int64_t n) {
    if (n != 0) __builtin_trap();
    return n;
}

#elif defined(__x86_64__)

__attribute__((naked, noinline)) static int64_t heroes_trapped(int64_t n) {
    __asm__("pushq %rbp\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset %rbp, -16\n"
            "movq %rsp, %rbp\n"
            ".cfi_def_cfa_register %rbp\n"
            ".cfi_escape 0x2f, 0x03, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x01\n"
            "ud2\n"
            "popq %rbp\n"
            ".cfi_def_cfa %rsp, 8\n"
            "retq\n");
}

#elif defined(__aarch64__) && defined(__APPLE__)

__attribute__((naked, noinline)) static int64_t heroes_trapped(int64_t n) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, sp\n"
            ".cfi_def_cfa w29, 16\n"
            "udf #0\n"
            ".cfi_def_cfa sp, 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

#elif defined(__aarch64__)

__attribute__((naked, noinline)) static int64_t heroes_trapped(int64_t n) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, sp\n"
            ".cfi_def_cfa w29, 16\n"
            ".cfi_escape 0x2f, 0x13, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x01\n"
            "udf #0\n"
            ".cfi_def_cfa sp, 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

#else
#error "defect 3321's malformed table writes its function of C for x86-64 and AArch64"
#endif
