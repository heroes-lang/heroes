/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sighandlers.c — the handlers of C's this process is inside, each an
 * entry of one table, whatever thread runs it (defect 3539, 2026-12-27;
 * design.md §1.12 and §4.19).
 *
 * WHY THE PROCESS'S AND NOT A THREAD'S. A handler of C's is frames on a stack,
 * and `swapcontext` lets any thread go on with a stack. Until this defect what
 * the runtime knew of a handler lay in the record of the thread the signal
 * came to, so three things followed once another thread resumed it, each read
 * on macOS and unrun elsewhere that day: a callback made inside the handler
 * there was let through (exit 0, the program's function run where the
 * allocator may be half way through a step); a handler left by `siglongjmp`
 * there refused every later callback of the first thread, which was inside
 * nothing; and one that came back to the first thread and left there by a
 * jump refused them too. That record is given back with its thread, besides,
 * and a handler may outlive the thread it began on.
 *
 * WHY NOT THE STACK'S OWN MEMORY. The first thread would read it to learn
 * whether a handler it began still counts, and C may have freed the stack.
 *
 * A HANDLER HAS TWO THREADS. The one it BEGAN on (`began`) is inside it until it
 * is over, wherever it ends: the code the signal interrupted is that thread's,
 * and so is whatever step it interrupted (panel 255's ruling R4). The one that
 * RUNS it, or ran it last, (`runner`) has it from the landing that resumes it
 * there to the switch, the jump or the return that leaves its stack, and no
 * longer: nothing of that thread's was interrupted. They are one thread in most
 * programs. NO THREAD KEEPS A LIST: a list went stale where another thread ended
 * what it named, had a last place past which a handler was on none, and was
 * walked by rules that never asked who ran what they found; so a thread's
 * handlers are the entries that name it, and its record keeps one count
 * (`HeroSignalStack`'s `listed`), whether any may. A RULE TOUCHES ONLY WHAT ITS
 * THREAD RUNS: what the first thread does while a second is inside the handler,
 * a swap to another of its tasks, a jump, a `setcontext`, says nothing of it.
 *
 * AND WHICH RESUMPTION IS WHICH IS ONE WORD. `hold` carries the entry's turn, a
 * count that moves each time the handler is resumed, and under it everything a
 * rule may write about the handler: how many swaps suspend it, whether it runs,
 * whether a jump may have left it. A slot and a turn are a NUMBER, and every
 * one of those is written by a compare and exchange that asks for the number
 * its writer judged. So what a rule on one thread, or a swap's frame that comes
 * back late, has to say of a handler touches it only while nobody has resumed it
 * since; and `runner` carries the turn it was written for, so between the two
 * stores of a resumption the handler is nobody's rather than the last one's.
 * Nobody writes in another thread's record, waits, takes a lock or allocates.
 *
 * WHAT IS SHARED AND HOW. Every word another thread may read is atomic, and a
 * slot is read by its turn: the word first, the fields, then a compare and
 * exchange on the word that was read, which fails if the slot has changed hands
 * between. A slot is given out by one compare and exchange and published by a
 * second store, `HERO_HOLD_USED`, once it is filled. Lock-free words alone:
 * inside a signal.
 *
 * AND WHAT A JUMP LEFT OF ONE IS THE PROCESS'S TOO (`hero_lefts`, below): the
 * frames of a handler left by a jump are memory of a stack any thread may run on
 * next, so a span kept in the record of the thread that jumped went stale where
 * another ran there, and said nothing to one that jumped back into it.
 *
 * Needs `hero_signal_hold_all`, `parts/sigguard.c`'s, which comes next. What a
 * thread may take, and when, is `parts/sighops.c`'s, and the two routes'
 * (`parts/sigentries.c`, `parts/rebind_entries.c`). */
#if !defined(_WIN32)

/* A slot for each handler that stands, but those counted in another
 * (`inner`): eight to a stack (`HERO_SIG_DEPTH`), so handlers on 512 stacks at
 * least. Zeroed memory the system maps as it is first written, so a program with
 * no handler pays the address space alone.
 *
 * FULL, A HANDLER RUNS WITH NO SLOT, and `hero_handlers_unkept` counts it, for
 * the process and not for a thread, since nothing names the thread that will go
 * on with it. THE SIDE THIS ERRS ON IS THE TOLD REFUSAL: while the count is not
 * 0, a callback is refused on every thread that is inside a handler or off its
 * own stack, where one of those may be running, whether one is or not. It ends
 * as each of them returns, on whatever thread; one that leaves by a jump instead
 * is not known to have left, and the count keeps it until the process ends. */
#define HERO_SIG_HANDLERS 4096
#define HERO_SIG_HANDLER_SLOT ((uint64_t)HERO_SIG_HANDLERS - 1)
#define HERO_SIG_HANDLER_BITS 12
_Static_assert(HERO_SIG_HANDLERS == 1 << HERO_SIG_HANDLER_BITS, "a number's low bits name the slot");

/* `hold`: whether the slot is in use, or being filled or emptied; what is said of
 * the handler; how many swaps suspend it; and above them its turn, 40 bits,
 * which never goes back.
 *
 * RESUMED: the last switch seen while it stood landed in its own frames, so it
 * RUNS, and neither that switch nor an older one pins it. HELD: a `setcontext`
 * into a coroutine's stack holds it until it ends or is resumed (rule 6), or a
 * swap had no room to say it suspends it. ORPHAN: the thread it began on has
 * ended, or it began on a thread of C's own, so it refuses only a thread that
 * runs it. REMADE: the memory its frames lie in was made another stack since
 * (`makecontext` over it, a thread claimed on it): nothing goes on there, so no
 * thread resumes it; the one it began on refuses as before, for the author's
 * ruling R4 (panel 255). SAVED: a save point was made inside its frames (defect
 * 2872). KEPT, two bits: why a jump this runtime followed and judged left the
 * entry standing with no mark (`HERO_SIG_KEPT_UNPLACED`, `HERO_SIG_KEPT_AWAY`),
 * for the refusal's words alone. UNSURE, three bits: 1 where a jump this runtime
 * could not follow passed over it, 2 where the entry is itself a re-entry (a
 * jump landed in frames the thread had left), 3 where a jump onto a coroutine's
 * stack passed over it and did not leave it (defect 2705) and 4 the same onto a
 * stack route A holds a coroutine's with no switch into it seen (defect 2745), 5
 * where a jump made inside its frames on a coroutine's stack landed off that
 * stack while a save point made inside them could still switch back (defect
 * 2872), 6 where a jump made inside its frames with no save point seen there
 * landed off the stack they lie on, not back into the call its signal
 * interrupted (panel 264's R1, defect 2919: a save point this runtime cannot see
 * may switch back). */
#define HERO_HOLD_USED ((uint64_t)1)
#define HERO_HOLD_FILLING ((uint64_t)2)
#define HERO_HOLD_RESUMED ((uint64_t)4)
#define HERO_HOLD_HELD ((uint64_t)8)
#define HERO_HOLD_ORPHAN ((uint64_t)16)
#define HERO_HOLD_REMADE ((uint64_t)32)
#define HERO_HOLD_SAVED ((uint64_t)64)
#define HERO_HOLD_KEPT ((uint64_t)1 << 7)
#define HERO_HOLD_UNSURE ((uint64_t)1 << 9)
#define HERO_HOLD_SWAP ((uint64_t)1 << 12)
#define HERO_HOLD_TURN ((uint64_t)1 << 24)
#define HERO_HOLD_SWAPS (HERO_HOLD_TURN - HERO_HOLD_SWAP)

/* One handler of C's a thread is inside, on both routes (Darwin's trampoline,
 * `parts/rebind.c`; Linux's wrapper, `parts/siginstall.c`; panel 255's R1 and
 * R3, defects 2679 and 2702). Its frame, compared and never read through; `serial`,
 * the number it was born with, unique in the process, which a record of route A
 * and the wrapper's frame name it by; the alternate stack it was pushed on (none
 * where `alt_lo == alt_hi`); and what is written once, as it begins. A thread is
 * named by its claim's number (`who`, `parts/sigguard.c`), 0 for one of C's own
 * that has no record. */
typedef struct {
    _Atomic uint64_t hold;
    /* The thread that runs it or ran it last, and the turn that was said for
     * (`hero_runner_word`); 0 for the thread once one it did not begin on has
     * left it. */
    _Atomic uint64_t runner;
    /* When the thread that runs it took it, on one clock with every birth:
     * which of a thread's handlers is the innermost, and which stood there
     * before. */
    _Atomic uint64_t since;
    _Atomic uint64_t born;
    _Atomic uint64_t serial;
    _Atomic uint64_t began;
    _Atomic uintptr_t at;
    _Atomic uintptr_t alt_lo;
    _Atomic uintptr_t alt_hi;
    /* Where the signal interrupted a switch of contexts the thread was
     * making, the contexts that switch saves into and loads (defect 2871);
     * `cut_to` 0 elsewhere. */
    _Atomic uintptr_t cut_from;
    _Atomic uintptr_t cut_to;
    /* The stack pointer the signal interrupted, read from the context the
     * kernel hands the handler (defect 2918); 0 where none was read (an entry
     * a landing pushed). */
    _Atomic uintptr_t int_sp;
    /* The stack the address sanitizer held its thread to run on as it began,
     * `told_lo == told_hi` for the thread's own (`hero_signal_ended`). */
    _Atomic uintptr_t told_lo;
    _Atomic uintptr_t told_hi;
    /* How many handlers begun inside it, on its stack, have no entry of their
     * own (`hero_signal_nested`): they go where it goes, and end with it. */
    _Atomic int inner;
    /* Whether the decision stack of the thread it began on was held as the
     * signal came, a callback's stub between taking its slot and giving it back
     * (defect 3307, `hero_cb_decision_held`); 0 for an entry a landing pushed. */
    _Atomic int decided;
    /* What of this runtime's the signal interrupted on that thread, a step of the
     * allocator (1) or of the record of what was lent to C (2), else 0: a jump
     * out of the handler abandons it, on whatever thread it is made. */
    _Atomic int step;
} HeroSigEntry;

static HeroSigEntry hero_handlers[HERO_SIG_HANDLERS];
/* How many handlers stand, those with no slot too, which a question asks before
 * it walks: raised before a handler can be found and lowered after it cannot, so
 * 0 is never read while one stands. And which slots, a bit each, with how many of
 * the words of bits were ever written: the lowest free slot is given out, so a
 * walk reads a word for every 64 handlers that ever stood at once, and the
 * entries in use. */
static _Atomic int hero_handlers_used = 0;
static _Atomic int hero_handlers_unkept = 0;
static _Atomic int hero_handlers_words = 0;
static _Atomic uint64_t hero_handlers_bits[HERO_SIG_HANDLERS / 64];
static _Atomic uint64_t hero_handlers_clock = 0;

/* The next slot in use at or above `from` of a table whose `words` words of bits
 * are `bits`, -1 where there is none. */
__attribute__((always_inline)) static inline int hero_slot_next(const _Atomic uint64_t *bits, int words, int from) {
    for (int w = from / 64; w < words; w += 1) {
        uint64_t some = atomic_load_explicit(&bits[w], memory_order_acquire);
        if (w == from / 64) some &= ~(uint64_t)0 << (from % 64);
        if (some != 0) return w * 64 + __builtin_ctzll(some);
    }
    return -1;
}
static int hero_handler_next(int from) {
    return hero_slot_next(hero_handlers_bits, atomic_load_explicit(&hero_handlers_words, memory_order_acquire), from);
}

/* Whether no handler of C's stands in the whole process: one read. */
static inline bool hero_signal_none(void) {
    return atomic_load_explicit(&hero_handlers_used, memory_order_relaxed) == 0;
}

static uint64_t hero_handler_number(uint64_t hold, int slot) {
    return (hold / HERO_HOLD_TURN) << HERO_SIG_HANDLER_BITS | (uint64_t)slot;
}
static HeroSigEntry *hero_handler_slot(uint64_t number) { return &hero_handlers[number & HERO_SIG_HANDLER_SLOT]; }

static uint64_t hero_handler_state(const HeroSigEntry *e) { return atomic_load_explicit(&e->hold, memory_order_acquire); }
static int hero_hold_unsure(uint64_t hold) { return (int)(hold / HERO_HOLD_UNSURE & 7); }
static int hero_hold_kept(uint64_t hold) { return (int)(hold / HERO_HOLD_KEPT & 3); }

/* Whether `hold` still carries the turn `number` was given. */
static bool hero_handler_turn_stands(uint64_t hold, uint64_t number) {
    return (hold & HERO_HOLD_USED) != 0 && hold / HERO_HOLD_TURN == number >> HERO_SIG_HANDLER_BITS;
}

/* The entry `number` names, NULL where its handler has ended or been resumed
 * since. */
static HeroSigEntry *hero_handler_held(uint64_t number) {
    if (number == 0) return NULL;
    HeroSigEntry *e = hero_handler_slot(number);
    return hero_handler_turn_stands(hero_handler_state(e), number) ? e : NULL;
}

/* The entry of the handler born `serial`, whoever runs it, NULL where it is
 * over; its number now in `number`. */
static HeroSigEntry *hero_handler_of(uint64_t serial, uint64_t *number) {
    if (serial == 0) return NULL;
    HeroSigEntry *e = hero_handler_slot(serial);
    uint64_t hold = hero_handler_state(e);
    if ((hold & HERO_HOLD_USED) == 0 || atomic_load_explicit(&e->serial, memory_order_relaxed) != serial) return NULL;
    if (number != NULL) *number = hero_handler_number(hold, (int)(serial & HERO_SIG_HANDLER_SLOT));
    return e;
}

/* `runner`'s word for the thread `who` and the turn `hold` carries, its low 20
 * bits; and whether thread `who` runs the handler of `e`, or ran it last, its
 * state read as `hold`. A resumption moves the turn and then says who: between
 * the two the handler is nobody's. */
#define HERO_RUNNER_TURNS ((uint64_t)1 << 20)
static uint64_t hero_runner_word(uint64_t who, uint64_t hold) {
    return who * HERO_RUNNER_TURNS | (hold / HERO_HOLD_TURN & (HERO_RUNNER_TURNS - 1));
}
static bool hero_handler_run_by(const HeroSigEntry *e, uint64_t hold, uint64_t who) {
    return who != 0 && (hold & HERO_HOLD_USED) != 0 && atomic_load(&e->runner) == hero_runner_word(who, hold);
}

/* Whether the handler of `e` began on thread `who`, which stands. */
static bool hero_handler_began_by(const HeroSigEntry *e, uint64_t hold, uint64_t who) {
    return who != 0 && (hold & HERO_HOLD_ORPHAN) == 0 && atomic_load_explicit(&e->began, memory_order_relaxed) == who;
}

/* The next slot at or above `from` whose handler thread `who` runs, or with
 * `began` began, its number in `number`; -1 where there is none. */
static int hero_handler_next_of(int from, uint64_t who, bool began, uint64_t *number) {
    for (int i = hero_handler_next(from); i >= 0; i = hero_handler_next(i + 1)) {
        const HeroSigEntry *e = &hero_handlers[i];
        uint64_t hold = hero_handler_state(e);
        if ((hold & HERO_HOLD_USED) == 0) continue;
        if (!hero_handler_run_by(e, hold, who) && !(began && hero_handler_began_by(e, hold, who))) continue;
        *number = hero_handler_number(hold, i);
        return i;
    }
    return -1;
}
/* Every handler thread `who` runs (or, `began`, began), `i` its slot; no order. */
#define HERO_HANDLERS_OF(i, who, began, number)                                                                      \
    for (int i = hero_handler_next_of(0, (who), (began), (number)); i >= 0;                                          \
         i = hero_handler_next_of(i + 1, (who), (began), (number)))

/* A handler begins at `at` on the thread `who`, interrupting `int_sp`: the
 * lowest free slot, filled and then published. Its number, 0 where every slot is
 * in use. Every signal but a fault's held. */
static uint64_t hero_handler_born(uint64_t who, uintptr_t at, uintptr_t alt_lo, uintptr_t alt_hi, int unsure,
                                  uintptr_t int_sp) {
    for (int w = 0; w < HERO_SIG_HANDLERS / 64; w += 1) {
        uint64_t some = ~atomic_load_explicit(&hero_handlers_bits[w], memory_order_relaxed);
        for (; some != 0; some &= some - 1) {
            int slot = w * 64 + __builtin_ctzll(some);
            HeroSigEntry *e = &hero_handlers[slot];
            uint64_t hold = atomic_load_explicit(&e->hold, memory_order_relaxed);
            if ((hold & (HERO_HOLD_USED | HERO_HOLD_FILLING)) != 0) continue;
            uint64_t turn = (hold / HERO_HOLD_TURN + 1) * HERO_HOLD_TURN;
            if (!atomic_compare_exchange_strong(&e->hold, &hold, turn | HERO_HOLD_FILLING)) continue;
            /* No field of the slot's new life is read beside its last one's word. */
            atomic_thread_fence(memory_order_release);
            uint64_t number = hero_handler_number(turn, slot);
            uint64_t now = atomic_fetch_add(&hero_handlers_clock, 1) + 1;
            atomic_store_explicit(&e->runner, hero_runner_word(who, turn), memory_order_relaxed);
            atomic_store_explicit(&e->since, now, memory_order_relaxed);
            atomic_store_explicit(&e->born, now, memory_order_relaxed);
            atomic_store_explicit(&e->serial, number, memory_order_relaxed);
            atomic_store_explicit(&e->began, who, memory_order_relaxed);
            atomic_store_explicit(&e->at, at, memory_order_relaxed);
            atomic_store_explicit(&e->alt_lo, alt_lo, memory_order_relaxed);
            atomic_store_explicit(&e->alt_hi, alt_hi, memory_order_relaxed);
            atomic_store_explicit(&e->cut_from, 0, memory_order_relaxed);
            atomic_store_explicit(&e->cut_to, 0, memory_order_relaxed);
            atomic_store_explicit(&e->int_sp, int_sp, memory_order_relaxed);
            atomic_store_explicit(&e->told_lo, 0, memory_order_relaxed);
            atomic_store_explicit(&e->told_hi, 0, memory_order_relaxed);
            atomic_store_explicit(&e->inner, 0, memory_order_relaxed);
            atomic_store_explicit(&e->decided, 0, memory_order_relaxed);
            atomic_store_explicit(&e->step, 0, memory_order_relaxed);
            atomic_fetch_add(&hero_handlers_used, 1);
            int words = atomic_load_explicit(&hero_handlers_words, memory_order_relaxed);
            while (words < w + 1 && !atomic_compare_exchange_weak(&hero_handlers_words, &words, w + 1)) {
            }
            uint64_t states = (uint64_t)unsure * HERO_HOLD_UNSURE | (who == 0 ? HERO_HOLD_ORPHAN : 0);
            atomic_store_explicit(&e->hold, turn | HERO_HOLD_USED | states, memory_order_release);
            atomic_fetch_or(&hero_handlers_bits[w], (uint64_t)1 << (slot % 64));
            return number;
        }
    }
    return 0;
}

/* The handler `number` names has ended, or was left: its slot given back.
 * False where the number no longer stands. */
static bool hero_handler_over(uint64_t number) {
    HeroSigEntry *e = hero_handler_held(number);
    if (e == NULL) return false;
    uint64_t hold = atomic_load_explicit(&e->hold, memory_order_relaxed);
    while (hero_handler_turn_stands(hold, number)) {
        uint64_t turn = hold / HERO_HOLD_TURN * HERO_HOLD_TURN;
        if (atomic_compare_exchange_weak(&e->hold, &hold, turn | HERO_HOLD_FILLING)) {
            int slot = (int)(number & HERO_SIG_HANDLER_SLOT);
            atomic_fetch_and(&hero_handlers_bits[slot / 64], ~((uint64_t)1 << (slot % 64)));
            atomic_fetch_sub(&hero_handlers_used, 1);
            atomic_store_explicit(&e->hold, turn, memory_order_release);
            return true;
        }
    }
    return false;
}

/* What is said of the handler `number` names, `drop` no longer and `put` from
 * now on, in one step; false where it is over or was resumed since. */
static bool hero_handler_change(uint64_t number, uint64_t drop, uint64_t put) {
    HeroSigEntry *e = hero_handler_held(number);
    if (e == NULL) return false;
    uint64_t hold = atomic_load_explicit(&e->hold, memory_order_relaxed);
    while (hero_handler_turn_stands(hold, number)) {
        uint64_t next = (hold & ~drop) | put;
        if (next == hold || atomic_compare_exchange_weak(&e->hold, &hold, next)) return true;
    }
    return false;
}

/* `unsure` said of the handler `number` names where nothing was. */
static void hero_handler_doubt(uint64_t number, int unsure) {
    const HeroSigEntry *e = hero_handler_held(number);
    if (e != NULL && hero_hold_unsure(hero_handler_state(e)) == 0) {
        (void)hero_handler_change(number, 7 * HERO_HOLD_UNSURE, (uint64_t)unsure * HERO_HOLD_UNSURE);
    }
}
static void hero_handler_kept(uint64_t number, int why) {
    (void)hero_handler_change(number, 3 * HERO_HOLD_KEPT, (uint64_t)why * HERO_HOLD_KEPT);
}

/* The handler `number` names runs again, on the thread `who` (0 for one of C's
 * that has no record): its turn moved, no swap suspending it, nothing holding
 * it. One on an alternate stack that a jump off it left standing unsure whether
 * it left (parked since defect 2918) is now one left by a jump and jumped back
 * into, and the refusal says so (REENTERED), as it said while that jump dropped
 * its entry and the landing pushed one. Its number from now on, 0 where the one
 * asked with no longer stands: it is over, or somebody else was first. */
static uint64_t hero_handler_turned(uint64_t number, uint64_t who) {
    HeroSigEntry *e = hero_handler_held(number);
    if (e == NULL) return 0;
    bool alternate = e->alt_hi > e->alt_lo;
    uint64_t hold = atomic_load_explicit(&e->hold, memory_order_relaxed);
    while (hero_handler_turn_stands(hold, number)) {
        uint64_t said = hold & (HERO_HOLD_ORPHAN | HERO_HOLD_REMADE | HERO_HOLD_SAVED | 3 * HERO_HOLD_KEPT);
        uint64_t unsure = (uint64_t)hero_hold_unsure(hold);
        if (alternate && unsure >= 3) unsure = 2;
        uint64_t turn = (hold / HERO_HOLD_TURN + 1) * HERO_HOLD_TURN;
        uint64_t next = turn | HERO_HOLD_USED | HERO_HOLD_RESUMED | said | unsure * HERO_HOLD_UNSURE;
        if (atomic_compare_exchange_weak(&e->hold, &hold, next)) {
            atomic_store(&e->runner, hero_runner_word(who, next));
            return hero_handler_number(next, (int)(number & HERO_SIG_HANDLER_SLOT));
        }
    }
    return 0;
}

/* The thread `who`, which runs the handler `number` names, leaves its frames:
 * it is nobody's until a thread resumes it. */
static void hero_handler_parted(uint64_t number, uint64_t who) {
    HeroSigEntry *e = hero_handler_held(number);
    if (e == NULL) return;
    uint64_t turn = (number >> HERO_SIG_HANDLER_BITS) * HERO_HOLD_TURN, mine = hero_runner_word(who, turn);
    (void)atomic_compare_exchange_strong(&e->runner, &mine, hero_runner_word(0, turn));
}

/* Whether swaps made while the handler stood have not come back, or it is held. */
static bool hero_hold_suspended(uint64_t hold) { return (hold & (HERO_HOLD_SWAPS | HERO_HOLD_HELD)) != 0; }

/* One swap more suspends the handler `number` names, if it still stands. Past the
 * count's end, 4,095 swaps, and where the swap has no room to take its own back
 * (`counted` false), it is held instead until it ends or is resumed: the side a
 * told refusal is on, and no longer than rule 6's. */
static void hero_handler_suspend(uint64_t number, bool counted) {
    HeroSigEntry *e = hero_handler_held(number);
    if (e == NULL) return;
    uint64_t hold = atomic_load_explicit(&e->hold, memory_order_relaxed);
    while (hero_handler_turn_stands(hold, number)) {
        bool room = counted && (hold & HERO_HOLD_SWAPS) != HERO_HOLD_SWAPS;
        if (atomic_compare_exchange_weak(&e->hold, &hold, room ? hold + HERO_HOLD_SWAP : hold | HERO_HOLD_HELD)) return;
    }
}

/* A swap that suspended the handler `number` names has come back, on whatever
 * thread. Where the handler was resumed since, its number is gone and so is the
 * mark. */
static void hero_handler_release(uint64_t number) {
    HeroSigEntry *e = hero_handler_held(number);
    if (e == NULL) return;
    uint64_t hold = atomic_load_explicit(&e->hold, memory_order_relaxed);
    while (hero_handler_turn_stands(hold, number) && (hold & HERO_HOLD_SWAPS) != 0) {
        if (atomic_compare_exchange_weak(&e->hold, &hold, hold - HERO_HOLD_SWAP)) return;
    }
}

/* The number of the handler whose frame lies highest in `[lo, hi)`, at or above
 * `t` and below `under`, its frame in `at`, whoever runs it; 0 where none does.
 * One whose stack was made another's is never named. */
static uint64_t hero_handler_topmost(uintptr_t lo, uintptr_t hi, uintptr_t t, uintptr_t under, uintptr_t *at) {
    uint64_t found = 0;
    for (int i = hero_handler_next(0); i >= 0; i = hero_handler_next(i + 1)) {
        const HeroSigEntry *e = &hero_handlers[i];
        uint64_t hold = hero_handler_state(e);
        if ((hold & HERO_HOLD_USED) == 0 || (hold & HERO_HOLD_REMADE) != 0) continue;
        uintptr_t frame = atomic_load_explicit(&e->at, memory_order_relaxed);
        if (frame < lo || frame >= hi || frame < t || frame >= under || (found != 0 && frame <= *at)) continue;
        *at = frame;
        found = hero_handler_number(hold, i);
    }
    return found;
}

/* The alternate stack holding `t` that a handler still standing began on,
 * whichever thread's it is and whatever that thread has registered since: C
 * parks a handler there, gives the thread another alternate stack, and goes on
 * with the first anywhere. */
static bool hero_handler_alternate(uintptr_t t, uintptr_t *lo, uintptr_t *hi) {
    for (int i = hero_handler_next(0); i >= 0; i = hero_handler_next(i + 1)) {
        const HeroSigEntry *e = &hero_handlers[i];
        uint64_t hold = hero_handler_state(e);
        uintptr_t l = atomic_load_explicit(&e->alt_lo, memory_order_relaxed);
        uintptr_t h = atomic_load_explicit(&e->alt_hi, memory_order_relaxed);
        if ((hold & HERO_HOLD_USED) == 0 || (hold & HERO_HOLD_REMADE) != 0) continue;
        if (h <= l || t - 1 < l || t - 1 >= h) continue;
        atomic_thread_fence(memory_order_acquire);
        if (!hero_handler_turn_stands(atomic_load_explicit(&e->hold, memory_order_relaxed), hero_handler_number(hold, i))) {
            continue;
        }
        *lo = l;
        *hi = h;
        return true;
    }
    return false;
}

/* THE FRAMES OF A HANDLER LEFT BY A JUMP (rule 6, defect 2855). A jump that
 * leaves a handler leaves its frames below the frame its wrapper, or its
 * trampoline, made, down to the frame making the jump where that lies on the
 * same stack, else to that stack's bottom; they are kept as a span until a
 * thread is seen running there again (a save point, a jump, a swap or a
 * handler's own frame inside it), which overwrites the span from that frame up.
 * A landing inside a span is that handler re-entered: shape R, a handler left
 * by a jump and jumped back into, from its own stack or another (panel 255's
 * `rr_2`, a residue until this defect). Until this defect any landing below the
 * frame making the jump on that frame's stack was read as one, and a coroutine
 * on a stack carved from the thread's own, which a switch the runtime never sees
 * had entered, leaving for good by a `longjmp` to the save point its host made
 * below it (panel 259's `escape_carved`), was told it had re-entered a handler
 * the program does not have, and refused.
 *
 * ONE THREAD AT A TIME RUNS ON A STACK, so one alone edits the spans of it, and
 * another reads them only to learn that they are none of its own: a slot is
 * read whole by its turn, as a handler's is, and no more is asked of the order
 * its two ends are written in. */
#define HERO_SIG_LEFTS 1024
typedef struct {
    _Atomic uint64_t hold; /* `HERO_HOLD_USED`, `HERO_HOLD_FILLING` and the slot's turn */
    _Atomic uintptr_t lo;
    _Atomic uintptr_t hi;
    /* The stack it lay on. */
    _Atomic uintptr_t slo;
    _Atomic uintptr_t shi;
    /* The thread whose stack that is, its own or an alternate one, and whose end
     * is the span's; 0 for a stack C made. */
    _Atomic uint64_t owner;
} HeroSigLeft;
static HeroSigLeft hero_lefts[HERO_SIG_LEFTS];
static _Atomic int hero_lefts_used = 0;
static _Atomic uint64_t hero_lefts_bits[HERO_SIG_LEFTS / 64];
/* Set once a span found no slot and none of its own stack to widen: from then on
 * a landing below the frame making the jump, on that frame's stack, is held a
 * re-entry too, as before 2855. */
static _Atomic int hero_lefts_lost = 0;

/* One slot as it stood at one moment. */
typedef struct {
    uint64_t hold;
    uintptr_t lo;
    uintptr_t hi;
    uintptr_t slo;
    uintptr_t shi;
    uint64_t owner;
} HeroSigSpan;

static void hero_signal_hold_all(sigset_t *was); /* `parts/sigguard.c` */

/* Whether no span is kept in the whole process: one read. */
static inline bool hero_lefts_none(void) {
    return atomic_load_explicit(&hero_lefts_used, memory_order_relaxed) == 0;
}

static int hero_left_next(int from) { return hero_slot_next(hero_lefts_bits, HERO_SIG_LEFTS / 64, from); }

static bool hero_left_read(int k, HeroSigSpan *s) {
    const HeroSigLeft *l = &hero_lefts[k];
    s->hold = atomic_load_explicit(&l->hold, memory_order_acquire);
    if ((s->hold & HERO_HOLD_USED) == 0) return false;
    s->lo = atomic_load_explicit(&l->lo, memory_order_relaxed);
    s->hi = atomic_load_explicit(&l->hi, memory_order_relaxed);
    s->slo = atomic_load_explicit(&l->slo, memory_order_relaxed);
    s->shi = atomic_load_explicit(&l->shi, memory_order_relaxed);
    s->owner = atomic_load_explicit(&l->owner, memory_order_relaxed);
    atomic_thread_fence(memory_order_acquire);
    return atomic_load_explicit(&l->hold, memory_order_relaxed) == s->hold;
}

/* Slot `k` given back, if it still holds what was read in it as `hold`. */
static void hero_left_drop(int k, uint64_t hold) {
    HeroSigLeft *l = &hero_lefts[k];
    uint64_t turn = hold / HERO_HOLD_TURN * HERO_HOLD_TURN;
    if (!atomic_compare_exchange_strong(&l->hold, &hold, turn | HERO_HOLD_FILLING)) return;
    atomic_fetch_and(&hero_lefts_bits[k / 64], ~((uint64_t)1 << (k % 64)));
    atomic_fetch_sub(&hero_lefts_used, 1);
    atomic_store_explicit(&l->hold, turn, memory_order_release);
}

/* A slot for the span `s`; false where every one is in use. */
static bool hero_left_keep(const HeroSigSpan *s) {
    for (int k = 0; k < HERO_SIG_LEFTS; k += 1) {
        HeroSigLeft *l = &hero_lefts[k];
        uint64_t hold = atomic_load_explicit(&l->hold, memory_order_relaxed);
        if ((hold & (HERO_HOLD_USED | HERO_HOLD_FILLING)) != 0) continue;
        uint64_t turn = (hold / HERO_HOLD_TURN + 1) * HERO_HOLD_TURN;
        if (!atomic_compare_exchange_strong(&l->hold, &hold, turn | HERO_HOLD_FILLING)) continue;
        atomic_thread_fence(memory_order_release);
        atomic_store_explicit(&l->lo, s->lo, memory_order_relaxed);
        atomic_store_explicit(&l->hi, s->hi, memory_order_relaxed);
        atomic_store_explicit(&l->slo, s->slo, memory_order_relaxed);
        atomic_store_explicit(&l->shi, s->shi, memory_order_relaxed);
        atomic_store_explicit(&l->owner, s->owner, memory_order_relaxed);
        atomic_store_explicit(&l->hold, turn | HERO_HOLD_USED, memory_order_release);
        atomic_fetch_or(&hero_lefts_bits[k / 64], (uint64_t)1 << (k % 64));
        atomic_fetch_add(&hero_lefts_used, 1);
        return true;
    }
    return false;
}

/* The frames `[lo, hi)` of a handler just left, on the stack `[slo, shi)`, which
 * is the thread `owner`'s where that is not 0; with every signal but a fault's
 * held. A span that touches one of its stack widens it. Where every slot is in
 * use the nearest of its stack is widened, since what lies between the two is
 * frames left too (defect d-lane-sig-family-4: until then a full record's first
 * span was widened to the hull of two stacks, and a correct coroutine resumed on
 * a stack mapped between them read as re-entering a handler, panel 262's
 * `wide`). A thread had sixteen of its own until defect 3539, and two of another
 * stack's were merged to free one: no thread may touch another stack's now. */
static void hero_left_add(uintptr_t lo, uintptr_t hi, uintptr_t slo, uintptr_t shi, uint64_t owner) {
    if (hi <= lo) return;
    HeroSigSpan s, left = {0, lo, hi, slo, shi, owner};
    int near = -1;
    uintptr_t gap = UINTPTR_MAX;
    for (int k = hero_left_next(0); k >= 0 && gap != 0; k = hero_left_next(k + 1)) {
        if (!hero_left_read(k, &s) || s.slo != slo || s.shi != shi) continue;
        uintptr_t d = s.hi < lo ? lo - s.hi : s.lo > hi ? s.lo - hi : 0;
        if (d >= gap) continue;
        gap = d;
        near = k;
    }
    if (gap != 0 && hero_left_keep(&left)) return;
    if (near < 0) {
        atomic_store(&hero_lefts_lost, 1);
        return;
    }
    HeroSigLeft *l = &hero_lefts[near];
    if (lo < atomic_load(&l->lo)) atomic_store(&l->lo, lo);
    if (hi > atomic_load(&l->hi)) atomic_store(&l->hi, hi);
}

/* Whether slot `k` is a span of the stack `frame` lies on, some of it above. */
static bool hero_left_above(int k, uintptr_t frame, HeroSigSpan *s) {
    return hero_left_read(k, s) && frame >= s->slo && frame < s->shi && frame < s->hi;
}

/* A thread seen running at `frame`: every span its stack holds above the frame
 * runs again, from the frame up. One read where no span is kept, and a walk
 * where none of them is this stack's. EDITED WITH EVERY SIGNAL BUT A FAULT'S
 * HELD (defect d-lane-ci17triage-4): every handler's entry asks this, so a
 * handler taken inside a walk, a second signal or the same one under
 * `SA_NODEFER`, removed the span the walk in progress was removing; that walk
 * then wrote one slot before the arrays the spans were in then (Linux arm64
 * `--sanitize -O0`: *index -1 out of bounds for type 'uintptr_t[16]'*,
 * `run/fixedbugs-a-signal-taken-inside-another-handlers-entry-...`). */
__attribute__((noinline)) static void hero_left_lived_at(uintptr_t frame) {
    HeroSigSpan s;
    int k = hero_left_next(0);
    while (k >= 0 && !hero_left_above(k, frame, &s)) k = hero_left_next(k + 1);
    if (k < 0) return;
    sigset_t was;
    hero_signal_hold_all(&was);
    for (; k >= 0; k = hero_left_next(k + 1)) {
        if (!hero_left_above(k, frame, &s)) continue;
        if (frame > s.lo) {
            atomic_store(&hero_lefts[k].hi, frame);
        } else {
            hero_left_drop(k, s.hold);
        }
    }
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}
static inline void hero_left_lived(uintptr_t frame) {
    if (!hero_lefts_none()) hero_left_lived_at(frame);
}

/* Whether `t` lies inside the frames of a handler left by a jump, on whatever
 * thread it was left. */
static bool hero_left_holds(uintptr_t t) {
    HeroSigSpan s;
    if (hero_lefts_none()) return false;
    for (int k = hero_left_next(0); k >= 0; k = hero_left_next(k + 1)) {
        if (hero_left_read(k, &s) && t >= s.lo && t < s.hi) return true;
    }
    return false;
}

/* The memory `[lo, hi)` made another stack: the spans of every stack that lies in
 * it, or overlaps it, forgotten; not those of a stack it was carved from. */
static void hero_lefts_gone(uintptr_t lo, uintptr_t hi) {
    HeroSigSpan s;
    if (hero_lefts_none()) return;
    for (int k = hero_left_next(0); k >= 0; k = hero_left_next(k + 1)) {
        if (!hero_left_read(k, &s) || s.slo >= hi || lo >= s.shi) continue;
        bool carved = s.slo <= lo && hi <= s.shi && (s.slo != lo || s.shi != hi);
        if (!carved) hero_left_drop(k, s.hold);
    }
}

/* The thread numbered `who` has ended: the spans of its own stack and of its
 * alternate ones forgotten, by its number, since that memory may be another
 * thread's already. */
static void hero_lefts_over(uint64_t who) {
    HeroSigSpan s;
    if (hero_lefts_none()) return;
    for (int k = hero_left_next(0); k >= 0; k = hero_left_next(k + 1)) {
        if (hero_left_read(k, &s) && s.owner == who) hero_left_drop(k, s.hold);
    }
}

/* What `put` says of the handler `number` names is said, and where the thread it
 * began on has ended and its memory was made another stack's too, nothing asks
 * for it again: its slot is given back. Each of the two says its own and then
 * reads both, so one of them at least finds them. */
static void hero_handler_gone(uint64_t number, uint64_t put) {
    if (!hero_handler_change(number, 0, put)) return;
    const uint64_t both = HERO_HOLD_ORPHAN | HERO_HOLD_REMADE;
    if ((hero_handler_state(hero_handler_slot(number)) & both) == both) (void)hero_handler_over(number);
}

/* The memory `[lo, hi)` is another stack from now on: `makecontext` was handed
 * it, or a thread began on it. A handler whose frames lay there never goes on. */
static void hero_handlers_remade(uintptr_t lo, uintptr_t hi) {
    hero_lefts_gone(lo, hi);
    if (hero_signal_none()) return;
    for (int i = hero_handler_next(0); i >= 0; i = hero_handler_next(i + 1)) {
        const HeroSigEntry *e = &hero_handlers[i];
        uint64_t hold = hero_handler_state(e);
        if ((hold & HERO_HOLD_USED) == 0) continue;
        uintptr_t frame = atomic_load_explicit(&e->at, memory_order_relaxed);
        if (frame >= lo && frame < hi) hero_handler_gone(hero_handler_number(hold, i), HERO_HOLD_REMADE);
    }
}

/* A SIGNAL DELIVERED AFRESH ON THE ALTERNATE STACK `[lo, hi)`: the kernel puts
 * its frame at the top, over whatever lay there, so no handler parked on that
 * stack goes on. One whose own thread has ended is over with it: until this
 * defect's reader found it, nothing gave its slot back, and a thread given the
 * same memory for its alternate stack would have taken it for one it resumed. One
 * whose thread stands refuses there as before (the author's ruling R4). */
static void hero_handlers_covered(uintptr_t lo, uintptr_t hi) {
    if (hero_signal_none()) return;
    for (int i = hero_handler_next(0); i >= 0; i = hero_handler_next(i + 1)) {
        const HeroSigEntry *e = &hero_handlers[i];
        uint64_t hold = hero_handler_state(e);
        if ((hold & HERO_HOLD_USED) == 0 || (hold & HERO_HOLD_ORPHAN) == 0) continue;
        uintptr_t frame = atomic_load_explicit(&e->at, memory_order_relaxed);
        if (frame >= lo && frame < hi) (void)hero_handler_over(hero_handler_number(hold, i));
    }
}

#endif
