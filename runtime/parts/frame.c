/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/frame.c — the room of a large value, off its function's frame (defect
 * 2278; panel 233, provisional, author ratification pending), and the one
 * bound it shares with the buffers lent to C (panel 259's R1, provisional,
 * author ratification pending; design.md §1.12).
 *
 * A value of a program's own type larger than the emitter's threshold
 * (`compiler/emit/large_value.hero`, 4,096 bytes as it counts them) is not a
 * local of its function's C frame: the prologue takes its room here, the
 * function's one exit gives it back, and the body names it through a pointer.
 * So no frame holds a record of records megabytes deep, which an 8 MiB stack
 * could not (the other face of defect 2253's frame), and clang's SROA, which
 * splits only what a frame holds, never sees such a value whole (panel 233
 * measured 314 billion instructions and 12.3 GB at `-O2` for a 4 MiB record,
 * 0.44 billion and 12 MB with this room).
 *
 * EVERY TAKE IS A BLOCK OF ITS OWN, GIVEN BACK BY ITS OWN GIVE, in any order
 * and on any thread, and NOTHING HERE IS EVER JUDGED GIVEN BACK BY ITS FRAME'S
 * ADDRESS (panel 259's R1, route E). Until that sitting the room was a stack
 * of its own on each thread, and a C jump over a callback left takes on top
 * of it that nobody gave back, so panel 258's R1 healed it by address: a
 * take, a thunk's entry or a give first gave back every take of a frame below
 * its own on the thread's stack, and step 181a stood a coroutine's takes
 * aside where the runtime could name its stack. An order of addresses is a
 * fact a switch of stacks C makes can falsify, seen or not: a coroutine
 * library's own switch onto memory carved from the thread's stack (one
 * coroutine was enough), Boost.Context 1.92's own switch, and the designs that
 * copy a coroutine's frames out and back in (greenlet's on the thread's stack,
 * Tencent libco's on the heap, one over `makecontext` and `swapcontext` with
 * every switch seen) each put a live frame where the order said *gone*, and
 * the heal handed its room to another frame: 11 printed for a record holding
 * 7 on this Mac, SIGSEGV with nothing said on Linux arm64 and x86-64 (the
 * sitting's cells). A block of its own is right under every one of those
 * switches, since no other block's life is ever read from where its frame
 * stood.
 *
 * WHAT IT COSTS, said. A take C leaves without its give (a jump over a
 * callback, an exception through one, a coroutine nobody resumes) keeps its
 * block until the program ends, seen or not, since nothing here tells a frame
 * left for good from one suspended, and a loop of such leaving ends at the
 * bound below, where panel 258's heal gave the blocks back. And every take and
 * give goes through one lock of the process and the raw `malloc`: at `-O2`
 * about 1,932 instructions more a 32 KB take than the stack of chunks before it
 * (+32%, panel 259's synthesis, `cost_room`), a price of this list and not of
 * the route.
 *
 * The blocks come from the one `malloc` neither counter weighs and go back
 * through its mate (`hero_malloc_raw`, which stops at `out of memory` rather
 * than return NULL, and `hero_free_raw`, both in `parts/alloc.c` where Part
 * 7.13's single point puts every such call), so the leak gate counts what the
 * program owns and not this room. */

/* THE ROOM IS BOUNDED ONCE FOR THE WHOLE PROCESS, AND RUNNING OUT OF IT ABORTS
 * AS RUNNING OUT OF STACK DOES (spec § 9: *running out of stack aborts*).
 * Without a bound a recursion holding a large value would take the heap until
 * the system stopped the process, which on Linux is the OOM killer's SIGKILL
 * with nothing said. One gibibyte for every thread together, counted
 * atomically, a number and not a question asked of the machine, so a program
 * aborts at the same depth everywhere: panel 233's 128 MiB shapes held at most
 * 616 MB in it. Until the critic's second pass of that sitting it was a
 * gibibyte a THREAD, and three runaway threads held 3.29 GB before the first
 * bound fired.
 *
 * AND THE BUFFERS LENT TO C COUNT AGAINST THE SAME GIBIBYTE (panel 259's R1,
 * the coordinator's amendment): every region a buffer or a local is lent from
 * (`parts/lend.c`), by the bytes it maps, its guard page included, from its
 * lend to its give, live and left alike. A lend C leaves without its give is
 * held as a take is, and nothing else bounded those regions: 20,000 jumps over
 * a 4 KiB lend held 209 to 337 MB resident with no end in sight (`lendjump`,
 * the synthesis's run), which a longer loop ends where the system refuses a
 * mapping or, on Linux, by an out-of-memory kill with nothing said. A region
 * given back and kept for the next lend counts no longer. */
#define HERO_FRAME_ROOM ((size_t)1 << 30)

static _Atomic size_t hero_frame_held = 0;

/* WHAT HOLDS THE ROOM, PART BY PART (defect 3056), so its abort names each
 * part holding bytes: the large values standing and their bytes, written
 * under `hero_frame_lock` below, and the regions lent to C and their mapped
 * bytes, written under `parts/lend_aside.c`'s lock; the stacks given
 * callbacks are `parts/cbstack.c`'s own count. Each is written only by its
 * lock's holder, so a load and a store of its own, which cost what a plain
 * variable does, and read with no lock by the abort, which may run while a
 * holder writes: a count a write behind is all it can then say. Until this
 * defect the abort read the stacks' count alone, and a program whose lends
 * filled the room was told *the room large values take off the stack is
 * full*, a cause it did not have (design.md §4.17). */
static _Atomic size_t hero_frame_values_bytes = 0;
static _Atomic int64_t hero_frame_values_count = 0;
static _Atomic size_t hero_frame_lent_bytes = 0;
static _Atomic int64_t hero_frame_lent_count = 0;

/* `by` added to `*at`, by the one thread holding the lock that guards it. */
static void hero_frame_part_add(_Atomic size_t *at, _Atomic int64_t *count, size_t by, int64_t regions) {
    atomic_store_explicit(at, atomic_load_explicit(at, memory_order_relaxed) + by, memory_order_relaxed);
    atomic_store_explicit(count, atomic_load_explicit(count, memory_order_relaxed) + regions, memory_order_relaxed);
}

static void hero_frame_part_take(_Atomic size_t *at, _Atomic int64_t *count, size_t by, int64_t regions) {
    atomic_store_explicit(at, atomic_load_explicit(at, memory_order_relaxed) - by, memory_order_relaxed);
    atomic_store_explicit(count, atomic_load_explicit(count, memory_order_relaxed) - regions, memory_order_relaxed);
}

/* What asked the room when it was full: a large value's prologue, a buffer or
 * a local lent to C, a stack for a callback C called (`parts/cbstack.c`). */
#define HERO_ROOM_ASK_VALUE 0
#define HERO_ROOM_ASK_BUFFER 1
#define HERO_ROOM_ASK_LOCAL 2
#define HERO_ROOM_ASK_STACK 3

/* The lends' and the large values' parts of the room where each holds bytes,
 * then what asked and how many bytes, into `out`, each `, ...`. The stacks'
 * part is said before these by each abort itself, in the words panel 263's
 * R13 item 5 gave it. */
static void hero_frame_room_parts(char *out, size_t size, int asker, size_t asked) {
    size_t lent = atomic_load_explicit(&hero_frame_lent_bytes, memory_order_relaxed);
    int64_t lends = atomic_load_explicit(&hero_frame_lent_count, memory_order_relaxed);
    size_t values = atomic_load_explicit(&hero_frame_values_bytes, memory_order_relaxed);
    int64_t standing = atomic_load_explicit(&hero_frame_values_count, memory_order_relaxed);
    size_t at = 0;
    out[0] = '\0';
    if (lent > 0 && lends > 0) {
        int put = snprintf(out, size, ", %lld buffer%s lent to C holding %llu bytes of it", (long long)lends,
                           lends == 1 ? "" : "s", (unsigned long long)lent);
        if (put > 0) at = (size_t)put < size ? (size_t)put : size - 1;
    }
    if (values > 0 && standing > 0) {
        int put = snprintf(out + at, size - at, ", %lld large value%s holding %llu bytes of it", (long long)standing,
                           standing == 1 ? "" : "s", (unsigned long long)values);
        if (put > 0) at += (size_t)put < size - at ? (size_t)put : size - at - 1;
    }
    const char *who = asker == HERO_ROOM_ASK_BUFFER ? "a buffer lent to C"
                      : asker == HERO_ROOM_ASK_LOCAL ? "a local lent to C"
                      : asker == HERO_ROOM_ASK_STACK ? "a stack for a callback C called"
                                                     : "a large value";
    snprintf(out + at, size - at, ", and %s asked for %llu bytes of it", who, (unsigned long long)asked);
}

/* THE MESSAGE OPENS AS THE STACK GUARD'S DOES AND SAYS WHICH ROOM RAN OUT:
 * `panic: stack exhausted in <module.function>`, the function whose prologue
 * asked or that lent, named as the guard names one where the platform's guard
 * names any (`parts/stack.c`, POSIX by `hero_stack_symbol` on the return
 * address, a generic instance's `static` copy included since defect 2371,
 * Windows the first sentence alone), then that the room large values take off
 * the stack is full, since the stack itself may be nearly empty. One thread
 * tells it, through the guard's own flag (`hero_stack_tell_first`, defect
 * 2287): a second that runs out while the first is telling, of its room or of
 * its stack, waits for the process to end, so two messages never interleave.
 *
 * AND HOW MANY CALLBACKS C CALLED HAVE NOT RETURNED, where any have not (panel
 * 259's R2, provisional, author ratification pending; the end spec § 13
 * promises such a program): what C left without its give stays held, so a room
 * full while callbacks stand unreturned is the one a reader looks into, and the
 * count is the fact this runtime has. It was 1,261 at the abort of the
 * sitting's `asm_jump`, a jump nothing sees, and 2,047 at its blind q5 and q6,
 * a coroutine left for good and a seen `longjmp` (one run each). The count is
 * `parts/callback.c`'s, the whole program's, every thread's, running or ended,
 * read with no lock, so it is read here under the lend regions' lock without
 * a wait (until defect 2854, 2026-11-26, the calling thread's and
 * the ended threads' alone, so another thread still running left its
 * callbacks out of the number); and the words name no cause of it, since a
 * jump, an exception and a coroutine nobody resumes each leave one. A callback
 * whose frames this runtime's unwind left is one of them (panel 258's R2,
 * `parts/unwind.c`): its room stays held, as spec § 13 says, and it never
 * returned. Where none is unreturned, the room's words alone. */
/* `parts/cbstack.c`, included later: what route (b'')'s stacks hold of the
 * room, and how many there are. */
static size_t hero_cb_room_held(void);
static int64_t hero_cb_room_stacks(void);
/* And whether `bytes` of a full room are held after all, once what no callback needs is out of its count (defects 3474
 * and 3505). */
static bool hero_cb_make_room(size_t bytes);

/* THE ROOM'S WORDS NAME WHAT HOLDS IT (panel 263's R13 item 5, the spec-warden's
 * third finding): wherever a stack this runtime gives callbacks holds bytes of
 * the room, the abort says so and says how many, since those stacks held up to
 * 43.8% of the room in one of the signal guard's cases while the words named
 * large values alone, a cause the program did not have (design.md §4.17).
 *
 * AND WHEREVER ANYTHING BUT A LARGE VALUE HOLDS IT OR ASKS IT (defect 3056):
 * the room's whole name, then each part holding bytes, the stacks first in
 * R13's words, then the buffers lent to C and the large values, and last what
 * asked and how much (`hero_frame_room_parts`). Until then a lend that filled
 * the room, one lend of 1,100,000,000 bytes or many of several threads, was
 * told *the room large values take off the stack is full*, wherever no stack
 * held any of it. The short words stay where large values alone hold the room
 * and one asks it: then they name the one cause there is. `asker` is a
 * `HERO_ROOM_ASK_*`, `asked` its bytes. */
static _Noreturn void hero_frame_exhausted(void *caller, int asker, size_t asked) {
    int64_t left = hero_callbacks_unreturned();
    size_t stacks_held = hero_cb_room_held();
    int64_t stacks = hero_cb_room_stacks();
    int whole = stacks_held > 0 || asker != HERO_ROOM_ASK_VALUE ||
                atomic_load_explicit(&hero_frame_lent_bytes, memory_order_relaxed) > 0;
    /* The callbacks first, then the stacks' bytes, which a page's size moves
     * from one platform to another, then the lends' and the values'. */
    const char *what = whole ? "the room large values, buffers lent to C and the stacks this runtime gives "
                               "callbacks C calls take is full, 1 GiB for the whole program"
                             : "the room large values take off the stack is full, 1 GiB for the whole program";
    char held[384];
    held[0] = '\0';
    if (stacks_held > 0) {
        snprintf(held, sizeof held, ", %lld stack%s this runtime gave callbacks holding %llu bytes of it",
                 (long long)stacks, stacks == 1 ? "" : "s", (unsigned long long)stacks_held);
    }
    if (whole) {
        size_t at = strlen(held);
        hero_frame_room_parts(held + at, sizeof held - at, asker, asked);
    }
    char tail[128];
    if (left > 0) {
        snprintf(tail, sizeof tail, ", while %lld callback%s C called %s not returned", (long long)left,
                 left == 1 ? "" : "s", left == 1 ? "has" : "have");
    } else {
        tail[0] = '\0';
    }
    hero_report_begin();
#if !defined(_WIN32)
    hero_stack_tell_first();
    const char *who = caller != NULL ? hero_stack_symbol((uintptr_t)caller) : NULL;
    hero_stack_say("panic: stack exhausted");
    if (hero_stack_is_heroes(who)) {
        hero_stack_say(" in ");
        hero_stack_say_heroes_name(who);
    }
    hero_stack_say(": ");
    hero_stack_say(what);
    hero_stack_say(tail);
    hero_stack_say(held);
    hero_stack_say("\n");
    hero_abort();
#else
    (void)caller;
    char msg[768];
    snprintf(msg, sizeof msg, "stack exhausted: %s%s%s", what, tail, held);
    hero_panic(msg);
#endif
}

/* `bytes` more held against the bound where they fit it; where they do not,
 * nothing is held, not even for a moment. Added first and taken back, the bytes
 * of an ask that failed stood in the count until the thread that made it ran
 * again, and another's, which fitted, was refused by them (found in reading,
 * defect 3505's round: three threads that each asked 32 KiB, beside one whose
 * stacks held the room but for 48 KiB, this Mac). */
static bool hero_frame_room_try(size_t bytes) {
    size_t held = atomic_load_explicit(&hero_frame_held, memory_order_relaxed);
    while (held <= HERO_FRAME_ROOM && bytes <= HERO_FRAME_ROOM - held) {
        if (atomic_compare_exchange_weak(&hero_frame_held, &held, held + bytes)) return true;
    }
    return false;
}

/* `bytes` more held against the bound, or the abort, `caller` naming the
 * function that asked and `asker` what it asked for (a `HERO_ROOM_ASK_*`);
 * and `bytes` given back. */
static void hero_frame_room_hold(size_t bytes, void *caller, int asker) {
    if (hero_frame_room_try(bytes)) return;
    if (bytes <= HERO_FRAME_ROOM && hero_cb_make_room(bytes)) return;
    hero_frame_exhausted(caller, asker, bytes);
}

static void hero_frame_room_free(size_t bytes) { atomic_fetch_sub(&hero_frame_held, bytes); }

/* THE LOCK OF THE BLOCKS AND OF THE LEND REGIONS' RECORDS. A block may be
 * given back on another thread than took it, a coroutine resumed there, and so
 * may a region (`parts/lend_aside.c`), so both are the process's, under one
 * lock each. */
#if defined(_WIN32)
typedef SRWLOCK hero_aside_mutex;
#define HERO_ASIDE_LOCK_INIT SRWLOCK_INIT
static void hero_aside_take(hero_aside_mutex *m) { AcquireSRWLockExclusive(m); }
static void hero_aside_drop(hero_aside_mutex *m) { ReleaseSRWLockExclusive(m); }
#else
typedef pthread_mutex_t hero_aside_mutex;
#define HERO_ASIDE_LOCK_INIT PTHREAD_MUTEX_INITIALIZER
static void hero_aside_take(hero_aside_mutex *m) { pthread_mutex_lock(m); }
static void hero_aside_drop(hero_aside_mutex *m) { pthread_mutex_unlock(m); }
#endif

/* One block's header. `newer` and `older` link every block standing, the
 * newest first, under the lock; `need` is what it holds against the bound. */
typedef struct HeroFrameBlock {
    struct HeroFrameBlock *newer;
    struct HeroFrameBlock *older;
    size_t need;
} HeroFrameBlock;

#define HERO_FRAME_HEADER ((sizeof(HeroFrameBlock) + 15) & ~(size_t)15)

static hero_aside_mutex hero_frame_lock = HERO_ASIDE_LOCK_INIT;
static HeroFrameBlock *hero_frame_newest = NULL;

static _Noreturn void hero_frame_unknown(void) {
    hero_panic("internal error: a large value's room was given back that this runtime never handed out, or "
               "handed back already (compiler bug)");
}

/* The function taking the room is named where the bound stops it, read from
 * where this was called, so this is never inlined. */
__attribute__((noinline)) void *hero_frame_take(size_t bytes) {
    void *caller = __builtin_return_address(0);
    if (bytes > HERO_FRAME_ROOM) hero_frame_exhausted(caller, HERO_ROOM_ASK_VALUE, bytes);
    size_t need = (bytes + 15) & ~(size_t)15;
    hero_frame_room_hold(need, caller, HERO_ROOM_ASK_VALUE);
    HeroFrameBlock *b = (HeroFrameBlock *)hero_malloc_raw(HERO_FRAME_HEADER + need);
    b->need = need;
    b->newer = NULL;
    hero_aside_take(&hero_frame_lock);
    b->older = hero_frame_newest;
    if (b->older != NULL) b->older->newer = b;
    hero_frame_newest = b;
    hero_frame_part_add(&hero_frame_values_bytes, &hero_frame_values_count, need, 1);
    hero_aside_drop(&hero_frame_lock);
    return (char *)b + HERO_FRAME_HEADER;
}

/* The give of `p`: its block found in the list by the address it handed out
 * before a byte of the block is read, so a wrong pointer is the compiler's
 * error told and never a header read from where nothing was taken. The search
 * is as long as the blocks standing newer than `p`, every thread's, and a
 * function gives back at its exit what it took last, so the common case is the
 * first block it reads. */
void hero_frame_give(void *p) {
    hero_aside_take(&hero_frame_lock);
    HeroFrameBlock *b = hero_frame_newest;
    while (b != NULL && (char *)b + HERO_FRAME_HEADER != (char *)p) b = b->older;
    if (b == NULL) {
        hero_aside_drop(&hero_frame_lock);
        hero_frame_unknown();
    }
    if (b->newer != NULL) b->newer->older = b->older;
    else hero_frame_newest = b->older;
    if (b->older != NULL) b->older->newer = b->newer;
    hero_frame_part_take(&hero_frame_values_bytes, &hero_frame_values_count, b->need, 1);
    hero_aside_drop(&hero_frame_lock);
    hero_frame_room_free(b->need);
    hero_free_raw(b);
}

/* The same, for `__attribute__((__cleanup__))`, which hands the address of
 * the pointer and runs after a `return` has copied its value: a function that
 * returns a group's record out of this room by C's convention gives its
 * regions back through here (`compiler/emit/large_value.hero`'s
 * `taken_to_exit`, defect 2316). Given back before the `return`, the block
 * the value stood in would be freed before the return's copy read it. */
void hero_frame_give_at(void *slot) {
    hero_frame_give(*(void **)slot);
}
