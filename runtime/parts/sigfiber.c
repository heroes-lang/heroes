/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sigfiber.c — under AddressSanitizer, the stack every switch and jump
 * this runtime sees lands on, told to the sanitizer, and the switches a
 * program's C tells it itself seen (defect 2896, route (a'), decided
 * 2026-11-28 by the batch's default; design.md §1.12). On both routes, after
 * `parts/rebind_image.c`: the wrappers of `parts/sigjump_save.c`,
 * `parts/sigjump_make.c` and `parts/rebind_jump.c` call it, declared there.
 * Without the sanitizer nothing is told, and one thing here stands in every
 * build: a jump of the setjmp family leaves for the stack it lands on before
 * the C library gives the mask back (`hero_fiber_leap`, defect 3248).
 *
 * WHY. Clang's instrumentation calls `__asan_handle_no_return` before every
 * call of a function that does not return, a program's own `longjmp`
 * included, and the sanitizer then clears the shadow from the stack pointer
 * to the top of the stack it believes the thread runs on. A coroutine's
 * stack, which nothing told it of, is not that stack: the sanitizer clears
 * nothing and writes *WARNING: ASan is ignoring requested
 * __asan_handle_no_return ... False positive error reports may follow* into
 * a correct program's stderr (`kp_1`, `hj`: a coroutine on a heap stack
 * leaving its own frames by a jump). No rewrite of the runtime's stands
 * between that call and the program.
 *
 * WHAT IS TOLD. At each switch and jump the runtime's wrappers see,
 * `swapcontext` (its target, then its own frame's stack once it returns),
 * `setcontext` (and its own frame's again where it returns, refused), the
 * jumps of the setjmp family and a coroutine's end (`hero_ctx_end`,
 * `hero_rebind_ctx_ended`), the stack the target lies on, as rule 4 reads it
 * (`hero_sig_target_range`): a range `makecontext` was handed while it may
 * hold a coroutine's frames, a stack of the runtime's own a callback runs on
 * (`parts/cbstack.c`), the thread's own stack as the sanitizer itself knew it,
 * the alternate stack, this thread's or the one a handler still standing began
 * on, whose thread may be another (`hero_handler_alternate`, defect 3539); and
 * where the target's stack is unknown, the thread's own, which is what the
 * sanitizer believed before this file. It is told as
 * `__sanitizer_start_switch_fiber` and `__sanitizer_finish_switch_fiber` back
 * to back, every signal blocked between them (a handler's own switch told
 * between the two is a start inside a start, which the sanitizer stops the
 * process for), the thread's fake frames kept as they were; a stack told last
 * is not told again. At the program's end the thread's own stack is told again
 * (`hero_fiber_at_exit`), so LeakSanitizer, which scans the stack it was told
 * last (by the sanitizer's design, as this lane read it, unrun apart), scans
 * the one holding the program's frames: a coroutine ending the program by
 * `exit` on its own heap stack read no leak in Linux arm64
 * (`run/fixedbugs-2896-a-coroutine-...-ends-the-program-there-...`).
 *
 * THE PROGRAM'S OWN SWITCHES. A coroutine library tells the sanitizer of its
 * own fibres, as the sanitizer asks of any C program, by the same two calls,
 * around its `swapcontext`; the runtime's pair inside the program's is a
 * second start, *ERROR: starting fiber switch while in fiber switch*, exit 1
 * (13 cases of the `coroutine` family, lane sig-family-3's measurement), and
 * the sanitizer offers no call that says a switch is open. So the runtime
 * stands between the program and the two calls as it stands between the
 * program and `swapcontext`: on Darwin a rewritten slot (`rebind_image.c`'s
 * table, every image this route rewrites), on Linux the link's
 * `--wrap=__sanitizer_start_switch_fiber` and its twin (`cli/link_flags.hero`,
 * `sanitized_words`), the sanitizer's runtime being linked whole into the
 * executable there, where a definition of the runtime's would be a second
 * one. The runtime's own calls of them (the door's, `parts/cbstack.c`) reach
 * the same wrappers. A switch the program begins marks the thread
 * (`fiber_open`) until it finishes, and the runtime tells nothing meanwhile;
 * the stack it told is the runtime's last told from then on.
 *
 * WHAT IT DOES NOT REACH, said: a switch or a jump the runtime never sees (an
 * inline `__builtin_longjmp`, the program's own assembly), after which the
 * sanitizer keeps the stack told last until the next one it sees, or the
 * next callback C calls, whose entry tells the stack C called it on
 * (`parts/cbstack.c`'s `hero_cb_d_landed`, defect d-lane-sigdoor-1); on Linux,
 * a shared library's own call of the two, which binds the sanitizer's
 * definition in the executable directly, a call through a pointer `dlsym`
 * gave (`parts/siglookup.c` answers the C library's names alone), and a link
 * without the two words (the runtime then calls the sanitizer's own and sees
 * no switch of the program's: a pair of the program's around a switch the
 * runtime tells is a start inside a start, as before this file); a stack
 * nobody told the runtime of, which is told as the thread's own; and a thread
 * that ends while the sanitizer holds a coroutine's stack for it, whose own
 * stack's shadow the sanitizer then leaves as it was (that it clears a new
 * thread's whole stack as the thread begins, so nothing stale is read there,
 * is the sanitizer's design as this lane read it: unrun). */

#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)

/* The thread's record and the stack a stack pointer lies on, rule 4's
 * reading, on each route; the leap asks them in every build. */
#if defined(HERO_SIG_WRAPS)
#define HERO_FIBER_OWN() hero_sig_own()
#define HERO_FIBER_STACK(own, t, lo, hi) hero_sig_target_range(own, t, lo, hi)
#else
#define HERO_FIBER_OWN() hero_rebind_own()
#define HERO_FIBER_STACK(own, t, lo, hi) hero_rebind_target_range(own, t, lo, hi)
#endif

#if defined(HERO_SIG_ASAN)

typedef void (*hero_fiber_start_fn)(void **, const void *, size_t);
typedef void (*hero_fiber_finish_fn)(void *, const void **, size_t *);

#if defined(HERO_SIG_WRAPS)
/* The sanitizer's own two, where the link wraps them (`__real_` names the
 * sanitizer's definition then), or NULL where it does not, and then the names
 * themselves reach the sanitizer's own. */
extern void __real___sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size)
    __attribute__((weak));
extern void __real___sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old)
    __attribute__((weak));
void __sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size);
void __sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old);

static hero_fiber_start_fn hero_fiber_real_start(void) {
    return __real___sanitizer_start_switch_fiber != NULL ? __real___sanitizer_start_switch_fiber
                                                         : __sanitizer_start_switch_fiber;
}

static hero_fiber_finish_fn hero_fiber_real_finish(void) {
    return __real___sanitizer_finish_switch_fiber != NULL ? __real___sanitizer_finish_switch_fiber
                                                          : __sanitizer_finish_switch_fiber;
}
#else
/* The sanitizer's own two, taken before `main` by the C library's `dlsym`,
 * before any slot is rewritten (`hero_fiber_found`, called from
 * `hero_rebind_start`). */
static _Atomic(hero_fiber_start_fn) hero_fiber_start_real = NULL;
static _Atomic(hero_fiber_finish_fn) hero_fiber_finish_real = NULL;

static void hero_fiber_found(void) {
    atomic_store(&hero_fiber_start_real, (hero_fiber_start_fn)dlsym(RTLD_DEFAULT, "__sanitizer_start_switch_fiber"));
    atomic_store(&hero_fiber_finish_real, (hero_fiber_finish_fn)dlsym(RTLD_DEFAULT, "__sanitizer_finish_switch_fiber"));
}

static hero_fiber_start_fn hero_fiber_real_start(void) {
    return atomic_load_explicit(&hero_fiber_start_real, memory_order_relaxed);
}

static hero_fiber_finish_fn hero_fiber_real_finish(void) {
    return atomic_load_explicit(&hero_fiber_finish_real, memory_order_relaxed);
}
#endif

/* THE FAKE STACKS A JUMP OUT OF CALLBACKS LEAVES (defect d-lane-route-sig2-3).
 * Where use-after-return detection is on (Linux's default; Darwin's sanitizer
 * leaves it off unless `ASAN_OPTIONS` asks), the sanitizer keeps one fake
 * stack current for the thread, which every instrumented frame takes its
 * locals from, made at the first frame that asks; a told switch hands it on
 * (`__sanitizer_start_switch_fiber` keeps it where it is given a place, and
 * destroys it where it is given none; `__sanitizer_finish_switch_fiber`
 * installs the one it is handed). A callback's runtime stack takes one of
 * its own, and its entry keeps C's (`parts/cbstack.c`, `fake_c`), so where a
 * jump out of a handler leaves the callback for C's stack, the fake stack
 * current at the jump is the runtime stack's, and handed on, as every told
 * switch was until this defect, C's stack took it and C's own was kept by
 * nothing: one fake stack lost a jump, never unmapped (Linux arm64
 * `--sanitize`, the watchdog on each of four threads: the address space grew
 * by 67 GiB over 8,000 jumps). And the sanitizer marks a fake stack being made
 * by the value 1 where its pointer stands; an alarm taken while the runtime
 * stack's was made, its jump handed the 1 on, the making abandoned, and the
 * thread's end destroyed the 1 as a fake stack (*SEGV on unknown address
 * 0x000000000059* in `__asan::FakeStack::Destroy`; 816 to 984 tells a run
 * carried one, this lane's count) or, on x86-64, its next frame took locals
 * from it (`__asan_stack_malloc_1`, the CI's Linux x86-64 leg). So: the jump's
 * hook (`hero_cb_jumped`) owes, before the jump, the fake stack the stack it
 * lands on had and the one current at the jump where the callback it
 * abandons owned it (`hero_fiber_owe`); the telling of the landing gives the
 * first back and dooms the second (`hero_fiber_tell`), destroyed once nothing
 * of the jump returns (`hero_fiber_settle`); the abandoned callbacks' others,
 * current nowhere, the hook destroys at once (`hero_fiber_drop`); a 1 is
 * never handed on; and the runtime's own stacks take theirs where they are
 * told, every signal held (`hero_cb_r_to`, `hero_cb_claimed`), so no handler
 * interrupts their making. */

/* A fake stack nothing will run on again and current nowhere, destroyed: made
 * current by a switch told back to back, dropped by one that keeps nothing,
 * and the one current before given back, the stack the sanitizer names left as
 * it was (the first finish says it); every signal held from the first call to
 * the last. The current one is never destroyed here, nor NULL, nor a 1, nor
 * anything inside a switch of the program's own. No frame of its own: the
 * fake stacks it hands about are those an instrumented frame takes from. */
__attribute__((no_sanitize("address"))) static void hero_fiber_drop(HeroSignalStack *own, void *fake) {
    if (own == NULL || own->fiber_open || (uintptr_t)fake <= 1) return;
    hero_fiber_start_fn start = hero_fiber_real_start();
    hero_fiber_finish_fn finish = hero_fiber_real_finish();
    if (start == NULL || finish == NULL) return;
    sigset_t all, was;
    sigfillset(&all);
    if (pthread_sigmask(SIG_SETMASK, &all, &was) != 0) return;
    void *cur = NULL;
    const void *lo = NULL;
    size_t size = 0;
    start(&cur, (const void *)own->fiber_lo, (size_t)(own->fiber_hi - own->fiber_lo));
    if (cur == fake) {
        finish(cur, NULL, NULL);
    } else {
        finish(fake, &lo, &size);
        start(NULL, lo, size);
        finish((uintptr_t)cur <= 1 ? NULL : cur, NULL, NULL);
    }
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* The fake stack a landing left current nowhere (`fiber_doomed`), destroyed:
 * called where no frame the jump left will return, or once a later switch or
 * callback begins; kept while a switch of the program's own is open. */
__attribute__((no_sanitize("address"))) static void hero_fiber_settle(HeroSignalStack *own) {
    if (own == NULL || own->fiber_doomed == NULL || own->fiber_open) return;
    void *f = own->fiber_doomed;
    own->fiber_doomed = NULL;
    hero_fiber_drop(own, f);
}

/* What a jump out of callbacks owes until its landing is told, from its hook,
 * every signal held: `dead`, the fake stack current at the jump where the
 * callback it abandons owned it, NULL for none; `land`, the fake stack the
 * stack of C's `[lo, hi)` it lands on had, kept by the abandoned callback's
 * entry, `hi` 0 where the landing is not known. */
static void hero_fiber_owe(void *dead, void *land, uintptr_t lo, uintptr_t hi) {
    HeroSignalStack *own = HERO_FIBER_OWN();
    if (own == NULL) return;
    own->fiber_dead = dead;
    own->fiber_land = land;
    own->fiber_land_lo = lo;
    own->fiber_land_hi = hi;
    own->fiber_owed = hi > lo;
}

/* The stack `[lo, hi)` told to the sanitizer as the one this thread runs on
 * now, where it is not the one told last and no switch of the program's is
 * open; every signal blocked from the start to the record of what was told.
 * The first switch told on a thread gives the sanitizer's own extent of the
 * thread's stack. The fake stack current is handed on, but where the landing
 * `t` (0 for none) lies on the stack a jump's hook owed (`hero_fiber_owe`):
 * there the stack takes its own back where the one current is the abandoned
 * callback's, or none, or a 1, and the abandoned one is doomed
 * (`hero_fiber_settle`). A 1 is never handed on: the jump abandoned its
 * making. A doom left by an earlier telling is settled first, before the
 * switch begins. No frame of its own: it may make the fake stack its caller
 * took from current nowhere. */
__attribute__((no_sanitize("address"))) static void hero_fiber_tell(HeroSignalStack *own, uintptr_t lo, uintptr_t hi,
                                                                    uintptr_t t) {
    if (own == NULL || own->fiber_open || hi <= lo || (own->fiber_lo == lo && own->fiber_hi == hi)) return;
    hero_fiber_start_fn start = hero_fiber_real_start();
    hero_fiber_finish_fn finish = hero_fiber_real_finish();
    if (start == NULL || finish == NULL) return;
    sigset_t all, was;
    sigfillset(&all);
    if (pthread_sigmask(SIG_SETMASK, &all, &was) != 0) return;
    hero_fiber_settle(own);
    void *fake = NULL;
    const void *old_lo = NULL;
    size_t old_size = 0;
    start(&fake, (const void *)lo, (size_t)(hi - lo));
    void *take = fake;
    bool owed = own->fiber_owed && t != 0 && t - 1 >= own->fiber_land_lo && t - 1 < own->fiber_land_hi;
    if (owed && ((uintptr_t)fake <= 1 || fake == own->fiber_dead)) {
        if ((uintptr_t)fake > 1 && fake != own->fiber_land) own->fiber_doomed = fake;
        take = own->fiber_land;
    }
    if ((uintptr_t)take == 1) take = NULL;
    own->fiber_owed = 0;
    finish(take, &old_lo, &old_size);
    if (!own->fiber_known) {
        own->fiber_own_lo = (uintptr_t)old_lo;
        own->fiber_own_hi = (uintptr_t)old_lo + old_size;
        own->fiber_known = 1;
    }
    own->fiber_lo = lo;
    own->fiber_hi = hi;
    pthread_sigmask(SIG_SETMASK, &was, NULL);
}

/* The thread's own stack, as the sanitizer knew it, told again; nothing
 * where no switch was ever told on this thread, the sanitizer holding it
 * still. */
static void hero_fiber_tell_own(HeroSignalStack *own) {
    if (own != NULL && own->fiber_known) hero_fiber_tell(own, own->fiber_own_lo, own->fiber_own_hi, 0);
}

/* The stack the stack pointer `t` lies on told, rule 4's reading (0, or a
 * stack this runtime does not know: the thread's own). A target on the stack
 * told last is told nothing and looked up nowhere, a swap's return into its
 * own frame among them; the stacks of the runtime's own a callback runs on
 * are asked last, being mapped apart from every stack rule 4 reads (their
 * registry is 8,192 slots, and asked first at every switch it cost a coroutine
 * ping-pong under `--sanitize` 187 s for 1,000,000 round trips and as many
 * jumps where the runtime before this file took 21 s, Linux arm64, measured),
 * and since defect 3316 in this thread's own record of the ones it mapped
 * (`hero_cb_mine_of`), never the registry: a jump lands on this thread's
 * stacks. */
static bool hero_fiber_aim(HeroSignalStack *own, uintptr_t t, uintptr_t *lo, uintptr_t *hi) {
    if (own == NULL || own->fiber_open) return false;
    if (t != 0 && own->fiber_hi > own->fiber_lo && t - 1 >= own->fiber_lo && t - 1 < own->fiber_hi) return false;
    if (t != 0 && HERO_FIBER_STACK(own, t, lo, hi)) {
        if (*lo != own->lo || *hi != own->hi) return true;
    } else if (t != 0 && (hero_cb_mine_of(t - 1, lo, hi) || hero_handler_alternate(t, lo, hi))) {
        return true;
    }
    /* The thread's own, as the sanitizer knew it; nothing where no switch was
     * ever told on this thread, the sanitizer holding it still. */
    if (!own->fiber_known) return false;
    *lo = own->fiber_own_lo;
    *hi = own->fiber_own_hi;
    return true;
}

/* A switch or a jump to the stack pointer `t` told, where it is not the
 * setjmp family's (`hero_fiber_leap`): a `setcontext`, a `swapcontext`'s two
 * halves, a coroutine's end. What a jump's hook owed is settled by its
 * telling or not at all; a doom it leaves waits, since the frames that called
 * this return. */
static void hero_fiber_jump(uintptr_t t) {
    HeroSignalStack *own = HERO_FIBER_OWN();
    uintptr_t lo = 0, hi = 0;
    if (hero_fiber_aim(own, t, &lo, &hi)) hero_fiber_tell(own, lo, hi, t);
    if (own != NULL) own->fiber_owed = 0;
}

/* The stack the caller's frame lies on told: a wrapper whose switch has come
 * back to it, which a switch this runtime never saw may have made. */
__attribute__((noinline)) static void hero_fiber_here(void) {
    hero_fiber_jump((uintptr_t)__builtin_frame_address(0) + 1);
}

/* The stack a handler's return leads back to, as the sanitizer held it when the
 * handler began (`hero_signal_ended`, defect 3539): `[lo, hi)`, or the thread's
 * own where none was told then. A handler that made no switch left what was
 * told as it was, and nothing is told. Until then a handler on the alternate
 * stack, parked by a swap and gone on with, returned into a coroutine whose next
 * jump the sanitizer read against the alternate stack. */
static void hero_fiber_back(HeroSignalStack *own, uintptr_t lo, uintptr_t hi) {
    if (hi > lo) hero_fiber_tell(own, lo, hi, 0);
    else hero_fiber_tell_own(own);
}

/* The shadow of `[p, p + n)` cleared, what the leap's frame and the bytes
 * below the landing owe the sanitizer. */
#define HERO_FIBER_CLEARED(p, n) __asan_unpoison_memory_region((const void *)(p), (size_t)(n))

#else

/* WITHOUT THE SANITIZER nothing is told: no switch or jump is named to it,
 * no stack is aimed at, no fake stack is owed or settled, no shadow is
 * cleared. The leap below stands all the same (defect 3248). */
static void hero_fiber_jump(uintptr_t t) { (void)t; }
static void hero_fiber_here(void) {}
static void hero_fiber_back(HeroSignalStack *own, uintptr_t lo, uintptr_t hi) {
    (void)own;
    (void)lo;
    (void)hi;
}
static bool hero_fiber_aim(HeroSignalStack *own, uintptr_t t, uintptr_t *lo, uintptr_t *hi) {
    (void)own;
    (void)t;
    (void)lo;
    (void)hi;
    return false;
}
static void hero_fiber_tell(HeroSignalStack *own, uintptr_t lo, uintptr_t hi, uintptr_t t) {
    (void)own;
    (void)lo;
    (void)hi;
    (void)t;
}
static void hero_fiber_settle(HeroSignalStack *own) { (void)own; }
#define HERO_FIBER_CLEARED(p, n) ((void)0)

#endif

/* A JUMP OF THE SETJMP FAMILY MADE FROM THE STACK IT LANDS ON (defect
 * d-lane-route-1). The C library's `siglongjmp` gives the thread its saved
 * mask back and then moves the stack pointer, so a signal held since its
 * handler began (the watchdog's next alarm) is taken between the two, its
 * handler running on the stack the jump leaves; told the stack it lands on
 * before the jump, as a jump was until then, the sanitizer read that
 * handler's own `__asan_handle_no_return` against the other stack, *ASan is
 * ignoring requested __asan_handle_no_return ... stack type: default*, in a
 * correct program's stderr (lane route-sig's instrument, Linux arm64
 * `--sanitize`: the handler on a callback's runtime stack, the sanitizer told
 * the thread's own, the signal taken at `pthread_sigmask` inside the C
 * library's jump, the warning's `bottom` that handler's page). And a handler
 * taken there nests below the one jumping: from an alternate stack, where the
 * sanitizer's clearing made each jump outlast the alarm's period, every jump
 * took the next alarm there, the handlers nested to the alternate stack's
 * lowest byte and past it (the instrument again: the kernel reading the last
 * handler's stack pointer below the stack, *stack type: default*). So where the
 * landing is on another stack this runtime knows, the jump leaves first: every
 * signal but a fault's held, the stack pointer moved onto the stack it lands
 * on, below the landing, where nothing lives once the jump is made (its shadow
 * cleared, as a jump's leaving is), the stack told there where the sanitizer
 * names another, the mask given back, and the C library's own jump made from
 * there; a signal taken anywhere in it runs on the stack the jump lands on,
 * where the sanitizer was told, the stack it left abandoned whole. Where too
 * little of the stack lies below the landing it is told and made as before.
 *
 * AND FROM THE STACK IT LANDS ON (defect d-lane-ci17triage-2): a jump made
 * on the stack it lands on, below the landing, leaves the same way, the stack
 * pointer moved up to below the landing over the frames the jump abandons, so
 * the mask is given back at the landing's depth. Made by the C library from
 * where it stood, a handler taken at the give-back nested below the one
 * jumping, and where jumps outlasted the alarm's period one after another
 * each took the next alarm there: a watchdog jumping out of the loop C ran
 * on a coroutine's stack of 1 MiB, its alarm every 100 microseconds, nested
 * its handlers past the stack's lowest byte once step 260a made the jump a
 * few microseconds longer (Linux arm64 `--sanitize -O0`,
 * `run/fixedbugs-a-watchdog-jumping-off-a-callbacks-stack-...`: 10 runs of 50
 * ended by ASan's *stack-overflow*, the chain `jst_alarm`, `siglongjmp`, this
 * leap, the C library's `longjmp`, `sigprocmask`, the next alarm; push 4's
 * runtime 0 of 50; the jump's mean time from the alarm's handler to the
 * landing, the case's C timing it, 53 to 56 microseconds on the thread's
 * stack before step 260a and 58 to 59 after, the Docker host quiet). Lifted,
 * a jump that outlasts the period takes the next alarm at the landing's
 * depth, and nothing nests: where every jump outlasts it the program makes no
 * progress until one is faster, as C's alone would not either, but its stack
 * stays whole (lldb on
 * the case of the decided watchdog with the Docker host at load 106: three
 * samples, each at this give-back, at one depth). Lifted only where the
 * landing stands above this frame by `HERO_FIBER_LIFT`, more than the frame
 * the move calls there (`hero_fiber_landed`, 400 bytes at `--sanitize -O0`
 * in Linux arm64, 224 at `-O2`), so the record it copies first lies below
 * that frame; a landing closer above is made as before, and the handler a
 * jump from there nests stands deeper, so the next jump is lifted.
 *
 * IN EVERY BUILD (defect 3248). Until then all of this stood under the
 * sanitizer alone, and every other build made the C library's own jump where
 * it stood, so a handler taken at its give-back nested below the one
 * jumping there too: the same case under MemorySanitizer at `-O0`, whose
 * instrumented frames made each jump outlast the period, ended by its
 * *stack-overflow* 3 runs of 3 (Linux arm64, lane c-ci, task 3171's leg),
 * the chain `jst_alarm`, `siglongjmp`, this leap, the C library's
 * `longjmp`, `sigprocmask`, the next alarm; and a plain build whose handler
 * outlasts the period is the same program. The move, the mask held across
 * it and the record copied first are the same in every build; what the
 * sanitizer is told, the fake stacks it is owed and the shadow cleared are
 * its build's alone (`hero_fiber_aim`, `hero_fiber_tell`, `hero_fiber_settle`
 * and `HERO_FIBER_CLEARED` are empty elsewhere). The buffer the C library
 * reads is the one the program handed `setjmp`, which lies at the landing or
 * above it on the stack the jump lands on, or on no stack the move writes,
 * so nothing the move lets in writes it.
 *
 * AND ITS RECORD ABOVE THE MOVE (defect 3325). The record stood in this
 * frame until then, and `HERO_FIBER_LIFT` kept it below the frame of
 * `hero_fiber_landed` alone, never below what that frame calls: under
 * MemorySanitizer at `-O0` the copy is the sanitizer's own `__msan_memcpy`,
 * whose frame reserves 2,072 bytes, a stack trace among them, and which
 * calls further frames below it, all before it reads a byte (its
 * disassembly in the amd64 container, clang 22). A jump made from that
 * reach had its record written over before the copy read it, and the C library's jump was called through what the sanitizer
 * had left there: the raw-installed watchdog's case on the CI's Linux x86-64
 * leg, *a null pointer was used, at offset 0x1* before its first line
 * (run 50470416629, 1 run of 1 at -O0); in the amd64 container, the leap
 * moved to 3,264, 3,328 and 3,392 bytes below the landing, every record of
 * a jump so moved changed and, the probe's copy left aside, the program
 * ended by the same words at 3,328; `fixedbugs-3325-a-jump-made-from-every-depth-...`,
 * one jump from each pad of 0 to 16 KiB by 16, 15 records of 1,939 lifts
 * changed, the first 3,216 bytes below its landing, and 3 runs of 3 dead
 * before their first line in that container and in Linux arm64. So the
 * record is written above the move's stack pointer, `HERO_FIBER_KEPT` bytes
 * into the gap between it and the landing, which nothing the move calls
 * reaches, since every frame it calls stands below that stack pointer, and
 * which no live frame holds, since it lies below the landing; the
 * threshold stays where it stood. Not lifted, said: a jump in a stack
 * whose extent the runtime does not know (the first branch). Not reached,
 * said: a `setcontext` or a `swapcontext`, whose context the C library loads
 * the same way (its mask, then its stack pointer) and whose saving half a
 * move cannot make; unrun. */
typedef void (*hero_fiber_real_fn)(void *, int);
#define HERO_FIBER_GAP ((uintptr_t)256)
#define HERO_FIBER_ROOM ((uintptr_t)32 << 10)
#define HERO_FIBER_CLEAR ((uintptr_t)64 << 10)
#define HERO_FIBER_FRAME ((uintptr_t)2048)
#define HERO_FIBER_LIFT (HERO_FIBER_FRAME + (uintptr_t)64)
#define HERO_FIBER_KEPT ((uintptr_t)16)
typedef struct {
    HeroSignalStack *own;
    hero_fiber_real_fn real;
    void *env;
    int val;
    bool tell;
    uintptr_t t;
    uintptr_t lo;
    uintptr_t hi;
    sigset_t was;
} HeroFiberLeap;
_Static_assert(HERO_FIBER_KEPT % 16 == 0 && HERO_FIBER_KEPT + sizeof(HeroFiberLeap) <= HERO_FIBER_GAP,
               "the move's record fits the gap between its stack pointer and the landing");

/* `fn(arg)` called with the stack pointer at `sp`, no frame record above it;
 * `fn` never returns. */
void hero_fiber_on(uintptr_t sp, HeroFiberLeap *arg, void (*fn)(HeroFiberLeap *));
#if defined(__APPLE__)
#define HERO_FIBER_SYM "_hero_fiber_on"
#else
#define HERO_FIBER_SYM "hero_fiber_on"
#endif
#if defined(__APPLE__)
#define HERO_FIBER_HIDE ".private_extern " HERO_FIBER_SYM "\n"
#else
#define HERO_FIBER_HIDE ".hidden " HERO_FIBER_SYM "\n"
#endif
#if defined(__aarch64__)
__asm__(".text\n.p2align 2\n.globl " HERO_FIBER_SYM "\n" HERO_FIBER_HIDE HERO_FIBER_SYM ":\n"
        "mov sp, x0\n"
        "mov x29, xzr\n"
        "mov x30, xzr\n"
        "mov x0, x1\n"
        "br x2\n");
#elif defined(__x86_64__)
__asm__(".text\n.p2align 4\n.globl " HERO_FIBER_SYM "\n" HERO_FIBER_HIDE HERO_FIBER_SYM ":\n"
        "movq %rdi, %rsp\n"
        "xorl %ebp, %ebp\n"
        "movq %rsi, %rdi\n"
        "pushq $0\n"
        "jmpq *%rdx\n");
#else
#error "a jump is moved onto the stack it lands on on AArch64 and x86-64 alone"
#endif

/* `parts/cbstack.c`, later in this unit: the signals a jump's hook held
 * while C's stack was told again from the decision stack, let in once the
 * jump stands on the stack it lands on (defect d-lane-r29measure-3). */
static void hero_cb_hook_unmask(void);

/* On the stack the jump lands on: told there, and what the telling doomed
 * destroyed, since nothing of the jump returns from here (defect
 * d-lane-route-sig2-3). THE MOVE'S RECORD IS COPIED INTO THIS FRAME
 * BEFORE THE MASK IS GIVEN BACK (defect d-lane-sigjudge-1): it lies in
 * `hero_fiber_leap`'s frame on the stack the jump left, and on Linux, whose
 * kernel reads "on the alternate stack" from the stack pointer, a signal let
 * in by the give-back is delivered at the alternate stack's top, over that
 * frame. Read there after the give-back, the record read the jump's function
 * as null where a second alarm's handler had returned in between (Linux arm64
 * `--sanitize -O0`, lane sigjudge's
 * `run/fixedbugs-a-handler-returning-inside-a-watchdogs-jump-off-...`: 4 runs
 * of 30, ASan's SEGV at pc 0 called from here; a probe comparing the record
 * across the give-back told it changed in exactly its 5 failing runs of 30;
 * copied first, 30 of 30). Since defect 3325 the leap writes it above this
 * frame, between the move's stack pointer and the landing, out of reach of
 * what this frame calls, the copy among them (the leap's comment above), and
 * it is copied first all the same. */
__attribute__((noreturn, no_sanitize("address"))) static void hero_fiber_landed(HeroFiberLeap *from) {
    HeroFiberLeap l;
    memcpy(&l, from, sizeof l);
    if (l.tell) hero_fiber_tell(l.own, l.lo, l.hi, l.t);
    if (l.own != NULL) l.own->fiber_owed = 0;
    hero_fiber_settle(l.own);
    pthread_sigmask(SIG_SETMASK, &l.was, NULL);
    hero_cb_hook_unmask();
    l.real(l.env, l.val);
    __builtin_unreachable();
}

__attribute__((noreturn, noinline, no_sanitize("address"))) static void hero_fiber_leap(hero_fiber_real_fn real,
                                                                                       void *env, int val,
                                                                                       uintptr_t t) {
    HeroFiberLeap l;
    sigset_t all;
    /* This frame is not instrumented, and the C library's mask calls, which
     * the sanitizer reads, write its bytes: the shadow of its frame and below
     * cleared, whatever a frame left there. */
    uintptr_t here = (uintptr_t)__builtin_frame_address(0);
    HERO_FIBER_CLEARED(here - HERO_FIBER_FRAME, HERO_FIBER_FRAME);
    l.own = HERO_FIBER_OWN();
    l.real = real;
    l.env = env;
    l.val = val;
    l.t = t;
    l.lo = 0;
    l.hi = 0;
    l.tell = hero_fiber_aim(l.own, t, &l.lo, &l.hi);
    /* The landing's stack in this thread's own record of the runtime stacks
     * it mapped, never the registry's 8,192 slots (defect 3316): a jump
     * lands on this thread's stacks. Read one by one on a jump's path to a
     * stack this runtime does not know, here and where a handler's entry is
     * judged, the slots were most of the jump's time under MemorySanitizer at
     * -O0 (the amd64 container, two runs of
     * `run/fixedbugs-2919-a-timer-whose-handler-on-the-alternate-stack-...`):
     * 1,517 and 1,601 reads for 762 and 808 jumps, 231 to 244 microseconds
     * of CPU each, of a handler's mean 516 to 546 from its entry to the C
     * library's jump, against its timer's period of 1,000; with this record
     * read in their place, three runs, no slot read and a mean of 65 to 73. */
    if (!l.tell && (l.own == NULL || l.own->fiber_open || t == 0 ||
                    (!HERO_FIBER_STACK(l.own, t, &l.lo, &l.hi) && !hero_cb_mine_of(t - 1, &l.lo, &l.hi)))) {
        if (l.own != NULL) l.own->fiber_owed = 0;
        hero_cb_hook_unmask();
        real(env, val);
        __builtin_unreachable();
    }
    uintptr_t at = (t - HERO_FIBER_GAP) & ~(uintptr_t)15;
    bool same = here >= l.lo && here < l.hi;
    if ((same && (at <= here || at - here < HERO_FIBER_LIFT)) || t - 1 < l.lo || t > l.hi || at < l.lo ||
        at - l.lo < HERO_FIBER_ROOM) {
        if (l.tell) hero_fiber_tell(l.own, l.lo, l.hi, t);
        if (l.own != NULL) l.own->fiber_owed = 0;
        hero_fiber_settle(l.own);
        hero_cb_hook_unmask();
        real(env, val);
        __builtin_unreachable();
    }
    sigfillset(&all);
    sigdelset(&all, SIGSEGV);
    sigdelset(&all, SIGBUS);
    sigdelset(&all, SIGILL);
    sigdelset(&all, SIGFPE);
    sigdelset(&all, SIGTRAP);
    pthread_sigmask(SIG_SETMASK, &all, &l.was);
    uintptr_t from = at - l.lo > HERO_FIBER_CLEAR ? at - HERO_FIBER_CLEAR : l.lo;
    HERO_FIBER_CLEARED(from, t - from);
    (void)from;
    /* The record above the move's stack pointer, where nothing the move
     * calls reaches (defect 3325), in the gap whose shadow the line above
     * cleared under AddressSanitizer. */
    HeroFiberLeap *kept = (HeroFiberLeap *)(at + HERO_FIBER_KEPT);
    memcpy(kept, &l, sizeof l);
    hero_fiber_on(at, kept, hero_fiber_landed);
    __builtin_unreachable();
}

#if defined(HERO_SIG_ASAN)

/* THE PROGRAM'S TWO, which the link (Linux) or the rewritten slots (Darwin)
 * send here: the sanitizer's own called with the program's words, the thread
 * marked while the switch is open, and the stack the program named recorded
 * as told once it finishes. A thread nothing claimed has no record, and the
 * runtime tells nothing there. */
static void hero_fiber_start(void **fake_stack_save, const void *bottom, size_t size) {
    HeroSignalStack *own = HERO_FIBER_OWN();
    if (own != NULL) {
        own->fiber_open = 1;
        own->fiber_lo = (uintptr_t)bottom;
        own->fiber_hi = (uintptr_t)bottom + size;
    }
    hero_fiber_real_start()(fake_stack_save, bottom, size);
}

static void hero_fiber_finish(void *fake_stack_save, const void **bottom_old, size_t *size_old) {
    const void *old_lo = NULL;
    size_t old_size = 0;
    hero_fiber_real_finish()(fake_stack_save, &old_lo, &old_size);
    HeroSignalStack *own = HERO_FIBER_OWN();
    if (own != NULL) {
        if (!own->fiber_known) {
            own->fiber_own_lo = (uintptr_t)old_lo;
            own->fiber_own_hi = (uintptr_t)old_lo + old_size;
            own->fiber_known = 1;
        }
        own->fiber_open = 0;
    }
    if (bottom_old != NULL) *bottom_old = old_lo;
    if (size_old != NULL) *size_old = old_size;
}

#if defined(HERO_SIG_WRAPS)
void __wrap___sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size);
void __wrap___sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size) {
    hero_fiber_start(fake_stack_save, bottom, size);
}

void __wrap___sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old);
void __wrap___sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old) {
    hero_fiber_finish(fake_stack_save, bottom_old, size_old);
}
#endif

/* At the program's end, the thread's own stack told again where a
 * coroutine's was told last, before LeakSanitizer's own check, which the
 * sanitizer registered before any constructor of the program's ran. */
static void hero_fiber_at_exit(void) {
    HeroSignalStack *own = HERO_FIBER_OWN();
    hero_fiber_tell_own(own);
    hero_fiber_settle(own);
}

__attribute__((constructor)) static void hero_fiber_arm(void) { atexit(hero_fiber_at_exit); }

/* For `parts/cbstack.c`: this thread's doom settled, and an abandoned
 * callback's fake stack destroyed (`hero_fiber_drop`). */
static void hero_fiber_settle_own(void) { hero_fiber_settle(HERO_FIBER_OWN()); }
/* Whether the stack told last lies inside `[lo, hi)`. */
static bool hero_fiber_told_within(uintptr_t lo, uintptr_t hi) {
    const HeroSignalStack *own = HERO_FIBER_OWN();
    return own != NULL && own->fiber_hi > own->fiber_lo && own->fiber_lo >= lo && own->fiber_hi <= hi;
}
static void hero_fiber_drop_own(void *fake) { hero_fiber_drop(HERO_FIBER_OWN(), fake); }

#endif

#endif
