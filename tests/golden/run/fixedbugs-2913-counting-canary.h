/* Defect 2913, panel 263's R13 item 11: the counting canary. A `makecontext` coroutine runs the program's callback on
 * a stack of `kind`'s: 4, 256 KiB C took from `malloc`; 6, the same in a function-static array (shape A). The 256 KiB
 * below the stack are filled with 0xA5 and counted wherever the run ends: where it returns (`canary_below`), and at
 * the runtime's stop, whose last act is `raise` and the sanitizer's `abort`, both of which this header defines, so a
 * told end that wrote below the stack is no told end: it exits 99 saying how many bytes, and the case goes red.
 * `canary_again` is C between two levels of the program's, 64 bytes of locals of its own (the critic's alternation);
 * `canary_c_deep` is C's own recursion, the same locals a level (shape D), and `canary_c_alone` runs it on a fresh
 * block with C calling it directly, its outermost frame where the callback's stood, and says how far below the stack
 * it wrote (`canary_reach`), for the comparison: a count of bytes would move with an address that reads 0xA5. `canary_deep` and `canary_room` are the deepest alternation
 * and the smallest room the base (`main` at 2106bfa45) ran right with nothing written below, at this build on this
 * platform (lane bpp-land's `depth.sh` and `leave.sh`, `.claude/worktrees/lane-bpp-land-scratch/out/`). */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <alloca.h>
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define CANARY_SANITIZED 1
#endif
#endif

typedef int64_t (*canary_cb)(int64_t);
#define CANARY_SIZE ((size_t)256 << 10)
static ucontext_t canary_home, canary_co;
static canary_cb canary_fn;
static int64_t canary_arg, canary_out;
static unsigned char *canary_block;
static unsigned char canary_static[(size_t)512 << 10];
static size_t canary_leave;

static size_t canary_count(void) {
    size_t written = 0;
    if (canary_block == NULL) return 0;
    for (size_t i = 0; i < CANARY_SIZE; i++) written += canary_block[i] != 0xA5;
    return written;
}

static void canary_judge(void) {
    size_t written = canary_count();
    canary_block = NULL;
    if (written == 0) return;
    char line[120];
    int k = snprintf(line, sizeof line, "canary: %zu bytes below the stack were written before the stop\n", written);
    if (k > 0) (void)!write(2, line, (size_t)k);
    _exit(99);
}

int raise(int sig) {
    canary_judge();
    signal(sig, SIG_DFL);
    return pthread_kill(pthread_self(), sig);
}

_Noreturn void abort(void) {
    canary_judge();
    signal(SIGABRT, SIG_DFL);
    pthread_kill(pthread_self(), SIGABRT);
    _exit(134);
}

static void canary_entry(void) {
    if (canary_leave != 0) {
        uintptr_t here = (uintptr_t)__builtin_frame_address(0);
        uintptr_t lo = (uintptr_t)canary_block + CANARY_SIZE;
        size_t burn = here - lo > canary_leave + 64 ? here - lo - canary_leave - 64 : 0;
        volatile char *p = alloca(burn);
        p[0] = 0;
        canary_out = canary_fn(canary_arg);
        p[0] = 1;
        return;
    }
    canary_out = canary_fn(canary_arg);
}

/* `cb(n)` on a coroutine of `kind`'s stack, first using it down to `leave` bytes above its lowest (0: not at all). */
static inline int64_t canary_run(int64_t kind, canary_cb cb, int64_t n, int64_t leave) {
    canary_block = kind == 6 ? canary_static : malloc(2 * CANARY_SIZE);
    if (canary_block == NULL) return -1;
    memset(canary_block, 0xA5, CANARY_SIZE);
    canary_fn = cb;
    canary_arg = n;
    canary_leave = (size_t)leave;
    if (getcontext(&canary_co) != 0) return -2;
    canary_co.uc_stack.ss_sp = canary_block + CANARY_SIZE;
    canary_co.uc_stack.ss_size = CANARY_SIZE;
    canary_co.uc_link = &canary_home;
    makecontext(&canary_co, canary_entry, 0);
    if (swapcontext(&canary_home, &canary_co) != 0) return -3;
    return canary_out;
}

/* How far below the stack the last run wrote, in 16-byte steps: the lowest changed byte's distance below it,
 * rounded up, so a written byte that happens to read 0xA5 moves it by nothing. */
static size_t canary_reach(void) {
    if (canary_block == NULL) return 0;
    for (size_t i = 0; i < CANARY_SIZE; i++) {
        if (canary_block[i] != 0xA5) return (CANARY_SIZE - i + 15) & ~(size_t)15;
    }
    return 0;
}

/* The bytes below the stack the last run wrote, read once it returned. */
static inline int64_t canary_below(void) {
    int64_t written = (int64_t)canary_count();
    canary_block = NULL;
    return written;
}

__attribute__((noinline)) static int64_t canary_again_(int64_t n) {
    volatile char pad[64];
    pad[0] = 1;
    return canary_fn(n - 1) + pad[0] - 1;
}
static inline int64_t canary_again(int64_t n) { return canary_again_(n); }

/* Compiled as written at every level (`optnone`), so no optimiser turns the recursion into a loop and every build
 * takes a frame a level. */
__attribute__((noinline, optnone)) static int64_t canary_c_rec(int64_t n) {
    volatile char pad[64];
    pad[0] = (char)n;
    if (n == 0) return 0;
    int64_t r = canary_c_rec(n - 1);
    return r + 1 + (pad[0] - (char)n);
}

/* C's own recursion, its outermost frame's distance from the stack's top kept, so C alone can be started there. */
static uintptr_t canary_c_from;
__attribute__((noinline)) static int64_t canary_c_deep(int64_t n) {
    canary_c_from = (uintptr_t)canary_block + 2 * CANARY_SIZE - (uintptr_t)__builtin_frame_address(0);
    return canary_c_rec(n);
}

static int64_t canary_alone_n;
static uintptr_t canary_alone_burn;
__attribute__((no_sanitize("address"))) static void canary_alone_entry(void) {
    volatile char *p = alloca(canary_alone_burn + 16);
    p[0] = 0;
    canary_out = canary_c_deep(canary_alone_n);
    p[0] = 1;
}

/* C's own recursion of `n`, C calling it directly on a fresh block, its outermost frame where the last run's stood
 * (a first run measures where it lands with nothing burned): how far below it writes, for shape D. */
static inline int64_t canary_c_alone(int64_t n) {
    uintptr_t want = canary_c_from;
    canary_alone_n = n;
    canary_alone_burn = 0;
    unsigned char *block = malloc(2 * CANARY_SIZE);
    for (int pass = 0; pass < 2; pass++) {
        canary_block = block;
        memset(canary_block, 0xA5, CANARY_SIZE);
        if (getcontext(&canary_co) != 0) return -2;
        canary_co.uc_stack.ss_sp = canary_block + CANARY_SIZE;
        canary_co.uc_stack.ss_size = CANARY_SIZE;
        canary_co.uc_link = &canary_home;
        makecontext(&canary_co, canary_alone_entry, 0);
        if (swapcontext(&canary_home, &canary_co) != 0) return -3;
        if (pass == 0) canary_alone_burn = want > canary_c_from ? want - canary_c_from : 0;
    }
    int64_t reach = (int64_t)canary_reach();
    canary_block = NULL;
    free(block);
    return canary_c_from == want ? reach : -1;
}

/* How far below the stack the last run wrote, read once it returned (`canary_reach`). */
static inline int64_t canary_below_reach(void) {
    int64_t reach = (int64_t)canary_reach();
    canary_block = NULL;
    return reach;
}

#if defined(__APPLE__)
#if defined(CANARY_SANITIZED) && defined(__OPTIMIZE__)
#define CANARY_DEEP 2044
#define CANARY_ROOM 503
#elif defined(CANARY_SANITIZED)
#define CANARY_DEEP 677
#define CANARY_ROOM 1815
#elif defined(__OPTIMIZE__)
#define CANARY_DEEP 3274
#define CANARY_ROOM 183
#else
#define CANARY_DEEP 778
#define CANARY_ROOM 519
#endif
#else
#if defined(CANARY_SANITIZED) && defined(__OPTIMIZE__)
#define CANARY_DEEP 2337
#define CANARY_ROOM 1175
#elif defined(CANARY_SANITIZED)
#define CANARY_DEEP 707
#define CANARY_ROOM 2183
#elif defined(__OPTIMIZE__)
#define CANARY_DEEP 3275
#define CANARY_ROOM 1047
#else
#define CANARY_DEEP 817
#define CANARY_ROOM 1255
#endif
#endif
/* Shape D's depth: past the stack at every build, within the canary's 256 KiB below it. */
#define CANARY_D_N 2600
static inline int64_t canary_d_n(void) { return CANARY_D_N; }
static inline int64_t canary_deep(void) { return CANARY_DEEP; }
static inline int64_t canary_room(void) { return CANARY_ROOM; }
