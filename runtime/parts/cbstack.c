/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/cbstack.c — panel 263's route (b''), a PROTOTYPE FOR A JUDGMENT, NOT A
 * LANDING (lane bpp, M-rebel-library step 217a; design.md §1.12, §4.19). The
 * author's answer *1a* of 2026-11-27: build it and measure it, then the critic
 * and the synthesis judge it against every seat's veto.
 *
 * THE DEFECT IT ANSWERS (`d-lane-sig-family-2-1`). A callback C calls on a
 * stack C allocated with nothing of no access below it (a `malloc`'d coroutine,
 * a static array, OpenSSL's ASYNC fibre) recurses past the stack's lowest byte
 * and writes on through whatever lies below, at exit 0.
 *
 * THE ROUTE, THREE RULES.
 *
 * 1. A callback's Heroes frames run on a stack this runtime owns, mapped over
 *    a guard of no access, so running out of it is a fault the stack guard
 *    tells (`parts/stack.c`'s handler asks `hero_cb_guard_hit`). The switch is
 *    made before the thunk's question (`hero_callback_entered` runs on the
 *    runtime's stack, handed the thunk's own C frame), so what a callback
 *    leaves on C's stack is the thunk's frame and one 16-byte record.
 *
 * 2. Every call the program makes into a bound C function while it runs on
 *    such a stack runs on the stack C entered the callback on, just below the
 *    thunk's frame (`hero_cb_c_call`, which the emitter's door per extern
 *    calls), so C that measures or copies its own stack from the stack pointer
 *    sees its own stack (the ffi-pragmatist's `csh.hero`, libco's shared
 *    stacks, libtask's `needstack`).
 *
 * 3. A callback C calls from inside such a C call continues on the runtime
 *    stack its caller stands on, below the caller's frames, as OCaml 5's
 *    fibre does (the historian, § 6.7): there is never one runtime stack per
 *    nesting level. It does so only where it is NESTED, which is told by the
 *    frame's identity and never by an order of addresses: the frame records
 *    above the thunk, climbed inside the C stack's known range, reach the
 *    record the door's switch wrote (`HeroCbDoor.c_rec`), and that door holds
 *    no other callback still standing. Two coroutines' callbacks interleaving
 *    (`csh.hero`: one C block, two coroutines, each yielding from inside its
 *    callback) are not nested, and each takes a runtime stack of its own;
 *    sharing one would have the coroutine resumed second overwrite the frames
 *    of the one suspended below it.
 *
 * WHAT THE RUNTIME'S OWN DOORS DO NOT DO. A body `hero_thread_spawn` runs is
 * entered through a thunk on the stack the runtime made for its thread
 * (`parts/spawn.c` asks `hero_cb_in_place_next` first), so the compiler keeps
 * its 256 MiB threads (the critic's `sum600.hero`: switched, a 600-term sum is
 * refused). A thread this program did not start, a call the signal's delivery
 * made, and an entry made while Heroes code already runs on a runtime stack (C
 * a handler interrupted) run where they are: the question refuses the first
 * two at once, on C's stack, as before this route.
 *
 * WHAT IS HELD, AND ITS BOUND. A runtime stack is held while a callback
 * entered on it from C stands (suspended in a coroutine, or abandoned by a
 * jump this runtime did not see). Each one held is counted, at its whole
 * mapped size, against the room `parts/frame.c` bounds at 1 GiB for the whole
 * program, and the abort past it names the stacks. A jump of the setjmp family
 * out of a callback (libpng's `png_error`) gives back what it abandoned
 * (`hero_cb_jumped`, from the jump's own hook), found by the frame's identity.
 *
 * WHAT IT DOES NOT REACH, SAID. C's own frames on C's own stack (shape D: a C
 * recursion under a callback) are C's, as any C overrun is; a call through a
 * Heroes function value whose target is a C function runs where its caller
 * stands; a callback suspended on one thread and resumed on another is
 * unsupported; AArch64 alone switches (every other target runs as before this
 * route, the x86-64 and Windows switches unwritten). */

#if defined(__aarch64__) && !defined(_WIN32)
#define HERO_CB_SWITCHES 1
#endif

/* The entry the thread's Heroes code runs under, on a runtime stack; NULL
 * where Heroes code runs on the stack C gave it (the thread's own, before
 * any switch) or where C runs. The door per extern reads it
 * (`heroes_runtime.h`). */
_Thread_local void *hero_cb_current = NULL;

#if defined(HERO_CB_SWITCHES)

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define HERO_CB_ASAN 1
void __sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size);
void __sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old);
void __asan_unpoison_memory_region(void const volatile *addr, size_t size);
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

/* THE ENTRY'S SWITCH, from C's stack to a runtime one. `hero_cb_switch(arg,
 * fn, top)`: `fn(arg)` with the stack pointer at `top` (rounded down to 16),
 * then back. It writes nothing on C's stack: the caller's frame record and
 * the stack pointer it left go at `top - 32` and `top - 16` on the runtime's,
 * the latter where `hero_cb_on_r` reads where C's calls of the callback go.
 * x29 names that record while `fn` runs, so a frame-pointer walk crosses, and
 * the CFI says the same by three DWARF expressions over x29 (after the
 * compiler-engineer's `hero_on_stack`, whose 3 of 3 slots in `fu.c` crossed
 * with a stop by the frame). */
void hero_cb_switch(void *arg, HeroCbRun fn, void *top);
__asm__(".text\n.p2align 2\n.globl " HERO_CB_SYM(hero_cb_switch) "\n" HERO_CB_TYPE(hero_cb_switch)
        HERO_CB_SYM(hero_cb_switch) ":\n"
        ".cfi_startproc\n"
        "mov x9, sp\n"
        "and x2, x2, #-16\n"
        "sub x2, x2, #32\n"
        "stp x29, x30, [x2]\n"
        "str x9, [x2, #16]\n"
        "mov x29, x2\n"
        ".cfi_escape 0x0f, 0x03, 0x8d, 0x10, 0x06\n"
        ".cfi_escape 0x10, 0x1d, 0x02, 0x8d, 0x00\n"
        ".cfi_escape 0x10, 0x1e, 0x02, 0x8d, 0x08\n"
        "mov sp, x2\n"
        "blr x1\n"
        "ldr x9, [sp, #16]\n"
        "ldp x29, x30, [sp]\n"
        ".cfi_def_cfa w9, 0\n.cfi_restore w29\n.cfi_restore w30\n"
        "mov sp, x9\n"
        ".cfi_def_cfa wsp, 0\n"
        "ret\n"
        ".cfi_endproc\n" HERO_CB_SIZE(hero_cb_switch));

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
 * a known range with a reserve that holds those frames alone"*). An entry
 * finding less than this left of C's known range below the thunk's frame is
 * refused, told, before the frames this runtime puts on C's stack for it (the
 * entry's own while it decides, and a door's per C call) can cross the
 * range's lowest byte: 1 KiB holds them at `-O0`, 4 KiB under the sanitizer,
 * whose frames are wider (at 1 KiB, 672 bytes below at `--sanitize -O2`). */
#if defined(HERO_CB_ASAN)
#define HERO_CB_RESERVE ((uintptr_t)4 << 10)
#else
#define HERO_CB_RESERVE ((uintptr_t)1 << 10)
#endif
/* How many free stacks a thread keeps; one more is unmapped. */
#define HERO_CB_SPARES 4
/* The registry the stack guard reads, lock-free. */
#define HERO_CB_REGISTRY 8192

typedef struct HeroCbStack {
    char *map;
    size_t map_size;
    uintptr_t lo; /* the lowest usable byte; the guard lies below */
    uintptr_t hi;
    int registry_at;
    struct HeroCbStack *next_spare;
} HeroCbStack;

struct HeroCbDoor;

/* One callback entered from C onto a runtime stack, written at the top of
 * its frames there. */
typedef struct HeroCbEntry {
    void *x;
    HeroCbRun run;
    void *ret;   /* the thunk's return address into C, for the question */
    void *frame; /* the thunk's frame record on C's stack */
    struct HeroCbDoor *under; /* the door it is nested under; NULL where it took a stack */
    HeroCbStack *stack;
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
#if defined(HERO_CB_ASAN)
    HeroCbEntry *asan_door; /* the entry whose door's C side lands next */
    void *asan_back;        /* the fake stack the thunk's side takes back */
    bool asan_pending;
#endif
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

/* THE BOUND, TOLD. A stack held is counted at its mapped size against the
 * room's gibibyte (`parts/frame.c`), and the abort names the stacks with the
 * callbacks that hold them (the spec-warden's w1: *"a stack this runtime gave
 * them stay held until the program ends, counted ... against 1 GiB"*). */
static _Noreturn void hero_cb_room_full(void) {
    int64_t left = hero_callbacks_unfinished();
    char tail[320];
    snprintf(tail, sizeof tail,
             "panic: stack exhausted: the room large values, buffers lent to C and the stacks this runtime gives "
             "callbacks C calls take is full, 1 GiB for the whole program, while %lld callback%s C called %s not "
             "returned",
             (long long)left, left == 1 ? "" : "s", left == 1 ? "has" : "have");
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

/* The size a callback entered on C's range `[lo, hi)` takes (`known` false
 * where no range is known), rounded up to a page. */
static size_t hero_cb_size_wanted(bool known, uintptr_t lo, uintptr_t hi) {
    size_t want = HERO_CB_SIZE_UNSEEN;
    if (known) {
        want = hi - lo;
        if (want < HERO_CB_SIZE_FLOOR) want = HERO_CB_SIZE_FLOOR;
    }
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    return (want + page - 1) & ~(page - 1);
}

__attribute__((noinline)) static HeroCbStack *hero_cb_map(HeroCbThread *t, size_t size) {
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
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
    if (!hero_cb_room_try(whole)) hero_cb_room_full();
    char *map = mmap(NULL, whole, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (map == MAP_FAILED) {
        hero_frame_room_free(whole);
        hero_cb_refuse("a callback C called could not be given a stack: the system mapped no memory for it");
    }
    if (mprotect(map, guard, PROT_NONE) != 0 || mprotect(map + whole - guard, guard, PROT_NONE) != 0) {
        munmap(map, whole);
        hero_frame_room_free(whole);
        hero_cb_refuse("a callback C called could not be given a stack: the system placed no guard around it");
    }
    HeroCbStack *s = (HeroCbStack *)(map + whole - guard - page);
    s->map = map;
    s->map_size = whole;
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
 * stack (`hero_cb_on_r`'s last lines, a jump's hook on a stack under it), and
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
        hero_cb_unregister(s);
        munmap(s->map, whole);
        hero_frame_room_free(whole);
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

/* The reserve's refusal, `who` the Heroes name the thunk hands over, told on
 * a runtime stack: told on C's, its own frames (the words' formatting, the
 * stop's write and raise) wrote 851 bytes below the coroutine's stack at
 * `-O2` (lane bpp's first run of it). */
typedef struct {
    const char *who;
    uintptr_t left;
} HeroCbRefusal;

static _Noreturn void hero_cb_reserve_told(void *p, void *unused_ret, void *unused_frame) {
    (void)unused_ret;
    (void)unused_frame;
    const char *who = ((HeroCbRefusal *)p)->who;
    uintptr_t left = ((HeroCbRefusal *)p)->left;
    char said[480];
    if (left == 0) {
        snprintf(said, sizeof said,
                 "panic: stack exhausted: C called back %s below the lowest byte of the stack C was running on (a "
                 "coroutine's stack, `makecontext`'s): C's own frames had already run past it",
                 who != NULL ? who : "a function of this program");
    } else {
        snprintf(said, sizeof said,
                 "panic: stack exhausted: C called back %s with %llu bytes left of the stack C was running on (a "
                 "coroutine's stack, `makecontext`'s, or the thread's own), less than the %llu this runtime keeps "
                 "there for the call and the C calls it makes",
                 who != NULL ? who : "a function of this program", (unsigned long long)left,
                 (unsigned long long)HERO_CB_RESERVE);
    }
    const char *const parts[] = {said};
    hero_signal_stop(parts, 1);
}

/* Where the refusal is told: the thread's alternate signal stack where one
 * stands unused (this runtime's, or the sanitizer's), which needs no call
 * that could take C's stack; else a runtime stack. Mapping one there under
 * the sanitizer took 340 to 524 bytes below the coroutine's stack at
 * `--sanitize -O0`, 3,600 bytes past the check (lane bpp's runs). */
__attribute__((noinline)) static _Noreturn void hero_cb_reserve_refused(const char *who, uintptr_t left) {
    HeroCbRefusal r = {who, left};
    stack_t alt;
    uintptr_t top = 0;
    if (sigaltstack(NULL, &alt) == 0 && (alt.ss_flags & (SS_DISABLE | SS_ONSTACK)) == 0 && alt.ss_size >= ((size_t)16 << 10)) {
        top = (uintptr_t)alt.ss_sp + alt.ss_size;
    } else {
        top = hero_cb_take(&hero_cb_thread, HERO_CB_SIZE_FLOOR)->hi;
    }
    hero_cb_switch(&r, (HeroCbRun)hero_cb_reserve_told, (void *)top);
    __builtin_trap();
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

/* ON THE RUNTIME'S STACK: the entry's bookkeeping, the thunk's body (the
 * question first), and back. */
static void hero_cb_on_r(void *p, void *unused_ret, void *unused_frame) {
    (void)unused_ret;
    (void)unused_frame;
    HeroCbEntry *e = (HeroCbEntry *)p;
    e->c_sp = ((const uintptr_t *)e)[-2];
#if defined(HERO_CB_ASAN)
    __sanitizer_finish_switch_fiber(NULL, &e->c_bottom, &e->c_size);
#endif
    e->prev_current = hero_cb_current;
    hero_cb_current = e;
    if (e->under != NULL) e->under->occupant = e;
    e->run(e->x, e->ret, e->frame);
    hero_cb_current = e->prev_current;
    if (e->under != NULL) {
        if (e->under->occupant == e) e->under->occupant = NULL;
    } else {
        hero_cb_give(&hero_cb_thread, e->stack);
    }
#if defined(HERO_CB_ASAN)
    hero_cb_thread.asan_back = e->fake_c;
    hero_cb_thread.asan_pending = true;
    __sanitizer_start_switch_fiber(NULL, e->c_bottom, e->c_size);
#endif
}

/* THE ENTRY, the thunk's call, on C's stack: where the callback runs is
 * decided here with no frame of the program's yet made, and the switch is a
 * tail call, so while the callback runs C's stack holds the thunk's frame and
 * the switch's 16 bytes. The thunk's return address and frame, which the
 * question asks, are read from the thunk's own frame record. */
void hero_cb_enter(void *x, HeroCbRun run, void *who) {
    void *frame = ((void *const *)__builtin_frame_address(0))[0];
    void *ret = ((void *const *)frame)[1];
    /* A thread this program did not start: the question refuses it on C's
     * stack before any thread-local of this runtime is touched there. */
    if (atomic_load_explicit(&hero_signal_keyed, memory_order_acquire) != 2 ||
        pthread_getspecific(atomic_load_explicit(&hero_signal_key, memory_order_relaxed)) == NULL) {
        run(x, ret, frame);
        return;
    }
    /* A call the signal's delivery made: refused on C's stack, as before. */
    uintptr_t back = (uintptr_t)ret ^ HERO_SIGNAL_MASK;
    uintptr_t plain = atomic_load_explicit(&hero_signal_returns[0], memory_order_acquire);
    if (plain != 0 && (back == plain || back == atomic_load_explicit(&hero_signal_returns[1], memory_order_relaxed) ||
                       back == atomic_load_explicit(&hero_signal_returns[2], memory_order_relaxed) ||
                       back == atomic_load_explicit(&hero_signal_returns[3], memory_order_relaxed))) {
        run(x, ret, frame);
        return;
    }
    HeroCbThread *t = &hero_cb_thread;
    if (t->in_place || hero_cb_current != NULL) {
        t->in_place = false;
        run(x, ret, frame);
        return;
    }
    if (t->retired != NULL) hero_cb_unmap_retired(t);
    /* C's stack: its known range, and the reserve kept on it; below the
     * range a callback nested under a door whose entry knew it is told too. */
    uintptr_t here = (uintptr_t)__builtin_frame_address(0);
    uintptr_t lo = 0, hi = 0;
    bool known = hero_cb_c_range((uintptr_t)frame, &lo, &hi);
    if (known && here - lo < HERO_CB_RESERVE) hero_cb_reserve_refused((const char *)who, here - lo);
    if (!known && t->newest != NULL) {
        HeroCbEntry *o = t->newest->owner;
        if (o->c_lo != 0 && here < o->c_lo && o->c_lo - here <= HERO_STACK_WINDOW) {
            hero_cb_reserve_refused((const char *)who, 0);
        }
    }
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
    e->x = x;
    e->run = run;
    e->ret = ret;
    e->frame = frame;
    e->under = under;
    e->stack = s;
    e->c_sp = 0;
    e->c_lo = known ? lo : 0;
    e->c_hi = known ? hi : 0;
#if defined(HERO_CB_ASAN)
    e->fake_c = NULL;
    __sanitizer_start_switch_fiber(&e->fake_c, (const void *)s->lo, (size_t)((uintptr_t)e - s->lo));
#endif
    __attribute__((musttail)) return hero_cb_switch((void *)e, (HeroCbRun)hero_cb_on_r, (void *)e);
}

/* THE DOOR, opened from a runtime stack (`heroes_runtime.h`'s door per
 * extern): the C call is made by `hero_cb_door_switch` at the address this
 * returns, just below the thunk's frame on the stack C entered the callback
 * on; `x` is the door's record of the call, its first word the one the switch
 * writes its frame's address into. */
void *hero_cb_door_open(HeroCbDoorSpace *space, void *x) {
    HeroCbEntry *e = (HeroCbEntry *)hero_cb_current;
    HeroCbThread *t = &hero_cb_thread;
    HeroCbDoor *d = (HeroCbDoor *)space;
    d->owner = e;
    d->occupant = NULL;
    d->thread = t;
    d->newer = NULL;
    d->older = t->newest;
    if (t->newest != NULL) t->newest->newer = d;
    t->newest = d;
    uintptr_t c_top = e->c_sp & ~(uintptr_t)15;
    d->c_top = c_top;
    d->rec_at = (const uintptr_t *)x;
    *(uintptr_t *)x = 0;
    hero_cb_current = NULL;
#if defined(HERO_CB_ASAN)
    d->fake_r = NULL;
    t->asan_door = e;
    __sanitizer_start_switch_fiber(&d->fake_r, e->c_bottom, e->c_size);
#endif
    return (void *)c_top;
}

void hero_cb_door_close(HeroCbDoorSpace *space) {
    HeroCbDoor *d = (HeroCbDoor *)space;
#if defined(HERO_CB_ASAN)
    __sanitizer_finish_switch_fiber(d->fake_r, NULL, NULL);
#endif
    hero_cb_current = d->owner;
    if (d->occupant != NULL) hero_cb_abandon_under(d);
    hero_cb_unlink(d);
}

#if defined(HERO_CB_ASAN)
/* The door's C side under the sanitizer, landing and leaving. */
void *hero_cb_door_landed(void) {
    HeroCbEntry *e = hero_cb_thread.asan_door;
    __sanitizer_finish_switch_fiber(e->fake_c, &e->r_bottom, &e->r_size);
    return e;
}

void hero_cb_door_leaving(void *p) {
    HeroCbEntry *e = (HeroCbEntry *)p;
    hero_cb_thread.asan_door = e;
    __sanitizer_start_switch_fiber(&e->fake_c, e->r_bottom, e->r_size);
}

void hero_cb_back(void) {
    if (!hero_cb_thread.asan_pending) return;
    hero_cb_thread.asan_pending = false;
    __sanitizer_finish_switch_fiber(hero_cb_thread.asan_back, NULL, NULL);
}
#endif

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
}

/* `parts/spawn.c`: the body the runtime's own thread runs is entered where it
 * is. */
static void hero_cb_in_place_next(void) { hero_cb_thread.in_place = true; }

/* How many runtime stacks the process mapped, for a run's own counts. */
int64_t hero_cb_stacks_count(void) { return atomic_load(&hero_cb_stacks_made); }

#else

/* Every other target: no switch, and the thunk's body runs where it is. */
void hero_cb_enter(void *x, HeroCbRun run, void *who) {
    (void)who;
    void *frame = __builtin_frame_address(1);
    run(x, __builtin_return_address(1), frame);
}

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

static void hero_cb_in_place_next(void) {}

int64_t hero_cb_stacks_count(void) { return 0; }

#if defined(HERO_CB_BACK_CALLED)
void *hero_cb_door_landed(void) { return NULL; }
void hero_cb_door_leaving(void *p) { (void)p; }
void hero_cb_back(void) {}
#endif

#endif
