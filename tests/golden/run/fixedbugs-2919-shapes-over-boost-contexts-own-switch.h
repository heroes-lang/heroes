/* Panel 264's ffi-pragmatist's programs over Boost.Context's own switch
 * (`bkshapes.h` of `docs/panel/264-reports/evidence.tar.xz`), through the door
 * `fixedbugs-2919-a-door-to-boost-contexts-own-switch.h`, for defect 2919's
 * cases over a real library: one per value of `bk_run`'s `shape` (the
 * sitting read it from the environment's BK_SHAPE), each calling the
 * program's function `cb` from C. Every line of output is the C's own,
 * written by `dprintf(1, ...)`, and says only what every run of the shape
 * says: no count of the timer's ticks, which differ from run to run. A shape
 * that needs a tick to land somewhere (a coroutine's chunk to cut, a
 * coroutine to preempt, the handler's own coroutine to run) runs its schedule
 * again until one has, at most `BK_TRIES` times, and says so where none did.
 *
 * CORRECT PROGRAMS (the brief's item 1): a round-robin scheduler of Boost
 * coroutines on stacks Boost's way makes them (mapped, a guard page), each
 * coroutine doing C's `malloc`/`free` and calling `cb`, the scheduler calling
 * `cb` between switches, an interval timer of CPU time (`ITIMER_PROF`, every
 * `BK_TICK_US` microseconds) interrupting all of it: in Boost's switch, in `malloc`, in
 * the program's code. What the handler does:
 *   ret, ret_alt         counts and returns (on the interrupted stack; on an
 *                        alternate one);
 *   ljback_alt,          where it interrupted a chunk of pure arithmetic
 *   ljback_own           (a coroutine's or the scheduler's), `siglongjmp`s
 *                        back to that chunk's own `sigsetjmp`, in the frame
 *                        that called the chunk: back into the call the signal
 *                        interrupted (an end, by panel 262's R1); on an
 *                        alternate stack; on the interrupted one;
 *   swback_own,          switches by `jump_fcontext` into a coroutine of its
 *   swback_alt           own that does C work, which switches back; then it
 *                        returns. No function of the program runs while it
 *                        is away;
 *   swback_alt_lj        as swback_alt, the coroutine's C work keeping a
 *                        local `sigsetjmp`/`siglongjmp` (an error recovery
 *                        inside a C routine, as libpng's or Lua's are);
 *   swback_carve_lj      as swback_own over the scheduler's own loop, the
 *                        handler's coroutine on a stack carved from the
 *                        runner's frame (defect 2705's geometry), with the
 *                        same local recovery.
 *
 * THE 2919 SHAPE OVER THE LIBRARY (item 2), one signal each by `raise`: the
 * handler's point saved by `jump_fcontext`, a `siglongjmp` the runtime sees,
 * the program's function called, the save then bringing the handler back:
 *   s_k_runner_alt       a coroutine raises; the handler, on an alternate
 *                        stack, switches to a helper context K, which keeps
 *                        the handler's save and `siglongjmp`s to the
 *                        runner's save; the runner calls `cb`, then switches
 *                        into the save; the handler returns;
 *   s_k_co_alt           the runner raises; as above, K `siglongjmp`s into a
 *                        coroutine that saved by `sigsetjmp` and yielded,
 *                        which calls `cb` and switches into the save;
 *   s_sched_alt          a coroutine raises; the handler switches to the
 *                        scheduler (a preemption); the scheduler recovers by
 *                        a local `sigsetjmp`/`siglongjmp` of its own, calls
 *                        `cb`, switches into the handler's save;
 *   s_sched_alt_nolj     as s_sched_alt with no jump at all;
 *   s_sched_own          as s_sched_alt, the handler on the coroutine's
 *                        stack.
 *
 * Q3'S LIBRARY HALF (item 3): q_alt_lj and q_alt_nolj are s_sched_alt and
 * s_sched_alt_nolj driven by the timer: every alarm that lands in a running
 * coroutine outside a switch preempts it, the scheduler calling `cb` (which
 * allocates) while the handler waits in Boost's save; an alarm that lands in
 * a switch, the handler returns. Each coroutine fills every block it
 * allocates and reads it back before `free`. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <stddef.h>
#include <ucontext.h>
#include <unistd.h>

/* The library's switch through its door, or its code transcribed into a
 * header of the program's own where `BK_TRANSCRIBED` stands
 * (`fixedbugs-2919-shapes-over-a-transcription-of-boost-contexts-own-switch.h`). */
#if defined(BK_TRANSCRIBED)
#include "fixedbugs-2919-a-transcription-of-boost-contexts-own-switch.h"
#else
#include "fixedbugs-2919-a-door-to-boost-contexts-own-switch.h"
#endif

typedef int64_t (*bk_cb_t)(int64_t);

#define BK_NW 4
#define BK_STACK ((size_t)256 << 10)
#define BK_PREEMPT ((void *)(uintptr_t)0x7e)

enum {
    BK_RET = 1,
    BK_RET_ALT,
    BK_LJBACK_ALT,
    BK_LJBACK_OWN,
    BK_SWBACK_OWN,
    BK_SWBACK_ALT,
    BK_SWBACK_ALT_LJ,
    BK_SWBACK_CARVE_LJ,
    BK_S_K_RUNNER_ALT,
    BK_S_K_CO_ALT,
    BK_S_SCHED_ALT,
    BK_S_SCHED_ALT_NOLJ,
    BK_S_SCHED_OWN,
    BK_Q_ALT_LJ,
    BK_Q_ALT_NOLJ,
    BK_WD_MAIN_ALT,
    BK_WD_MAIN_OWN,
};

static const struct {
    const char *name;
    int shape;
} bk_names[] = {
    {"ret", BK_RET},
    {"ret_alt", BK_RET_ALT},
    {"ljback_alt", BK_LJBACK_ALT},
    {"ljback_own", BK_LJBACK_OWN},
    {"swback_own", BK_SWBACK_OWN},
    {"swback_alt", BK_SWBACK_ALT},
    {"swback_alt_lj", BK_SWBACK_ALT_LJ},
    {"swback_carve_lj", BK_SWBACK_CARVE_LJ},
    {"s_k_runner_alt", BK_S_K_RUNNER_ALT},
    {"s_k_co_alt", BK_S_K_CO_ALT},
    {"s_sched_alt", BK_S_SCHED_ALT},
    {"s_sched_alt_nolj", BK_S_SCHED_ALT_NOLJ},
    {"s_sched_own", BK_S_SCHED_OWN},
    {"q_alt_lj", BK_Q_ALT_LJ},
    {"q_alt_nolj", BK_Q_ALT_NOLJ},
    {"wd_main_alt", BK_WD_MAIN_ALT},
    {"wd_main_own", BK_WD_MAIN_OWN},
};

static bk_cb_t bk_f;
static int bk_shape;
static bk_stack bk_main_st; /* the thread's own stack, as the sanitizer saw it */
static bk_stack bk_alt_st;  /* the alternate stack, where one is registered */

/* Where each alarm landed, set by the interrupted code around each region. */
static volatile sig_atomic_t bk_in_switch, bk_in_malloc, bk_in_cb, bk_in_worker;
static volatile uint64_t bk_ticks, bk_t_switch, bk_t_switchpc, bk_t_malloc, bk_t_cb, bk_t_cut, bk_t_swback;
/* The chunks cut short that were a coroutine's, on a stack the library made
 * (`bk_h_ljback`): the cuts the `ljback` shapes are about. */
static volatile uint64_t bk_t_cut_co;
static volatile uint64_t bk_preempts, bk_pre_malloc, bk_backs;
static uintptr_t bk_jump_lo, bk_jump_hi;

/* The address range of the library's own switch: the linker name may be a
 * one-instruction branch to it (Darwin's dylib), followed here. */
static void bk_find_jump(void) {
    uintptr_t p = (uintptr_t)&bk_jump_fcontext;
#if defined(__aarch64__)
    uint32_t ins;
    memcpy(&ins, (const void *)p, sizeof ins);
    if ((ins & 0xFC000000u) == 0x14000000u) {
        int32_t imm = (int32_t)(ins & 0x03FFFFFFu);
        if (imm & 0x02000000) imm |= (int32_t)0xFC000000u;
        p += (uintptr_t)((intptr_t)imm * 4);
    }
#endif
    bk_jump_lo = p;
    bk_jump_hi = p + 0x70; /* 28 instructions, read by `otool -tV` */
}

/* The interrupted pc and stack pointer, read by `memcpy`: Darwin hands a
 * handler a context only 8-aligned (UBSan reports it with no Heroes runtime
 * at all, `cmain-san`), so it is never read through its own type. */
static uintptr_t bk_pc_of(void *uc, uintptr_t *sp) {
    uint64_t pc = 0, s = 0;
#if defined(__APPLE__) && defined(__aarch64__)
    char *mc;
    memcpy(&mc, (char *)uc + offsetof(ucontext_t, uc_mcontext), sizeof mc);
    memcpy(&pc, mc + offsetof(struct __darwin_mcontext64, __ss) + offsetof(struct __darwin_arm_thread_state64, __pc), 8);
    memcpy(&s, mc + offsetof(struct __darwin_mcontext64, __ss) + offsetof(struct __darwin_arm_thread_state64, __sp), 8);
#elif defined(__linux__) && defined(__aarch64__)
    memcpy(&pc, (char *)uc + offsetof(ucontext_t, uc_mcontext.pc), 8);
    memcpy(&s, (char *)uc + offsetof(ucontext_t, uc_mcontext.sp), 8);
#else
    (void)uc;
#endif
    if (sp != NULL) *sp = (uintptr_t)s;
    return (uintptr_t)pc;
}

/* BK_TRACE: one line on fd 2 per cut, by `write` alone. */
static int bk_trace;
static void bk_hex(char *b, int *n, uintptr_t v) {
    static const char d[] = "0123456789abcdef";
    for (int i = 60; i >= 0; i -= 4) b[(*n)++] = d[(v >> i) & 15];
}
static void bk_trace_cut(uintptr_t sp, int owner) {
    char b[96];
    int n = 0;
    const char *h = "bk-trace: cut sp ";
    while (*h) b[n++] = *h++;
    bk_hex(b, &n, sp);
    b[n++] = ' ';
    b[n++] = owner < 0 ? 'S' : (char)('0' + owner);
    b[n++] = '\n';
    (void)!write(2, b, (size_t)n);
}

static void bk_note(void *uc) {
    bk_ticks += 1;
    if (bk_in_switch) bk_t_switch += 1;
    uintptr_t pc = bk_pc_of(uc, NULL);
    if (pc >= bk_jump_lo && pc < bk_jump_hi) bk_t_switchpc += 1;
    if (bk_in_malloc) bk_t_malloc += 1;
    if (bk_in_cb) bk_t_cb += 1;
}

/* ---- the scheduler and its coroutines ---- */

typedef struct bk_worker {
    bk_fctx ctx;
    bk_stack st;
    int id;
    int done;
    int64_t sum, calls, iters, bad, chunks, cut;
    sigjmp_buf jb;
} bk_worker;

static bk_worker bk_w[BK_NW];
static bk_worker *volatile bk_cur;
static bk_fctx volatile bk_sched_ctx;
static bk_stack bk_sched_st;
static int64_t bk_iters = 4000;
#define BK_TRIES 2000
static int bk_cb_every = 64;

/* The chunk the timer may cut short: its owner's buffer, set only inside. */
static sigjmp_buf *volatile bk_chunk_jb;
static volatile uint64_t bk_chunk_acc;

static int bk_chunk_len = 4000;
static __attribute__((noinline)) void bk_chunk(uint64_t seed) {
    uint64_t x = seed | 1;
    for (int j = 0; j < bk_chunk_len; j += 1) x = x * 6364136223846793005u + 1442695040888963407u;
    bk_chunk_acc += x;
}

static int64_t bk_call(int64_t n) {
    bk_in_cb = 1;
    int64_t r = bk_f(n);
    bk_in_cb = 0;
    return r;
}

/* A switch from a coroutine back to the scheduler, its context renewed. */
static void bk_yield(bk_worker *w) {
    bk_in_worker = 0;
    bk_in_switch = 1;
    bk_transfer t = bk_switch(bk_sched_ctx, w, bk_sched_st, &bk_sched_st);
    bk_sched_ctx = t.fctx;
    bk_in_switch = 0;
    bk_in_worker = 1;
}

static void bk_worker_fn(bk_transfer t) {
    bk_entered(&bk_sched_st);
    if (bk_main_st.lo == NULL) bk_main_st = bk_sched_st;
    bk_in_switch = 0;
    bk_in_worker = 1;
    bk_worker *w = (bk_worker *)t.data;
    bk_sched_ctx = t.fctx;
    int cuts = bk_shape == BK_LJBACK_ALT || bk_shape == BK_LJBACK_OWN;
    for (int64_t i = 0; i < bk_iters; i += 1) {
        size_t n = 16 + (size_t)((i * 37 + w->id * 11) % 4080);
        bk_in_malloc = 1;
        unsigned char *p = malloc(n);
        bk_in_malloc = 0;
        if (p == NULL) abort();
        memset(p, (int)((i + w->id) & 0xff), n);
        for (size_t k = 0; k < n; k += 61) {
            if (p[k] != (unsigned char)((i + w->id) & 0xff)) w->bad += 1;
        }
        bk_in_malloc = 1;
        free(p);
        bk_in_malloc = 0;
        if (cuts) {
            if (sigsetjmp(w->jb, 1) == 0) {
                bk_chunk_jb = &w->jb;
                atomic_signal_fence(memory_order_seq_cst);
                bk_chunk((uint64_t)i);
                atomic_signal_fence(memory_order_seq_cst);
                bk_chunk_jb = NULL;
                w->chunks += 1;
            } else {
                bk_chunk_jb = NULL;
                w->cut += 1;
            }
        }
        if (i % bk_cb_every == 0) {
            w->sum += bk_call(i);
            w->calls += 1;
        }
        w->iters += 1;
        if (i % 16 == 15) bk_yield(w);
    }
    w->done = 1;
    bk_yield(w);
    abort(); /* never resumed */
}

static bk_transfer bk_handlers_back(bk_transfer t);

/* Runs every coroutine to its end; returns the sum of the scheduler's calls. */
static int64_t bk_schedule(void) {
    int64_t s = 0;
    for (int k = 0; k < BK_NW; k += 1) {
        memset(&bk_w[k], 0, sizeof bk_w[k]);
        bk_w[k].id = k;
        if (bk_stack_new(&bk_w[k].st, BK_STACK) != 0) return -1;
        bk_w[k].ctx = bk_make(bk_w[k].st, bk_worker_fn);
    }
    int live = BK_NW;
    int cuts = bk_shape == BK_LJBACK_ALT || bk_shape == BK_LJBACK_OWN;
    sigjmp_buf mine;
    uint64_t round = 0;
    while (live > 0) {
        for (int k = 0; k < BK_NW; k += 1) {
            bk_worker *w = &bk_w[k];
            if (w->done) continue;
            bk_cur = w;
            bk_in_switch = 1;
            bk_transfer t = bk_switch(w->ctx, w, w->st, NULL);
            bk_in_switch = 0;
            t = bk_handlers_back(t);
            bk_cur = NULL;
            w->ctx = t.fctx;
            if (w->done) live -= 1; /* its stack left mapped */
            if (cuts) {
                if (sigsetjmp(mine, 1) == 0) {
                    bk_chunk_jb = &mine;
                    atomic_signal_fence(memory_order_seq_cst);
                    bk_chunk(round);
                    atomic_signal_fence(memory_order_seq_cst);
                    bk_chunk_jb = NULL;
                } else {
                    bk_chunk_jb = NULL;
                }
            }
            round += 1;
            if (round % 8 == 0) s += bk_call((int64_t)round);
        }
    }
    return s;
}

/* ---- the handler's own coroutine (swback_*) ---- */

static bk_fctx bk_tick_ctx;
static bk_stack bk_tick_st;
static bk_fctx bk_tick_back;
static bk_stack bk_tick_back_st;
static volatile uint64_t bk_tick_work_n, bk_tick_recovered;

static __attribute__((noinline)) void bk_tick_work(int lj) {
    sigjmp_buf rec;
    if (!lj) {
        bk_tick_work_n += 1;
        return;
    }
    if (sigsetjmp(rec, 0) == 0) {
        bk_tick_work_n += 1;
        if ((bk_tick_work_n & 1) == 0) siglongjmp(rec, 1); /* an error recovery of C's own */
    } else {
        bk_tick_recovered += 1;
    }
}

static void bk_tick_fn(bk_transfer t) {
    bk_entered(&bk_tick_back_st);
    int lj = bk_shape == BK_SWBACK_ALT_LJ || bk_shape == BK_SWBACK_CARVE_LJ;
    for (;;) {
        bk_tick_back = t.fctx;
        bk_tick_work(lj);
        t = bk_switch(bk_tick_back, NULL, bk_tick_back_st, &bk_tick_back_st);
    }
}

/* ---- the handlers ---- */

static void bk_h_ret(int sig, siginfo_t *si, void *uc) {
    (void)sig;
    (void)si;
    bk_note(uc);
}

static void bk_h_ljback(int sig, siginfo_t *si, void *uc) {
    (void)sig;
    (void)si;
    bk_note(uc);
    sigjmp_buf *jb = bk_chunk_jb;
    if (jb != NULL && !bk_in_switch) {
        bk_t_cut += 1;
        for (int k = 0; k < BK_NW; k += 1) {
            if (jb == &bk_w[k].jb) bk_t_cut_co += 1;
        }
        if (bk_trace) {
            uintptr_t sp = 0;
            (void)bk_pc_of(uc, &sp);
            int owner = -1;
            for (int k = 0; k < BK_NW; k += 1) {
                if (jb == &bk_w[k].jb) owner = k;
            }
            bk_trace_cut(sp, owner);
        }
        siglongjmp(*jb, 1);
    }
}

static void bk_h_swback(int sig, siginfo_t *si, void *uc) {
    (void)sig;
    (void)si;
    bk_note(uc);
    if (bk_in_switch) return; /* the sanitizer's fiber calls do not nest */
    bk_t_swback += 1;
    bk_transfer t = bk_switch(bk_tick_ctx, NULL, bk_tick_st, NULL);
    bk_tick_ctx = t.fctx;
}

/* WITH NO LIBRARY AT ALL (wd_main_*): the thread's own loop, a chunk of
 * arithmetic under `sigsetjmp`, the timer's handler jumping back to it, the
 * program called between chunks; BK_LOG makes the handler write one line
 * first, as a watchdog that logs does. */
static sigjmp_buf bk_wd_jb;
static volatile sig_atomic_t bk_wd_in;
static int bk_log;
static void bk_h_wd(int sig, siginfo_t *si, void *uc) {
    (void)sig;
    (void)si;
    bk_note(uc);
    if (!bk_wd_in) return;
    bk_t_cut += 1;
    if (bk_log) (void)!write(2, "bk-log: a chunk cut short\n", 26);
    siglongjmp(bk_wd_jb, 1);
}
static __attribute__((noinline)) int64_t bk_wd_loop(int64_t n) {
    int64_t s = 0, done = 0, cut = 0;
    for (int64_t i = 0; i < n; i += 1) {
        if (sigsetjmp(bk_wd_jb, 1) == 0) {
            bk_wd_in = 1;
            bk_chunk((uint64_t)i);
            bk_wd_in = 0;
            done += 1;
        } else {
            bk_wd_in = 0;
            cut += 1;
        }
        if (i % 16 == 0) s += bk_call(i);
    }
    (void)done;
    (void)cut;
    return s;
}

/* The 2919 shapes' handler and helper context K. */
static sigjmp_buf bk_runner_jb, bk_co_jb;
static bk_fctx volatile bk_h_saved;
static bk_stack bk_h_st;
static bk_fctx bk_k_ctx;
static bk_stack bk_k_st;
static volatile int bk_k_target; /* 0 the runner, 1 the coroutine */

static void bk_k_fn(bk_transfer t) {
    bk_entered(&bk_h_st);
    bk_h_saved = t.fctx; /* the handler's point, saved by Boost's own assembly */
#if defined(BK_ASAN)
    __sanitizer_start_switch_fiber(NULL, bk_k_target ? bk_w[0].st.lo : bk_main_st.lo,
                                   bk_k_target ? bk_w[0].st.size : bk_main_st.size);
#endif
    siglongjmp(bk_k_target ? bk_co_jb : bk_runner_jb, 1);
}

static void bk_h_k(int sig, siginfo_t *si, void *uc) {
    (void)sig;
    (void)si;
    bk_note(uc);
    bk_transfer t = bk_switch(bk_k_ctx, NULL, bk_k_st, NULL);
    bk_backs += 1;
    bk_sched_ctx = t.fctx; /* whoever brought the handler back */
}

/* A preemption: the handler switches to the scheduler, and waits there. */
static void bk_h_preempt(int sig, siginfo_t *si, void *uc) {
    (void)sig;
    (void)si;
    bk_note(uc);
    if (bk_in_switch || !bk_in_worker) return;
    bk_preempts += 1;
    if (bk_in_malloc) bk_pre_malloc += 1;
    bk_transfer t = bk_switch(bk_sched_ctx, BK_PREEMPT, bk_sched_st, &bk_sched_st);
    bk_backs += 1;
    bk_sched_ctx = t.fctx;
    bk_in_switch = 0; /* the scheduler's switch that brought it back */
}

static int bk_q_lj;
static volatile uint64_t bk_q_calls;
static volatile int64_t bk_q_sum;

/* The scheduler's side of a preemption, after each switch into a coroutine:
 * the handler waits in Boost's save; the scheduler recovers by a local jump
 * (where the shape has one), calls the program, and brings the handler back. */
static bk_transfer bk_handlers_back(bk_transfer t) {
    while (t.data == BK_PREEMPT) {
        bk_fctx h = t.fctx;
        bk_stack hst = bk_alt_st.lo != NULL ? bk_alt_st : bk_cur->st;
        bk_in_switch = 0;
        if (bk_q_lj) {
            sigjmp_buf rec;
            if (sigsetjmp(rec, 1) == 0) siglongjmp(rec, 1);
        }
        bk_q_sum += bk_call((int64_t)bk_preempts);
        bk_q_calls += 1;
        bk_in_switch = 1;
        t = bk_switch(h, NULL, hst, &bk_sched_st);
        bk_in_switch = 0;
    }
    return t;
}

static int bk_install(int sig, void (*h)(int, siginfo_t *, void *), int alt) {
    if (alt) {
        if (bk_stack_new(&bk_alt_st, BK_STACK) != 0) return -1;
        stack_t ss;
        memset(&ss, 0, sizeof ss);
        ss.ss_sp = (void *)bk_alt_st.lo;
        ss.ss_size = bk_alt_st.size;
        if (sigaltstack(&ss, NULL) != 0) return -1;
    }
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = h;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_SIGINFO | SA_RESTART | (alt ? SA_ONSTACK : 0);
    return sigaction(sig, &sa, NULL);
}

/* The timer's interval for these cases: 1,000 microseconds of CPU time, where
 * the sitting ran 200. Under AddressSanitizer a handler and the jump it makes
 * back, with this runtime's hooks, can take longer than 200, and then each
 * tick lands inside the jump before it left (the jump restores a mask that
 * lets the signal through), so handlers nest on one stack until it
 * overflows: `ljback_own` 1 run of 10 sanitized on this Mac under
 * lane-route's runtime, as C would with any handler that slow. */
#define BK_TICK_US 1000

static int bk_timer(long usec) {
    struct itimerval it;
    memset(&it, 0, sizeof it);
    it.it_interval.tv_usec = (suseconds_t)usec;
    it.it_value.tv_usec = (suseconds_t)usec;
    return setitimer(ITIMER_PROF, &it, NULL);
}

static void bk_report(int64_t sched) {
    int64_t calls = 0, sum = 0, iters = 0, bad = 0;
    for (int k = 0; k < BK_NW; k += 1) {
        calls += bk_w[k].calls;
        sum += bk_w[k].sum;
        iters += bk_w[k].iters;
        bad += bk_w[k].bad;
    }
    int64_t want_iters = (int64_t)BK_NW * bk_iters;
    int64_t want_calls = (int64_t)BK_NW * ((bk_iters + bk_cb_every - 1) / bk_cb_every);
    if (bk_shape == BK_SWBACK_CARVE_LJ) want_iters = want_calls = 0; /* no coroutine runs */
    int ok = iters == want_iters && calls == want_calls && bad == 0 && sched >= 0;
    dprintf(1, "bk: coroutines' iterations %lld of %lld, calls %lld of %lld, bad bytes %lld, "
               "coroutines' calls sum %lld, scheduler's calls sum %lld, checks %s\n",
            (long long)iters, (long long)want_iters, (long long)calls, (long long)want_calls, (long long)bad,
            (long long)sum, (long long)sched, ok ? "true" : "false");
}

/* ---- the 2919 shapes ---- */

static void bk_a_fn(bk_transfer t) {
    bk_entered(&bk_sched_st);
    if (bk_main_st.lo == NULL) bk_main_st = bk_sched_st;
    bk_in_switch = 0;
    bk_in_worker = 1;
    bk_sched_ctx = t.fctx;
    raise(SIGUSR1);
    dprintf(1, "bk: the coroutine goes on after its signal\n");
    bk_in_worker = 0;
    bk_w[0].done = 1;
    bk_in_switch = 1;
    bk_switch(bk_sched_ctx, NULL, bk_sched_st, NULL);
    abort();
}

static void bk_c_fn(bk_transfer t) {
    bk_entered(&bk_sched_st);
    if (bk_main_st.lo == NULL) bk_main_st = bk_sched_st;
    bk_sched_ctx = t.fctx;
    if (sigsetjmp(bk_co_jb, 1) == 0) {
        bk_switch(bk_sched_ctx, NULL, bk_sched_st, NULL); /* yields, never resumed by a switch */
        abort();
    }
#if defined(BK_ASAN)
    __sanitizer_finish_switch_fiber(NULL, NULL, NULL);
#endif
    dprintf(1, "bk: the coroutine was jumped into; calls the program\n");
    int64_t got = bk_call(7);
    dprintf(1, "bk: cb(7) gave %lld while the handler waited; bringing it back\n", (long long)got);
    bk_switch(bk_h_saved, NULL, bk_h_st, NULL);
    abort();
}

static int64_t bk_shape_k(int target) {
    bk_k_target = target;
    if (bk_install(SIGUSR1, bk_h_k, 1) != 0) return -1;
    if (bk_stack_new(&bk_k_st, BK_STACK) != 0 || bk_stack_new(&bk_w[0].st, BK_STACK) != 0) return -1;
    bk_k_ctx = bk_make(bk_k_st, bk_k_fn);
    if (target == 0) {
        bk_fctx a = bk_make(bk_w[0].st, bk_a_fn);
        if (sigsetjmp(bk_runner_jb, 1) == 0) {
            bk_in_switch = 1;
            bk_switch(a, NULL, bk_w[0].st, NULL);
            dprintf(1, "bk: not reached\n");
            return -1;
        }
#if defined(BK_ASAN)
        __sanitizer_finish_switch_fiber(NULL, NULL, NULL);
#endif
        bk_in_switch = 0;
        dprintf(1, "bk: the runner was jumped into; calls the program\n");
        int64_t got = bk_call(8);
        dprintf(1, "bk: cb(8) gave %lld while the handler waited; bringing it back\n", (long long)got);
        bk_in_switch = 1;
        bk_switch(bk_h_saved, NULL, bk_h_st, NULL); /* the handler returns; the coroutine ends here */
        bk_in_switch = 0;
        dprintf(1, "bk: the coroutine ended; backs %llu\n", (unsigned long long)bk_backs);
        return got;
    }
    bk_fctx c = bk_make(bk_w[0].st, bk_c_fn);
    bk_switch(c, NULL, bk_w[0].st, NULL); /* the coroutine saves and yields */
    raise(SIGUSR1);
    dprintf(1, "bk: the runner goes on after its signal; backs %llu\n", (unsigned long long)bk_backs);
    return 1;
}

static int64_t bk_shape_sched(int alt, int lj) {
    bk_q_lj = lj;
    if (bk_install(SIGUSR1, bk_h_preempt, alt) != 0) return -1;
    if (bk_stack_new(&bk_w[0].st, BK_STACK) != 0) return -1;
    bk_fctx a = bk_make(bk_w[0].st, bk_a_fn);
    bk_cur = &bk_w[0];
    bk_in_switch = 1;
    bk_transfer t = bk_switch(a, NULL, bk_w[0].st, NULL);
    bk_in_switch = 0;
    t = bk_handlers_back(t);
    bk_cur = NULL;
    dprintf(1, "bk: the coroutine ended: preempts %llu, calls %llu, backs %llu\n", (unsigned long long)bk_preempts,
            (unsigned long long)bk_q_calls, (unsigned long long)bk_backs);
    return bk_q_sum;
}

/* ---- the entry ---- */

/* Whether the tick the shape is about has landed: a coroutine's chunk cut
 * short, a chunk cut short, a coroutine preempted, the handler's own
 * coroutine run, or any tick. For the `ljback` shapes a coroutine's chunk
 * alone: the scheduler's chunk runs on the thread's own stack, where this
 * runtime places the jump back and the program runs on, and a schedule whose
 * first cut was the scheduler's ended the tries there, with no handler ever
 * on a coroutine's stack. `ljback_own` then ran to its end, unrefused, in
 * about one run in twenty (defects d-lane-fakestack-3 and d-lane-spec2-1,
 * this Mac, 2026-11-30: each of the 6 such runs in 100 had cut the
 * scheduler's chunk once and no coroutine's), and `ljback_alt` ran right
 * without the landing it is about. */
static int bk_landed(void) {
    switch (bk_shape) {
    case BK_LJBACK_ALT:
    case BK_LJBACK_OWN: return bk_t_cut_co > 0;
    case BK_WD_MAIN_ALT:
    case BK_WD_MAIN_OWN: return bk_t_cut > 0;
    case BK_SWBACK_OWN:
    case BK_SWBACK_ALT:
    case BK_SWBACK_ALT_LJ:
    case BK_SWBACK_CARVE_LJ: return bk_tick_work_n > 0;
    case BK_Q_ALT_LJ:
    case BK_Q_ALT_NOLJ: return bk_preempts > 0;
    default: return bk_ticks > 0;
    }
}

static inline int64_t bk_run(int32_t shape, bk_cb_t cb) {
    bk_f = cb;
    bk_find_jump();
    bk_trace = 0;
    bk_log = 0;
    bk_shape = 0;
    const char *name = NULL;
    for (size_t i = 0; i < sizeof bk_names / sizeof bk_names[0]; i += 1) {
        if (bk_names[i].shape == shape) {
            bk_shape = shape;
            name = bk_names[i].name;
        }
    }
    if (bk_shape == 0) {
        dprintf(1, "bk: no shape %d\n", (int)shape);
        return -1;
    }
    dprintf(1, "bk: shape %s\n", name);
    int64_t got = 0;
    switch (bk_shape) {
    case BK_S_K_RUNNER_ALT: return bk_shape_k(0);
    case BK_S_K_CO_ALT: return bk_shape_k(1);
    case BK_S_SCHED_ALT: return bk_shape_sched(1, 1);
    case BK_S_SCHED_ALT_NOLJ: return bk_shape_sched(1, 0);
    case BK_S_SCHED_OWN: return bk_shape_sched(0, 1);
    default: break;
    }
    if (bk_shape == BK_WD_MAIN_ALT || bk_shape == BK_WD_MAIN_OWN) {
        if (bk_install(SIGPROF, bk_h_wd, bk_shape == BK_WD_MAIN_ALT) != 0 || bk_timer(BK_TICK_US) != 0) return -1;
        for (int tries = 0; tries < BK_TRIES; tries += 1) {
            got = bk_wd_loop(bk_iters / 4);
            if (bk_landed()) break;
        }
        bk_timer(0);
        dprintf(1, "bk: the watchdog cut a chunk short: %s\n", bk_landed() ? "true" : "false");
        return got;
    }
    int alt = bk_shape == BK_RET_ALT || bk_shape == BK_LJBACK_ALT || bk_shape == BK_SWBACK_ALT ||
              bk_shape == BK_SWBACK_ALT_LJ || bk_shape == BK_Q_ALT_LJ || bk_shape == BK_Q_ALT_NOLJ;
    void (*h)(int, siginfo_t *, void *) = bk_h_ret;
    if (bk_shape == BK_LJBACK_ALT || bk_shape == BK_LJBACK_OWN) h = bk_h_ljback;
    if (bk_shape >= BK_SWBACK_OWN && bk_shape <= BK_SWBACK_CARVE_LJ) h = bk_h_swback;
    if (bk_shape == BK_Q_ALT_LJ || bk_shape == BK_Q_ALT_NOLJ) {
        h = bk_h_preempt;
        bk_q_lj = bk_shape == BK_Q_ALT_LJ;
    }
    _Alignas(16) char carve[BK_STACK];
    if (bk_shape >= BK_SWBACK_OWN && bk_shape <= BK_SWBACK_CARVE_LJ) {
        if (bk_shape == BK_SWBACK_CARVE_LJ) {
            bk_tick_st.lo = carve;
            bk_tick_st.size = sizeof carve;
        } else if (bk_stack_new(&bk_tick_st, BK_STACK) != 0) {
            return -1;
        }
        bk_tick_ctx = bk_make(bk_tick_st, bk_tick_fn);
    }
    if (bk_install(SIGPROF, h, alt) != 0 || bk_timer(BK_TICK_US) != 0) return -1;
    for (int tries = 0; tries < BK_TRIES; tries += 1) {
        if (bk_shape == BK_SWBACK_CARVE_LJ) {
            /* the scheduler's own loop alone, on the thread's stack below `carve` */
            int64_t s = 0;
            for (int64_t i = 0; i < bk_iters * 8; i += 1) {
                bk_in_malloc = 1;
                void *p = malloc(16 + (size_t)(i % 4000));
                bk_in_malloc = 0;
                memset(p, 1, 16);
                bk_in_malloc = 1;
                free(p);
                bk_in_malloc = 0;
                if (i % 64 == 0) s += bk_call(i);
            }
            got = s;
        } else {
            got = bk_schedule();
        }
        if (bk_landed()) break;
    }
    bk_timer(0);
    __asm__ volatile("" ::"r"(carve) : "memory");
    bk_report(got);
    if (bk_shape >= BK_SWBACK_OWN && bk_shape <= BK_SWBACK_CARVE_LJ) {
        dprintf(1, "bk: the handler's own coroutine ran and switched back: %s\n", bk_landed() ? "true" : "false");
    } else {
        dprintf(1, "bk: a tick landed where the shape needs one: %s\n", bk_landed() ? "true" : "false");
    }
    return got;
}
