/* Defect 2918 (lane sig4, after lane sig-family-3's `mx_3`; `back` 2 panel
 * 264's compiler-engineer's `c2918`): the runner starts a coroutine, which
 * saves a point and yields, then raises SIGUSR1; the handler runs on an
 * alternate stack, saves a point of its own by `sigsetjmp` inside its frames,
 * and leaves them by `siglongjmp`: into the coroutine (`back` 0, on a heap
 * stack; `back` 2, on a stack carved from `al_run`'s own frame, above the call
 * the signal interrupts, defect 2705's geometry), which calls the program's
 * function and jumps back into the handler, which returns: there the function
 * is called while the handler is still to run again, and MUST BE REFUSED; or
 * back to the runner's save made before it raised (`back` 1), the call the
 * signal interrupted, where the handler ends and the function MUST RUN. */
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

typedef int64_t (*al_cb_t)(int64_t);
static al_cb_t al_f;
static int al_back;
static volatile int64_t al_got = -7;
static sigjmp_buf al_runner, al_cobuf, al_inside;
static ucontext_t al_main, al_co;
static void *al_kept[2];

static void al_handler(int sig) {
    (void)sig;
    if (sigsetjmp(al_inside, 0) != 0) return;
    if (al_back) siglongjmp(al_runner, 1);
    siglongjmp(al_cobuf, 1);
}

static void al_body(void) {
    if (sigsetjmp(al_cobuf, 0) == 0) swapcontext(&al_co, &al_main);
    al_got = al_f(7);
    siglongjmp(al_inside, 1);
}

__attribute__((noinline)) static int64_t al_run(int32_t back, al_cb_t cb) {
    _Alignas(16) char carved[(size_t)1 << 16];
    al_f = cb;
    al_back = back == 1;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = al_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_ONSTACK;
    size_t size = (size_t)256 << 10;
    void *alt = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (alt == MAP_FAILED) return -1;
    stack_t ss = {.ss_sp = alt, .ss_size = size, .ss_flags = 0};
    if (sigaltstack(&ss, NULL) != 0 || sigaction(SIGUSR1, &sa, NULL) != 0) return -1;
    if (back == 1) {
        if (sigsetjmp(al_runner, 0) == 0) {
            raise(SIGUSR1);
            return -3;
        }
        return al_f(5);
    }
    void *stack = back == 2 ? (void *)carved : malloc(size);
    if (back == 2) size = sizeof carved;
    al_kept[0] = stack;
    if (stack == NULL || getcontext(&al_co) != 0) return -1;
    al_co.uc_stack.ss_sp = stack;
    al_co.uc_stack.ss_size = size;
    al_co.uc_link = &al_main;
    makecontext(&al_co, al_body, 0);
    swapcontext(&al_main, &al_co);
    raise(SIGUSR1);
    __asm__ volatile("" ::"r"(carved) : "memory");
    return al_got;
}
