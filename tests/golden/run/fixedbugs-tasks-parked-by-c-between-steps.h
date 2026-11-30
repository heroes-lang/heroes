/* Defect d-lane-ci14-triage-3 (lane twofibres): two tasks, fibres carved from
 * an array in `fm_host`'s frame above the function `fm_host` calls back, each
 * started by this header's own assembly with its frame pointer at its stack's
 * top (`fixedbugs-two-fibres-a-programs-own-assembly-...`'s start) and
 * switched by `_setjmp`/`_longjmp`. A task's C calls its function back once a
 * step and parks itself in C between steps, so every step after a task's
 * first switches back into C's own frames on its fibre, where no door of the
 * runtime's stands. A task's function may switch straight into another task
 * (`fm_pass`), from inside the C it calls, and is switched back into there by
 * its next step. Then, the fibres' frame gone, a loop of C calls a
 * function back whose C call jumps back to the loop's save point, `n` times,
 * on frames that reuse the fibres' stack. No signal handler anywhere: a
 * correct program, MUST RUN, under `--sanitize` too, with use-after-return
 * detection asked of Darwin's sanitizer, whose default is off. AArch64 and
 * x86-64 System V. */
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
const char *__asan_default_options(void);
const char *__asan_default_options(void) { return "detect_stack_use_after_return=1"; }
#endif
#endif
#define FM_X29(top) (top)
#if defined(_WIN32)
#error "this fibre's start is System V's; Windows keeps other registers across a call"
#endif
#if !defined(__aarch64__) && !defined(__x86_64__)
#error "AArch64 and x86-64 only"
#endif
#include <setjmp.h>
#include <stddef.h>
#include <stdint.h>
typedef int64_t (*fm_cb_t)(int64_t);
#define FM_N 2
#define FM_STACK (256u << 10)
static jmp_buf fm_main, fm_task[FM_N];
static int fm_started[FM_N];
static fm_cb_t fm_fn[FM_N];
static int64_t fm_in[FM_N], fm_out[FM_N];
static int fm_now;
static char *fm_carved;
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
void __asan_handle_no_return(void);
#define FM_UNPOISON() __asan_handle_no_return()
#endif
#endif
#if !defined(FM_UNPOISON)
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
/* A task: its function called back once a step, the task parked in C
 * between steps. */
static void fm_task_entry(void) {
    int k = fm_now;
    for (;;) {
        fm_out[k] = fm_fn[k](fm_in[k]);
        if (!_setjmp(fm_task[k])) _longjmp(fm_main, 1);
    }
}
/* One step of task `k`, which calls `f` back with `n`: started on its fibre
 * the first time, switched back into after. */
static inline int64_t fm_step(int64_t k, fm_cb_t f, int64_t n) {
    fm_in[k] = n;
    fm_fn[k] = f;
    fm_now = (int)k;
    if (!_setjmp(fm_main)) {
        if (fm_started[k]) _longjmp(fm_task[k], 1);
        fm_started[k] = 1;
        uintptr_t top = (uintptr_t)(fm_carved + (k + 1) * FM_STACK) & ~(uintptr_t)15;
        FM_UNPOISON();
        fm_boot(top, fm_task_entry, FM_X29(top));
    }
    return fm_out[k];
}
/* From inside task `from`'s function, a switch straight into task `to`,
 * parked in C; task `from` is switched back into here by its next step. */
static inline void fm_pass(int64_t from, int64_t to) {
    if (!_setjmp(fm_task[from])) _longjmp(fm_task[to], 1);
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
/* C jumping out of the function it calls back: each call ends in `jl_out`,
 * a C call that jumps back to the loop's save point, `n` times. */
static jmp_buf jl_env;
static inline void jl_out(void) { longjmp(jl_env, 1); }
__attribute__((noinline)) static int64_t jl_inner(fm_cb_t cb, int64_t n) {
    static volatile int64_t done;
    done = 0;
    if (setjmp(jl_env)) done = done + 1;
    if (done < n) cb(done);
    return done;
}
static inline int64_t jl_run(fm_cb_t cb, int64_t n) { return jl_inner(cb, n); }
