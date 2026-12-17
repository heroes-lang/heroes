/* The header of defect 3322's case: `heroes_records`, a function of C that
 * recurses `n` deep and keeps its frame record at every level, as C built
 * with the program's words does (`-fno-omit-frame-pointer`), and as Darwin's
 * ABI asks of every function. Written in assembly, so no optimiser can fold
 * the recursion into a loop, with the call frame information every compiler
 * writes, by the directives `.cfi_*`; it calls itself through a local label,
 * so no platform's prefix of a symbol's name enters it. 224 bytes a level,
 * so the stack runs out inside the recursion's deepest levels on every run:
 * each level of the case's own recursion moves the stack by less than one of
 * these, and every one before it came back from all 100. The runtime before
 * defect 3322's repair named `heroes_records` in 3 runs of 3 on Darwin arm64
 * and 5 of 5 in Linux x86-64 and arm64, at -O0 and -O2, with the runtimes of
 * `dc5d1f4b1` and `619479345` alike (2026-12-17). On Windows, where the case is skipped (its guard
 * names no function, `tests/harness/platform_skips.hero`) and every suite
 * still builds it, plain C. */
#include <stdint.h>

#if defined(_WIN32)

static inline int64_t heroes_records(int64_t n) {
    volatile int64_t room[26];
    room[0] = n;
    return room[0];
}

#elif defined(__x86_64__)

__attribute__((naked, noinline)) static int64_t heroes_records(int64_t n) {
    __asm__("0:\n"
            "pushq %rbp\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset %rbp, -16\n"
            "movq %rsp, %rbp\n"
            ".cfi_def_cfa_register %rbp\n"
            "subq $208, %rsp\n"
            "movq %rdi, (%rsp)\n"
            "decq %rdi\n"
            "jz 1f\n"
            "callq 0b\n"
            "1:\n"
            "movq (%rsp), %rax\n"
            "movq %rbp, %rsp\n"
            "popq %rbp\n"
            ".cfi_def_cfa %rsp, 8\n"
            "retq\n");
}

#elif defined(__aarch64__)

__attribute__((naked, noinline)) static int64_t heroes_records(int64_t n) {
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

#else
#error "defect 3322's case writes its function of C for x86-64 and AArch64"
#endif
