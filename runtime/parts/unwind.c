/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/unwind.c — the values a C jump abandons, collected by an unwind of
 * the frames it leaves and released when the C call holding the jump's target
 * returns into Heroes code (panel 258's R2, ratified by the author's reading
 * on 2026-11-27; design.md §1.11, §1.12). Needs `parts/callback.c`.
 *
 * THE FACT. A C library may `longjmp` over the frames of a Heroes callback
 * (libpng's `png_error`, Lua's `luaL_error`, a binding's own save point around
 * a decode): the jump runs no code, so what those frames owned stays owned by
 * nobody, a leak the exit audit forgives (`parts/callback.c`). The sitting
 * measured, with real libpng, that a release AT the jump frees what C still
 * reads at its catch (a message the callback lent `png_error`, read after the
 * landing: an empty message at exit 0, a heap use after free under ASan), and
 * that the one moment the FFI's contract says C has handed every lend back is
 * the return of the extern call holding the catch. So the values are
 * COLLECTED at the jump and RELEASED at that return.
 *
 * THE COLLECTOR. Where a program hands a function to a C library's own group
 * (`compiler/emit/callback_guard.hero`, the scope), every counted slot of a
 * function C may call back, and of every function it reaches, carries a
 * cleanup (`hero_unwind_str` and its siblings in `heroes_runtime.h`, or a
 * type's own `_unwound`), and its unit is built `-fexceptions`, so the
 * platform's unwinder runs them when it unwinds the frame. The jump's hook,
 * on Darwin's and on every POSIX system's route (`parts/rebind_jump.c`,
 * `parts/sigjump_save.c`), calls `hero_unwind_jump` before the C library's
 * own jump: it walks the frames above it once, and where one of them stands
 * at exactly the stack pointer the jump will install, the jump's target is a
 * frame of this chain and the frames below it are abandoned; it then runs
 * `_Unwind_ForcedUnwind`, whose stop makes the real jump at that frame. Each
 * cleanup the unwind runs copies its slot's value onto this thread's group,
 * owning it; on every other path a cleanup reads one word and returns.
 *
 * WHERE IT DOES NOTHING, AND THE PROGRAM IS AS IT WAS (the leak, forgiven):
 * a jump made inside a signal handler (no unwind is async-signal-safe), or
 * while the thread blocks any signal, or from a frame stopped anywhere but
 * just after a call; a jump made off the thread's own stack or over frame
 * records that do not rise on it as one chain (`hero_unwind_chained`); a
 * jump whose target no frame of the chain stands at exactly (route A's
 * record, which names a frame near the save and not the stack pointer; a
 * frame that moved its stack pointer after the save; a switch of stacks made
 * by a jump, OpenSSL's fibres' `_longjmp` among them, whose target lies on
 * another chain, so a coroutine's suspended frames are never taken for
 * abandoned ones); a frame built without unwind information (the walk stops
 * at it and the jump is made there); a jump this runtime never sees (an
 * inline `__builtin_longjmp`, assembly), a C++ exception and glibc's
 * `pthread_exit`, which run the cleanups while `hero_unwind_running` reads 0,
 * so they collect nothing; and Windows, which has no hook (UCRT's `longjmp`).
 *
 * THE RELEASE. The walk keeps, for the group, the frame pointer of the frame
 * the jump lands in and of up to `HERO_UNWIND_ABOVE` frames above it. Every
 * call of a C library's group in such a program is followed by
 * `hero_unwind_returned(__builtin_frame_address(0))`: a Heroes frame among
 * those is past the call holding the catch, every frame below it having
 * returned, so the group is released there, never before. A frame is told by
 * its own pointer, never by an order of addresses, which a switch of stacks
 * can falsify (panel 259), and by the number the nearest thunk at or above it
 * held at the jump, which every thunk's activation draws for itself: a C
 * library that copies coroutines' stacks in and out of one region stands two
 * activations at one address in turn, and the pointer alone took the one's
 * return for the other's (`hero_unwind_same`, step 214d). A group whose catch is abandoned in turn by a later
 * unwind, its landing frame being one that unwind leaves, by the same
 * equality, joins that unwind's group; and whatever still waits when the
 * program ends is released before the exit audit reads the balance
 * (`hero_unwind_release_all`, `parts/alloc.c`), since no C call is in
 * progress then.
 *
 * WHAT IT DOES NOT RELEASE, by panel 259's sentence in spec § 13: a value of
 * more than 4,096 bytes as the emitter counts them, or holding a `partial`
 * record, lives in the room off the frame (`parts/frame.c`), and a local lent
 * whole lives in a region (`parts/lend.c`); both stay held until the program
 * ends, counted against the bound, and the room's abort still says how many
 * callbacks have not returned, an unwound one among them (it did not
 * return). A function holding one of them, or a reference across a call
 * (`compiler/ir/held.hero`), carries `hero_unwind_residue`, and an unwind over
 * it keeps the exit audit forgiving, as it was; and so does a frame with
 * cleanups none of which ran, which the stop finds by the frame's language
 * table and its mark (`hero_unwind_stop`): clang compiles a call to a function
 * C's header declares `nothrow` (glibc's `longjmp`, which a header's inline
 * helper calls) as one that cannot unwind, with no landing pad, and the
 * unwinder passes that frame by. Nor does it end a handle or a
 * lease: the gates keep the aborts spec § 13 promises, saying the callbacks
 * C jumped over. */

#if !defined(_WIN32)
#include <pthread.h>
#include <signal.h>
#include <unwind.h>
#endif

/* `parts/cbstack.c`, later in this unit: whether a frame record is one of
 * the crossings of route (b'')'s stacks the jump to `target` kept. */
static bool hero_cb_crosses(uintptr_t target, uintptr_t fp, uintptr_t next, uintptr_t *lo, uintptr_t *hi);
/* And the frame record of the switch a jump's hook made onto this thread's
 * decision stack while its work runs there, with that stack's range; 0 where
 * none (`hero_cb_hook_run`, defect d-lane-r29measure-3). Declared under the
 * condition of its one caller, `hero_unwind_jump`'s walk below, since on
 * Windows no hook is built and clang's `-Wunused-function` reads this
 * declaration alone (push 5's CI, Windows, `warnings`). */
#if !defined(_WIN32) && (defined(__aarch64__) || defined(__x86_64__))
static uintptr_t hero_cb_hook_rec(uintptr_t *lo, uintptr_t *hi);
#endif
/* And whether the frame whose frame pointer is `fp` is an open door's switch
 * the jump to `target` kept: its own stack pointer at its call stands on C's
 * stack, where its C call begins, and no jump lands there. */
static bool hero_cb_door_frame(uintptr_t target, uintptr_t fp);
/* And whether the function that begins at `code` is one of the two that carry
 * an unwind between C's stack and a callback's: the door's switch, or the
 * stub (defect 3520). */
#if !defined(_WIN32)
static bool hero_cb_carries(uintptr_t code);
#endif

/* `parts/alloc.c`, later in this unit: the one `malloc` neither counter
 * weighs, so the list's own memory is no block of the program's. */
static void *hero_malloc_raw(size_t size);
static void hero_free_raw(void *p);

/* The jumps a hook hands `hero_unwind_jump`, which the stop makes. */
#define HERO_UNWIND_LONGJMP 0
#define HERO_UNWIND__LONGJMP 1
#define HERO_UNWIND_SIGLONGJMP 2
#define HERO_UNWIND_LONGJMP_CHK 3

/* Threads now inside an unwind this runtime began, read by every cleanup. */
static _Atomic int64_t hero_unwind_running = 0;

/* Groups waiting for the call holding their catch to return, read after every
 * call of a C library's group, under no lock. */
static _Atomic int64_t hero_unwind_waiting = 0;

/* Whether a thunk of a program that unwinds was entered: set by its mark's
 * initialiser, which `compiler/emit/unwind_scope.hero` writes in such a
 * program alone, so no other program ever walks a stack here. */
static _Atomic int64_t hero_unwind_scoped = 0;

/* How many frames at and above the catch a group knows by their pointer. A
 * Heroes frame making the call that holds the catch stands further up only
 * behind as many C frames, and its group then waits for the program's end. */
#define HERO_UNWIND_ABOVE 64

/* How many abandoned frames a walk remembers by their stack pointer, to find
 * the groups whose catch they were. */
#define HERO_UNWIND_LEFT 256

/* One value a cleanup kept: its slot's bytes and the release that owns them. */
typedef struct HeroUnwoundValue {
    struct HeroUnwoundValue *next;
    void (*release)(void *);
    size_t size;
} HeroUnwoundValue;

#define HERO_UNWOUND_HEAD ((sizeof(HeroUnwoundValue) + 15) & ~(size_t)15)

/* A frame's activation, where no number tells it (`HeroUnwoundGroup`). */
#define HERO_UNWIND_BY_ADDRESS ((uintptr_t)0)
#define HERO_UNWIND_UNTOLD ((uintptr_t)1)

/* The values one unwind kept, and the frames whose return releases them.
 * Each frame is told by its pointer AND by the number the nearest thunk at or
 * above it held at the jump, read again where the frame returns (`slots`, `tokens`):
 * a C library that copies coroutines' stacks in and out of one region runs
 * two coroutines' frames at the same addresses in turn, and a frame pointer
 * alone took the one's return for the other's (below, `hero_unwind_same`).
 * A frame with no thunk above it, on a chain that ends whole, is on a stack
 * Heroes code started, where no other activation shares its address while it
 * stands, and is told by its pointer (`HERO_UNWIND_BY_ADDRESS`); one whose
 * chain the walk could not read to its end has no answer and is never taken
 * for returned (`HERO_UNWIND_UNTOLD`): its group waits for the program's end,
 * as every value did before R2. */
typedef struct HeroUnwoundGroup {
    struct HeroUnwoundGroup *next;
    HeroUnwoundValue *values;
    uintptr_t landing;
    int frames_n;
    uintptr_t frames[HERO_UNWIND_ABOVE];
    uintptr_t slots[HERO_UNWIND_ABOVE];
    uint64_t tokens[HERO_UNWIND_ABOVE];
} HeroUnwoundGroup;

#if defined(_WIN32)
typedef SRWLOCK hero_unwind_mutex;
/* No mask is held around the lock on Windows, so the taker keeps nothing. */
typedef struct {
    int none;
} HeroUnwindSaved;
static hero_unwind_mutex hero_unwind_lock = SRWLOCK_INIT;
static void hero_unwind_take(HeroUnwindSaved *was) {
    (void)was;
    AcquireSRWLockExclusive(&hero_unwind_lock);
}
static void hero_unwind_drop(const HeroUnwindSaved *was) {
    (void)was;
    ReleaseSRWLockExclusive(&hero_unwind_lock);
}
#else
/* THE LOCK IS HELD WITH THE THREAD'S SIGNALS HELD (defect d-lane-sigjudge-2).
 * A handler a program's C installs past this runtime and leaving by a jump
 * this runtime never sees may leave a callback at any instruction
 * (`run/fixedbugs-a-raw-installed-watchdog-jumping-out-of-callbacks-...`),
 * and one that left a frame holding this lock left it held for good: in Linux
 * arm64 under `--sanitize -O0` the next callback to place its code waited for
 * it with nothing said, 5 runs of 56 (lane sigjudge's lock probe: the one take
 * the run made, by the first callback's `hero_unwind_place`, never dropped).
 * So every signal but a fault's is held from before the lock is taken to
 * after it is given back, as `parts/cbstack.c` holds its own windows (on
 * Darwin a window of deferral for the handlers the runtime's trampoline
 * enters, the mask for the rest).
 * THE MASK THE THREAD HAD IS KEPT IN THE TAKER'S OWN FRAME (`was`, handed to
 * the take and to the drop), never in an object beside the lock (defect
 * d-lane-closeprep-1): it is the taking thread's, from its take to its drop
 * in one function, and an object of the file's kept it between calls for
 * every thread, right only so long as each holder read it back before giving
 * the lock to the next. */
static pthread_mutex_t hero_unwind_lock = PTHREAD_MUTEX_INITIALIZER;
typedef sigset_t HeroUnwindSaved;
#if defined(HERO_CB_SWITCHED)
/* `parts/cbstack.c`, later in this unit. */
static void hero_cb_hold_all(sigset_t *was);
static void hero_cb_let_all(const sigset_t *was);
#define HERO_UNWIND_HOLD(was) hero_cb_hold_all(was)
#define HERO_UNWIND_LET(was) hero_cb_let_all(was)
#else
static void hero_unwind_hold(sigset_t *was) {
    sigset_t every;
    sigfillset(&every);
    sigdelset(&every, SIGSEGV);
    sigdelset(&every, SIGBUS);
    sigdelset(&every, SIGILL);
    sigdelset(&every, SIGFPE);
    sigdelset(&every, SIGTRAP);
    pthread_sigmask(SIG_SETMASK, &every, was);
}
#define HERO_UNWIND_HOLD(was) hero_unwind_hold(was)
#define HERO_UNWIND_LET(was) pthread_sigmask(SIG_SETMASK, (was), NULL)
#endif
static void hero_unwind_take(HeroUnwindSaved *was) {
    HERO_UNWIND_HOLD(was);
    pthread_mutex_lock(&hero_unwind_lock);
}
static void hero_unwind_drop(const HeroUnwindSaved *was) {
    pthread_mutex_unlock(&hero_unwind_lock);
    HERO_UNWIND_LET(was);
}
#endif

/* Every group waiting, the newest first, under the lock. */
static HeroUnwoundGroup *hero_unwind_groups = NULL;

/* This thread's unwind, while one runs: what the stop jumps to, and the group
 * the cleanups fill. Never on the stack the unwind discards, and so neither is
 * the exception object, which the unwinder reads at every frame. */
typedef struct {
    int on;
    int kind;
    void *env;
    int value;
    uintptr_t target;
    /* How many frames the walk met below the target, and how many the stop
     * has been asked about, each counted once: the stop knows the target's
     * frame by its stack pointer and by its place in the walk, never by an
     * order of addresses (`hero_unwind_stop`). And the one it was asked about
     * last, by its stack pointer, or its frame register where it is one of
     * this runtime's two, and its function. */
    int below;
    int seen;
    uintptr_t frame_at;
    uintptr_t frame_code;
    HeroUnwoundGroup *group;
    /* The frame the unwind last walked: whether it has cleanups (a language
     * table), whether one of its marks ran, and whether a frame with cleanups
     * was left with none run (`hero_unwind_stop`). */
    bool frame_tabled;
    bool frame_reached;
    bool missed;
#if !defined(_WIN32)
    struct _Unwind_Exception exception;
#endif
} HeroUnwindThread;

static HERO_THREAD_LOCAL(HeroUnwindThread, hero_unwind_this);

/* A value's bytes, past its header. */
static void *hero_unwind_bytes(HeroUnwoundValue *v) { return (char *)v + HERO_UNWOUND_HEAD; }

/* The group's values, each released by its own release and given back. */
static void hero_unwind_release_group(HeroUnwoundGroup *g) {
    HeroUnwoundValue *v = g->values;
    while (v != NULL) {
        HeroUnwoundValue *next = v->next;
        v->release(hero_unwind_bytes(v));
        hero_free_raw(v);
        v = next;
    }
    hero_free_raw(g);
}

void hero_unwind_kept(void *slot, size_t size, void (*release)(void *)) {
    HeroUnwindThread *me = &hero_unwind_this;
    if (!me->on || slot == NULL || release == NULL) return;
    HeroUnwoundValue *v = (HeroUnwoundValue *)hero_malloc_raw(HERO_UNWOUND_HEAD + size);
    v->release = release;
    v->size = size;
    memcpy(hero_unwind_bytes(v), slot, size);
    v->next = me->group->values;
    me->group->values = v;
}

static void hero_unwind_release_str(void *slot) { hero_str_release_at((const HeroStr *)slot); }
static void hero_unwind_release_array(void *slot) { hero_array_release_at((HeroArrayHeader *const *)slot); }
static void hero_unwind_release_map(void *slot) { hero_map_release_at((HeroMapHeader *const *)slot); }
static void hero_unwind_release_failure(void *slot) { hero_failure_release((HeroFailure *)slot); }
static void hero_unwind_release_mail(void *slot) { hero_mail_release_at((HeroMail **)slot); }

void hero_unwind_kept_str(void *slot) { hero_unwind_kept(slot, sizeof(HeroStr), hero_unwind_release_str); }
void hero_unwind_kept_array(void *slot) {
    hero_unwind_kept(slot, sizeof(HeroArrayHeader *), hero_unwind_release_array);
}
void hero_unwind_kept_map(void *slot) { hero_unwind_kept(slot, sizeof(HeroMapHeader *), hero_unwind_release_map); }
void hero_unwind_kept_failure(void *slot) {
    hero_unwind_kept(slot, sizeof(HeroFailure), hero_unwind_release_failure);
}
void hero_unwind_kept_mail(void *slot) { hero_unwind_kept(slot, sizeof(HeroMail *), hero_unwind_release_mail); }

/* A thunk the unwind leaves: its callback no longer stands unfinished, its
 * values being collected, and it is counted among those that never returned
 * (`parts/callback.c`). */
void hero_unwind_unwound(void) {
    if (!hero_unwind_this.on) return;
    hero_unwind_this.frame_reached = true;
    hero_callback_left();
    atomic_fetch_add_explicit(&hero_callbacks_unwound, 1, memory_order_relaxed);
}

/* A frame the unwind leaves whose cleanups ran: every one in scope at its
 * call runs in the one landing pad, so its mark among them says all did. */
void hero_unwind_framed(void) {
    if (!hero_unwind_this.on) return;
    hero_unwind_this.frame_reached = true;
}

#if !defined(_WIN32)
/* Whether the unwind that landed in a door's switch or in the stub is this
 * runtime's own (defect 3520): the jump's hook closed the doors and gave the
 * stacks back before it began, so the landing has nothing to do. */
static bool hero_unwind_over_ours(void) { return hero_unwind_this.on != 0; }
#endif

/* A frame the unwind leaves holding what it does not release. */
void hero_unwind_held(void) {
    if (!hero_unwind_this.on) return;
    hero_unwind_this.frame_reached = true;
    atomic_fetch_add_explicit(&hero_callbacks_residue, 1, memory_order_relaxed);
}

/* THE CLEANUPS (`heroes_runtime.h`): each counted slot's, the thunk's mark's,
 * a collected frame's and a frame holding what the unwind leaves. On every
 * path but an unwind this runtime began each reads one word and returns. */
void hero_unwind_slot(void *hero_v, size_t hero_size, void (*hero_release)(void *)) {
    if (__builtin_expect(atomic_load_explicit(&hero_unwind_running, memory_order_relaxed) != 0, 0)) {
        hero_unwind_kept(hero_v, hero_size, hero_release);
    }
}
void hero_unwind_str(void *hero_v) {
    if (__builtin_expect(atomic_load_explicit(&hero_unwind_running, memory_order_relaxed) != 0, 0)) hero_unwind_kept_str(hero_v);
}
void hero_unwind_array(void *hero_v) {
    if (__builtin_expect(atomic_load_explicit(&hero_unwind_running, memory_order_relaxed) != 0, 0)) hero_unwind_kept_array(hero_v);
}
void hero_unwind_map(void *hero_v) {
    if (__builtin_expect(atomic_load_explicit(&hero_unwind_running, memory_order_relaxed) != 0, 0)) hero_unwind_kept_map(hero_v);
}
void hero_unwind_failure(void *hero_v) {
    if (__builtin_expect(atomic_load_explicit(&hero_unwind_running, memory_order_relaxed) != 0, 0)) {
        hero_unwind_kept_failure(hero_v);
    }
}
void hero_unwind_mail(void *hero_v) {
    if (__builtin_expect(atomic_load_explicit(&hero_unwind_running, memory_order_relaxed) != 0, 0)) hero_unwind_kept_mail(hero_v);
}
void hero_unwind_thunk(void *hero_v) {
    (void)hero_v;
    if (__builtin_expect(atomic_load_explicit(&hero_unwind_running, memory_order_relaxed) != 0, 0)) hero_unwind_unwound();
}
void hero_unwind_frame(void *hero_v) {
    (void)hero_v;
    if (__builtin_expect(atomic_load_explicit(&hero_unwind_running, memory_order_relaxed) != 0, 0)) hero_unwind_framed();
}
void hero_unwind_residue(void *hero_v) {
    (void)hero_v;
    if (__builtin_expect(atomic_load_explicit(&hero_unwind_running, memory_order_relaxed) != 0, 0)) hero_unwind_held();
}

/* THE THUNKS' PLACES: for each thunk's code, where its mark lies from its
 * frame pointer, the same in every activation of that code, so a walk that
 * meets a frame of a thunk's code (`_Unwind_GetRegionStart`) reads the number
 * its activation holds. Appended under the lock, read without it: an entry is
 * written before the count that publishes it. Past the table's end no thunk
 * is told, and `hero_unwind_places_full` makes every frame the walk cannot
 * place untold rather than told by its address. */
#define HERO_UNWIND_PLACES 1024
typedef struct {
    uintptr_t code;
    intptr_t at;
} HeroUnwindPlace;
static HeroUnwindPlace hero_unwind_places[HERO_UNWIND_PLACES];
static _Atomic int64_t hero_unwind_places_n = 0;
static _Atomic int64_t hero_unwind_places_full = 0;

/* This thread's side of a thunk's entry, one thread-local object so the
 * entry asks the thread's storage once (on Darwin each object read so is a
 * call): the code it placed last, and the block of numbers it draws from. */
typedef struct {
    uintptr_t placed;
    uint64_t next;
    uint64_t end;
} HeroUnwindEntering;
static HERO_THREAD_LOCAL(HeroUnwindEntering, hero_unwind_entering);

/* The place of the thunk whose code starts at `code`, or -1. */
static int64_t hero_unwind_place_of(uintptr_t code) {
    int64_t n = atomic_load_explicit(&hero_unwind_places_n, memory_order_acquire);
    for (int64_t i = 0; i < n; i += 1) {
        if (hero_unwind_places[i].code == code) return i;
    }
    return -1;
}

static void hero_unwind_place(HeroUnwindEntering *mine, uintptr_t code, intptr_t at) {
    mine->placed = code;
    if (hero_unwind_place_of(code) >= 0) return;
    HeroUnwindSaved was;
    hero_unwind_take(&was);
    int64_t n = atomic_load_explicit(&hero_unwind_places_n, memory_order_relaxed);
    if (hero_unwind_place_of(code) < 0) {
        if (n < HERO_UNWIND_PLACES) {
            hero_unwind_places[n].code = code;
            hero_unwind_places[n].at = at;
            atomic_store_explicit(&hero_unwind_places_n, n + 1, memory_order_release);
        } else {
            atomic_store_explicit(&hero_unwind_places_full, 1, memory_order_release);
        }
    }
    hero_unwind_drop(&was);
}

/* The activations' numbers: never 0, never given twice in a run, each thread
 * taking them a block at a time. */
static _Atomic uint64_t hero_unwind_numbers = 0;

/* A thunk of a program that unwinds was entered: its mark's initialiser. It
 * opens the program to the hook, places the thunk's mark once per thread and
 * code, and gives this activation its number, which the mark holds. */
uint64_t hero_unwind_handed(void *slot, void *frame, void (*self)(void)) {
    if (atomic_load_explicit(&hero_unwind_scoped, memory_order_relaxed) == 0) {
        atomic_store_explicit(&hero_unwind_scoped, 1, memory_order_relaxed);
    }
    HeroUnwindEntering *mine = &hero_unwind_entering;
    uintptr_t code = (uintptr_t)self;
    if (__builtin_expect(mine->placed != code, 0)) {
        hero_unwind_place(mine, code, (intptr_t)((uintptr_t)slot - (uintptr_t)frame));
    }
    if (__builtin_expect(mine->next == mine->end, 0)) {
        uint64_t block = (uint64_t)1 << 20;
        mine->next = atomic_fetch_add_explicit(&hero_unwind_numbers, block, memory_order_relaxed) + 1;
        mine->end = mine->next + block;
    }
    uint64_t number = mine->next;
    mine->next = number + 1;
    return number;
}

/* Whether the activation the group's `i`th frame was is the one standing at
 * its address now: the nearest thunk at or above it still holds the number it held
 * at the jump, read by the kernel, since the address may now be another
 * stack's or none (`parts/rebind_jump.c`, `parts/sigjump_save.c`). */
static bool hero_unwind_same(const HeroUnwoundGroup *g, int i);

/* Whether `frame` is one of the group's, the same activation. */
static bool hero_unwind_names(const HeroUnwoundGroup *g, uintptr_t frame) {
    for (int i = 0; i < g->frames_n; i += 1) {
        if (g->frames[i] == frame && hero_unwind_same(g, i)) return true;
    }
    return false;
}

/* The slow half of `hero_unwind_returned`: every group a frame of which made
 * the call that just returned, taken off the list under the lock and released
 * outside it, since a release takes the allocator's. */
__attribute__((noinline)) static void hero_unwind_settle(uintptr_t frame) {
    HeroUnwoundGroup *done = NULL;
    HeroUnwindSaved was;
    hero_unwind_take(&was);
    HeroUnwoundGroup **at = &hero_unwind_groups;
    while (*at != NULL) {
        HeroUnwoundGroup *g = *at;
        if (hero_unwind_names(g, frame)) {
            *at = g->next;
            g->next = done;
            done = g;
            atomic_fetch_sub_explicit(&hero_unwind_waiting, 1, memory_order_release);
        } else {
            at = &g->next;
        }
    }
    hero_unwind_drop(&was);
    while (done != NULL) {
        HeroUnwoundGroup *next = done->next;
        hero_unwind_release_group(done);
        done = next;
    }
}

void hero_unwind_returned(void *frame) {
    if (atomic_load_explicit(&hero_unwind_waiting, memory_order_acquire) == 0) return;
    hero_unwind_settle((uintptr_t)frame);
}

/* What still waits at the end of the program: no C call is in progress, so
 * every catch has returned or never will. */
static void hero_unwind_release_all(void) {
    if (atomic_load_explicit(&hero_unwind_waiting, memory_order_acquire) == 0) return;
    HeroUnwindSaved was;
    hero_unwind_take(&was);
    HeroUnwoundGroup *all = hero_unwind_groups;
    hero_unwind_groups = NULL;
    atomic_store_explicit(&hero_unwind_waiting, 0, memory_order_release);
    hero_unwind_drop(&was);
    while (all != NULL) {
        HeroUnwoundGroup *next = all->next;
        hero_unwind_release_group(all);
        all = next;
    }
}

#if !defined(_WIN32) && (defined(__aarch64__) || defined(__x86_64__))

/* The frame pointer's register in the unwinder's numbering: x29, rbp. */
#if defined(__aarch64__)
#define HERO_UNWIND_FP 29
#else
#define HERO_UNWIND_FP 6
#endif

/* "HEROUNW\0": the exception class of an unwind this runtime began. */
#define HERO_UNWIND_CLASS ((uint64_t)0x4845524f554e5700ull)

/* `parts/rebind_jump.c` or `parts/sigjump_save.c`, later in this unit: the
 * C library's own jump of `kind`, after what the platform's route does before
 * any jump leaves frames (AddressSanitizer's shadow); and that clearing alone,
 * from the caller's frame to the stack's top, where the stack is one the
 * route can clear. */
__attribute__((no_sanitize("address"))) static _Noreturn void hero_unwind_go(int kind, void *env, int value);
static void hero_unwind_clear(void);

/* And `size` bytes at `at` copied by the kernel, never loaded, so an address
 * no page backs is an answer and never a fault; false where it refuses. */
static bool hero_unwind_peek(uintptr_t at, void *into, size_t size);

/* WHETHER THE INSTRUCTION BEFORE `ip` IS A CALL, read by the kernel: a frame
 * the walk meets at any other address was stopped by a signal in the middle
 * of its code, not at a call into C, and its slots may hold a value half
 * stored (an old one being replaced, a temporary owning it). A forced unwind
 * there would hand a cleanup a slot mid-store, and that is how this hook's
 * first landing on main corrupted a watchdog's program whose handler a raw
 * system call installed, unseen by the routes (`wdr`, panel 262's critic: a
 * release after the last reference, and SIGSEGV, 11 runs of 34). An answer
 * this cannot give is no. */
static bool hero_unwind_after_call(uintptr_t ip) {
#if defined(__aarch64__)
    uint32_t w = 0;
    if (ip < 4 || !hero_unwind_peek(ip - 4, &w, sizeof w)) return false;
    if ((w & 0xFC000000u) == 0x94000000u) return true;               /* bl */
    if ((w & 0xFFFFFC1Fu) == 0xD63F0000u) return true;               /* blr */
    return (w & 0xFEFFF800u) == 0xD63F0800u;                          /* blraa, blrab, blraaz, blrabz */
#else
    unsigned char b[8];
    if (ip < 8 || !hero_unwind_peek(ip - 8, b, sizeof b)) return false;
    /* b[7] is the byte before ip. */
    if (b[3] == 0xE8) return true;                                    /* call rel32 */
    unsigned char m2 = b[7], m3 = b[6], m6 = b[3], m7 = b[2];
    if (b[6] == 0xFF && (m2 & 0xF8) == 0xD0) return true;             /* call reg */
    if (b[5] == 0xFF && (m3 & 0x38) == 0x10 && (m3 & 0xC0) == 0x40 && (m3 & 7) != 4) return true; /* [reg+d8] */
    if (b[4] == 0xFF && (b[5] & 0x38) == 0x10 && (b[5] & 0xC0) == 0x40 && (b[5] & 7) == 4) return true; /* [sib+d8] */
    if (b[2] == 0xFF && (m6 & 0x38) == 0x10 && ((m6 & 0xC7) == 0x05 || ((m6 & 0xC0) == 0x80 && (m6 & 7) != 4))) {
        return true;                                                  /* [rip+d32], [reg+d32] */
    }
    if (b[1] == 0xFF && (m7 & 0x38) == 0x10 && (m7 & 0xC0) == 0x80 && (m7 & 7) == 4) return true; /* [sib+d32] */
    if (b[5] == 0xFF && (b[6] & 0x38) == 0x10 && (b[6] & 0xC0) == 0 && (b[6] & 7) != 4 && (b[6] & 7) != 5) {
        return b[4] >= 0x40 && b[4] <= 0x4F;                          /* rex, [reg] */
    }
    return false;
#endif
}

/* One walk of the frames above the hook, before anything is unwound. The
 * unwinder reads a frame's own stack pointer at its call as `_Unwind_GetCFA`
 * on Darwin's and on GNU's unwinder alike (glibc's cancellation compares the
 * same number with a `jmp_buf`'s); the frame the jump lands in stands at the
 * target exactly, and every frame below it stands lower. */
/* How many stacks one chain may stand on: the thread's own and a runtime
 * stack per crossing, two crossings a door (`parts/cbstack.c`), and the
 * decision stack a jump's hook works on (`hero_cb_hook_run`). */
#define HERO_UNWIND_STRETCHES 131

typedef struct {
    uintptr_t target;
    uintptr_t lo;
    uintptr_t hi;
    /* The first frame pointer whose record the chain's check did not find
     * sound, or its last: the walk never steps from a frame standing there
     * (`hero_unwind_chained`). */
    uintptr_t limit;
    /* THE STRETCHES OF RECORDS THE CHECK READ, one per stack it stood on, in
     * the chain's order: `[lo, hi)` the stack, `from` to `to` the records read
     * there. A frame the walk meets is one the check read only where its
     * frame pointer lies in a stretch; and two frames are compared by address
     * only on one stack (panel 263's route (b''): the chain crosses onto a
     * runtime stack at a door's record and back at an entry's, told by their
     * identity, `parts/cbstack.c`'s `hero_cb_crosses`). */
    int stretches_n;
    uintptr_t stretch_lo[HERO_UNWIND_STRETCHES];
    uintptr_t stretch_hi[HERO_UNWIND_STRETCHES];
    uintptr_t stretch_from[HERO_UNWIND_STRETCHES];
    uintptr_t stretch_to[HERO_UNWIND_STRETCHES];
    /* Whether the record at the limit ends the chain (its saved frame
     * pointer 0), and whether the walk ended there, every frame above the
     * target met. */
    bool whole;
    bool ended;
    bool found;
    bool passed;
    bool stopped;
    /* Whether a frame of C's below the target has a language table, and how
     * many frames were met below the first (`hero_unwind_is_cs`). */
    bool barred;
    int bar_at;
    int left_n;
    uintptr_t left[HERO_UNWIND_LEFT];
    /* The frames at and above the target met, the first `HERO_UNWIND_ABOVE`
     * kept; and the thunks among them, by their place in that count, each
     * with its mark's address and the number it held (`HERO_UNWIND_UNTOLD`
     * where the kernel would not read it). */
    int above_n;
    int frames_n;
    uintptr_t frames[HERO_UNWIND_ABOVE];
    int thunks_n;
    int thunk_at[HERO_UNWIND_ABOVE + 1];
    uintptr_t thunk_slot[HERO_UNWIND_ABOVE + 1];
    uint64_t thunk_number[HERO_UNWIND_ABOVE + 1];
} HeroUnwindWalk;

/* Whether `at` lies on a stack the chain's check stood on. */
static bool hero_unwind_on_stretch_stack(const HeroUnwindWalk *walk, uintptr_t at) {
    for (int i = 0; i < walk->stretches_n; i += 1) {
        if (at >= walk->stretch_lo[i] && at < walk->stretch_hi[i]) return true;
    }
    return false;
}

/* Whether the frame record at `fp` is one the chain's check read. */
static bool hero_unwind_read(const HeroUnwindWalk *walk, uintptr_t fp) {
    for (int i = 0; i < walk->stretches_n; i += 1) {
        if (fp >= walk->stretch_lo[i] && fp < walk->stretch_hi[i] && fp >= walk->stretch_from[i] &&
            fp <= walk->stretch_to[i]) {
            return true;
        }
    }
    return false;
}

/* NOTHING OF C'S RUNS IN AN UNWIND THIS RUNTIME BEGAN (defect 3530,
 * 2026-12-27). C jumped, and a jump runs nothing on its way: not a cleanup of
 * C's own (`__attribute__((cleanup))` in a library built `-fexceptions`, as
 * Fedora builds every one), not a `catch (...)`, not the end of the program at
 * a function that says `noexcept`. A forced unwind runs them all. What a
 * cleanup gave back C gave back again where it landed; one that called the
 * program back released values this unwind had moved already; a `catch (...)`
 * caught the jump, which never landed; `noexcept` ended the program, exit 134.
 * So the unwind ends before the first frame of C's that has a language table,
 * the only frames an unwinder runs anything in, whatever that table says of
 * this call, and the jump is made from there, as it always was. What the
 * program's functions beyond it held stays held, and the exit audit is told
 * (`missed`). Until this day the unwind ended short of the target by a frame
 * for each it had landed in, which hid it from a library with few calls above
 * such a frame: with 6 the last two happened then too.
 *
 * C'S FRAMES ARE THOSE ON C'S STACK, the target's; the program's, which a
 * callback runs, stand on the runtime's (panel 263's route (b'')), and of the
 * runtime's own two that carry an unwind between them neither runs anything
 * here (`hero_unwind_over_ours`). */
static bool hero_unwind_is_cs(struct _Unwind_Context *ctx, bool on_target_stack) {
    return on_target_stack && _Unwind_GetLanguageSpecificData(ctx) != 0 &&
           !hero_cb_carries((uintptr_t)_Unwind_GetRegionStart(ctx));
}

static _Unwind_Reason_Code hero_unwind_walked(struct _Unwind_Context *ctx, void *arg) {
    HeroUnwindWalk *walk = (HeroUnwindWalk *)arg;
    uintptr_t sp = (uintptr_t)_Unwind_GetCFA(ctx);
    uintptr_t fp = (uintptr_t)_Unwind_GetGR(ctx, HERO_UNWIND_FP);
    /* Below the target every frame must stand on a stack the chain's check
     * stood on, its record one the check read, and be stopped at a call: a
     * signal's frame (the unwinder's own flag) or a frame stopped anywhere
     * else says the jump came out of a handler, and nothing is unwound
     * (`hero_unwind_after_call`). The thread's own stack holds the target;
     * a runtime stack of route (b'') is crossed onto at a door's record and
     * back at an entry's, and a frame there is never compared with the target
     * by its address. */
    bool on_target_stack = sp >= walk->lo && sp < walk->hi;
    if (!walk->found) {
        int signalled = 0;
        uintptr_t ip = (uintptr_t)_Unwind_GetIPInfo(ctx, &signalled);
        if (signalled != 0 || !hero_unwind_on_stretch_stack(walk, sp) || !hero_unwind_after_call(ip)) {
            walk->stopped = true;
            return _URC_NORMAL_STOP;
        }
    } else if (!hero_unwind_on_stretch_stack(walk, sp)) {
        return _URC_NORMAL_STOP;
    }
    /* A door's switch is never the frame the jump lands in, though its own
     * stack pointer at its call is on the target's stack. Its C call began
     * where C called the callback that opened it until defect 3520, and where
     * C was handed the trampoline and called the callback from the frame that
     * saved the jump's target, that was the target (panel 263's item C, lane
     * cposix: `uwx` on the thread's own stack kept 11,000 values at every
     * build, the forced unwind stopped at the switch below every frame of the
     * callback it abandoned). It begins `HERO_CB_DOOR_APART` bytes lower
     * since, so the switch is met as any frame below the target is; one that
     * stood at the target all the same is passed over as one below it,
     * counted among them, so the stop meets the target's frame at its place
     * (`hero_unwind_stop`), and kept as no stack pointer: a group that landed
     * at the target is not one this jump abandons (`hero_unwind_adopt`). */
    bool door = on_target_stack && sp == walk->target && hero_cb_door_frame(walk->target, fp);
    if (!walk->found && door) {
        if (walk->left_n < HERO_UNWIND_LEFT) walk->left[walk->left_n] = 0;
        walk->left_n += 1;
        if (fp == walk->limit || !hero_unwind_read(walk, fp)) {
            walk->stopped = true;
            return _URC_NORMAL_STOP;
        }
        return _URC_NO_REASON;
    }
    if (!walk->found) {
        if (on_target_stack && sp == walk->target) {
            walk->found = true;
        } else if (on_target_stack && sp > walk->target) {
            walk->passed = true;
            return _URC_NORMAL_STOP;
        } else {
            if (!walk->barred && hero_unwind_is_cs(ctx, on_target_stack)) {
                walk->barred = true;
                walk->bar_at = walk->left_n;
            }
            if (walk->left_n < HERO_UNWIND_LEFT) walk->left[walk->left_n] = sp;
            walk->left_n += 1;
            if (fp == walk->limit || !hero_unwind_read(walk, fp)) {
                walk->stopped = true;
                return _URC_NORMAL_STOP;
            }
            return _URC_NO_REASON;
        }
    }
    int at = walk->above_n;
    walk->above_n += 1;
    if (at < HERO_UNWIND_ABOVE) {
        walk->frames[at] = fp;
        walk->frames_n = at + 1;
    }
    /* A thunk at or above the frame the jump lands in: the number its
     * activation holds tells it, and the frames below it, from another
     * activation's at their addresses. A thunk is a frame of its own too:
     * at -O2 clang inlines the function a thunk calls, and the catch's call
     * with it, into the thunk (this lane's case of a copied coroutine's catch,
     * released early at -O2 alone while the thunk was asked only of the frames
     * below it). The first one past the kept frames is the last the walk
     * needs. */
    int64_t place = hero_unwind_place_of((uintptr_t)_Unwind_GetRegionStart(ctx));
    if (place >= 0 && walk->thunks_n < HERO_UNWIND_ABOVE + 1) {
        uintptr_t slot = fp + (uintptr_t)hero_unwind_places[place].at;
        uint64_t number = 0;
        int k = walk->thunks_n;
        walk->thunk_at[k] = at;
        walk->thunk_slot[k] = hero_unwind_peek(slot, &number, sizeof number) ? slot : HERO_UNWIND_UNTOLD;
        walk->thunk_number[k] = number;
        walk->thunks_n = k + 1;
        if (at >= HERO_UNWIND_ABOVE) return _URC_NORMAL_STOP;
    }
    /* The unwinder steps from this frame by reading its record, which the
     * chain's check read sound only up to the limit, told by its identity. */
    if (fp == walk->limit) {
        walk->ended = true;
        return _URC_NORMAL_STOP;
    }
    if (!hero_unwind_read(walk, fp)) return _URC_NORMAL_STOP;
    return _URC_NO_REASON;
}

/* What tells each kept frame of the walk from another activation at its
 * address: the number of the nearest thunk at it or above it; with none, its address,
 * where the walk met every frame up to the chain's end and the thunks' table
 * held every thunk, and nothing otherwise. */
static void hero_unwind_told(HeroUnwoundGroup *g, const HeroUnwindWalk *walk) {
    bool whole = walk->whole && walk->ended && atomic_load_explicit(&hero_unwind_places_full, memory_order_acquire) == 0;
    for (int i = 0; i < g->frames_n; i += 1) {
        g->slots[i] = whole ? HERO_UNWIND_BY_ADDRESS : HERO_UNWIND_UNTOLD;
        g->tokens[i] = 0;
        for (int k = 0; k < walk->thunks_n; k += 1) {
            if (walk->thunk_at[k] >= i) {
                g->slots[i] = walk->thunk_slot[k];
                g->tokens[i] = walk->thunk_number[k];
                break;
            }
        }
    }
}

static bool hero_unwind_same(const HeroUnwoundGroup *g, int i) {
    uintptr_t slot = g->slots[i];
    if (slot == HERO_UNWIND_BY_ADDRESS) return true;
    if (slot == HERO_UNWIND_UNTOLD) return false;
    uint64_t now = 0;
    return hero_unwind_peek(slot, &now, sizeof now) && now == g->tokens[i];
}

/* The end of this thread's unwind: the group published, waiting for its
 * catch's call to return, unless the unwind kept nothing. */
static void hero_unwind_finish(HeroUnwindThread *me) {
    HeroUnwoundGroup *g = me->group;
    me->group = NULL;
    me->on = 0;
    atomic_fetch_sub_explicit(&hero_unwind_running, 1, memory_order_relaxed);
    if (g == NULL) return;
    if (g->values == NULL) {
        hero_free_raw(g);
        return;
    }
    HeroUnwindSaved was;
    hero_unwind_take(&was);
    g->next = hero_unwind_groups;
    hero_unwind_groups = g;
    atomic_fetch_add_explicit(&hero_unwind_waiting, 1, memory_order_release);
    hero_unwind_drop(&was);
}

/* The stop, asked before each frame's cleanups run: at the frame the jump
 * lands in, or where the unwinder finds no more frames, the C library's own
 * jump is made, and no cleanup of that frame or any above it runs. */
/* Not instrumented under AddressSanitizer, as the jumps' wrappers are not
 * (defect d-lane-sig-family-10): clang would put `__asan_handle_no_return`
 * before the jump below, which on a coroutine's stack clears nothing and warns
 * into a correct program's stderr; `hero_unwind_go` clears what the route can. */
__attribute__((no_sanitize("address"))) static _Unwind_Reason_Code hero_unwind_stop(int version, _Unwind_Action actions, _Unwind_Exception_Class kind,
                                            struct _Unwind_Exception *exception, struct _Unwind_Context *ctx,
                                            void *param) {
    (void)version;
    (void)kind;
    (void)exception;
    (void)param;
    HeroUnwindThread *me = &hero_unwind_this;
    uintptr_t cfa = (uintptr_t)_Unwind_GetCFA(ctx);
    uintptr_t code = (uintptr_t)_Unwind_GetRegionStart(ctx);
    /* A FRAME THE UNWIND LANDED IN IS ASKED ABOUT AGAIN, and is the one asked
     * about last: its cleanups run in the frame itself, whose last call sends
     * the unwind on from there, and the unwinder begins at the frame that
     * called it. The walk met it once, so it is counted once, and what its
     * marks said stands until the next frame. Counted at every asking (defect
     * 3530, 2026-12-27), every frame with cleanups was counted twice, the
     * unwind ended short of the target, and the values of the frames it had not
     * come to, the callback's own first, were held for good and forgiven at the
     * exit: 353 bytes a jump over seven calls on this Mac. Two frames of one
     * function that calls itself stand at two stack pointers. The runtime's own
     * two are told by their frame register: the door's switch sends the unwind
     * on from another stack than the one it landed on (`hero_cb_ours_from`). */
    uintptr_t at = hero_cb_carries(code) ? (uintptr_t)_Unwind_GetGR(ctx, HERO_UNWIND_FP) : cfa;
    if ((actions & _UA_END_OF_STACK) == 0 && at == me->frame_at && code == me->frame_code) return _URC_NO_REASON;
    me->frame_at = at;
    me->frame_code = code;
    /* The frame walked before this one is done: where it had cleanups and no
     * mark of it ran, its call had no landing pad (a callee C's header
     * declares `nothrow`, compiled as a call that cannot unwind) and what it
     * held stays held, so the exit audit must forgive as it did before. */
    if (me->frame_tabled && !me->frame_reached) me->missed = true;
    /* THE TARGET'S FRAME BY ITS IDENTITY: the one standing at the jump's stack
     * pointer exactly, or, should no frame stand there, the one at the walk's
     * place for it, so no cleanup of the frame the jump lands in or of any
     * above it ever runs. Never `CFA >= target`: frames on two stacks are not
     * ordered by their addresses, and where C's stack lies below a stack a
     * callback runs on, that order stopped an unwind at its first frame (panel
     * 263's compiler-engineer, `fu/fu.c`, 0 of 3 slots released). */
    me->seen += 1;
    bool there = cfa == me->target && !hero_cb_door_frame(me->target, (uintptr_t)_Unwind_GetGR(ctx, HERO_UNWIND_FP));
    if ((actions & _UA_END_OF_STACK) != 0 || there || me->seen > me->below) {
        int jump = me->kind;
        void *env = me->env;
        int value = me->value;
        if (me->missed) atomic_fetch_add_explicit(&hero_callbacks_residue, 1, memory_order_relaxed);
        hero_unwind_finish(me);
        hero_unwind_go(jump, env, value);
    }
    /* the two of this runtime's hold nothing of the program's */
    me->frame_tabled = _Unwind_GetLanguageSpecificData(ctx) != 0 && !hero_cb_carries(code);
    me->frame_reached = false;
    return _URC_NO_REASON;
}

/* The groups whose catch this unwind abandons, every frame they landed in
 * being one it leaves, moved into its own group: their values wait for this
 * catch's call instead. */
static void hero_unwind_adopt(HeroUnwoundGroup *into, const HeroUnwindWalk *walk) {
    int n = walk->left_n < HERO_UNWIND_LEFT ? walk->left_n : HERO_UNWIND_LEFT;
    HeroUnwindSaved was;
    hero_unwind_take(&was);
    HeroUnwoundGroup **at = &hero_unwind_groups;
    while (*at != NULL) {
        HeroUnwoundGroup *g = *at;
        bool left = false;
        for (int i = 0; i < n && !left; i += 1) left = walk->left[i] == g->landing;
        /* And the catch the group waits for is the one standing there now, not
         * another coroutine's at its address (`hero_unwind_same`): told by the
         * frame the jump landed in, the group's second, the first being the
         * one it abandoned at the target. */
        left = left && hero_unwind_same(g, g->frames_n > 1 ? 1 : 0);
        if (!left) {
            at = &g->next;
            continue;
        }
        *at = g->next;
        atomic_fetch_sub_explicit(&hero_unwind_waiting, 1, memory_order_release);
        HeroUnwoundValue *v = g->values;
        while (v != NULL) {
            HeroUnwoundValue *next = v->next;
            v->next = into->values;
            into->values = v;
            v = next;
        }
        hero_free_raw(g);
    }
    hero_unwind_drop(&was);
}

/* WHETHER THE THREAD BLOCKS NO SIGNAL, asked of the kernel: a handler runs with
 * the signal it handles blocked unless it asked otherwise, so a jump made with
 * any signal blocked may come out of a handler that interrupted a frame in the
 * middle of its code, and is not unwound. This is the answer the frames could
 * not give: a handler a raw system call installed on Darwin returns through a
 * trampoline of the program's own, an ordinary C function whose return
 * address the walk reads as a call's, and `wdr` still released an array twice
 * in 11 runs of 34 with every walked frame standing after a call (this lane's
 * runs of the repair, 2026-11-27). A program that blocks signals of its own
 * accord keeps the behaviour before R2, the safe side. */
static bool hero_unwind_unmasked(void) {
    sigset_t now;
    if (pthread_sigmask(SIG_SETMASK, NULL, &now) != 0) return false;
    for (int sig = 1; sig < NSIG; sig += 1) {
        if (sigismember(&now, sig) == 1) return false;
    }
    return true;
}

/* WHETHER THE FRAMES FROM `fp` TO THE TARGET ARE ONE CHAIN ON THE THREAD'S OWN
 * STACK, asked before the unwinder reads any of them: each frame record's
 * saved frame pointer above the one before it and below the stack's top, up
 * to a record at or past the target. The unwinder steps frames by reading
 * memory their records and its tables name, and a coroutine's first frame,
 * whose record a library writes as it likes, sent it to address -8 (`n2` and
 * `escape_heap`, panel 262's programs: a jump from a coroutine's stack to its
 * host, ASan's SEGV inside `libunwind::UnwindCursor::step`, 3 runs of 3):
 * a chain that leaves the stack, turns back or ends is no unwind. A frame
 * kept with no record (x86-64's `-fomit-frame-pointer`) breaks the chain the
 * same way, the safe side.
 *
 * AND HOW FAR ABOVE THE TARGET THE WALK MAY STEP: the walk goes on past the
 * target for the frames whose return releases the group, and the unwinder
 * reads each of their records too. So the records are read on, up to
 * `HERO_UNWIND_ABOVE` past the target, and the answer is the frame pointer of
 * the first whose record is not sound, or of the last read: the walk never
 * steps from a frame standing there. Until 2026-11-27 the check stopped at the
 * target, and a jump inside a coroutine whose frames a library copies in and
 * out of one region of the thread's stack walked on, past the landing, to the
 * coroutine's first frame, whose record its library writes zero: SIGSEGV at
 * address -8 inside `_Unwind_Backtrace` (`run/fixedbugs-a-c-longjmp-inside-
 * coroutines-copied-out-and-in-of-one-carved-region-keeps-their-large-values`,
 * `-O0`, 3 runs of 3, this lane). 0 where the chain below the target is not
 * one. */
/* Not instrumented under AddressSanitizer: it reads frame records of frames
 * not its own, on the thread's stack and on route (b'')'s runtime stacks, as
 * an unwinder does, and a redzone a frame left there is no word of its
 * record (this lane's run of `uwx` at `--sanitize`: a stack-buffer-overflow
 * reported on such a read). */
__attribute__((no_sanitize("address"))) static uintptr_t hero_unwind_chained(uintptr_t fp, uintptr_t target, uintptr_t lo,
                                                                            uintptr_t hi, bool *whole,
                                                                            HeroUnwindWalk *walk) {
    *whole = false;
    uintptr_t at_lo = lo, at_hi = hi;
    /* THE HOOK'S WORK ON THE DECISION STACK (defect d-lane-r29measure-3): the
     * walk begins there, on that stack's range, and crosses to the stack the
     * jump was made on at the record of the hook's switch, which the frame
     * the switch called links to, as the unwinder crosses by the switch's
     * CFI; every frame on the decision stack is one the jump abandons. */
    uintptr_t hook_lo = 0, hook_hi = 0, hook_rec = hero_cb_hook_rec(&hook_lo, &hook_hi);
    if (hook_rec != 0 && fp >= hook_lo && fp < hook_hi) {
        at_lo = hook_lo;
        at_hi = hook_hi;
    }
    walk->stretches_n = 1;
    walk->stretch_lo[0] = at_lo;
    walk->stretch_hi[0] = at_hi;
    walk->stretch_from[0] = fp;
    walk->stretch_to[0] = fp;
    bool passed = false;
    for (int steps = 0; steps < 100000; steps += 1) {
        bool readable = fp >= at_lo && fp + 2 * sizeof(uintptr_t) <= at_hi && (fp & (sizeof(uintptr_t) - 1)) == 0;
        uintptr_t next = readable ? HERO_RECORD_WORD((const uintptr_t *)fp, 0) : 0;
        walk->stretch_to[walk->stretches_n - 1] = fp;
        uintptr_t to_lo = at_lo, to_hi = at_hi;
        bool crossed = readable && hero_cb_crosses(target, fp, next, &to_lo, &to_hi);
        if (!crossed && readable && hook_rec != 0 && next == hook_rec && at_lo == hook_lo && at_hi == hook_hi &&
            next >= lo && next + 2 * sizeof(uintptr_t) <= hi) {
            crossed = true;
            to_lo = lo;
            to_hi = hi;
        }
        bool sound = readable && (crossed || (next > fp && next < at_hi));
        /* The target is reached on the stack it stands on, by order there. */
        if (target >= at_lo && target < at_hi && fp >= target) passed = true;
        if (passed) {
            if (!sound) {
                *whole = readable && next == 0;
                return fp;
            }
        } else if (!sound) {
            return 0;
        }
        if (crossed) {
            int k = walk->stretches_n;
            if (k >= HERO_UNWIND_STRETCHES) return passed ? fp : 0;
            walk->stretch_lo[k] = to_lo;
            walk->stretch_hi[k] = to_hi;
            walk->stretch_from[k] = next;
            walk->stretch_to[k] = next;
            walk->stretches_n = k + 1;
            at_lo = to_lo;
            at_hi = to_hi;
        }
        fp = next;
    }
    return 0;
}

/* WHETHER A WALK THE UNWINDER ENDED MET EVERY FRAME OF THE CHAIN BUT ITS LAST
 * (defect 2924). A frame kept with no thunk at or above it is told by its
 * address only where the walk ended at the chain's last record, the one whose
 * saved frame pointer is 0 (`hero_unwind_told`). glibc's unwinder steps onto
 * that frame, the thread's entry (`_start`, `start_thread`), and the walk
 * meets it; Darwin's ends its backtrace at the frame below, `main`'s caller
 * being dyld's `start`, whose record is the chain's last: so on this Mac no
 * walk ever ended, every frame above the target was told as nothing, no
 * return released a group, and what a C jump's unwind collected waited for
 * the program's end, 9 blocks a round of 214a's own case, 9,001 after 1,000
 * rounds where Linux arm64 read 1 (lane bpp-land's draft). So a walk the
 * unwinder ended at the end of the stack (`_URC_END_OF_STACK`), every frame
 * it met kept, whose last frame's record links to the chain's last, ended
 * there, where the frame at that last record is no thunk: its function is no
 * thunk's code where the unwinder's own tables name it, and where they do not
 * (dyld's `start`, which is why the backtrace ends below it) it is no thunk,
 * a thunk's unit being built with the tables the walk tells it by. Read by
 * the kernel, as every record past the chain's check. */
static bool hero_unwind_to_entry(const HeroUnwindWalk *walk, _Unwind_Reason_Code why) {
    if (walk->ended || !walk->whole || !walk->found || walk->stopped || why != _URC_END_OF_STACK) return false;
    if (walk->frames_n == 0 || walk->above_n != walk->frames_n) return false;
    uintptr_t record[2] = {0, 0};
    if (!hero_unwind_peek(walk->frames[walk->frames_n - 1], record, sizeof record) || record[0] != walk->limit) {
        return false;
    }
    if (record[1] == 0) return false;
    void *entry = _Unwind_FindEnclosingFunction((void *)(record[1] - 1));
    return entry == NULL || hero_unwind_place_of((uintptr_t)entry) < 0;
}

/* THE HOOK, before a jump of the setjmp family made outside every signal
 * handler, the target decoded (`target`, the stack pointer the jump will
 * install): where the program unwinds and a callback stands on this thread,
 * and a frame of the chain stands at the target exactly, the frames below it
 * are unwound and the jump is made from the stop, never returning here. In
 * every other case it returns, and the caller jumps as it always did. Called
 * on the thread's decision stack wherever the hook's work runs there
 * (`hero_cb_hook_run`, defect d-lane-r29measure-3), so the unwinder's own
 * frames, about 22 KiB on Darwin, are never made on the stack C jumped from:
 * its walk and the unwinder's both begin there and cross to C's stack at the
 * hook's switch. */
__attribute__((noinline)) static void hero_unwind_jump(void *env, int value, int kind, uintptr_t target, uintptr_t lo,
                                                     uintptr_t hi) {
    if (atomic_load_explicit(&hero_unwind_scoped, memory_order_relaxed) == 0 || env == NULL || target == 0) return;
    _Atomic int64_t *mine = hero_callback_mine;
    if (mine == NULL || atomic_load_explicit(mine, memory_order_relaxed) <= 0) return;
    HeroUnwindThread *me = &hero_unwind_this;
    if (me->on || !hero_unwind_unmasked()) return;
    bool whole = false;
    HeroUnwindWalk walk;
    memset(&walk, 0, sizeof walk);
    uintptr_t limit = hero_unwind_chained((uintptr_t)__builtin_frame_address(0), target, lo, hi, &whole, &walk);
    if (limit == 0) return;
    walk.target = target;
    walk.lo = lo;
    walk.hi = hi;
    walk.limit = limit;
    walk.whole = whole;
    _Unwind_Reason_Code why = _Unwind_Backtrace(hero_unwind_walked, &walk);
    if (hero_unwind_to_entry(&walk, why)) walk.ended = true;
    if (walk.stopped || !walk.found || walk.frames_n == 0) return;
    HeroUnwoundGroup *g = (HeroUnwoundGroup *)hero_malloc_raw(sizeof(HeroUnwoundGroup));
    memset(g, 0, sizeof *g);
    g->landing = target;
    g->frames_n = walk.frames_n;
    memcpy(g->frames, walk.frames, sizeof(uintptr_t) * (size_t)walk.frames_n);
    hero_unwind_told(g, &walk);
    hero_unwind_adopt(g, &walk);
    me->kind = kind;
    me->env = env;
    me->value = value;
    me->target = target;
    me->below = walk.barred ? walk.bar_at : walk.left_n;
    me->seen = 0;
    me->frame_at = 0;
    me->frame_code = 0;
    me->group = g;
    me->frame_tabled = false;
    me->frame_reached = false;
    me->missed = walk.barred;
    me->on = 1;
    atomic_fetch_add_explicit(&hero_unwind_running, 1, memory_order_relaxed);
    memset(&me->exception, 0, sizeof me->exception);
    me->exception.exception_class = HERO_UNWIND_CLASS;
    /* UNDER ADDRESSSANITIZER THE SHADOW OF THE FRAMES THE UNWIND LEAVES IS
     * CLEARED FIRST, as ASan's own interceptor does before a C++ `throw`: the
     * unwinder steps on the stack this hook's frames stood on, and a redzone
     * of theirs left in the shadow stopped ASan itself in libunwind's
     * `__bzero` (`CHECK failed: asan_thread.cpp:369`, this lane's first
     * Darwin `--sanitize` run of its cases, 2026-11-27). */
    hero_unwind_clear();
    (void)_Unwind_ForcedUnwind(&me->exception, hero_unwind_stop, NULL);
    /* Back here only where the unwinder refused before it left any frame:
     * the jump is the caller's, as it always was. */
    hero_unwind_finish(me);
}

#else

/* No walk here, so no group: every frame is its address. */
static bool hero_unwind_same(const HeroUnwoundGroup *g, int i) { return g->slots[i] == HERO_UNWIND_BY_ADDRESS; }

#endif

#if !defined(_WIN32) && !(defined(__aarch64__) || defined(__x86_64__))

/* A machine whose frame pointer this file does not name: no unwind, the jump
 * as it always was. */
static void hero_unwind_jump(void *env, int value, int kind, uintptr_t target, uintptr_t lo, uintptr_t hi) {
    (void)env;
    (void)value;
    (void)kind;
    (void)target;
    (void)lo;
    (void)hi;
}

#endif
