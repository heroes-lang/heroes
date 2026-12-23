/* Defect 3426: C that keeps its arguments in its home space, the 32 bytes
 * above its return address that Microsoft's x64 convention gives every
 * function called. Written in assembly there, so no compiler's choice decides
 * whether they are written; plain C everywhere else, where no convention has
 * such a space. */
#include <stdint.h>

typedef int64_t (*f3426_cb)(int64_t);

static __attribute__((noinline)) int64_t f3426_calls(f3426_cb cb, int64_t n) {
    volatile int64_t kept = n;
    return cb(n) + kept;
}

int64_t f3426_sum(int64_t a, int64_t b, int64_t c, int64_t d);
#if defined(_WIN32) && defined(__x86_64__)
__asm__(".text\n.p2align 4\n.globl f3426_sum\nf3426_sum:\n"
        "movq %rcx, 8(%rsp)\n"
        "movq %rdx, 16(%rsp)\n"
        "movq %r8, 24(%rsp)\n"
        "movq %r9, 32(%rsp)\n"
        "movq 8(%rsp), %rax\n"
        "addq 16(%rsp), %rax\n"
        "addq 24(%rsp), %rax\n"
        "addq 32(%rsp), %rax\n"
        "retq\n");
#else
__attribute__((weak)) int64_t f3426_sum(int64_t a, int64_t b, int64_t c, int64_t d) { return a + b + c + d; }
#endif
