/* Defect d-lane-stalerange-2 (lane stalerange): a block a helper carved from `main`'s own stack and handed
 * `makecontext`, the coroutine entered and switched back from, then abandoned, the helper returning (`ch_carve`).
 * Then on `main` a save point `above` bytes over the block's lowest byte, SIGUSR1 raised there, its handler, on
 * `main`'s own stack below, jumping back by `siglongjmp`, and after the jump `cb(n)` called (`ch_jump`). */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <alloca.h>
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <ucontext.h>

typedef int64_t (*ch_cb_t)(int64_t);
#define CH_SIZE ((size_t)256 << 10)
static ucontext_t ch_home, ch_made;
static uintptr_t ch_lo;
static volatile int ch_ran;
static sigjmp_buf ch_env;

static void ch_entry(void) {
    ch_ran = 1;
    swapcontext(&ch_made, &ch_home);
}

__attribute__((noinline, unused)) static int64_t ch_carve_in_kept(void) {
    unsigned char *block = alloca(CH_SIZE);
    memset(block, 0, 64);
    ch_lo = (uintptr_t)block;
    ch_ran = 0;
    if (getcontext(&ch_made) != 0) return -1;
    ch_made.uc_stack.ss_sp = block;
    ch_made.uc_stack.ss_size = CH_SIZE;
    ch_made.uc_link = &ch_home;
    makecontext(&ch_made, ch_entry, 0);
    if (swapcontext(&ch_home, &ch_made) != 0) return -2;
    return ch_ran;
}
int64_t nf3012_carve(int64_t kind);
uintptr_t nf3012_lo(void);
/* Task 3012, item 1: the carving helper and the coroutine body built apart with no frame record
 * (`nf3012.c`, `-fomit-frame-pointer`); the case's own helper kept above, unused. */
__attribute__((noinline)) static int64_t ch_carve_in(void) {
    int64_t r = nf3012_carve(2);
    ch_lo = nf3012_lo();
    return r;
}
static inline int64_t ch_carve(void) { return ch_carve_in(); }

static void ch_leave(int sig) {
    (void)sig;
    siglongjmp(ch_env, 1);
}

__attribute__((noinline)) static int64_t ch_jump_in(ch_cb_t cb, int64_t n, int64_t above) {
    uintptr_t here = (uintptr_t)__builtin_frame_address(0), want = ch_lo + (uintptr_t)above;
    if (ch_lo == 0 || here <= want + 1024) return -100;
    volatile unsigned char *pad = alloca(here - want);
    pad[0] = 1;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = ch_leave;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -2;
    if (sigsetjmp(ch_env, 1) == 0) {
        raise(SIGUSR1);
        return -3;
    }
    return cb(n) + pad[0] - 1;
}
static inline int64_t ch_jump(ch_cb_t cb, int64_t n, int64_t above) { return ch_jump_in(cb, n, above); }
