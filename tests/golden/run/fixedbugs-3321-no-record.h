/* The header of defect 3321's case: `heroes_dig`, a function of C that keeps
 * no frame record, holds 0 in the frame register, and takes 3 KiB of stack
 * below its own, the shape of MemorySanitizer's `__interceptor_memset`, which
 * holds a byte of its own in `rbp` at its call of the C library's `memset`.
 * Written in assembly, so no word of the program's build can give it a
 * record, with the call frame information every compiler writes, by the
 * directives `.cfi_*`. 3 KiB is past what a level of the case's recursion
 * takes besides, so the stack runs out inside it on every run, whichever
 * level that is, and short of the smallest guard page, 4 KiB, so no store of
 * it lands past one: the runtime before defect 3321's repair named
 * `heroes_dig` in 80 runs of 80 in Linux x86-64, at -O0 and -O2, plain and
 * under MemorySanitizer (2026-12-16). On Windows, where the case is skipped
 * (its guard names no function, `tests/harness/platform_skips.hero`) and
 * every suite still builds it, plain C. */
#include <stdint.h>

#if defined(_WIN32)

static inline int64_t heroes_dig(int64_t n) {
    volatile int64_t room[384];
    room[0] = n;
    return room[0];
}

#elif defined(__x86_64__)

__attribute__((naked, noinline)) static int64_t heroes_dig(int64_t n) {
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

#elif defined(__aarch64__)

__attribute__((naked, noinline)) static int64_t heroes_dig(int64_t n) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, xzr\n"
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

#else
#error "defect 3321's case writes its function of C for x86-64 and AArch64"
#endif
