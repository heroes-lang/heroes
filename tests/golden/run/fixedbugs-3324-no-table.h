/* The header of defect 3324's case (panel 273, 2026-12-20): `heroes_c`, a
 * function of C that no frame description covers and that keeps no frame
 * record. Written as a top-level block of assembly with no `.cfi_*`
 * directive, as a hand-written routine of a static library may be, so no
 * table of the executable describes it; it saves the frame register (and on
 * AArch64 the link register), then zeroes them, and takes 3 KiB of stack, so
 * the stack runs out inside it on every run and neither register names the
 * program's function that called it. The runtime before defect 3324's repair
 * said `panic: stack exhausted in heroes_c`, the C function's own symbol, 5
 * runs of 5 at -O0 and at -O2 on Linux arm64, Linux x86-64 and this Mac
 * (panel 273's compiler-engineer); the report names no function since.
 * Darwin's form is Mach-O's spelling of the same routine, which the assembler
 * gives no unwind entry; on Windows, whose guard names no function, plain C. */
#include <stdint.h>

#if defined(_WIN32)

static inline int64_t heroes_c(int64_t n) {
    volatile int64_t room[384];
    room[0] = n;
    return room[0];
}

#elif defined(__APPLE__) && defined(__aarch64__)

int64_t heroes_c(int64_t n);
__asm__(".text\n.p2align 2\n.globl _heroes_c\n_heroes_c:\n"
        "stp x29, x30, [sp, #-16]!\nmov x29, xzr\nmov x30, xzr\nsub sp, sp, #3072\nstr x0, [sp]\nldr x0, [sp]\n"
        "add sp, sp, #3072\nldp x29, x30, [sp], #16\nret\n");

#elif defined(__x86_64__)

int64_t heroes_c(int64_t n);
__asm__(".text\n.p2align 4\n.globl heroes_c\n.hidden heroes_c\n.type heroes_c,@function\nheroes_c:\n"
        "pushq %rbp\nxorl %ebp, %ebp\nsubq $3072, %rsp\nmovq %rdi, (%rsp)\nmovq (%rsp), %rax\n"
        "addq $3072, %rsp\npopq %rbp\nretq\n.size heroes_c, .-heroes_c\n");

#elif defined(__aarch64__)

int64_t heroes_c(int64_t n);
__asm__(".text\n.p2align 4\n.globl heroes_c\n.hidden heroes_c\n.type heroes_c,%function\nheroes_c:\n"
        "stp x29, x30, [sp, #-16]!\nmov x29, xzr\nmov x30, xzr\nsub sp, sp, #3072\nstr x0, [sp]\nldr x0, [sp]\n"
        "add sp, sp, #3072\nldp x29, x30, [sp], #16\nret\n.size heroes_c, .-heroes_c\n");

#else
#error "defect 3324's case writes its function of C for x86-64 and AArch64"
#endif
