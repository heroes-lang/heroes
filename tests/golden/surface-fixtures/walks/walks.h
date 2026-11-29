/* The `special` suite's walks (`tests/harness/special_walks.hero`): a list of
 * route (b'')'s records made to meet itself by the runtime's tests' hook
 * (`hero_cb_test_cycle`, built only where `HERO_CB_TEST_HOOKS` is defined),
 * then a signal whose handler jumps out of the callbacks, so the jump's hook
 * walks that list. The bound stops the program in the walk's words; without
 * it the walk spun for ever with every signal held. */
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
#include <ucontext.h>

int64_t hero_cb_test_cycle(int64_t which);

typedef int64_t (*walks_cb_t)(int64_t);
static sigjmp_buf walks_env;

static void walks_leave(int sig) {
    (void)sig;
    siglongjmp(walks_env, 1);
}

/* The list `which` made to meet itself, then the signal whose handler jumps. */
static inline int64_t walks_cycle_and_jump(int64_t which) {
    int64_t made = hero_cb_test_cycle(which);
    raise(SIGUSR1);
    return made;
}

/* A callback nested under a door: C called from one callback calls another. */
static inline int64_t walks_nest(walks_cb_t cb, int64_t n) { return cb(n) + 1; }

/* `cb` called from C, a save point above it that the handler jumps to. */
static inline int64_t walks_run(walks_cb_t cb) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = walks_leave;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -1;
    if (sigsetjmp(walks_env, 1) != 0) return 0;
    return cb(1);
}

/* A callback C calls on a coroutine's stack of 256 KiB, which returns, so the
 * stack it ran on is a spare the next callback, entered on the thread's own
 * stack, is too large for. */
static ucontext_t walks_main_ctx, walks_co_ctx;
static walks_cb_t walks_co_cb;
static int64_t walks_co_result;
static void walks_co_body(void) { walks_co_result = walks_co_cb(1); }
static inline int64_t walks_on_coroutine(walks_cb_t cb) {
    static char *stack;
    size_t size = (size_t)1 << 18;
    if (stack == NULL) stack = malloc(size);
    if (stack == NULL) return -1;
    walks_co_cb = cb;
    if (getcontext(&walks_co_ctx) != 0) return -2;
    walks_co_ctx.uc_stack.ss_sp = stack;
    walks_co_ctx.uc_stack.ss_size = size;
    walks_co_ctx.uc_link = &walks_main_ctx;
    makecontext(&walks_co_ctx, walks_co_body, 0);
    if (swapcontext(&walks_main_ctx, &walks_co_ctx) != 0) return -3;
    return walks_co_result;
}
