/* Defect d-lane-r29measure-3 (lane fib65): a function C calls back low on a
 * fibre carved from a frame of C's own, then jumps out of by its C call. Two
 * shapes. Under a callback: two tasks on 64 KiB fibres carved from an array
 * in `fm_host`'s frame above the function `fm_host` calls back, started by
 * this header's own assembly and switched by `_setjmp`/`_longjmp`, each
 * stepped once and parked in C; then task 0's C burns its fibre down to
 * `FB_ABOVE` bytes above the array's lowest byte, saves a point and calls
 * its function back, whose C call (`fm_jump`) jumps back to that point. And
 * with no callback below: `nd_run`, called by `main`, carves one fibre from
 * its own frame and does the same there, its own frame below the fibre
 * holding eight words it checks when the fibre switches back. Both leave
 * standing, below the fibre, the frames of the C call that switched to it.
 * No signal handler anywhere: a correct program, MUST RUN. `FB_ABOVE` is
 * 512 bytes, and 6 KiB under the sanitizer, whose own handler of a jump, the
 * C library's `longjmp` included, takes up to about 3 KiB below it (measured
 * on Darwin arm64: 488 bytes for the C alone, 3,168 for this runtime's
 * `-O0`). And 6 KiB under MemorySanitizer (task 3171's leg), whose
 * instrumented frames at `-O0` take more than 2 KiB below it: in Linux arm64,
 * clang 22.1.8, 2026-12-11, both shapes ran right at 6 and 3 KiB, the second
 * answered -1007 at 2 KiB, and at 1 KiB the first ended by a SEGV in
 * `fm_step`. AArch64 and x86-64 System V. */
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define FB_SANITIZED 1
const char *__asan_default_options(void);
const char *__asan_default_options(void) { return "detect_stack_use_after_return=1"; }
#endif
#if __has_feature(memory_sanitizer)
#define FB_MEMORY 1
#endif
#endif
#if defined(FB_SANITIZED) || defined(FB_MEMORY)
#define FB_ABOVE ((uintptr_t)6144)
#else
#define FB_ABOVE ((uintptr_t)512)
#endif
#if defined(_WIN32)
#error "this fibre's start is System V's; Windows keeps other registers across a call"
#endif
#if !defined(__aarch64__) && !defined(__x86_64__)
#error "AArch64 and x86-64 only"
#endif
#include <alloca.h>
#include <setjmp.h>
#include <stddef.h>
#include <stdint.h>
typedef int64_t (*fm_cb_t)(int64_t);
#define FM_N 2
#define FM_STACK (64u << 10)
static jmp_buf fm_main, fm_task[FM_N], fm_low;
static int fm_started[FM_N], fm_burn[FM_N];
static fm_cb_t fm_fn[FM_N];
static int64_t fm_in[FM_N], fm_out[FM_N];
static int fm_now;
static char *fm_carved;
#if defined(FB_SANITIZED)
void __asan_handle_no_return(void);
#define FM_UNPOISON() __asan_handle_no_return()
#else
#define FM_UNPOISON() ((void)0)
#endif
/* sp and x29 set, no return address, a branch to the entry: what makecontext and setcontext do between them. */
#if defined(__aarch64__)
__attribute__((naked, noinline)) static void fm_boot(uintptr_t top, void (*entry)(void), uintptr_t fp) {
    __asm__ volatile("mov sp, x0\n\t"
                     "mov x29, x2\n\t"
                     "mov x30, xzr\n\t"
                     "br x1\n\t");
}
#else
/* x86-64: rsp at the top, a zero return address pushed below it, rbp the
 * frame pointer, a jump to the entry. */
__attribute__((naked, noinline)) static void fm_boot(uintptr_t top, void (*entry)(void), uintptr_t fp) {
    __asm__ volatile("mov %rdi, %rsp\n\t"
                     "mov %rdx, %rbp\n\t"
                     "pushq $0\n\t"
                     "jmp *%rsi\n\t");
}
#endif
/* Function `f` called low on a fibre whose lowest byte is `bottom`: C's
 * stack burnt down to `FB_ABOVE` bytes above it, a point saved, then the
 * call, which `f`'s own C call leaves by a jump back here (`fm_jump`); -1
 * where it did. */
__attribute__((noinline)) static int64_t fm_call_low(fm_cb_t f, int64_t n, char *bottom) {
    uintptr_t sp = (uintptr_t)__builtin_frame_address(0);
    uintptr_t want = (uintptr_t)bottom + FB_ABOVE;
    size_t burn = sp > want + 256 ? sp - want - 256 : 0;
    volatile char *p = alloca(burn + 16);
    p[0] = 0;
    int64_t r;
    if (!setjmp(fm_low)) r = f(n);
    else r = -1;
    p[0] = 1;
    return r + p[0] - 1;
}
/* The jump out of the function called low: back to the point saved before the call. */
static inline void fm_jump(void) { longjmp(fm_low, 1); }
/* A task: its function called back once a step, burnt low where the step
 * asks, the task parked in C between steps. */
static void fm_task_entry(void) {
    int k = fm_now;
    for (;;) {
        if (fm_burn[k]) fm_out[k] = fm_call_low(fm_fn[k], fm_in[k], fm_carved + k * FM_STACK);
        else fm_out[k] = fm_fn[k](fm_in[k]);
        if (!_setjmp(fm_task[k])) _longjmp(fm_main, 1);
    }
}
/* One step of task `k`, which calls `f` back with `n`, low on its fibre
 * where `burn` is not 0: started the first time, switched back into after. */
static inline int64_t fm_step(int64_t k, fm_cb_t f, int64_t n, int64_t burn) {
    fm_in[k] = n;
    fm_fn[k] = f;
    fm_burn[k] = burn != 0;
    fm_now = (int)k;
    if (!_setjmp(fm_main)) {
        if (fm_started[k]) _longjmp(fm_task[k], 1);
        fm_started[k] = 1;
        uintptr_t top = (uintptr_t)(fm_carved + (k + 1) * FM_STACK) & ~(uintptr_t)15;
        FM_UNPOISON();
        fm_boot(top, fm_task_entry, top);
    }
    return fm_out[k];
}
static inline int64_t fm_host(fm_cb_t body, int64_t n) {
    char stacks[(FM_N + 1) * FM_STACK];
    for (int k = 0; k < FM_N; k += 1) {
        fm_started[k] = 0;
        fm_out[k] = 0;
    }
    fm_carved = stacks;
    int64_t r = body(n);
    fm_carved = NULL;
    __asm__ volatile("" ::"r"(stacks) : "memory");
    return r;
}
/* With no callback below: one fibre carved from `nd_run`'s frame, its
 * function called low there and jumped out of; the eight words of
 * `nd_switch`'s frame, below the fibre, checked once the fibre switches
 * back: -1 where they stood unwritten, -1000 less the words written
 * otherwise. */
static jmp_buf nd_main;
static fm_cb_t nd_fn;
static int64_t nd_out;
static char *nd_carved;
static void nd_entry(void) {
    nd_out = fm_call_low(nd_fn, 11, nd_carved);
    _longjmp(nd_main, 1);
}
__attribute__((noinline)) static int64_t nd_switch(void) {
    volatile uint64_t guard[8];
    for (int i = 0; i < 8; i += 1) guard[i] = 0x5a5a5a5a00000000ull + (uint64_t)i;
    if (!_setjmp(nd_main)) {
        uintptr_t top = (uintptr_t)(nd_carved + FM_STACK) & ~(uintptr_t)15;
        FM_UNPOISON();
        fm_boot(top, nd_entry, top);
    }
    int bad = 0;
    for (int i = 0; i < 8; i += 1) bad += guard[i] != 0x5a5a5a5a00000000ull + (uint64_t)i;
    return bad != 0 ? -1000 - bad : nd_out;
}
static inline int64_t nd_run(fm_cb_t f) {
    char stack[FM_STACK + 64];
    nd_fn = f;
    nd_carved = stack;
    int64_t r = nd_switch();
    nd_carved = NULL;
    __asm__ volatile("" ::"r"(stack) : "memory");
    return r;
}
