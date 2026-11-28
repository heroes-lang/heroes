/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/cbstack.c — panel 263's route (b'') (defect 2913, decision 2902; lane bpp's steps
 * 217a to 217g, then lane bpp-land's 221a on, the amendment's R13; design.md
 * §1.12, §4.19). Built to the amendment's list and put to the critic, the
 * synthesis and the author: ratification pending.
 *
 * THE DEFECT IT ANSWERS. A callback C calls on a stack C allocated with nothing
 * of no access below it (a `malloc`'d coroutine, a static array, OpenSSL's
 * ASYNC fibre) recursed past the stack's lowest byte and wrote on through
 * whatever lay below, at exit 0.
 *
 * THE ROUTE, FOUR RULES.
 *
 * 1. A callback's Heroes frames run on a stack this runtime owns, mapped
 *    between two guards of no access, so running out of it is a fault the
 *    stack guard tells (`parts/stack.c`'s handler asks `hero_cb_guard_hit`).
 *    It is sized as the room C's stack gave the callback (R11): the thread's
 *    own stack's size, a known range's (`makecontext`'s), never under 64 KiB,
 *    and 8 MiB where no range is known.
 *
 * 2. The switch is made before anything is decided on C's stack (P4). C is
 *    handed the THUNK, a function of the callback's own C type that calls the
 *    RUNNER, the program's side, through the callback's trampoline; the
 *    arguments travel in the registers C's convention gave them (P1), the
 *    stub `hero_cb_enter_s` moves to the thread's decision stack before its
 *    first store, decides there (`hero_cb_decide`) and runs the runner on the
 *    runtime stack it chose; what C's stack holds of a callback while it runs
 *    is the thunk's frame, refused past a reserve of 16 bytes above C's known
 *    range's lowest byte, told on the decision stack.
 *
 * 3. Every call the program makes into a bound C function while it runs on
 *    such a stack goes through its door (`emit/callback_door.hero`), a call by
 *    name or through a function value alike, and runs on the stack C entered
 *    the callback on, just below the thunk's frame, so C that measures or
 *    copies its own stack sees its own stack (the ffi-pragmatist's `csh.hero`,
 *    libco's shared stacks, libtask's `needstack`); a door whose C side would
 *    cross the entry's known range is refused before its switch.
 *
 * 4. A callback C calls from inside such a C call continues on the runtime
 *    stack its caller stands on, below the caller's frames, as OCaml 5's
 *    fibre does (the historian, § 6.7), where that stack has the room C's had;
 *    NESTED is told by the frame's identity and never by an order of
 *    addresses: the frame records above the thunk, climbed inside the C
 *    stack's known range, reach the record a door's switch wrote
 *    (`HeroCbDoor.rec_at`), and that door holds no other callback still
 *    standing. Two coroutines' callbacks interleaving (`csh.hero`) are not
 *    nested, and each takes a runtime stack of its own.
 *
 * WHAT THE RUNTIME'S OWN DOORS DO NOT DO. A body `hero_thread_spawn` runs is
 * entered in place on the stack the runtime made for its thread (`parts/spawn.c`
 * asks `hero_cb_in_place_next` first), so the compiler keeps its 256 MiB
 * threads. A thread this program did not start, a call the signal's delivery
 * made, and an entry made while Heroes code already runs on a runtime stack run
 * in place: the question refuses the first two, as before this route.
 *
 * WHAT IS HELD, AND ITS BOUND (R11). A runtime stack is held while a callback
 * entered on it from C stands (suspended in a coroutine, or abandoned by a jump
 * this runtime did not see), and counted, held or live, against the room
 * `parts/frame.c` bounds at 1 GiB for the whole program, at its usable size and
 * its record's page, its guards not; the room's abort names the stacks. A jump
 * of the setjmp family out of a callback gives back what it abandoned
 * (`hero_cb_jumped`) and panel 258's R2 unwinds across the stacks by the
 * records' identity (`hero_cb_crosses`, `parts/unwind.c`).
 *
 * WHAT IT DOES NOT REACH, SAID. C's own frames on C's own stack (shape D: a C
 * recursion under a callback) are C's, as any C overrun is; a callback
 * suspended on one thread and resumed on another is refused in words
 * (`hero_cb_moved`); AArch64 outside Windows alone switches: on x86-64 and on
 * Windows the thunk calls its runner itself and the callback runs where C
 * called it, as before this route (their switches unwritten, the amendment's
 * items 14 and 15). */

/* The entry the thread's Heroes code runs under, on a runtime stack; NULL
 * where Heroes code runs on the stack C gave it (the thread's own, before
 * any switch) or where C runs. The door per extern reads it
 * (`heroes_runtime.h`). */
_Thread_local void *hero_cb_current = NULL;

/* THE VALUES C IS HANDED FOR BOUND FUNCTIONS TAKEN AS VALUES
 * (`heroes_runtime.h`'s `HeroCbValues`, every target): each unit's list of its
 * adapters, added before `main` by the unit's constructor, read by every
 * crossing's table, since a value made in one unit is handed to C in another.
 * A list is never changed once added and the head is atomic, so a crossing on
 * any thread, or in a signal's handler, reads whole lists. */
static _Atomic(HeroCbValues *) hero_cb_values = NULL;

void hero_cb_values_add(HeroCbValues *v, void (**pairs)(void), int64_t count) {
    v->hero_pairs = pairs;
    v->hero_count = count;
    HeroCbValues *head = atomic_load_explicit(&hero_cb_values, memory_order_relaxed);
    do {
        v->hero_next = head;
    } while (!atomic_compare_exchange_weak_explicit(&hero_cb_values, &head, v, memory_order_release,
                                                    memory_order_relaxed));
}

void (*hero_cb_value_given(void (*f)(void)))(void) {
    for (const HeroCbValues *v = atomic_load_explicit(&hero_cb_values, memory_order_acquire); v != NULL;
         v = v->hero_next) {
        for (int64_t i = 0; i < v->hero_count; i += 1) {
            if (v->hero_pairs[2 * i] == f) return v->hero_pairs[2 * i + 1];
        }
    }
    return f;
}

#if defined(HERO_CB_SWITCHED)

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define HERO_CB_ASAN 1
void __sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size);
void __sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old);
void __asan_unpoison_memory_region(void const volatile *addr, size_t size);
/* A SWITCH OF STACKS TOLD TO THE SANITIZER WHOLE, BEFORE IT IS MADE, from the
 * stack being left: its start (the stack left, its fake frames kept in
 * `keep` or dropped where NULL, and the next one's range) and its finish (the
 * next one's fake frames, `take`, and the range left, into `left_at` and
 * `left_size`). The sanitizer reads no stack pointer at either, so both are
 * made where the switch begins and nothing of theirs stands on the stack
 * entered: told on C's stack, the door's two calls wrote 32 bytes below a
 * coroutine's stack at `--sanitize -O2` (this lane's watchpoint,
 * `__sanitizer_finish_switch_fiber` under the door's C side). */
static void hero_cb_asan_to(void **keep, const void *bottom, size_t size, void *take, const void **left_at,
                            size_t *left_size) {
    __sanitizer_start_switch_fiber(keep, bottom, size);
    __sanitizer_finish_switch_fiber(take, left_at, left_size);
}
#endif
#endif

#if defined(__APPLE__)
#define HERO_CB_SYM(x) "_" #x
#define HERO_CB_TYPE(x) ""
#define HERO_CB_SIZE(x) ""
#else
#define HERO_CB_SYM(x) #x
#define HERO_CB_TYPE(x) ".type " #x ", %function\n"
#define HERO_CB_SIZE(x) ".size " #x ", .-" #x "\n"
#endif

/* THE DOOR'S SWITCH, from a runtime stack to C's: `fn(arg)` at `top`, and
 * its result handed back as `fn` left it (x0 and x1, v0 to v3, or the memory
 * x8 names, none of which it touches), so the door calls it under the
 * result's own type. It writes nothing on C's stack either: its frame record
 * stays on the runtime's, x29 names it while `fn` runs, so C's first frame
 * links to it, and its address, stored in the first word of `arg`, is the
 * door's identity (`HeroCbDoor.rec`). The stack pointer it left it keeps in
 * x19, so its CFI is a plain one: the frame's address is x19 + 32. */
__asm__(".text\n.p2align 2\n.globl " HERO_CB_SYM(hero_cb_door_switch) "\n" HERO_CB_TYPE(hero_cb_door_switch)
        HERO_CB_SYM(hero_cb_door_switch) ":\n"
        ".cfi_startproc\n"
        "stp x29, x30, [sp, #-32]!\n.cfi_def_cfa_offset 32\n.cfi_offset w30, -24\n.cfi_offset w29, -32\n"
        "str x19, [sp, #16]\n.cfi_offset w19, -16\n"
        "mov x29, sp\n"
        "mov x19, sp\n"
        ".cfi_def_cfa w19, 32\n"
        "str x29, [x0]\n"
        "and x2, x2, #-16\n"
        "mov sp, x2\n"
        "blr x1\n"
        "mov sp, x19\n"
        ".cfi_def_cfa wsp, 32\n"
        "ldr x19, [sp, #16]\n.cfi_restore w19\n"
        "ldp x29, x30, [sp], #32\n.cfi_def_cfa_offset 0\n.cfi_restore w29\n.cfi_restore w30\n"
        "ret\n"
        ".cfi_endproc\n" HERO_CB_SIZE(hero_cb_door_switch));

/* The guard below every runtime stack: at least 64 KiB of no access, so a
 * frame of C's library compiled without probes still lands in it. */
#define HERO_CB_GUARD ((size_t)64 << 10)
/* HOW LARGE A RUNTIME STACK IS: at least the room the callback had on the
 * stack C entered it on, so no callback has less than it had before this
 * route: the thread's own stack's size where C called from it; a known
 * range's, `makecontext`'s, where C called from one, but never less than
 * `HERO_CB_SIZE_FLOOR`; and `HERO_CB_SIZE_UNSEEN` where no range is known.
 * Sized at 8 MiB everywhere, each held stack counted 8 MiB and its guard
 * against the room's gibibyte, so the 127th callback left suspended in a
 * coroutine nobody resumes was refused where the base ran 1,000 (lane bpp's
 * `held.hero`, 64 KiB coroutines). */
#define HERO_CB_SIZE_FLOOR ((size_t)64 << 10)
#define HERO_CB_SIZE_UNSEEN ((size_t)8 << 20)
/* How many open doors the nesting question compares a frame with, newest
 * first. */
#define HERO_CB_DOORS_ASKED 16
/* THE RESERVE ON C'S STACK (route (e), the panel's (b'') description: *"on
 * a known range with a reserve that holds those frames alone"*). With the
 * decision on a stack of the thread's own (P4), C's stack holds, while a
 * callback runs, the thunk's frame, which C's call wrote, and a door's C side
 * per C call the callback makes; an entry whose thunk stands less than this
 * above the lowest byte of C's known range is refused, told, 0 bytes written
 * below it (lane bpp's 1 KiB, 4 KiB under the sanitizer, held the decision's
 * own frames, 440 to 4,480 bytes below the thunk by the critic's `td`, and
 * refused correct programs the base ran: the critic's band). */
#define HERO_CB_RESERVE ((uintptr_t)16)
/* THE DOOR'S ROOM: the frame a door's C side, `hero_ccr_*` (emitted with the
 * program, at its level), takes on C's stack below the thunk's frame before
 * the C function it calls takes its own, which are C's. A door whose C side
 * would cross the lowest byte of the entry's known range is refused before its
 * switch, told on the runtime stack. Measured by the frames of the doors'
 * C sides at each build (this lane's `otool -tV`, the head of each
 * `hero_ccr_*`). */
#define HERO_CB_DOOR_ROOM_SANITIZED 64
#define HERO_CB_DOOR_ROOM_O0 48
#if defined(HERO_CB_ASAN)
#define HERO_CB_DOOR_ROOM ((uintptr_t)HERO_CB_DOOR_ROOM_SANITIZED)
#elif defined(__OPTIMIZE__)
#define HERO_CB_DOOR_ROOM ((uintptr_t)16)
#else
#define HERO_CB_DOOR_ROOM ((uintptr_t)HERO_CB_DOOR_ROOM_O0)
#endif
/* How many free stacks a thread keeps; one more is unmapped. */
#define HERO_CB_SPARES 4
/* The registry the stack guard reads, lock-free. */
#define HERO_CB_REGISTRY 8192

typedef struct HeroCbStack {
    char *map;
    size_t map_size;
    size_t counted; /* what it holds of the room: its usable bytes and its record's page (R11) */
    uintptr_t lo; /* the lowest usable byte; the guard lies below */
    uintptr_t hi;
    int registry_at;
    struct HeroCbStack *next_spare;
} HeroCbStack;

struct HeroCbDoor;

/* One callback entered from C onto a runtime stack, written at the top of
 * its frames there. */
typedef struct HeroCbEntry {
    const char *who; /* the Heroes name, for a door's refusal */
    void *ret;   /* the thunk's return address into C, for the question */
    void *frame; /* the thunk's frame record on C's stack */
    struct HeroCbDoor *under; /* the door it is nested under; NULL where it took a stack */
    HeroCbStack *stack;
    struct HeroCbThread *thread; /* the thread that entered it, carried so its end reads no thread-local for it */
    void *prev_current;
    uintptr_t c_sp; /* the lowest byte of C's stack in use: every C call it makes runs below */
    uintptr_t c_lo; /* C's stack's known range, zero where none is known */
    uintptr_t c_hi;
#if defined(HERO_CB_ASAN)
    const void *c_bottom;
    size_t c_size;
    void *fake_c;
    const void *r_bottom;
    size_t r_size;
#endif
} HeroCbEntry;

/* One C call made from a runtime stack, in its door's frame there
 * (`HeroCbDoorSpace`, `heroes_runtime.h`). */
typedef struct HeroCbDoor {
    HeroCbEntry *owner;
    HeroCbEntry *occupant; /* a callback nested under it and standing */
    struct HeroCbDoor *older;
    struct HeroCbDoor *newer;
    const uintptr_t *rec_at; /* where its switch writes the address of its frame record: its identity */
    uintptr_t c_top;         /* where its C call begins on C's stack */
    struct HeroCbThread *thread;
#if defined(HERO_CB_ASAN)
    void *fake_r;
#endif
} HeroCbDoor;
_Static_assert(sizeof(HeroCbDoor) <= sizeof(HeroCbDoorSpace), "a door's record fits the space its door gives it");

typedef struct HeroCbThread {
    HeroCbDoor *newest;
    HeroCbStack *spares;
    int spare_count;
    HeroCbStack *retired; /* free past the spares, unmapped once the thread stands on none of them */
    bool in_place;
    int64_t held; /* stacks this thread mapped and holds, spares included */
    uintptr_t decide_top; /* this thread's decision stack's top, 0 where it has none */
} HeroCbThread;

static _Thread_local HeroCbThread hero_cb_thread;

/* Every runtime stack mapped, for the guard's handler: `[lo, hi)`, zero where
 * free. Written by the thread that maps or unmaps, read inside a signal. */
static _Atomic uintptr_t hero_cb_registry_lo[HERO_CB_REGISTRY];
static _Atomic uintptr_t hero_cb_registry_hi[HERO_CB_REGISTRY];
static _Atomic int64_t hero_cb_stacks_made = 0;
static _Atomic int64_t hero_cb_stacks_mapped = 0;

static _Noreturn void hero_cb_refuse(const char *why) {
    const char *const said[] = {"panic: ", why};
    hero_signal_stop(said, sizeof said / sizeof said[0]);
}

/* THE BOUND, AND WHAT IS COUNTED (panel 263's R11, the spec-warden's w1:
 * *"a stack this runtime gave them stay held until the program ends, counted
 * ... against 1 GiB"*). A runtime stack, held by a callback suspended or
 * abandoned or live under one running, is counted against the room
 * `parts/frame.c` bounds at 1 GiB for the whole program at its usable size and
 * its record's page; its two guards are not, being address space with no
 * memory behind them: counted, 144 KiB of each 400 KiB stack of a 256 KiB
 * coroutine's, they refused the 7,282nd callback left suspended where the base
 * ran 9,000 (lane bpp's `held.hero`). The decision stacks, one per thread, are
 * the threads' own and not the room's. `hero_cb_room_bytes` is what the
 * stacks hold of the room now, which the room's abort names wherever it is
 * not 0 (`parts/frame.c`, `hero_frame_exhausted`). */
static _Atomic size_t hero_cb_room_bytes = 0;

static size_t hero_cb_room_held(void) { return atomic_load_explicit(&hero_cb_room_bytes, memory_order_relaxed); }
static int64_t hero_cb_room_stacks(void) { return atomic_load_explicit(&hero_cb_stacks_mapped, memory_order_relaxed); }

static _Noreturn void hero_cb_room_full(void) {
    int64_t left = hero_callbacks_unfinished();
    char tail[400];
    snprintf(tail, sizeof tail,
             "panic: stack exhausted: the room large values, buffers lent to C and the stacks this runtime gives "
             "callbacks C calls take is full, 1 GiB for the whole program, while %lld callback%s C called %s not "
             "returned, %lld stack%s this runtime gave callbacks holding %llu bytes of it",
             (long long)left, left == 1 ? "" : "s", left == 1 ? "has" : "have", (long long)hero_cb_room_stacks(),
             hero_cb_room_stacks() == 1 ? "" : "s", (unsigned long long)hero_cb_room_held());
    const char *const said[] = {tail};
    hero_signal_stop(said, 1);
}

static bool hero_cb_room_try(size_t bytes) {
    size_t before = atomic_fetch_add(&hero_frame_held, bytes);
    if (before > HERO_FRAME_ROOM - bytes) {
        atomic_fetch_sub(&hero_frame_held, bytes);
        return false;
    }
    return true;
}

static void hero_cb_register(HeroCbStack *s) {
    s->registry_at = -1;
    for (int i = 0; i < HERO_CB_REGISTRY; i += 1) {
        uintptr_t none = 0;
        if (atomic_compare_exchange_strong(&hero_cb_registry_lo[i], &none, s->lo)) {
            atomic_store(&hero_cb_registry_hi[i], s->hi);
            s->registry_at = i;
            return;
        }
    }
}

static void hero_cb_unregister(HeroCbStack *s) {
    if (s->registry_at < 0) return;
    atomic_store(&hero_cb_registry_hi[s->registry_at], 0);
    atomic_store(&hero_cb_registry_lo[s->registry_at], 0);
}

/* THE PAGE'S SIZE, ASKED ONCE (panel 263's R13 item 7): asked of `sysconf` at
 * every entry it cost 46 and 22 instructions of the 310 a callback took over
 * the base (the critic's count by function, `sysconf` and `getpagesize`). The
 * process's for its whole life, so one word every thread may race to fill
 * with the same answer. */
static _Atomic size_t hero_cb_page_size = 0;

static size_t hero_cb_page(void) {
    size_t page = atomic_load_explicit(&hero_cb_page_size, memory_order_relaxed);
    if (__builtin_expect(page == 0, 0)) {
        page = (size_t)sysconf(_SC_PAGESIZE);
        atomic_store_explicit(&hero_cb_page_size, page, memory_order_relaxed);
    }
    return page;
}

/* The size a callback entered on C's range `[lo, hi)` takes (`known` false
 * where no range is known), rounded up to a page. */
static size_t hero_cb_size_wanted(bool known, uintptr_t lo, uintptr_t hi) {
    size_t want = HERO_CB_SIZE_UNSEEN;
    if (known) {
        want = hi - lo;
        if (want < HERO_CB_SIZE_FLOOR) want = HERO_CB_SIZE_FLOOR;
    }
    size_t page = hero_cb_page();
    return (want + page - 1) & ~(page - 1);
}

__attribute__((noinline)) static HeroCbStack *hero_cb_map(HeroCbThread *t, size_t size) {
    size_t page = hero_cb_page();
    size_t guard = HERO_CB_GUARD > page ? HERO_CB_GUARD : page;
    /* AND A GUARD ABOVE IT TOO. The system maps a runtime stack where it
     * likes, and in Linux arm64 that was directly below the 512 KiB block C
     * had `malloc`ed for its coroutine (glibc maps a block that large on its
     * own), so C's own recursion under a callback (shape D, `-O0` n 6,000)
     * ran off the block's bottom into the runtime stack's top and the
     * runner's frames, and the program ended in a false `a null pointer was
     * read through`, where the base, with nothing mapped there, was told
     * `stack exhausted in c_deep` (lane bpp, 217f). A page of no access above
     * the stack's record stops such a write at its first byte, and the guard
     * tells it as the coroutine's stack running out, as the base did. */
    size_t whole = guard + size + page + guard; /* the page above holds the stack's own record */
    size_t counted = size + page;
    if (!hero_cb_room_try(counted)) hero_cb_room_full();
    char *map = mmap(NULL, whole, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (map == MAP_FAILED) {
        hero_frame_room_free(counted);
        hero_cb_refuse("a callback C called could not be given a stack: the system mapped no memory for it");
    }
    if (mprotect(map, guard, PROT_NONE) != 0 || mprotect(map + whole - guard, guard, PROT_NONE) != 0) {
        munmap(map, whole);
        hero_frame_room_free(counted);
        hero_cb_refuse("a callback C called could not be given a stack: the system placed no guard around it");
    }
    HeroCbStack *s = (HeroCbStack *)(map + whole - guard - page);
    s->map = map;
    s->map_size = whole;
    s->counted = counted;
    atomic_fetch_add_explicit(&hero_cb_room_bytes, counted, memory_order_relaxed);
    s->lo = (uintptr_t)(map + guard);
    s->hi = (uintptr_t)(map + whole - guard - page);
    s->next_spare = NULL;
    hero_cb_register(s);
    t->held += 1;
    atomic_fetch_add(&hero_cb_stacks_made, 1);
    atomic_fetch_add(&hero_cb_stacks_mapped, 1);
    return s;
}

/* A spare of at least `size` usable bytes, else a new one of `size`. */
static HeroCbStack *hero_cb_take(HeroCbThread *t, size_t size) {
    for (HeroCbStack **at = &t->spares; *at != NULL; at = &(*at)->next_spare) {
        HeroCbStack *s = *at;
        if (s->hi - s->lo < size) continue;
        *at = s->next_spare;
        t->spare_count -= 1;
        return s;
    }
    return hero_cb_map(t, size);
}

/* A stack given back is kept for the next entry, up to `HERO_CB_SPARES`;
 * one more is RETIRED, never unmapped here: the give is made on that very
 * stack (`hero_cb_left`, a jump's hook on a stack under it), and
 * unmapping it there faulted on the next instruction (lane bpp's first run of
 * the alternation at `-O0`, the guard's handler then faulting in its walk,
 * hung). The next entry unmaps the retired ones from C's stack. */
static void hero_cb_give(HeroCbThread *t, HeroCbStack *s) {
    if (t->spare_count < HERO_CB_SPARES) {
        s->next_spare = t->spares;
        t->spares = s;
        t->spare_count += 1;
        return;
    }
    s->next_spare = t->retired;
    t->retired = s;
}

__attribute__((noinline)) static void hero_cb_unmap_retired(HeroCbThread *t) {
    while (t->retired != NULL) {
        HeroCbStack *s = t->retired;
        t->retired = s->next_spare;
        size_t whole = s->map_size;
        size_t counted = s->counted; /* the record lies inside the mapping */
        hero_cb_unregister(s);
        munmap(s->map, whole);
        hero_frame_room_free(counted);
        atomic_fetch_sub_explicit(&hero_cb_room_bytes, counted, memory_order_relaxed);
        t->held -= 1;
        atomic_fetch_sub(&hero_cb_stacks_mapped, 1);
    }
}

/* THE STACK GUARD'S QUESTION (`parts/stack.c`'s handler): whether a fault at
 * `addr` with the stack pointer at `sp` ran out of a runtime stack, and that
 * stack's range. Inside a signal: atomic loads alone. */
__attribute__((unused)) static bool hero_cb_guard_hit(uintptr_t addr, uintptr_t sp, uintptr_t *lo, uintptr_t *hi) {
    for (int i = 0; i < HERO_CB_REGISTRY; i += 1) {
        uintptr_t l = atomic_load_explicit(&hero_cb_registry_lo[i], memory_order_relaxed);
        if (l == 0) continue;
        uintptr_t h = atomic_load_explicit(&hero_cb_registry_hi[i], memory_order_relaxed);
        if (h <= l) continue;
        if (addr < l && l - addr <= HERO_STACK_WINDOW && sp < h && (sp >= l || l - sp <= HERO_STACK_WINDOW)) {
            *lo = l;
            *hi = h;
            return true;
        }
    }
    return false;
}

/* The runtime stack holding `at`, its range, for a walk of frames on it (the
 * abort's calls, `parts/calls.c`). */
__attribute__((unused)) static bool hero_cb_bounds_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    for (int i = 0; i < HERO_CB_REGISTRY; i += 1) {
        uintptr_t l = atomic_load_explicit(&hero_cb_registry_lo[i], memory_order_relaxed);
        if (l == 0) continue;
        uintptr_t h = atomic_load_explicit(&hero_cb_registry_hi[i], memory_order_relaxed);
        if (at >= l && at < h) {
            *lo = l;
            *hi = h;
            return true;
        }
    }
    return false;
}

/* THE RANGE OF C'S STACK A WALK MAY READ: the known range `makecontext` was
 * handed holding `at` (a coroutine's, a carved one's), else the thread's own
 * stack where it holds `at`, else none. Every word a walk reads lies between
 * a live frame and the top of the stack it stands on, so it is mapped. */
static bool hero_cb_c_range(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
#if defined(HERO_SIG_WRAPS)
    if (hero_sig_known_range(at, lo, hi)) return true;
#elif defined(HERO_SIG_REBIND)
    if (hero_rebind_known_range(at, lo, hi)) return true;
#endif
    if (hero_signal_stack.hi > hero_signal_stack.lo && at >= hero_signal_stack.lo && at < hero_signal_stack.hi) {
        *lo = hero_signal_stack.lo;
        *hi = hero_signal_stack.hi;
        return true;
    }
    return false;
}

/* THE NESTING QUESTION, BY THE FRAME'S IDENTITY. The frame records above `fp`
 * are climbed inside C's known range, each above the one before, until one
 * links to the frame record of an open door's switch, among the newest: the
 * door the frame stands under. That record is on the runtime's stack, and C's
 * first frame under a door links to it whether or not the C between keeps
 * frame records, since the switch hands C x29 naming it. A walk that leaves
 * the range or goes down answers none, the safe direction: the callback takes
 * a runtime stack of its own. */
static HeroCbDoor *hero_cb_reached_in(HeroCbThread *t, uintptr_t fp, uintptr_t lo, uintptr_t hi) {
    HeroCbDoor *asked[HERO_CB_DOORS_ASKED];
    int n = 0;
    for (HeroCbDoor *d = t->newest; d != NULL && n < HERO_CB_DOORS_ASKED; d = d->older) asked[n++] = d;
    if (n == 0) return NULL;
    while (fp >= lo && fp + 2 * sizeof(uintptr_t) <= hi && (fp & (sizeof(uintptr_t) - 1)) == 0) {
        uintptr_t next = ((const uintptr_t *)fp)[0];
        for (int i = 0; i < n; i += 1) {
            if (*asked[i]->rec_at == next) return asked[i];
        }
        if (next <= fp) return NULL;
        fp = next;
    }
    return NULL;
}

static HeroCbDoor *hero_cb_reached(HeroCbThread *t, uintptr_t fp, uintptr_t *lo_out, uintptr_t *hi_out) {
    if (t->newest == NULL) return NULL;
    uintptr_t lo = 0, hi = 0;
    if (!hero_cb_c_range(fp, &lo, &hi)) return NULL;
    if (lo_out != NULL) *lo_out = lo;
    if (hi_out != NULL) *hi_out = hi;
    return hero_cb_reached_in(t, fp, lo, hi);
}

/* THE REFUSALS, told where they are decided: on the thread's decision stack
 * for an entry (`hero_cb_decide`), on a runtime stack for a door
 * (`hero_cb_door_open`), so no frame of their words, their formatting and
 * the stop's write and raise, stands on C's stack. Told on C's, the entry's
 * wrote 851 bytes below the coroutine's stack at `-O2` (lane bpp's first run
 * of it), and on a decision made on C's stack the sanitizer's interceptor of
 * `sigaltstack` wrote 368 below it in Linux at `--sanitize -O0` (panel 263's
 * critic, by a hardware watchpoint): neither path exists now. `left` is what
 * C's known range had below the thunk's frame, or below a door's C side;
 * `HERO_CB_BELOW` where C's own frames had already passed its lowest byte. */
#define HERO_CB_BELOW 0
#define HERO_CB_AT_ENTRY 1
#define HERO_CB_AT_DOOR 2
static _Noreturn void hero_cb_told(const char *who, uintptr_t left, uintptr_t kept, int where) {
    char said[560];
    const char *name = who != NULL ? who : "a function of this program";
    if (where == HERO_CB_BELOW) {
        snprintf(said, sizeof said,
                 "panic: stack exhausted: C called back %s below the lowest byte of the stack C was running on (a "
                 "coroutine's stack, `makecontext`'s): C's own frames had already run past it",
                 name);
    } else if (where == HERO_CB_AT_DOOR) {
        snprintf(said, sizeof said,
                 "panic: stack exhausted: %s called C with %llu bytes left of the stack C called it back on (a "
                 "coroutine's stack, `makecontext`'s, or the thread's own), less than the %llu this runtime's "
                 "frame for that call takes there",
                 name, (unsigned long long)left, (unsigned long long)kept);
    } else {
        snprintf(said, sizeof said,
                 "panic: stack exhausted: C called back %s with %llu bytes left of the stack C was running on (a "
                 "coroutine's stack, `makecontext`'s, or the thread's own), less than the %llu this runtime keeps "
                 "there for the call",
                 name, (unsigned long long)left, (unsigned long long)kept);
    }
    const char *const parts[] = {said};
    hero_signal_stop(parts, 1);
}

static void hero_cb_unlink(HeroCbDoor *d) {
    HeroCbThread *t = d->thread;
    if (d->newer != NULL) d->newer->older = d->older;
    else if (t->newest == d) t->newest = d->older;
    if (d->older != NULL) d->older->newer = d->newer;
    d->newer = NULL;
    d->older = NULL;
}

/* FRAMES A JUMP LEFT ON A RUNTIME STACK, UNPOISONED (the sanitizer alone):
 * the frames under a door a jump passed over never returned, so their
 * redzones stand poisoned in the shadow, and the next callback's frames
 * there were reported against them; the report's own walk then failed its
 * frame's check (`asan_thread.cpp:369`, `fixedbugs-2704`'s and
 * `fixedbugs-2756`'s cases at `--sanitize -O0`, lane bpp's first run of the
 * signal guard's cases). As the runtime's own jump hooks clear the shadow of
 * the frames a jump leaves (steps 199e to 199o). */
static void hero_cb_unpoison(uintptr_t lo, uintptr_t hi) {
#if defined(HERO_CB_ASAN)
    if (hi > lo) __asan_unpoison_memory_region((const void *)lo, (size_t)(hi - lo));
#else
    (void)lo;
    (void)hi;
#endif
}

/* A callback nested under `d` still stands when `d`'s C call returned: C
 * jumped over its frames by a jump the hook could not place, since a nested
 * callback's C frames lie below `d`'s record on the same stack and a C call
 * returns only past them. Its doors, and everything nested under them, are
 * closed; its frames are dead, and the caller's code resumes over them. */
static void hero_cb_abandon_under(HeroCbDoor *d) {
    HeroCbEntry *gone = d->occupant;
    d->occupant = NULL;
    if (gone == NULL) return;
    hero_cb_unpoison(d->owner->stack->lo, *d->rec_at);
    HeroCbThread *t = d->thread;
    HeroCbDoor *at = t->newest;
    while (at != NULL && at != d) {
        HeroCbDoor *older = at->older;
        for (HeroCbEntry *e = at->owner; e != NULL; e = e->under != NULL ? e->under->owner : NULL) {
            if (e == gone) {
                at->occupant = NULL;
                hero_cb_unlink(at);
                break;
            }
            if (e->under == NULL) break;
        }
        at = older;
    }
}

/* THE DECISION STACK (panel 263's P4). Where a callback runs is decided on a
 * stack of the thread's own, so nothing of that decision, the question's
 * checks, the nesting walk, a stack mapped or a refusal told, stands on C's
 * stack: the stub moves there before its first store. One per thread this
 * program claimed (`parts/thread.c`), mapped at the claim over a guard of no
 * access, found by the stub from the thread pointer with no call: on Darwin a
 * key's slot of the thread's own array (`TPIDRRO_EL0`, what
 * `pthread_getspecific` reads), in Linux a word of the executable's own
 * thread-local block (`TPIDR_EL0`, local-exec). The slot reads 0 on a thread
 * the program did not claim, and while an entry decides on it: the stub then
 * runs the runner in place, where the question refuses the first and a
 * signal's handler interrupting the decision makes only the second, refused
 * by its delivery (a nested decision made in place). */
#define HERO_CB_DECIDE_SIZE ((size_t)128 << 10)
/* The stub's frame there, `HeroCbDecided`, and on a runtime stack (or, in
 * place, on C's stack), `HeroCbRecord`: both open with the same three words,
 * the thunk's frame record and C's stack pointer, so one CFI holds for both. */
#define HERO_CB_DECIDED_BYTES 288
#define HERO_CB_RECORD_BYTES 48
static pthread_key_t hero_cb_dkey = 0; /* read by the stub on Darwin, by name */
static pthread_once_t hero_cb_dkey_once = PTHREAD_ONCE_INIT;
#if !defined(__APPLE__)
__attribute__((used, tls_model("local-exec"))) static _Thread_local uintptr_t hero_cb_dtop = 0;
#endif

/* What the stub saved on the decision stack: the thunk's frame record and
 * return, C's stack pointer at the trampoline's call (below it the thunk's
 * outgoing arguments, which the stub copies to where the runner runs), the
 * descriptor, the slot the decision stack came from, the argument registers,
 * and the sanitizer's record of C's stack. */
typedef struct {
    uintptr_t fp;
    uintptr_t lr;
    uintptr_t c_sp;
    const HeroCbDesc *desc;
    uintptr_t *slot;
    uintptr_t entry;
    uintptr_t x[10];
    unsigned char q[8][16];
    const void *c_bottom;
    size_t c_size;
    void *fake_c;
    uintptr_t pad;
} HeroCbDecided;
_Static_assert(sizeof(HeroCbDecided) == HERO_CB_DECIDED_BYTES, "the stub's frame on the decision stack");

/* A thread's decision stack given back when the thread ends: on Darwin the
 * key's value is its top, in Linux the key holds it for this alone. */
static void hero_cb_decide_gone(void *top) {
    if (top == NULL) return;
    size_t page = hero_cb_page();
    size_t guard = HERO_CB_GUARD > page ? HERO_CB_GUARD : page;
    munmap((char *)top - HERO_CB_DECIDE_SIZE - guard, HERO_CB_DECIDE_SIZE + guard);
}

static void hero_cb_dkey_make(void) {
    pthread_key_t key = 0;
    /* A key of 0 would read as none in the stub: on Darwin slot 0 holds the
     * thread's own pointer, never a decision stack. */
    while (key == 0) {
        if (pthread_key_create(&key, hero_cb_decide_gone) != 0) {
            hero_cb_refuse("the system refused this runtime a thread key for the stacks callbacks are decided on");
        }
    }
    hero_cb_dkey = key;
}

/* `parts/thread.c`'s claim: this thread's decision stack. */
static void hero_cb_claimed(void) {
    pthread_once(&hero_cb_dkey_once, hero_cb_dkey_make);
    if (pthread_getspecific(hero_cb_dkey) != NULL) return;
    size_t page = hero_cb_page();
    size_t guard = HERO_CB_GUARD > page ? HERO_CB_GUARD : page;
    char *map = mmap(NULL, guard + HERO_CB_DECIDE_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (map == MAP_FAILED || mprotect(map, guard, PROT_NONE) != 0) {
        hero_cb_refuse("a thread of this program could not be given the stack its callbacks are decided on");
    }
    void *top = map + guard + HERO_CB_DECIDE_SIZE;
    if (pthread_setspecific(hero_cb_dkey, top) != 0) {
        hero_cb_refuse("the system refused this runtime a thread key's slot for the stack callbacks are decided on");
    }
#if !defined(__APPLE__)
    hero_cb_dtop = (uintptr_t)top;
#endif
    hero_cb_thread.decide_top = (uintptr_t)top;
}

/* A DECISION A JUMP ABANDONED GIVES ITS STACK BACK. The stub takes the
 * thread's decision stack by writing 0 into its slot and gives it back once it
 * has left it; a signal's handler that interrupts a decision and jumps out of
 * it (a `siglongjmp` past the stub) would leave the slot 0 for good, and every
 * later callback on the thread would run in place, on the stack C called it
 * on. A jump this runtime sees is never made from inside a decision, which
 * makes no call that jumps, so where the slot reads 0 at a jump the decision
 * it was taken for is abandoned, and the slot is given its stack back
 * (`hero_cb_jumped`). */
static void hero_cb_decide_restore(HeroCbThread *t) {
    if (t->decide_top == 0) return;
#if defined(__APPLE__)
    if (pthread_getspecific(hero_cb_dkey) == NULL) (void)pthread_setspecific(hero_cb_dkey, (void *)t->decide_top);
#else
    if (hero_cb_dtop == 0) hero_cb_dtop = t->decide_top;
#endif
}

/* THE DECISION, on the decision stack: the entry on a runtime stack the
 * runner runs under, or NULL where it runs in place, on the stack C called
 * from. The thunk's return address and frame, which the question asks, are
 * read from the thunk's own frame record. A refusal is told here and never
 * returns. */
__attribute__((used, noinline, visibility("hidden"))) HeroCbEntry *hero_cb_decide(HeroCbDecided *b) {
    void *frame = (void *)b->fp;
    void *ret = ((void *const *)frame)[1];
    /* The thunk's frame record stands above its stack pointer, both aligned
     * as C's convention keeps them: anything else is no thunk's. Its frame may
     * be large (a record of 256 KiB C hands by value is copied there for the
     * runner's call, defect 2286's case), and the stub copies of it only the
     * outgoing arguments the descriptor bounds (`HERO_CB_ARGS`). */
    if (b->fp < b->c_sp || (b->c_sp & 15) != 0 || (b->fp & 15) != 0) __builtin_trap();
    /* The thread is one this program claimed: only a claim maps a decision
     * stack (`hero_cb_claimed`, after `hero_signal_measure` keyed the thread),
     * and the stub reaches here only from one, so the question's first check
     * is not asked twice (item 7: the key's read was 18 of the 310). */
    /* A call the signal's delivery made: refused in place, as before. */
    uintptr_t back = (uintptr_t)ret ^ HERO_SIGNAL_MASK;
    uintptr_t plain = atomic_load_explicit(&hero_signal_returns[0], memory_order_acquire);
    if (plain != 0 && (back == plain || back == atomic_load_explicit(&hero_signal_returns[1], memory_order_relaxed) ||
                       back == atomic_load_explicit(&hero_signal_returns[2], memory_order_relaxed) ||
                       back == atomic_load_explicit(&hero_signal_returns[3], memory_order_relaxed))) {
        return NULL;
    }
    HeroCbThread *t = &hero_cb_thread;
    if (t->in_place || hero_cb_current != NULL) {
        t->in_place = false;
        return NULL;
    }
    if (t->retired != NULL) hero_cb_unmap_retired(t);
    const char *who = b->desc->hero_who;
    /* C's stack: its known range, and the reserve kept on it below the
     * thunk's frame; below the range a callback nested under a door whose
     * entry knew it is told too. */
    uintptr_t here = b->c_sp;
    uintptr_t lo = 0, hi = 0;
    /* The range is asked of the thunk's caller's stack pointer, its frame's
     * top, as a range is held, `(lo, hi]`: asked of the record itself, a thunk
     * whose record stood at the range's lowest byte was in none, and the next
     * entry, knowing no range, checked nothing (this lane's first run of the
     * alternation one level past its deepest, 49 bytes below at exit 0). */
    bool known = hero_cb_c_range((uintptr_t)frame + 2 * sizeof(uintptr_t), &lo, &hi);
    /* Nested under a door whose entry knew C's range, a thunk standing in that
     * range, or just below it, is on it: C's call under the door runs there. */
    if (!known && t->newest != NULL) {
        HeroCbEntry *o = t->newest->owner;
        if (o->c_lo != 0 && here < o->c_hi && (here >= o->c_lo || o->c_lo - here <= HERO_STACK_WINDOW)) {
            known = true;
            lo = o->c_lo;
            hi = o->c_hi;
        }
    }
    if (known && here < lo) hero_cb_told(who, 0, 0, HERO_CB_BELOW);
    if (known && here - lo < HERO_CB_RESERVE) hero_cb_told(who, here - lo, HERO_CB_RESERVE, HERO_CB_AT_ENTRY);
    HeroCbDoor *under = known && t->newest != NULL ? hero_cb_reached_in(t, (uintptr_t)frame, lo, hi) : NULL;
    if (under != NULL && under->occupant != NULL) under = NULL;
    /* Nested, it continues on its caller's runtime stack only where that
     * stack has at least the room left that C's had at the entry, which is
     * what the callback had there before this route; else it takes a stack
     * of its own, sized as a first entry's, so a deep alternation runs on a
     * chain of runtime stacks rather than one per level. */
    if (under != NULL && *under->rec_at - under->owner->stack->lo < here - lo) under = NULL;
    HeroCbStack *s;
    uintptr_t top;
    if (under != NULL) {
        s = under->owner->stack;
        top = *under->rec_at; /* below the door's switch frame the runtime stack is free while C runs */
    } else {
        s = hero_cb_take(t, hero_cb_size_wanted(known, lo, hi));
        top = s->hi;
    }
    HeroCbEntry *e = (HeroCbEntry *)((top - sizeof(HeroCbEntry)) & ~(uintptr_t)15);
    e->who = who;
    e->ret = ret;
    e->frame = frame;
    e->under = under;
    e->stack = s;
    e->thread = t;
    e->c_sp = here;
    e->c_lo = known ? lo : 0;
    e->c_hi = known ? hi : 0;
    e->prev_current = hero_cb_current;
    hero_cb_current = e;
    if (under != NULL) under->occupant = e;
#if defined(HERO_CB_ASAN)
    e->c_bottom = b->c_bottom;
    e->c_size = b->c_size;
    e->fake_c = b->fake_c;
#endif
    return e;
}

/* THE ENTRY'S END, on its runtime stack after the runner returned, its result
 * kept by the stub: the thread's Heroes code back where it was, the stack
 * given back where the entry took one, and the sanitizer told C's stack is
 * next, before the stub's switch back to it. */
static _Noreturn void hero_cb_moved(const char *who);

__attribute__((used, noinline, visibility("hidden"))) void hero_cb_left(HeroCbEntry *e) {
    if (e->thread != &hero_cb_thread) hero_cb_moved(e->who);
    hero_cb_current = e->prev_current;
    if (e->under != NULL) {
        if (e->under->occupant == e) e->under->occupant = NULL;
    } else {
        hero_cb_give(e->thread, e->stack);
    }
#if defined(HERO_CB_ASAN)
    hero_cb_asan_to(NULL, e->c_bottom, e->c_size, e->fake_c, NULL, NULL);
#endif
}

#if defined(HERO_CB_ASAN)
/* THE SANITIZER'S STACKS, told at each of the stub's switches from the stack
 * being left (`hero_cb_asan_to`): on entering the decision stack, C's stack
 * and its fake frames kept for the way back; and, where the decision is in
 * place, back to C's before the switch. */
__attribute__((used, noinline, visibility("hidden"))) void hero_cb_d_landed(HeroCbDecided *b) {
    uintptr_t top = (uintptr_t)b + HERO_CB_DECIDED_BYTES;
    hero_cb_asan_to(&b->fake_c, (const void *)(top - HERO_CB_DECIDE_SIZE), HERO_CB_DECIDE_SIZE, NULL, &b->c_bottom,
                    &b->c_size);
}

__attribute__((used, noinline, visibility("hidden"))) void hero_cb_d_leaving(HeroCbDecided *b) {
    hero_cb_asan_to(NULL, b->c_bottom, b->c_size, b->fake_c, NULL, NULL);
}

/* And the decision stack's frames ended, the runtime stack next, none of the
 * decision's kept. Told by the stub once the decision has returned, never
 * from inside it: the switch's start drops the decision stack's fake frames,
 * the decision's own among them where use-after-return detection is on
 * (Linux's default), and its return then wrote through what was dropped
 * (this lane's Linux arm64 runs at `--sanitize`, SEGV in `hero_cb_decide`'s
 * last line, every program; with `detect_stack_use_after_return=0` it ran). */
__attribute__((used, noinline, visibility("hidden"))) void hero_cb_r_to(HeroCbEntry *e) {
    hero_cb_asan_to(NULL, (const void *)e->stack->lo, (size_t)((uintptr_t)e - e->stack->lo), NULL, NULL, NULL);
}
#define HERO_CB_ASAN_AT(call) call
#else
#define HERO_CB_ASAN_AT(call) ""
#endif

/* The slot holding this thread's decision stack's top, into x11, or a branch
 * to the bare path (label 7) where none can be read. */
#if defined(__APPLE__)
#define HERO_CB_SLOT                                                                                  \
    "adrp x11, _hero_cb_dkey@PAGE\n"                                                                  \
    "ldr x11, [x11, _hero_cb_dkey@PAGEOFF]\n"                                                         \
    "cbz x11, 7f\n"                                                                                   \
    "mrs x10, TPIDRRO_EL0\n"                                                                          \
    "and x10, x10, #-8\n"                                                                             \
    "add x11, x10, x11, lsl #3\n"
#else
#define HERO_CB_SLOT                                                                                  \
    "mrs x11, TPIDR_EL0\n"                                                                            \
    "add x11, x11, :tprel_hi12:hero_cb_dtop\n"                                               \
    "add x11, x11, :tprel_lo12_nc:hero_cb_dtop\n"
#endif

/* The record's CFI, one for the stub's frame on every stack: the caller's
 * stack pointer is the record's third word, its frame pointer and return its
 * first two (after the compiler-engineer's `hero_on_stack`, whose 3 of 3 slots
 * in `fu.c` crossed with a stop by the frame). */
#define HERO_CB_RECORD_CFI                                                                            \
    ".cfi_escape 0x0f, 0x03, 0x8d, 0x10, 0x06\n"                                                      \
    ".cfi_escape 0x10, 0x1d, 0x02, 0x8d, 0x00\n"                                                      \
    ".cfi_escape 0x10, 0x1e, 0x02, 0x8d, 0x08\n"

/* The bytes of the thunk's frame the stub copies, `x14`, held to the
 * descriptor's bound on its outgoing arguments (`x16` the descriptor): the
 * frame may also hold the copy of a record C passes by its address, which the
 * runner reads where it stands. */
#define HERO_CB_BOUNDED                                                                               \
    "ldr x16, [x16, #16]\n"                                                                           \
    "cmp x14, x16\n"                                                                                  \
    "csel x14, x16, x14, hi\n"

/* The thunk's outgoing arguments, `[x13, x13 + x14)`, copied to `[x15, ...)`. */
#define HERO_CB_COPY                                                                                  \
    "mov x16, #0\n"                                                                                   \
    "3:\n"                                                                                            \
    "cmp x16, x14\n"                                                                                  \
    "b.hs 4f\n"                                                                                       \
    "add x17, x13, x16\n"                                                                             \
    "ldp x11, x12, [x17]\n"                                                                           \
    "add x17, x15, x16\n"                                                                             \
    "stp x11, x12, [x17]\n"                                                                           \
    "add x16, x16, #16\n"                                                                             \
    "b 3b\n"                                                                                          \
    "4:\n"

/* The argument registers back from the decision stack's frame at x16, the
 * runner into x17, and the decision stack given back to its slot. */
#define HERO_CB_RESTORE                                                                               \
    "ldp x0, x1, [x16, #48]\n"                                                                        \
    "ldp x2, x3, [x16, #64]\n"                                                                        \
    "ldp x4, x5, [x16, #80]\n"                                                                        \
    "ldp x6, x7, [x16, #96]\n"                                                                        \
    "ldr x8, [x16, #112]\n"                                                                           \
    "ldp q0, q1, [x16, #128]\n"                                                                       \
    "ldp q2, q3, [x16, #160]\n"                                                                       \
    "ldp q4, q5, [x16, #192]\n"                                                                       \
    "ldp q6, q7, [x16, #224]\n"                                                                       \
    "ldr x17, [x16, #24]\n"                                                                           \
    "ldr x17, [x17]\n"                                                                                \
    "ldr x12, [x16, #32]\n"                                                                           \
    "add x13, x16, #288\n"                                                                            \
    "str x13, [x12]\n"

/* THE STUB (panel 263's P1 and P4): every thunk's trampoline branches here
 * with the callback's arguments in the registers C's convention gave them
 * (x0 to x8, q0 to q7, and the thunk's outgoing arguments below its frame
 * record), the descriptor in x9, the thunk's frame record in x29. It writes
 * nothing on C's stack before it decides: it moves to the thread's decision
 * stack, saves the registers there, and decides (`hero_cb_decide`); then it
 * builds its record on the runtime stack the decision chose, copies the
 * thunk's outgoing arguments below it, gives the decision stack back, and
 * calls the runner with the arguments as the thunk received them, so the
 * runner, a C function of the callback's own type, reads them as C passed
 * them; its result comes back in x0 and x1, q0 to q3, or the memory x8
 * named, which the way back keeps. In place (the decision's NULL, or no
 * decision stack: a thread this program did not start, or a decision being
 * made) the same record and copy are made on C's stack below the thunk's
 * frame. The record links to the thunk's frame record, so a frame-pointer walk
 * and the unwinder cross by the CFI above. */
__asm__(".text\n.p2align 2\n.globl " HERO_CB_SYM(hero_cb_enter_s) "\n" HERO_CB_TYPE(hero_cb_enter_s)
        HERO_CB_SYM(hero_cb_enter_s) ":\n"
        ".cfi_startproc\n"
        ".cfi_remember_state\n"
        HERO_CB_SLOT
        "ldr x10, [x11]\n"
        "cbz x10, 7f\n"
        "str xzr, [x11]\n"
        "sub x12, x10, #288\n"
        "stp x29, x30, [x12]\n"
        "mov x13, sp\n"
        "stp x13, x9, [x12, #16]\n"
        "str x11, [x12, #32]\n"
        "stp x0, x1, [x12, #48]\n"
        "stp x2, x3, [x12, #64]\n"
        "stp x4, x5, [x12, #80]\n"
        "stp x6, x7, [x12, #96]\n"
        "str x8, [x12, #112]\n"
        "stp q0, q1, [x12, #128]\n"
        "stp q2, q3, [x12, #160]\n"
        "stp q4, q5, [x12, #192]\n"
        "stp q6, q7, [x12, #224]\n"
        "mov x29, x12\n"
        HERO_CB_RECORD_CFI
        "mov sp, x12\n"
        HERO_CB_ASAN_AT("mov x0, x29\nbl " HERO_CB_SYM(hero_cb_d_landed) "\n")
        "mov x0, x29\n"
        "bl " HERO_CB_SYM(hero_cb_decide) "\n"
        "cbz x0, 8f\n"
        "str x0, [x29, #40]\n"
        HERO_CB_ASAN_AT("bl " HERO_CB_SYM(hero_cb_r_to) "\nldr x0, [x29, #40]\n")
        /* switched: the record below the entry, the arguments below it */
        "mov x9, x0\n"
        "sub x10, x9, #48\n"
        "ldp x11, x12, [x29]\n"
        "stp x11, x12, [x10]\n"
        "ldr x13, [x29, #16]\n"
        "stp x13, x9, [x10, #16]\n"
        "str x29, [x10, #32]\n"
        "sub x14, x11, x13\n"
        "ldr x16, [x29, #24]\n"
        HERO_CB_BOUNDED
        "sub x15, x10, x14\n"
        HERO_CB_COPY
        "mov x29, x10\n"
        "mov sp, x15\n"
        "ldr x16, [x29, #32]\n"
        HERO_CB_RESTORE
        "blr x17\n"
        "stp x0, x1, [sp, #-96]!\n"
        "stp q0, q1, [sp, #16]\n"
        "stp q2, q3, [sp, #48]\n"
        "ldr x0, [x29, #24]\n"
        "bl " HERO_CB_SYM(hero_cb_left) "\n"
        "ldp q2, q3, [sp, #48]\n"
        "ldp q0, q1, [sp, #16]\n"
        "ldp x0, x1, [sp], #96\n"
        ".cfi_remember_state\n"
        "ldr x9, [x29, #16]\n"
        "ldp x29, x30, [x29]\n"
        ".cfi_def_cfa w9, 0\n.cfi_restore w29\n.cfi_restore w30\n"
        "mov sp, x9\n"
        ".cfi_def_cfa wsp, 0\n"
        "ret\n"
        ".cfi_restore_state\n"
        /* in place, decided: the sanitizer told first (its call keeps no
         * register but x29), then the record and the arguments on C's stack */
        "8:\n"
        HERO_CB_ASAN_AT("mov x0, x29\nbl " HERO_CB_SYM(hero_cb_d_leaving) "\n")
        "ldp x11, x12, [x29]\n"
        "ldr x13, [x29, #16]\n"
        "sub x10, x13, #48\n"
        "stp x11, x12, [x10]\n"
        "stp x13, xzr, [x10, #16]\n"
        "str x29, [x10, #32]\n"
        "sub x14, x11, x13\n"
        "ldr x16, [x29, #24]\n"
        HERO_CB_BOUNDED
        "sub x15, x10, x14\n"
        HERO_CB_COPY
        "mov x29, x10\n"
        "mov sp, x15\n"
        "ldr x16, [x29, #32]\n"
        HERO_CB_RESTORE
        "blr x17\n"
        ".cfi_remember_state\n"
        "ldr x9, [x29, #16]\n"
        "ldp x29, x30, [x29]\n"
        ".cfi_def_cfa w9, 0\n.cfi_restore w29\n.cfi_restore w30\n"
        "mov sp, x9\n"
        ".cfi_def_cfa wsp, 0\n"
        "ret\n"
        ".cfi_restore_state\n"
        ".cfi_restore_state\n"
        /* bare: no decision stack; the registers are still the arguments */
        "7:\n"
        "mov x13, sp\n"
        "mov x11, x29\n"
        "sub sp, sp, #48\n"
        ".cfi_def_cfa_offset 48\n"
        "stp x29, x30, [sp]\n"
        ".cfi_offset w29, -48\n.cfi_offset w30, -40\n"
        "stp x13, xzr, [sp, #16]\n"
        "mov x29, sp\n"
        ".cfi_def_cfa w29, 48\n"
        "sub x14, x11, x13\n"
        "mov x16, x9\n"
        HERO_CB_BOUNDED
        "sub sp, sp, x14\n"
        "mov x15, sp\n"
        HERO_CB_COPY
        "ldr x16, [x9]\n"
        "blr x16\n"
        "add x9, x29, #48\n"
        "ldp x29, x30, [x29]\n"
        ".cfi_def_cfa w9, 0\n.cfi_restore w29\n.cfi_restore w30\n"
        "mov sp, x9\n"
        ".cfi_def_cfa wsp, 0\n"
        "ret\n"
        ".cfi_endproc\n" HERO_CB_SIZE(hero_cb_enter_s));

/* THE DOOR, opened from a runtime stack (`heroes_runtime.h`'s door per
 * extern): the C call is made by `hero_cb_door_switch` at the address this
 * returns, just below the thunk's frame on the stack C entered the callback
 * on; `x` is the door's record of the call, its first word the one the switch
 * writes its frame's address into. */
void *hero_cb_door_open(HeroCbDoorSpace *space, void *x) {
    HeroCbEntry *e = (HeroCbEntry *)hero_cb_current;
    HeroCbThread *t = &hero_cb_thread;
    HeroCbDoor *d = (HeroCbDoor *)space;
    uintptr_t c_top = e->c_sp & ~(uintptr_t)15;
    if (e->c_lo != 0 && (c_top < e->c_lo || c_top - e->c_lo < HERO_CB_DOOR_ROOM)) {
        hero_cb_told(e->who, c_top > e->c_lo ? c_top - e->c_lo : 0, HERO_CB_DOOR_ROOM, HERO_CB_AT_DOOR);
    }
    d->owner = e;
    d->occupant = NULL;
    d->thread = t;
    d->newer = NULL;
    d->older = t->newest;
    if (t->newest != NULL) t->newest->newer = d;
    t->newest = d;
    d->c_top = c_top;
    d->rec_at = (const uintptr_t *)x;
    *(uintptr_t *)x = 0;
    hero_cb_current = NULL;
#if defined(HERO_CB_ASAN)
    d->fake_r = NULL;
    hero_cb_asan_to(&d->fake_r, e->c_bottom, e->c_size, e->fake_c, &e->r_bottom, &e->r_size);
#endif
    return (void *)c_top;
}

/* A CALLBACK RESUMED ON ANOTHER THREAD, TOLD (panel 263's R13 item 12). A C
 * library may suspend a callback inside a call it made (a coroutine yielding
 * from inside it) and resume its context from another thread. Its doors, its
 * runtime stack and the spares it gives back are the thread's that entered
 * it, kept without a lock because no other thread reaches them; run on, the
 * resumed callback would change another thread's lists under it. So its first
 * act there, the return of the C call it was suspended in, or its own return,
 * refuses, in words, before anything is touched. */
static _Noreturn void hero_cb_moved(const char *who) {
    const char *const said[] = {"panic: ", who != NULL ? who : "a function of this program",
                                ", which C called back on one thread and suspended inside a call it made, was resumed "
                                "by C on another thread: this runtime keeps a callback's stacks with the thread that "
                                "entered it, and cannot run it on another"};
    hero_signal_stop(said, sizeof said / sizeof said[0]);
}

void hero_cb_door_close(HeroCbDoorSpace *space) {
    HeroCbDoor *d = (HeroCbDoor *)space;
    if (d->thread != &hero_cb_thread) hero_cb_moved(d->owner->who);
#if defined(HERO_CB_ASAN)
    HeroCbEntry *e = d->owner;
    hero_cb_asan_to(&e->fake_c, e->r_bottom, e->r_size, d->fake_r, NULL, NULL);
#endif
    hero_cb_current = d->owner;
    if (d->occupant != NULL) hero_cb_abandon_under(d);
    hero_cb_unlink(d);
}

/* PANEL 258'S R2 ACROSS (b'')'S STACKS (panel 263's R13 item 4). A C jump
 * made from inside a door's C call over callbacks is unwound by
 * `parts/unwind.c` over frames on more than one stack: C's frames under the
 * door, the Heroes frames on the runtime stack the door's record stands on,
 * the stub's record of the entry, the thunk's frame on C's stack again, and so
 * on outward. Its walk crosses from one stack to another only at those two
 * records, each told by its identity, never by an order of addresses: a door's
 * record by the address its switch wrote (`HeroCbDoor.rec_at`), which C's
 * first frame under the door links to; an entry's by its place below the
 * entry (`HERO_CB_RECORD_BYTES`), with the thunk's frame record it names. The
 * jump's hook (`hero_cb_jumped`) closes the doors and gives the stacks back
 * before the unwind walks, so it first keeps, for that one jump, what the walk
 * crosses by: every open door of the thread, the stack its record stands on,
 * its entry's record and the stack the entry's thunk stands on. */
#define HERO_CB_CROSSINGS 64
typedef struct {
    uintptr_t target;
    int n;
    uintptr_t door_rec[HERO_CB_CROSSINGS];
    uintptr_t r_lo[HERO_CB_CROSSINGS];
    uintptr_t r_hi[HERO_CB_CROSSINGS];
    uintptr_t entry_rec[HERO_CB_CROSSINGS];
    uintptr_t entry_frame[HERO_CB_CROSSINGS];
    uintptr_t c_lo[HERO_CB_CROSSINGS];
    uintptr_t c_hi[HERO_CB_CROSSINGS];
} HeroCbCrossings;
static _Thread_local HeroCbCrossings hero_cb_crossings;

static void hero_cb_keep_crossings(HeroCbThread *t, uintptr_t target) {
    HeroCbCrossings *c = &hero_cb_crossings;
    c->target = target;
    c->n = 0;
    for (HeroCbDoor *d = t->newest; d != NULL && c->n < HERO_CB_CROSSINGS; d = d->older) {
        HeroCbEntry *e = d->owner;
        int i = c->n;
        c->door_rec[i] = *d->rec_at;
        c->r_lo[i] = e->stack->lo;
        c->r_hi[i] = e->stack->hi;
        c->entry_rec[i] = (uintptr_t)e - HERO_CB_RECORD_BYTES;
        c->entry_frame[i] = (uintptr_t)e->frame;
        c->c_lo[i] = e->c_lo;
        c->c_hi[i] = e->c_hi;
        if (e->c_hi <= e->c_lo && hero_signal_stack.hi > hero_signal_stack.lo &&
            (uintptr_t)e->frame >= hero_signal_stack.lo && (uintptr_t)e->frame < hero_signal_stack.hi) {
            c->c_lo[i] = hero_signal_stack.lo;
            c->c_hi[i] = hero_signal_stack.hi;
        }
        c->n = i + 1;
    }
}

/* Whether the frame record at `fp`, holding `next`, is one of the jump to
 * `target`'s crossings: then the range of the stack `next` stands on. */
__attribute__((unused)) static bool hero_cb_crosses(uintptr_t target, uintptr_t fp, uintptr_t next, uintptr_t *lo,
                                                    uintptr_t *hi) {
    const HeroCbCrossings *c = &hero_cb_crossings;
    if (c->target != target) return false;
    for (int i = 0; i < c->n; i += 1) {
        if (next == c->door_rec[i] && next >= c->r_lo[i] && next < c->r_hi[i]) {
            *lo = c->r_lo[i];
            *hi = c->r_hi[i];
            return true;
        }
        if (fp == c->entry_rec[i] && next == c->entry_frame[i] && c->c_hi[i] > c->c_lo[i] && next >= c->c_lo[i] &&
            next < c->c_hi[i]) {
            *lo = c->c_lo[i];
            *hi = c->c_hi[i];
            return true;
        }
    }
    return false;
}

/* THE CALLS OF AN ABORT ACROSS THE STACKS (`parts/calls.c`): the walk of
 * frame records crosses from one stack to another at the two records the
 * unwind crosses at, asked of the thread's live entries and open doors rather
 * than of a jump's: an entry's record, whose next record is the thunk's on the
 * stack C entered the callback on, and a door's, which C's first frame under
 * the door links to. An entry that knew no range of C's stands on the
 * thread's own stack, `[tlo, thi)`, or on a range a walk is told of. Read at
 * an abort, on the thread's own entries: nothing here is written. */
static bool hero_cb_entry_crossing(const HeroCbEntry *e, uintptr_t fp, uintptr_t next, uintptr_t tlo, uintptr_t thi,
                                   uintptr_t *lo, uintptr_t *hi) {
    if (fp != (uintptr_t)e - HERO_CB_RECORD_BYTES || next != (uintptr_t)e->frame) return false;
    if (e->c_hi > e->c_lo && next >= e->c_lo && next < e->c_hi) {
        *lo = e->c_lo;
        *hi = e->c_hi;
        return true;
    }
    if (thi > tlo && next >= tlo && next < thi) {
        *lo = tlo;
        *hi = thi;
        return true;
    }
    return hero_cb_c_range(next, lo, hi);
}

__attribute__((unused)) static bool hero_cb_walk_crosses(uintptr_t fp, uintptr_t next, uintptr_t tlo, uintptr_t thi,
                                                         uintptr_t *lo, uintptr_t *hi) {
    for (const HeroCbEntry *e = (const HeroCbEntry *)hero_cb_current; e != NULL;
         e = (const HeroCbEntry *)e->prev_current) {
        if (hero_cb_entry_crossing(e, fp, next, tlo, thi, lo, hi)) return true;
    }
    for (const HeroCbDoor *d = hero_cb_thread.newest; d != NULL; d = d->older) {
        const HeroCbEntry *o = d->owner;
        if (next == *d->rec_at && next >= o->stack->lo && next < o->stack->hi) {
            *lo = o->stack->lo;
            *hi = o->stack->hi;
            return true;
        }
        if (hero_cb_entry_crossing(o, fp, next, tlo, thi, lo, hi)) return true;
    }
    return false;
}

/* A JUMP OF THE SETJMP FAMILY to `target` (the stack pointer it installs),
 * made from the frame at `here`, from the jump's own hook (Darwin's
 * `parts/rebind_jump.c`, Linux's `parts/sigjump_save.c`). Where the frame
 * records above `here` reach an open door's record, the jump is made from
 * inside that door's C call; and where it lands above that record on the same
 * stack, the door's C call and the callback that made it are abandoned, and
 * every one nested above them the landing passes over: their doors are
 * closed and a stack one of them took is given back. A jump whose landing the
 * walk cannot place gives nothing back, and what it abandoned stays held,
 * counted, as the end of the program reads it. */
__attribute__((unused)) static void hero_cb_jumped(uintptr_t target, uintptr_t here) {
    HeroCbThread *t = &hero_cb_thread;
    hero_cb_decide_restore(t);
    hero_cb_keep_crossings(t, target);
    if (t->newest == NULL || target == 0) return;
    uintptr_t lo = 0, hi = 0;
    HeroCbDoor *d = hero_cb_reached(t, here, &lo, &hi);
    if (d == NULL || target < lo || target >= hi) return;
    while (d != NULL && d->c_top <= target) {
        HeroCbEntry *e = d->owner;
        d->occupant = NULL;
        hero_cb_unlink(d);
        hero_cb_unpoison(e->stack->lo, *d->rec_at);
        if ((uintptr_t)e->frame >= target) return;
        HeroCbDoor *up = e->under;
        if (up == NULL) {
            hero_cb_unpoison(e->stack->lo, e->stack->hi);
            hero_cb_give(t, e->stack);
            return;
        }
        if (up->occupant == e) up->occupant = NULL;
        d = up;
    }
    /* The landing is inside this door's C call, which stays open: every
     * callback nested under it is abandoned, its frames on the runtime stack
     * below the door's record unpoisoned too, the frames of the entries the
     * loop closed included. Unpoisoned only below the closed doors' records,
     * the abandoned callbacks' own frames kept their redzones, and the next
     * round's frames there were reported against them (`asan_thread.cpp:369`,
     * 214a's case `unwind-a-c-jump-over-callbacks-...` at `--sanitize`, lane
     * bpp's route as built and this lane's). */
    if (d != NULL) hero_cb_unpoison(d->owner->stack->lo, *d->rec_at);
}

/* `parts/spawn.c`: the body the runtime's own thread runs is entered where it
 * is. */
static void hero_cb_in_place_next(void) { hero_cb_thread.in_place = true; }

/* How many runtime stacks the process mapped, for a run's own counts. */
int64_t hero_cb_stacks_count(void) { return atomic_load(&hero_cb_stacks_made); }

#else

/* Every other target: no switch; the thunk calls its runner itself
 * (`HERO_CB_IN`, `heroes_runtime.h`), and no thread needs a decision stack. */
static void hero_cb_claimed(void) {}

void *hero_cb_door_open(HeroCbDoorSpace *space, void *x) {
    (void)space;
    (void)x;
    return NULL;
}

void hero_cb_door_close(HeroCbDoorSpace *space) { (void)space; }

/* Never called where nothing switches (`hero_cb_current` stays NULL), and
 * defined so a door's reference links. */
void hero_cb_door_switch(void *x, void *run, void *top) {
    (void)top;
    ((void (*)(void *))run)(x);
}

__attribute__((unused)) static bool hero_cb_guard_hit(uintptr_t addr, uintptr_t sp, uintptr_t *lo, uintptr_t *hi) {
    (void)addr;
    (void)sp;
    (void)lo;
    (void)hi;
    return false;
}

__attribute__((unused)) static bool hero_cb_bounds_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    (void)at;
    (void)lo;
    (void)hi;
    return false;
}

__attribute__((unused)) static void hero_cb_jumped(uintptr_t target, uintptr_t here) {
    (void)target;
    (void)here;
}

__attribute__((unused)) static bool hero_cb_crosses(uintptr_t target, uintptr_t fp, uintptr_t next, uintptr_t *lo,
                                                    uintptr_t *hi) {
    (void)target;
    (void)fp;
    (void)next;
    (void)lo;
    (void)hi;
    return false;
}

__attribute__((unused)) static bool hero_cb_walk_crosses(uintptr_t fp, uintptr_t next, uintptr_t tlo, uintptr_t thi,
                                                         uintptr_t *lo, uintptr_t *hi) {
    (void)fp;
    (void)next;
    (void)tlo;
    (void)thi;
    (void)lo;
    (void)hi;
    return false;
}

static void hero_cb_in_place_next(void) {}

int64_t hero_cb_stacks_count(void) { return 0; }

static size_t hero_cb_room_held(void) { return 0; }
static int64_t hero_cb_room_stacks(void) { return 0; }


#endif
