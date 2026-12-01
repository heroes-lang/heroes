/* Defect d-lane-stalerange-1 (lane stalerange): a block a helper carved from `main`'s own stack and handed
 * `makecontext` (`ca_carve(kind)`: kind 1 runs the coroutine to its end, kind 3 makes the context and never
 * switches to it), the helper then returning; then `main` saves a buffer by `sigsetjmp` with its stack pointer 64 KiB
 * over the block's lowest byte, and a thread the program started raises SIGUSR1 on itself, its handler
 * `siglongjmp`ing to `main`'s buffer: two threads on one stack, which the runtime refuses. */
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

typedef int64_t (*ca_cb_t)(int64_t);
#define CA_SIZE ((size_t)256 << 10)
static ucontext_t ca_home, ca_made;
static uintptr_t ca_lo;
static volatile int ca_ran;
static sigjmp_buf ca_env;

static void ca_entry(void) { ca_ran = 1; }

__attribute__((noinline)) static int64_t ca_carve_in(int64_t kind) {
    unsigned char *block = alloca(CA_SIZE);
    memset(block, 0, 64);
    ca_lo = (uintptr_t)block;
    ca_ran = 0;
    if (getcontext(&ca_made) != 0) return -1;
    ca_made.uc_stack.ss_sp = block;
    ca_made.uc_stack.ss_size = CA_SIZE;
    ca_made.uc_link = &ca_home;
    makecontext(&ca_made, ca_entry, 0);
    if (kind == 3) return 3;
    if (swapcontext(&ca_home, &ca_made) != 0) return -2;
    return ca_ran;
}
static inline int64_t ca_carve(int64_t kind) { return ca_carve_in(kind); }

static void ca_leave(int sig) {
    (void)sig;
    siglongjmp(ca_env, 1);
}

/* The handler installed, the buffer saved 64 KiB over the block, then `cb(0)`; -1 where a jump came back here. */
__attribute__((noinline)) static int64_t ca_run_in(ca_cb_t cb) {
    uintptr_t here = (uintptr_t)__builtin_frame_address(0), want = ca_lo + ((uintptr_t)64 << 10);
    if (ca_lo == 0 || here <= want + 1024) return -100;
    volatile unsigned char *pad = alloca(here - want);
    pad[0] = 1;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = ca_leave;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -2;
    if (sigsetjmp(ca_env, 1) != 0) return -1;
    return cb(0) + pad[0] - 1;
}
static inline int64_t ca_run(ca_cb_t cb) { return ca_run_in(cb); }

static inline int64_t ca_raise(int64_t n) {
    raise(SIGUSR1);
    return n;
}
