/* Defect 3214: panel 255's GR (`fixedbugs-2702-own-stack-coroutines-resumed-
 * handlers-and-unseen-saves.h`) with its runner's move below the handler's
 * frames made by a frame that writes every byte it passes, where GR's alloca
 * writes only its bottom. A handler on the thread's own stack swaps to a
 * context the runner took before the signal; the runner zeroes the 64 KiB
 * below itself, the handler's frames inside them, makes a jump at the bottom,
 * then resumes the handler's swap by `setcontext`; the handler, running again
 * inside its signal, calls the program (`zr_run(1, ...)`, MUST BE REFUSED) or
 * leaves by `siglongjmp` without calling it (`zr_run(0, ...)`, MUST RUN).
 *
 * C alone runs both: glibc's `swapcontext` leaves nothing on the stack, and
 * the handler reads nothing of its own frame once resumed, so C alone called
 * the callback at `-O0` and `-O2` in Linux arm64 and the emulated x86-64 image
 * (round 270). The runtime's `swapcontext` kept its frames under the handler's
 * and read them back, and ended in the stack guard's words; GR at `-O2` met
 * the same through the runner's own stack probes, a zero every 4 KiB of its
 * frame, at the CI's Linux x86-64 leg of round 269.
 *
 * NOT ON DARWIN: its C library's own `swapcontext` keeps its frame on the
 * stack, so a runner zeroing it killed C alone there (exit 139 at `-O0` and
 * `-O2`, this Mac, round 270), and the runner writes only its bottom, as GR's
 * does. Every function returns what the handler set, or a negative number
 * where C itself failed. */
#ifndef ZR_3214_H
#define ZR_3214_H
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

typedef int64_t (*zr_cb)(int64_t);
static zr_cb zr_f;
static volatile int64_t zr_got = -7;
static volatile int zr_call;
static volatile int zr_phase;
static ucontext_t *zr_h, *zr_pre;
static sigjmp_buf zr_out, zr_b;

__attribute__((noinline)) static int64_t zr_down(int n, int64_t v) {
    if (n == 0) return zr_f(v);
    int64_t r = zr_down(n - 1, v);
    __asm__ volatile("" ::: "memory");
    return r;
}

static void zr_handler(int sig) {
    (void)sig;
    swapcontext(zr_h, zr_pre);
    zr_got = zr_call ? zr_down(12, 70) : 71;
    siglongjmp(zr_out, 1);
}

/* The signal 16 KiB below the runner, so its next calls write nothing of
 * the handler's frames. */
__attribute__((noinline)) static void zr_raise_deep(void) {
    volatile char pad[16384];
    pad[0] = 1;
    __asm__ volatile("" ::"r"(pad) : "memory");
    raise(SIGUSR1);
    (void)pad[0];
}

/* The move 64 KiB below, every word of it zeroed on Linux. Uninstrumented, a
 * loop of volatile words and no `memset`, which AddressSanitizer checks:
 * the swap away left `zr_raise_deep`'s redzones poisoned in its shadow, and
 * it reads the zeroing as an overflow of them, C alone included (round 270,
 * both Linux architectures, `-O0` and `-O2`). */
__attribute__((noinline, no_sanitize("address"))) static void zr_deep(void) {
    volatile uint64_t *pad = __builtin_alloca(64u << 10);
#if defined(__APPLE__)
    pad[0] = 0;
#else
    for (size_t i = 0; i < ((size_t)64 << 10) / sizeof *pad; i += 1) pad[i] = 0;
#endif
    __asm__ volatile("" ::"r"(pad) : "memory");
    if (sigsetjmp(zr_b, 0) == 0) siglongjmp(zr_b, 1);
    __asm__ volatile("" ::"r"(pad) : "memory");
}

__attribute__((noinline)) static int64_t zr_run(int32_t call, zr_cb cb) {
    zr_f = cb;
    zr_call = call;
    zr_got = -7;
    zr_h = calloc(1, sizeof(ucontext_t));
    zr_pre = calloc(1, sizeof(ucontext_t));
    if (zr_h == NULL || zr_pre == NULL) return -1;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = zr_handler;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGUSR1, &sa, NULL) != 0) return -2;
    if (sigsetjmp(zr_out, 1) != 0) {
        free(zr_h);
        free(zr_pre);
        return zr_got;
    }
    zr_phase = 0;
    getcontext(zr_pre);
    if (zr_phase == 0) {
        zr_phase = 1;
        zr_raise_deep();
        return -3;
    }
    if (zr_phase == 1) {
        zr_phase = 2;
        zr_deep();
        setcontext(zr_h);
        return -4;
    }
    return -5;
}
#endif
