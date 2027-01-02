/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * parts/own_record.c: THE RECORD OF A THREAD THE PROGRAM OWNS, from its claim
 * until somebody has waited for it (defects 3496, 3512 and 3527, 2026-12-27).
 * Included last of the parts, since it lays out a word of almost every one;
 * `parts/own.c`, included first, says why there is such a record and how a word
 * is declared.
 *
 * A CLAIM STANDS UNTIL THE THREAD HAS BEEN WAITED FOR. Until then it was given
 * back as the thread's function ended, and C's destructors, which run after, met
 * a thread the runtime had forgotten: a callback they made was refused, then,
 * for a while, given a claim of its own for the one call, and a callback they
 * resumed went on with the words of a thread that had none. Now a thread
 * whose function is over is a thread like any other to C and to the program, its
 * callbacks, its handlers and the end of its stack told as before; only what
 * nobody can need again goes back there (`hero_thread_over`), and the rest once
 * the system has said the thread is gone (`hero_own_away`).
 *
 * WHAT A THREAD NOBODY WAITS FOR KEEPS: its record and its decision stack, its
 * alternate stack, and what C's last destructor called back left. The runtime
 * starts at most 256 (`parts/spawn.c`), and a program that ends with one not
 * waited for is told so; `main` ended by `pthread_exit` keeps the same. */
#if defined(HERO_CB_SWITCHED)

/* THE WORDS, BY NAME. Whoever waits reads the first few, on every system; on
 * Darwin every other is here too. The type is each part's own, read from its
 * declaration. */
#if defined(HERO_LEND_QUARANTINE)
#define HERO_OWN_LENDS(X) X(hero_lend_retired)
#else
#define HERO_OWN_LENDS(X)
#endif
#if defined(_WIN32)
#define HERO_OWN_KEPT(X) X(hero_kept_buffer) HERO_OWN_LENDS(X)
#elif defined(HERO_STACK_GUARD_YIELDS_TO_ASAN)
#define HERO_OWN_KEPT(X) X(hero_kept_buffer) X(hero_signal_stack) HERO_OWN_LENDS(X)
#else
#define HERO_OWN_KEPT(X) \
    X(hero_kept_buffer) X(hero_signal_stack) X(hero_stack_alt) X(hero_stack_alt_size) HERO_OWN_LENDS(X)
#endif
#if defined(__APPLE__)
#if defined(HERO_STACK_GUARD_YIELDS_TO_ASAN)
#define HERO_OWN_GUARDS(X) X(hero_lend_retired_next) X(hero_stack_walk_lo) X(hero_stack_walk_hi)
#else
#define HERO_OWN_GUARDS(X) X(hero_stack_alt_was)
#endif
#define HERO_OWN_REST(X) \
    X(hero_thread_number) X(hero_alloc_inside) X(hero_handle_eq_where) X(hero_eq_queue) X(hero_hash_depth)  \
    X(hero_drop) X(hero_callback_mine) X(hero_cb_held) X(hero_cb_crossings) X(hero_dir_names)               \
    X(hero_dir_count) X(hero_dir_room) X(hero_lend_inside)                                                  \
    X(hero_mail_dropping) X(hero_mail_marking) X(hero_exit_asked) X(hero_exit_status) X(hero_fs_why_code)   \
    X(hero_report_here) X(hero_print_open) X(hero_pour_kept) X(hero_run_words) X(hero_run_count)            \
    X(hero_run_room) X(hero_run_line) X(hero_run_line_counted) X(hero_run_line_most) X(hero_run_line_alone) \
    X(hero_run_variables) X(hero_run_variable_count) X(hero_run_variable_room) X(hero_run_folder)           \
    X(hero_run_watched) X(hero_run_outgrew_code) X(hero_run_found_path) X(hero_run_limit_seconds)           \
    X(hero_run_write_limit) X(hero_run_why_code) X(hero_run_signal_code) X(hero_run_stream_code)            \
    X(hero_stack_telling) X(hero_stack_lo) X(hero_stack_hi) X(hero_stack_forking) X(hero_thread_is_home)    \
    X(hero_unwind_this) X(hero_unwind_entering) HERO_OWN_GUARDS(X)
#else
#define HERO_OWN_REST(X)
#endif

#define HERO_OWN_FIELD(name) __typeof__(*name##_at()) name##_own;
struct HeroOwn {
    HeroCbThread thread; /* first: a decision finds it by the record's address (`HERO_CB_THREAD_ABOVE`) */
    int rounds;       /* of the thread's destructors, begun */
    bool over;        /* its function returned, or C ended it */
    bool begun;       /* a word that begins at another value than zero has it (`hero_own_first`) */
    HERO_OWN_KEPT(HERO_OWN_FIELD)
    HERO_OWN_REST(HERO_OWN_FIELD)
};
#undef HERO_OWN_FIELD
_Static_assert(__builtin_offsetof(HeroOwn, thread) == 0, "a decision reads the record's first bytes as this");

#define HERO_OWN_AT(name) \
    __attribute__((always_inline, unused)) static inline __typeof__(*name##_at()) *name##_at(void) { \
        return &hero_own()->name##_own; \
    }
HERO_OWN_KEPT(HERO_OWN_AT)
HERO_OWN_REST(HERO_OWN_AT)
#undef HERO_OWN_AT
__attribute__((always_inline, unused)) static inline HeroCbThread *hero_cb_thread_at(void) {
    return &hero_own()->thread;
}

/* The words of a thread with no record (`parts/own.c`), thread-locals. */
static _Thread_local HeroOwn hero_own_bare;

static void hero_own_first(HeroOwn *own) {
    own->begun = true;
#if defined(__APPLE__)
    own->hero_run_stream_code_own = hero_run_stream_code_first;
#endif
}

__attribute__((noinline, cold)) static HeroOwn *hero_own_else(void) {
    HeroOwn *own = &hero_own_bare;
    if (!own->begun) hero_own_first(own);
    return own;
}

#if defined(__APPLE__)
/* The keys, each written once, before any thread of the program's
 * (`hero_own_claim`), and read from then on. A slot's index is a
 * `pthread_key_t`, whose type `heroes_runtime.h` does not name. */
static __UINTPTR_TYPE__ hero_own_spare = 0;
_Static_assert(__builtin_types_compatible_p(pthread_key_t, __UINTPTR_TYPE__), "the header names a key by this type");

__attribute__((noinline, cold)) static HeroOwn *hero_own_spared(void) {
    return hero_own_spare == 0 ? NULL : (HeroOwn *)pthread_getspecific(hero_own_spare);
}
#elif !defined(_WIN32)
static pthread_key_t hero_own_key = 0;
#endif

/* The record's bytes, to the page. */
static size_t hero_own_bytes(void) {
    size_t page = hero_page_size();
    return (sizeof(HeroOwn) + page - 1) & ~(page - 1);
}

/* What the thread that asks holds and nobody can need again, given back: as its
 * function ends, and after the last destructor C ran on it. */
static void hero_own_idle_away(void) {
    hero_lend_thread_leave();
    hero_eq_thread_leave();
    hero_cb_thread_leave();
}

/* A THREAD IS OVER: its function returned, or C ended it (`by_c`). Called with
 * every signal but a fault's held. A handler C ended the thread from inside
 * never returns, so none stands on it from here on, but one C switched away
 * from on a stack of its own, which another thread may go on with (defect
 * 3539); one C is inside otherwise stands, as anywhere. */
static void hero_thread_over(bool by_c) {
    hero_own()->over = true;
#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)
    if (by_c) hero_signal_handlers_left(&hero_signal_stack, true);
#endif
    hero_cb_over(by_c);
    hero_own_idle_away();
}

#if !defined(_WIN32)
/* THE SYSTEM GIVES THE THREAD'S KEYS BACK, a round of every key's destructor at
 * a time while any has a value, `PTHREAD_DESTRUCTOR_ITERATIONS` of them at most,
 * and C may call back in each. So this one names the record again each time, and
 * counts: in the last, after which the thread ends whatever is left, what C's
 * destructors left idle goes, and the thread's stack is said no thread's
 * (`hero_signal_threads_lo`), whoever may wait for it, since the system hands
 * the memory out again. A thread that comes here with its function not over is
 * `main` ended by `pthread_exit`, which no wait of this runtime's sees. */
static void hero_own_round(void *p) {
    HeroOwn *own = (HeroOwn *)p;
    (void)pthread_setspecific(hero_own_key, own);
    own->rounds += 1;
    bool last = own->rounds >= PTHREAD_DESTRUCTOR_ITERATIONS;
    if (own->over && !last) return;
    sigset_t before;
    hero_spawn_hold(&before);
    if (!own->over) hero_thread_over(true);
    if (last) {
        hero_own_idle_away();
        hero_signal_thread_slot(&own->hero_signal_stack_own);
    }
    pthread_sigmask(SIG_SETMASK, &before, NULL);
}

static pthread_once_t hero_own_once = PTHREAD_ONCE_INIT;
#if defined(__APPLE__)
static void hero_own_spare_round(void *p) { (void)pthread_setspecific(hero_own_spare, p); }
static void hero_own_entered_round(void *place) { hero_entered = (const HeroPlace *)place; }
static void hero_own_keys_make(void) {
    hero_own_spare = hero_cb_key_made(hero_own_spare_round);
    hero_cb_keys_make();
    __atomic_store_n(&hero_entered_key, hero_cb_key_made(hero_own_entered_round), __ATOMIC_RELEASE);
    __atomic_store_n(&hero_own_key, hero_cb_key_made(hero_own_round), __ATOMIC_RELEASE);
}
#else
static void hero_own_keys_make(void) {
    if (pthread_key_create(&hero_own_key, hero_own_round) != 0) {
        hero_cb_refuse("the system refused this runtime a thread key for what it keeps for each thread");
    }
}
#endif
#endif

/* THE RECORD, MADE AND NAMED, before the first of the thread's words is written
 * there (`hero_thread_claim`), with the thread's decision stack below it. `main`
 * is claimed at the program's first line and may have words before that
 * (`hero_args_set`; a constructor's C, which may have installed a handler too),
 * so they are copied into it with every signal held; a thread the program starts
 * is claimed before its first, its signals held since before it began. */
static void hero_own_claim(bool home) {
    if (hero_own_claimed() != NULL) return;
    uintptr_t lo = 0, hi = 0;
#if !defined(_WIN32)
    pthread_once(&hero_own_once, hero_own_keys_make);
    hero_stack_measure(&lo, &hi);
#endif
    size_t size = hero_cb_decide_size(lo, hi);
    char *top = hero_cb_decide_map(size, hero_own_bytes());
    HeroOwn *own = (HeroOwn *)(void *)top;
#if !defined(_WIN32)
    sigset_t before;
    if (home) hero_spawn_hold(&before);
#endif
    if (home) {
        memcpy(own, hero_own_else(), sizeof *own);
#if defined(__APPLE__)
        hero_cb_current = hero_cb_current_bare;
        hero_entered = hero_entered_bare;
#endif
    } else {
        hero_own_first(own);
    }
#if defined(__APPLE__)
    if (pthread_setspecific(hero_own_spare, own) != 0 || pthread_setspecific(hero_own_key, own) != 0) {
        hero_cb_refuse("the system refused this runtime a thread key's slot for what it keeps for each thread");
    }
#else
    hero_own_at = own;
#if !defined(_WIN32)
    if (pthread_setspecific(hero_own_key, own) != 0) {
        hero_cb_refuse("the system refused this runtime a thread key's slot for what it keeps for each thread");
    }
#endif
#endif
    atomic_store_explicit(&hero_own_any, true, memory_order_release);
#if !defined(_WIN32)
    hero_signal_stack.lo = lo;
    hero_signal_stack.hi = hi;
    if (home) pthread_sigmask(SIG_SETMASK, &before, NULL);
#endif
    hero_cb_claimed(top, size);
}

/* WHAT IS LEFT OF A THREAD THAT IS GONE, given back by whoever waited for it:
 * asked only where the system said so (`hero_spawn_join`), its record read by no
 * one else. Where a callback of the thread still waits inside C, the record's
 * addresses stay its own (`hero_cb_decide_away`). */
static void hero_own_away(HeroOwn *own) {
    if (own == NULL) return;
    hero_kept_free(&own->hero_kept_buffer_own);
#if defined(HERO_LEND_QUARANTINE)
    hero_lend_quarantine_away(own->hero_lend_retired_own);
#endif
#if !defined(_WIN32)
    hero_signal_thread_slot(&own->hero_signal_stack_own);
#if !defined(HERO_STACK_GUARD_YIELDS_TO_ASAN)
    if (own->hero_stack_alt_own != NULL) {
        /* No handler goes on there now: one parked on it is over (defect 3539). */
        uintptr_t lo = (uintptr_t)own->hero_stack_alt_own;
        hero_handlers_remade(lo, lo + own->hero_stack_alt_size_own);
        munmap(own->hero_stack_alt_own, own->hero_stack_alt_size_own);
    }
#endif
#endif
    bool named = hero_cb_away(&own->thread);
    hero_cb_decide_away((char *)own, own->thread.decide_size, hero_own_bytes(), named);
}

#else

/* No stack is switched here, so nothing of a thread's outlives its function. */
static void hero_own_claim(bool home) {
    (void)home;
    hero_own_said = true;
    atomic_store_explicit(&hero_own_any, true, memory_order_release);
#if !defined(_WIN32)
    hero_stack_measure(&hero_signal_stack.lo, &hero_signal_stack.hi);
#endif
}
static HeroOwn *hero_own_claimed(void) { return NULL; }
static void hero_own_away(HeroOwn *own) { (void)own; }
static void hero_thread_over(bool by_c) {
    (void)by_c;
    hero_lend_thread_leave();
    hero_eq_thread_leave();
    hero_stack_guard_leave();
#if !defined(_WIN32)
    hero_signal_thread_slot(&hero_signal_stack);
#endif
}

#endif
