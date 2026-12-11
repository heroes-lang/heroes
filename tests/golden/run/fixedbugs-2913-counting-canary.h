/* Defect 2913, panel 263's R13 item 11: the counting canary. A `makecontext` coroutine runs the program's callback on
 * a stack of `kind`'s: 4, 256 KiB C took from `malloc`; 6, the same in a function-static array (shape A). The 256 KiB
 * below the stack are filled with 0xA5 and counted wherever the run ends: where it returns (`canary_below`), and at
 * the runtime's stop, which opens with the fault its stack guard takes. `canary_run` first installs a handler of the
 * canary's own for SIGSEGV and SIGBUS through `sigaction` (`canary_watch`), once and after the runtime's guard and the
 * sanitizer installed theirs, so it runs first, on the alternate stack: it counts, then hands the fault to the
 * handler that stood before it, which tells the end as it would with no canary. A told end that wrote below the
 * stack is no told end: the canary exits 99 saying how many bytes, before the runtime's line is written, and the case
 * goes red, its expectation asking that line.
 * Until 2026-12-08 the header defined the C library's `raise` and `abort` and counted there, after the runtime's
 * line, so a count above 0 ended at 99 beside the very line the case asks, which the harness reads as the abort it
 * asks (`expectation.unmet`: the words, and a status other than 0); and a door defining a name the C library defines
 * is refused since defect 3178 (panel 268's R3, `ffi_defined_twice`), which refused all six cases. A stop that opens
 * with no fault, the room's (`parts/frame.c`) or a refusal before the callback runs (`parts/cbstack.c`), is not
 * counted: the runtime puts SIGABRT back to its default before its `abort` (`parts/panic.c`, THE STOP IS FINAL), so
 * no handler of a program's hears it.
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
/* Under MemorySanitizer (task 3171's leg, `tests/harness/msan.hero`) the count and the reach read the bytes the frames
 * that ran on the block left, which the sanitizer holds as never written, as it holds every local a frame declares;
 * reading them is what the two exist for, so they read unchecked. */
#if __has_feature(memory_sanitizer)
#define CANARY_UNCHECKED __attribute__((no_sanitize("memory")))
#define CANARY_MSAN 1
#endif
#endif
#if !defined(CANARY_UNCHECKED)
#define CANARY_UNCHECKED
#endif

typedef int64_t (*canary_cb)(int64_t);
#define CANARY_SIZE ((size_t)256 << 10)
static ucontext_t canary_home, canary_co;
static canary_cb canary_fn;
static int64_t canary_arg, canary_out;
static unsigned char *canary_block;
static unsigned char canary_static[(size_t)512 << 10];
static size_t canary_leave;

CANARY_UNCHECKED static size_t canary_count(void) {
    size_t written = 0;
    if (canary_block == NULL) return 0;
    for (size_t i = 0; i < CANARY_SIZE; i++) written += canary_block[i] != 0xA5;
    return written;
}

/* The count at the fault, the block kept for a run that goes on past a fault the handler before ours mends. Every
 * call here is on the async-signal-safe list but the count's loop, which reads memory and writes none, and the line's
 * digits, written by hand for that reason. */
static void canary_judge(void) {
    size_t written = canary_count();
    if (written == 0) return;
    char line[96] = "canary: ";
    size_t at = 8;
    char digits[24];
    int n = 0;
    do {
        digits[n++] = (char)('0' + written % 10);
        written /= 10;
    } while (written > 0);
    while (n > 0) line[at++] = digits[--n];
    const char *tail = " bytes below the stack were written before the stop\n";
    for (size_t i = 0; tail[i] != '\0' && at < sizeof line; i++) line[at++] = tail[i];
    (void)!write(2, line, at);
    _exit(99);
}

/* The handlers that stood before the canary's, the runtime's stack guard's or the sanitizer's, each called with what
 * the kernel gave ours. */
static struct sigaction canary_prior_segv, canary_prior_bus;
static int canary_watching;

static void canary_on_fault(int sig, siginfo_t *info, void *context) {
    canary_judge();
    struct sigaction *prior = sig == SIGBUS ? &canary_prior_bus : &canary_prior_segv;
    if ((prior->sa_flags & SA_SIGINFO) != 0 && prior->sa_sigaction != NULL) {
        prior->sa_sigaction(sig, info, context);
        return;
    }
    if (prior->sa_handler != SIG_DFL && prior->sa_handler != SIG_IGN && prior->sa_handler != NULL) {
        prior->sa_handler(sig);
        return;
    }
    /* Nobody before ours: the default put back, and the access, run again, dies of it as with no canary. */
    struct sigaction dfl;
    memset(&dfl, 0, sizeof dfl);
    dfl.sa_handler = SIG_DFL;
    sigemptyset(&dfl.sa_mask);
    sigaction(sig, &dfl, NULL);
}

/* Once per process, after the runtime's guard and the sanitizer installed theirs, so ours runs first: on the
 * alternate stack, since the stack that ran out is no stack to judge on. */
static int canary_watch(void) {
    if (canary_watching) return 0;
    struct sigaction ours;
    memset(&ours, 0, sizeof ours);
    ours.sa_sigaction = canary_on_fault;
    ours.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigemptyset(&ours.sa_mask);
    if (sigaction(SIGSEGV, &ours, &canary_prior_segv) != 0) return -1;
    if (sigaction(SIGBUS, &ours, &canary_prior_bus) != 0) return -1;
    canary_watching = 1;
    return 0;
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

/* `cb(n)` on a coroutine of `kind`'s stack, first using it down to `leave` bytes above its lowest (0: not at all);
 * the canary watching the faults first (-4 where it could not, an answer no case expects). */
static inline int64_t canary_run(int64_t kind, canary_cb cb, int64_t n, int64_t leave) {
    if (canary_watch() != 0) return -4;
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
CANARY_UNCHECKED static size_t canary_reach(void) {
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
 * takes a frame a level. Unchecked under MemorySanitizer, whose instrumentation at `-O0` grows the level past what
 * shape D allows: its 2,600 levels end between the stack's end and the canary's only at 101 to 201 bytes a level.
 * By `-fstack-usage`, clang 22.1.8: 112 bytes in Linux arm64 at both levels and under AddressSanitizer, 104 on
 * x86-64; checked under MemorySanitizer 288 and 144 at `-O0` and `-O2` in arm64, 216 and 136 on x86-64, and the
 * arm64 `-O0` run ended at 99, 145,685 bytes below written (2,600 times 288 is past the block's 512 KiB; task 3171's
 * leg, 2026-12-11); unchecked 144 and 128 in arm64, 120 and 120 on x86-64. */
CANARY_UNCHECKED __attribute__((noinline, optnone)) static int64_t canary_c_rec(int64_t n) {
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
/* Under MemorySanitizer the base cannot run at all, its runtime stopping in the sanitizer's start before `main`
 * (task 3171's `HERO_DL_EARLY`, `runtime/parts/siglookup.c`), so these are today's: the deepest alternation and the
 * smallest room the runtime at 98107a71c ran right with nothing written below, in Linux arm64 (Debian clang 22.1.8,
 * the leg's own route, `tests/harness/msan.hero`, 2026-12-11), the room the larger of the two runs' (one callback
 * alone, 384 at `-O0` and 1 at `-O2`; one calling C, 816 and 96). One past the deepest, `-O0` stops in the words
 * *C called back ... below the lowest byte of the stack C was running on*, `-O2` in *stack exhausted*. Linux x86-64
 * unmeasured: the CI's leg is the first to run them there. */
#if defined(CANARY_MSAN) && defined(__OPTIMIZE__)
#define CANARY_DEEP 2694
#define CANARY_ROOM 96
#elif defined(CANARY_MSAN)
#define CANARY_DEEP 605
#define CANARY_ROOM 816
#elif defined(CANARY_SANITIZED) && defined(__OPTIMIZE__)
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

/* The recursion's depth within the coroutine's stack, and what its `deep` answers there
 * (`run/fixedbugs-2913-a-callback-recursing-within-a-coroutines-malloc-stack-returns-right-with-nothing-written-below`):
 * 300 levels at every build, answering 509971, but one. Under MemorySanitizer at `-O0` a level of `deep` takes 896
 * bytes (`-fstack-usage`) and the 256 KiB held 290 levels, the 291st stopping in *stack exhausted* (Linux arm64, the
 * leg's own route, 2026-12-11), so the depth there is 256, answering 524153: 34 levels, 30,464 bytes, below the
 * deepest, for an entry whose frames grow and for Linux x86-64, unmeasured. Under the sanitizer at `-O2` it ran 5,000
 * levels and more, and keeps 300. */
#if defined(CANARY_MSAN) && !defined(__OPTIMIZE__)
#define CANARY_REC_N 256
#define CANARY_REC_ANSWER 524153
#else
#define CANARY_REC_N 300
#define CANARY_REC_ANSWER 509971
#endif
static inline int64_t canary_rec_n(void) { return CANARY_REC_N; }
static inline int64_t canary_rec_answer(void) { return CANARY_REC_ANSWER; }
