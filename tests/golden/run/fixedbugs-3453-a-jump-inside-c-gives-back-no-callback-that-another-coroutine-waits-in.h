/* fixedbugs-3453-a-jump-inside-c-gives-back-no-callback-that-another-coroutine-waits-in.h: coroutines a library keeps
 * by copying their stacks, as greenlet does. Each runs on the free part of the thread's own stack, 256 KiB under the
 * function that switches, and is copied to the heap as it yields, so all of them use the same addresses in turn while
 * the scheduler goes on above. Each calls the program, which calls back into C, which yields there; meanwhile C
 * makes a plain `setjmp` and `longjmp` that leaves no callback. Switched by the assembly of the header it includes.
 * C that runs where a coroutine ran is not instrumented: it copies whole stacks, the sanitizer's marks among them. */
#include "fixedbugs-coroutines-switched-by-a-librarys-own-switch-on-stacks-carved-from-the-threads-own.h"
#include <setjmp.h>
#include <string.h>
#define HC_C __attribute__((noinline, no_sanitize("address"), unused)) static
#ifndef HC_N
#define HC_N 24
#endif
#define HC_BELOW ((uintptr_t)256 << 10)
static char *hc_top, *hc_kept[HC_N];
static void *hc_sp[HC_N], *hc_main;
static ow_cb_t hc_fn;
static int64_t hc_out[HC_N], hc_shape;
static int hc_now, hc_done[HC_N];
static jmp_buf hc_env;

HC_C void hc_copy(char *to, const char *from, size_t n) {
    for (size_t i = 0; i < n; i++) ((volatile char *)to)[i] = ((const volatile char *)from)[i];
}
/* The program called from 4 KiB deeper: every coroutine but the first where the first's own C jumps, so that what the
 * others hold lies below the landing. Where the scheduler jumps all are as deep, so the next callback's frames fall
 * on those of the one that waits, were it given its stack. The pad is told to the assembler, or `-O1` keeps one byte. */
HC_C int64_t hc_deeper(int64_t k) {
    char pad[4096];
    __asm__ volatile("" : : "r"(pad) : "memory");
    int64_t r = hc_fn(k);
    __asm__ volatile("" : : "r"(pad) : "memory");
    return r;
}
HC_C void hc_entry(int64_t k) {
    hc_out[k] = k == 0 || hc_shape == 1 ? hc_fn(k) : hc_deeper(k);
    hc_done[k] = 1;
    for (;;) ow_swap(&hc_sp[k], hc_main);
}
/* Coroutine k run until it yields, then copied out. */
HC_C void hc_turn(int64_t k) {
    hc_now = (int)k;
    ow_swap(&hc_main, hc_sp[k]);
    size_t used = (size_t)(hc_top - (char *)hc_sp[k]);
    free(hc_kept[k]);
    hc_kept[k] = (char *)malloc(used);
    hc_copy(hc_kept[k], (const char *)hc_sp[k], used);
}
HC_C void hc_start(int64_t k) {
    uint64_t *frame = (uint64_t *)(void *)(hc_top - OW_FRAME);
    for (int i = 0; i < OW_FRAME / 8; i++) frame[i] = 0;
    ow_prime(frame, k, hc_entry);
    hc_sp[k] = frame;
    hc_turn(k);
}
HC_C void hc_resume(int64_t k) {
    hc_copy((char *)hc_sp[k], hc_kept[k], (size_t)(hc_top - (char *)hc_sp[k]));
    hc_turn(k);
}
HC_C void hc_leap(void) { longjmp(hc_env, 1); }
HC_C int64_t hc_dive(int64_t n) {
    if (n == 0) hc_leap();
    int64_t v = hc_dive(n - 1);
    __asm__ volatile("" : "+r"(v));
    return v + 1;
}
/* A jump C makes and lands itself, `n` frames deep. */
HC_C void hc_within(int64_t n) {
    if (setjmp(hc_env) == 0) hc_dive(n);
}
/* What the program calls from its callback: C yields, jumps within its own frames where the shape asks, yields. */
HC_C int64_t hc_wait(int64_t k) {
    ow_swap(&hc_sp[hc_now], hc_main);
    if (k == 0 && hc_shape == 2) hc_within(0);
    if (k == 0 && hc_shape == 3) hc_within(5000);
    ow_swap(&hc_sp[hc_now], hc_main);
    return 100 + k;
}
HC_C void hc_touch(void) {
    volatile char room[2 << 20];
    for (size_t i = 0; i < sizeof room; i += 4096) room[i] = 1;
}
/* `n` coroutines that wait inside a callback; a jump, the scheduler's own (shape 1) or within the first one's C (2, 3);
 * one more coroutine, whose callback takes any stack given back; then each run to its end. How many answered wrong. */
HC_C int64_t hc_run(ow_cb_t f, int64_t shape, int64_t n) {
    hc_touch();
    hc_fn = f;
    hc_shape = shape;
    hc_top = (char *)(((uintptr_t)__builtin_frame_address(0) - HC_BELOW) & ~(uintptr_t)15);
    for (int64_t k = 0; k <= n; k++) hc_done[k] = 0;
    for (int64_t k = 0; k < n; k++) hc_start(k);
    if (shape == 1) hc_within(0);
    else hc_resume(0);
    hc_start(n);
    int64_t wrong = 0;
    for (int64_t k = n; k >= 0; k--) {
        while (!hc_done[k]) hc_resume(k);
        if (hc_out[k] != (100 + k) * 1000 + k) wrong++;
    }
    return wrong;
}
