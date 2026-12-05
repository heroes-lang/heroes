/* Releasing a deep value without a deep C stack (panel 070, provisional
 * 2026-08-16; design.md §1.12).
 *
 * THE DEFECT. Releasing a `record Node { children: [Node] }` chain recursed once
 * per level — `hero_array_decref` -> the element's `drop` -> the generated
 * `Node_release` -> `hero_array_decref` — and ran out of C stack. Measured on the
 * unmodified runtime, Darwin arm64, 8 MB main thread: **exit 139 at depth 74642
 * (-O0) and at 174003 (-O2), silently**. No diagnostic, no message, no line.
 * That is the one outcome design.md §1.12 names as forbidden, reachable from
 * nine lines of Heroes.
 *
 * `-O2` IS NOT A FIX AND NEVER COULD HAVE BEEN, which the sitting had to measure
 * because the brief claimed otherwise. The recursion depth is identical at both
 * levels — 20001 at depth 20000, clang eliminates zero calls — and only the frame
 * shrinks as the generated functions inline. The call is inside a `for` loop and
 * is followed by `hero_release_block`, so it is not in tail position: no C
 * compiler is permitted to turn it into a jump.
 *
 * THE FIX NEEDS NO STORAGE, and that is what makes it affordable in a release
 * path. A block whose refcount has reached zero is doomed, so its `refcount`
 * field is dead — the link lives there. `HeroArrayHeader` and `HeroMapHeader`
 * both open with `int64_t refcount`, so both can be threaded the same way.
 * Layout is unchanged and `HERO_RUNTIME_ABI` does not move: CLAUDE.md §7 makes
 * the stamp a *declaration* stamp, and no declaration changes here. What catches
 * the behaviour change is the cache key, which hashes every file under
 * `runtime/`.
 *
 * WHAT THIS DOES NOT COVER, stated rather than left to be discovered: `==` and
 * `hash` still recurse, and still crash — measured at depth 52043, which is
 * *lower* than the drop path this repairs. They cannot be fixed the same way: a
 * generated `_eq` compares one field and then descends, so deferring the descent
 * means resuming in the middle of a function, which is a continuation. Panel 070's
 * compiler-engineer vetoed that on design.md §1.7's ceiling — it lands in the
 * emitter and the Heroes port must then reproduce it — and the alternative it
 * approved, a stack-remaining probe, took a veto from the ffi-pragmatist on
 * portability it could not verify. The hole is on `DECIDE.md` and is live.
 *
 * `_Thread_local` FROM THE START. Panel 070's ffi-pragmatist made this a
 * condition for `hero_spawn`: two threads releasing concurrently would splice
 * each other's lists and free the wrong blocks, which is the §1.12 class this
 * file exists to close. There are no threads today, so process-globals would be
 * correct today and wrong on the day a queued item was missed. C11 has the
 * keyword; using it now costs nothing and removes the deadline. */

/* TWO LISTS AND ONE FLAG, and the alternative was a defect I wrote and caught
 * before it ran. The obvious shape is one list with a tag saying which kind of
 * header each entry is — and there is nowhere to put the tag. `refcount` holds
 * the link; the next field is `len`, and `len` is exactly what the walk needs to
 * know how many elements to release. Storing a tag there destroys the block on
 * the way to freeing it.
 *
 * So: one list per header kind, each threaded through its own dead `refcount`,
 * and **one shared `running` flag**. The flag is what prevents the recursion —
 * whichever entry point is first becomes the driver and every nested release
 * defers to it, whatever kind it is — and the driver drains both lists until both
 * are empty, so an alternating `[{i64: [T]}]` chain unwinds iteratively. Two
 * flags would not have worked: an array reached from inside a map would find the
 * array flag lowered and recurse.
 *
 * ONE THREAD-LOCAL HOLDING THE THREE (defect 3153), so a step reaches all of
 * them through one lookup of the thread's storage, which Darwin makes a call
 * at every level: the step below is the allocator's bracket and the lists in
 * one, and three thread-locals cost the drop of an array two more of those
 * calls than one does. */
typedef struct {
    HeroArrayHeader *arrays;
    HeroMapHeader *maps;
    bool running;
} HeroDropLists;

static _Thread_local HeroDropLists hero_drop = {NULL, NULL, false};

_Static_assert(sizeof(void *) <= sizeof(HeroRefcount),
               "the pending link is stored in a doomed block's dead refcount field");

/* `memcpy` rather than a cast: a pointer parked in an `int64_t` through a cast is
 * `-Wstrict-aliasing` territory, and `FLAGS` carries `-Werror` on more than one
 * aliasing warning. Every compiler folds it to a store.
 *
 * AND IT STAYS A `memcpy` NOW THAT THE FIELD IS `_Atomic` (M-isolated-threads
 * step 3), which is worth a sentence because it looks like exactly the mistake
 * this project spends tokens to avoid: a plain byte-copy into an atomic object.
 * It is not one, and the reason is what a block on these lists IS. A block
 * reaches here only when its count went to zero, which means the thread holding
 * this list holds the last reference to it — no other thread has a pointer to
 * hand, so there is no second party for an atomic to order against. The field is
 * not a count any more at that point; it is scratch space in a block on its way
 * out, and the two lists and their flag are `_Thread_local` so the scratch is
 * this thread's.
 * An atomic store here would order this thread against itself and buy nothing.
 * The assert above is what keeps the space wide enough for the pointer.
 *
 * EVERY STEP ON THE LISTS IS INSIDE THE ALLOCATOR'S BRACKET (defect 3153,
 * panel 247's R2). The lists and their flag are the thread's own, and a plain
 * load and store is all a step needs while the thread runs alone; it does not
 * run alone where a signal handler interrupts it, and a Heroes function a
 * handler reaches drops its values through these same lists. A handler
 * installed by a raw system call, which no route of the runtime sees begin
 * (`parts/sigguard.c`'s WHAT IT DOES NOT SEE), dropped an array while `main`
 * stood between a push's read of the head and its write: the handler's block
 * was linked in, `main`'s write put the old head back over it, and the block
 * was given back by nobody, so the exit's leak gate told a wrong program *a
 * missing decref — this is a compiler bug*, false of it (1 run of 40 at
 * `-O0`, `-O2` and `--sanitize` on this Mac, one send a run; every false
 * run's one landing, read by a scratch runtime, inside `main`'s push). A pop
 * has the same window, and so does the drain's last look, which finds both
 * lists empty and lowers the flag: a push between the two stays on a list no
 * drain will read.
 *
 * So a drop's first step (its block handed to the list where a drain stands,
 * the flag raised where none does) and the drain's step (the next array, else
 * the next map, else the flag lowered) each run between `hero_alloc_enter`
 * and `hero_alloc_leave` (`parts/alloc.c`), and a handler's drop that meets
 * one stops the program by name in the guard's words before its block is
 * linked in; a jump out of a handler that interrupted one is stopped the same
 * way (`hero_alloc_interrupted`, panel 258's R1). A step holds loads, a
 * `memcpy` into a doomed block's dead count and stores, and calls nothing, so
 * it is never inside another of the allocator's brackets: a release's
 * contents and its block's `free` run after the step, outside it. A handler
 * that drops a value while the thread stands between two steps links its
 * block in whole, and the drain gives it back. */

/* A drop's first step, for an array whose count went to zero: where a drain
 * stands on this thread, `a` is handed to its list and the answer is true;
 * where none does, the flag is raised, the caller drives the drain
 * (`hero_drop_drain_from_array`), and the answer is false. */
static inline __attribute__((always_inline)) bool hero_drop_defer_array(HeroArrayHeader *a) {
    HeroDropLists *lists = &hero_drop;
    volatile sig_atomic_t *inside = hero_alloc_enter();
    bool deferred = lists->running;
    if (deferred) {
        HeroArrayHeader *next = lists->arrays;
        memcpy(&a->refcount, &next, sizeof next);
        lists->arrays = a;
    } else {
        lists->running = true;
    }
    hero_alloc_leave(inside);
    return deferred;
}

/* The same, for a map (`hero_drop_drain_from_map`). */
static inline __attribute__((always_inline)) bool hero_drop_defer_map(HeroMapHeader *m) {
    HeroDropLists *lists = &hero_drop;
    volatile sig_atomic_t *inside = hero_alloc_enter();
    bool deferred = lists->running;
    if (deferred) {
        HeroMapHeader *next = lists->maps;
        memcpy(&m->refcount, &next, sizeof next);
        lists->maps = m;
    } else {
        lists->running = true;
    }
    hero_alloc_leave(inside);
    return deferred;
}

/* The drain's step, in one bracket: the next array into `*a`, else the next
 * map into `*m`, else, both lists empty, the flag lowered, so the drop that
 * comes next on this thread drives a drain of its own. */
static inline __attribute__((always_inline)) void hero_drop_step(HeroArrayHeader **a, HeroMapHeader **m) {
    HeroDropLists *lists = &hero_drop;
    volatile sig_atomic_t *inside = hero_alloc_enter();
    HeroArrayHeader *array = lists->arrays;
    HeroMapHeader *map = NULL;
    if (array != NULL) {
        HeroArrayHeader *next;
        memcpy(&next, &array->refcount, sizeof next);
        lists->arrays = next;
    } else {
        map = lists->maps;
        if (map != NULL) {
            HeroMapHeader *next;
            memcpy(&next, &map->refcount, sizeof next);
            lists->maps = next;
        } else {
            lists->running = false;
        }
    }
    hero_alloc_leave(inside);
    *a = array;
    *m = map;
}

/* The two walks, defined where each container's internals are — `array.c` and
 * `map.c` — and forward-declared here because this file is included before both.
 * One translation unit, so a forward declaration is all it takes.
 *
 * Each releases what its block HOLDS and then the block, and neither recurses:
 * anything they release that is itself a container finds the flag raised and
 * hands its block to a list instead. */
static void hero_array_release_contents(HeroArrayHeader *a);
static void hero_map_release_contents(HeroMapHeader *m);

/* Drain both lists until both are empty, and lower the flag the driver
 * raised: the step that finds both empty lowers it (above).
 *
 * **Both, and re-checked after each**, because releasing an array's elements can
 * add maps and releasing a map's entries can add arrays. A single pass over one
 * list and then the other would leave whatever the second pass produced for the
 * first — which is the alternating case this file exists for, arriving as a leak
 * rather than as a crash and therefore quieter than the defect it replaces. */
static void hero_drop_drain(void) {
    for (;;) {
        HeroArrayHeader *a;
        HeroMapHeader *m;
        hero_drop_step(&a, &m);
        if (a != NULL) {
            hero_array_release_contents(a);
            continue;
        }
        if (m != NULL) {
            hero_map_release_contents(m);
            continue;
        }
        return;
    }
}

static void hero_drop_drain_from_array(HeroArrayHeader *a) {
    hero_array_release_contents(a);
    hero_drop_drain();
}

static void hero_drop_drain_from_map(HeroMapHeader *m) {
    hero_map_release_contents(m);
    hero_drop_drain();
}
