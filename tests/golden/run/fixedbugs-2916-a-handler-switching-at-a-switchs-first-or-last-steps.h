/* Defect 2916 (panel 263's ffi-pragmatist, `gt.hero` mode 0): a signal
 * handler of C's that switches contexts, delivered while the code it
 * interrupts is inside a `swapcontext` or `setcontext` of its own, at a step
 * where step 199j's stop did not see the switch: the call's first
 * instructions, before the runtime's wrapper had noted it, or the C library's
 * last ones, once its load had taken the target's stack and frame pointers.
 * A timer's scheduler lands there in a few runs of a thousand (Linux arm64,
 * push 6's tree, `gt.hero` mode 0 at -O0: 16 runs of 1,000 died outside the
 * stop's words, the dying deliveries read from their cores). Neither
 * `swapcontext` nor `setcontext` is async-signal-safe, and POSIX leaves a
 * call of one by a handler that interrupted one undefined. No function of the
 * program runs in a signal.
 *
 * THE DELIVERY AT A CALL'S FIRST INSTRUCTION IS MADE, NEVER WAITED FOR
 * (defect d-lane-closeprep3-6): shapes 0, 1, 3 and 4 waited for a 20 µs timer
 * to land in the call's first 16 bytes, a window of two or three
 * instructions, and printed -1 where none did in 30 seconds: the CI's Linux
 * x86-64 leg, shape 0 at -O0 (push 6, run 46813044611), and this Mac, push
 * 6's tree at -O0, shape 0 in 2 runs of 3 and shape 4 in 2 of 3. So the
 * program calls the switch through `sw_pose`, whose one instruction traps:
 * its SIGILL lands with every register as the call left it, the contexts in
 * the argument registers and the return address where the call put it, and
 * its handler moves the interrupted pc to the switch's own first instruction
 * and leaves a SIGALRM pending, blocked while it runs; the kernel's return
 * from that handler restores the mask and delivers the SIGALRM before that
 * instruction runs, so the alarm's handler is interrupting the switch at its
 * first step, every run. A handler moving its own interrupted pc to inject a
 * call is what a runtime's preemption does (Go's `asyncPreempt`); the switch
 * then runs as if called, returning where `sw_pose`'s caller called it.
 * Shape 2's step lies inside the C library, where no program can put a pc
 * with the runtime's note standing, so it still waits for a timer.
 *
 * Portable: Darwin (`_XOPEN_SOURCE`) and glibc (`_GNU_SOURCE`), arm64 and
 * x86-64.
 * sw_run shape 0: the interrupted call is a `swapcontext` from the thread's
 *     own stack to the coroutine, once it has run three rounds, at its first
 *     instruction (the address the program's own call reaches, read at run
 *     time, so the runtime's entry where one stands); the handler
 *     `swapcontext`s to the coroutine, the context that switch loads: MUST BE
 *     REFUSED.
 * sw_run shape 1: the same, the interrupted call a `setcontext`: MUST BE
 *     REFUSED.
 * sw_run shape 2: the interrupted switch is the main stack's switch to the
 *     coroutine, once it has run, in the C library's load of it: the
 *     interrupted stack and frame pointers already the coroutine's own saved
 *     ones and the interrupted code not the program's (outside the program's
 *     image), which the coroutine's own save into its context, while the
 *     main stack is not switching to it, matches too; the handler
 *     `setcontext`s to the coroutine: MUST BE REFUSED.
 * sw_run shape 3: shape 0 with the handler run on an alternate signal stack
 *     the program gives (`SA_ONSTACK`): MUST BE REFUSED.
 * sw_run shape 4: shape 0's step, the handler swapping to a coroutine of its
 *     own that swaps straight back, naming no context of the interrupted
 *     switch: correct, MUST RUN.
 * Each answers how many deliveries the handler switched at, one, or -1 where
 * none landed there: shape 2's timer (every 20 microseconds) in 30 seconds,
 * the others' alarm anywhere but at the switch's first instruction. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <ucontext.h>
#if defined(__APPLE__)
#include <mach-o/getsect.h>
#include <mach-o/ldsyms.h>
#endif

#define SW_STACK ((size_t)256 << 10)
#define SW_SECONDS 30
#define SW_ROUNDS 3
static ucontext_t sw_main, sw_co, sw_h, sw_probe, sw_probe_home;
static uintptr_t sw_co_lo, sw_co_hi, sw_gate, sw_pose_at, sw_text_lo, sw_text_hi;
static volatile int sw_shape, sw_back, sw_stop, sw_loading, sw_posed;
static volatile long sw_hits, sw_rounds;

/* The interrupted pc, stack pointer, frame pointer and return address (the
 * link register; x86-64: the word on top of the stack), from the kernel's
 * context; and a context's own, its pc standing for the return address,
 * which is where its load returns to. Each word is copied from its offset,
 * never read through the context's type: Darwin hands a handler a
 * `ucontext_t` that is not on its type's 16-byte alignment, which
 * `--sanitize` tells as undefined. */
#define SW_WORD(base, type, member) sw_word((const char *)(base) + offsetof(type, member))
static uintptr_t sw_word(const char *at) {
    uintptr_t w = 0;
    memcpy(&w, at, sizeof w);
    return w;
}

static void sw_regs(void *ctx, uintptr_t *pc, uintptr_t *sp, uintptr_t *fp, uintptr_t *ret) {
#if defined(__APPLE__) && defined(__aarch64__)
    const char *mc = (const char *)SW_WORD(ctx, ucontext_t, uc_mcontext);
    *pc = SW_WORD(mc, struct __darwin_mcontext64, __ss.__pc);
    *sp = SW_WORD(mc, struct __darwin_mcontext64, __ss.__sp);
    *fp = SW_WORD(mc, struct __darwin_mcontext64, __ss.__fp);
    *ret = SW_WORD(mc, struct __darwin_mcontext64, __ss.__lr);
#elif defined(__APPLE__) && defined(__x86_64__)
    const char *mc = (const char *)SW_WORD(ctx, ucontext_t, uc_mcontext);
    *pc = SW_WORD(mc, struct __darwin_mcontext64, __ss.__rip);
    *sp = SW_WORD(mc, struct __darwin_mcontext64, __ss.__rsp);
    *fp = SW_WORD(mc, struct __darwin_mcontext64, __ss.__rbp);
    *ret = *pc;
#elif defined(__linux__) && defined(__aarch64__)
    *pc = SW_WORD(ctx, ucontext_t, uc_mcontext.pc);
    *sp = SW_WORD(ctx, ucontext_t, uc_mcontext.sp);
    *fp = SW_WORD(ctx, ucontext_t, uc_mcontext.regs[29]);
    *ret = SW_WORD(ctx, ucontext_t, uc_mcontext.regs[30]);
#elif defined(__linux__) && defined(__x86_64__)
    *pc = SW_WORD(ctx, ucontext_t, uc_mcontext.gregs[REG_RIP]);
    *sp = SW_WORD(ctx, ucontext_t, uc_mcontext.gregs[REG_RSP]);
    *fp = SW_WORD(ctx, ucontext_t, uc_mcontext.gregs[REG_RBP]);
    *ret = *pc;
#else
#error no register file named for this machine
#endif
}

/* The interrupted pc written, copied to its offset as it is read above. */
static void sw_put(char *at, uintptr_t w) { memcpy(at, &w, sizeof w); }
static void sw_set_pc(void *ctx, uintptr_t pc) {
#if defined(__APPLE__) && defined(__aarch64__)
    char *mc = (char *)SW_WORD(ctx, ucontext_t, uc_mcontext);
    sw_put(mc + offsetof(struct __darwin_mcontext64, __ss.__pc), pc);
#elif defined(__APPLE__) && defined(__x86_64__)
    char *mc = (char *)SW_WORD(ctx, ucontext_t, uc_mcontext);
    sw_put(mc + offsetof(struct __darwin_mcontext64, __ss.__rip), pc);
#elif defined(__linux__) && defined(__aarch64__)
    sw_put((char *)ctx + offsetof(ucontext_t, uc_mcontext.pc), pc);
#elif defined(__linux__) && defined(__x86_64__)
    sw_put((char *)ctx + offsetof(ucontext_t, uc_mcontext.gregs[REG_RIP]), pc);
#endif
}

/* A saved pointer, its signature stripped where Darwin's C library signs
 * one. */
static uintptr_t sw_plain(uintptr_t p, int code) {
#if defined(__APPLE__) && defined(__aarch64__)
    if (code) {
        __asm__("xpaci %0" : "+r"(p));
    } else {
        __asm__("xpacd %0" : "+r"(p));
    }
#else
    (void)code;
#endif
    return p;
}

/* The switch as called, its one instruction a trap: no prologue, so the
 * SIGILL lands with the caller's registers, the arguments where a call to
 * the switch holds them and the return address in the link register (x86-64:
 * on top of the stack). Never returns by itself: `sw_on_pose` sends it on to
 * the switch, which returns to the caller. */
__attribute__((naked, noinline)) static int sw_pose(ucontext_t *a0, const ucontext_t *a1) {
#if defined(__x86_64__)
    __asm__ volatile("ud2");
#else
    __asm__ volatile("udf #0");
#endif
}

/* The coroutine: it counts a round and goes home, or back to the handler
 * that asked it to. */
static void sw_co_body(void) {
    for (;;) {
        sw_loading = 0;
        sw_rounds += 1;
        if (sw_back) {
            sw_back = 0;
            swapcontext(&sw_co, &sw_h);
        } else {
            swapcontext(&sw_co, &sw_main);
        }
    }
}

/* Shape 4's coroutine of the handler's own: straight back. */
static void sw_probe_body(void) { setcontext(&sw_h); }

/* Whether the delivery landed at the step the shape asks for. Shapes 0, 1, 3
 * and 4: the switch's own first instruction, on the thread's own stack, the
 * pose made. Shape 2's: the C library loading the coroutine for the main
 * stack, its stack and frame pointers and its return address already the
 * coroutine's (x86-64: that return address pushed on the coroutine's stack,
 * or not yet), in no code of the program's; the coroutine's own code after
 * the load, at the same stack pointer, calls with another return address. */
static int sw_at_step(void *ctx) {
    uintptr_t pc = 0, sp = 0, fp = 0, ret = 0;
    sw_regs(ctx, &pc, &sp, &fp, &ret);
    int on_co = sp >= sw_co_lo && sp < sw_co_hi;
    if (sw_shape != 2) return sw_posed && !on_co && pc == sw_gate;
    if (!sw_loading || sw_rounds == 0 || (pc >= sw_text_lo && pc < sw_text_hi)) return 0;
    uintptr_t want_pc = 0, want_sp = 0, want_fp = 0, want_ret = 0;
    sw_regs(&sw_co, &want_pc, &want_sp, &want_fp, &want_ret);
    want_sp = sw_plain(want_sp, 0);
    want_fp = sw_plain(want_fp, 0);
    if (!on_co || fp != want_fp) return 0;
#if defined(__x86_64__)
    (void)ret;
    return sp == want_sp || (sp + 8 == want_sp && sw_word((const char *)sp) == want_pc);
#else
    (void)want_pc;
    return sp == want_sp && sw_plain(ret, 1) == sw_plain(want_ret, 1);
#endif
}

static void sw_on_alarm(int sig, siginfo_t *info, void *ctx) {
    (void)sig;
    (void)info;
    if (sw_stop || !sw_at_step(ctx)) return;
    sw_hits += 1;
    sw_stop = 1;
    if (sw_shape == 2) {
        setcontext(&sw_co);
    } else if (sw_shape == 4) {
        swapcontext(&sw_h, &sw_probe);
    } else {
        sw_back = 1;
        swapcontext(&sw_h, &sw_co);
    }
}

/* `sw_pose`'s trap: the interrupted pc moved to the switch's first
 * instruction and a SIGALRM left pending (this handler's mask holds it), so
 * the return delivers it there. A SIGILL anywhere else is no pose: the
 * default restored, the instruction runs again and ends the process. */
static void sw_on_pose(int sig, siginfo_t *info, void *ctx) {
    (void)info;
    uintptr_t pc = 0, sp = 0, fp = 0, ret = 0;
    sw_regs(ctx, &pc, &sp, &fp, &ret);
    if (sw_posed || pc != sw_pose_at) {
        signal(sig, SIG_DFL);
        return;
    }
    sw_set_pc(ctx, sw_gate);
    sw_posed = 1;
    raise(SIGALRM);
}

static void sw_text(void) {
#if defined(__APPLE__)
    unsigned long size = 0;
    uint8_t *at = getsectiondata(&_mh_execute_header, "__TEXT", "__text", &size);
    sw_text_lo = (uintptr_t)at;
    sw_text_hi = (uintptr_t)at + size;
#else
    extern char __executable_start[], etext[];
    sw_text_lo = (uintptr_t)__executable_start;
    sw_text_hi = (uintptr_t)etext;
#endif
}

static int sw_made(ucontext_t *uc, void (*body)(void), ucontext_t *link, uintptr_t *lo, uintptr_t *hi) {
    char *stack = malloc(SW_STACK);
    if (stack == NULL || getcontext(uc) != 0) return -1;
    uc->uc_stack.ss_sp = stack;
    uc->uc_stack.ss_size = SW_STACK;
    uc->uc_link = link;
    sigdelset(&uc->uc_sigmask, SIGALRM);
    makecontext(uc, body, 0);
    if (lo != NULL) *lo = (uintptr_t)stack;
    if (hi != NULL) *hi = (uintptr_t)stack + SW_STACK;
    return 0;
}

/* Shapes 0, 1, 3 and 4: three rounds of the coroutine, then the switch posed
 * at its first instruction; the SIGILL handler put back as it was. */
static int64_t sw_posed_run(int32_t shape) {
    struct sigaction pose, was;
    memset(&pose, 0, sizeof pose);
    pose.sa_sigaction = sw_on_pose;
    pose.sa_flags = SA_SIGINFO;
    sigemptyset(&pose.sa_mask);
    sigaddset(&pose.sa_mask, SIGALRM);
    if (sigaction(SIGILL, &pose, &was) != 0) return -5;
    sw_pose_at = (uintptr_t)sw_pose;
    for (int i = 0; i < SW_ROUNDS; i += 1) swapcontext(&sw_main, &sw_co);
    if (shape == 1) {
        volatile int back = 0;
        getcontext(&sw_main);
        if (back == 0) {
            back = 1;
            sw_pose(&sw_co, NULL);
        }
    } else {
        sw_pose(&sw_main, &sw_co);
    }
    sigaction(SIGILL, &was, NULL);
    return sw_hits > 0 ? sw_hits : -1;
}

static inline int64_t sw_run(int32_t shape) {
    sw_shape = shape;
    sw_text();
    if (sw_made(&sw_co, sw_co_body, NULL, &sw_co_lo, &sw_co_hi) != 0 ||
        sw_made(&sw_probe, sw_probe_body, &sw_probe_home, NULL, NULL) != 0) {
        return -2;
    }
    void *volatile gate = shape == 1 ? (void *)setcontext : (void *)swapcontext;
    sw_gate = (uintptr_t)gate;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = sw_on_alarm;
    sa.sa_flags = SA_SIGINFO | SA_RESTART;
    sigemptyset(&sa.sa_mask);
    if (shape == 3) {
        stack_t alt;
        alt.ss_sp = malloc(SW_STACK);
        alt.ss_size = SW_STACK;
        alt.ss_flags = 0;
        if (alt.ss_sp == NULL || sigaltstack(&alt, NULL) != 0) return -3;
        sa.sa_flags |= SA_ONSTACK;
    }
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -4;
    if (shape != 2) return sw_posed_run(shape);
    struct itimerval it = {{0, 20}, {0, 20}};
    setitimer(ITIMER_REAL, &it, NULL);
    time_t end = time(NULL) + SW_SECONDS;
    long loops = 0;
    while (!sw_stop) {
        sw_loading = 1;
        swapcontext(&sw_main, &sw_co);
        loops += 1;
        if ((loops & 4095) == 0 && time(NULL) > end) break;
    }
    struct itimerval off = {{0, 0}, {0, 0}};
    setitimer(ITIMER_REAL, &off, NULL);
    return sw_hits > 0 ? sw_hits : -1;
}
