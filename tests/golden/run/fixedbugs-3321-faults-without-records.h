/* The header of defect 3321's fault reports (the review of its repair, item
 * M3, 2026-12-17): two functions of C that read memory nothing maps and keep
 * no frame record on Linux, so a report that names the program's function
 * under them names it only by climbing the executable's call frame
 * information (`runtime/parts/cfi.c`), as the report of a stack run out does
 * since that repair. `heroes_null_read` reads at address 0x10, inside the
 * null window on every platform; `heroes_far_read` reads at the address it is
 * handed, which `heroes_given_back` takes from the system: a page it mapped
 * and gave back, never an address the case presumes unmapped, as defect
 * 3180's case reads, and far above the null window.
 *
 * ON LINUX they save the frame register and the link register, zero both, and
 * read, the shape of MemorySanitizer's `__interceptor_memset` with AArch64's
 * link register spent too, so neither register a fault leaves names the
 * caller; the runtime of `dc5d1f4b1`, which climbs no table, named the C
 * function or none. On Darwin they keep the frame record that platform's ABI
 * asks of every function; on Windows, where the cases are skipped (its
 * reports name no function, `tests/harness/platform_skips.hero`) and every
 * suite still builds them, plain C. Written in assembly, with the call frame
 * information every compiler writes, by the directives `.cfi_*`. */
#include <stdint.h>
#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/mman.h>
#endif

static __attribute__((noinline)) int64_t heroes_given_back(void) {
#if defined(_WIN32)
    void *page = VirtualAlloc(NULL, 65536, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (page == NULL) return -1;
    VirtualFree(page, 0, MEM_RELEASE);
#else
    void *page = mmap(NULL, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (page == MAP_FAILED) return -1;
    munmap(page, 65536);
#endif
    return (int64_t)(uintptr_t)page;
}

#if defined(_WIN32)

static __attribute__((noinline)) int64_t heroes_null_read(int64_t n) {
    volatile int64_t *at = (volatile int64_t *)(uintptr_t)(n * 16);
    return *at;
}

static __attribute__((noinline)) int64_t heroes_far_read(int64_t at) {
    return *(volatile int64_t *)(uintptr_t)at;
}

#elif defined(__x86_64__)

__attribute__((naked, noinline)) static int64_t heroes_null_read(int64_t n) {
    __asm__("pushq %rbp\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset %rbp, -16\n"
            "xorl %ebp, %ebp\n"
            "xorl %eax, %eax\n"
            "movq 16(%rax), %rax\n"
            "popq %rbp\n"
            ".cfi_def_cfa_offset 8\n"
            ".cfi_restore %rbp\n"
            "retq\n");
}

__attribute__((naked, noinline)) static int64_t heroes_far_read(int64_t at) {
    __asm__("pushq %rbp\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset %rbp, -16\n"
            "xorl %ebp, %ebp\n"
            "movq (%rdi), %rax\n"
            "popq %rbp\n"
            ".cfi_def_cfa_offset 8\n"
            ".cfi_restore %rbp\n"
            "retq\n");
}

#elif defined(__aarch64__) && defined(__APPLE__)

__attribute__((naked, noinline)) static int64_t heroes_null_read(int64_t n) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, sp\n"
            ".cfi_def_cfa w29, 16\n"
            "mov x30, xzr\n"
            "mov x0, xzr\n"
            "ldr x0, [x0, #16]\n"
            ".cfi_def_cfa sp, 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

__attribute__((naked, noinline)) static int64_t heroes_far_read(int64_t at) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, sp\n"
            ".cfi_def_cfa w29, 16\n"
            "mov x30, xzr\n"
            "ldr x0, [x0]\n"
            ".cfi_def_cfa sp, 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

#elif defined(__aarch64__)

__attribute__((naked, noinline)) static int64_t heroes_null_read(int64_t n) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, xzr\n"
            "mov x30, xzr\n"
            "mov x0, xzr\n"
            "ldr x0, [x0, #16]\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

__attribute__((naked, noinline)) static int64_t heroes_far_read(int64_t at) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, xzr\n"
            "mov x30, xzr\n"
            "ldr x0, [x0]\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

#else
#error "defect 3321's fault reports write their functions of C for x86-64 and AArch64"
#endif
