/* fixedbugs-3453-a-jump-through-c-that-keeps-no-frame-records-gives-its-callbacks-back.h: C as a distribution builds a
 * library on x86-64, `nr_through`: it keeps no frame record, holds a number of its own in the frame register, and its
 * unwind table says where it saved the caller's. Through it C calls the program, and the program's callback calls C
 * that ends in a `longjmp` over the callback, as Lua's `lua_error` does. Written in assembly, since the program's own
 * C is built with frame records. macOS keeps a record in every function by its ABI, so there it is called straight. */
#if defined(_WIN32)
#error "this function is System V's and AArch64's; Windows unwinds by its own tables"
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
typedef int64_t (*nr_cb_t)(int64_t);
#define NR_C __attribute__((noinline, unused)) static
#if defined(__linux__) && defined(__x86_64__)
__asm__(".text\n.p2align 4\nnr_through_asm:\n.cfi_startproc\n"
        "pushq %rbp\n.cfi_def_cfa_offset 16\n.cfi_offset %rbp, -16\n"
        "movl $2, %ebp\nmovq %rdi, %rax\nmovq %rsi, %rdi\ncallq *%rax\n"
        "popq %rbp\n.cfi_def_cfa_offset 8\n.cfi_restore %rbp\nretq\n.cfi_endproc\n");
#elif defined(__linux__) && defined(__aarch64__)
__asm__(".text\n.p2align 2\nnr_through_asm:\n.cfi_startproc\n"
        "stp x29, x30, [sp, #-16]!\n.cfi_def_cfa_offset 16\n.cfi_offset w30, -8\n.cfi_offset w29, -16\n"
        "mov x29, #2\nmov x9, x0\nmov x0, x1\nblr x9\n"
        "ldp x29, x30, [sp], #16\n.cfi_def_cfa_offset 0\n.cfi_restore w29\n.cfi_restore w30\nret\n.cfi_endproc\n");
#endif
#if defined(__linux__)
int64_t nr_through_asm(nr_cb_t fn, int64_t n) __asm__("nr_through_asm");
#define nr_through nr_through_asm
#else
NR_C int64_t nr_through(nr_cb_t fn, int64_t n) { return fn(n) + 0; }
#endif
static sigjmp_buf nr_env;
static nr_cb_t nr_fn;
NR_C int64_t nr_leap(int64_t n) { siglongjmp(nr_env, (int)n + 1); }
NR_C void nr_caught(int sig) {
    (void)sig;
    siglongjmp(nr_env, 1);
}
NR_C int64_t nr_signal(int64_t n) {
    raise(SIGUSR1);
    return n;
}
/* What the program's callback calls: an error of the library's, or a signal that comes while the library runs. */
NR_C int64_t nr_error(int64_t n) { return nr_through(nr_leap, n); }
NR_C int64_t nr_interrupted(int64_t n) { return nr_through(nr_signal, n); }
/* `n` calls of the program, each ended by such a jump: how many came back here. */
NR_C int64_t nr_protected(nr_cb_t fn, int64_t n) {
    struct sigaction to = {0};
    to.sa_handler = nr_caught;
    sigaction(SIGUSR1, &to, NULL);
    nr_fn = fn;
    volatile int64_t left = 0;
    for (volatile int64_t i = 0; i < n; i++) {
        if (sigsetjmp(nr_env, 1) == 0) (void)nr_through(nr_fn, 0);
        else left++;
    }
    return left;
}
