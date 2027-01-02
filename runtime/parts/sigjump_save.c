/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sigjump_save.c — the C library's own save points and jumps, and what
 * each tells `parts/sigentries.c` of the handlers a thread is inside (panel
 * 255's R1 and R3, defects 2679, 2702 and 2745; design.md §1.12). Needs
 * `sigjump_record.c`.
 *
 * The save points are `setjmp`, `_setjmp`, `__sigsetjmp`, `getcontext` and,
 * where the C library is not glibc, `sigsetjmp` (defect 3358); the jumps `longjmp`, `_longjmp`, `siglongjmp`, `__longjmp_chk` (the fortified
 * one) and `setcontext`; and `swapcontext`, which saves and jumps. A save
 * point records only where route A stands, then reaches the C library's own
 * by a branch. A jump of the setjmp family and a `setcontext` judge their
 * target before they jump (`hero_jmp_jump`, `hero_jmp_set`, rules 4 to 6),
 * the decoded stack pointer on route C, the trusted record's frame on route
 * A, by the same rules (defect 2745); a
 * `swapcontext` suspends every standing entry until it returns in its own
 * frame (`hero_jmp_swap`, rule 5). `makecontext`'s wrapper, which learns the
 * known stacks, is `sigjump_make.c`. */

#if !defined(_WIN32) && !defined(__APPLE__)

/* A MACHINE THAT CANNOT MAKE THE SAVE POINTS' TAIL CALL IS TOLD SO HERE
 * (defect 2849). Each save point reaches the C library's own through a
 * pointer by a tail call that must be one (`musttail`, `parts/sigjump.c`), so
 * the C library saves the save point's caller. 64-bit POWER's ABI makes no
 * such call: the callee may set the TOC pointer, r2, which its caller would
 * have to restore after the call, and clang 20's backend refuses it, *'musttail'
 * attribute for this call is impossible because indirect calls cannot be tail
 * called on PPC* (`zig cc` 0.15.2, `-target powerpc64le-linux-gnu`, measured
 * 2026-11-25 and again 2026-12-03). No assembly of the runtime makes it there,
 * and no leg of the project runs POWER. MIPS64's backend refuses the same
 * call, *failed to perform tail call elimination on a call site marked
 * musttail* (`mips64el-linux-gnuabi64`, the same run of 2026-12-03), and
 * `parts/siglookup.c` refuses that machine by name before any code is made. */
#if defined(__powerpc64__)
#error "the Heroes runtime does not build for 64-bit POWER: a save point (setjmp, getcontext) reaches the C library's own by a tail call through a pointer, which POWER's ABI cannot make (the callee's TOC pointer), and the runtime holds no assembly that makes it there (defect 2849)"
#endif

/* AND A COMPILER THAT CANNOT (defect 2861): gcc reads `musttail` on a
 * `return` from 15 on, its manual's *Statement Attributes* naming it first in
 * 15.1.0's and in none of 13.3.0's, 14.2.0's and 14.3.0's (read 2026-12-03);
 * gcc 13.3 refused each of the seven with *expected identifier or '(' before
 * 'return'* (Ubuntu 24.04's, 2026-11-25), and gcc 14.2.0 the same (Debian
 * trixie's, 2026-12-03), words that name neither the compiler nor the
 * version. The runtime's compiler is clang (CLAUDE.md § 7); gcc builds it
 * only as the CI's second witness of the seed, with gcc 15.2.0. The
 * attribute is not dropped where it is missing: an ordinary call has the C
 * library save this function's own frame, which is gone by the time the save
 * is jumped back to. */
#if defined(__GNUC__) && !defined(__clang__) && __GNUC__ < 15
#error "the Heroes runtime needs clang, or gcc 15 or later: a save point (setjmp, getcontext) reaches the C library's own by a tail call that must be one, `__attribute__((musttail)) return`, which gcc reads from 15 on (defect 2861)"
#endif

/* `parts/cbstack.c`, included later: what a jump abandons of route (b''),
 * and a save point made while a callback's own frames are the innermost. */
static void hero_cb_jumped(uintptr_t target, uintptr_t here);
/* And a jump's hook's work run on the thread's decision stack where it is
 * free, and its hold given back (defect d-lane-r29measure-3). */
static void hero_cb_hook_run(void *arg, void (*fn)(void *));
static void hero_cb_hook_left(void);
static void hero_cb_saving(uintptr_t at);

/* Whether the save points must record: only where the key is not verified. */
static bool hero_jmp_recording(void) { return atomic_load_explicit(&hero_jmp_decoding, memory_order_acquire) == 0; }
static bool hero_ctx_recording(void) { return atomic_load_explicit(&hero_ctx_decoding, memory_order_acquire) == 0; }

/* Route A's target for a switch to the context `ucp` (rules 4 to 7): the trusted
 * record's frame where one is; else, where `ucp` is the very context
 * `makecontext` was handed for a known range (slot `made`), the top of that
 * range, where `makecontext` started it, since any later save into it would
 * have left a record; else none, and false. Until defect d-lane-ctx-after-1 a
 * switch into a context `makecontext` made, whose record `makecontext` drops,
 * was told as a jump to a buffer the runtime holds no record of, in words
 * naming a copy, a refill or a full table the program has none of. */
static bool hero_jmp_switch_target(HeroSignalStack *own, const ucontext_t *ucp, int made, uintptr_t *t, bool *back) {
    if (hero_jmp_target(own, ucp, t, back)) return true;
    if (made < 0 || !hero_sig_range_top(made, t)) return false;
    *back = false;
    return true;
}

/* Under AddressSanitizer, the shadow of the frames a jump or a `setcontext`
 * leaves, cleared where it can be and never by asking ASan on a stack it does
 * not know (`parts/rebind_jump.c`'s `hero_rebind_leaving`, the reason): on
 * the thread's own stack and the alternate stack `__asan_handle_no_return`;
 * on a range `makecontext` was handed, from here to the range's top, by this
 * runtime; elsewhere nothing. Until defect d-lane-sig-family-8 every jump
 * asked ASan, and on a coroutine's stack ASan wrote its warning into a correct
 * program's stderr. */
/* AND THE DEAD BYTES BELOW THE FRAME CLEARED FIRST (lane bpp-land, beside panel 263's R13 item 3; the CI's Linux
 * x86-64 leg of 5c5afd489): `__asan_handle_no_return` asks `sigaltstack` before it clears anything, from a frame of
 * its own below this one, and Linux's sanitizer intercepts that call and checks the bytes it writes. A frame a
 * handler left by `swapcontext` keeps its redzones in the shadow below the frame the program came back to, and
 * there `fixedbugs-2702-a-handler-swapped-away-from-...-form-2-on-the-own-stack` read `stack-buffer-overflow ...
 * WRITE of size 24` in `sigaltstack` under `PlatformUnpoisonStacks`, on the shadow of `gr_raise_deep`'s abandoned
 * 16 KiB pad (x86-64 alone: on arm64 the frames land elsewhere, and Darwin's sanitizer does not intercept
 * `sigaltstack`). Below the frame nothing of the thread's is alive, so the window under it, as far as the stack's
 * own lowest byte, is cleared before the sanitizer is asked. */
#define HERO_LEAVING_BELOW ((uintptr_t)64 << 10)
__attribute__((noinline)) static void hero_jmp_leaving(uintptr_t top) {
#if defined(HERO_JMP_ASAN)
    uintptr_t here = (uintptr_t)__builtin_frame_address(0), lo = 0, hi = 0, al = 0, ah = 0;
    HeroSignalStack *own = hero_sig_own();
    bool thread = own != NULL && here >= own->lo && here < own->hi;
    bool alternate = !thread && hero_sig_alt_now(&al, &ah) && here >= al && here < ah;
    if (!thread && !alternate && top == 0) top = hero_handler_top(here);
    if (!thread && !alternate && top > here) hi = top;
    if (!thread && (hero_sig_live_range(here, &lo, &hi) || hi > here)) {
        __asan_unpoison_memory_region((const void *)here, (size_t)(hi - here));
    } else if (own == NULL || thread || alternate) {
        uintptr_t floor = thread ? own->lo : alternate ? al : 0;
        if (floor != 0 && here > floor) {
            uintptr_t from = here - floor > HERO_LEAVING_BELOW ? here - HERO_LEAVING_BELOW : floor;
            __asan_unpoison_memory_region((const void *)from, (size_t)(here - from));
        }
        __asan_handle_no_return();
    }
#else
    (void)top;
#endif
}

/* `parts/sigfiber.c`, included later: under AddressSanitizer, the stack a
 * switch or a jump lands on told to the sanitizer, by the stack pointer it
 * will install (0 for one this runtime does not know), and the stack of the
 * caller's own frame, once a switch has come back to it (defect 2896); in
 * every build, a jump of the setjmp family made from below its landing
 * (`hero_fiber_leap`, defect 3248). */
static void hero_fiber_jump(uintptr_t t);
static void hero_fiber_here(void);
typedef void (*hero_fiber_real_fn)(void *, int);
static _Noreturn void hero_fiber_leap(hero_fiber_real_fn real, void *env, int val, uintptr_t t);

/* The jump itself: what it leaves cleared on the stack it leaves, then the
 * C library's own, made from below the landing `t` on the stack it lands on
 * where that stack is known and has room, and told to the sanitizer in its
 * build (`hero_fiber_leap`, defects d-lane-route-1 and 3248). */
__attribute__((no_sanitize("address"))) static _Noreturn void
hero_jmp_go(hero_jmp_jump_fn real, struct __jmp_buf_tag *env, int val, uintptr_t t, uintptr_t top) {
    hero_jmp_leaving(top);
    hero_fiber_leap((hero_fiber_real_fn)real, env, val, t);
}


/* A LANDING ON ANOTHER THREAD'S OWN STACK (defect d-lane-route-sig-1), refused
 * before anything of the jump is judged or made (`parts/sigguard.c`,
 * `hero_signal_jumped_across`); a landing on a coroutine's range is not asked,
 * since a coroutine may be resumed from any thread, nor one made from that very
 * stack, which a switch of contexts brought this thread to: it stays on it. */
static void hero_jmp_across(const HeroSignalStack *own, uintptr_t t, uintptr_t here) {
    uintptr_t lo = 0, hi = 0;
    if (t == 0 || hero_sig_live_range(t - 1, &lo, &hi)) return;
    if (hero_signal_another(own, t - 1, &lo, &hi) && !(here >= lo && here < hi)) hero_signal_jumped_across();
}

/* A jump of the setjmp family to `env`: its target decoded at every jump,
 * inside a handler or not (one word of a buffer the C library reads next), so
 * a landing in frames already left is seen wherever it happens. Where the
 * decode did not verify, route A's trusted record gives the target, judged
 * the same way (defect 2745). A jump that leaves every handler the thread
 * stood in is asked whether it abandons this runtime's allocator
 * (`parts/sigguard.c`, panel 258's R1). The handlers the jump passes over
 * are judged before what it abandons of route (b'') is given back
 * (`hero_cb_jumped`): whether the landing lies back in the call a signal
 * interrupted is asked of a callback's records as they stood when the signal
 * came (panel 264's R1, `hero_cb_back_across`), and given back first they
 * were gone, so a watchdog's jump back to C's loop out of a callback's own
 * frames, an end by panel 262's R1, was read as a jump elsewhere and the next
 * callback refused (lane r264's gate, three of lane-route's run cases). */
#if defined(HERO_CFI)
static void hero_alloc_jumped(void); /* `parts/alloc.c`, included later */
#endif

static uintptr_t hero_jmp_jump(const void *env, uintptr_t here) {
#if defined(HERO_CFI)
    hero_alloc_jumped();
#endif
    HeroSignalStack *own = hero_sig_own();
    if (own == NULL || env == NULL) {
        if (env != NULL && !hero_signal_none() && !hero_jmp_recording()) {
            hero_signal_judge_bare(here, hero_jmp_sp_of((const struct __jmp_buf_tag *)env), true);
        }
        hero_sig_range_moved(own, here, 0);
        return 0;
    }
    hero_sig_ranges_seen(own, here);
    uintptr_t judged = 0;
    hero_left_lived(here);
    bool standing = hero_signal_standing_at(own, here);
    if (!hero_jmp_recording()) {
        uintptr_t t = hero_jmp_sp_of((const struct __jmp_buf_tag *)env);
        hero_jmp_across(own, t, here);
        judged = t;
        hero_signal_switch_left(own, t);
        if (standing || hero_signal_elsewhere(own, t)) hero_signal_judge(own, t, false, here);
        hero_cb_jumped(t, here);
        hero_sig_reenter_at(own, t, here);
        hero_sig_range_moved(own, here, t);
    } else {
        uintptr_t t = 0;
        bool back = false;
        if (hero_jmp_recorded(own, env, standing, &t, &back)) {
            hero_jmp_across(own, t, here);
            judged = t;
            hero_signal_switch_left(own, t);
            if (standing || hero_signal_elsewhere(own, t)) hero_signal_judge(own, t, true, here);
            hero_cb_jumped(t, here);
            hero_jmp_landed_at(own, t, back, here);
            hero_sig_range_moved(own, here, t);
        } else {
            hero_sig_range_moved(own, here, 0);
        }
    }
    if (standing && !hero_signal_in_any(own)) hero_signal_jump_checked();
    return judged;
}

/* Rule 6 for `setcontext` to `ucp`: a target on a coroutine's stack (a known
 * range) leaves the entries on that range above it and holds every other
 * until its handler ends, whether or not a context was saved inside it that
 * the runtime saw; any other target is a jump. The target judged, 0 where
 * none was. */
__attribute__((noinline)) static uintptr_t hero_jmp_set(const ucontext_t *ucp) {
#if defined(HERO_CFI)
    hero_alloc_jumped();
#endif
    HeroSignalStack *own = hero_sig_own();
    if (own == NULL || ucp == NULL) {
        if (ucp != NULL && !hero_ctx_recording()) {
            /* A coroutine a thread of C's begins is a live range too: a thread of
             * the program's may go on with it, and with a handler begun in it. */
            uintptr_t t = hero_jmp_context_sp(ucp), lo = 0, hi = 0;
            hero_sig_range_entered(t, ucp);
            if (!hero_signal_none()) {
                hero_signal_judge_bare((uintptr_t)__builtin_frame_address(0), t, !hero_sig_live_range(t, &lo, &hi));
            }
        }
        hero_sig_range_moved(own, (uintptr_t)__builtin_frame_address(0), 0);
        return 0;
    }
    hero_sig_ranges_seen(own, (uintptr_t)__builtin_frame_address(0));
    hero_left_lived((uintptr_t)__builtin_frame_address(0));
    bool standing = hero_signal_standing_at(own, (uintptr_t)__builtin_frame_address(0));
    uintptr_t t = 0;
    bool back = false;
    bool route_c = !hero_ctx_recording();
    if (route_c) {
        t = hero_jmp_context_sp(ucp);
        hero_sig_range_entered(t, ucp);
    } else {
        int made = hero_sig_range_switched(ucp);
        if (!hero_jmp_switch_target(own, ucp, made, &t, &back)) {
            hero_jmp_unfollowed(own, ucp, standing);
            if (standing && !hero_signal_in_any(own)) hero_signal_jump_checked();
            hero_sig_range_moved(own, (uintptr_t)__builtin_frame_address(0), 0);
            return 0;
        }
    }
    /* Rule 6's jump gives back what it abandons of route (b'') as a jump of the
     * setjmp family does (`hero_cb_jumped`): callbacks C left by `setcontext` to a
     * context it saved above them on the thread's own stack were held for good,
     * each with its stack, and the 128th was refused where `main` ran 20,000
     * (panel 263's critic, fourth reading, `hm.hero`; lane bpp-win).
     *
     * AND ON A COROUTINE'S OWN STACK, WHERE THE `setcontext` IS MADE FROM THAT
     * STACK (lane bpp-hmc; the critic's fifth reading, `hmc.hero`, refused at
     * the 4,033rd at 256 KiB where `main` ran 20,000): a target on the very
     * range the switch leaves is a jump within one stack, as a `longjmp` there
     * is, and abandons the callbacks whose frames lie below it. A target on a
     * coroutine's stack the switch is not made from is a switch to another
     * stack, and the callbacks it leaves are suspended, to be resumed, whatever
     * the order of their addresses: a coroutine's stack carved from the thread's
     * own above a callback lies above that callback's frames, and was given back
     * where the frames' order alone was asked (lane bpp-hmc's `carved` shape).
     * A target on no coroutine's stack is asked as before, `hero_cb_jumped`
     * then giving back only what stands on the stack the switch is made from. */
    hero_jmp_across(own, t, (uintptr_t)__builtin_frame_address(0));
    uintptr_t here = (uintptr_t)__builtin_frame_address(0), cb_lo = 0, cb_hi = 0, at_lo = 0, at_hi = 0;
    bool gives_back = !hero_sig_live_range(t, &cb_lo, &cb_hi) ||
                      (hero_sig_live_range(here, &at_lo, &at_hi) && at_lo == cb_lo && at_hi == cb_hi);
    /* The handlers judged first, then the records given back, as at a jump
     * of the setjmp family (`hero_jmp_jump`, panel 264's R1). */
    if (standing || hero_signal_elsewhere(own, t)) hero_signal_judge_set(own, t, !route_c, here);
    if (gives_back) hero_cb_jumped(t, here);
    if (route_c) {
        hero_sig_reenter(own, t);
    } else {
        hero_jmp_landed(own, t, back);
    }
    if (standing && !hero_signal_in_any(own)) hero_signal_jump_checked();
    hero_sig_range_moved(own, here, t);
    return t;
}

/* A save point's frame: the thread runs there (defect 2855), which
 * overwrites any span of a handler's frames left by a jump from that frame
 * up. Two reads where no span is kept and no handler stands in the process. */
static void hero_jmp_saving(void) {
    hero_cb_saving((uintptr_t)__builtin_frame_address(0));
    HeroSignalStack *own = hero_sig_own();
    hero_sig_ranges_seen(own, (uintptr_t)__builtin_frame_address(0));
    if (hero_lefts_none() && (own == NULL || hero_signal_none())) return;
    uintptr_t below = hero_jmp_below();
    hero_left_lived(below);
    if (own != NULL && hero_signal_standing_at(own, below)) hero_signal_saved_at(own, below);
}

/* THE SAVE POINTS: under A the buffer noted with a frame below this one's
 * caller (`hero_jmp_below`, called here, so its frame lies under the stack
 * pointer the C library saves, the caller's), then the C library's own reached
 * by a branch; under C the branch alone. The names are parenthesised so
 * glibc's macros of them stay out. */
int(setjmp)(struct __jmp_buf_tag env[1]) {
    hero_jmp_find();
    hero_jmp_saving();
    if (hero_jmp_recording()) {
        hero_jmp_note(env, (uint32_t)sizeof(struct __jmp_buf_tag), hero_jmp_below());
    }
    hero_jmp_save_fn real = atomic_load_explicit(&hero_jmp_real_setjmp, memory_order_relaxed);
    __attribute__((musttail)) return real(env);
}

int(_setjmp)(struct __jmp_buf_tag env[1]) {
    hero_jmp_find();
    hero_jmp_saving();
    if (hero_jmp_recording()) {
        hero_jmp_note(env, (uint32_t)sizeof(struct __jmp_buf_tag), hero_jmp_below());
    }
    hero_jmp_save_fn real = atomic_load_explicit(&hero_jmp_real__setjmp, memory_order_relaxed);
    __attribute__((musttail)) return real(env);
}

int(__sigsetjmp)(struct __jmp_buf_tag env[1], int savemask) {
    hero_jmp_find();
    hero_jmp_saving();
    if (hero_jmp_recording()) {
        hero_jmp_note(env, (uint32_t)sizeof(struct __jmp_buf_tag), hero_jmp_below());
    }
    hero_jmp_sigsave_fn real = atomic_load_explicit(&hero_jmp_real_sigsetjmp, memory_order_relaxed);
    __attribute__((musttail)) return real(env, savemask);
}

/* `sigsetjmp` WHERE IT IS A FUNCTION OF ITS OWN (defect 3358). glibc's
 * `<setjmp.h>` makes it a macro naming `__sigsetjmp` (glibc 2.41, line 74),
 * so a program's call reaches the save point above; musl's declares it a
 * function (musl 1.2.6, line 28), whose code calls its own `__setjmp`
 * directly, `bl` on aarch64 and `jmp` on x86-64 with no PLT between
 * (objdump of Alpine 3.25's C library, 2026-12-21), so it reached no save
 * point of this runtime's. Where the key was not verified a jump to such a
 * buffer found no record of it: seven correct programs leaving a handler by
 * `siglongjmp` were stopped on Alpine x86-64, and the same seven on Alpine
 * arm64 with `HERO_JMP_FORCE_UNCALIBRATED` 1. Defined only where the C
 * library is not glibc, where a program's `sigsetjmp` names this symbol; the
 * C library's own is the one `dlsym` finds after this runtime's, and a call of
 * this one where none is found stops, saying so. */
#if !defined(__GLIBC__)
int(sigsetjmp)(struct __jmp_buf_tag env[1], int savemask) {
    hero_jmp_find();
    hero_jmp_sigsave_fn real = atomic_load_explicit(&hero_jmp_real_sigsetjmp_named, memory_order_relaxed);
    hero_jmp_lacks((const void *)real, "sigsetjmp");
    hero_jmp_saving();
    if (hero_jmp_recording()) {
        hero_jmp_note(env, (uint32_t)sizeof(struct __jmp_buf_tag), hero_jmp_below());
    }
    __attribute__((musttail)) return real(env, savemask);
}
#endif

int(getcontext)(ucontext_t *ucp) {
    hero_jmp_find();
    hero_jmp_saving();
    hero_ctx_get_fn real = atomic_load_explicit(&hero_ctx_real_get, memory_order_relaxed);
    hero_jmp_lacks((const void *)real, "getcontext");
    if (hero_ctx_recording()) hero_jmp_note(ucp, HERO_JMP_CONTEXT_BYTES, hero_jmp_below());
    /* The thread's mask into the context first, where the C library's own
     * saves none (defect 3368, `sigjump_mask.c`). */
    if (hero_ctx_mask_save(ucp) != 0) return -1;
    __attribute__((musttail)) return real(ucp);
}

/* THE FRAMES A JUMP ABANDONS ARE UNWOUND FIRST (panel 258's R2,
 * `parts/unwind.c`), where the jump is made outside every handler and its
 * target is decoded (route C): the stack pointer it will install, read before
 * `hero_jmp_jump` judges the handlers, or 0 where the unwind is not asked. */
static uintptr_t hero_jmp_unwinds(const struct __jmp_buf_tag *env, uintptr_t here, uintptr_t *lo, uintptr_t *hi) {
    HeroSignalStack *own = hero_sig_own();
    if (own == NULL || env == NULL || hero_signal_in_any(own) || hero_jmp_recording()) return 0;
    /* And only from the thread's own stack to a target on it, never from a
     * stack `makecontext` was handed or one the runtime does not know (a
     * coroutine's, leaving for good or switching by a jump). */
    uintptr_t t = hero_jmp_sp_of(env), rl = 0, rh = 0;
    if (here < own->lo || here >= own->hi || t <= here || t >= own->hi) return 0;
    if (hero_sig_live_range(here, &rl, &rh)) return 0;
    *lo = own->lo;
    *hi = own->hi;
    return t;
}

/* The jump `parts/unwind.c`'s stop makes, the C library's own, as below, and
 * the shadow it clears before its unwind, as a jump's is. */
#if defined(__aarch64__) || defined(__x86_64__)
static void hero_unwind_clear(void) { hero_jmp_leaving(0); }

/* `parts/unwind.c`'s reads of frames and code, by the kernel, as route A
 * reads a buffer's word (`sigjump_record.c`). */
static bool hero_unwind_peek(uintptr_t at, void *into, size_t size) {
    struct iovec mine = {into, size};
    struct iovec there = {(void *)at, size};
    return process_vm_readv(getpid(), &mine, 1, &there, 1, 0) == (ssize_t)size;
}

__attribute__((no_sanitize("address"))) static _Noreturn void hero_unwind_go(int kind, void *env, int value) {
    hero_cb_hook_left();
    hero_jmp_jump_fn real = atomic_load_explicit(&hero_jmp_real_longjmp, memory_order_relaxed);
    if (kind == HERO_UNWIND__LONGJMP) real = atomic_load_explicit(&hero_jmp_real__longjmp, memory_order_relaxed);
    if (kind == HERO_UNWIND_SIGLONGJMP) real = atomic_load_explicit(&hero_jmp_real_siglongjmp, memory_order_relaxed);
    if (kind == HERO_UNWIND_LONGJMP_CHK) real = atomic_load_explicit(&hero_jmp_real_chk, memory_order_relaxed);
    hero_jmp_go(real, (struct __jmp_buf_tag *)env, value, hero_jmp_sp_of((const struct __jmp_buf_tag *)env), 0);
}
#endif

/* THE JUMPS. Each finds the C library's own first, as a save point does.
 * Under AddressSanitizer none is instrumented (defect d-lane-sig-family-10):
 * clang puts a call to `__asan_handle_no_return` before every call of a
 * function that does not return, `hero_jmp_go` here, and on a coroutine's
 * stack, which ASan was never told of, ASan clears nothing there and writes
 * its warning into a correct program's stderr; what the jump leaves is
 * cleared by `hero_jmp_leaving`, as Darwin's are (`parts/rebind_jump.c`). */
/* THE HOOK'S WORK OFF THE STACK THE JUMP IS MADE ON (defect
 * d-lane-r29measure-3): the unwind asked, the handlers judged and what the
 * jump abandons of route (b'') given back, then the unwind where it is asked,
 * all on the thread's decision stack where it is free
 * (`parts/cbstack.c`'s `hero_cb_hook_run`), `here` the wrapper's own frame on
 * the stack the jump is made on, which every judgment reads; the jump itself
 * is made from that stack once the work is back, as before. Made there, the
 * work ran over the frames standing below a stack C carved from its own
 * frame, its addresses inside the thread's: the unwinder took 8 to 16 KiB in
 * Linux arm64, about 22 KiB on Darwin. */
typedef struct HeroJmpJumping {
    struct __jmp_buf_tag *env;
    int val;
    int kind;
    uintptr_t here;
    uintptr_t t;
    uintptr_t top;
} HeroJmpJumping;


__attribute__((noinline)) static void hero_jmp_jumping(void *arg) {
    HeroJmpJumping *j = (HeroJmpJumping *)arg;
    j->top = hero_handler_top(j->here);
    uintptr_t lo = 0, hi = 0;
    uintptr_t unwinds = hero_jmp_unwinds(j->env, j->here, &lo, &hi);
    j->t = hero_jmp_jump(j->env, j->here);
    if (unwinds != 0) hero_unwind_jump(j->env, j->val, j->kind, unwinds, lo, hi);
}

__attribute__((no_sanitize("address"))) void(longjmp)(struct __jmp_buf_tag env[1], int val) {
    hero_jmp_find();
    HeroJmpJumping j = {env, val, HERO_UNWIND_LONGJMP, (uintptr_t)__builtin_frame_address(0), 0, 0};
    hero_cb_hook_run(&j, hero_jmp_jumping);
    hero_jmp_go(atomic_load_explicit(&hero_jmp_real_longjmp, memory_order_relaxed), env, val, j.t, j.top);
}

__attribute__((no_sanitize("address"))) void(_longjmp)(struct __jmp_buf_tag env[1], int val) {
    hero_jmp_find();
    HeroJmpJumping j = {env, val, HERO_UNWIND__LONGJMP, (uintptr_t)__builtin_frame_address(0), 0, 0};
    hero_cb_hook_run(&j, hero_jmp_jumping);
    hero_jmp_go(atomic_load_explicit(&hero_jmp_real__longjmp, memory_order_relaxed), env, val, j.t, j.top);
}

__attribute__((no_sanitize("address"))) void(siglongjmp)(struct __jmp_buf_tag env[1], int val) {
    hero_jmp_find();
    HeroJmpJumping j = {env, val, HERO_UNWIND_SIGLONGJMP, (uintptr_t)__builtin_frame_address(0), 0, 0};
    hero_cb_hook_run(&j, hero_jmp_jumping);
    hero_jmp_go(atomic_load_explicit(&hero_jmp_real_siglongjmp, memory_order_relaxed), env, val, j.t, j.top);
}

void __longjmp_chk(struct __jmp_buf_tag env[1], int val);
__attribute__((no_sanitize("address"))) void __longjmp_chk(struct __jmp_buf_tag env[1], int val) {
    hero_jmp_find();
    hero_jmp_lacks((const void *)atomic_load_explicit(&hero_jmp_real_chk, memory_order_relaxed), "__longjmp_chk");
    HeroJmpJumping j = {env, val, HERO_UNWIND_LONGJMP_CHK, (uintptr_t)__builtin_frame_address(0), 0, 0};
    hero_cb_hook_run(&j, hero_jmp_jumping);
    hero_jmp_go(atomic_load_explicit(&hero_jmp_real_chk, memory_order_relaxed), env, val, j.t, j.top);
}

/* The switch of contexts, of `call`, from `from` (none for `setcontext`) to
 * `to`, that the wrapper whose frame is `frame` begins: refused where the
 * handler the thread runs now interrupted a switch naming either, else noted
 * until it is seen to end, its note opened by the wrapper before anything
 * else (defect 2871, panel 263's gap, `parts/sigguard.c`). */
static void hero_jmp_switch_begins(HeroSignalStack *own, const char *call, uintptr_t frame, const void *from,
                                   const void *to) {
    HeroSigSwitch next = {frame, 0, 0, (uintptr_t)from, (uintptr_t)to};
    if (!hero_sig_target_range(own, frame, &next.lo, &next.hi)) next.lo = next.hi = 0;
    hero_signal_switch_begin(own, call, &next);
}

/* `sigjump_make.c`: a context `makecontext` made, about to run first, has
 * its function's return sent through `hero_ctx_end` (defect 2868). */
static void hero_ctx_watch_end(const ucontext_t *ucp);

/* A `setcontext` into a context `makecontext` made, that nothing has run,
 * sends its function's return through `hero_ctx_end` first, so its range's
 * end is seen (`sigentries.c`, the life of a range). No
 * redzones in this frame (defect 2853, `parts/rebind_jump.c`'s reason): what
 * it judges runs in `hero_jmp_set`'s, which returns before the switch, and
 * what the switch leaves is cleared as a jump's is (`hero_jmp_leaving`). The
 * C library's own is called, never reached by a tail call, so its frames link
 * to this one while it switches (defect 2871); it returns only where it
 * refused the context. */
__attribute__((used, visibility("hidden"), noinline, no_sanitize("address"))) int
hero_ctx_set_entered(const ucontext_t *ucp, volatile uintptr_t *slots) {
    HeroSignalStack *own = hero_signal_own_now();
    HeroSigSwitch outer;
    if (own != NULL) {
        hero_signal_switch_open(own, (uintptr_t)__builtin_frame_address(0), 0, (uintptr_t)ucp, &outer, slots);
    } else {
        hero_signal_entry_done(slots);
        hero_signal_switch_none(&outer);
    }
    hero_jmp_find();
    hero_jmp_lacks((const void *)atomic_load_explicit(&hero_ctx_real_set, memory_order_relaxed), "setcontext");
    hero_ctx_mask_ready();
    if (own != NULL) {
        hero_jmp_switch_begins(own, "setcontext", (uintptr_t)__builtin_frame_address(0), NULL, ucp);
    }
    uintptr_t top = hero_handler_top((uintptr_t)__builtin_frame_address(0)), t = hero_jmp_set(ucp);
    if (!hero_ctx_recording()) hero_ctx_watch_end(ucp);
    hero_jmp_leaving(top);
    hero_fiber_jump(t);
    /* The context's mask loaded right before the C library's own load, where
     * that one loads none (defect 3368, `sigjump_mask.c`): a signal it opens
     * runs inside the switch noted above. Refused, no switch is made. */
    int r = hero_ctx_mask_load(ucp) != 0 ? -1 : atomic_load_explicit(&hero_ctx_real_set, memory_order_relaxed)(ucp);
    hero_fiber_here();
    if (own != NULL) hero_signal_switch_back(own, &outer, (uintptr_t)__builtin_frame_address(0));
    return r;
}

/* Rule 5: a swap made while a handler stands suspends every standing entry
 * until this frame is resumed, so the wrapper is no tail call; its marks live
 * in its own frame, and only the entries it marked, and that nothing resumed
 * meanwhile, are released when the swap returns here (or fails), by the number
 * each stood under, on whichever thread it returns. The target is judged for a
 * landing in a handler's own frames, which is that handler running (rules 5
 * and 8), and for one in frames already left (rule 6). The C library saves into
 * `oucp` at the call below and the other context returns here through it. A context
 * `makecontext` made, that nothing has run, has its function's return sent
 * through `hero_ctx_end` first, so its range's end is seen (defect 2868);
 * nothing of the context switched to is read once the switch has returned
 * (defect d-lane-d2745-1: the program may have given it back). It carries what the C
 * library's declaration writes after its parameters (`HERO_CTX_SWAP_RETURN`,
 * `sigjump.c`), written before it, where a definition takes attributes. The
 * C library's own is called through `hero_ctx_swap_kept`, which keeps this
 * frame and the entry's off the stack while the swap is away and puts them
 * back before they are read, where a program writing below the context it
 * swapped away from would otherwise have written over them (defect 3214,
 * `sigjump_keep.c`). */
__attribute__((used, visibility("hidden"), noinline, no_sanitize("address"))) HERO_CTX_SWAP_RETURN int
hero_ctx_swap_entered(ucontext_t *restrict oucp, const ucontext_t *restrict ucp, volatile uintptr_t *slots) {
    HeroSignalStack *own = hero_signal_own_now();
    HeroSigSwitch outer;
    if (own != NULL) {
        hero_signal_switch_open(own, (uintptr_t)__builtin_frame_address(0), (uintptr_t)oucp, (uintptr_t)ucp,
                                &outer, slots);
    } else {
        hero_signal_entry_done(slots);
        hero_signal_switch_none(&outer);
    }
    hero_sig_ranges_seen(own, (uintptr_t)__builtin_frame_address(0));
    hero_jmp_find();
    hero_jmp_lacks((const void *)atomic_load_explicit(&hero_ctx_real_swap, memory_order_relaxed), "swapcontext");
    hero_ctx_mask_ready();
    if (own != NULL) {
        hero_jmp_switch_begins(own, "swapcontext", (uintptr_t)__builtin_frame_address(0), oucp, ucp);
    }
    uint64_t marks[HERO_SIG_MARKS];
    unsigned beneath = 0;
    int n = 0;
    uintptr_t toward = 0;
    /* As far down as the stack pointer the C library saves below: the context is
     * landed on there, and a span trimmed to this frame alone, above it, held
     * the landing, so a coroutine that had left a handler by a jump and swapped
     * away from deeper was told it re-entered it (defect 3539). */
    if (!hero_lefts_none()) hero_left_lived(hero_jmp_below() - HERO_CTX_KEPT_FRAME);
    hero_signal_saved_at(own, (uintptr_t)__builtin_frame_address(0));
    hero_cb_saving((uintptr_t)__builtin_frame_address(0));
    if (own != NULL && oucp != NULL && ucp != NULL) {
        bool field = !hero_ctx_recording();
        uintptr_t t = field ? hero_jmp_context_sp(ucp) : 0;
        bool back = false;
        bool known = field;
        if (field) {
            hero_sig_range_entered(t, ucp);
        } else {
            known = hero_jmp_switch_target(own, ucp, hero_sig_range_switched(ucp), &t, &back);
        }
        if (known) toward = t;
        n = hero_signal_swap_leaves(own, (uintptr_t)__builtin_frame_address(0), known ? t : 0, marks, &beneath);
        if (field) {
            hero_sig_reenter(own, t);
        } else {
            /* The C library saves into `oucp` the stack pointer of the call
             * below, `hero_ctx_swap_kept`'s, HERO_CTX_KEPT_FRAME bytes under
             * this frame's own (`sigjump_keep.c`): `hero_jmp_below` called
             * from here, less those bytes, lies under it. */
            hero_jmp_note(oucp, HERO_JMP_CONTEXT_BYTES, hero_jmp_below() - HERO_CTX_KEPT_FRAME);
            if (known) {
                hero_jmp_landed(own, t, back);
            } else {
                hero_jmp_unfollowed(own, ucp, hero_signal_in_any(own));
            }
        }
    } else if (own == NULL && oucp != NULL && ucp != NULL && !hero_ctx_recording()) {
        uintptr_t t = hero_jmp_context_sp(ucp);
        hero_sig_range_entered(t, ucp);
        n = hero_signal_swap_leaves(NULL, (uintptr_t)__builtin_frame_address(0), t, marks, &beneath);
    }
    if (!hero_ctx_recording()) hero_ctx_watch_end(ucp);
    hero_fiber_jump(toward);
    hero_sig_range_moved(own, (uintptr_t)__builtin_frame_address(0), toward);
    /* The thread's mask saved into `oucp` and `ucp`'s loaded right before the
     * C library's own call, where that one does neither (defect 3368,
     * `sigjump_mask.c`). Refused, no switch is made. */
    int r = hero_ctx_mask_trade(oucp, ucp) != 0
                ? -1
                : hero_ctx_swap_kept(atomic_load_explicit(&hero_ctx_real_swap, memory_order_relaxed), oucp, ucp,
                                     hero_ctx_keep_top(own, slots));
    hero_fiber_here();
    /* C may have resumed this frame on another thread (defect 3527): the note is
     * that one's, and so, from now on, is each handler this frame stands in
     * (defect 3539). */
    own = hero_signal_own_anew();
    if (own != NULL) hero_signal_switch_back(own, &outer, (uintptr_t)__builtin_frame_address(0));
    if (n > 0) hero_signal_swapped(own, marks, n, beneath);
    return r;
}

/* THE ENTRIES (defect 2916, `parts/sigguard.c`'s `hero_signal_in_entry`):
 * the program's `swapcontext` and `setcontext` are these few instructions,
 * which keep both contexts in a frame of their own, `from` (0 for
 * `setcontext`) and `to` at `slots`, before any call, then call the wrapper
 * above with `slots`; the wrapper clears them once its note is published. No
 * tail call: the frame the C library saves stays under the wrapper's, and
 * the wrapper returns here for the first or the second time, as `makecontext`'s
 * entry beside it (`sigjump_make.c`) returns to its caller. Elsewhere (no
 * entry of assembly for the architecture, or `HERO_SIG_ENTRY_IN_C`) each is a
 * C function calling the wrapper, and a delivery in its first steps is
 * unseen, as it was before this defect. */
#if defined(HERO_SIG_ENTRY_ASM) && defined(__aarch64__)
__asm__(".text\n.p2align 2\n"
        ".globl swapcontext\n.type swapcontext, %function\n"
        ".globl hero_sig_entry_swap\n.hidden hero_sig_entry_swap\n"
        ".globl hero_sig_entry_swap_back\n.hidden hero_sig_entry_swap_back\n"
        "swapcontext:\n"
        "hero_sig_entry_swap:\n"
        "  adrp x16, hero_sig_entries_open\n"
        "  add x16, x16, :lo12:hero_sig_entries_open\n"
        "1:\n"
        "  ldxr w17, [x16]\n"
        "  add w17, w17, #1\n"
        "  stxr w9, w17, [x16]\n"
        "  cbnz w9, 1b\n"
        "  stp x29, x30, [sp, #-32]!\n"
        "  mov x29, sp\n"
        "  stp x0, x1, [sp, #16]\n"
        "  add x2, sp, #16\n"
        "  bl hero_ctx_swap_entered\n"
        "hero_sig_entry_swap_back:\n"
        "  ldp x29, x30, [sp], #32\n"
        "  ret\n"
        ".size swapcontext, .-swapcontext\n"
        ".p2align 2\n"
        ".globl setcontext\n.type setcontext, %function\n"
        ".globl hero_sig_entry_set\n.hidden hero_sig_entry_set\n"
        ".globl hero_sig_entry_set_back\n.hidden hero_sig_entry_set_back\n"
        "setcontext:\n"
        "hero_sig_entry_set:\n"
        "  adrp x16, hero_sig_entries_open\n"
        "  add x16, x16, :lo12:hero_sig_entries_open\n"
        "1:\n"
        "  ldxr w17, [x16]\n"
        "  add w17, w17, #1\n"
        "  stxr w9, w17, [x16]\n"
        "  cbnz w9, 1b\n"
        "  stp x29, x30, [sp, #-32]!\n"
        "  mov x29, sp\n"
        "  stp xzr, x0, [sp, #16]\n"
        "  add x1, sp, #16\n"
        "  bl hero_ctx_set_entered\n"
        "hero_sig_entry_set_back:\n"
        "  ldp x29, x30, [sp], #32\n"
        "  ret\n"
        ".size setcontext, .-setcontext\n");
#elif defined(HERO_SIG_ENTRY_ASM) && defined(__x86_64__)
__asm__(".text\n.p2align 4\n"
        ".globl swapcontext\n.type swapcontext, @function\n"
        ".globl hero_sig_entry_swap\n.hidden hero_sig_entry_swap\n"
        ".globl hero_sig_entry_swap_back\n.hidden hero_sig_entry_swap_back\n"
        "swapcontext:\n"
        "hero_sig_entry_swap:\n"
        "  endbr64\n"
        "  lock incl hero_sig_entries_open(%rip)\n"
        "  push %rbp\n"
        "  mov %rsp, %rbp\n"
        "  push %rsi\n"
        "  push %rdi\n"
        "  mov %rsp, %rdx\n"
        "  call hero_ctx_swap_entered\n"
        "hero_sig_entry_swap_back:\n"
        "  leave\n"
        "  ret\n"
        ".size swapcontext, .-swapcontext\n"
        ".p2align 4\n"
        ".globl setcontext\n.type setcontext, @function\n"
        ".globl hero_sig_entry_set\n.hidden hero_sig_entry_set\n"
        ".globl hero_sig_entry_set_back\n.hidden hero_sig_entry_set_back\n"
        "setcontext:\n"
        "hero_sig_entry_set:\n"
        "  endbr64\n"
        "  lock incl hero_sig_entries_open(%rip)\n"
        "  push %rbp\n"
        "  mov %rsp, %rbp\n"
        "  push %rdi\n"
        "  push $0\n"
        "  mov %rsp, %rsi\n"
        "  call hero_ctx_set_entered\n"
        "hero_sig_entry_set_back:\n"
        "  leave\n"
        "  ret\n"
        ".size setcontext, .-setcontext\n");
#else
__attribute__((noinline, no_sanitize("address"))) int(setcontext)(const ucontext_t *ucp) {
    return hero_ctx_set_entered(ucp, NULL);
}

__attribute__((noinline, no_sanitize("address"))) HERO_CTX_SWAP_RETURN
int(swapcontext)(ucontext_t *restrict oucp, const ucontext_t *restrict ucp) {
    return hero_ctx_swap_entered(oucp, ucp, NULL);
}
#endif

#endif
