/* Defect d-lane-sigdoor-1 (lane route-sig, step 232b): the watchdog of
 * d-lane-sig5-1's case, its alarm repeating every 100 microseconds (1
 * millisecond under Linux's sanitizer, `JRS_PERIOD_US` says why) and each
 * `siglongjmp`ing out of whatever it interrupted back to the head of a loop of
 * C calling a Heroes function back that calls C through its door, its
 * handler installed by a raw system call (`fixedbugs-2522-a-raw-install.h`),
 * so no route of the runtime sees it begin: on the thread's own stack, and,
 * with `onstack`, on an alternate stack of this file's (`SA_ONSTACK`). Every
 * jump lands back in the loop's function, which the signal interrupted. And
 * the shape beside it: one alarm, its handler leaving by a jump no function
 * of the C library makes, so this runtime sees neither it nor the jump, while
 * a callback runs; then callbacks calling C through their doors. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/time.h>
#include "fixedbugs-2522-a-raw-install.h"
/* THE WATCHDOG'S PERIOD: 100 microseconds, and 1 millisecond under Linux's
 * sanitizer, as the watchdogs beside it, whose jumps take longer (lane
 * statics, step 254c; push 3's CI, run 46476903666: Linux arm64, LLVM
 * 21.1.8's sanitizer and a 16 MiB stack, printed this case's first line and
 * ran to its bound in the second). An alarm that comes back before a jump has
 * landed jumps again, and a jump whose way out takes longer than the period
 * never lets the loop run: the program spins. Measured in Linux arm64 with
 * clang 22.1.8's sanitizer and `ulimit -s 16384`, the clock read at the
 * handler's entry and where the jump lands: out of the alternate stack 63
 * microseconds a jump on average, 97 at most, about 2,000 of the 10,000
 * jumps overtaken by the next alarm, where C alone, this header and no
 * Heroes runtime, took 48 (ASan's own handling of a jump off an alternate
 * stack, which reads `/proc/self/maps` and clears the whole thread stack's
 * shadow); at a 60-microsecond period the case spun in that round 24 runs of
 * 24 and C alone ran right 3 of 3, and at 45 C alone died in that round 3
 * of 3 (ASan's *nested bug in the same thread*, a bus error).
 * Without the sanitizer a jump took 0.9 microseconds, and under Darwin's 15
 * to 19.
 *
 * SINCE DEFECT 3290 THE PERIOD DECIDES HOW OFTEN, NEVER WHETHER: a round ends
 * on the alarms its handler took, which stops the timer at the `want`th, so
 * the jump then under way lands whatever a jump costs, and the round ends
 * there. The period now says how often an alarm finds the loop rather than a
 * jump still under way, and stays a millisecond under Linux's sanitizer for
 * that, and for ASan's own nested bug above. Counted by landings, a round
 * whose every jump took at least the period never ended on any core: defect
 * 3248's case, the same watchdog at 100 microseconds, ended so at the CI's
 * 600 s limit on Linux arm64 at `--sanitize -O0`. */
#define JRS_PERIOD_US 100
#if defined(__linux__) && defined(__has_feature)
#if __has_feature(address_sanitizer)
#undef JRS_PERIOD_US
#define JRS_PERIOD_US 1000
#endif
#endif
typedef int64_t (*jrs_cb_t)(int64_t);
static sigjmp_buf jrs_env;
static char jrs_alt[1 << 18];
static volatile int64_t jrs_entries, jrs_want;
static void jrs_alarm(int sig) {
    (void)sig;
    jrs_entries = jrs_entries + 1;
    if (jrs_entries >= jrs_want) {
        struct itimerval none;
        memset(&none, 0, sizeof none);
        setitimer(ITIMER_REAL, &none, NULL);
    }
    siglongjmp(jrs_env, 1);
}
/* The C a callback calls through its door, a frame of its own on C's stack. */
__attribute__((noinline)) static int64_t jrs_touch(int64_t n) {
    volatile int64_t pad[64];
    for (int i = 0; i < 64; i += 1) pad[i] = n + i;
    return pad[0] * 2 + pad[63] - 63;
}
/* The raw install of the 2522 header, of `handler`, with SA_ONSTACK added
 * where `onstack` and the flags `more`. */
static inline int jrs_install(void (*handler)(int), int64_t onstack, int more) {
    if (onstack) {
        stack_t s;
        memset(&s, 0, sizeof s);
        s.ss_sp = jrs_alt;
        s.ss_size = sizeof jrs_alt;
        if (sigaltstack(&s, NULL) != 0) return -1;
    }
    int flags = (onstack ? SA_ONSTACK : 0) | more;
    struct raw_install_action a;
    memset(&a, 0, sizeof a);
    a.handler = handler;
#if defined(__APPLE__)
    a.tramp = (void (*)(void *, int, int, siginfo_t *, void *))(void *)raw_install_tramp;
    a.flags = 0x400 | flags;
    return __sigaction(SIGALRM, &a, NULL);
#else
    a.flags = RAW_INSTALL_FLAGS | (unsigned long)flags;
#if defined(__x86_64__)
    a.restorer = raw_install_restorer;
#endif
    return (int)syscall(SYS_rt_sigaction, SIGALRM, &a, NULL, sizeof a.mask);
#endif
}
/* Calls `cb` until `want` alarms have jumped and returns `want`. An alarm
 * pending from an earlier loop is dropped before this one's handler is
 * installed, and the alarm is held once the count is reached, so none jumps
 * into a loop that has returned; the alternate stack is given back after. */
static inline int64_t jrs_run(jrs_cb_t cb, int64_t want, int64_t onstack) {
    static volatile int64_t jumps;
    static volatile uint64_t sum;
    sigset_t alarm;
    sigemptyset(&alarm);
    sigaddset(&alarm, SIGALRM);
    signal(SIGALRM, SIG_IGN);
    sigprocmask(SIG_UNBLOCK, &alarm, NULL);
    if (jrs_install(jrs_alarm, onstack, 0) != 0) return -2;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = JRS_PERIOD_US;
    t.it_interval.tv_usec = JRS_PERIOD_US;
    jumps = 0;
    jrs_entries = 0;
    jrs_want = want;
    sigsetjmp(jrs_env, 1);
    jumps = jumps + 1;
    if (jumps == 1 && setitimer(ITIMER_REAL, &t, NULL) != 0) return -3;
    if (jrs_entries >= want) {
        sigprocmask(SIG_BLOCK, &alarm, NULL);
        memset(&t, 0, sizeof t);
        setitimer(ITIMER_REAL, &t, NULL);
        if (onstack) {
            stack_t s;
            memset(&s, 0, sizeof s);
            s.ss_flags = SS_DISABLE;
            sigaltstack(&s, NULL);
        }
        return want;
    }
    for (;;) sum = sum + (uint64_t)cb(jumps);
}

/* A JUMP THIS RUNTIME NEVER SEES: the pair `__builtin_setjmp` and
 * `__builtin_longjmp` compile to, written by hand on arm64, where clang
 * refuses it, as `fixedbugs-2522-an-inline-jump-out-of-a-handler.h` writes
 * it: the callee-saved registers, the frame record, the return address and
 * the stack pointer saved by one function and put back by another, neither
 * of them the C library's. */
#if defined(__x86_64__)
typedef void *jrs_inline_buf[5];
#define JRS_SAVE(b) __builtin_setjmp(b)
#define JRS_JUMP(b) __builtin_longjmp(b, 1)
#elif defined(__aarch64__)
typedef uint64_t jrs_inline_buf[21];
__attribute__((naked, noinline, returns_twice)) static int jrs_inline_save(jrs_inline_buf b) {
    __asm__ volatile("stp x19, x20, [x0, #0]\n\t"
                     "stp x21, x22, [x0, #16]\n\t"
                     "stp x23, x24, [x0, #32]\n\t"
                     "stp x25, x26, [x0, #48]\n\t"
                     "stp x27, x28, [x0, #64]\n\t"
                     "stp x29, x30, [x0, #80]\n\t"
                     "mov x9, sp\n\t"
                     "str x9, [x0, #96]\n\t"
                     "stp d8, d9, [x0, #104]\n\t"
                     "stp d10, d11, [x0, #120]\n\t"
                     "stp d12, d13, [x0, #136]\n\t"
                     "stp d14, d15, [x0, #152]\n\t"
                     "mov w0, #0\n\t"
                     "ret");
}
/* Naked and not `noreturn`, for the reason the 2522 header gives: the
 * sanitizer's clearing a `noreturn` call is given is asked by hand. */
__attribute__((naked, noinline)) static void jrs_inline_jump(jrs_inline_buf b) {
    __asm__ volatile("ldp x19, x20, [x0, #0]\n\t"
                     "ldp x21, x22, [x0, #16]\n\t"
                     "ldp x23, x24, [x0, #32]\n\t"
                     "ldp x25, x26, [x0, #48]\n\t"
                     "ldp x27, x28, [x0, #64]\n\t"
                     "ldp x29, x30, [x0, #80]\n\t"
                     "ldr x9, [x0, #96]\n\t"
                     "mov sp, x9\n\t"
                     "ldp d8, d9, [x0, #104]\n\t"
                     "ldp d10, d11, [x0, #120]\n\t"
                     "ldp d12, d13, [x0, #136]\n\t"
                     "ldp d14, d15, [x0, #152]\n\t"
                     "mov w0, #1\n\t"
                     "ret");
}
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
void __asan_handle_no_return(void);
#define JRS_UNPOISON() __asan_handle_no_return()
#endif
#endif
#if !defined(JRS_UNPOISON)
#define JRS_UNPOISON() ((void)0)
#endif
#define JRS_SAVE(b) jrs_inline_save(b)
#define JRS_JUMP(b) (JRS_UNPOISON(), jrs_inline_jump(b))
#else
#error this case names no jump of its own for this machine
#endif
static jrs_inline_buf jrs_unseen_env;
static void jrs_unseen(int sig) {
    (void)sig;
    JRS_JUMP(jrs_unseen_env);
}
/* One alarm 2 milliseconds away, its handler installed raw with SA_NODEFER
 * and leaving by that jump, while C calls `spin` back over and over; then C
 * calls `after` back `calls` times, and returns how many. */
static inline int64_t jrs_unseen_run(jrs_cb_t spin, jrs_cb_t after, int64_t calls) {
    static volatile uint64_t sum;
    sigset_t alarm;
    sigemptyset(&alarm);
    sigaddset(&alarm, SIGALRM);
    signal(SIGALRM, SIG_IGN);
    sigprocmask(SIG_UNBLOCK, &alarm, NULL);
    if (jrs_install(jrs_unseen, 0, SA_NODEFER) != 0) return -2;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = 2000;
    if (JRS_SAVE(jrs_unseen_env) == 0) {
        if (setitimer(ITIMER_REAL, &t, NULL) != 0) return -3;
        for (;;) sum = sum + (uint64_t)spin((int64_t)sum);
    }
    signal(SIGALRM, SIG_IGN);
    for (int64_t i = 0; i < calls; i += 1) sum = sum + (uint64_t)after(i);
    return calls;
}
