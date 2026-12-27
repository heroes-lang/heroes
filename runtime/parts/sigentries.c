/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sigentries.c — the handlers a thread is inside, and what a jump, a
 * swap or a delivery does to them, on Linux and every POSIX system but
 * Darwin (panel 255's R3, defect 2702; design.md §1.12, §4.19). It carries
 * Darwin's rules, `parts/rebind_entries.c`'s, to the wrapper
 * `parts/siginstall.c` runs around every handler: the same eight rules, the
 * same shapes judged the same way, so that one golden holds on both platforms
 * (R3's union).
 *
 * WHY NOT ADDRESSES ALONE. A handler's entry used to be dropped by comparing
 * its frame's address with another frame's (`hero_sig_prune`): a coroutine's
 * stack, a `makecontext` stack, an alternate stack and the thread's own are
 * four stacks, and two addresses on two of them say nothing about which frame
 * is deeper. A Heroes function then ran while the signal was still being
 * handled (defect 2702, defect 2522's class). Here no two addresses on two
 * different stacks are ever compared, and no frame's address alone drops an
 * entry.
 *
 * THE RULES, as `parts/rebind.c` states them (4 to 8; 1 to 3 are the decode,
 * `parts/sigjump_decode.c`, and route A, `parts/sigjump_record.c`):
 * 4. A jump's target lies on a coroutine's stack where a range `makecontext`
 *    handed out holds it, else on the thread's own stack, else on the
 *    alternate stack registered now, else on a stack of unknown extent. An
 *    entry is left by a target on the same range that lies above it; an entry
 *    records the alternate stack it was pushed on.
 * 5. A swap made while a handler stands suspends every standing entry until
 *    it returns in its own frame, but one whose own frames it lands in, which
 *    runs (defect 3539: suspended with the others, the handler a swap had just
 *    resumed was passed over by the jump that left it); nothing drops a
 *    suspended entry but its own handler's end or a landing that resumes it.
 *    A resumption begins a handler's count of swaps anew, so a swap made
 *    before it releases nothing where it returns late. Neither the wrapper's push
 *    nor the thunk prunes by its own frame; a wrapper's end drops its own
 *    entry and the entries pushed after it that nothing suspends.
 * 6. A `setcontext` whose target lies on a coroutine's stack holds every
 *    standing entry until its handler ends (the coroutine may resume the
 *    handler through `uc_link`), whether or not a save was seen; any other
 *    `setcontext` is a jump. A jump that leaves the alternate stack an entry
 *    was pushed on leaves it, but where it is made inside the handler's own
 *    frames after a save point was made inside them and lands anywhere but
 *    back in the call the signal interrupted, which parks the handler
 *    (defect 2918); so does a jump made inside a handler's frames
 *    that lands off their stack, a coroutine's, or from the thread's own onto
 *    a coroutine's, where no save point was made inside them since the
 *    handler began (defect 2872 and its mirror), and with one, it parks the
 *    handler, which a refusal then names. A jump that lands on the alternate
 *    stack from outside it, or inside the frames of a handler a jump left
 *    that the thread has not run in since (defect 2855), re-enters a
 *    handler's frames and stands as an entry of its own. A landing at or
 *    below a standing entry on its range is that handler running again. A jump
 *    is judged by the handlers as they stood where it was made, the one its
 *    own frames are in among them, before any is marked as left behind.
 * 7. The known stacks are learned where `makecontext` is called (a wrapper in
 *    `sigjump_make.c` on every architecture, since defect d-lane-ctx-after-1:
 *    the C library reads `uc_stack` nowhere else), and nothing tells this
 *    route one has ended: a stale range is never asked about an entry, only
 *    about a target, where it costs a told refusal. Where contexts fall to
 *    route A no switch's target is read, so a range is held from its
 *    `makecontext` on (defect 2745), and a switch to the very context
 *    `makecontext` was handed lands at its range's top.
 * 8. A HANDLER IS THE PROCESS'S, NOT ONE THREAD'S (defect 3539): C may switch
 *    away from it and go on with it on another thread. `parts/sighandlers.c`
 *    holds it once. The thread it began on lists it until it is over anywhere,
 *    since the code its signal interrupted is that thread's; the thread that
 *    runs it lists it from the swap that lands in its frames to the one that
 *    leaves them. So a return or a jump made on either ends it for both, and
 *    until then a call of the program's made on either is refused.
 * Route A obeys the same rules (defect 2745): its trusted record holds a
 * frame just below the target's stack pointer, on the target's stack, and
 * that bound is judged here as route C's decoded target is, but for whether
 * it lies below the jumping frame, which a bound cannot say and the record's
 * handler serial does (`sigjump_record.c`).
 * A jump or an entry this file cannot judge keeps every entry: a miss is a
 * told refusal, never Heroes code inside a signal. Every step is an atomic
 * load or store, a system call or a read of the thread's own record, so each
 * is async-signal-safe but `hero_sig_known_stack`, which is called from
 * `makecontext` and never from a signal. Needs `sigguard.c`. */

#if !defined(_WIN32) && !defined(__APPLE__)

/* The claimed thread's record; NULL on a thread nothing claimed, whose own
 * words are not asked (`parts/own.c`). */
static HeroSignalStack *hero_sig_own(void) { return hero_signal_own_now(); }

/* Whether a stack pointer `sp` belongs to the stack `[lo, hi)`, judged by the
 * byte below it, where the next push lands: a context `makecontext` has just
 * made holds the very top of its range (glibc arm64, measured, `ap_1_0`),
 * which is that stack's and no other's, even where another stack's range
 * begins right there (two heap blocks side by side: `ctx-m3-o1-s1`). A
 * frame's address is judged as it stands, inside the stack. */
static bool hero_sig_holds(uintptr_t lo, uintptr_t hi, uintptr_t sp) {
    uintptr_t below = sp - 1;
    return below >= lo && below < hi;
}

/* THE STACKS `makecontext` HANDS OUT (rule 7): each context's stack, read from
 * the context the program hands `makecontext` (the C library reads and zeroes
 * the same range next), kept until a later one overlaps it. Written under a
 * spin word (`makecontext` is no signal-safe call), read slot by slot under a
 * sequence word: a slot read while written is skipped, so a target there is
 * judged by the thread's own and alternate stacks, or as unknown. */
#define HERO_SIG_STACKS 256
static _Atomic unsigned hero_sig_stack_seq[HERO_SIG_STACKS];
static _Atomic uintptr_t hero_sig_stack_lo[HERO_SIG_STACKS];
static _Atomic uintptr_t hero_sig_stack_hi[HERO_SIG_STACKS];
static _Atomic unsigned hero_sig_stack_next = 0;
/* How many slots were ever handed out, at most HERO_SIG_STACKS: a return
 * from C asks the ranges (defect 3259), and a slot past this count never
 * named one. Raised from the slot handed out and never lowered, since the
 * counter above wraps after 2^32 contexts. */
static _Atomic unsigned hero_sig_stack_made = 0;
static _Atomic int hero_sig_stack_writing = 0;
/* Whether `makecontext` ever named a stack: until it does, no range is asked
 * for (a jump outside every handler then costs one decode and two compares). */
static _Atomic int hero_sig_stack_any = 0;

/* THE LIFE OF A RANGE (defect 2706). A range `makecontext` was given may hold a
 * coroutine's frames only between two events this file sees: a switch INTO it
 * (a `swapcontext` or `setcontext` whose target lies there) and the end of that
 * switch's coroutine, which is its function returning. The C library sends
 * that return into its own start routine, which switches to the context's
 * `uc_link` unseen; so at the first switch this file sees into a context
 * `makecontext` made and nothing has run yet, the context's return is sent
 * through `hero_ctx_end` first (`sigjump_make.c`), which tells the range its
 * coroutine ended (`hero_sig_range_ended`) and goes on into the start routine.
 * A coroutine leaves its range alive by any switch or jump, seen or not, and
 * dead only by that return: no absence of a witness is read as an end (defect
 * 2868). Until then the end was judged where a swap into the range returned
 * with no switch made from the range meanwhile and the context switched to
 * not moved, which a yield by a switch this file never sees, saving into
 * another context than the one it was switched to, also leaves: the coroutine
 * was judged ended while alive, and a handler's jump into it, or a handler on
 * its stack leaving by a jump with a save made inside it, ran the program's
 * function while the handler stood (`sf_0_1` and `sf_1_1` on Linux arm64,
 * lane sig-family-3). A range no switch entered, or whose coroutine ended,
 * holds no coroutine's frames: a save point in it was made by the thread's own
 * code in memory a helper's returned frame once lent `makecontext` (panel
 * 257's `fp3` and the critic's `n6`), and a jump to it is judged on the stack
 * it lies on, the thread's own, where a target above a handler leaves it. A
 * switch into the range clears its end again. A context that a switch this
 * file never sees enters first keeps the C library's return, so its
 * coroutine's end is never seen: its range, once entered, stays so, a told
 * refusal at worst.
 *
 * A COROUTINE THE C LIBRARY STARTS THROUGH ANOTHER'S `uc_link` (defect 2850)
 * is entered by no switch the program makes: when the coroutine of a range
 * ends, the C library itself switches to the context its `uc_link` named,
 * which may be one `makecontext` was handed for another range. So the link is
 * learned where `makecontext` reads it (`hero_sig_stack_link`), and a range
 * whose coroutine is entered holds every range down its chain of links
 * entered with it, a range made after the context naming it as well: a
 * coroutine started that way may hold frames from the moment its linker may
 * end. Where the linker's end is seen (`hero_ctx_end`), the context it links
 * to is the next switch's target, so its return is sent through
 * `hero_ctx_end` too and the range it lands on entered; each range of the
 * chain then ends where its own function returns. Until defect 2850 such a
 * range was never entered, so a handler's jump into its coroutine, on a stack
 * carved from the thread's own, ran the program's function inside the signal.
 *
 * WHERE CONTEXTS FALL TO ROUTE A (defect 2745) no switch's target is read and
 * no coroutine's end is seen, so a range is HELD from its `makecontext` on:
 * it may hold a coroutine's frames for as long as it stands, and a target in
 * it lies on that coroutine. A switch to the very context `makecontext` was
 * handed for it (`hero_sig_stack_ctx`, a pointer compared, never read)
 * enters it as route C's does; a range held and never so entered is told in
 * words of its own, since no switch into it was seen. */
#define HERO_SIG_RANGE_ENTERED 1
#define HERO_SIG_RANGE_ENDED 2
#define HERO_SIG_RANGE_HELD 4
static _Atomic int hero_sig_stack_state[HERO_SIG_STACKS];
static _Atomic uintptr_t hero_sig_stack_ctx[HERO_SIG_STACKS];
/* The context each range's `uc_link` named when `makecontext` was handed it
 * (0 for none). */
static _Atomic uintptr_t hero_sig_stack_link[HERO_SIG_STACKS];
/* Whether a range carved from a thread's own stack is known gone (lane
 * stalerange, d-lane-stalerange-2): its coroutine's base moved, the thread
 * seen running above it or inside it once left, or its memory a thread's own
 * stack since.
 *
 * NO RECORD OF THE FRAME A CARVED RANGE LIES IN IS KEPT (defect 3259's
 * costs). Lane stalerange kept the first frame record the climb from
 * `makecontext` met above the range, and ended the range where its two words
 * changed; defect 3259 kept it only where the C library's unwinder, walking
 * from the hook, agreed the record was a frame's. That walk never agreed: the
 * runtime's own wrapper of `makecontext` is assembly with no unwind
 * directives (`parts/sigjump_make.c` on Linux, `parts/rebind_jump.c`'s
 * `hero_rebind_makecontext` on Darwin), and the walk ended there (lane
 * r-3259's sweep, 2026-12-12: the carving cases at `-O0` and `-O2`, 116 walks
 * on this Mac and 108 on Linux arm64, none agreed), at about 13.7
 * microseconds a carved range. Directives on the wrappers would let it agree,
 * and then a pair that copies the carving frame's own record agrees too, and C
 * changing that pair while the coroutine lives reads a live range as ended.
 * So a range carved from the thread's own stack ends where its coroutine
 * returns, where its base changes, where the thread is seen above it or inside
 * it once left, and where a thread is claimed over it; a stale range none of
 * those sees stays alive, the side that never reads a live range as ended. */
static _Atomic int hero_sig_stack_gone[HERO_SIG_STACKS];
/* Whether the range lies inside the stack of the thread that handed it to
 * `makecontext`, carved from it, record or not (lane stalerange, step 261c). */
static _Atomic int hero_sig_stack_own[HERO_SIG_STACKS];
/* The slots whose range is carved, one bit each, so a return from C asks
 * those alone (defect 3259): 20,000,000 returns, 256 slots handed out and
 * one carved, took 2.86 s asking every slot and 0.15 s asking the bits
 * (this Mac, 2026-12-12, -O2, beside other work). Written after
 * `hero_sig_stack_own` is set and after it is cleared, under the spin word,
 * and read without it, as that array is: a bit never stays clear over a
 * carved slot once its writer is done. */
_Static_assert(HERO_SIG_STACKS % 64 == 0, "the carved slots' bits fill whole words");
static _Atomic uint64_t hero_sig_stack_own_bits[HERO_SIG_STACKS / 64];
static void hero_sig_own_bit(int i, bool on) {
    uint64_t bit = (uint64_t)1 << (i % 64);
    if (on) {
        atomic_fetch_or(&hero_sig_stack_own_bits[i / 64], bit);
    } else {
        atomic_fetch_and(&hero_sig_stack_own_bits[i / 64], ~bit);
    }
}
/* Whether a switch or a jump this runtime saw left the range for another
 * stack and none seen since entered it: its coroutine suspended, if it lives
 * (`hero_sig_range_moved`, defect 3259). */
static _Atomic int hero_sig_stack_left[HERO_SIG_STACKS];
/* Every range ever carved lies inside `[hero_sig_carved_lo, hero_sig_carved_hi)`,
 * which only grows, written under the spin word before the slot's bit is
 * set: an address outside it lies in no carved range
 * (`hero_sig_range_moved`). */
static _Atomic uintptr_t hero_sig_carved_lo = UINTPTR_MAX;
static _Atomic uintptr_t hero_sig_carved_hi = 0;
/* The coroutine's base (0 for none), 16 bytes the runtime wrote at the
 * range's top as its coroutine first ran, and their two words
 * (`hero_sig_base_kept`). */
static _Atomic uintptr_t hero_sig_stack_base[HERO_SIG_STACKS];
static _Atomic uintptr_t hero_sig_stack_base_w0[HERO_SIG_STACKS];
static _Atomic uintptr_t hero_sig_stack_base_w1[HERO_SIG_STACKS];
static _Atomic int hero_sig_stack_carved = 0;

static void hero_sig_stack_put(int i, uintptr_t lo, uintptr_t hi) {
    atomic_fetch_add(&hero_sig_stack_seq[i], 1);
    atomic_store(&hero_sig_stack_lo[i], lo);
    atomic_store(&hero_sig_stack_hi[i], hi);
    atomic_fetch_add(&hero_sig_stack_seq[i], 1);
}

static void hero_sig_range_links(int i);

void hero_sig_known_stack(const void *context, bool held);
void hero_sig_known_stack(const void *context, bool held) {
    const ucontext_t *uc = (const ucontext_t *)context;
    if (uc == NULL) return;
    uintptr_t lo = (uintptr_t)uc->uc_stack.ss_sp;
    uintptr_t hi = lo + (uintptr_t)uc->uc_stack.ss_size;
    if (lo == 0 || hi <= lo) return;
    hero_handlers_remade(lo, hi);
    /* No record of the frame a carved range lies in is kept
     * (`hero_sig_stack_gone`, defect 3259's costs). */
    const HeroSignalStack *own = hero_sig_own();
    while (atomic_exchange(&hero_sig_stack_writing, 1) != 0) {
    }
    for (int i = 0; i < HERO_SIG_STACKS; i += 1) {
        uintptr_t l = atomic_load(&hero_sig_stack_lo[i]), h = atomic_load(&hero_sig_stack_hi[i]);
        if (h > l && l < hi && lo < h) {
            hero_sig_stack_put(i, 0, 0);
            if (atomic_exchange(&hero_sig_stack_own[i], 0) != 0) atomic_fetch_sub(&hero_sig_stack_carved, 1);
            hero_sig_own_bit(i, false);
        }
        if (atomic_load(&hero_sig_stack_ctx[i]) == (uintptr_t)context) atomic_store(&hero_sig_stack_ctx[i], 0);
    }
    unsigned at = atomic_fetch_add(&hero_sig_stack_next, 1) % HERO_SIG_STACKS;
    unsigned made = atomic_load(&hero_sig_stack_made);
    while (made <= at && !atomic_compare_exchange_weak(&hero_sig_stack_made, &made, at + 1)) {
    }
    int state = held ? HERO_SIG_RANGE_HELD : 0;
    /* A context another range's `uc_link` names, that range entered: the C
     * library may start this one whenever that coroutine ends. */
    for (int i = 0; i < HERO_SIG_STACKS; i += 1) {
        if ((unsigned)i == at || atomic_load(&hero_sig_stack_link[i]) != (uintptr_t)context) continue;
        int other = atomic_load_explicit(&hero_sig_stack_state[i], memory_order_relaxed);
        if ((other & HERO_SIG_RANGE_ENTERED) != 0 && (other & HERO_SIG_RANGE_ENDED) == 0) {
            state |= HERO_SIG_RANGE_ENTERED;
        }
    }
    atomic_store_explicit(&hero_sig_stack_state[at], state, memory_order_relaxed);
    atomic_store(&hero_sig_stack_ctx[at], (uintptr_t)context);
    atomic_store(&hero_sig_stack_link[at], (uintptr_t)uc->uc_link);
    if (atomic_exchange(&hero_sig_stack_own[at], 0) != 0) atomic_fetch_sub(&hero_sig_stack_carved, 1);
    hero_sig_own_bit((int)at, false);
    atomic_store(&hero_sig_stack_left[at], 0);
    atomic_store(&hero_sig_stack_gone[at], 0);
    atomic_store(&hero_sig_stack_base[at], 0);
    bool carved = own != NULL && own->hi > own->lo && lo >= own->lo && hi <= own->hi;
    atomic_store(&hero_sig_stack_own[at], carved ? 1 : 0);
    if (carved) {
        if (lo < atomic_load(&hero_sig_carved_lo)) atomic_store(&hero_sig_carved_lo, lo);
        if (hi > atomic_load(&hero_sig_carved_hi)) atomic_store(&hero_sig_carved_hi, hi);
        hero_sig_own_bit((int)at, true);
        atomic_fetch_add(&hero_sig_stack_carved, 1);
        /* From now on every return from C into the program reads where the
         * thread runs (`hero_c_returned`, `hero_sig_ranges_seen`). */
        if (atomic_load_explicit(&hero_c_watched, memory_order_relaxed) == 0) {
            atomic_store_explicit(&hero_c_watched, 1, memory_order_relaxed);
        }
    }
    hero_sig_stack_put((int)at, lo, hi);
    atomic_store_explicit(&hero_sig_stack_any, 1, memory_order_release);
    atomic_store(&hero_sig_stack_writing, 0);
    if ((state & HERO_SIG_RANGE_ENTERED) != 0) hero_sig_range_links((int)at);
}

/* The slot of the range `makecontext` was handed `context` for, -1 where none
 * stands. */
static int hero_sig_slot_of(uintptr_t context) {
    if (context == 0) return -1;
    for (int i = 0; i < HERO_SIG_STACKS; i += 1) {
        if (atomic_load(&hero_sig_stack_ctx[i]) != context) continue;
        if (atomic_load(&hero_sig_stack_hi[i]) > atomic_load(&hero_sig_stack_lo[i])) return i;
    }
    return -1;
}

/* The ranges down the chain of links from slot `i`, entered with it: the C
 * library starts each when the one before ends. A link already entered and not
 * ended, its own chain was entered when it was. */
static void hero_sig_range_links(int i) {
    for (int step = 0; step < HERO_SIG_STACKS; step += 1) {
        int next = hero_sig_slot_of(atomic_load(&hero_sig_stack_link[i]));
        if (next < 0 || next == i) return;
        int was = atomic_fetch_or_explicit(&hero_sig_stack_state[next], HERO_SIG_RANGE_ENTERED, memory_order_relaxed);
        if ((was & HERO_SIG_RANGE_ENDED) != 0) {
            atomic_fetch_and_explicit(&hero_sig_stack_state[next], ~HERO_SIG_RANGE_ENDED, memory_order_relaxed);
        } else if ((was & HERO_SIG_RANGE_ENTERED) != 0) {
            return;
        }
        i = next;
    }
}

/* Route A's switch to `context`: the range `makecontext` was handed it for,
 * where one was, entered (a pointer compared, nothing of the context read);
 * that range's slot, -1 where none was. */
static int hero_sig_range_switched(const void *context) {
    if (context == NULL || !atomic_load_explicit(&hero_sig_stack_any, memory_order_acquire)) return -1;
    int made = -1;
    for (int i = 0; i < HERO_SIG_STACKS; i += 1) {
        if (atomic_load(&hero_sig_stack_ctx[i]) == (uintptr_t)context) {
            atomic_fetch_or_explicit(&hero_sig_stack_state[i], HERO_SIG_RANGE_ENTERED, memory_order_relaxed);
            made = i;
        }
    }
    if (made >= 0) hero_sig_range_links(made);
    return made;
}

/* The top of the range in slot `i`, where a context `makecontext` made for it
 * starts (rule 4 judges a stack pointer by the byte below it, which is the
 * range's); false where the slot is being written or names no range now. */
static bool hero_sig_range_top(int i, uintptr_t *t) {
    unsigned before = atomic_load(&hero_sig_stack_seq[i]);
    uintptr_t l = atomic_load(&hero_sig_stack_lo[i]), h = atomic_load(&hero_sig_stack_hi[i]);
    if ((before & 1) != 0 || atomic_load(&hero_sig_stack_seq[i]) != before || h <= l) return false;
    *t = h;
    return true;
}

/* The slot of the known range holding `at`, -1 where none does. */
static int hero_sig_range_slot(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    if (!atomic_load_explicit(&hero_sig_stack_any, memory_order_acquire)) return -1;
    for (int i = 0; i < HERO_SIG_STACKS; i += 1) {
        unsigned before = atomic_load(&hero_sig_stack_seq[i]);
        uintptr_t l = atomic_load(&hero_sig_stack_lo[i]), h = atomic_load(&hero_sig_stack_hi[i]);
        if ((before & 1) != 0 || atomic_load(&hero_sig_stack_seq[i]) != before) continue;
        if (h > l && hero_sig_holds(l, h, at)) {
            *lo = l;
            *hi = h;
            return i;
        }
    }
    return -1;
}

/* A RANGE OUTLIVES THE MEMORY IT NAMES (lane stalerange): nothing removes it
 * but a later range over it, so a block carved from the thread's own stack by
 * a helper that has since returned, or a block given back and mapped again,
 * stays named here while the thread's own frames, or C's, stand in it. Every
 * question of which stack an address lies on asks `hero_sig_live_range`
 * below, a range a switch entered and no end was seen of, or one route A
 * holds: a range no switch entered, or whose coroutine ended, is the memory
 * it lies in again, as rule 4 has read it since defect 2706. Until then the
 * questions of a jump's landing, a jump's unwind, a `setcontext`'s callbacks
 * and C's stack at a callback asked this one, and a correct program was
 * stopped: a jump onto another thread's own stack made where its save lay in
 * such a range; a callback given 64 KiB where the thread's stack had
 * megabytes; the stacks of callbacks left by `setcontext` held until 1 GiB;
 * and the values a C jump abandons never released. The end's watch asks the
 * range holding a context for the context `makecontext` was handed for it,
 * whatever its life (`hero_ctx_watch_end`, `parts/sigjump_make.c`; defect
 * d-lane-closeprep3-7: until then it asked any range at all, and read a word
 * of a frame alive in a range a helper's returned frame once lent). */

/* Whether the range in slot `i`, carved from a thread's own stack, is gone:
 * known so, or its coroutine's base moved (`hero_stack_anchor_moved`), which
 * is then kept. A slot with no base is never gone here. Inside a signal. */
static bool hero_sig_range_gone(int i) {
    if (atomic_load_explicit(&hero_sig_stack_gone[i], memory_order_relaxed) != 0) return true;
    uintptr_t base = atomic_load(&hero_sig_stack_base[i]);
    if (base == 0 || !hero_stack_anchor_moved(hero_sig_own(), base, atomic_load(&hero_sig_stack_base_w0[i]),
                                              atomic_load(&hero_sig_stack_base_w1[i]))) {
        return false;
    }
    atomic_store_explicit(&hero_sig_stack_gone[i], 1, memory_order_relaxed);
    return true;
}

/* THE COROUTINE'S BASE (lane stalerange, the coordinator's (b); defect
 * 3259): the same call made again at the same depth after the carving frame
 * returned writes that frame's record with the same two words, and the range
 * reads alive (this Mac at `-O0`, the ABA probes). So a range carved from the
 * thread's own stack keeps a pair of its own, which the runtime itself writes at
 * its top as its coroutine first runs (`parts/sigjump_make.c`,
 * `hero_ctx_watch_end`, by `hero_stack_base_make`), where no frame of the
 * coroutine writes: its words change only where something else wrote over the
 * range's top, since the coroutine's return is seen first (`hero_ctx_end`) and
 * ends the range. Until then that pair was the record of the coroutine's own
 * function, found at a switch or a jump leaving the range by climbing the
 * frame register from there and accepted where it saved the runtime's own
 * return: an earlier coroutine's record left in the block at another depth,
 * which a frame register C forged at that switch named, was kept, and written
 * over by the live coroutine's own frames read it as gone. */
__attribute__((unused)) static bool hero_sig_base_wanted(int at) { return atomic_load(&hero_sig_stack_own[at]) != 0; }
__attribute__((unused)) static void hero_sig_base_kept(int at, uintptr_t base, uintptr_t w0, uintptr_t w1) {
    atomic_store(&hero_sig_stack_base_w0[at], w0);
    atomic_store(&hero_sig_stack_base_w1[at], w1);
    atomic_store(&hero_sig_stack_base[at], base);
}

/* WHETHER `sp` IS THE THREAD'S OWN FRAMES, as far as this runtime can tell
 * (defect 3259): not where a stack `makecontext` was handed holds it, a
 * range named here whatever its life (or a slot being written, which may),
 * nor on the alternate stack registered now. A stack pointer C runs at on a
 * block carved from the thread's own stack above a live range, a coroutine's
 * or a handler's, is C's choice, and the thread's own frames there would say
 * the range below is gone while its carving frame stands suspended under it
 * (`run/fixedbugs-3259-two-carvers-...`). Atomic loads and `sigaltstack`
 * alone, asked once a range would end: inside a signal. */
static bool hero_sig_alt_now(uintptr_t *lo, uintptr_t *hi);
static bool hero_sig_own_frames(uintptr_t sp) {
    unsigned made = atomic_load(&hero_sig_stack_made);
    for (int i = 0; i < (int)made; i += 1) {
        unsigned before = atomic_load(&hero_sig_stack_seq[i]);
        uintptr_t l = atomic_load(&hero_sig_stack_lo[i]), h = atomic_load(&hero_sig_stack_hi[i]);
        if ((before & 1) != 0 || atomic_load(&hero_sig_stack_seq[i]) != before) return false;
        if (h > l && hero_sig_holds(l, h, sp)) return false;
    }
    uintptr_t al = 0, ah = 0;
    return !(hero_sig_alt_now(&al, &ah) && hero_sig_holds(al, ah, sp));
}

/* THE THREAD SEEN ABOVE A RANGE CARVED FROM ITS OWN STACK (lane stalerange,
 * the coordinator's addition): `sp` a stack pointer this thread runs at now,
 * on its own stack, seen by a hook (a jump, a save, a switch, a callback's
 * decision). A stack grows down, so every byte of it below a frame that runs
 * is no frame's: a range carved from it that lies wholly below `sp` is gone,
 * whatever its record says. Atomic loads and stores alone: inside a signal.
 *
 * NO FRAME REGISTER IS ASKED HERE (defect 3259). Until then, on glibc
 * AArch64, a frame whose stack pointer lay in the range and whose frame
 * pointer, or the chain of records climbed from it, named a record above the
 * range's top read the range as gone: true of the thread's own code standing
 * in a stale range, and of no live coroutine whose frames keep records, since
 * glibc's `makecontext` starts its chain at 0. But a C function built without
 * records holds in that register whatever it chose, and from inside a live
 * coroutine its callback read the range as gone at a word above the top or a
 * pair inside naming one, and a callback 20,000 deep ran past the block at
 * exit 0 (`run/fixedbugs-3259-a-frame-register-...-where-c-calls-back-...`,
 * Linux arm64, -O0 and -O2). So a range ends only where this thread's stack
 * pointer, which no word of C's can move, is seen above it, here, as on
 * Darwin (`parts/rebind_entries.c`, `hero_rebind_ranges_seen`); where its
 * coroutine's base, which the runtime wrote where no frame of the coroutine
 * writes (`hero_sig_base_kept` above), changes; where its coroutine's function
 * returns (`hero_ctx_end`); and where a thread is claimed over it. A stale
 * range none of those sees stays alive: the side that never reads a live
 * range as ended.
 *
 * AND THE THREAD SEEN INSIDE A RANGE ITS COROUTINE LEFT (defect 3259's (vi)):
 * a range a switch or a jump this runtime saw left for another stack, and no
 * switch or jump it saw entered since (`hero_sig_range_moved`), holds no
 * running coroutine, so a stack pointer of this thread inside it, on no
 * alternate stack, is the thread's own frames, grown over the block once the
 * frame that carved it returned (ranges never overlap: a range named over
 * another removes it, `hero_sig_known_stack`), and the range is gone. Until
 * then the frame register above the block said so, and nothing else did
 * where a helper carved, abandoned its coroutine and, called again at the
 * same depth in one call from the program, called back from where the block
 * was: its record the same two words by a tail call, the base under an
 * alloca nothing wrote, and no return into the program between
 * (`run/fixedbugs-a-callback-c-calls-where-a-helper-abandoned-...`, -O2,
 * Linux arm64). What this rests on is the runtime's own record of the
 * switches it wraps; a switch into a left range by C's own means (an
 * assembly switch, or `sigreturn` into a context changed) is unseen. */
static void hero_sig_ranges_seen(const HeroSignalStack *own, uintptr_t sp) {
    if (atomic_load_explicit(&hero_sig_stack_carved, memory_order_relaxed) == 0) return;
    if (own == NULL || own->hi <= own->lo || sp < own->lo || sp >= own->hi) return;
    /* The carved slots alone (`hero_sig_stack_own_bits`), in the words the
     * slots ever handed out reach: a return from C asks this. */
    int words = (int)((atomic_load(&hero_sig_stack_made) + 63) / 64);
    int frames = -1; /* whether `sp` is the thread's own frames: -1 not asked yet */
    for (int w = 0; w < words; w += 1) {
        uint64_t bits = atomic_load_explicit(&hero_sig_stack_own_bits[w], memory_order_relaxed);
        while (bits != 0) {
            int i = w * 64 + __builtin_ctzll(bits);
            bits &= bits - 1;
            if (atomic_load_explicit(&hero_sig_stack_own[i], memory_order_relaxed) == 0) continue;
            uintptr_t l = atomic_load(&hero_sig_stack_lo[i]), h = atomic_load(&hero_sig_stack_hi[i]);
            if (h <= l || l < own->lo || h > own->hi) continue;
            if (atomic_load_explicit(&hero_sig_stack_gone[i], memory_order_relaxed) != 0) continue;
            if (sp < h) {
                /* (vi): inside a range its coroutine left, no handler of this
                 * thread's standing: a handler that interrupted the switch
                 * leaving it, between the hook's mark and the C library's
                 * switch, runs on the coroutine's own stack. */
                if (atomic_load_explicit(&hero_sig_stack_left[i], memory_order_relaxed) == 0 ||
                    own->depth > 0 || own->lost > 0 || !hero_sig_holds(l, h, sp)) {
                    continue;
                }
                uintptr_t al = 0, ah = 0;
                if (hero_sig_alt_now(&al, &ah) && hero_sig_holds(al, ah, sp)) continue;
                atomic_store_explicit(&hero_sig_stack_gone[i], 1, memory_order_relaxed);
                continue;
            }
            if (frames < 0) frames = hero_sig_own_frames(sp) ? 1 : 0;
            if (frames == 0) continue;
            atomic_store_explicit(&hero_sig_stack_gone[i], 1, memory_order_relaxed);
        }
    }
}

/* A SWITCH OR A JUMP THIS RUNTIME SAW (defect 3259's (vi)): the thread
 * leaves the stack at `from`, a frame of the hook, for the one at `to`, the
 * target's stack pointer, 0 where the target was not read; called last before
 * the C library's own switch or jump. The carved range holding `to` is
 * entered, its coroutine running; the carved range holding `from`, where `to`
 * lies outside it, is left, its coroutine suspended there. A target not read
 * may have entered any range, so every one is then read as entered: the side
 * that never reads a live range as ended. Atomic loads and stores alone, and
 * the thread's own record: inside a signal.
 *
 * WHAT IS SEARCHED FOR, AND WHAT IS NOT (defect 3259's costs): the ranges the
 * thread's last seen switch entered and left (`own`'s `range_in` and
 * `range_out`, NULL for none) are asked first, each believed only where its
 * slot, read as it stands, is carved and holds the address: ranges never
 * overlap, so that slot is the one a search would find. An address outside
 * every range ever carved (`hero_sig_carved_lo`, `hero_sig_carved_hi`) lies in
 * none. What neither answers is searched for, slot by slot: a round trip
 * between a coroutine and the frames that resume it is answered with no
 * search, where each switch searched every carved slot. */
#define HERO_SIG_UNANSWERED (-2)
static void hero_sig_range_hint(int i, uintptr_t from, uintptr_t to, int *f, int *t) {
    if (i < 0 || i >= HERO_SIG_STACKS) return;
    uint64_t bits = atomic_load_explicit(&hero_sig_stack_own_bits[i / 64], memory_order_relaxed);
    if ((bits & ((uint64_t)1 << (i % 64))) == 0) return;
    uintptr_t l = atomic_load(&hero_sig_stack_lo[i]), h = atomic_load(&hero_sig_stack_hi[i]);
    if (h <= l) return;
    if (*f == HERO_SIG_UNANSWERED && hero_sig_holds(l, h, from)) *f = i;
    if (*t == HERO_SIG_UNANSWERED && hero_sig_holds(l, h, to)) *t = i;
}

__attribute__((unused)) static void hero_sig_range_moved(HeroSignalStack *own, uintptr_t from, uintptr_t to) {
    if (atomic_load_explicit(&hero_sig_stack_carved, memory_order_relaxed) == 0) return;
    int words = (int)((atomic_load(&hero_sig_stack_made) + 63) / 64);
    if (to == 0) {
        for (int w = 0; w < words; w += 1) {
            uint64_t bits = atomic_load_explicit(&hero_sig_stack_own_bits[w], memory_order_relaxed);
            while (bits != 0) {
                int i = w * 64 + __builtin_ctzll(bits);
                bits &= bits - 1;
                atomic_store_explicit(&hero_sig_stack_left[i], 0, memory_order_relaxed);
            }
        }
        if (own != NULL) own->range_in = 0;
        return;
    }
    int f = HERO_SIG_UNANSWERED, t = HERO_SIG_UNANSWERED;
    if (own != NULL) {
        hero_sig_range_hint((int)own->range_in - 1, from, to, &f, &t);
        hero_sig_range_hint((int)own->range_out - 1, from, to, &f, &t);
    }
    uintptr_t cl = atomic_load(&hero_sig_carved_lo), ch = atomic_load(&hero_sig_carved_hi);
    if (f == HERO_SIG_UNANSWERED && !hero_sig_holds(cl, ch, from)) f = -1;
    if (t == HERO_SIG_UNANSWERED && !hero_sig_holds(cl, ch, to)) t = -1;
    if (f == HERO_SIG_UNANSWERED || t == HERO_SIG_UNANSWERED) {
        int sf = -1, st = -1;
        for (int w = 0; w < words; w += 1) {
            uint64_t bits = atomic_load_explicit(&hero_sig_stack_own_bits[w], memory_order_relaxed);
            while (bits != 0) {
                int i = w * 64 + __builtin_ctzll(bits);
                bits &= bits - 1;
                uintptr_t l = atomic_load(&hero_sig_stack_lo[i]), h = atomic_load(&hero_sig_stack_hi[i]);
                if (h <= l) continue;
                if (hero_sig_holds(l, h, to)) st = i;
                if (hero_sig_holds(l, h, from)) sf = i;
            }
        }
        if (f == HERO_SIG_UNANSWERED) f = sf;
        if (t == HERO_SIG_UNANSWERED) t = st;
    }
    if (t >= 0) atomic_store_explicit(&hero_sig_stack_left[t], 0, memory_order_relaxed);
    if (f >= 0 && f != t) atomic_store_explicit(&hero_sig_stack_left[f], 1, memory_order_relaxed);
    if (own != NULL) {
        own->range_in = t + 1;
        if (f >= 0 && f != t) own->range_out = f + 1;
    }
}

/* A THREAD'S OWN STACK IS ITS OWN FROM ITS START (lane stalerange): the
 * system gave `[lo, hi)` to a thread just claimed, so a range named over any
 * of it before is memory given back and taken again (a coroutine's stack
 * unmapped and mapped as this thread's, a thread's stack reused for the next):
 * gone. Called at the claim, before any of the thread's own code runs. */
__attribute__((unused)) static void hero_sig_ranges_claimed(uintptr_t lo, uintptr_t hi) {
    if (hi <= lo || !atomic_load_explicit(&hero_sig_stack_any, memory_order_acquire)) return;
    for (int i = 0; i < HERO_SIG_STACKS; i += 1) {
        uintptr_t l = atomic_load(&hero_sig_stack_lo[i]), h = atomic_load(&hero_sig_stack_hi[i]);
        if (h > l && l < hi && lo < h) atomic_store_explicit(&hero_sig_stack_gone[i], 1, memory_order_relaxed);
    }
}

/* What the known range holding `at` may hold now: 0 no coroutine's frames,
 * `HERO_SIG_RANGE_ENTERED` a coroutine a switch entered and none saw end,
 * `HERO_SIG_RANGE_HELD` a coroutine route A cannot see entered or ended. */
static int hero_sig_range_life(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    int i = hero_sig_range_slot(at, lo, hi);
    if (i < 0 || hero_sig_range_gone(i)) return 0;
    int state = atomic_load_explicit(&hero_sig_stack_state[i], memory_order_relaxed);
    if ((state & HERO_SIG_RANGE_ENTERED) != 0 && (state & HERO_SIG_RANGE_ENDED) == 0) return HERO_SIG_RANGE_ENTERED;
    return (state & HERO_SIG_RANGE_HELD) != 0 ? HERO_SIG_RANGE_HELD : 0;
}

/* The known range holding `at` that may hold a coroutine's frames now. */
static bool hero_sig_live_range(uintptr_t at, uintptr_t *lo, uintptr_t *hi) { return hero_sig_range_life(at, lo, hi) != 0; }

/* The top of the range that may hold a coroutine's frames now and holds the
 * frame at `frame`: where the frame walk ends (`parts/sigguard.c`, defect
 * 2852). */
static bool hero_sig_coroutine_top(uintptr_t frame, uintptr_t *top) {
    uintptr_t lo = 0;
    return hero_sig_live_range(frame, &lo, top);
}

/* THE KNOWN RANGE A FAULT AT `addr` MAY HAVE RUN OUT OF (defect 2870), for the
 * stack guard's handler (`parts/stack.c`), which asks no other and judges the
 * fault's witnesses itself: of the ranges `makecontext` was handed whose lowest
 * address lies above `addr`, with `sp` below their top, the one whose lowest
 * address lies nearest. Every known range, ended or not: the witnesses say a
 * stack ran out, and a range's life says only where a coroutine's frames may
 * be. Atomic loads alone, a slot read while written skipped. Unused under the
 * sanitizer, whose handler replaces the guard's. */
__attribute__((unused)) static bool hero_sig_range_above(uintptr_t addr, uintptr_t sp, uintptr_t *lo, uintptr_t *hi) {
    if (!atomic_load_explicit(&hero_sig_stack_any, memory_order_acquire)) return false;
    bool found = false;
    for (int i = 0; i < HERO_SIG_STACKS; i += 1) {
        unsigned before = atomic_load(&hero_sig_stack_seq[i]);
        uintptr_t l = atomic_load(&hero_sig_stack_lo[i]), h = atomic_load(&hero_sig_stack_hi[i]);
        if ((before & 1) != 0 || atomic_load(&hero_sig_stack_seq[i]) != before || h <= l) continue;
        if (addr >= l || sp >= h || (found && l >= *lo)) continue;
        *lo = l;
        *hi = h;
        found = true;
    }
    return found;
}

/* A switch to `context`, whose target's stack pointer is `at`, enters the
 * range holding it (a `swapcontext` or `setcontext`, called before anything
 * judges the target). A range that may hold no coroutine's frames now, one no
 * switch entered or whose coroutine ended, is entered only by a switch to the
 * very context `makecontext` was handed for it, which starts its coroutine or
 * starts it again (a pointer compared, nothing of the context read): any other
 * target there was saved by code running in the memory the range lies in, a
 * frame of the thread's own where a helper's returned frame once lent it
 * (lane stalerange). Until then a `setcontext` back to a context `getcontext`
 * saved there entered the dead range, and every question asked of the range's
 * life read a coroutine's stack where the thread's own frames stood: the
 * callbacks the switch left were held rather than given back, 1 GiB of them. */
static void hero_sig_range_entered(uintptr_t at, const void *context) {
    uintptr_t lo = 0, hi = 0;
    int i = hero_sig_range_slot(at, &lo, &hi);
    if (i < 0) return;
    if (atomic_load(&hero_sig_stack_ctx[i]) == (uintptr_t)context) {
        /* Started again, or resumed, on the range: a base something wrote
         * over meanwhile is no witness of this run, and is dropped, never
         * written again here, where the switch may still be refused. */
        uintptr_t base = atomic_load(&hero_sig_stack_base[i]);
        if (base != 0 && hero_stack_anchor_moved(hero_sig_own(), base, atomic_load(&hero_sig_stack_base_w0[i]),
                                                 atomic_load(&hero_sig_stack_base_w1[i]))) {
            atomic_store(&hero_sig_stack_base[i], 0);
        }
        atomic_store_explicit(&hero_sig_stack_gone[i], 0, memory_order_relaxed);
    }
    int state = atomic_load_explicit(&hero_sig_stack_state[i], memory_order_relaxed);
    bool live = !hero_sig_range_gone(i) &&
                (((state & HERO_SIG_RANGE_ENTERED) != 0 && (state & HERO_SIG_RANGE_ENDED) == 0) ||
                 (state & HERO_SIG_RANGE_HELD) != 0);
    if (!live && atomic_load(&hero_sig_stack_ctx[i]) != (uintptr_t)context) return;
    atomic_store_explicit(&hero_sig_stack_state[i], HERO_SIG_RANGE_ENTERED, memory_order_relaxed);
    hero_sig_range_links(i);
}

/* The alternate stack registered now, where one is. */
static bool hero_sig_alt_now(uintptr_t *lo, uintptr_t *hi) {
    stack_t alt;
    if (sigaltstack(NULL, &alt) != 0 || (alt.ss_flags & SS_DISABLE) != 0 || alt.ss_size == 0) return false;
    *lo = (uintptr_t)alt.ss_sp;
    *hi = *lo + (uintptr_t)alt.ss_size;
    return true;
}

/* Rule 4: the range of the stack a jump's target lies on, a coroutine's
 * first (a target inside a range `makecontext` handed out lies on that
 * coroutine, even where the range was carved out of the thread's own stack:
 * shape A, but only while the range may hold the coroutine's frames,
 * defect 2706: a range no switch entered or whose coroutine ended is the
 * thread's own memory again), then the thread's own, then the alternate stack registered now;
 * false where its extent is unknown, which proves no entry left. */
static bool hero_sig_target_range(const HeroSignalStack *own, uintptr_t t, uintptr_t *lo, uintptr_t *hi) {
    if (hero_sig_live_range(t, lo, hi)) return true;
    if (hero_sig_holds(own->lo, own->hi, t)) {
        *lo = own->lo;
        *hi = own->hi;
        return true;
    }
    uintptr_t al = 0, ah = 0;
    if (hero_sig_alt_now(&al, &ah) && hero_sig_holds(al, ah, t)) {
        *lo = al;
        *hi = ah;
        return true;
    }
    return false;
}

/* The stack holding `t` as an entry is judged by it: rule 4's, or another
 * claimed thread's own, where a context of that thread's goes on on this one,
 * or the alternate stack a handler that stands was parked on (defect 3539).
 * Asked only with a handler standing: it may walk the claims and the handlers. */
static bool hero_sig_stack_of(const HeroSignalStack *own, uintptr_t t, uintptr_t *lo, uintptr_t *hi) {
    return hero_sig_target_range(own, t, lo, hi) || hero_signal_another(own, t - 1, lo, hi) ||
           hero_handler_alternate(t, lo, hi);
}

/* The stack the handler of `e` lies on. */
static bool hero_sig_entry_stack(const HeroSignalStack *own, const HeroSigEntry *e, uintptr_t *lo, uintptr_t *hi) {
    if (e->alt_hi > e->alt_lo) {
        *lo = e->alt_lo;
        *hi = e->alt_hi;
        return true;
    }
    return hero_sig_stack_of(own, e->at, lo, hi);
}

/* `e`'s frames, left by a jump made below `here` (its frame lies on the
 * entry's stack where the jump is made there), kept as a span (`hero_lefts`,
 * `parts/sighandlers.c`). */
static void hero_sig_left_by_jump(HeroSignalStack *own, const HeroSigEntry *e, uintptr_t here) {
    uintptr_t slo = 0, shi = 0;
    if (!hero_sig_entry_stack(own, e, &slo, &shi)) return;
    uintptr_t lo = hero_sig_holds(slo, shi, here) && here < e->at ? here : slo;
    hero_signal_left_frames(own, e, lo, slo, shi);
}

/* A handler begins at `at`, `alt_lo..alt_hi` the alternate stack it lies on;
 * false where the record is full. */
static bool hero_sig_push(HeroSignalStack *own, uintptr_t at, uintptr_t alt_lo, uintptr_t alt_hi, int unsure,
                          uint64_t *serial) {
    uint64_t born = hero_signal_begin(own, at, alt_lo, alt_hi, unsure);
    if (born == 0) return false;
    if (alt_hi > alt_lo) own->alt_seen = 1;
    /* From now on every return from C into the program asks (panel 264's R3, `hero_c_watched`). */
    if (atomic_load_explicit(&hero_c_watched, memory_order_relaxed) == 0) {
        atomic_store_explicit(&hero_c_watched, 1, memory_order_relaxed);
    }
    *serial = born;
    return true;
}

/* A landing at `t` inside a handler still standing on `t`'s range (at or below
 * its wrapper's frame) runs that handler again (`sp_0`: a coroutine resumes the
 * handler that swapped to it by a jump into the handler's own buffer, not
 * through the swap). A handler on the alternate stack that a jump off it left
 * standing unsure whether it left (parked since defect 2918) is then one left
 * by a jump and jumped back into, and the refusal says so (REENTERED), as it
 * said while that jump dropped its entry and the landing pushed one. */
static void hero_sig_landing(HeroSignalStack *own, uintptr_t t) {
    uintptr_t lo = 0, hi = 0;
    if (hero_signal_none() || !hero_sig_stack_of(own, t, &lo, &hi)) return;
    for (int i = 0; i < own->depth; i += 1) {
        uint64_t number = 0;
        HeroSigEntry *e = hero_signal_line(own, i, &number);
        if (e == NULL || e->at < lo || e->at >= hi || e->at < t) continue;
        hero_signal_runs(own, number);
        if (e->alt_hi > e->alt_lo && e->unsure >= 3) e->unsure = 2;
    }
    /* And one another thread began, or ran last, is this thread's to run from
     * here (defect 3539). */
    (void)hero_signal_runs_there(own, lo, hi, t);
}

/* THIS THREAD RUNS AT `here`, on a stack that is not its own, where a switch this
 * runtime did not see may have taken it (a library's own, one in assembly): the
 * handlers whose frames it stands in run here (defect 3539). Whether any was not
 * known to. Asked off the thread's own stack alone. */
__attribute__((noinline, cold)) static bool hero_sig_arrived(HeroSignalStack *own, uintptr_t here) {
    uintptr_t lo = 0, hi = 0;
    if (hero_signal_none() || !hero_sig_stack_of(own, here, &lo, &hi)) return false;
    return hero_signal_runs_on(own, lo, hi, here);
}

/* The lines whose handlers the frame at `frame` lies inside, a bit each: on the
 * stack a handler's own frame lies on, below it; and where that stack is one this
 * runtime was never handed, one that runs, since a frame made elsewhere stands
 * in none that waits. */
static unsigned hero_sig_under(const HeroSignalStack *own, uintptr_t frame) {
    unsigned under = 0;
    for (int i = 0; i < own->depth; i += 1) {
        const HeroSigEntry *e = hero_signal_entry(own, i);
        uintptr_t lo = 0, hi = 0;
        if (e == NULL || frame >= e->at) continue;
        if (hero_sig_entry_stack(own, e, &lo, &hi) ? frame >= lo && frame < hi : !hero_signal_pinned(own, e)) under |= 1u << i;
    }
    return under;
}

/* A jump or a `setcontext` landing at `t` has been judged: a handler of another
 * thread's that still stands, and whose stack `t` is not on, is left to it. */
static void hero_sig_part(HeroSignalStack *own, uintptr_t t) {
    uintptr_t lo = 0, hi = 0;
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        const HeroSigEntry *e = own->lines[i].number != 0 ? hero_signal_entry(own, i) : NULL;
        if (e == NULL) continue;
        if (hero_sig_entry_stack(own, e, &lo, &hi) ? !(t - 1 >= lo && t - 1 < hi) : hero_sig_stack_of(own, t, &lo, &hi)) {
            hero_signal_parted(own, i);
        }
    }
    hero_signal_trim(own);
}

/* Whether a landing at `t` is in the frames of a handler this thread does not
 * run (defect 3539). One read where no handler stands in the process. */
static bool hero_sig_lands_in(const HeroSignalStack *own, uintptr_t t) {
    uintptr_t lo = 0, hi = 0, at = 0;
    return !hero_signal_none() && hero_sig_stack_of(own, t, &lo, &hi) &&
           hero_handler_topmost(own->who, lo, hi, t, UINTPTR_MAX, &at) != 0;
}

/* Whether any entry stands. */
static inline bool hero_sig_standing(HeroSignalStack *own) { return hero_signal_in_any(own); }

/* The same asked at a hook, whose frame `here` says where the thread runs. Two
 * reads where no handler stands in the process. */
static inline bool hero_sig_standing_at(HeroSignalStack *own, uintptr_t here) {
    if (hero_signal_none()) return own->lost > 0;
    if (here < own->lo || here >= own->hi) (void)hero_sig_arrived(own, here);
    return hero_signal_in_any(own);
}

/* Rules 4 to 6 at a jump whose target's stack pointer is `t` (`by_jump`: the
 * jump never comes back, as `longjmp` and `setcontext` do not): an entry
 * nothing pins is left where the target lies on the entry's range above it,
 * or where the jump leaves the alternate stack the entry was pushed on.
 * `bound`: `t` is route A's bound, a frame just below the true target's stack
 * pointer (`sigjump_record.c`), never the target itself (panel 264's R5). */
/* A save point made at `frame` (the save hooks and the swap): every entry
 * standing whose own stack holds the frame, below the entry's, has had a save
 * made inside its handler's frames, which can switch back into them however
 * the handler is later left (defect 2872). An entry whose stack is not known
 * is marked too, so it is judged as before. */
static void hero_sig_saved_at(HeroSignalStack *own, uintptr_t frame) {
    if (own == NULL) return;
    for (int i = 0; i < own->depth; i += 1) {
        HeroSigEntry *e = hero_signal_entry(own, i);
        if (e == NULL || frame >= e->at) continue;
        uintptr_t lo = 0, hi = 0;
        if (!hero_sig_entry_stack(own, e, &lo, &hi) || (frame >= lo && frame < hi)) e->saved = 1;
    }
}

/* `parts/cbstack.c`, included later: the runtime stack this thread mapped
 * holding `at`, read in the thread's own record and never in the registry's
 * 8,192 slots (defect 3316; `parts/sigfiber.c` asks it too); and the stack of
 * the runtime's own holding it, a callback's or this thread's decision
 * stack. */
static bool hero_cb_mine_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi);
static bool hero_cb_own_stack_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi);
/* `parts/cbstack.c`: whether `t` lies on a runtime stack of the callback the
 * thread runs or one it is nested under, its chain's records alone. */
static bool hero_cb_chain_holds(uintptr_t t);

/* `parts/cbstack.c`, included later: whether a landing at `t` lies back in
 * the C call that entered the callback the signal interrupted, across its
 * door: 1 where it does, 0 where it does not, -1 where C's stack is not known
 * for every callback of the chain. */
static int hero_cb_back_across(uintptr_t int_sp, uintptr_t t, bool bound);

/* WHETHER A JUMP TO `t` LANDS BACK IN THE CALL THE SIGNAL OF `e` INTERRUPTED
 * (panel 262's R1: a handler ends where C jumps out of it back into a call the
 * signal interrupted), three answers (panel 264's R1): 1 where it does, on
 * the stack holding the stack pointer the signal interrupted, at or above it,
 * or back across a callback's door into the C call that entered the callback
 * it interrupted; 0 where it does not; -1 where this runtime cannot tell,
 * the interrupted stack pointer not read, its stack not known, the signal
 * one that interrupted an older handler on the alternate stack (below), or
 * `t` route A's bound lying where the true target may be on either side of
 * the answer (`bound`, panel 264's R5). Until
 * panel 264 the question had two answers, *cannot tell* read as *not back*,
 * and asked one stack's addresses, so a jump back across a door read as a
 * jump elsewhere. */
static int hero_sig_back_into_one(const HeroSignalStack *own, const HeroSigEntry *e, uintptr_t t, bool bound) {
    uintptr_t lo = 0, hi = 0, clo = 0, chi = 0;
    if (e->int_sp == 0) return -1;
    /* The ffi-pragmatist's (f) (panel 264): a signal that interrupted code on
     * the alternate stack above this handler's own frames interrupted an older
     * handler there, standing or being left by a jump still in flight (a
     * second tick landing inside the first handler's `siglongjmp`, after it
     * unblocked the signal and before it left that stack); this entry alone
     * cannot tell where that handler's signal came from. */
    if (e->alt_hi > e->alt_lo && e->int_sp > e->at && e->int_sp < e->alt_hi) return -1;
    int across = hero_cb_back_across(e->int_sp, t, bound);
    if (across != 0) return across;
    if (!hero_sig_stack_of(own, e->int_sp, &lo, &hi)) {
        /* The signal interrupted this thread, so the stack it interrupted is
         * one this thread stands on, which its own record names: the
         * registry's 8,192 slots read one by one here were most of a jump's
         * time out of a handler under MemorySanitizer at -O0 (defect 3316). */
        if (!hero_cb_mine_of(e->int_sp - 1, &lo, &hi)) return -1;
        /* A stack of the runtime's own that no callback current names: the
         * signal interrupted the runtime's code entering or ending a
         * callback (step 232b's words), so the call it interrupted is C's
         * into a callback no record names, and a landing off that stack
         * cannot be placed against it (lane r264's gate:
         * `fixedbugs-a-jump-out-of-a-handler-interrupting-a-callback-gives-
         * its-records-back` was parked there, an end by panel 262's R1). */
        if (!hero_sig_holds(lo, hi, t) && !hero_cb_chain_holds(e->int_sp)) return -1;
    }
    if (hero_sig_live_range(t, &clo, &chi) && !hero_sig_holds(clo, chi, e->int_sp)) return 0;
    if (!hero_sig_holds(lo, hi, t)) return 0;
    if (t >= e->int_sp) return 1;
    /* Route A's bound (`bound`) lies below the true target, on its stack:
     * below the interrupted stack pointer, the target may lie at or above
     * it (panel 264's R5). */
    return bound ? -1 : 0;
}

/* The question for the handler of `e`: its own answer, or 1 where the
 * landing lies back in a call an older handler still standing interrupted
 * (panel 264's (a4)): the inner of two nested handlers jumping to a buffer
 * the runner saved before either began leaves both, an end by R1's words,
 * since the inner signal interrupted the outer handler's call and with it the
 * call the outer signal interrupted (`fixedbugs-2745-a-nested-handler-...`).
 * -1 where no answer is 1 and one cannot tell. */
static int hero_sig_back_into(const HeroSignalStack *own, const HeroSigEntry *e, uintptr_t t, bool bound) {
    int mine = hero_sig_back_into_one(own, e, t, bound);
    if (mine == 1) return 1;
    int unknown = mine < 0;
    for (int i = 0; i < own->depth; i += 1) {
        const HeroSigEntry *o = hero_signal_entry(own, i);
        if (o == e) break; /* listed innermost last: the rest began inside it */
        if (o == NULL) continue;
        int b = hero_sig_back_into_one(own, o, t, bound);
        if (b == 1) return 1;
        if (b < 0) unknown = 1;
    }
    return unknown ? -1 : 0;
}

/* Whether a jump from `here` to `t` leaves the handler of `e` by leaving the
 * stack its frames lie on, where the jump is made inside the handler's frames
 * and lands on another stack: 2 where a save point was made inside those
 * frames since the handler began, which can switch back into them; else 1
 * where the landing is back in the call the signal interrupted, or where this
 * runtime cannot tell (the handler left, as before panel 264: its return
 * through the wrapper, `hero_sig_returned`, answers a wrong reading), and 6
 * where it is not (panel 264's R1: parked, a save point this runtime cannot
 * see, the program's own assembly or a library's own context switch, may
 * bring the handler back, so the next callback is refused, OFFSTACK); 0
 * otherwise. Two shapes, one case: a handler on a coroutine's stack landing
 * off it (defect 2872, `ck`), and its mirror, a handler on the thread's own
 * stack landing on a coroutine's (lane sig-family-3: `as_0`, panel 257's
 * cost, was refused in ONSTACK's words though its handler saved nothing a
 * switch could come back through). A handler on an alternate stack is rule
 * 6's: a jump leaving that stack leaves it, or parks it
 * (`hero_sig_parked_off_alt`). Until panel 264 every such jump with no save
 * seen left the handler, and a save the runtime cannot see brought it back
 * after the program's function had run (defect 2919). */
static int hero_sig_off_stack(const HeroSignalStack *own, const HeroSigEntry *e, uintptr_t here, uintptr_t t, bool bound) {
    uintptr_t lo = 0, hi = 0, clo = 0, chi = 0;
    if (e->alt_hi > e->alt_lo) return 0;
    if (hero_sig_live_range(e->at, &lo, &hi)) {
        if (t - 1 >= lo && t - 1 < hi) return 0;
    } else if (hero_sig_holds(own->lo, own->hi, e->at)) {
        /* No stack of the runtime's own lies inside the thread's, so an entry
         * on the thread's stack is asked nothing of them (defect
         * d-lane-sig4-3): until then every jump out of such a handler read
         * the 8,192 slots of their registry, the cost that let a watchdog's
         * handlers nest past the thread's stack where C alone did not. */
        if (!hero_sig_live_range(t, &clo, &chi)) return 0;
        lo = own->lo;
        hi = own->hi;
    } else if (hero_cb_own_stack_of(e->at, &lo, &hi)) {
        /* A handler on a stack of the runtime's own, interrupting a callback
         * running there (panel 263's route (b''), `parts/cbstack.c`), left by a
         * jump landing off it: the watchdog of panel 262's R5 case, whose
         * handler jumps from that stack to C's (the route's gate, 2026-11-28);
         * or interrupting the decision the stub makes on the thread's decision
         * stack before the callback runs (defect d-lane-sig4-3). */
        if (t - 1 >= lo && t - 1 < hi) return 0;
    } else {
        return 0;
    }
    if (here < lo || here >= e->at) return 0;
    if (e->saved) return 2;
    return hero_sig_back_into(own, e, t, bound) == 0 ? 6 : 1;
}

/* A HANDLER ON THE ALTERNATE STACK, LEFT BY A JUMP OFF IT (rule 6, defect
 * 2918): the jump leaves the handler where it lands back in the call the
 * signal interrupted, a save made inside the handler or not; where it is made
 * inside the handler's own frames and lands anywhere else (a coroutine's
 * stack, say), after a save point was made inside those frames that can
 * switch back into them, it parks the handler, as a handler on a coroutine's
 * stack is parked (defect 2872); else it leaves it, as before. Until then
 * every jump off the alternate stack left its handler, and a handler that
 * saved by `sigsetjmp` inside itself, jumped into a coroutine, and was jumped
 * back into after the coroutine called the program's function had that
 * function run while it stood (`mx_3` in Linux arm64, lane sig-family-3).
 * And with no save seen, it parks the handler where the landing is surely not
 * back in that call (panel 264's R1, defect 2919: a save point this runtime
 * cannot see may switch back into those frames), told OFFSTACK; where it
 * cannot tell, it leaves it, as before. */
static bool hero_sig_parked_off_alt(const HeroSignalStack *own, const HeroSigEntry *e, uintptr_t here, uintptr_t t,
                                    bool bound) {
    if (here < e->alt_lo || here >= e->at) return false;
    int b = hero_sig_back_into(own, e, t, bound);
    return e->saved ? b != 1 : b == 0;
}

/* `parts/cbstack.c`, later in this unit: the frame a jump is made from, as an
 * entry's stack sees it (defect d-lane-r29measure-3). */
static uintptr_t hero_cb_hook_here(uintptr_t here, uintptr_t at);

/* `here` the frame making the jump, on the stack it is made from: a jump's
 * hook passes its wrapper's, its work running on the decision stack
 * (`hero_cb_hook_run`, defect d-lane-r29measure-3). */
static void hero_sig_prune_at(HeroSignalStack *own, uintptr_t t, bool by_jump, bool bound, uintptr_t here) {
    uintptr_t lo = 0, hi = 0;
    bool ranged = hero_sig_stack_of(own, t, &lo, &hi);
    /* A jump onto a coroutine's stack that an entry survives is told as such
     * (`unsure` 3, defect 2705; 4 where route A holds the range and saw no
     * switch into it, defect 2745): the words say what the runtime judged. */
    uintptr_t clo = 0, chi = 0;
    int life = by_jump ? hero_sig_range_life(t, &clo, &chi) : 0;
    bool oncoroutine = life != 0;
    /* THE HANDLERS THE RECORD HAD NO ROOM FOR (`lost`, defect d-lane-cposix-2)
     * run nested inside its innermost entry: a jump that leaves that entry
     * leaves them too, and they are counted no more. */
    int inner = own->depth - 1;
    while (inner >= 0 && hero_signal_entry(own, inner) == NULL) inner -= 1;
    uint64_t innermost = inner >= 0 ? own->lines[inner].serial : 0;
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        HeroSigEntry *e = i < own->depth ? hero_signal_entry(own, i) : NULL;
        if (e == NULL || hero_signal_pinned(own, e)) continue;
        /* The frame the jump is made from as this entry's stack sees it, where a
         * hook's work on the decision stack made it (`hero_cb_hook_here`). */
        uintptr_t here_e = hero_cb_hook_here(here, e->at);
        /* Panel 264, the ffi-pragmatist's (e): a jump made in frames at or
         * above a standing entry on its own range, or off the alternate stack
         * an entry stands on, is made where an unseen switch (a library's own,
         * Boost.Context's `jump_fcontext`) took the thread away from that
         * handler's frames: it does not leave them, and the entry stands. An
         * entry a landing pushed (`unsure` 2) stands at that landing, not at a
         * wrapper's frame, and its handler runs on above it. */
        bool above_all = ranged && e->at >= lo && e->at < hi && e->at <= t;
        bool above = above_all && !(e->unsure != 2 && here_e >= e->at && here_e < hi);
        bool left_alt = by_jump && e->alt_hi > e->alt_lo && !hero_sig_holds(e->alt_lo, e->alt_hi, t) &&
                        here_e >= e->alt_lo && here_e < e->alt_hi;
        int off = by_jump ? hero_sig_off_stack(own, e, here_e, t, bound) : 0;
        if (left_alt && hero_sig_parked_off_alt(own, e, here_e, t, bound)) {
            left_alt = false;
            off = e->saved ? 2 : 6;
        }
        if (above || left_alt || off == 1) {
            /* A handler of another thread's: what its signal interrupted is that
             * thread's step, which no question asked on this one finds open
             * (`hero_signal_jump_checked`). */
            if (own->lines[i].number != 0 && e->step != 0) hero_signal_jump_stop(e->step);
            hero_sig_left_by_jump(own, e, here_e);
            hero_signal_drop(own, i);
            continue;
        }
        if (oncoroutine && e->unsure == 0) {
            e->unsure = life == HERO_SIG_RANGE_ENTERED ? 3 : 4;
        } else if (off == 2 && e->unsure == 0) {
            e->unsure = 5;
        } else if (off == 6 && e->unsure == 0) {
            e->unsure = 6;
        }
        /* Why the entry still stands with no mark, for the refusal's words
         * alone (STANDING's, rewritten by panel 264's R5): the jump was made
         * off the handler's frames, from where a switch this runtime cannot
         * see took the thread, (e) above; or it landed on a stack this
         * runtime was never handed, which it cannot place against them. */
        if (by_jump && e->unsure == 0) {
            bool alt_all = e->alt_hi > e->alt_lo && !(hero_sig_holds(e->alt_lo, e->alt_hi, t));
            if ((above_all && !above) || (alt_all && !(here_e >= e->alt_lo && here_e < e->alt_hi))) {
                e->kept = HERO_SIG_KEPT_AWAY;
            } else if (!ranged && !hero_cb_chain_holds(t)) {
                e->kept = HERO_SIG_KEPT_UNPLACED;
            }
        }
    }
    if (by_jump && own->lost > 0 && innermost != 0 && hero_handler_of(innermost, NULL) == NULL) own->lost = 0;
}

static void hero_sig_prune_to(HeroSignalStack *own, uintptr_t t, bool by_jump, bool bound) {
    hero_sig_prune_at(own, t, by_jump, bound, (uintptr_t)__builtin_frame_address(0));
}

/* A JUMP OF THE SETJMP FAMILY FROM `here` TO `t`, where a handler stands or `t`
 * lies in one's frames: the handlers it lands in run here, those it leaves are
 * over, and another thread's it only goes away from is that thread's again.
 * With every signal but a fault's held. */
static void hero_sig_judge(HeroSignalStack *own, uintptr_t t, bool bound, uintptr_t here) {
    sigset_t was;
    hero_signal_hold_all(&was);
    hero_sig_landing(own, t);
    hero_sig_prune_at(own, t, true, bound, here);
    hero_sig_part(own, t);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* The same for a `setcontext` (rule 6): a target on a coroutine's stack leaves
 * the entries on that stack above it and holds every other until its handler
 * ends or is resumed; any other target is a jump's. */
static void hero_sig_judge_set(HeroSignalStack *own, uintptr_t t, bool bound) {
    sigset_t was;
    hero_signal_hold_all(&was);
    hero_sig_landing(own, t);
    uintptr_t lo = 0, hi = 0;
    if (hero_sig_live_range(t, &lo, &hi)) {
        hero_sig_prune_to(own, t, false, bound);
        for (int i = 0; i < own->depth; i += 1) {
            HeroSigEntry *e = hero_signal_entry(own, i);
            if (e == NULL) continue;
            e->held = 1;
            if (!(e->at >= t && e->at < hi)) e->resumed = 0;
        }
    } else {
        hero_sig_prune_to(own, t, true, bound);
    }
    hero_sig_part(own, t);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* THE HANDLERS AT A SWAP FROM THE FRAME `me` TO `t` (0 where the target was not
 * read): those it lands in run here, and then every one this thread lists is
 * suspended (rule 5), each one's number in `marks`, their count the answer;
 * `beneath` says which the frame itself stands in. */
__attribute__((noinline)) static int hero_sig_swap_leaves(HeroSignalStack *own, uintptr_t me, uintptr_t t, uint64_t *marks,
                                                      unsigned *beneath) {
    __asm__ volatile("");
    if (!hero_sig_standing_at(own, me) && !(t != 0 && hero_sig_lands_in(own, t))) return 0;
    sigset_t was;
    hero_signal_hold_all(&was);
    unsigned under = hero_sig_under(own, me);
    hero_signal_leaving(own);
    if (t != 0) hero_sig_landing(own, t);
    int n = hero_signal_suspend(own, marks, under, beneath);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    return n;
}

/* A JUMP OR A `setcontext` FROM `here` TO `t` ON A THREAD OF C'S THIS RUNTIME
 * KEEPS NO RECORD OF: a handler of a claimed thread's it runs in, and leaves for
 * a frame above it on one stack, is over (defect 3539). Anything else it does
 * is judged when a thread with a record meets the handler again. */
__attribute__((noinline, cold)) static void hero_sig_judge_bare(uintptr_t here, uintptr_t t) {
    uintptr_t lo = 0, hi = 0, at = 0;
    if (!hero_sig_live_range(here, &lo, &hi) || !(t - 1 >= lo && t - 1 < hi)) return;
    sigset_t was;
    hero_signal_hold_all(&was);
    for (uint64_t number; (number = hero_handler_topmost(UINT64_MAX, here, hi, 0, t + 1, &at)) != 0;) {
        int step = hero_handlers[number & HERO_SIG_HANDLER_SLOT].step;
        if (step != 0) hero_signal_jump_stop(step);
        if (!hero_handler_over(number)) break;
        hero_left_add(here, at, lo, hi, 0);
    }
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* Rule 6's last sentence: a jump that lands inside the frames of a handler a
 * jump left, where the thread has not run since (`hero_left_holds`), lands
 * in that handler's frames (shape R: a handler left by a jump out and jumped
 * back into, from its own stack or another), and one that lands on the
 * alternate stack from outside it lands in frames only a signal's delivery
 * puts there. Either stands as an entry of its own, unsure, until a jump above
 * it, the end of a handler pushed before it, or a jump leaving the alternate
 * stack it lies on, proves it left. A landing below the frame making the jump
 * elsewhere is no handler's (defect 2855): a coroutine on a stack carved from
 * the thread's own, entered by a switch the runtime never sees, lands below
 * itself when it leaves for good to its host's save point. */
static void hero_sig_reentered(HeroSignalStack *own, uintptr_t t, bool below, uintptr_t here);

static void hero_sig_reenter_at(HeroSignalStack *own, uintptr_t t, uintptr_t here) {
    bool held = hero_left_holds(t);
    uintptr_t lo = 0, hi = 0;
    if (!held && atomic_load(&hero_lefts_lost)) held = hero_sig_target_range(own, here, &lo, &hi) && hero_sig_holds(lo, hi, t) && t < here;
    hero_sig_reentered(own, t, held, here);
}

static void hero_sig_reenter(HeroSignalStack *own, uintptr_t t) {
    hero_sig_reenter_at(own, t, (uintptr_t)__builtin_frame_address(0));
}

/* The landing at `t` judged once it is known whether it lies below the frame
 * making the jump (`here`, on the jumping stack): route C knows it by the two
 * addresses; route A, whose `t` is only a bound of the target, by its record
 * naming a handler no longer standing (`sigjump_record.c`). */
static void hero_sig_reentered(HeroSignalStack *own, uintptr_t t, bool below, uintptr_t here) {
    uintptr_t lo = 0, hi = 0, al = 0, ah = 0;
    /* The alternate stack is asked only where it can matter: a landing below,
     * whose entry records it, or a thread a handler once ran on it. */
    bool alt = (below || own->alt_seen) && hero_sig_alt_now(&al, &ah) && hero_sig_holds(al, ah, t);
    bool into_alt = alt && own->alt_seen && !(here >= al && here < ah);
    if (!below && !into_alt) return;
    /* A landing at or below a handler still standing on the target's range
     * resumes that handler's own frames (a coroutine swapping back into the
     * handler that swapped to it): the standing entry already refuses, in the
     * true words, and outlives anything pushed here. */
    if (hero_sig_stack_of(own, t, &lo, &hi)) {
        for (int i = 0; i < own->depth; i += 1) {
            const HeroSigEntry *e = hero_signal_entry(own, i);
            if (e != NULL && e->at >= lo && e->at < hi && e->at >= t) return;
        }
    }
    uint64_t serial = 0;
    if (!hero_sig_push(own, t, alt ? al : 0, alt ? ah : 0, 2, &serial)) own->lost += 1;
}

/* THE HANDLER OF `mine` RETURNED THROUGH ITS WRAPPER (`parts/siginstall.c`),
 * which this runtime always sees (panel 264's R1, its R-d''): a handler that
 * returns ran in its own frames, so where its entry no longer stands this
 * runtime judged it left by a jump and was wrong, and where it stands parked
 * by a jump with no save point seen (`unsure` 3, 4 or 6), something brought
 * it back that this runtime cannot see, the program's own assembly or a
 * library's own context switch: either way the program may have run while the
 * handler was still to run again, and it is stopped here, at the one point
 * left where the runtime can tell (defect 2919's shapes the jump could not be
 * placed for, and `as_8`'s, where C returns to the program with no callback
 * at all). */
static void hero_sig_returned(uint64_t mine) {
    const HeroSigEntry *e = hero_handler_of(mine, NULL);
    int u = e != NULL ? e->unsure : 0;
    if (e == NULL || ((u == 3 || u == 4 || u == 6) && e->saved == 0)) hero_signal_returned_refuse();
}

/* Every standing entry marked as one a jump this file could not follow may
 * have left: the refusal then says so. */
static void hero_sig_mark_unsure(HeroSignalStack *own) {
    for (int i = 0; i < own->depth; i += 1) {
        HeroSigEntry *e = hero_signal_entry(own, i);
        if (e != NULL && e->unsure == 0) e->unsure = 1;
    }
}

/* The serial of the innermost entry standing, 0 for none. */
static uint64_t hero_sig_innermost(const HeroSignalStack *own) {
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        if (hero_signal_entry(own, i) != NULL) return own->lines[i].serial;
    }
    return 0;
}

/* The thunk's question (`parts/sigguard.c`): any entry standing refuses, on
 * whatever stack and however pinned (a handler suspended by a swap is still
 * handling its signal), told as unsure where the innermost is marked so and
 * as switched where it is pinned by a swap or a `setcontext`. No prune by the
 * thunk's own frame (rule 5). */
__attribute__((noinline, cold)) static int hero_sig_inside_which(HeroSignalStack *own) {
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        const HeroSigEntry *e = hero_signal_entry(own, i);
        if (e == NULL) continue;
        if (e->unsure) {
            return e->unsure == 2   ? HERO_SIG_REENTERED
                   : e->unsure == 3 ? HERO_SIG_ONSTACK
                   : e->unsure == 4 ? HERO_SIG_HELD
                   : e->unsure == 5 ? HERO_SIG_PARKED
                   : e->unsure == 6 ? HERO_SIG_OFFSTACK
                                    : HERO_SIG_UNSURE;
        }
        if (hero_signal_switched(own, e)) return HERO_SIG_SWITCHED;
        return e->kept == HERO_SIG_KEPT_AWAY       ? HERO_SIG_AWAY
               : e->kept == HERO_SIG_KEPT_UNPLACED ? HERO_SIG_UNPLACED
                                                   : HERO_SIG_INSIDE;
    }
    return own->lost > 0 ? HERO_SIG_INSIDE : HERO_SIG_OUTSIDE;
}

/* Two reads where the thread's list is empty, as at every callback C makes
 * outside a signal. */
static inline int hero_sig_inside(HeroSignalStack *own) {
    if (own == NULL || (own->depth == 0 && own->lost == 0)) return HERO_SIG_OUTSIDE;
    return hero_sig_inside_which(own);
}

#endif
