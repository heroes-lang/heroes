/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sighops.c — what a thread does to the handlers of C's it is inside, and
 * to those another thread is inside, the same on both routes (defect 3539,
 * 2026-12-27; design.md §1.12 and §4.19). The handlers are the process's, one
 * table (`parts/sighandlers.c`); a route sees the delivery, the jump and the
 * switch (`parts/siginstall.c`, `parts/sigjump_save.c`; `parts/rebind_jump.c`) and
 * judges a jump by the stacks it knows (`parts/sigentries.c`,
 * `parts/rebind_entries.c`, rules 4 to 7); what is here is rule 8, which keeps a
 * handler with the thread that runs it from the moment this runtime can know it
 * to the moment that thread leaves its frames. Every one of these stood twice, a
 * route's copy each, until this defect's reader found them drifting.
 *
 * WHAT A THREAD MAY SAY OF A HANDLER IT DOES NOT RUN IS NOTHING. The thread a
 * handler began on is refused until it is over, and that is all: while a second
 * thread runs it, a swap, a jump or a `setcontext` the first makes among its own
 * tasks is not made inside it. In this repair's first text each of those walked
 * every handler the thread was inside: the first thread's switch to another task wrote
 * *suspended* on the handler the second was in, the jump that then ended it
 * passed it over as one switched away from, and every later callback on either
 * was refused for good.
 *
 * WHERE A THREAD STANDS IS A NEST, NOT A STACK (`HeroSigNest`): the handlers whose
 * frames lie above it on the stack it runs on, and, where the outermost of those
 * interrupted code on another stack, a handler on the alternate stack, the
 * handlers above THAT code, and so on. A thread that lands in the first goes on,
 * as each returns, into the next, so it runs them all.
 *
 * WHAT THIS CANNOT TELL IS SAID WHERE THE RULE STANDS: `hero_signal_swap_leaves`.
 *
 * Needs `parts/sigguard.c`'s record of a thread, and of each route the four
 * functions named first below, which come later in this unit. No lock, no
 * allocation, no thread-local of a thread that has no record: all of it runs
 * inside a signal. */

#if defined(HERO_SIG_WRAPS)
static bool hero_sig_live_range(uintptr_t at, uintptr_t *lo, uintptr_t *hi);
static bool hero_sig_alt_now(uintptr_t *lo, uintptr_t *hi);
static void hero_sig_prune_at(HeroSignalStack *own, uintptr_t t, bool by_jump, bool bound, uintptr_t here);
static _Atomic int hero_sig_stack_carved;
#define HERO_SIG_LIVE_RANGE hero_sig_live_range
#define HERO_SIG_ALT_NOW hero_sig_alt_now
#define HERO_SIG_PRUNE_AT hero_sig_prune_at
#define HERO_SIG_CARVED hero_sig_stack_carved
#elif defined(HERO_SIG_REBIND)
static bool hero_rebind_live_range(uintptr_t at, uintptr_t *lo, uintptr_t *hi);
static bool hero_rebind_alt_now(uintptr_t *lo, uintptr_t *hi);
static void hero_rebind_prune_at(HeroSignalStack *own, uintptr_t t, bool by_jump, bool bound, uintptr_t here);
static _Atomic int hero_rebind_stack_carved;
#define HERO_SIG_LIVE_RANGE hero_rebind_live_range
#define HERO_SIG_ALT_NOW hero_rebind_alt_now
#define HERO_SIG_PRUNE_AT hero_rebind_prune_at
#define HERO_SIG_CARVED hero_rebind_stack_carved
#endif

#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)

/* `parts/cbstack.c`, later in this unit: the stack of this runtime's own holding
 * `at`; and whether the thread's decision stack is held (defect 3307). */
static bool hero_cb_own_stack_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi);
static bool hero_cb_decision_held(void);

/* The stack holding `t` as a handler's place is asked of it: a coroutine's
 * `makecontext` was handed, which may be carved from any other; the thread's own,
 * `own` NULL for one of C's that has no record; the alternate stack a handler
 * that stands began on, whatever is registered now, which may be carved from
 * another thread's; or another claimed thread's own, where a context of that
 * thread's goes on on this one. Never the kernel
 * asked: a handler on an alternate stack says which itself, so a jump or a swap
 * made off its thread's own stack costs no system call where no handler lies on
 * the stack it is made from or lands on. */
static bool hero_signal_lies(const HeroSignalStack *own, uintptr_t t, uintptr_t *lo, uintptr_t *hi) {
    if (HERO_SIG_LIVE_RANGE(t, lo, hi)) return true;
    if (own != NULL && t - 1 >= own->lo && t - 1 < own->hi) {
        *lo = own->lo;
        *hi = own->hi;
        return true;
    }
    return hero_handler_alternate(t, lo, hi) || hero_signal_another(own, t - 1, lo, hi);
}

/* The stack the handler of `e` lies on. */
static bool hero_signal_entry_lies(const HeroSignalStack *own, const HeroSigEntry *e, uintptr_t *lo, uintptr_t *hi) {
    if (e->alt_hi > e->alt_lo) {
        *lo = e->alt_lo;
        *hi = e->alt_hi;
        return true;
    }
    return e->at != 0 && hero_signal_lies(own, e->at, lo, hi);
}

/* THE HANDLERS A THREAD AT `t` STANDS IN, each once: on `t`'s stack those whose
 * frames lie at or above it, the outermost first; then those above the code the
 * latest of them to begin on another stack interrupted (`int_sp`), where one did;
 * and so on, `HERO_SIG_HOPS` stacks at most, past which the rest is not said to
 * run here, a told refusal's side. `hops` the stack the last one named lies on,
 * `nth` its place there. */
#define HERO_SIG_HOPS 8
typedef struct {
    uintptr_t t;
    uintptr_t lo;
    uintptr_t hi;
    uintptr_t under;
    uintptr_t out;
    uint64_t born;
    int hops;
    int nth;
    bool known;
} HeroSigNest;

static void hero_signal_nest_at(HeroSigNest *n, const HeroSignalStack *own, uintptr_t t) {
    n->t = t;
    n->lo = n->hi = n->out = 0;
    n->under = UINTPTR_MAX;
    n->born = 0;
    n->hops = n->nth = 0;
    n->known = t != 0 && !hero_signal_none() && hero_signal_lies(own, t, &n->lo, &n->hi);
}

static uint64_t hero_signal_nest_next(HeroSigNest *n, const HeroSignalStack *own) {
    while (n->known) {
        uintptr_t at = 0;
        uint64_t number = hero_handler_topmost(n->lo, n->hi, n->t, n->under, &at);
        if (number != 0) {
            const HeroSigEntry *e = hero_handler_slot(number);
            uintptr_t sp = e->int_sp;
            uint64_t born = e->born;
            if (sp != 0 && !(sp - 1 >= n->lo && sp - 1 < n->hi) && born > n->born) {
                n->out = sp;
                n->born = born;
            }
            n->under = at;
            n->nth += 1;
            return number;
        }
        if (n->out == 0 || n->hops + 1 >= HERO_SIG_HOPS) break;
        n->t = n->out;
        n->out = 0;
        n->born = 0;
        n->under = UINTPTR_MAX;
        n->hops += 1;
        n->nth = 0;
        n->known = hero_signal_lies(own, n->t, &n->lo, &n->hi);
    }
    n->known = false;
    return 0;
}

/* Whether thread `own`, NULL for one of C's, runs the handler `number` named. */
static bool hero_signal_runs(const HeroSignalStack *own, uint64_t number) {
    const HeroSigEntry *e = hero_handler_held(number);
    return e != NULL && own != NULL && hero_handler_run_by(e, hero_handler_state(e), own->who);
}

/* Whether a thread at `t` stands in a handler `own`'s does not run. One read where
 * none stands in the process. */
static bool hero_signal_elsewhere(const HeroSignalStack *own, uintptr_t t) {
    HeroSigNest n;
    hero_signal_nest_at(&n, own, t);
    for (uint64_t number; (number = hero_signal_nest_next(&n, own)) != 0;) {
        if (!hero_signal_runs(own, number)) return true;
    }
    return false;
}

/* Whether the handler `number` names is one a thread at `t` stands in. */
static bool hero_signal_within(const HeroSignalStack *own, uintptr_t t, uint64_t number) {
    HeroSigNest n;
    hero_signal_nest_at(&n, own, t);
    for (uint64_t each; (each = hero_signal_nest_next(&n, own)) != 0;) {
        if (each == number) return true;
    }
    return false;
}

/* An entry pinned by rule 5 or 6, which no address may drop: it runs elsewhere,
 * or a swap or a `setcontext` made while it stood has not come back and the
 * last one seen did not land in it. Until defect 3539 the last half was not
 * asked: a handler switched back to by `swapcontext`, whose switch suspended
 * every handler that stood, the one it had just resumed too, ran on marked as
 * switched away. Left there by a jump it stood for good, and the next callback of
 * a correct program was refused, on one thread as on two. */
static bool hero_signal_pinned(const HeroSignalStack *own, const HeroSigEntry *e) {
    uint64_t hold = hero_handler_state(e);
    return !hero_handler_run_by(e, hold, own->who) || ((hold & HERO_HOLD_RESUMED) == 0 && hero_hold_suspended(hold));
}

/* The innermost handler this thread runs that nothing pins and that it took
 * before `*since`, which is then when it took this one, its number in `number`;
 * NULL where there is none. A walk of the table each: those nothing pins are a
 * nest, few however many wait. */
static const HeroSigEntry *hero_signal_inner(const HeroSignalStack *own, uint64_t *since, uint64_t *number) {
    const HeroSigEntry *found = NULL;
    uint64_t each = 0, last = 0;
    if (own->listed == own->emptied) return NULL;
    HERO_HANDLERS_OF(i, own->who, false, &each) {
        uint64_t when = atomic_load_explicit(&hero_handlers[i].since, memory_order_relaxed);
        if (when >= *since || when < last || hero_signal_pinned(own, &hero_handlers[i])) continue;
        found = &hero_handlers[i];
        last = when;
        *number = each;
    }
    if (found != NULL) *since = last;
    return found;
}

/* THIS THREAD RUNS AT `t` FROM NOW ON, or is about to (`own` NULL for one of C's
 * that has no record): the handlers it stands in run here, on no other thread,
 * no swap or `setcontext` made before suspending them any more. Where one was
 * another's, the thread takes the whole nest afresh, the outer ones first by its
 * clock, whatever order this meets them in. Whether any was. Every signal but a
 * fault's held: between two of its stores a signal would find a nest half
 * taken. */
static bool hero_signal_landing(HeroSignalStack *own, uintptr_t t) {
    if (hero_signal_none()) return false;
    bool fresh = hero_signal_elsewhere(own, t);
    uint64_t block = 0;
    HeroSigNest n;
    hero_signal_nest_at(&n, own, t);
    for (uint64_t number; (number = hero_signal_nest_next(&n, own)) != 0;) {
        if (hero_handler_turned(number, own != NULL ? own->who : 0) == 0 || own == NULL) continue;
        HeroSigEntry *e = hero_handler_slot(number);
        if (e->alt_hi > e->alt_lo) own->alt_seen = 1;
        if (!fresh) continue;
        if (block == 0) {
            block = atomic_fetch_add(&hero_handlers_clock, HERO_SIG_HOPS * 64) + 1;
            own->listed += 1;
        }
        e->since = block + (uint64_t)(HERO_SIG_HOPS - 1 - n.hops) * 64 + (uint64_t)(n.nth < 64 ? n.nth - 1 : 63);
    }
    return fresh;
}

/* THIS THREAD RUNS AT `here`, where a switch this runtime did not see may have
 * taken it (a library's own, one in assembly), or a coroutine's end: the
 * handlers whose frames it stands in run here. Whether any was not known to.
 * Asked off the thread's own stack, and on it only where a coroutine's is carved
 * from one. Signals are held only once it is known that something is to be
 * written. */
__attribute__((noinline, cold)) static bool hero_signal_arrived(HeroSignalStack *own, uintptr_t here) {
    if (!hero_signal_elsewhere(own, here)) return false;
    sigset_t was;
    hero_signal_hold_all(&was);
    (void)hero_signal_landing(own, here);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    return true;
}

/* Whether this thread is inside a handler, asked at a hook, whose frame `here`
 * says where the thread runs. One read where no handler stands in the process. */
static inline bool hero_signal_standing_at(HeroSignalStack *own, uintptr_t here) {
    if (hero_signal_none()) return false;
    if (here < own->lo || here >= own->hi || atomic_load_explicit(&HERO_SIG_CARVED, memory_order_relaxed) != 0) {
        (void)hero_signal_arrived(own, here);
    }
    return hero_signal_in_any(own);
}

/* Under AddressSanitizer, the top of the alternate stack `here` lies on where a
 * handler still standing began there, else 0: what a jump leaves is cleared that
 * far, and asked before the jump is judged, which may end that handler. */
static uintptr_t hero_handler_top(uintptr_t here) {
#if defined(HERO_SIG_ASAN)
    uintptr_t lo = 0, hi = 0;
    return hero_handler_alternate(here + 1, &lo, &hi) ? hi : 0;
#else
    (void)here;
    return 0;
#endif
}

/* A HANDLER BEGINS, the wrapper or the trampoline that calls it. Its entry's
 * serial in `mine`; or, where it has none, the serial of the handler it is counted
 * in, or `HERO_SIG_UNKEPT`, in `within`. Two words, so that they come back in
 * registers: nothing is written in the frame of a caller the sanitizer was never
 * told of. */
typedef struct {
    uint64_t mine;
    uint64_t within;
} HeroSigBegun;
#define HERO_SIG_UNKEPT UINT64_MAX

/* `parts/sigfiber.c`, included later: the stack a landing at `t` lies on told to
 * the address sanitizer, and the stack `[lo, hi)` told again, the thread's own
 * where it is none. Nothing in a build without the sanitizer. */
static void hero_fiber_jump(uintptr_t t);
static void hero_fiber_back(HeroSignalStack *own, uintptr_t lo, uintptr_t hi);

/* A handler begins at `at` on the thread of `own`, NULL for one of C's own,
 * `alt_lo..alt_hi` the alternate stack it lies on, `int_sp` what it interrupted:
 * the number it is born with, 0 where the process has no slot. Signals held. */
static uint64_t hero_signal_born(HeroSignalStack *own, uintptr_t at, uintptr_t alt_lo, uintptr_t alt_hi, int unsure,
                                 uintptr_t int_sp) {
    /* A record claimed and not yet numbered (`hero_signal_thread_kept`, which
     * numbers it anew and takes what began meanwhile with it). */
    if (own != NULL && own->who == 0) {
        own->who = atomic_fetch_add_explicit(&hero_signal_claims, 1, memory_order_relaxed) + 1;
    }
    uint64_t mine = hero_handler_born(own != NULL ? own->who : 0, at, alt_lo, alt_hi, unsure, int_sp);
    if (mine == 0) {
        atomic_fetch_add(&hero_handlers_used, 1);
        atomic_fetch_add(&hero_handlers_unkept, 1);
    }
    if (own != NULL) {
        if (alt_hi > alt_lo) own->alt_seen = 1;
        own->listed += 1;
    }
    /* From now on every return from C into the program asks (panel 264's R3,
     * `hero_c_watched`). */
    if (atomic_load_explicit(&hero_c_watched, memory_order_relaxed) == 0) {
        atomic_store_explicit(&hero_c_watched, 1, memory_order_relaxed);
    }
    return mine;
}

/* A LANDING IN FRAMES A HANDLER HAD LEFT STANDS AS AN ENTRY OF ITS OWN (rule 6),
 * `at` the landing, 0 where route A knows no more than the record that names a
 * handler left since; its words are a re-entry's (`unsure` 2). */
static void hero_signal_reentry(HeroSignalStack *own, uintptr_t at, uintptr_t alt_lo, uintptr_t alt_hi) {
    sigset_t was;
    hero_signal_hold_all(&was);
    (void)hero_signal_born(own, at, alt_lo, alt_hi, 2, 0);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* A HANDLER BEGUN BELOW `HERO_SIG_DEPTH` OTHERS THAT RUN ON ITS OWN STACK is
 * counted in the innermost of them, and has no entry: its frames lie inside that
 * one's, on the same stack, so whatever leaves, parks or resumes that one does
 * the same to this, on any thread, and while that one stands every callback made
 * inside either is refused. THE SIDE IT ERRS ON IS THE TOLD REFUSAL, and only for
 * as long as the one it is counted in stands: a jump that leaves this and not
 * that one leaves the thread inside a handler, which it is. What is not kept of it
 * is the switch its signal may have interrupted (defect 2871's stop asks the one
 * it is counted in). `within` that one's serial. A stack this runtime was never
 * handed is counted nothing on, and each handler there has an entry. */
static bool hero_signal_nested(const HeroSignalStack *own, uintptr_t at, uintptr_t alt_lo, uintptr_t alt_hi,
                               uint64_t *within) {
    if (own->listed == own->emptied) return false;
    uint64_t number = 0;
    int n = 0;
    HERO_HANDLERS_OF(i, own->who, false, &number) n += 1;
    if (n < HERO_SIG_DEPTH) return false;
    uintptr_t lo = alt_lo, hi = alt_hi, lowest = UINTPTR_MAX;
    if (hi <= lo && !hero_signal_lies(own, at, &lo, &hi) && !hero_cb_own_stack_of(at, &lo, &hi)) return false;
    HeroSigEntry *in = NULL;
    n = 0;
    HERO_HANDLERS_OF(i, own->who, false, &number) {
        HeroSigEntry *e = &hero_handlers[i];
        uintptr_t frame = e->at;
        if (frame <= at || frame < lo || frame >= hi || hero_signal_pinned(own, e)) continue;
        n += 1;
        if (frame >= lowest) continue;
        lowest = frame;
        in = e;
    }
    if (n < HERO_SIG_DEPTH || in == NULL) return false;
    atomic_fetch_add(&in->inner, 1);
    *within = in->serial;
    return true;
}

/* The entry of a delivery at `at`, the kernel's context `context`. Signals held. */
static HeroSigBegun hero_signal_began(HeroSignalStack *own, uintptr_t at, void *context) {
    HeroSigBegun b = {0, 0};
    uintptr_t sp = hero_signal_interrupted(context), cut_from = 0, cut_to = 0, alt_lo = 0, alt_hi = 0;
    if (!HERO_SIG_ALT_NOW(&alt_lo, &alt_hi) || at < alt_lo || at >= alt_hi) alt_lo = alt_hi = 0;
    bool cut = own != NULL && hero_signal_in_switch(own, context, &cut_from, &cut_to);
    if (alt_hi > alt_lo && !(sp - 1 >= alt_lo && sp - 1 < alt_hi)) hero_handlers_covered(alt_lo, alt_hi);
    if (own != NULL && hero_signal_nested(own, at, alt_lo, alt_hi, &b.within)) {
        if (alt_hi > alt_lo) own->alt_seen = 1;
        return b;
    }
    b.mine = hero_signal_born(own, at, alt_lo, alt_hi, 0, sp);
    HeroSigEntry *e = hero_handler_of(b.mine, NULL);
    if (e == NULL) {
        b.within = HERO_SIG_UNKEPT;
        return b;
    }
    if (own == NULL) return b;
    e->told_lo = own->fiber_lo;
    e->told_hi = own->fiber_hi;
    if (cut) {
        e->cut_from = cut_from;
        e->cut_to = cut_to;
    }
    e->decided = hero_cb_decision_held();
    e->step = hero_signal_step();
    return b;
}

/* A HANDLER THAT BEGINS ON A THREAD OF C'S OWN, WHICH HAS NO RECORD, `at` its
 * frame: it has an entry, no thread's from birth (`HERO_HOLD_ORPHAN`), where a
 * thread of the program's may go on with it and this runtime can see it leave:
 * on a coroutine's stack or an alternate one, `decoding` every jump's target
 * read. A callback made on the thread itself is refused already, whatever it is
 * in (defect 2492). WHAT IS NOT SEEN, SAID: one on the thread's own stack, which
 * C gave it and nothing told this runtime of, switched away from there and gone
 * on with by a thread of the program's; and any of them where jumps fall to
 * route A, whose records are a claimed thread's. */
static bool hero_signal_bare_kept(uintptr_t at, bool decoding) {
    uintptr_t lo = 0, hi = 0;
    return decoding && (HERO_SIG_LIVE_RANGE(at, &lo, &hi) || (HERO_SIG_ALT_NOW(&lo, &hi) && at >= lo && at < hi));
}

/* THE HANDLER OF `b` HAS RETURNED THROUGH ITS WRAPPER OR TRAMPOLINE, on the
 * thread of `own`, NULL for one of C's: which this runtime always sees (panel
 * 264's R1, its R-d''). A handler that returns ran in its own frames, so where its
 * entry no longer stands this runtime judged it left by a jump and was wrong, and
 * where it stands parked by a jump with no save point seen (`unsure` 3, 4 or 6),
 * something brought it back that this runtime cannot see, the program's own
 * assembly or a library's own context switch: either way the program may have run
 * while the handler was still to run again, and it is stopped here, at the one
 * point left where the runtime can tell (defect 2919's shapes the jump could not
 * be placed for, and `as_8`'s, where C returns to the program with no callback at
 * all). Else it is over, and so is every handler begun after it that this thread
 * runs and nothing suspends; and the thread goes on where its signal
 * interrupted, which is a landing there. Signals held. */
static void hero_signal_ended(HeroSignalStack *own, HeroSigBegun b) {
    if (b.mine == 0) {
        HeroSigEntry *in = b.within != HERO_SIG_UNKEPT ? hero_handler_of(b.within, NULL) : NULL;
        if (in != NULL && in->inner > 0) atomic_fetch_sub(&in->inner, 1);
        if (b.within == HERO_SIG_UNKEPT) {
            atomic_fetch_sub(&hero_handlers_unkept, 1);
            atomic_fetch_sub(&hero_handlers_used, 1);
        }
        return;
    }
    uint64_t number = 0;
    const HeroSigEntry *e = hero_handler_of(b.mine, &number);
    uint64_t hold = e != NULL ? hero_handler_state(e) : 0;
    int u = hero_hold_unsure(hold);
    if (e == NULL || ((u == 3 || u == 4 || u == 6) && (hold & HERO_HOLD_SAVED) == 0)) hero_signal_returned_refuse();
    uintptr_t back = e->int_sp;
    uint64_t born = e->born;
    uintptr_t told_lo = e->told_lo, told_hi = e->told_hi;
    bool here = own != NULL && hero_handler_began_by(e, hold, own->who);
    (void)hero_handler_over(number);
    if (own != NULL && !hero_signal_none()) {
        HERO_HANDLERS_OF(i, own->who, false, &number) {
            const HeroSigEntry *o = &hero_handlers[i];
            if (o->born > born && !hero_signal_pinned(own, o)) (void)hero_handler_over(number);
        }
    }
    (void)hero_signal_landing(own, back);
    if (own != NULL) (void)hero_signal_in_any(own);
    /* A handler that was switched away from and back to left the address
     * sanitizer its own stack, and its return leads to another: what the
     * sanitizer held as it began is told again, or on another thread than it
     * began on the stack its signal interrupted. */
    if (here) hero_fiber_back(own, told_lo, told_hi);
    else if (own != NULL && back != 0) hero_fiber_jump(back);
}

/* A save point made at `frame` (the save hooks and the swap): every handler this
 * thread runs whose own stack holds the frame, below the entry's, has had a save
 * made inside its frames, which can switch back into them however the handler is
 * later left (defect 2872). One whose stack is not known is marked too, so it is
 * judged as before. */
static void hero_signal_saved_at(HeroSignalStack *own, uintptr_t frame) {
    if (own == NULL || own->listed == own->emptied) return;
    uint64_t number = 0;
    HERO_HANDLERS_OF(i, own->who, false, &number) {
        const HeroSigEntry *e = &hero_handlers[i];
        uintptr_t lo = 0, hi = 0;
        if (frame >= e->at) continue;
        if (!hero_signal_entry_lies(own, e, &lo, &hi) || (frame >= lo && frame < hi)) {
            (void)hero_handler_change(number, 0, HERO_HOLD_SAVED);
        }
    }
}

/* Every handler this thread runs marked as one a jump its route could not follow
 * may have left: the refusal then says so. */
static void hero_signal_mark_unsure(HeroSignalStack *own) {
    uint64_t number = 0;
    HERO_HANDLERS_OF(i, own->who, false, &number) hero_handler_doubt(number, 1);
}

/* The frames of the handler of `e`, from its own down to `lo`, on the stack
 * `[slo, shi)`, left by a jump. A re-entry's own entry holds the landing itself,
 * so its span reaches one byte above it. The span ends with the thread whose
 * stack that is: of an alternate stack the one the handler began on, whoever
 * jumped. */
static void hero_signal_left_frames(const HeroSignalStack *own, const HeroSigEntry *e, uintptr_t lo, uintptr_t slo,
                                    uintptr_t shi) {
    uint64_t owner = 0;
    if (e->alt_hi > e->alt_lo) owner = e->began;
    else if (own != NULL && slo >= own->lo && shi <= own->hi) owner = own->who;
    hero_left_add(lo, hero_hold_unsure(hero_handler_state(e)) == 2 ? e->at + 1 : e->at, slo, shi, owner);
}

/* `e`'s frames, left by a jump made below `here` (its frame lies on the
 * entry's stack where the jump is made there), kept as a span (`hero_lefts`,
 * `parts/sighandlers.c`). */
static void hero_signal_left_by_jump(HeroSignalStack *own, const HeroSigEntry *e, uintptr_t here) {
    uintptr_t slo = 0, shi = 0;
    if (!hero_signal_entry_lies(own, e, &slo, &shi)) return;
    hero_signal_left_frames(own, e, here >= slo && here < shi && here < e->at ? here : slo, slo, shi);
}

/* A jump or a `setcontext` landing at `t` has been judged: a handler this thread
 * runs that began on another, still stands and does not hold `t`, is nobody's
 * until a thread resumes it. */
static void hero_signal_part(HeroSignalStack *own, uintptr_t t) {
    uintptr_t lo = 0, hi = 0;
    uint64_t number = 0;
    bool known = hero_signal_lies(own, t, &lo, &hi);
    HERO_HANDLERS_OF(i, own->who, false, &number) {
        const HeroSigEntry *e = &hero_handlers[i];
        if (hero_handler_began_by(e, hero_handler_state(e), own->who)) continue;
        if (hero_signal_entry_lies(own, e, &lo, &hi) ? t - 1 >= lo && t - 1 < hi : !known) continue;
        if (!hero_signal_within(own, t, number)) hero_handler_parted(number, own->who);
    }
}

/* A JUMP OF THE SETJMP FAMILY FROM `here` TO `t`, where a handler stands or `t`
 * lies in one's frames: the handlers it lands in run here, those it leaves are
 * over (`HERO_SIG_PRUNE_AT`, the route's rules 4 to 6), and one of another
 * thread's it only goes away from is nobody's. `bound`: `t` is route A's. */
static void hero_signal_judge(HeroSignalStack *own, uintptr_t t, bool bound, uintptr_t here) {
    sigset_t was;
    hero_signal_hold_all(&was);
    (void)hero_signal_landing(own, t);
    HERO_SIG_PRUNE_AT(own, t, true, bound, here);
    hero_signal_part(own, t);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* The same for a `setcontext` (rule 6): a target on a coroutine's stack leaves
 * the entries on that stack above it and holds every other this thread runs until
 * its handler ends or is resumed; any other target is a jump's. */
static void hero_signal_judge_set(HeroSignalStack *own, uintptr_t t, bool bound, uintptr_t here) {
    sigset_t was;
    hero_signal_hold_all(&was);
    (void)hero_signal_landing(own, t);
    uintptr_t lo = 0, hi = 0;
    bool coroutine = HERO_SIG_LIVE_RANGE(t, &lo, &hi);
    HERO_SIG_PRUNE_AT(own, t, !coroutine, bound, here);
    uint64_t number = 0;
    if (coroutine) {
        HERO_HANDLERS_OF(i, own->who, false, &number) {
            uint64_t runs = hero_signal_within(own, t, number) ? 0 : HERO_HOLD_RESUMED;
            (void)hero_handler_change(number, runs, HERO_HOLD_HELD);
        }
    }
    hero_signal_part(own, t);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* Whether `number` is one of the first `n` of `marks`. */
static bool hero_signal_marked(const uint64_t *marks, int n, uint64_t number) {
    for (int j = 0; j < n; j += 1) {
        if (marks[j] == number) return true;
    }
    return false;
}

/* THE HANDLERS AT A SWAP FROM THE FRAME `me` TO `t` (0 where the target was not
 * read), `own` NULL on a thread of C's: those it lands in run here, and then every
 * one this thread runs is suspended (rule 5), its number kept in `marks`, in the
 * swap's own frame, their count the answer. `beneath` says which of the marks the
 * frame itself stands in: those go where the frame goes. One past
 * `HERO_SIG_MARKS` is held instead until it is resumed or over, a told refusal's
 * side: the swap that comes back does not release what it could not number.
 *
 * ONE THAT BEGAN ON ANOTHER THREAD, AND THAT THE SWAP DOES NOT LAND IN, IS LEFT:
 * this thread is inside nothing of it any more. WHAT THAT CANNOT TELL, A CALL LET
 * THROUGH: a handler gone on with on a second thread that swaps to a coroutine of
 * its own, which calls a function of the program's and swaps back. On the thread
 * the handler began on that call is refused, since it is refused until the handler
 * is over; on the second it runs, inside the handler's doing. The swap is, in
 * every word this runtime can read, the one by which that thread's scheduler parks
 * the handler and goes on with another of its tasks, whose callbacks are a right
 * program's, and a right program is not refused for it. */
__attribute__((noinline)) static int hero_signal_swap_leaves(HeroSignalStack *own, uintptr_t me, uintptr_t t,
                                                             uint64_t *marks, unsigned *beneath) {
    __asm__ volatile("");
    if (hero_signal_none()) return 0;
    sigset_t was;
    if (own == NULL) {
        if (!hero_signal_elsewhere(NULL, t)) return 0;
        hero_signal_hold_all(&was);
        (void)hero_signal_landing(NULL, t);
        pthread_sigmask(SIG_SETMASK, &was, NULL);
        return 0;
    }
    int n = 0;
    uint64_t number = 0;
    bool runs = hero_signal_standing_at(own, me) && hero_handler_next_of(0, own->who, false, &number) >= 0;
    if (!runs && !hero_signal_elsewhere(own, t)) return 0;
    hero_signal_hold_all(&was);
    /* The frame stands in one whose stack this runtime was never handed where that
     * one runs: a frame made elsewhere stands in none that waits. Asked before
     * anything is said to have stopped running. */
    HERO_HANDLERS_OF(i, own->who, false, &number) {
        const HeroSigEntry *e = &hero_handlers[i];
        uintptr_t lo = 0, hi = 0;
        if (n >= HERO_SIG_MARKS || me >= e->at || hero_signal_pinned(own, e)) continue;
        if (!hero_signal_entry_lies(own, e, &lo, &hi)) marks[n++] = number;
    }
    HERO_HANDLERS_OF(i, own->who, false, &number) (void)hero_handler_change(number, HERO_HOLD_RESUMED, 0);
    (void)hero_signal_landing(own, t);
    HeroSigNest nest;
    hero_signal_nest_at(&nest, own, me);
    while (n < HERO_SIG_MARKS && (number = hero_signal_nest_next(&nest, own)) != 0) {
        if (hero_signal_runs(own, number)) marks[n++] = number;
    }
    *beneath = (1u << n) - 1;
    HERO_HANDLERS_OF(i, own->who, false, &number) {
        const HeroSigEntry *e = &hero_handlers[i];
        bool marked = hero_signal_marked(marks, n, number);
        if (!marked && n < HERO_SIG_MARKS) {
            marks[n++] = number;
            marked = true;
        }
        hero_handler_suspend(number, marked);
        uint64_t hold = hero_handler_state(e);
        if (!hero_handler_began_by(e, hold, own->who) && (hold & HERO_HOLD_RESUMED) == 0) {
            hero_handler_parted(number, own->who);
        }
    }
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    return n;
}

/* THE SWAP IS BACK IN ITS OWN FRAME, on the thread of `own`, NULL for one of
 * C's, or was refused and never left it: the handlers whose frames it runs in
 * run here now. Where the landing saw them they already do; where it did not
 * (another coroutine ended, and its `uc_link` led here), this is what sees them:
 * by where the frame stands, and by their numbers where that stack is one this
 * runtime was never handed. The rest of its marks are taken back, on whatever
 * thread. */
__attribute__((noinline)) static void hero_signal_swapped(HeroSignalStack *own, const uint64_t *marks, int n,
                                                          unsigned beneath) {
    __asm__ __volatile__("");
    uintptr_t here = (uintptr_t)__builtin_frame_address(0);
    if (beneath != 0) {
        sigset_t was;
        hero_signal_hold_all(&was);
        (void)hero_signal_landing(own, here);
        for (int j = 0; j < n; j += 1) {
            if ((beneath >> j & 1u) == 0) continue;
            bool mine = hero_signal_runs(own, marks[j]);
            if (hero_handler_turned(marks[j], own != NULL ? own->who : 0) == 0 || own == NULL || mine) continue;
            hero_handler_slot(marks[j])->since = atomic_fetch_add(&hero_handlers_clock, 1) + 1;
            own->listed += 1;
        }
        pthread_sigmask(SIG_SETMASK, &was, NULL);
    }
    for (int j = 0; j < n; j += 1) hero_handler_release(marks[j]);
}

/* A JUMP OR A `setcontext` FROM `here` TO `t` ON A THREAD OF C'S THIS RUNTIME
 * KEEPS NO RECORD OF, its target read (`by_jump` false for a `setcontext` into a
 * coroutine's stack, which holds what it goes away from): the handlers it lands in
 * are no other thread's, and of those it stands in, one it leaves for a frame
 * above its own on their stack is over, and one on an alternate stack that it
 * leaves for the call its signal interrupted. Any other stands, a landing in its
 * frames resuming it, a told refusal's side: which stack that thread was given,
 * and whether a save was made in the handler, is not known here. */
__attribute__((noinline, cold)) static void hero_signal_judge_bare(uintptr_t here, uintptr_t t, bool by_jump) {
    sigset_t was;
    HeroSigNest n;
    hero_signal_hold_all(&was);
    (void)hero_signal_landing(NULL, t);
    hero_signal_nest_at(&n, NULL, here);
    for (uint64_t number; (number = hero_signal_nest_next(&n, NULL)) != 0;) {
        const HeroSigEntry *e = hero_handler_slot(number);
        uintptr_t lo = 0, hi = 0, at = e->at;
        bool left = false;
        if (t - 1 >= n.lo && t - 1 < n.hi) {
            left = t > at;
        } else if (by_jump && e->alt_hi > e->alt_lo && e->int_sp != 0) {
            left = t >= e->int_sp && hero_signal_lies(NULL, e->int_sp, &lo, &hi) && t - 1 >= lo && t - 1 < hi;
        }
        if (!left) continue;
        if (e->step != 0) hero_signal_jump_stop(e->step);
        hero_signal_left_by_jump(NULL, e, here);
        (void)hero_handler_over(number);
    }
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* THE THREAD WHOSE RECORD IS `own` LEAVES THE HANDLERS IT IS INSIDE: C ended it
 * (`by_c`), or nothing of it runs again. One whose frames lie on the thread's own
 * stack goes with that stack; so does one C ended the thread from inside, which
 * nothing suspends; and so does an entry with no frame of its own (route A's
 * re-entry, `at` 0). Any other is frames on a stack C made, switched away from,
 * and another thread may go on with it, so it stands. Until this defect it was
 * forgotten with the record, and a function of the program's ran inside it on the
 * thread that resumed it. One on an alternate stack this runtime mapped for the
 * thread is over where that is unmapped (`hero_own_away`,
 * `parts/own_record.c`). */
static void hero_signal_handlers_left(HeroSignalStack *own, bool by_c) {
    uint64_t number = 0;
    HERO_HANDLERS_OF(i, own->who, true, &number) {
        const HeroSigEntry *e = &hero_handlers[i];
        uintptr_t at = e->at;
        if (at == 0 || (at >= own->lo && at < own->hi) || (by_c && !hero_signal_pinned(own, e))) {
            (void)hero_handler_over(number);
            continue;
        }
        hero_handler_parted(number, own->who);
        if (hero_handler_began_by(e, hero_handler_state(e), own->who)) hero_handler_gone(number, HERO_HOLD_ORPHAN);
    }
    if (atomic_load(&hero_handlers_unkept) == 0) own->emptied = own->listed;
    hero_lefts_over(own->who);
}

/* THE THUNK'S QUESTION (`parts/sigguard.c`): any handler this thread is inside
 * refuses, on whatever stack and however pinned (a handler suspended by a swap is
 * still handling its signal), told as unsure where the innermost it runs is
 * marked so and as switched where it is pinned by a swap or a `setcontext`, or
 * runs on another thread. No prune by the thunk's own frame (rule 5). */
__attribute__((noinline, cold)) static int hero_signal_inside_which(HeroSignalStack *own) {
    if (!hero_signal_in_any(own)) return HERO_SIG_OUTSIDE;
    const HeroSigEntry *e = hero_signal_innermost(own, true);
    if (e == NULL) return atomic_load(&hero_handlers_unkept) != 0 ? HERO_SIG_CROWDED : HERO_SIG_OUTSIDE;
    uint64_t hold = hero_handler_state(e);
    /* Over since on another thread, which is then no refusal of this one's. */
    if ((hold & HERO_HOLD_USED) == 0) return hero_signal_in_any(own) ? HERO_SIG_SWITCHED : HERO_SIG_OUTSIDE;
    int unsure = hero_hold_unsure(hold), kept = hero_hold_kept(hold);
    if (unsure != 0) {
        return unsure == 2   ? HERO_SIG_REENTERED
               : unsure == 3 ? HERO_SIG_ONSTACK
               : unsure == 4 ? HERO_SIG_HELD
               : unsure == 5 ? HERO_SIG_PARKED
               : unsure == 6 ? HERO_SIG_OFFSTACK
                             : HERO_SIG_UNSURE;
    }
    /* One seen to switch back runs again with nothing suspending it, and is told as any handler C calls out of
     * (INSIDE): until defect 3539 its own swap's landing left it marked, and it was told it had not switched back. */
    if (!hero_handler_run_by(e, hold, own->who) || hero_hold_suspended(hold)) return HERO_SIG_SWITCHED;
    return kept == HERO_SIG_KEPT_AWAY       ? HERO_SIG_AWAY
           : kept == HERO_SIG_KEPT_UNPLACED ? HERO_SIG_UNPLACED
                                            : HERO_SIG_INSIDE;
}

/* Two reads where the thread is inside nothing, as at every callback C makes
 * outside a signal. */
static inline int hero_signal_inside(HeroSignalStack *own) {
    if (own == NULL || own->listed == own->emptied) return HERO_SIG_OUTSIDE;
    return hero_signal_inside_which(own);
}

#endif
