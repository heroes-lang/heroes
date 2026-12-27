/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/rebind_entries.c — Darwin's route D-rebind, part of `parts/rebind.c`
 * (read its module doc first): the entries: the handlers this thread is
 * inside, and what a jump, a swap or a delivery does to them (rules 4 to 8)
 * (panel 255's R1, defects 2679 and 2702; design.md §1.12, §4.19). Needs the
 * files `rebind.c` names before it. */

#if defined(__APPLE__)

/* The claimed thread's record, never a thread-local access; NULL on a thread
 * nothing claimed, where the thunk refuses anyway. */
static HeroSignalStack *hero_rebind_own(void) { return hero_signal_own_now(); }

/* THE STACKS `makecontext` HANDS OUT (rule 7): each context's stack, read from
 * the context the program hands `makecontext` (the C library reads and zeroes
 * the same range next), kept until a later one overlaps it. Written under a
 * spin word (`makecontext` is no signal-safe call), read slot by slot under a
 * sequence word: a slot read while written is skipped, so a target there is
 * judged by the thread's own and alternate stacks, or as unknown. */
#define HERO_REBIND_STACKS 256
static _Atomic unsigned hero_rebind_stack_seq[HERO_REBIND_STACKS];
static _Atomic uintptr_t hero_rebind_stack_lo[HERO_REBIND_STACKS];
static _Atomic uintptr_t hero_rebind_stack_hi[HERO_REBIND_STACKS];
static _Atomic unsigned hero_rebind_stack_next = 0;
/* How many slots were ever handed out, at most HERO_REBIND_STACKS: a return
 * from C asks the ranges (defect 3259), and a slot past this count never
 * named one. Raised from the slot handed out and never lowered, since the
 * counter above wraps after 2^32 contexts. */
static _Atomic unsigned hero_rebind_stack_made = 0;
static _Atomic int hero_rebind_stack_writing = 0;
/* Whether `makecontext` ever named a stack: until it does, no range is asked
 * for (a jump outside every handler then costs one decode and two compares). */
static _Atomic int hero_rebind_stack_any = 0;

/* THE LIFE OF A RANGE (defect 2706). A range `makecontext` was given may hold a
 * coroutine's frames only between two events this file sees: a switch INTO it
 * (a `swapcontext` or `setcontext` whose target lies there) and the end of that
 * switch's coroutine, which is its function returning. Darwin's C library
 * calls the function from its own `_ctx_start`, which then calls `_ctx_done`
 * to switch to the context's `uc_link`, both unseen; so at the first switch
 * this file sees into a context `makecontext` made and nothing has run yet,
 * the function `_ctx_start` will call becomes `hero_rebind_ctx_tramp`
 * (`rebind_jump.c`), which calls the program's function and, once it has
 * returned, tells the range its coroutine ended (`hero_rebind_range_ended`).
 * A coroutine leaves its range alive by any switch or jump, seen or not, and
 * dead only by that return: no absence of a witness is read as an end
 * (defect 2868; until then the end was judged where a swap into the range
 * returned with no switch made from the range meanwhile and the context
 * switched to not moved, which a yield by a switch the runtime never sees,
 * saving into another context, also leaves). A range no switch entered, or
 * whose coroutine ended, holds no coroutine's frames: a save point in it was
 * made by the thread's own code in memory a helper's returned frame once lent
 * `makecontext` (panel 257's `fp3` and the critic's `n6`), and a jump to it is
 * judged on the stack it lies on, the thread's own, where a target above a
 * handler leaves it. A switch into the range clears its end again. A context
 * a switch this file never sees enters first keeps `_ctx_start`'s call, so
 * its coroutine's end is never seen: its range, once entered, stays so.
 *
 * A COROUTINE THE C LIBRARY STARTS THROUGH ANOTHER'S `uc_link` (defect 2850)
 * is entered by no switch the program makes (Darwin's `_ctx_done` switches to
 * it): the link is learned where `makecontext` reads it, a range whose
 * coroutine is entered holds every range down its chain of links entered with
 * it, a range made after the context naming it as well, and where the
 * linker's end is seen the context it links to is changed the same way and
 * the range it lands on entered, as `parts/sigentries.c` says. */
#define HERO_REBIND_RANGE_ENTERED 1
#define HERO_REBIND_RANGE_ENDED 2
/* WHERE CONTEXTS FALL TO ROUTE A (defect 2745) no switch's target is read and
 * no coroutine's end is seen, so a range is HELD from its `makecontext` on:
 * it may hold a coroutine's frames for as long as it stands. A switch to the
 * very context `makecontext` was handed for it (`hero_rebind_stack_ctx`, a
 * pointer compared, never read) enters it as route C's does; a range held and
 * never so entered is told in words of its own. */
#define HERO_REBIND_RANGE_HELD 4
static _Atomic int hero_rebind_stack_state[HERO_REBIND_STACKS];
static _Atomic uintptr_t hero_rebind_stack_ctx[HERO_REBIND_STACKS];
/* The context each range's `uc_link` named when `makecontext` was handed it
 * (0 for none). */
static _Atomic uintptr_t hero_rebind_stack_link[HERO_REBIND_STACKS];
/* Whether a range carved from the thread's own stack is known gone; no record
 * of the frame it lies in is kept (`parts/sigentries.c`, `hero_sig_stack_gone`,
 * defect 3259's costs). */
static _Atomic int hero_rebind_stack_gone[HERO_REBIND_STACKS];
/* Whether the range lies inside the stack of the thread that handed it to
 * `makecontext`, carved from it, record or not (lane stalerange, step 261c). */
static _Atomic int hero_rebind_stack_own[HERO_REBIND_STACKS];
/* The slots whose range is carved, one bit each, so a return from C asks
 * those alone (defect 3259): 20,000,000 returns, 256 slots handed out and
 * one carved, took 2.86 s asking every slot and 0.15 s asking the bits
 * (this Mac, 2026-12-12, -O2, beside other work). Written after
 * `hero_rebind_stack_own` is set and after it is cleared, under the spin word,
 * and read without it, as that array is: a bit never stays clear over a
 * carved slot once its writer is done. */
_Static_assert(HERO_REBIND_STACKS % 64 == 0, "the carved slots' bits fill whole words");
static _Atomic uint64_t hero_rebind_stack_own_bits[HERO_REBIND_STACKS / 64];
static void hero_rebind_own_bit(int i, bool on) {
    uint64_t bit = (uint64_t)1 << (i % 64);
    if (on) {
        atomic_fetch_or(&hero_rebind_stack_own_bits[i / 64], bit);
    } else {
        atomic_fetch_and(&hero_rebind_stack_own_bits[i / 64], ~bit);
    }
}
/* Whether a switch or a jump this runtime saw left the range for another
 * stack and none seen since entered it (`hero_rebind_range_moved`, defect
 * 3259; `parts/sigentries.c`, `hero_sig_stack_left`). */
static _Atomic int hero_rebind_stack_left[HERO_REBIND_STACKS];
/* Every range ever carved lies inside `[hero_rebind_carved_lo, hero_rebind_carved_hi)`,
 * which only grows, written under the spin word before the slot's bit is
 * set: an address outside it lies in no carved range
 * (`hero_rebind_range_moved`). */
static _Atomic uintptr_t hero_rebind_carved_lo = UINTPTR_MAX;
static _Atomic uintptr_t hero_rebind_carved_hi = 0;
/* The coroutine's base (0 for none), 16 bytes the runtime wrote at the
 * range's top as its coroutine first ran, and their two words
 * (`hero_rebind_base_kept`). */
static _Atomic uintptr_t hero_rebind_stack_base[HERO_REBIND_STACKS];
static _Atomic uintptr_t hero_rebind_stack_base_w0[HERO_REBIND_STACKS];
static _Atomic uintptr_t hero_rebind_stack_base_w1[HERO_REBIND_STACKS];
static _Atomic int hero_rebind_stack_carved = 0;

static void hero_rebind_range_links(int i);

static void hero_rebind_stack_put(int i, uintptr_t lo, uintptr_t hi) {
    atomic_fetch_add(&hero_rebind_stack_seq[i], 1);
    atomic_store(&hero_rebind_stack_lo[i], lo);
    atomic_store(&hero_rebind_stack_hi[i], hi);
    atomic_fetch_add(&hero_rebind_stack_seq[i], 1);
}

void hero_rebind_known_stack(const void *context, bool held);
void hero_rebind_known_stack(const void *context, bool held) {
    const ucontext_t *uc = (const ucontext_t *)context;
    if (uc == NULL) return;
    uintptr_t lo = (uintptr_t)uc->uc_stack.ss_sp;
    uintptr_t hi = lo + (uintptr_t)uc->uc_stack.ss_size;
    if (lo == 0 || hi <= lo) return;
    hero_handlers_remade(lo, hi);
    /* No record of the frame a carved range lies in is kept
     * (`hero_rebind_stack_gone`, defect 3259's costs). */
    const HeroSignalStack *own = hero_rebind_own();
    while (atomic_exchange(&hero_rebind_stack_writing, 1) != 0) {
    }
    for (int i = 0; i < HERO_REBIND_STACKS; i += 1) {
        uintptr_t l = atomic_load(&hero_rebind_stack_lo[i]), h = atomic_load(&hero_rebind_stack_hi[i]);
        if (h > l && l < hi && lo < h) {
            hero_rebind_stack_put(i, 0, 0);
            if (atomic_exchange(&hero_rebind_stack_own[i], 0) != 0) atomic_fetch_sub(&hero_rebind_stack_carved, 1);
            hero_rebind_own_bit(i, false);
        }
        if (atomic_load(&hero_rebind_stack_ctx[i]) == (uintptr_t)context) atomic_store(&hero_rebind_stack_ctx[i], 0);
    }
    unsigned at = atomic_fetch_add(&hero_rebind_stack_next, 1) % HERO_REBIND_STACKS;
    unsigned made = atomic_load(&hero_rebind_stack_made);
    while (made <= at && !atomic_compare_exchange_weak(&hero_rebind_stack_made, &made, at + 1)) {
    }
    int state = held ? HERO_REBIND_RANGE_HELD : 0;
    /* A context another range's `uc_link` names, that range entered: the C
     * library may start this one whenever that coroutine ends. */
    for (int i = 0; i < HERO_REBIND_STACKS; i += 1) {
        if ((unsigned)i == at || atomic_load(&hero_rebind_stack_link[i]) != (uintptr_t)context) continue;
        int other = atomic_load_explicit(&hero_rebind_stack_state[i], memory_order_relaxed);
        if ((other & HERO_REBIND_RANGE_ENTERED) != 0 && (other & HERO_REBIND_RANGE_ENDED) == 0) {
            state |= HERO_REBIND_RANGE_ENTERED;
        }
    }
    atomic_store_explicit(&hero_rebind_stack_state[at], state, memory_order_relaxed);
    atomic_store(&hero_rebind_stack_ctx[at], (uintptr_t)context);
    atomic_store(&hero_rebind_stack_link[at], (uintptr_t)uc->uc_link);
    if (atomic_exchange(&hero_rebind_stack_own[at], 0) != 0) atomic_fetch_sub(&hero_rebind_stack_carved, 1);
    hero_rebind_own_bit((int)at, false);
    atomic_store(&hero_rebind_stack_left[at], 0);
    atomic_store(&hero_rebind_stack_gone[at], 0);
    atomic_store(&hero_rebind_stack_base[at], 0);
    bool carved = own != NULL && own->hi > own->lo && lo >= own->lo && hi <= own->hi;
    atomic_store(&hero_rebind_stack_own[at], carved ? 1 : 0);
    if (carved) {
        if (lo < atomic_load(&hero_rebind_carved_lo)) atomic_store(&hero_rebind_carved_lo, lo);
        if (hi > atomic_load(&hero_rebind_carved_hi)) atomic_store(&hero_rebind_carved_hi, hi);
        hero_rebind_own_bit((int)at, true);
        atomic_fetch_add(&hero_rebind_stack_carved, 1);
        /* From now on every return from C into the program reads where the
         * thread runs (`hero_c_returned`, `hero_rebind_ranges_seen`). */
        if (atomic_load_explicit(&hero_c_watched, memory_order_relaxed) == 0) {
            atomic_store_explicit(&hero_c_watched, 1, memory_order_relaxed);
        }
    }
    hero_rebind_stack_put((int)at, lo, hi);
    atomic_store_explicit(&hero_rebind_stack_any, 1, memory_order_release);
    atomic_store(&hero_rebind_stack_writing, 0);
    if ((state & HERO_REBIND_RANGE_ENTERED) != 0) hero_rebind_range_links((int)at);
}

/* The slot of the range `makecontext` was handed `context` for, -1 where none
 * stands. */
static int hero_rebind_slot_of(uintptr_t context) {
    if (context == 0) return -1;
    for (int i = 0; i < HERO_REBIND_STACKS; i += 1) {
        if (atomic_load(&hero_rebind_stack_ctx[i]) != context) continue;
        if (atomic_load(&hero_rebind_stack_hi[i]) > atomic_load(&hero_rebind_stack_lo[i])) return i;
    }
    return -1;
}

/* The ranges down the chain of links from slot `i`, entered with it: the C
 * library starts each when the one before ends. A link already entered and not
 * ended, its own chain was entered when it was. */
static void hero_rebind_range_links(int i) {
    for (int step = 0; step < HERO_REBIND_STACKS; step += 1) {
        int next = hero_rebind_slot_of(atomic_load(&hero_rebind_stack_link[i]));
        if (next < 0 || next == i) return;
        int was = atomic_fetch_or_explicit(&hero_rebind_stack_state[next], HERO_REBIND_RANGE_ENTERED,
                                           memory_order_relaxed);
        if ((was & HERO_REBIND_RANGE_ENDED) != 0) {
            atomic_fetch_and_explicit(&hero_rebind_stack_state[next], ~HERO_REBIND_RANGE_ENDED, memory_order_relaxed);
        } else if ((was & HERO_REBIND_RANGE_ENTERED) != 0) {
            return;
        }
        i = next;
    }
}

/* The slot of the known range holding `at`, -1 where none does: a stack
 * pointer judged by the byte below it, where the next push lands, as
 * `sigentries.c`'s `hero_sig_holds` judges it, so the very top of a range is
 * that range's (a frame's address, inside its stack, reads the same either
 * way). Until defect 2868's repair this route judged `at` as it stands, and a
 * coroutine whose stack's top is 16-aligned returned from its function at
 * that very top, on no range: under `--sanitize` on this Mac, which aligns a
 * frame's array to 32, the range of a coroutine run to its end stayed entered
 * and a correct program was refused in ONSTACK's words (lane sig-family-3's
 * `re_0`, the stack `[0x16fdbde00, 0x16fdfde00)` and the end's stack pointer
 * `0x16fdfde00`, read in lldb). */
static int hero_rebind_range_slot(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    if (!atomic_load_explicit(&hero_rebind_stack_any, memory_order_acquire)) return -1;
    uintptr_t below = at - 1;
    for (int i = 0; i < HERO_REBIND_STACKS; i += 1) {
        unsigned before = atomic_load(&hero_rebind_stack_seq[i]);
        uintptr_t l = atomic_load(&hero_rebind_stack_lo[i]), h = atomic_load(&hero_rebind_stack_hi[i]);
        if ((before & 1) != 0 || atomic_load(&hero_rebind_stack_seq[i]) != before) continue;
        if (h > l && below >= l && below < h) {
            *lo = l;
            *hi = h;
            return i;
        }
    }
    return -1;
}

/* Every question of which stack an address lies on asks
 * `hero_rebind_live_range` below, since a range outlives the memory it names
 * (`parts/sigentries.c`, A RANGE OUTLIVES THE MEMORY IT NAMES, lane
 * stalerange); the end's watch asks the range holding a context for the
 * context `makecontext` was handed for it, whatever its life
 * (`hero_rebind_made_for_range`, `parts/rebind_jump.c`, beside it on AArch64;
 * defect d-lane-closeprep3-7). */

/* Whether the range in slot `i`, carved from a thread's own stack, is gone
 * (`parts/sigentries.c`, `hero_sig_range_gone`). Inside a signal. */
static bool hero_rebind_range_gone(int i) {
    if (atomic_load_explicit(&hero_rebind_stack_gone[i], memory_order_relaxed) != 0) return true;
    uintptr_t base = atomic_load(&hero_rebind_stack_base[i]);
    if (base == 0 || !hero_stack_anchor_moved(hero_rebind_own(), base, atomic_load(&hero_rebind_stack_base_w0[i]),
                                              atomic_load(&hero_rebind_stack_base_w1[i]))) {
        return false;
    }
    atomic_store_explicit(&hero_rebind_stack_gone[i], 1, memory_order_relaxed);
    return true;
}

/* THE COROUTINE'S BASE (lane stalerange; defect 3259), as on glibc
 * (`parts/sigentries.c`, `hero_sig_base_kept`): 16 bytes the runtime writes
 * at the range's top as its coroutine first runs (`parts/rebind_jump.c`,
 * `hero_rebind_watch_end`), where no frame of the coroutine writes, kept for
 * a range carved from the thread's own stack. Until then it was the
 * coroutine's own outermost record, found by climbing the frame register from
 * a switch or a jump leaving the range, a word C chooses. */
static bool hero_rebind_base_wanted(int at) { return atomic_load(&hero_rebind_stack_own[at]) != 0; }
static void hero_rebind_base_kept(int at, uintptr_t base, uintptr_t w0, uintptr_t w1) {
    atomic_store(&hero_rebind_stack_base_w0[at], w0);
    atomic_store(&hero_rebind_stack_base_w1[at], w1);
    atomic_store(&hero_rebind_stack_base[at], base);
}

/* Whether `sp` is the thread's own frames (`parts/sigentries.c`,
 * `hero_sig_own_frames`): no known range holds it, nor the alternate stack. */
static bool hero_rebind_alt_now(uintptr_t *lo, uintptr_t *hi);
static bool hero_rebind_own_frames(uintptr_t sp) {
    unsigned made = atomic_load(&hero_rebind_stack_made);
    for (int i = 0; i < (int)made; i += 1) {
        unsigned before = atomic_load(&hero_rebind_stack_seq[i]);
        uintptr_t l = atomic_load(&hero_rebind_stack_lo[i]), h = atomic_load(&hero_rebind_stack_hi[i]);
        if ((before & 1) != 0 || atomic_load(&hero_rebind_stack_seq[i]) != before) return false;
        if (h > l && sp - 1 >= l && sp - 1 < h) return false;
    }
    uintptr_t al = 0, ah = 0;
    return !(hero_rebind_alt_now(&al, &ah) && sp - 1 >= al && sp - 1 < ah);
}

/* The thread seen at `sp` on its own frames, above a range carved from it,
 * or inside one its coroutine left with no handler of the thread's standing:
 * the range is gone (`parts/sigentries.c`, `hero_sig_ranges_seen`). */
static void hero_rebind_ranges_seen(const HeroSignalStack *own, uintptr_t sp) {
    if (atomic_load_explicit(&hero_rebind_stack_carved, memory_order_relaxed) == 0) return;
    if (own == NULL || own->hi <= own->lo || sp < own->lo || sp >= own->hi) return;
    int words = (int)((atomic_load(&hero_rebind_stack_made) + 63) / 64);
    int frames = -1; /* whether `sp` is the thread's own frames: -1 not asked yet */
    for (int w = 0; w < words; w += 1) {
        uint64_t bits = atomic_load_explicit(&hero_rebind_stack_own_bits[w], memory_order_relaxed);
        while (bits != 0) {
            int i = w * 64 + __builtin_ctzll(bits);
            bits &= bits - 1;
            if (atomic_load_explicit(&hero_rebind_stack_own[i], memory_order_relaxed) == 0) continue;
            uintptr_t l = atomic_load(&hero_rebind_stack_lo[i]), h = atomic_load(&hero_rebind_stack_hi[i]);
            if (h <= l || l < own->lo || h > own->hi) continue;
            if (atomic_load_explicit(&hero_rebind_stack_gone[i], memory_order_relaxed) != 0) continue;
            if (sp < h) {
                if (atomic_load_explicit(&hero_rebind_stack_left[i], memory_order_relaxed) == 0 ||
                    own->depth > 0 || own->lost > 0 || sp - 1 < l || sp - 1 >= h) {
                    continue;
                }
                uintptr_t al = 0, ah = 0;
                if (hero_rebind_alt_now(&al, &ah) && sp - 1 >= al && sp - 1 < ah) continue;
                atomic_store_explicit(&hero_rebind_stack_gone[i], 1, memory_order_relaxed);
                continue;
            }
            if (frames < 0) frames = hero_rebind_own_frames(sp) ? 1 : 0;
            if (frames == 0) continue;
            atomic_store_explicit(&hero_rebind_stack_gone[i], 1, memory_order_relaxed);
        }
    }
}

/* A switch or a jump this runtime saw, from the stack at `from` to the one
 * at `to`, 0 where the target was not read, the thread's hints asked before
 * any search (`parts/sigentries.c`, `hero_sig_range_moved`). */
#define HERO_REBIND_UNANSWERED (-2)
static bool hero_rebind_holds(uintptr_t lo, uintptr_t hi, uintptr_t at) {
    return at - 1 >= lo && at - 1 < hi;
}

static void hero_rebind_range_hint(int i, uintptr_t from, uintptr_t to, int *f, int *t) {
    if (i < 0 || i >= HERO_REBIND_STACKS) return;
    uint64_t bits = atomic_load_explicit(&hero_rebind_stack_own_bits[i / 64], memory_order_relaxed);
    if ((bits & ((uint64_t)1 << (i % 64))) == 0) return;
    uintptr_t l = atomic_load(&hero_rebind_stack_lo[i]), h = atomic_load(&hero_rebind_stack_hi[i]);
    if (h <= l) return;
    if (*f == HERO_REBIND_UNANSWERED && hero_rebind_holds(l, h, from)) *f = i;
    if (*t == HERO_REBIND_UNANSWERED && hero_rebind_holds(l, h, to)) *t = i;
}

__attribute__((unused)) static void hero_rebind_range_moved(HeroSignalStack *own, uintptr_t from, uintptr_t to) {
    if (atomic_load_explicit(&hero_rebind_stack_carved, memory_order_relaxed) == 0) return;
    int words = (int)((atomic_load(&hero_rebind_stack_made) + 63) / 64);
    if (to == 0) {
        for (int w = 0; w < words; w += 1) {
            uint64_t bits = atomic_load_explicit(&hero_rebind_stack_own_bits[w], memory_order_relaxed);
            while (bits != 0) {
                int i = w * 64 + __builtin_ctzll(bits);
                bits &= bits - 1;
                atomic_store_explicit(&hero_rebind_stack_left[i], 0, memory_order_relaxed);
            }
        }
        if (own != NULL) own->range_in = 0;
        return;
    }
    int f = HERO_REBIND_UNANSWERED, t = HERO_REBIND_UNANSWERED;
    if (own != NULL) {
        hero_rebind_range_hint((int)own->range_in - 1, from, to, &f, &t);
        hero_rebind_range_hint((int)own->range_out - 1, from, to, &f, &t);
    }
    uintptr_t cl = atomic_load(&hero_rebind_carved_lo), ch = atomic_load(&hero_rebind_carved_hi);
    if (f == HERO_REBIND_UNANSWERED && !hero_rebind_holds(cl, ch, from)) f = -1;
    if (t == HERO_REBIND_UNANSWERED && !hero_rebind_holds(cl, ch, to)) t = -1;
    if (f == HERO_REBIND_UNANSWERED || t == HERO_REBIND_UNANSWERED) {
        int sf = -1, st = -1;
        for (int w = 0; w < words; w += 1) {
            uint64_t bits = atomic_load_explicit(&hero_rebind_stack_own_bits[w], memory_order_relaxed);
            while (bits != 0) {
                int i = w * 64 + __builtin_ctzll(bits);
                bits &= bits - 1;
                uintptr_t l = atomic_load(&hero_rebind_stack_lo[i]), h = atomic_load(&hero_rebind_stack_hi[i]);
                if (h <= l) continue;
                if (hero_rebind_holds(l, h, to)) st = i;
                if (hero_rebind_holds(l, h, from)) sf = i;
            }
        }
        if (f == HERO_REBIND_UNANSWERED) f = sf;
        if (t == HERO_REBIND_UNANSWERED) t = st;
    }
    if (t >= 0) atomic_store_explicit(&hero_rebind_stack_left[t], 0, memory_order_relaxed);
    if (f >= 0 && f != t) atomic_store_explicit(&hero_rebind_stack_left[f], 1, memory_order_relaxed);
    if (own != NULL) {
        own->range_in = t + 1;
        if (f >= 0 && f != t) own->range_out = f + 1;
    }
}

/* A thread just claimed: a range named over its own stack before is gone
 * (`parts/sigentries.c`, `hero_sig_ranges_claimed`). */
__attribute__((unused)) static void hero_rebind_ranges_claimed(uintptr_t lo, uintptr_t hi) {
    if (hi <= lo || !atomic_load_explicit(&hero_rebind_stack_any, memory_order_acquire)) return;
    for (int i = 0; i < HERO_REBIND_STACKS; i += 1) {
        uintptr_t l = atomic_load(&hero_rebind_stack_lo[i]), h = atomic_load(&hero_rebind_stack_hi[i]);
        if (h > l && l < hi && lo < h) atomic_store_explicit(&hero_rebind_stack_gone[i], 1, memory_order_relaxed);
    }
}

/* What the known range holding `at` may hold now: 0 no coroutine's frames,
 * `HERO_REBIND_RANGE_ENTERED` a coroutine a switch entered and none saw end,
 * `HERO_REBIND_RANGE_HELD` a coroutine route A cannot see entered or ended. */
static int hero_rebind_range_life(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    int i = hero_rebind_range_slot(at, lo, hi);
    if (i < 0 || hero_rebind_range_gone(i)) return 0;
    int state = atomic_load_explicit(&hero_rebind_stack_state[i], memory_order_relaxed);
    if ((state & HERO_REBIND_RANGE_ENTERED) != 0 && (state & HERO_REBIND_RANGE_ENDED) == 0) {
        return HERO_REBIND_RANGE_ENTERED;
    }
    return (state & HERO_REBIND_RANGE_HELD) != 0 ? HERO_REBIND_RANGE_HELD : 0;
}

/* The known range holding `at` that may hold a coroutine's frames now. */
static bool hero_rebind_live_range(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    return hero_rebind_range_life(at, lo, hi) != 0;
}

/* The top of the range that may hold a coroutine's frames now and holds the
 * frame at `frame`: where the frame walk ends (`parts/sigguard.c`, defect
 * 2852; Darwin's `makecontext` starts a coroutine's records at the range's
 * very top, measured on this Mac). */
static bool hero_rebind_coroutine_top(uintptr_t frame, uintptr_t *top) {
    uintptr_t lo = 0;
    return hero_rebind_live_range(frame, &lo, top);
}

/* THE KNOWN RANGE A FAULT AT `addr` MAY HAVE RUN OUT OF (defect 2870), for the
 * stack guard's handler (`parts/stack.c`), which asks no other and judges the
 * fault's witnesses itself: of the ranges `makecontext` was handed whose lowest
 * address lies above `addr`, with `sp` below their top, the one whose lowest
 * address lies nearest. Every known range, ended or not: the witnesses say a
 * stack ran out, and a range's life says only where a coroutine's frames may
 * be. Atomic loads alone, a slot read while written skipped. Unused under the
 * sanitizer, whose handler replaces the guard's. */
__attribute__((unused)) static bool hero_rebind_range_above(uintptr_t addr, uintptr_t sp, uintptr_t *lo, uintptr_t *hi) {
    if (!atomic_load_explicit(&hero_rebind_stack_any, memory_order_acquire)) return false;
    bool found = false;
    for (int i = 0; i < HERO_REBIND_STACKS; i += 1) {
        unsigned before = atomic_load(&hero_rebind_stack_seq[i]);
        uintptr_t l = atomic_load(&hero_rebind_stack_lo[i]), h = atomic_load(&hero_rebind_stack_hi[i]);
        if ((before & 1) != 0 || atomic_load(&hero_rebind_stack_seq[i]) != before || h <= l) continue;
        if (addr >= l || sp >= h || (found && l >= *lo)) continue;
        *lo = l;
        *hi = h;
        found = true;
    }
    return found;
}

/* Route A's switch to `context`: the range `makecontext` was handed it for,
 * where one was, entered (a pointer compared, nothing of the context read);
 * that range's slot, -1 where none was. */
static int hero_rebind_range_switched(const void *context) {
    if (context == NULL || !atomic_load_explicit(&hero_rebind_stack_any, memory_order_acquire)) return -1;
    int made = -1;
    for (int i = 0; i < HERO_REBIND_STACKS; i += 1) {
        if (atomic_load(&hero_rebind_stack_ctx[i]) == (uintptr_t)context) {
            atomic_fetch_or_explicit(&hero_rebind_stack_state[i], HERO_REBIND_RANGE_ENTERED, memory_order_relaxed);
            made = i;
        }
    }
    if (made >= 0) hero_rebind_range_links(made);
    return made;
}

/* The top of the range in slot `i`, where a context `makecontext` made for it
 * starts; false where the slot is being written or names no range now. The
 * top itself is judged the range's by rule 4 only through the frame below it,
 * so the target given is the last word inside it. */
static bool hero_rebind_range_top(int i, uintptr_t *t) {
    unsigned before = atomic_load(&hero_rebind_stack_seq[i]);
    uintptr_t l = atomic_load(&hero_rebind_stack_lo[i]), h = atomic_load(&hero_rebind_stack_hi[i]);
    if ((before & 1) != 0 || atomic_load(&hero_rebind_stack_seq[i]) != before || h <= l) return false;
    *t = h - sizeof(uintptr_t);
    return true;
}

/* A switch to `context`, whose target's stack pointer is `at`, enters the
 * range holding it (a `swapcontext` or `setcontext`, called before anything
 * judges the target). A range that may hold no coroutine's frames now is
 * entered only by a switch to the very context `makecontext` was handed for
 * it, a pointer compared (`parts/sigentries.c`, `hero_sig_range_entered`, lane
 * stalerange): any other target there lies in the memory the range lies in. */
static void hero_rebind_range_entered(uintptr_t at, const void *context) {
    uintptr_t lo = 0, hi = 0;
    int i = hero_rebind_range_slot(at, &lo, &hi);
    if (i < 0) return;
    if (atomic_load(&hero_rebind_stack_ctx[i]) == (uintptr_t)context) {
        /* Started again, or resumed: a base written over meanwhile is
         * dropped, never written again (`hero_sig_range_entered`'s reason). */
        uintptr_t base = atomic_load(&hero_rebind_stack_base[i]);
        if (base != 0 && hero_stack_anchor_moved(hero_rebind_own(), base, atomic_load(&hero_rebind_stack_base_w0[i]),
                                                 atomic_load(&hero_rebind_stack_base_w1[i]))) {
            atomic_store(&hero_rebind_stack_base[i], 0);
        }
        atomic_store_explicit(&hero_rebind_stack_gone[i], 0, memory_order_relaxed);
    }
    int state = atomic_load_explicit(&hero_rebind_stack_state[i], memory_order_relaxed);
    bool live = !hero_rebind_range_gone(i) &&
                (((state & HERO_REBIND_RANGE_ENTERED) != 0 && (state & HERO_REBIND_RANGE_ENDED) == 0) ||
                 (state & HERO_REBIND_RANGE_HELD) != 0);
    if (!live && atomic_load(&hero_rebind_stack_ctx[i]) != (uintptr_t)context) return;
    atomic_store_explicit(&hero_rebind_stack_state[i], HERO_REBIND_RANGE_ENTERED, memory_order_relaxed);
    hero_rebind_range_links(i);
}

/* The alternate stack registered now, where one is. */
static bool hero_rebind_alt_now(uintptr_t *lo, uintptr_t *hi) {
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
static bool hero_rebind_target_range(const HeroSignalStack *own, uintptr_t t, uintptr_t *lo, uintptr_t *hi) {
    if (hero_rebind_live_range(t, lo, hi)) return true;
    if (t >= own->lo && t < own->hi) {
        *lo = own->lo;
        *hi = own->hi;
        return true;
    }
    uintptr_t al = 0, ah = 0;
    if (hero_rebind_alt_now(&al, &ah) && t >= al && t < ah) {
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
static bool hero_rebind_stack_of(const HeroSignalStack *own, uintptr_t t, uintptr_t *lo, uintptr_t *hi) {
    return hero_rebind_target_range(own, t, lo, hi) || hero_signal_another(own, t - 1, lo, hi) ||
           hero_handler_alternate(t, lo, hi);
}

/* The stack the handler of `e` lies on. */
static bool hero_rebind_entry_stack(const HeroSignalStack *own, const HeroRebindEntry *e, uintptr_t *lo, uintptr_t *hi) {
    if (e->alt_hi > e->alt_lo) {
        *lo = e->alt_lo;
        *hi = e->alt_hi;
        return true;
    }
    return hero_rebind_stack_of(own, e->at, lo, hi);
}

/* `e`'s frames, left by a jump made below `here` (its frame lies on the
 * entry's stack where the jump is made there), kept as a span (`hero_lefts`,
 * `parts/sighandlers.c`). */
static void hero_rebind_left_by_jump(HeroSignalStack *own, const HeroRebindEntry *e, uintptr_t here) {
    uintptr_t slo = 0, shi = 0;
    if (!hero_rebind_entry_stack(own, e, &slo, &shi)) return;
    uintptr_t lo = (here >= slo && here < shi) && here < e->at ? here : slo;
    hero_signal_left_frames(own, e, lo, slo, shi);
}

/* A handler begins at `at`, `alt_lo..alt_hi` the alternate stack it lies on;
 * false where the record is full. */
static bool hero_rebind_push(HeroSignalStack *own, uintptr_t at, uintptr_t alt_lo, uintptr_t alt_hi, int unsure,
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

/* A landing at `t` inside a handler still standing on `t`'s range (at
 * or below its trampoline's frame) runs that handler again (`sp_0`: a
 * coroutine resumes the handler that swapped to it by a jump into the
 * handler's own buffer, not through the swap). */
static void hero_rebind_landing(HeroSignalStack *own, uintptr_t t) {
    uintptr_t lo = 0, hi = 0;
    if (hero_signal_none() || !hero_rebind_stack_of(own, t, &lo, &hi)) return;
    for (int i = 0; i < own->depth; i += 1) {
        uint64_t number = 0;
        HeroRebindEntry *e = hero_signal_line(own, i, &number);
        if (e == NULL || e->at < lo || e->at >= hi || e->at < t) continue;
        hero_signal_runs(own, number);
        /* As on Linux (`parts/sigentries.c`): a handler on the alternate
         * stack a jump off it left unsure whether it left, landed back into,
         * is told as re-entered. */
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
__attribute__((noinline, cold)) static bool hero_rebind_arrived(HeroSignalStack *own, uintptr_t here) {
    uintptr_t lo = 0, hi = 0;
    if (hero_signal_none() || !hero_rebind_stack_of(own, here, &lo, &hi)) return false;
    return hero_signal_runs_on(own, lo, hi, here);
}

/* The lines whose handlers the frame at `frame` lies inside, a bit each: on the
 * stack a handler's own frame lies on, below it; and where that stack is one this
 * runtime was never handed, one that runs, since a frame made elsewhere stands
 * in none that waits. */
static unsigned hero_rebind_under(const HeroSignalStack *own, uintptr_t frame) {
    unsigned under = 0;
    for (int i = 0; i < own->depth; i += 1) {
        const HeroRebindEntry *e = hero_signal_entry(own, i);
        uintptr_t lo = 0, hi = 0;
        if (e == NULL || frame >= e->at) continue;
        if (hero_rebind_entry_stack(own, e, &lo, &hi) ? frame >= lo && frame < hi : !hero_signal_pinned(own, e)) under |= 1u << i;
    }
    return under;
}

/* A jump or a `setcontext` landing at `t` has been judged: a handler of another
 * thread's that still stands, and whose stack `t` is not on, is left to it. */
static void hero_rebind_part(HeroSignalStack *own, uintptr_t t) {
    uintptr_t lo = 0, hi = 0;
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        const HeroRebindEntry *e = own->lines[i].number != 0 ? hero_signal_entry(own, i) : NULL;
        if (e == NULL) continue;
        if (hero_rebind_entry_stack(own, e, &lo, &hi) ? !(t - 1 >= lo && t - 1 < hi) : hero_rebind_stack_of(own, t, &lo, &hi)) {
            hero_signal_parted(own, i);
        }
    }
    hero_signal_trim(own);
}

/* Whether a landing at `t` is in the frames of a handler this thread does not
 * run (defect 3539). One read where no handler stands in the process. */
static bool hero_rebind_lands_in(const HeroSignalStack *own, uintptr_t t) {
    uintptr_t lo = 0, hi = 0, at = 0;
    return !hero_signal_none() && hero_rebind_stack_of(own, t, &lo, &hi) &&
           hero_handler_topmost(own->who, lo, hi, t, UINTPTR_MAX, &at) != 0;
}

/* Whether any entry stands. */
static inline bool hero_rebind_standing(HeroSignalStack *own) { return hero_signal_in_any(own); }

/* The same asked at a hook, whose frame `here` says where the thread runs. Two
 * reads where no handler stands in the process. */
static inline bool hero_rebind_standing_at(HeroSignalStack *own, uintptr_t here) {
    if (hero_signal_none()) return own->lost > 0;
    if (here < own->lo || here >= own->hi) (void)hero_rebind_arrived(own, here);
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
static void hero_rebind_saved_at(HeroSignalStack *own, uintptr_t frame) {
    if (own == NULL) return;
    for (int i = 0; i < own->depth; i += 1) {
        HeroRebindEntry *e = hero_signal_entry(own, i);
        if (e == NULL || frame >= e->at) continue;
        uintptr_t lo = 0, hi = 0;
        if (!hero_rebind_entry_stack(own, e, &lo, &hi) || (frame >= lo && frame < hi)) e->saved = 1;
    }
}

/* `parts/cbstack.c`, included later: the runtime stack this thread mapped
 * holding `at`, read in the thread's own record and never in the registry's
 * 8,192 slots (defect 3316; `parts/sigfiber.c` and `parts/rebind_jump.c` ask
 * it too); and the stack of the runtime's own holding it, a callback's or
 * this thread's decision stack. */
static bool hero_cb_mine_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi);
static bool hero_cb_own_stack_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi);
/* `parts/cbstack.c`: whether `t` lies on a runtime stack of the callback the
 * thread runs or one it is nested under, its chain's records alone. */
static bool hero_cb_chain_holds(uintptr_t t);

/* `parts/cbstack.c`, included later: whether a landing at `t` lies back in
 * the C call that entered the callback the signal interrupted, across its
 * door: 1, 0, or -1 where C's stack is not known for every callback of the
 * chain. */
static int hero_cb_back_across(uintptr_t int_sp, uintptr_t t, bool bound);

/* Whether a jump to `t` lands back in the call the signal of `e` interrupted:
 * 1, 0, or -1 where this runtime cannot tell, as on Linux
 * (`parts/sigentries.c`, `hero_sig_back_into_one`; panel 264's R1), the
 * ffi-pragmatist's (f) among the cases it cannot tell. */
static int hero_rebind_back_into_one(const HeroSignalStack *own, const HeroRebindEntry *e, uintptr_t t, bool bound) {
    uintptr_t lo = 0, hi = 0, clo = 0, chi = 0;
    if (e->int_sp == 0) return -1;
    if (e->alt_hi > e->alt_lo && e->int_sp > e->at && e->int_sp < e->alt_hi) return -1;
    int across = hero_cb_back_across(e->int_sp, t, bound);
    if (across != 0) return across;
    if (!hero_rebind_stack_of(own, e->int_sp, &lo, &hi)) {
        /* This thread's own record, as on Linux (defect 3316). */
        if (!hero_cb_mine_of(e->int_sp - 1, &lo, &hi)) return -1;
        /* A stack of the runtime's own no callback current names, as on
         * Linux (`parts/sigentries.c`). */
        if (!(t - 1 >= lo && t - 1 < hi) && !hero_cb_chain_holds(e->int_sp)) return -1;
    }
    if (hero_rebind_live_range(t, &clo, &chi) && !(e->int_sp - 1 >= clo && e->int_sp - 1 < chi)) return 0;
    if (!(t - 1 >= lo && t - 1 < hi)) return 0;
    if (t >= e->int_sp) return 1;
    /* Route A's bound lies below the true target, as on Linux. */
    return bound ? -1 : 0;
}

/* The handler's own answer, or 1 where the landing lies back in a call an
 * older handler still standing interrupted, as on Linux
 * (`parts/sigentries.c`, `hero_sig_back_into`; panel 264's (a4)). */
static int hero_rebind_back_into(const HeroSignalStack *own, const HeroRebindEntry *e, uintptr_t t, bool bound) {
    int mine = hero_rebind_back_into_one(own, e, t, bound);
    if (mine == 1) return 1;
    int unknown = mine < 0;
    for (int i = 0; i < own->depth; i += 1) {
        const HeroRebindEntry *o = hero_signal_entry(own, i);
        if (o == e) break; /* listed innermost last: the rest began inside it */
        if (o == NULL) continue;
        int b = hero_rebind_back_into_one(own, o, t, bound);
        if (b == 1) return 1;
        if (b < 0) unknown = 1;
    }
    return unknown ? -1 : 0;
}

/* Whether a jump from `here` to `t` leaves the handler of `e` by leaving the
 * stack its frames lie on, where the jump is made inside the handler's frames
 * and lands on another stack: 2 where a save point was made inside those
 * frames since the handler began, which can switch back into them; else 1
 * where the landing is back in the call the signal interrupted or this
 * runtime cannot tell, and 6 where it is not (panel 264's R1: parked,
 * OFFSTACK); 0 otherwise. Two shapes, one case, as on Linux
 * (`parts/sigentries.c`, `hero_sig_off_stack`): a handler on a coroutine's
 * stack landing off it (defect 2872, `ck`), and its mirror, a handler on the
 * thread's own stack landing on a coroutine's (lane sig-family-3, `as_0`). A
 * handler on an alternate stack is rule 6's. */
static int hero_rebind_off_stack(const HeroSignalStack *own, const HeroRebindEntry *e, uintptr_t here, uintptr_t t, bool bound) {
    uintptr_t lo = 0, hi = 0, clo = 0, chi = 0;
    if (e->alt_hi > e->alt_lo) return 0;
    if (hero_rebind_live_range(e->at, &lo, &hi)) {
        if (t - 1 >= lo && t - 1 < hi) return 0;
    } else if (e->at >= own->lo && e->at < own->hi) {
        /* No stack of the runtime's own lies inside the thread's, so an entry
         * on the thread's stack is asked nothing of them, as on Linux
         * (`parts/sigentries.c`, defect d-lane-sig4-3). */
        if (!hero_rebind_live_range(t, &clo, &chi)) return 0;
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
    return hero_rebind_back_into(own, e, t, bound) == 0 ? 6 : 1;
}

/* A handler on the alternate stack left by a jump off it (rule 6, defect
 * 2918), as on Linux (`parts/sigentries.c`, `hero_sig_parked_off_alt`). */
static bool hero_rebind_parked_off_alt(const HeroSignalStack *own, const HeroRebindEntry *e, uintptr_t here,
                                       uintptr_t t, bool bound) {
    if (here < e->alt_lo || here >= e->at) return false;
    int b = hero_rebind_back_into(own, e, t, bound);
    return e->saved ? b != 1 : b == 0;
}

/* `parts/cbstack.c`, later in this unit: the frame a jump is made from, as an
 * entry's stack sees it (defect d-lane-r29measure-3). */
static uintptr_t hero_cb_hook_here(uintptr_t here, uintptr_t at);

/* `here` the frame making the jump, on the stack it is made from: a jump's
 * hook passes its wrapper's, its work running on the decision stack
 * (`hero_cb_hook_run`, defect d-lane-r29measure-3). */
static void hero_rebind_prune_at(HeroSignalStack *own, uintptr_t t, bool by_jump, bool bound, uintptr_t here) {
    uintptr_t lo = 0, hi = 0;
    bool ranged = hero_rebind_stack_of(own, t, &lo, &hi);
    /* A jump onto a coroutine's stack that an entry survives is told as such
     * (`unsure` 3, defect 2705): the words say what the runtime judged. */
    uintptr_t clo = 0, chi = 0;
    int life = by_jump ? hero_rebind_range_life(t, &clo, &chi) : 0;
    bool oncoroutine = life != 0;
    /* THE HANDLERS THE RECORD HAD NO ROOM FOR (`lost`, defect d-lane-cposix-2)
     * run nested inside its innermost entry: a jump that leaves that entry
     * leaves them too, and they are counted no more. */
    int inner = own->depth - 1;
    while (inner >= 0 && hero_signal_entry(own, inner) == NULL) inner -= 1;
    uint64_t innermost = inner >= 0 ? own->lines[inner].serial : 0;
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        HeroRebindEntry *e = i < own->depth ? hero_signal_entry(own, i) : NULL;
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
        bool left_alt = by_jump && e->alt_hi > e->alt_lo && !(t >= e->alt_lo && t < e->alt_hi) &&
                        here_e >= e->alt_lo && here_e < e->alt_hi;
        int off = by_jump ? hero_rebind_off_stack(own, e, here_e, t, bound) : 0;
        if (left_alt && hero_rebind_parked_off_alt(own, e, here_e, t, bound)) {
            left_alt = false;
            off = e->saved ? 2 : 6;
        }
        if (above || left_alt || off == 1) {
            /* A handler of another thread's: what its signal interrupted is that
             * thread's step, which no question asked on this one finds open
             * (`hero_signal_jump_checked`). */
            if (own->lines[i].number != 0 && e->step != 0) hero_signal_jump_stop(e->step);
            hero_rebind_left_by_jump(own, e, here_e);
            hero_signal_drop(own, i);
            continue;
        }
        if (oncoroutine && e->unsure == 0) {
            e->unsure = life == HERO_REBIND_RANGE_ENTERED ? 3 : 4;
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
            bool alt_all = e->alt_hi > e->alt_lo && !(t >= e->alt_lo && t < e->alt_hi);
            if ((above_all && !above) || (alt_all && !(here_e >= e->alt_lo && here_e < e->alt_hi))) {
                e->kept = HERO_SIG_KEPT_AWAY;
            } else if (!ranged && !hero_cb_chain_holds(t)) {
                e->kept = HERO_SIG_KEPT_UNPLACED;
            }
        }
    }
    if (by_jump && own->lost > 0 && innermost != 0 && hero_handler_of(innermost, NULL) == NULL) own->lost = 0;
}

static void hero_rebind_prune_to(HeroSignalStack *own, uintptr_t t, bool by_jump, bool bound) {
    hero_rebind_prune_at(own, t, by_jump, bound, (uintptr_t)__builtin_frame_address(0));
}

/* A JUMP OF THE SETJMP FAMILY FROM `here` TO `t`, where a handler stands or `t`
 * lies in one's frames: the handlers it lands in run here, those it leaves are
 * over, and another thread's it only goes away from is that thread's again.
 * With every signal but a fault's held. */
static void hero_rebind_judge(HeroSignalStack *own, uintptr_t t, bool bound, uintptr_t here) {
    sigset_t was;
    hero_signal_hold_all(&was);
    hero_rebind_landing(own, t);
    hero_rebind_prune_at(own, t, true, bound, here);
    hero_rebind_part(own, t);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* The same for a `setcontext` (rule 6): a target on a coroutine's stack leaves
 * the entries on that stack above it and holds every other until its handler
 * ends or is resumed; any other target is a jump's. */
static void hero_rebind_judge_set(HeroSignalStack *own, uintptr_t t, bool bound) {
    sigset_t was;
    hero_signal_hold_all(&was);
    hero_rebind_landing(own, t);
    uintptr_t lo = 0, hi = 0;
    if (hero_rebind_live_range(t, &lo, &hi)) {
        hero_rebind_prune_to(own, t, false, bound);
        for (int i = 0; i < own->depth; i += 1) {
            HeroRebindEntry *e = hero_signal_entry(own, i);
            if (e == NULL) continue;
            e->held = 1;
            if (!(e->at >= t && e->at < hi)) e->resumed = 0;
        }
    } else {
        hero_rebind_prune_to(own, t, true, bound);
    }
    hero_rebind_part(own, t);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* THE HANDLERS AT A SWAP FROM THE FRAME `me` TO `t` (0 where the target was not
 * read): those it lands in run here, and then every one this thread lists is
 * suspended (rule 5), each one's number in `marks`, their count the answer;
 * `beneath` says which the frame itself stands in. */
__attribute__((noinline)) static int hero_rebind_swap_leaves(HeroSignalStack *own, uintptr_t me, uintptr_t t, uint64_t *marks,
                                                      unsigned *beneath) {
    __asm__ volatile("");
    if (!hero_rebind_standing_at(own, me) && !(t != 0 && hero_rebind_lands_in(own, t))) return 0;
    sigset_t was;
    hero_signal_hold_all(&was);
    unsigned under = hero_rebind_under(own, me);
    hero_signal_leaving(own);
    if (t != 0) hero_rebind_landing(own, t);
    int n = hero_signal_suspend(own, marks, under, beneath);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    return n;
}

/* A JUMP OR A `setcontext` FROM `here` TO `t` ON A THREAD OF C'S THIS RUNTIME
 * KEEPS NO RECORD OF: a handler of a claimed thread's it runs in, and leaves for
 * a frame above it on one stack, is over (defect 3539). Anything else it does
 * is judged when a thread with a record meets the handler again. */
__attribute__((noinline, cold)) static void hero_rebind_judge_bare(uintptr_t here, uintptr_t t) {
    uintptr_t lo = 0, hi = 0, at = 0;
    if (!hero_rebind_live_range(here, &lo, &hi) || !(t - 1 >= lo && t - 1 < hi)) return;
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
static void hero_rebind_reentered(HeroSignalStack *own, uintptr_t t, bool below, uintptr_t here);

static void hero_rebind_reenter_at(HeroSignalStack *own, uintptr_t t, uintptr_t here) {
    bool held = hero_left_holds(t);
    uintptr_t lo = 0, hi = 0;
    if (!held && atomic_load(&hero_lefts_lost)) held = hero_rebind_target_range(own, here, &lo, &hi) && (t >= lo && t < hi) && t < here;
    hero_rebind_reentered(own, t, held, here);
}

static void hero_rebind_reenter(HeroSignalStack *own, uintptr_t t) {
    hero_rebind_reenter_at(own, t, (uintptr_t)__builtin_frame_address(0));
}

/* The landing at `t` judged once it is known whether it lies below the frame
 * making the jump (`here`, on the jumping stack): route C knows it by the two
 * addresses; route A, whose `t` is only a bound of the target, by its record
 * naming a handler no longer standing (`rebind_record.c`). */
static void hero_rebind_reentered(HeroSignalStack *own, uintptr_t t, bool below, uintptr_t here) {
    uintptr_t lo = 0, hi = 0, al = 0, ah = 0;
    /* The alternate stack is asked only where it can matter: a landing below,
     * whose entry records it, or a thread a handler once ran on it. */
    bool alt = (below || own->alt_seen) && hero_rebind_alt_now(&al, &ah) && t >= al && t < ah;
    bool into_alt = alt && own->alt_seen && !(here >= al && here < ah);
    if (!below && !into_alt) return;
    /* A landing at or below a handler still standing on the target's range
     * resumes that handler's own frames (a coroutine swapping back into the
     * handler that swapped to it): the standing entry already refuses, in the
     * true words, and outlives anything pushed here. */
    if (hero_rebind_stack_of(own, t, &lo, &hi)) {
        for (int i = 0; i < own->depth; i += 1) {
            const HeroRebindEntry *e = hero_signal_entry(own, i);
            if (e != NULL && e->at >= lo && e->at < hi && e->at >= t) return;
        }
    }
    uint64_t serial = 0;
    if (!hero_rebind_push(own, t, alt ? al : 0, alt ? ah : 0, 2, &serial)) own->lost += 1;
}

/* The handler of `mine` returned through its trampoline, which this runtime
 * always sees: refused where its entry no longer stands, or stands parked by
 * a jump with no save point seen, as on Linux (`parts/sigentries.c`,
 * `hero_sig_returned`; panel 264's R1). */
static void hero_rebind_returned(uint64_t mine) {
    const HeroRebindEntry *e = hero_handler_of(mine, NULL);
    int u = e != NULL ? e->unsure : 0;
    if (e == NULL || ((u == 3 || u == 4 || u == 6) && e->saved == 0)) hero_signal_returned_refuse();
}

/* Every standing entry marked as one a jump this file could not follow may
 * have left: the refusal then says so. */
static void hero_rebind_mark_unsure(HeroSignalStack *own) {
    for (int i = 0; i < own->depth; i += 1) {
        HeroRebindEntry *e = hero_signal_entry(own, i);
        if (e != NULL && e->unsure == 0) e->unsure = 1;
    }
}

typedef void (*hero_rebind_catcher)(int, siginfo_t *, void *);

/* Route A's settle, below. */
static void hero_rebind_settle(void);

/* `parts/cbstack.c`, below: a delivery inside one of that file's holds,
 * deferred to the hold's give-back on this thread, and the information a
 * deferral kept, handed to the delivery that takes it (defect
 * d-lane-ci13-triage-2). */
static bool hero_cb_held_defer(hero_rebind_catcher catcher, int style, int sig, const siginfo_t *info, void *context);
static bool hero_cb_held_take(int sig, siginfo_t *into);

/* A HANDLER'S RECORD KEPT WITH EVERY SIGNAL BUT A FAULT'S HELD (defect
 * d-lane-ci17triage-4), as `hero_sig_wrapper` keeps it: its entry walked,
 * pushed and marked, and at its return judged and dropped, none of it
 * interleaved with a handler taken meanwhile (a second signal, or the same
 * under `SA_NODEFER`), whose own push took the slot one in progress had
 * read and whose drop then dropped an entry it did not own, so that one's
 * return was refused as made after a jump had left it. Frames the sanitizer
 * instruments, unlike the trampoline's, so the mask's words lie where it was
 * told; and nothing written through a pointer into the trampoline's frame,
 * whose bytes the sanitizer was never told of: the entry's serial and
 * whether the record was full come back by value. `me` is the trampoline's
 * frame. Neither takes a fake frame of the sanitizer's (the empty statement):
 * each is entered before its hold, where a signal may land, and the fake
 * stack's allocation, where `ASAN_OPTIONS` turns use-after-return
 * detection on, is no code a signal may re-enter (defect d-lane-closeprep3-8,
 * `parts/siginstall.c`'s wrapper, measured there in Linux). */
typedef struct {
    uint64_t mine;
    bool lost;
} HeroRebindEntered;

/* `parts/signest.c`, below: the floor a nest of handlers stops at. */
static void hero_signal_nest_floor(const HeroSignalStack *own, int sig, uintptr_t handler, uintptr_t me);

__attribute__((noinline)) static HeroRebindEntered hero_rebind_entered(HeroSignalStack *own, uintptr_t me,
                                                                       void *context, int sig, uintptr_t handler) {
    __asm__ volatile("");
    HeroRebindEntered r = {0, false};
    sigset_t was;
    hero_signal_hold_all(&was);
    /* No catcher entered inside another below the stack's floor (defect
     * 3293), asked before anything of this entry's is kept, as
     * `hero_sig_wrapper` asks it. */
    hero_signal_nest_floor(own, sig, handler, me);
    hero_left_lived(me);
    uintptr_t cut_from = 0, cut_to = 0;
    bool cut = hero_signal_in_switch(own, context, &cut_from, &cut_to);
    uintptr_t al = 0, ah = 0;
    if (!hero_rebind_alt_now(&al, &ah) || me < al || me >= ah) al = ah = 0;
    if (!hero_rebind_push(own, me, al, ah, 0, &r.mine)) {
        own->lost += 1;
        r.lost = true;
    }
    hero_signal_mark_cut(r.mine, cut, cut_from, cut_to);
    hero_signal_mark_from(r.mine, context);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    return r;
}

/* AND ITS HOLD IS GIVEN BACK BY `__sigreturn`, which the trampoline makes
 * next and which sets the mask the signal interrupted from the context, never
 * here (defect 3044, `parts/siginstall.c`'s wrapper says why and what it
 * costs): given back here, a signal sent meanwhile was taken inside the
 * trampoline's frame, and a sender paced by its handler nested `SA_NODEFER`
 * handlers until the kernel could not write the next frame, SIGILL, exit 132,
 * 3 runs of 3 on this Mac, where C alone ran right 3 of 3; held to the
 * return, 3 runs of 3 ran right, the deepest handler 16 to 19 KiB below the
 * program's frame (C alone 13). The trampoline is entered by the kernel alone
 * and always leaves by `__sigreturn`, so no caller is left holding it. */
__attribute__((noinline)) static void hero_rebind_ended(HeroSignalStack *own, uint64_t mine, bool lost) {
    __asm__ volatile("");
    sigset_t was;
    hero_signal_hold_all(&was);
    if (mine != 0) hero_rebind_returned(mine);
    hero_signal_ended(own, mine, lost);
}

/* The kernel's call of the catcher, made here in its place, so its C type is
 * not checked, for `parts/siginstall.c`'s wrapper's reason; nor is its frame
 * instrumented by AddressSanitizer (it leaves by `__sigreturn`; panel 251).
 * Under route A the buffer saved last is fingerprinted first, by the kernel:
 * a handler that refills it by a save no slot sees, then
 * jumps to it, finds it no longer reads as its fingerprint (`t_unseen0`,
 * `x_unseen0` ran inside the signal when the fingerprint waited for the next
 * save or jump); on the decode path nothing is ever pending, and it returns at
 * once. Its entry pushed (rule 5: no prune by its own frame), the catcher
 * called, then its entry dropped with every entry pushed after it that nothing
 * pins. A delivery inside one of `parts/cbstack.c`'s holds is deferred before
 * anything else is asked, nothing of the sanitizer's entered, and returns at
 * once; the delivery that takes it is handed the information it kept. */
__attribute__((no_sanitize("function", "address"))) static void hero_rebind_tramp(hero_rebind_catcher catcher, int style,
                                                                                  int sig, siginfo_t *info,
                                                                                  void *context, uintptr_t token) {
    if (hero_cb_held_defer(catcher, style, sig, info, context)) {
        __sigreturn(context, HERO_REBIND_RETURN_FLAVOR, token);
        __builtin_trap();
    }
    siginfo_t kept;
    if (hero_cb_held_take(sig, &kept)) info = &kept;
    hero_rebind_settle();
    HeroSignalStack *own = hero_rebind_own();
    uint64_t mine = 0;
    bool lost = false;
    if (own != NULL) {
        HeroRebindEntered entered =
            hero_rebind_entered(own, (uintptr_t)__builtin_frame_address(0), context, sig, (uintptr_t)catcher);
        mine = entered.mine;
        lost = entered.lost;
    }
    uint64_t who = own != NULL ? own->who : 0;
    catcher(sig, info, context);
    /* C may have switched away from the handler and resumed it on another
     * thread (defect 3527), whose record is the one asked for anew: the handler
     * is over wherever it returns (defect 3539). macOS refuses the return
     * below there, with C alone too: `__sigreturn` answers -1 and the C
     * library's own trampoline traps, 3 runs of 3 (2026-12-27). */
    HeroSignalStack *now = hero_signal_own_anew();
    if (own != NULL) hero_rebind_ended(now, mine, lost && now != NULL && now->who == who);
    __sigreturn(context, HERO_REBIND_RETURN_FLAVOR, token);
    __builtin_trap();
}

/* The thunk's question (`parts/sigguard.c`): any entry standing refuses, on
 * whatever stack and however pinned (a handler suspended by a swap is still
 * handling its signal), told as unsure where the innermost is marked so and
 * as switched where it is pinned by a swap or a `setcontext`. No prune by
 * the thunk's own frame (rule 5). */
__attribute__((noinline)) static int hero_rebind_inside(void) {
    HeroSignalStack *own = hero_rebind_own();
    if (own == NULL || !hero_rebind_standing(own)) return HERO_SIG_OUTSIDE;
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        const HeroRebindEntry *e = hero_signal_entry(own, i);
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

#endif
