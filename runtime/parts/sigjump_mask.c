/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sigjump_mask.c — the signal mask a context keeps, where the C
 * library's own context functions keep none (defect 3368; design.md §1.12).
 * Needs `sigjump.c` before it; `sigjump_decode.c`'s constructor measures, and
 * `sigjump_save.c`'s wrappers add what was measured missing.
 *
 * POSIX has `getcontext` save the thread's signal mask into the context's
 * `uc_sigmask`, `setcontext` load it, and `swapcontext` do both, saving the
 * mask into the context it leaves and loading the one it enters. glibc's do.
 * musl defines none of the four (`sigjump.c`), and Alpine gives them in two
 * libraries: `libucontext_posix.so.1`, whose `getcontext`, `setcontext` and
 * `swapcontext` call `sigprocmask` on `uc_sigmask` and then branch to
 * libucontext's own, and `libucontext.so.1`, whose own are loads and stores of
 * registers alone, with no system call and no call out (`llvm-objdump` of
 * libucontext 1.5.2 in Alpine 3.25 arm64, 2026-12-22). A probe with no
 * runtime in its process (lane dt-musl, the same day) read it so: with
 * `libucontext.so.1` its `getcontext` left a filled `uc_sigmask` filled and
 * an empty one empty, its `setcontext` left the thread's mask {SIGUSR1} where
 * the context held {SIGUSR2}, its `swapcontext` did neither; with
 * `libucontext_posix.so.1` each did what POSIX says. Where the process held
 * the first, a handler left by `setcontext` kept its own signal blocked and
 * lost every later one (three cases in `tests/golden/run/`), and a signal held
 * blocked around a switch never ran inside it, so a handler switching to the
 * context an interrupted switch was loading was never refused (defect 2871's
 * case on an alternate stack). This runtime's own advice, the stop
 * `sigguard.c` makes there, says to keep the signal blocked in the
 * `uc_sigmask` of a context given to `makecontext`: advice that holds only
 * where a switch loads the mask.
 *
 * So before `main` each of the three is ASKED what it does, never named by
 * the library it comes from: `getcontext` given a context whose `uc_sigmask`
 * holds every signal the thread's mask lacks and none it holds, which one
 * call decides; `swapcontext`'s save half the same, on a trip to a context
 * made on a stack mapped for it; and `setcontext`, back from that trip, given
 * the thread's mask and one signal it leaves open, a signal only ever ADDED to
 * the mask, so no signal is opened that was blocked. Where one does not, this
 * runtime's wrapper does it, at the moment `libucontext_posix.so.1` does:
 * `getcontext`'s save before the C library's own takes the registers,
 * `setcontext`'s load and `swapcontext`'s save and load right before the C
 * library's own call, after the wrapper's notes, so a signal the load opens
 * runs inside the switch the wrapper noted, as with a C library that loads it
 * (defect 2871's rule). A failed `pthread_sigmask` returns -1 with its error
 * in `errno`, the switch not made, as `libucontext_posix.so.1` returns it.
 *
 * Measured once per process, by the first of the three wrappers to run, once
 * it has found the C library's own and before it begins its switch or tells
 * the sanitizer of one, or by `sigjump_decode.c`'s constructor, whichever
 * comes first: a shared library's constructor runs before this runtime's, and
 * a context it saved there with no mask, loaded after `main` by a wrapper that
 * loads one, would open whatever its `uc_sigmask` held. Each measurement
 * restores the thread's mask as it found it, so a constructor that blocked
 * signals before it keeps them blocked; and two threads measuring at once each
 * measure their own mask with their own contexts and write the same answer,
 * the trip's pointer their own (`_Thread_local`, given back after, so a
 * handler's measurement inside the trip of the thread it interrupted leaves
 * that one's). Where a part cannot be measured: `setcontext`'s load is added
 * (a second load of the same mask changes nothing), and `swapcontext`'s is
 * not, since a wrapper that loaded the target's mask before a C library that
 * saves it would save the target's mask in place of the thread's. A
 * `swapcontext` that saves the mask and does not load it, which no library
 * measured here is, is left as it is; and a call of a library's own names,
 * `libucontext_setcontext` and the rest, reaches no wrapper of this runtime's. */

#if !defined(_WIN32) && !defined(__APPLE__)

/* What the wrappers add, a bit for each function measured not to do it, and
 * `HERO_CTX_MASK_KNOWN` once measured. */
#define HERO_CTX_MASK_GET 1
#define HERO_CTX_MASK_SET 2
#define HERO_CTX_MASK_SWAP 4
#define HERO_CTX_MASK_KNOWN 8

/* 0 until the first measurement ends, then its answer, with a release. */
static _Atomic int hero_ctx_mask_adds = 0;

/* Below, after the measurement: measures where nothing is known yet. */
static void hero_ctx_mask_ready(void);

static bool hero_ctx_mask_adds_for(int bit) {
    hero_ctx_mask_ready();
    return (atomic_load_explicit(&hero_ctx_mask_adds, memory_order_acquire) & bit) != 0;
}

/* `pthread_sigmask`'s answer, as `sigprocmask` gives it: 0, or -1 with the
 * error in `errno`. Async-signal-safe. */
static int hero_ctx_mask_call(int how, const sigset_t *set, sigset_t *old) {
    int e = pthread_sigmask(how, set, old);
    if (e == 0) return 0;
    errno = e;
    return -1;
}

/* `getcontext`'s part, where its C library's own saves no mask. */
__attribute__((no_sanitize("address"))) static int hero_ctx_mask_save(ucontext_t *ucp) {
    if (!hero_ctx_mask_adds_for(HERO_CTX_MASK_GET)) return 0;
    return hero_ctx_mask_call(SIG_SETMASK, NULL, &ucp->uc_sigmask);
}

/* `setcontext`'s part, where its C library's own loads no mask. */
__attribute__((no_sanitize("address"))) static int hero_ctx_mask_load(const ucontext_t *ucp) {
    if (!hero_ctx_mask_adds_for(HERO_CTX_MASK_SET)) return 0;
    return hero_ctx_mask_call(SIG_SETMASK, &ucp->uc_sigmask, NULL);
}

/* `swapcontext`'s part, where its C library's own saves no mask: the
 * thread's into the context left, the entered one's loaded, in one call. */
__attribute__((no_sanitize("address"))) static int hero_ctx_mask_trade(ucontext_t *oucp, const ucontext_t *ucp) {
    if (!hero_ctx_mask_adds_for(HERO_CTX_MASK_SWAP)) return 0;
    return hero_ctx_mask_call(SIG_SETMASK, &ucp->uc_sigmask, &oucp->uc_sigmask);
}

/* THE MEASUREMENT. Whether `a` holds exactly the signals `m` holds, of every
 * signal number. */
__attribute__((no_sanitize("address"))) static bool hero_ctx_mask_same(const sigset_t *a, const sigset_t *m) {
    for (int s = 1; s < NSIG; s += 1) {
        if (sigismember(a, s) != sigismember(m, s)) return false;
    }
    return true;
}

/* Every signal `sigaddset` takes that `m` lacks, and none it holds: a mask
 * that differs from `m` at every signal a context can hold, so a function
 * that leaves it as it found it is never read as having saved `m`. */
static void hero_ctx_mask_other(const sigset_t *m, sigset_t *out) {
    sigemptyset(out);
    for (int s = 1; s < NSIG; s += 1) {
        if (sigismember(m, s) == 0) (void)sigaddset(out, s);
    }
}

/* A signal `m` leaves open that is never a fault's, so blocking it a moment
 * only delays it; 0 where `m` blocks them all. */
static int hero_ctx_mask_open_one(const sigset_t *m) {
    const int asks[] = {SIGUSR1, SIGUSR2, SIGWINCH, SIGURG, SIGCHLD};
    for (size_t i = 0; i < sizeof asks / sizeof asks[0]; i += 1) {
        if (sigismember(m, asks[i]) == 0) return asks[i];
    }
    for (int s = SIGRTMIN; s <= SIGRTMAX; s += 1) {
        if (sigismember(m, s) == 0) return s;
    }
    return 0;
}

/* The trip: from the measuring frame, by the C library's `swapcontext`, to a
 * context its `makecontext` made, which reads the save half and comes back by
 * its `setcontext`, loading the thread's mask and one signal more. */
typedef struct HeroCtxMaskTrip {
    ucontext_t from;
    ucontext_t to;
    sigset_t held;
    sigset_t more;
    bool saved;
} HeroCtxMaskTrip;

static _Thread_local HeroCtxMaskTrip *hero_ctx_mask_trip = NULL;

__attribute__((no_sanitize("address"), noreturn)) static void hero_ctx_mask_there(void) {
    HeroCtxMaskTrip *t = hero_ctx_mask_trip;
    t->saved = hero_ctx_mask_same(&t->from.uc_sigmask, &t->held);
    t->from.uc_sigmask = t->more;
    atomic_load_explicit(&hero_ctx_real_set, memory_order_relaxed)(&t->from);
    __builtin_trap();
}

/* The answer for this process: the bits to add, `HERO_CTX_MASK_KNOWN` with
 * them. Every function it calls is the C library's own, never a wrapper. */
__attribute__((noinline, no_sanitize("address"))) static int hero_ctx_mask_measure(void) {
    hero_ctx_get_fn get = atomic_load_explicit(&hero_ctx_real_get, memory_order_relaxed);
    hero_ctx_swap_fn swap = atomic_load_explicit(&hero_ctx_real_swap, memory_order_relaxed);
    hero_ctx_make_fn make = atomic_load_explicit(&hero_ctx_real_make, memory_order_relaxed);
    hero_ctx_set_fn set = atomic_load_explicit(&hero_ctx_real_set, memory_order_relaxed);
    int adds = HERO_CTX_MASK_KNOWN | HERO_CTX_MASK_SET;
    /* No `getcontext`: every wrapper stops where it is called, and nothing is
     * asked, so a process holding no context functions pays nothing. */
    if (get == NULL) return adds;
    HeroCtxMaskTrip t;
    memset(&t, 0, sizeof t);
    if (pthread_sigmask(SIG_SETMASK, NULL, &t.held) != 0) return adds;
    sigset_t other;
    hero_ctx_mask_other(&t.held, &other);
    /* One `getcontext` both answers for its save and is the context the trip
     * is made from: `makecontext` keeps the mask, which is written after. */
    t.to.uc_sigmask = other;
    if (get(&t.to) != 0) return adds;
    if (!hero_ctx_mask_same(&t.to.uc_sigmask, &t.held)) adds |= HERO_CTX_MASK_GET;
    if (swap == NULL || make == NULL || set == NULL) return adds;
    size_t size = (size_t)64 << 10;
    char *stack = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (stack == MAP_FAILED) return adds;
    int open = hero_ctx_mask_open_one(&t.held);
    t.more = t.held;
    if (open != 0) (void)sigaddset(&t.more, open);
    t.to.uc_stack.ss_sp = stack;
    t.to.uc_stack.ss_size = size;
    t.to.uc_link = NULL;
    make(&t.to, hero_ctx_mask_there, 0);
    t.to.uc_sigmask = t.held;
    t.from.uc_sigmask = other;
    HeroCtxMaskTrip *outer = hero_ctx_mask_trip;
    hero_ctx_mask_trip = &t;
    if (swap(&t.from, &t.to) == 0) {
        sigset_t left;
        if (hero_ctx_mask_call(SIG_SETMASK, &t.held, &left) == 0 && open != 0 && sigismember(&left, open) == 1) {
            adds &= ~HERO_CTX_MASK_SET;
        }
        if (!t.saved) adds |= HERO_CTX_MASK_SWAP;
    }
    hero_ctx_mask_trip = outer;
    munmap(stack, size);
    return adds;
}

static void hero_ctx_mask_ready(void) {
    if (atomic_load_explicit(&hero_ctx_mask_adds, memory_order_acquire) != 0) return;
    hero_jmp_find();
    atomic_store_explicit(&hero_ctx_mask_adds, hero_ctx_mask_measure(), memory_order_release);
}

#endif
