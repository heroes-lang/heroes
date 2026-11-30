/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sigfiber.c — under AddressSanitizer, the stack every switch and jump
 * this runtime sees lands on, told to the sanitizer, and the switches a
 * program's C tells it itself seen (defect 2896, route (a'), decided
 * 2026-11-28 by the batch's default; design.md §1.12). On both routes, after
 * `parts/rebind_image.c`: the wrappers of `parts/sigjump_save.c`,
 * `parts/sigjump_make.c` and `parts/rebind_jump.c` call it, declared there.
 * Without the sanitizer every function here is empty.
 *
 * WHY. Clang's instrumentation calls `__asan_handle_no_return` before every
 * call of a function that does not return, a program's own `longjmp`
 * included, and the sanitizer then clears the shadow from the stack pointer
 * to the top of the stack it believes the thread runs on. A coroutine's
 * stack, which nothing told it of, is not that stack: the sanitizer clears
 * nothing and writes *WARNING: ASan is ignoring requested
 * __asan_handle_no_return ... False positive error reports may follow* into
 * a correct program's stderr (`kp_1`, `hj`: a coroutine on a heap stack
 * leaving its own frames by a jump). No rewrite of the runtime's stands
 * between that call and the program.
 *
 * WHAT IS TOLD. At each switch and jump the runtime's wrappers see,
 * `swapcontext` (its target, then its own frame's stack once it returns),
 * `setcontext` (and its own frame's again where it returns, refused), the
 * jumps of the setjmp family and a coroutine's end (`hero_ctx_end`,
 * `hero_rebind_ctx_ended`), the stack the target lies on, as rule 4 reads it
 * (`hero_sig_target_range`): a range `makecontext` was handed while it may
 * hold a coroutine's frames, a stack of the runtime's own a callback runs on
 * (`parts/cbstack.c`), the thread's own stack as the sanitizer itself knew it,
 * the alternate stack; and where the target's stack is unknown, the thread's
 * own, which is what the sanitizer believed before this file. It is told as
 * `__sanitizer_start_switch_fiber` and `__sanitizer_finish_switch_fiber` back
 * to back, every signal blocked between them (a handler's own switch told
 * between the two is a start inside a start, which the sanitizer stops the
 * process for), the thread's fake frames kept as they were; a stack told last
 * is not told again. At the program's end the thread's own stack is told again
 * (`hero_fiber_at_exit`), so LeakSanitizer, which scans the stack it was told
 * last (by the sanitizer's design, as this lane read it, unrun apart), scans
 * the one holding the program's frames: a coroutine ending the program by
 * `exit` on its own heap stack read no leak in Linux arm64
 * (`run/fixedbugs-2896-a-coroutine-...-ends-the-program-there-...`).
 *
 * THE PROGRAM'S OWN SWITCHES. A coroutine library tells the sanitizer of its
 * own fibres, as the sanitizer asks of any C program, by the same two calls,
 * around its `swapcontext`; the runtime's pair inside the program's is a
 * second start, *ERROR: starting fiber switch while in fiber switch*, exit 1
 * (13 cases of the `coroutine` family, lane sig-family-3's measurement), and
 * the sanitizer offers no call that says a switch is open. So the runtime
 * stands between the program and the two calls as it stands between the
 * program and `swapcontext`: on Darwin a rewritten slot (`rebind_image.c`'s
 * table, every image this route rewrites), on Linux the link's
 * `--wrap=__sanitizer_start_switch_fiber` and its twin (`cli/link_flags.hero`,
 * `sanitized_words`), the sanitizer's runtime being linked whole into the
 * executable there, where a definition of the runtime's would be a second
 * one. The runtime's own calls of them (the door's, `parts/cbstack.c`) reach
 * the same wrappers. A switch the program begins marks the thread
 * (`fiber_open`) until it finishes, and the runtime tells nothing meanwhile;
 * the stack it told is the runtime's last told from then on.
 *
 * WHAT IT DOES NOT REACH, said: a switch or a jump the runtime never sees (an
 * inline `__builtin_longjmp`, the program's own assembly), after which the
 * sanitizer keeps the stack told last until the next one it sees, or the
 * next callback C calls, whose entry tells the stack C called it on
 * (`parts/cbstack.c`'s `hero_cb_d_landed`, defect d-lane-sigdoor-1); on Linux,
 * a shared library's own call of the two, which binds the sanitizer's
 * definition in the executable directly, a call through a pointer `dlsym`
 * gave (`parts/siglookup.c` answers the C library's names alone), and a link
 * without the two words (the runtime then calls the sanitizer's own and sees
 * no switch of the program's: a pair of the program's around a switch the
 * runtime tells is a start inside a start, as before this file); a stack
 * nobody told the runtime of, which is told as the thread's own; and a thread
 * that ends while the sanitizer holds a coroutine's stack for it, whose own
 * stack's shadow the sanitizer then leaves as it was (that it clears a new
 * thread's whole stack as the thread begins, so nothing stale is read there,
 * is the sanitizer's design as this lane read it: unrun). */

#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)

#if defined(HERO_SIG_ASAN)

typedef void (*hero_fiber_start_fn)(void **, const void *, size_t);
typedef void (*hero_fiber_finish_fn)(void *, const void **, size_t *);

#if defined(HERO_SIG_WRAPS)
#define HERO_FIBER_OWN() hero_sig_own()
#define HERO_FIBER_STACK(own, t, lo, hi) hero_sig_target_range(own, t, lo, hi)

/* The sanitizer's own two, where the link wraps them (`__real_` names the
 * sanitizer's definition then), or NULL where it does not, and then the names
 * themselves reach the sanitizer's own. */
extern void __real___sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size)
    __attribute__((weak));
extern void __real___sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old)
    __attribute__((weak));
void __sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size);
void __sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old);

static hero_fiber_start_fn hero_fiber_real_start(void) {
    return __real___sanitizer_start_switch_fiber != NULL ? __real___sanitizer_start_switch_fiber
                                                         : __sanitizer_start_switch_fiber;
}

static hero_fiber_finish_fn hero_fiber_real_finish(void) {
    return __real___sanitizer_finish_switch_fiber != NULL ? __real___sanitizer_finish_switch_fiber
                                                          : __sanitizer_finish_switch_fiber;
}
#else
#define HERO_FIBER_OWN() hero_rebind_own()
#define HERO_FIBER_STACK(own, t, lo, hi) hero_rebind_target_range(own, t, lo, hi)

/* The sanitizer's own two, taken before `main` by the C library's `dlsym`,
 * before any slot is rewritten (`hero_fiber_found`, called from
 * `hero_rebind_start`). */
static _Atomic(hero_fiber_start_fn) hero_fiber_start_real = NULL;
static _Atomic(hero_fiber_finish_fn) hero_fiber_finish_real = NULL;

static void hero_fiber_found(void) {
    atomic_store(&hero_fiber_start_real, (hero_fiber_start_fn)dlsym(RTLD_DEFAULT, "__sanitizer_start_switch_fiber"));
    atomic_store(&hero_fiber_finish_real, (hero_fiber_finish_fn)dlsym(RTLD_DEFAULT, "__sanitizer_finish_switch_fiber"));
}

static hero_fiber_start_fn hero_fiber_real_start(void) {
    return atomic_load_explicit(&hero_fiber_start_real, memory_order_relaxed);
}

static hero_fiber_finish_fn hero_fiber_real_finish(void) {
    return atomic_load_explicit(&hero_fiber_finish_real, memory_order_relaxed);
}
#endif

/* The stack `[lo, hi)` told to the sanitizer as the one this thread runs on
 * now, where it is not the one told last and no switch of the program's is
 * open; every signal blocked from the start to the record of what was told.
 * The first switch told on a thread gives the sanitizer's own extent of the
 * thread's stack. */
static void hero_fiber_tell(HeroSignalStack *own, uintptr_t lo, uintptr_t hi) {
    if (own == NULL || own->fiber_open || hi <= lo || (own->fiber_lo == lo && own->fiber_hi == hi)) return;
    hero_fiber_start_fn start = hero_fiber_real_start();
    hero_fiber_finish_fn finish = hero_fiber_real_finish();
    if (start == NULL || finish == NULL) return;
    sigset_t all, was;
    sigfillset(&all);
    if (pthread_sigmask(SIG_SETMASK, &all, &was) != 0) return;
    void *fake = NULL;
    const void *old_lo = NULL;
    size_t old_size = 0;
    start(&fake, (const void *)lo, (size_t)(hi - lo));
    finish(fake, &old_lo, &old_size);
    if (!own->fiber_known) {
        own->fiber_own_lo = (uintptr_t)old_lo;
        own->fiber_own_hi = (uintptr_t)old_lo + old_size;
        own->fiber_known = 1;
    }
    own->fiber_lo = lo;
    own->fiber_hi = hi;
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* The thread's own stack, as the sanitizer knew it, told again; nothing
 * where no switch was ever told on this thread, the sanitizer holding it
 * still. */
static void hero_fiber_tell_own(HeroSignalStack *own) {
    if (own != NULL && own->fiber_known) hero_fiber_tell(own, own->fiber_own_lo, own->fiber_own_hi);
}

/* The stack the stack pointer `t` lies on told, rule 4's reading (0, or a
 * stack this runtime does not know: the thread's own). A target on the stack
 * told last is told nothing and looked up nowhere, a swap's return into its
 * own frame among them; the stacks of the runtime's own a callback runs on
 * are asked last, being mapped apart from every stack rule 4 reads (their
 * registry is 8,192 slots, and asked first at every switch it cost a coroutine
 * ping-pong under `--sanitize` 187 s for 1,000,000 round trips and as many
 * jumps where the runtime before this file took 21 s, Linux arm64, measured). */
static bool hero_fiber_aim(HeroSignalStack *own, uintptr_t t, uintptr_t *lo, uintptr_t *hi) {
    if (own == NULL || own->fiber_open) return false;
    if (t != 0 && own->fiber_hi > own->fiber_lo && t - 1 >= own->fiber_lo && t - 1 < own->fiber_hi) return false;
    if (t != 0 && HERO_FIBER_STACK(own, t, lo, hi)) {
        if (*lo != own->lo || *hi != own->hi) return true;
    } else if (t != 0 && hero_cb_bounds_of(t - 1, lo, hi)) {
        return true;
    }
    /* The thread's own, as the sanitizer knew it; nothing where no switch was
     * ever told on this thread, the sanitizer holding it still. */
    if (!own->fiber_known) return false;
    *lo = own->fiber_own_lo;
    *hi = own->fiber_own_hi;
    return true;
}

static void hero_fiber_jump(uintptr_t t) {
    HeroSignalStack *own = HERO_FIBER_OWN();
    uintptr_t lo = 0, hi = 0;
    if (hero_fiber_aim(own, t, &lo, &hi)) hero_fiber_tell(own, lo, hi);
}

/* The stack the caller's frame lies on told: a wrapper whose switch has come
 * back to it, which a switch this runtime never saw may have made. */
__attribute__((noinline)) static void hero_fiber_here(void) {
    hero_fiber_jump((uintptr_t)__builtin_frame_address(0) + 1);
}

/* A JUMP OF THE SETJMP FAMILY MADE FROM THE STACK IT LANDS ON (defect
 * d-lane-route-1). The C library's `siglongjmp` gives the thread its saved
 * mask back and then moves the stack pointer, so a signal held since its
 * handler began (the watchdog's next alarm) is taken between the two, its
 * handler running on the stack the jump leaves; told the stack it lands on
 * before the jump, as a jump was until then, the sanitizer read that
 * handler's own `__asan_handle_no_return` against the other stack, *ASan is
 * ignoring requested __asan_handle_no_return ... stack type: default*, in a
 * correct program's stderr (lane route-sig's instrument, Linux arm64
 * `--sanitize`: the handler on a callback's runtime stack, the sanitizer told
 * the thread's own, the signal taken at `pthread_sigmask` inside the C
 * library's jump, the warning's `bottom` that handler's page). And a handler
 * taken there nests below the one jumping: from an alternate stack, where the
 * sanitizer's clearing made each jump outlast the alarm's period, every jump
 * took the next alarm there, the handlers nested to the alternate stack's
 * lowest byte and past it (the instrument again: the kernel reading the last
 * handler's stack pointer below the stack, *stack type: default*). So where the
 * landing is on another stack this runtime knows, the jump leaves first: every
 * signal but a fault's held, the stack pointer moved onto the stack it lands
 * on, below the landing, where nothing lives once the jump is made (its shadow
 * cleared, as a jump's leaving is), the stack told there where the sanitizer
 * names another, the mask given back, and the C library's own jump made from
 * there; a signal taken anywhere in it runs on the stack the jump lands on,
 * where the sanitizer was told, the stack it left abandoned whole. Where the
 * jump is made from that stack already it is told and made as before, and so
 * where too little of it lies below the landing. Not reached,
 * said: a `setcontext` or a `swapcontext`, whose context the C library loads
 * the same way (its mask, then its stack pointer) and whose saving half a
 * move cannot make; unrun. */
typedef void (*hero_fiber_real_fn)(void *, int);
#define HERO_FIBER_GAP ((uintptr_t)256)
#define HERO_FIBER_ROOM ((uintptr_t)32 << 10)
#define HERO_FIBER_CLEAR ((uintptr_t)64 << 10)
#define HERO_FIBER_FRAME ((uintptr_t)2048)
typedef struct {
    HeroSignalStack *own;
    hero_fiber_real_fn real;
    void *env;
    int val;
    bool tell;
    uintptr_t lo;
    uintptr_t hi;
    sigset_t was;
} HeroFiberLeap;

/* `fn(arg)` called with the stack pointer at `sp`, no frame record above it;
 * `fn` never returns. */
void hero_fiber_on(uintptr_t sp, HeroFiberLeap *arg, void (*fn)(HeroFiberLeap *));
#if defined(__APPLE__)
#define HERO_FIBER_SYM "_hero_fiber_on"
#else
#define HERO_FIBER_SYM "hero_fiber_on"
#endif
#if defined(__APPLE__)
#define HERO_FIBER_HIDE ".private_extern " HERO_FIBER_SYM "\n"
#else
#define HERO_FIBER_HIDE ".hidden " HERO_FIBER_SYM "\n"
#endif
#if defined(__aarch64__)
__asm__(".text\n.p2align 2\n.globl " HERO_FIBER_SYM "\n" HERO_FIBER_HIDE HERO_FIBER_SYM ":\n"
        "mov sp, x0\n"
        "mov x29, xzr\n"
        "mov x30, xzr\n"
        "mov x0, x1\n"
        "br x2\n");
#elif defined(__x86_64__)
__asm__(".text\n.p2align 4\n.globl " HERO_FIBER_SYM "\n" HERO_FIBER_HIDE HERO_FIBER_SYM ":\n"
        "movq %rdi, %rsp\n"
        "xorl %ebp, %ebp\n"
        "movq %rsi, %rdi\n"
        "pushq $0\n"
        "jmpq *%rdx\n");
#else
#error "a jump is moved onto the stack it lands on on AArch64 and x86-64 alone"
#endif

/* On the stack the jump lands on. THE MOVE'S RECORD IS COPIED INTO THIS FRAME
 * BEFORE THE MASK IS GIVEN BACK (defect d-lane-sigjudge-1): it lies in
 * `hero_fiber_leap`'s frame on the stack the jump left, and on Linux, whose
 * kernel reads "on the alternate stack" from the stack pointer, a signal let
 * in by the give-back is delivered at the alternate stack's top, over that
 * frame. Read there after the give-back, the record read the jump's function
 * as null where a second alarm's handler had returned in between (Linux arm64
 * `--sanitize -O0`, lane sigjudge's
 * `run/fixedbugs-a-handler-returning-inside-a-watchdogs-jump-off-...`: 4 runs
 * of 30, ASan's SEGV at pc 0 called from here; a probe comparing the record
 * across the give-back told it changed in exactly its 5 failing runs of 30;
 * copied first, 30 of 30). */
__attribute__((noreturn, no_sanitize("address"))) static void hero_fiber_landed(HeroFiberLeap *from) {
    HeroFiberLeap l;
    memcpy(&l, from, sizeof l);
    if (l.tell) hero_fiber_tell(l.own, l.lo, l.hi);
    pthread_sigmask(SIG_SETMASK, &l.was, NULL);
    l.real(l.env, l.val);
    __builtin_unreachable();
}

__attribute__((noreturn, noinline, no_sanitize("address"))) static void hero_fiber_leap(hero_fiber_real_fn real,
                                                                                       void *env, int val,
                                                                                       uintptr_t t) {
    HeroFiberLeap l;
    sigset_t all;
    /* This frame is not instrumented, and the C library's mask calls, which
     * the sanitizer reads, write its bytes: the shadow of its frame and below
     * cleared, whatever a frame left there. */
    uintptr_t here = (uintptr_t)__builtin_frame_address(0);
    __asan_unpoison_memory_region((const void *)(here - HERO_FIBER_FRAME), (size_t)HERO_FIBER_FRAME);
    l.own = HERO_FIBER_OWN();
    l.real = real;
    l.env = env;
    l.val = val;
    l.lo = 0;
    l.hi = 0;
    l.tell = hero_fiber_aim(l.own, t, &l.lo, &l.hi);
    if (!l.tell && (l.own == NULL || l.own->fiber_open || t == 0 ||
                    (!HERO_FIBER_STACK(l.own, t, &l.lo, &l.hi) && !hero_cb_bounds_of(t - 1, &l.lo, &l.hi)))) {
        real(env, val);
        __builtin_unreachable();
    }
    uintptr_t at = (t - HERO_FIBER_GAP) & ~(uintptr_t)15;
    if ((here >= l.lo && here < l.hi) || t - 1 < l.lo || t > l.hi || at < l.lo || at - l.lo < HERO_FIBER_ROOM) {
        if (l.tell) hero_fiber_tell(l.own, l.lo, l.hi);
        real(env, val);
        __builtin_unreachable();
    }
    sigfillset(&all);
    sigdelset(&all, SIGSEGV);
    sigdelset(&all, SIGBUS);
    sigdelset(&all, SIGILL);
    sigdelset(&all, SIGFPE);
    sigdelset(&all, SIGTRAP);
    pthread_sigmask(SIG_SETMASK, &all, &l.was);
    uintptr_t from = at - l.lo > HERO_FIBER_CLEAR ? at - HERO_FIBER_CLEAR : l.lo;
    __asan_unpoison_memory_region((const void *)from, (size_t)(t - from));
    hero_fiber_on(at, &l, hero_fiber_landed);
    __builtin_unreachable();
}

/* THE PROGRAM'S TWO, which the link (Linux) or the rewritten slots (Darwin)
 * send here: the sanitizer's own called with the program's words, the thread
 * marked while the switch is open, and the stack the program named recorded
 * as told once it finishes. A thread nothing claimed has no record, and the
 * runtime tells nothing there. */
static void hero_fiber_start(void **fake_stack_save, const void *bottom, size_t size) {
    HeroSignalStack *own = HERO_FIBER_OWN();
    if (own != NULL) {
        own->fiber_open = 1;
        own->fiber_lo = (uintptr_t)bottom;
        own->fiber_hi = (uintptr_t)bottom + size;
    }
    hero_fiber_real_start()(fake_stack_save, bottom, size);
}

static void hero_fiber_finish(void *fake_stack_save, const void **bottom_old, size_t *size_old) {
    const void *old_lo = NULL;
    size_t old_size = 0;
    hero_fiber_real_finish()(fake_stack_save, &old_lo, &old_size);
    HeroSignalStack *own = HERO_FIBER_OWN();
    if (own != NULL) {
        if (!own->fiber_known) {
            own->fiber_own_lo = (uintptr_t)old_lo;
            own->fiber_own_hi = (uintptr_t)old_lo + old_size;
            own->fiber_known = 1;
        }
        own->fiber_open = 0;
    }
    if (bottom_old != NULL) *bottom_old = old_lo;
    if (size_old != NULL) *size_old = old_size;
}

#if defined(HERO_SIG_WRAPS)
void __wrap___sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size);
void __wrap___sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size) {
    hero_fiber_start(fake_stack_save, bottom, size);
}

void __wrap___sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old);
void __wrap___sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old) {
    hero_fiber_finish(fake_stack_save, bottom_old, size_old);
}
#endif

/* At the program's end, the thread's own stack told again where a
 * coroutine's was told last, before LeakSanitizer's own check, which the
 * sanitizer registered before any constructor of the program's ran. */
static void hero_fiber_at_exit(void) { hero_fiber_tell_own(HERO_FIBER_OWN()); }

__attribute__((constructor)) static void hero_fiber_arm(void) { atexit(hero_fiber_at_exit); }

#else

static void hero_fiber_jump(uintptr_t t) { (void)t; }
static void hero_fiber_here(void) {}
typedef void (*hero_fiber_real_fn)(void *, int);
static _Noreturn void hero_fiber_leap(hero_fiber_real_fn real, void *env, int val, uintptr_t t) {
    (void)t;
    real(env, val);
    __builtin_unreachable();
}

#endif

#endif
