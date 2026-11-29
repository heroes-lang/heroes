/* Defect 2919 (lane sig4, after lane sig-family-3's `mx_0` and `mx_1`; the
 * shapes 4 to 8 panel 264's compiler-engineer's): a signal handler saves its
 * own point by the program's own assembly (`as_save`: the callee-saved
 * registers, the frame pointer, the return address and the stack pointer, a
 * save no function of the C library makes), then leaves its frames by
 * `siglongjmp` off the stack it runs on; the program's function is called;
 * then the save brings the handler back (`as_restore`), and it returns. The
 * function is called while the handler is still to run again, and MUST BE
 * REFUSED before it runs, in each `shape`:
 * 0 the handler on the thread's own stack, the save kept in a static, the
 *   jump into a coroutine on a heap stack, which calls the function;
 * 1 the handler on a coroutine's heap stack, the save kept in a static, the
 *   jump to the runner's save, which calls the function, then saves again
 *   for the coroutine to come back to once the handler has returned;
 * 2 as 1, the save kept on the runner's own frame;
 * 3 as 0, the handler on an alternate stack;
 * 4 as 1, the save kept in a `malloc`'d buffer;
 * 5 as 0, the save kept in a `malloc`'d buffer;
 * 7 as 0, the coroutine's stack carved from `as_run`'s own frame, above the
 *   call the signal interrupts (defect 2705's geometry).
 * And two the runtime can stop only when the handler returns through its
 * wrapper, the one point left where it can tell (panel 264's R1):
 * 6 as 0, but the coroutine calls no function of the program while the
 *   handler is away: nothing of Heroes runs inside the signal;
 * 8 (`as8_run`, `as8_back`) as 1, but the runner RETURNS to the program,
 *   whose own code runs while the handler is still to run again, with no
 *   callback between; the program later calls `as8_back`, which brings the
 *   handler back. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>

#if defined(__APPLE__)
#define AS_SYM(x) "_" #x
#else
#define AS_SYM(x) #x
#endif

/* as_save(buf) keeps the callee-saved registers, the frame pointer, the
 * return address and the stack pointer in buf and returns 0; as_restore(buf,
 * v) loads them and returns v from that as_save. */
int as_save(uint64_t *buf);
void as_restore(uint64_t *buf, int v);
#if defined(__aarch64__)
__asm__(".text\n.p2align 2\n.globl " AS_SYM(as_save) "\n" AS_SYM(as_save) ":\n"
        "  stp x19, x20, [x0, #0]\n  stp x21, x22, [x0, #16]\n  stp x23, x24, [x0, #32]\n"
        "  stp x25, x26, [x0, #48]\n  stp x27, x28, [x0, #64]\n  stp x29, x30, [x0, #80]\n"
        "  mov x9, sp\n  str x9, [x0, #96]\n"
        "  stp d8, d9, [x0, #104]\n  stp d10, d11, [x0, #120]\n  stp d12, d13, [x0, #136]\n  stp d14, d15, [x0, #152]\n"
        "  mov w0, #0\n  ret\n"
        ".globl " AS_SYM(as_restore) "\n" AS_SYM(as_restore) ":\n"
        "  ldp x19, x20, [x0, #0]\n  ldp x21, x22, [x0, #16]\n  ldp x23, x24, [x0, #32]\n"
        "  ldp x25, x26, [x0, #48]\n  ldp x27, x28, [x0, #64]\n  ldp x29, x30, [x0, #80]\n"
        "  ldr x9, [x0, #96]\n  mov sp, x9\n"
        "  ldp d8, d9, [x0, #104]\n  ldp d10, d11, [x0, #120]\n  ldp d12, d13, [x0, #136]\n  ldp d14, d15, [x0, #152]\n"
        "  mov w0, w1\n  ret\n");
#elif defined(__x86_64__)
__asm__(".text\n.globl " AS_SYM(as_save) "\n" AS_SYM(as_save) ":\n"
        "  mov %rbx, 0(%rdi)\n  mov %rbp, 8(%rdi)\n  mov %r12, 16(%rdi)\n  mov %r13, 24(%rdi)\n"
        "  mov %r14, 32(%rdi)\n  mov %r15, 40(%rdi)\n  lea 8(%rsp), %rdx\n  mov %rdx, 48(%rdi)\n"
        "  mov (%rsp), %rdx\n  mov %rdx, 56(%rdi)\n  xor %eax, %eax\n  ret\n"
        ".globl " AS_SYM(as_restore) "\n" AS_SYM(as_restore) ":\n"
        "  mov %esi, %eax\n  mov 0(%rdi), %rbx\n  mov 8(%rdi), %rbp\n  mov 16(%rdi), %r12\n"
        "  mov 24(%rdi), %r13\n  mov 32(%rdi), %r14\n  mov 40(%rdi), %r15\n  mov 48(%rdi), %rsp\n"
        "  jmp *56(%rdi)\n");
#else
#error this header names no as_save for this machine
#endif

typedef int64_t (*as_cb_t)(int64_t);
static as_cb_t as_f;
static int as_shape;
static volatile int64_t as_got = -7;
static uint64_t as_kept_save[32];
static uint64_t *volatile as_buf;
static sigjmp_buf as_runner, as_cobuf, as_done;
static ucontext_t as_main, as_co;
static void *as_kept[8];
static char *as_carved;

static void as_handler(int sig) {
    (void)sig;
    if (as_save(as_buf) != 0) return;
    if (as_shape == 1 || as_shape == 2 || as_shape == 4) siglongjmp(as_runner, 1);
    siglongjmp(as_cobuf, 1);
}

/* Shapes 0 and 3: a save, a yield, and once jumped into, the function, then
 * the handler brought back. */
static void as_body_jumped(void) {
    if (sigsetjmp(as_cobuf, 0) == 0) swapcontext(&as_co, &as_main);
    as_got = as_shape == 6 ? 70 : as_f(7);
    as_restore(as_buf, 1);
}

/* Shapes 1 and 2: the signal raised on the coroutine's own stack, and once
 * the handler has returned, back to the runner's last save. */
static void as_body_raising(void) {
    raise(SIGUSR1);
    siglongjmp(as_done, 1);
}

static int as_start(void (*body)(void)) {
    size_t size = (size_t)256 << 10;
    void *stack = as_shape == 7 ? (void *)as_carved : malloc(size);
    if (as_shape == 7) size = (size_t)1 << 16;
    as_kept[as_shape & 7] = stack;
    if (stack == NULL || getcontext(&as_co) != 0) return -1;
    as_co.uc_stack.ss_sp = stack;
    as_co.uc_stack.ss_size = size;
    as_co.uc_link = &as_main;
    makecontext(&as_co, body, 0);
    return 0;
}

__attribute__((noinline)) static int64_t as_run(int32_t shape, as_cb_t cb) {
    uint64_t on_frame[32];
    _Alignas(16) char carved[(size_t)1 << 16];
    as_carved = carved;
    as_f = cb;
    as_shape = shape;
    as_buf = shape == 2 ? on_frame : as_kept_save;
    if (shape == 4 || shape == 5) {
        as_buf = malloc(32 * sizeof(uint64_t));
        if (as_buf == NULL) return -1;
    }
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = as_handler;
    sigemptyset(&sa.sa_mask);
    if (shape == 3) {
        size_t size = (size_t)256 << 10;
        void *alt = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
        if (alt == MAP_FAILED) return -1;
        stack_t ss = {.ss_sp = alt, .ss_size = size, .ss_flags = 0};
        if (sigaltstack(&ss, NULL) != 0) return -1;
        sa.sa_flags = SA_ONSTACK;
    }
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -1;
    if (shape == 1 || shape == 2 || shape == 4) {
        if (as_start(as_body_raising) != 0) return -1;
        if (sigsetjmp(as_runner, 0) == 0) {
            swapcontext(&as_main, &as_co);
            __asm__ volatile("" ::"r"(on_frame) : "memory");
            return as_got;
        }
        as_got = as_f(8);
        if (sigsetjmp(as_done, 0) == 0) as_restore(as_buf, 1);
        return as_got;
    }
    if (as_start(as_body_jumped) != 0) return -1;
    swapcontext(&as_main, &as_co);
    raise(SIGUSR1);
    __asm__ volatile("" ::"r"(carved) : "memory");
    return as_got;
}

/* Shape 8: the runner returns to the program once the handler's jump has
 * reached it, and `as8_back` brings the handler back later. */
static sigjmp_buf as8_done;
static void as8_body(void);
__attribute__((noinline)) static int64_t as8_run(void) {
    as_shape = 1;
    as_buf = as_kept_save;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = as_handler;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -1;
    if (as_start(as8_body) != 0) return -1;
    if (sigsetjmp(as_runner, 0) == 0) {
        swapcontext(&as_main, &as_co);
        return -3;
    }
    return 1;
}
static void as8_body(void) {
    raise(SIGUSR1);
    siglongjmp(as8_done, 1);
}
__attribute__((noinline)) static int64_t as8_back(void) {
    if (sigsetjmp(as8_done, 0) == 0) as_restore(as_buf, 1);
    return 2;
}
