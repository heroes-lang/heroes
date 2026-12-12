/* Defect d-lane-stalerange-1 (lane stalerange): a block a helper carved from `main`'s own stack and handed
 * `makecontext` (`ca_carve(kind)`: kind 1 runs the coroutine to its end, kind 2 enters it and is switched back
 * to, the coroutine abandoned, kind 3 makes the context and never switches to it; `ca_twice` calls the carving
 * helper twice from one call site at one depth, the second time carving nothing and saving the buffer where the
 * block was), the helper then returning; then `main` saves a buffer by `sigsetjmp` with its stack pointer 64 KiB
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

static int ca_kind;
static void ca_entry(void) {
    ca_ran = 1;
    if (ca_kind == 2) swapcontext(&ca_made, &ca_home);
}

__attribute__((noinline, unused)) static int64_t ca_carve_in_kept(int64_t kind) {
    unsigned char *block = alloca(CA_SIZE);
    memset(block, 0, 64);
    ca_lo = (uintptr_t)block;
    ca_ran = 0;
    ca_kind = (int)kind;
    if (getcontext(&ca_made) != 0) return -1;
    ca_made.uc_stack.ss_sp = block;
    ca_made.uc_stack.ss_size = CA_SIZE;
    ca_made.uc_link = &ca_home;
    makecontext(&ca_made, ca_entry, 0);
    if (kind == 3) return 3;
    if (swapcontext(&ca_home, &ca_made) != 0) return -2;
    return ca_ran;
}
int64_t nf3012_carve(int64_t kind);
uintptr_t nf3012_lo(void);
/* Task 3012, item 1: the carving helper and the coroutine body built apart with no frame record
 * (`nf3012.c`, `-fomit-frame-pointer`); the case's own helper kept above, unused. */
__attribute__((noinline)) static int64_t ca_carve_in(int64_t kind) {
    int64_t r = nf3012_carve(kind);
    ca_lo = nf3012_lo();
    return r;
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

/* The carving helper called twice from one call site at one depth (defect d-lane-stalerange-2): the first call
 * carves and abandons the coroutine, the second carves nothing and does what `ca_run` does, the buffer saved where
 * the block was. */
__attribute__((noinline)) static int64_t ca_again_in(int carve, ca_cb_t cb) {
    if (carve) return ca_carve_in(2);
    return ca_run_in(cb);
}

__attribute__((noinline)) static int64_t ca_twice_in(ca_cb_t cb) {
    int64_t got = 0;
    for (int round = 0; round < 2; round++) got = ca_again_in(round == 0, cb);
    return got;
}
static inline int64_t ca_twice(ca_cb_t cb) { return ca_twice_in(cb); }
