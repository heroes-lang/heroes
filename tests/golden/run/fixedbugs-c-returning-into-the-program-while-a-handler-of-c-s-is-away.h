/* Panel 264's R3 (lane as8): C returning into the program while a signal
 * handler of C's on that thread is away. A coroutine on a heap stack raises
 * SIGUSR1; its handler leaves by `siglongjmp` to the runner's save, and the
 * runner RETURNS to the program (`cr_run` gives 1), with no callback between;
 * `cr_back` would then bring the handler back, and the coroutine end by a
 * jump to `cr_back`'s save. Shapes:
 * 1 the handler on the coroutine's stack, its point saved by the program's
 *   own assembly (`as_save`: the callee-saved registers, the frame pointer,
 *   the return address and the stack pointer, a save no function of the C
 *   library makes) into a static;
 * 9 as 1, the handler on an alternate stack;
 * 10 as 1, the save a `sigsetjmp` inside the handler, a save the runtime
 *   sees, brought back by `siglongjmp`;
 * 12 as 1, the handler never brought back, the coroutine abandoned for good
 *   (a correct program by POSIX's letter: the signal interrupted `raise`,
 *   which is async-signal-safe).
 * And `cr_park`, `cr_wait_parked`, `cr_release`, `cr_noop` for two threads;
 * `cr_nest` for a callback that calls C; `cr_plain` for handlers that return
 * before C does. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>

#if defined(__APPLE__)
#define CR_SYM(x) "_" #x
#else
#define CR_SYM(x) #x
#endif

/* cr_save(buf) keeps the callee-saved registers, the frame pointer, the
 * return address and the stack pointer in buf and returns 0; cr_restore(buf,
 * v) loads them and returns v from that cr_save. */
int cr_save(uint64_t *buf);
void cr_restore(uint64_t *buf, int v);
#if defined(__aarch64__)
__asm__(".text\n.p2align 2\n.globl " CR_SYM(cr_save) "\n" CR_SYM(cr_save) ":\n"
        "  stp x19, x20, [x0, #0]\n  stp x21, x22, [x0, #16]\n  stp x23, x24, [x0, #32]\n"
        "  stp x25, x26, [x0, #48]\n  stp x27, x28, [x0, #64]\n  stp x29, x30, [x0, #80]\n"
        "  mov x9, sp\n  str x9, [x0, #96]\n"
        "  stp d8, d9, [x0, #104]\n  stp d10, d11, [x0, #120]\n  stp d12, d13, [x0, #136]\n  stp d14, d15, [x0, #152]\n"
        "  mov w0, #0\n  ret\n"
        ".globl " CR_SYM(cr_restore) "\n" CR_SYM(cr_restore) ":\n"
        "  ldp x19, x20, [x0, #0]\n  ldp x21, x22, [x0, #16]\n  ldp x23, x24, [x0, #32]\n"
        "  ldp x25, x26, [x0, #48]\n  ldp x27, x28, [x0, #64]\n  ldp x29, x30, [x0, #80]\n"
        "  ldr x9, [x0, #96]\n  mov sp, x9\n"
        "  ldp d8, d9, [x0, #104]\n  ldp d10, d11, [x0, #120]\n  ldp d12, d13, [x0, #136]\n  ldp d14, d15, [x0, #152]\n"
        "  mov w0, w1\n  ret\n");
#elif defined(__x86_64__)
__asm__(".text\n.globl " CR_SYM(cr_save) "\n" CR_SYM(cr_save) ":\n"
        "  mov %rbx, 0(%rdi)\n  mov %rbp, 8(%rdi)\n  mov %r12, 16(%rdi)\n  mov %r13, 24(%rdi)\n"
        "  mov %r14, 32(%rdi)\n  mov %r15, 40(%rdi)\n  lea 8(%rsp), %rdx\n  mov %rdx, 48(%rdi)\n"
        "  mov (%rsp), %rdx\n  mov %rdx, 56(%rdi)\n  xor %eax, %eax\n  ret\n"
        ".globl " CR_SYM(cr_restore) "\n" CR_SYM(cr_restore) ":\n"
        "  mov %esi, %eax\n  mov 0(%rdi), %rbx\n  mov 8(%rdi), %rbp\n  mov 16(%rdi), %r12\n"
        "  mov 24(%rdi), %r13\n  mov 32(%rdi), %r14\n  mov 40(%rdi), %r15\n  mov 48(%rdi), %rsp\n"
        "  jmp *56(%rdi)\n");
#else
#error this header names no cr_save for this machine
#endif

static uint64_t cr_kept[32];
static sigjmp_buf cr_runner, cr_seen, cr_done;
static ucontext_t cr_main, cr_co;
static int cr_shape;
static int cr_backed;

static void cr_handler(int sig) {
    (void)sig;
    if (cr_shape == 10) {
        if (sigsetjmp(cr_seen, 0) != 0) return;
    } else if (cr_save(cr_kept) != 0) {
        return;
    }
    siglongjmp(cr_runner, 1);
}

static void cr_body(void) {
    raise(SIGUSR1);
    siglongjmp(cr_done, 1);
}

__attribute__((noinline)) static int64_t cr_run(int32_t shape) {
    cr_shape = shape;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = cr_handler;
    sigemptyset(&sa.sa_mask);
    if (shape == 9) {
        size_t size = (size_t)256 << 10;
        void *alt = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
        if (alt == MAP_FAILED) return -1;
        stack_t ss = {.ss_sp = alt, .ss_size = size, .ss_flags = 0};
        if (sigaltstack(&ss, NULL) != 0) return -1;
        sa.sa_flags = SA_ONSTACK;
    }
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -1;
    size_t size = (size_t)256 << 10;
    void *stack = malloc(size);
    if (stack == NULL || getcontext(&cr_co) != 0) return -1;
    cr_co.uc_stack.ss_sp = stack;
    cr_co.uc_stack.ss_size = size;
    cr_co.uc_link = &cr_main;
    makecontext(&cr_co, cr_body, 0);
    if (sigsetjmp(cr_runner, 0) == 0) {
        swapcontext(&cr_main, &cr_co);
        return -3;
    }
    return 1;
}

__attribute__((noinline)) static int64_t cr_back(void) {
    if (cr_shape == 12 || cr_backed) return 0;
    cr_backed = 1;
    if (sigsetjmp(cr_done, 0) == 0) {
        if (cr_shape == 10) siglongjmp(cr_seen, 1);
        cr_restore(cr_kept, 1);
    }
    return 2;
}

/* Two threads: the one the program started makes its handler away and waits
 * in C; the starting thread meanwhile makes calls of C that return into the
 * program, then lets the first go on. */
static _Atomic int cr_parked, cr_go;

static int64_t cr_park(void) {
    int64_t r = cr_run(1);
    atomic_store(&cr_parked, 1);
    while (!atomic_load(&cr_go)) usleep(1000);
    return r;
}

static int64_t cr_wait_parked(void) {
    while (!atomic_load(&cr_parked)) usleep(1000);
    return 1;
}

static int64_t cr_release(void) {
    atomic_store(&cr_go, 1);
    return 0;
}

static int64_t cr_noop(int64_t x) { return x + 1; }

/* A callback C calls, which calls C in turn. */
typedef int64_t (*cr_cb_t)(int64_t);
static int64_t cr_nest(cr_cb_t cb) { return cb(5) + 1; }

/* Handlers that run and return before C returns, ten times, on the thread's
 * own stack or on an alternate stack. */
static volatile int64_t cr_count;
static void cr_counted(int sig) {
    (void)sig;
    cr_count += 1;
}

static int64_t cr_plain(int32_t alt) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = cr_counted;
    sigemptyset(&sa.sa_mask);
    if (alt) {
        size_t size = (size_t)256 << 10;
        void *st = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
        if (st == MAP_FAILED) return -1;
        stack_t ss = {.ss_sp = st, .ss_size = size, .ss_flags = 0};
        if (sigaltstack(&ss, NULL) != 0) return -1;
        sa.sa_flags = SA_ONSTACK;
    }
    if (sigaction(SIGUSR2, &sa, NULL) != 0) return -1;
    for (int i = 0; i < 10; i += 1) raise(SIGUSR2);
    return cr_count;
}
