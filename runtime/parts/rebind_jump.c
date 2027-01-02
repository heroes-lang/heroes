/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/rebind_jump.c — Darwin's route D-rebind, part of `parts/rebind.c`
 * (read its module doc first): the jumps, the swaps and the save points this
 * runtime's rewritten slots reach (panel 255's R1, defects 2679, 2702 and
 * 2745; design.md §1.12, §4.19). Needs the files `rebind.c` names before it. */

#if defined(__APPLE__)

/* UNDER ADDRESSSANITIZER A REWRITE THAT DOES NOT RETURN HAS NO REDZONES IN
 * ITS FRAME (defect 2853): instrumented, its frame kept redzones around its
 * locals that only its return would clear, and a jump or a `setcontext` left
 * them in the shadow of the thread's stack, where the next frames read as
 * overflowing a local of a frame that is gone (`stack-buffer-overflow ... in
 * frame #0 hero_rebind_setcontext`, a correct fibre program under `--sanitize`
 * on this Mac). So `setcontext`, the three jumps and the swap (whose context
 * may be abandoned) are `no_sanitize("address")`, and what they judge runs in
 * frames of its own (`hero_rebind_set`, `hero_rebind_jump`, never inlined)
 * that return, clearing theirs, before the switch.
 *
 * AND THE SHADOW OF THE FRAMES THE SWITCH LEAVES IS CLEARED WHERE IT CAN BE,
 * NEVER BY ASKING ASAN ON A STACK IT DOES NOT KNOW (`hero_rebind_leaving`):
 * on the thread's own stack and the alternate stack, which ASan knows,
 * `__asan_handle_no_return` clears from the leaving frame to the stack's top,
 * as ASan's own interceptors do; on a range `makecontext` was handed, which
 * ASan was never told of, this runtime clears from the leaving frame to the
 * range's top itself, and so on the alternate stack a handler still standing
 * began on, which is another thread's where that handler goes on on this one
 * (`hero_handler_alternate`, defect 3539; a thread of C's own asked ASan of it
 * until then); on a stack neither knows, nothing is cleared, as ASan
 * would clear nothing there. Asked on a coroutine's stack, ASan clears nothing
 * and writes `WARNING: ASan is ignoring requested __asan_handle_no_return`
 * into a correct program's stderr: from step 199e's call in `setcontext`
 * (defect d-lane-sig-family-7, the CI's Darwin `--sanitize` leg on 77eb38534)
 * and from ASan's interceptor of each jump (d-lane-sig-family-8), which is
 * why the jumps are the C library's own (`rebind_image.c`). */
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define HERO_REBIND_ASAN 1
void __asan_handle_no_return(void);
void __asan_unpoison_memory_region(void const volatile *addr, size_t size);
#endif
#endif

/* AND THE DEAD BYTES BELOW THE FRAME CLEARED FIRST (lane bpp-land, beside panel 263's R13 item 3; the CI's Linux
 * x86-64 leg of 5c5afd489): `__asan_handle_no_return` asks `sigaltstack` before it clears anything, from a frame of
 * its own below this one, and Linux's sanitizer intercepts that call and checks the bytes it writes. A frame a
 * handler left by `swapcontext` keeps its redzones in the shadow below the frame the program came back to, and
 * there `fixedbugs-2702-a-handler-swapped-away-from-...-form-2-on-the-own-stack` read `stack-buffer-overflow ...
 * WRITE of size 24` in `sigaltstack` under `PlatformUnpoisonStacks`, on the shadow of `gr_raise_deep`'s abandoned
 * 16 KiB pad (x86-64 alone: on arm64 the frames land elsewhere, and Darwin's sanitizer does not intercept
 * `sigaltstack`). Below the frame nothing of the thread's is alive, so the window under it, as far as the stack's
 * own lowest byte, is cleared before the sanitizer is asked. */
#define HERO_REBIND_LEAVING_BELOW ((uintptr_t)64 << 10)
__attribute__((noinline)) static void hero_rebind_leaving(uintptr_t top) {
#if defined(HERO_REBIND_ASAN)
    uintptr_t here = (uintptr_t)__builtin_frame_address(0), lo = 0, hi = 0, al = 0, ah = 0;
    HeroSignalStack *own = hero_rebind_own();
    bool thread = own != NULL && here >= own->lo && here < own->hi;
    bool alternate = !thread && hero_rebind_alt_now(&al, &ah) && here >= al && here < ah;
    if (!thread && !alternate && top == 0) top = hero_handler_top(here);
    if (!thread && !alternate && top > here) hi = top;
    if (!thread && (hero_rebind_live_range(here, &lo, &hi) || hi > here)) {
        __asan_unpoison_memory_region((const void *)here, (size_t)(hi - here));
    } else if (own == NULL || thread || alternate) {
        uintptr_t floor = thread ? own->lo : alternate ? al : 0;
        if (floor != 0 && here > floor) {
            uintptr_t from = here - floor > HERO_REBIND_LEAVING_BELOW ? here - HERO_REBIND_LEAVING_BELOW : floor;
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
 * caller's own frame, once a switch has come back to it (defect 2896). */
static void hero_fiber_jump(uintptr_t t);
static void hero_fiber_here(void);
typedef void (*hero_fiber_real_fn)(void *, int);
static _Noreturn void hero_fiber_leap(hero_fiber_real_fn real, void *env, int val, uintptr_t t);

/* `parts/cbstack.c`, included later: a save point made while a callback's own
 * frames are the innermost. */
static void hero_cb_saving(uintptr_t at);

static uintptr_t hero_rebind_jmp_sp(const void *env) {
    return hero_rebind_strip_d(hero_rebind_word((const unsigned char *)env, HERO_REBIND_SP_WORD * 8) ^
                               atomic_load_explicit(&hero_rebind_key_k, memory_order_relaxed));
}

static uintptr_t hero_rebind_ctx_sp(const void *uc) {
    return hero_rebind_strip_d(hero_rebind_word((const unsigned char *)uc, HERO_REBIND_CTX_SP));
}

/* THE END OF A COROUTINE IS SEEN WHERE ITS FUNCTION RETURNS (defect 2868).
 * Darwin's `makecontext` keeps the context in x19, the function munged by the
 * process's pointer token in x20, and `_ctx_start` in the link register's slot:
 * `_ctx_start` calls the function, then `_ctx_done`, which switches to the
 * context's `uc_link` unseen. At the first switch this file sees into a
 * context `makecontext` made, whose link register still names `_ctx_start`
 * (`hero_rebind_watch_end`), the function moves to x21 and x20 names
 * `hero_rebind_ctx_tramp`, munged by the same token: the trampoline calls the
 * function with every argument as `_ctx_start` set it (the registers and the
 * stack as it left them), then tells the range its coroutine ended, makes the
 * same change to the context `_ctx_done` switches to next and enters the range
 * that one lands on, and returns into `_ctx_start`, which goes on as it would
 * have. `_ctx_start`'s address and the token are read before `main` from a
 * context made there (`rebind_decode.c`); the context is written only at a
 * switch into it, which the C library reads next, so it lives. Until then the
 * end was judged by what the switches made from the range and the context
 * switched to did not show, and a coroutine yielding by a switch the runtime
 * never sees, saving into another context, was judged ended while alive. */
__attribute__((used, visibility("hidden"))) void hero_rebind_ctx_ended(uintptr_t sp, const void *uc);

/* The coroutine of the range holding `sp` returned from its function, seen by
 * `hero_rebind_ctx_tramp` on that range's stack (defect 2868): the range holds
 * no frames of it any more. Here, beside its one caller. Darwin is arm64
 * alone (feature 3172), so the end is seen on every Darwin this file builds
 * for; until then Darwin x86-64 saw no end, and an `#else` gave it a watch
 * that did nothing. */
static void hero_rebind_range_ended(uintptr_t sp) {
    uintptr_t lo = 0, hi = 0;
    int i = hero_rebind_range_slot(sp, &lo, &hi);
    if (i >= 0) atomic_fetch_or_explicit(&hero_rebind_stack_state[i], HERO_REBIND_RANGE_ENDED, memory_order_relaxed);
}

__attribute__((naked)) static void hero_rebind_ctx_tramp(void) {
    __asm__ volatile("mov x22, x30\n\t"
                     "blr x21\n\t"
                     ".private_extern _hero_rebind_ctx_back\n"
                     "_hero_rebind_ctx_back:\n\t"
                     "mov x0, sp\n\t"
                     "mov x1, x19\n\t"
                     "bl _hero_rebind_ctx_ended\n\t"
                     "mov x30, x22\n\t"
                     "ret");
}

/* The return the coroutine's function finds, where `hero_rebind_ctx_tramp`
 * calls it: the second word of the coroutine's base
 * (`hero_rebind_watch_end`). */
extern void hero_rebind_ctx_back(void) __asm__("_hero_rebind_ctx_back");

/* Whether `uc` is the context `makecontext` was handed for the known range
 * holding `at`, a pointer compared, as a switch enters a range
 * (`hero_rebind_range_entered`): the end's watch acts on that context alone,
 * any other there saved by code running in memory a range outlives
 * (`parts/sigjump_make.c`'s watch, defect d-lane-closeprep3-7, where Linux
 * x86-64's read a word of a frame alive now). Here, beside the watch. */
static bool hero_rebind_made_for_range(uintptr_t at, const void *uc) {
    uintptr_t lo = 0, hi = 0;
    int i = hero_rebind_range_slot(at, &lo, &hi);
    return i >= 0 && atomic_load(&hero_rebind_stack_ctx[i]) == (uintptr_t)uc;
}

static void hero_rebind_watch_end(const void *uc) {
    uintptr_t start = atomic_load_explicit(&hero_rebind_ctx_start, memory_order_acquire);
    if (start == 0 || uc == NULL) return;
    unsigned char *c = (unsigned char *)(uintptr_t)uc;
    /* Written only where its registers lie inside it, as the C library's own
     * `makecontext` puts them: a context whose machine context the program
     * keeps elsewhere is left as it is, and its coroutine's end unseen. */
    if (hero_rebind_word(c, HERO_REBIND_CTX_MCONTEXT_WORD) != (uintptr_t)uc + HERO_REBIND_CTX_MCONTEXT) return;
    if (!hero_rebind_made_for_range(hero_rebind_ctx_sp(uc), uc)) return;
    if (hero_rebind_strip_i(hero_rebind_word(c, HERO_REBIND_CTX_LR)) != start) return;
    uintptr_t token = atomic_load_explicit(&hero_rebind_ctx_token, memory_order_relaxed);
    uintptr_t fn = hero_rebind_word(c, HERO_REBIND_CTX_X20) ^ token;
    if (fn == (uintptr_t)hero_rebind_ctx_tramp) return;
    uintptr_t tramp = (uintptr_t)hero_rebind_ctx_tramp ^ token;
    memcpy(c + HERO_REBIND_CTX_X21, &fn, sizeof fn);
    memcpy(c + HERO_REBIND_CTX_X20, &tramp, sizeof tramp);
    /* The coroutine's base (`hero_stack_base_make`, defect 3259), on a range
     * carved from the thread's own stack: Darwin's `makecontext` puts the
     * function's arguments at the stack pointer, which `_ctx_start` reads
     * there, and its frame register at the range's top, from which
     * `_ctx_start` takes its stack back once the function returned (this
     * Mac, 2026-12-12: a context made with ten arguments, both moved down by
     * 16, read every argument and left the two words above it as written).
     * The frame register then names the base, whose first word, 0, ends the
     * chain of records there. Only where both words carry no signature and
     * the top is 16-aligned, as `makecontext` writes them. */
    uintptr_t sp = hero_rebind_word(c, HERO_REBIND_CTX_SP), fp = hero_rebind_word(c, HERO_REBIND_CTX_FP);
    uintptr_t lo = 0, hi = 0;
    int at = hero_rebind_range_slot(sp, &lo, &hi);
    if (at >= 0 && hero_rebind_base_wanted(at) && sp == hero_rebind_strip_d(sp) && fp == hero_rebind_strip_d(fp) &&
        fp == hi && (hi & 15) == 0 && hero_stack_base_make(lo, hi, sp, 0, (uintptr_t)hero_rebind_ctx_back)) {
        uintptr_t moved_sp = sp - 16, moved_fp = hi - 16;
        memcpy(c + HERO_REBIND_CTX_SP, &moved_sp, sizeof moved_sp);
        memcpy(c + HERO_REBIND_CTX_FP, &moved_fp, sizeof moved_fp);
        hero_rebind_base_kept(at, hi - 16, 0, (uintptr_t)hero_rebind_ctx_back);
    }
}

void hero_rebind_ctx_ended(uintptr_t sp, const void *uc) {
    hero_rebind_range_ended(sp);
    const ucontext_t *link = uc != NULL ? ((const ucontext_t *)uc)->uc_link : NULL;
    if (link == NULL) return;
    hero_rebind_watch_end(link);
    hero_rebind_range_entered(hero_rebind_ctx_sp(link), link);
    hero_fiber_jump(hero_rebind_ctx_sp(link));
    hero_rebind_range_moved(hero_rebind_own(), sp, hero_rebind_ctx_sp(link));
}

/* Whether `setcontext` would jump to `uc`: it refuses a context whose size
 * word is 0, and returns, and nothing must be judged left by a jump that does
 * not happen. */
static bool hero_rebind_ctx_valid(const void *uc) {
    return uc != NULL && hero_rebind_word((const unsigned char *)uc, HERO_REBIND_CTX_SIZE_WORD) != 0;
}

/* Route A outside every handler: the target's record asked, nothing read of
 * any buffer; a record naming an entry is a save made inside a handler, and a
 * jump to it now re-enters that handler's frames, whether or not its bytes
 * could be fingerprinted (a refusal is the safe side of a stale record). */
static void hero_rebind_reenter_by_record(HeroSignalStack *own, const void *buf) {
    HeroRebindRecord *r = hero_rebind_record(buf);
    if (r == NULL || atomic_load(&r->entry) == 0) return;
    hero_signal_reentry(own, 0, 0, 0);
}

/* A jump to `buf` no trusted record follows: every entry kept, marked unsure
 * inside a handler; outside every handler, a re-entry where its record names
 * one. */
static void hero_rebind_unfollowed(HeroSignalStack *own, const void *buf, bool standing) {
    if (standing) {
        hero_signal_mark_unsure(own);
    } else {
        hero_rebind_reenter_by_record(own, buf);
    }
}

/* Route A's target for a switch to the context `uc` (rules 4 to 7): the trusted
 * record's frame where one is; else, where `uc` is the very context
 * `makecontext` was handed for a known range (slot `made`), the top of that
 * range, where `makecontext` started it, since any later save into it would
 * have left a record; else none, and false (defect d-lane-ctx-after-1: such a
 * switch, whose record `makecontext` drops, was told as a jump to a buffer the
 * runtime holds no record of). */
static bool hero_rebind_switch_target(HeroSignalStack *own, const void *uc, int made, uintptr_t *t, bool *back) {
    if (hero_rebind_target(own, uc, t, back)) return true;
    if (made < 0 || !hero_rebind_range_top(made, t)) return false;
    *back = false;
    return true;
}

/* The switch of contexts, of `call`, from `from` (none for `setcontext`) to
 * `to`, that the wrapper whose frame is `frame` begins: refused where the
 * handler the thread runs now interrupted a switch naming either, else noted
 * until it is seen to end, its note opened by the wrapper before anything
 * else (defect 2871, panel 263's gap, `parts/sigguard.c`). */
static void hero_rebind_switch_begins(HeroSignalStack *own, const char *call, uintptr_t frame, const void *from,
                                      const void *to) {
    HeroSigSwitch next = {frame, 0, 0, (uintptr_t)from, (uintptr_t)to};
    if (!hero_rebind_target_range(own, frame, &next.lo, &next.hi)) next.lo = next.hi = 0;
    hero_signal_switch_begin(own, call, &next);
}

/* A LANDING ON ANOTHER THREAD'S OWN STACK (defect d-lane-route-sig-1), refused
 * before anything of the jump is judged or made (`parts/sigguard.c`,
 * `hero_signal_jumped_across`); a landing on a coroutine's range is not asked,
 * since a coroutine may be resumed from any thread, nor one made from that very
 * stack, which a switch of contexts brought this thread to: it stays on it. */
static void hero_rebind_across(const HeroSignalStack *own, uintptr_t t, uintptr_t here) {
    uintptr_t lo = 0, hi = 0;
    if (t == 0 || hero_rebind_live_range(t - 1, &lo, &hi)) return;
    if (hero_signal_another(own, t - 1, &lo, &hi) && !(here >= lo && here < hi)) hero_signal_jumped_across();
}

/* A jump of the setjmp family to `env`: its target decoded at every jump,
 * inside a handler or not (one word of a buffer the C library reads next), so
 * a landing in frames already left is seen wherever it happens. Where the
 * decode did not verify, route A's trusted record gives the target, judged
 * the same way (defect 2745). A jump that leaves every handler the thread
 * stood in is asked whether it abandons this runtime's allocator
 * (`parts/sigguard.c`, panel 258's R1). The handlers the jump passes over
 * are judged before what it abandons of route (b'') is given back, as on
 * Linux (`parts/sigjump_save.c`, `hero_jmp_jump`; panel 264's R1). */
/* `parts/cbstack.c`, included later: what a jump abandons of route (b''). */
static void hero_cb_jumped(uintptr_t target, uintptr_t here);
/* And a jump's hook's work run on the thread's decision stack where it is
 * free, and its hold given back (defect d-lane-r29measure-3). */
static void hero_cb_hook_run(void *arg, void (*fn)(void *));
static void hero_cb_hook_left(void);

__attribute__((noinline)) static uintptr_t hero_rebind_jump(const void *env, uintptr_t here) {
    HeroSignalStack *own = hero_rebind_own();
    if (own == NULL || env == NULL) {
        if (env != NULL && !hero_signal_none() && hero_rebind_decoding(HERO_REBIND_JMP)) {
            hero_signal_judge_bare(here, hero_rebind_jmp_sp(env), true);
        }
        hero_rebind_range_moved(own, here, 0);
        return 0;
    }
    hero_rebind_ranges_seen(own, here);
    uintptr_t judged = 0;
    hero_left_lived(here);
    bool standing = hero_signal_standing_at(own, here);
    if (hero_rebind_decoding(HERO_REBIND_JMP)) {
        uintptr_t t = hero_rebind_jmp_sp(env);
        hero_rebind_across(own, t, here);
        judged = t;
        hero_signal_switch_left(own, t);
        if (standing || hero_signal_elsewhere(own, t)) hero_signal_judge(own, t, false, here);
        hero_cb_jumped(t, here);
        hero_rebind_reenter_at(own, t, here);
        hero_rebind_range_moved(own, here, t);
    } else {
        uintptr_t t = 0;
        bool back = false;
        if (hero_rebind_target(own, env, &t, &back)) {
            hero_rebind_across(own, t, here);
            judged = t;
            hero_signal_switch_left(own, t);
            if (standing || hero_signal_elsewhere(own, t)) hero_signal_judge(own, t, true, here);
            hero_cb_jumped(t, here);
            hero_rebind_landed_at(own, t, back, here);
            hero_rebind_range_moved(own, here, t);
        } else {
            hero_rebind_unfollowed(own, env, standing);
            hero_rebind_range_moved(own, here, 0);
        }
    }
    if (standing && !hero_signal_in_any(own)) hero_signal_jump_checked();
    return judged;
}

/* Rule 6 for `setcontext` to `uc`: a target on a coroutine's stack (a known
 * range) leaves the entries on that range above it and holds every other
 * until its handler ends; any other target is a jump. The target judged, 0
 * where none was. */
__attribute__((noinline)) static uintptr_t hero_rebind_set(const void *uc) {
    HeroSignalStack *own = hero_rebind_own();
    if (own == NULL || !hero_rebind_ctx_valid(uc)) {
        if (own == NULL && hero_rebind_ctx_valid(uc) && hero_rebind_decoding(HERO_REBIND_CTX)) {
            /* A coroutine a thread of C's begins is a live range too: a thread of
             * the program's may go on with it, and with a handler begun in it. */
            uintptr_t t = hero_rebind_ctx_sp(uc), lo = 0, hi = 0;
            hero_rebind_range_entered(t, uc);
            if (!hero_signal_none()) {
                hero_signal_judge_bare((uintptr_t)__builtin_frame_address(0), t, !hero_rebind_live_range(t, &lo, &hi));
            }
        }
        hero_rebind_range_moved(own, (uintptr_t)__builtin_frame_address(0), 0);
        return 0;
    }
    hero_rebind_ranges_seen(own, (uintptr_t)__builtin_frame_address(0));
    hero_left_lived((uintptr_t)__builtin_frame_address(0));
    bool standing = hero_signal_standing_at(own, (uintptr_t)__builtin_frame_address(0));
    uintptr_t t = 0;
    bool back = false;
    bool route_c = hero_rebind_decoding(HERO_REBIND_CTX);
    if (route_c) {
        t = hero_rebind_ctx_sp(uc);
        hero_rebind_range_entered(t, uc);
    } else {
        int made = hero_rebind_range_switched(uc);
        if (!hero_rebind_switch_target(own, uc, made, &t, &back)) {
            hero_rebind_unfollowed(own, uc, standing);
            if (standing && !hero_signal_in_any(own)) hero_signal_jump_checked();
            hero_rebind_range_moved(own, (uintptr_t)__builtin_frame_address(0), 0);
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
     * the 3,856th at 256 KiB where `main` ran 20,000): a target on the very
     * range the switch leaves is a jump within one stack, as a `longjmp` there
     * is, and abandons the callbacks whose frames lie below it. A target on a
     * coroutine's stack the switch is not made from is a switch to another
     * stack, and the callbacks it leaves are suspended, to be resumed, whatever
     * the order of their addresses: a coroutine's stack carved from the thread's
     * own above a callback lies above that callback's frames, and was given back
     * where the frames' order alone was asked (lane bpp-hmc's `carved` shape).
     * A target on no coroutine's stack is asked as before, `hero_cb_jumped`
     * then giving back only what stands on the stack the switch is made from. */
    hero_rebind_across(own, t, (uintptr_t)__builtin_frame_address(0));
    uintptr_t here = (uintptr_t)__builtin_frame_address(0), cb_lo = 0, cb_hi = 0, at_lo = 0, at_hi = 0;
    bool gives_back = !hero_rebind_live_range(t, &cb_lo, &cb_hi) ||
                      (hero_rebind_live_range(here, &at_lo, &at_hi) && at_lo == cb_lo && at_hi == cb_hi);
    /* The handlers judged first, then the records given back, as at a jump
     * of the setjmp family (`hero_rebind_jump`, panel 264's R1). */
    if (standing || hero_signal_elsewhere(own, t)) hero_signal_judge_set(own, t, !route_c, here);
    if (gives_back) hero_cb_jumped(t, here);
    if (route_c) {
        hero_rebind_reenter(own, t);
    } else {
        hero_rebind_landed(own, t, back);
    }
    if (standing && !hero_signal_in_any(own)) hero_signal_jump_checked();
    hero_rebind_range_moved(own, here, t);
    return t;
}

/* THE CONTEXT'S MASK IS ITS OWN THREAD'S ALONE (defect d-lane-fakestack-1),
 * as a jump's is (`hero_rebind_masked`, below): where `rebind_decode.c` read
 * `setcontext`'s words and found its load, a context is loaded as the C
 * library loads it, its size word asked first, the mask it keeps given to the
 * calling thread by `pthread_sigmask` where the C library's `sigprocmask`
 * gave it to every thread, then the load, which touches no mask. Elsewhere
 * the C library's own, as before this defect. Uninstrumented, as every jump
 * here is: the load leaves this frame for good. */
__attribute__((no_sanitize("address"))) static int hero_rebind_set_masked(const void *context) {
    hero_rebind_load_fn load = atomic_load_explicit(&hero_rebind_real__setcontext, memory_order_acquire);
    const unsigned char *uc = (const unsigned char *)context;
    if (load == NULL || uc == NULL || hero_rebind_word(uc, HERO_REBIND_CTX_SIZE_WORD) == 0) {
        return atomic_load_explicit(&hero_rebind_real_setcontext, memory_order_relaxed)(context);
    }
    uint32_t mask = hero_rebind_word32(uc, HERO_REBIND_CTX_MASK);
    sigset_t set;
    sigemptyset(&set);
    memcpy(&set, &mask, sizeof set < sizeof mask ? sizeof set : sizeof mask);
    pthread_sigmask(SIG_SETMASK, &set, NULL);
    load((void *)(uintptr_t)(uc + HERO_REBIND_CTX_MCONTEXT));
    __builtin_unreachable();
}

/* `swapcontext` as the C library makes it, its load the one above: the mark
 * in bit 31 of `from`'s first word cleared, `from`'s link kept across the
 * save, which clears it, and the mark set before the load, so the save's
 * second return, when the program switches back to `from`, returns 0 here.
 * Never a tail call: the frame the save holds stays under the load. */
__attribute__((noinline, no_sanitize("address"), disable_tail_calls)) static int
hero_rebind_swap_masked(void *from, const void *to) {
    /* A span trimmed as far down as the stack pointer the save below holds, this
     * frame's: the context is landed on there, and a span trimmed to the hook's
     * frame alone, above it, held the landing, so a coroutine that had left a
     * handler by a jump and swapped away from deeper was told it re-entered it
     * (defect 3539). The C library's own swap saves inside a frame of its own,
     * which lies in the bytes below that the calls above have written over. */
    bool own_swap = atomic_load_explicit(&hero_rebind_real__setcontext, memory_order_acquire) == NULL;
    if (!hero_lefts_none()) hero_left_lived(hero_rebind_below() - (own_swap ? 256 : 0));
    if (own_swap) {
        return atomic_load_explicit(&hero_rebind_real_swapcontext, memory_order_relaxed)(from, to);
    }
    if (from == NULL || to == NULL) {
        errno = EINVAL;
        return -1;
    }
    volatile uint32_t *mark = (volatile uint32_t *)((unsigned char *)from + HERO_REBIND_CTX_ONSTACK_WORD);
    *mark &= 0x7fffffffu;
    void *link;
    memcpy(&link, (unsigned char *)from + HERO_REBIND_CTX_LINK, sizeof link);
    int r = atomic_load_explicit(&hero_rebind_real_getcontext, memory_order_relaxed)(from);
    memcpy((unsigned char *)from + HERO_REBIND_CTX_LINK, &link, sizeof link);
    if (r != 0) return r;
    if ((*mark & 0x80000000u) != 0) return 0;
    *mark |= 0x80000000u;
    return hero_rebind_set_masked(to);
}

/* Rule 5: a swap made while a handler stands suspends every standing entry
 * until this frame is resumed, so the wrapper is no tail call; its marks live
 * in its own frame, and only the entries it marked, and that nothing resumed
 * meanwhile, are released when the swap returns here (or fails), by the number
 * each stood under, on whichever thread it returns. The target is judged for a
 * landing in a handler's own frames, which is that handler running (rules 5
 * and 8), and for one in frames already left (rule 6). A context `makecontext` made, that
 * nothing has run, has its function called through `hero_rebind_ctx_tramp`
 * first, so its range's end is seen (defect 2868); nothing of the context
 * switched to is read once the switch has returned (defect d-lane-d2745-1:
 * the program may have given it back). */
__attribute__((used, visibility("hidden"), noinline, no_sanitize("address"))) int
hero_rebind_swap_entered(void *from, const void *to, volatile uintptr_t *slots) {
    HeroSignalStack *own = hero_signal_own_now();
    HeroSigSwitch outer;
    if (own != NULL) {
        hero_signal_switch_open(own, (uintptr_t)__builtin_frame_address(0), (uintptr_t)from, (uintptr_t)to, &outer,
                                slots);
    } else {
        hero_signal_entry_done(slots);
        hero_signal_switch_none(&outer);
    }
    hero_rebind_ranges_seen(own, (uintptr_t)__builtin_frame_address(0));
    uint64_t marks[HERO_SIG_MARKS];
    unsigned beneath = 0;
    int n = 0;
    uintptr_t entered = 0;
    uintptr_t toward = 0;
    if (own != NULL) {
        hero_rebind_switch_begins(own, "swapcontext", (uintptr_t)__builtin_frame_address(0), from, to);
    }
    hero_left_lived((uintptr_t)__builtin_frame_address(0));
    hero_signal_saved_at(own, (uintptr_t)__builtin_frame_address(0));
    hero_cb_saving((uintptr_t)__builtin_frame_address(0));
    if (own != NULL && from != NULL && hero_rebind_ctx_valid(to)) {
        bool field = hero_rebind_decoding(HERO_REBIND_CTX);
        uintptr_t t = 0;
        bool back = false;
        bool known = field;
        if (field) {
            entered = hero_rebind_ctx_sp(to);
            toward = entered;
            hero_rebind_range_entered(entered, to);
        } else {
            known = hero_rebind_switch_target(own, to, hero_rebind_range_switched(to), &t, &back);
            if (known) toward = t;
        }
        n = hero_signal_swap_leaves(own, (uintptr_t)__builtin_frame_address(0), toward, marks, &beneath);
        if (field) {
            hero_rebind_reenter(own, entered);
        } else {
            /* The C library saves into `from` this frame's own stack pointer,
             * at the call below: `hero_rebind_below` called from here lies
             * under it. */
            hero_rebind_note(from, hero_rebind_below());
            if (known) {
                hero_rebind_landed(own, t, back);
            } else {
                hero_rebind_unfollowed(own, to, hero_signal_in_any(own));
            }
        }
    } else if (own == NULL && from != NULL && hero_rebind_ctx_valid(to) && hero_rebind_decoding(HERO_REBIND_CTX)) {
        entered = hero_rebind_ctx_sp(to);
        hero_rebind_range_entered(entered, to);
        n = hero_signal_swap_leaves(NULL, (uintptr_t)__builtin_frame_address(0), entered, marks, &beneath);
    }
    if (hero_rebind_decoding(HERO_REBIND_CTX) && hero_rebind_ctx_valid(to)) hero_rebind_watch_end(to);
    hero_fiber_jump(toward);
    hero_rebind_range_moved(own, (uintptr_t)__builtin_frame_address(0), toward);
    int r = hero_rebind_swap_masked(from, to);
    hero_fiber_here();
    /* C may have resumed this frame on another thread (defect 3527): the note is
     * that one's, and so, from now on, is each handler this frame stands in
     * (defect 3539). */
    own = hero_signal_own_anew();
    if (own != NULL) hero_signal_switch_back(own, &outer, (uintptr_t)__builtin_frame_address(0));
    if (n > 0) hero_signal_swapped(own, marks, n, beneath);
    return r;
}

/* THE FRAMES A JUMP ABANDONS ARE UNWOUND FIRST (panel 258's R2,
 * `parts/unwind.c`), where the jump is made outside every handler, by no
 * standing entry, and its target is decoded: the stack pointer it will
 * install, read before `hero_rebind_jump` judges the handlers, or 0 where the
 * unwind is not asked. */
static uintptr_t hero_rebind_unwinds(const void *env, uintptr_t here, uintptr_t *lo, uintptr_t *hi) {
    HeroSignalStack *own = hero_rebind_own();
    if (own == NULL || env == NULL || hero_signal_in_any(own) || !hero_rebind_decoding(HERO_REBIND_JMP)) return 0;
    /* And only from the thread's own stack to a target on it, never from a
     * stack `makecontext` was handed or one the runtime does not know (a
     * coroutine's, leaving for good or switching by a jump). */
    uintptr_t t = hero_rebind_jmp_sp(env), rl = 0, rh = 0;
    if (here < own->lo || here >= own->hi || t <= here || t >= own->hi) return 0;
    if (hero_rebind_live_range(here, &rl, &rh)) return 0;
    *lo = own->lo;
    *hi = own->hi;
    return t;
}

/* `parts/unwind.c`'s reads of frames and code, by the kernel, as this route
 * reads a context's word (`hero_rebind_ctx_word`). */
static bool hero_unwind_peek(uintptr_t at, void *into, size_t size) {
    mach_vm_size_t got = 0;
    return mach_vm_read_overwrite(mach_task_self(), (mach_vm_address_t)at, size, (mach_vm_address_t)(uintptr_t)into,
                                  &got) == KERN_SUCCESS &&
           got == size;
}

/* THE MASK A JUMP GIVES BACK IS ITS OWN THREAD'S ALONE (defect
 * d-lane-route-sig-1). Darwin's `longjmp`, and `siglongjmp` of a buffer saved
 * with its mask, give the mask back by `sigprocmask`, which Darwin applies to
 * every thread of the process, never the calling one alone, where Linux's is
 * the calling thread's and POSIX's `pthread_sigmask` names that thread
 * (measured on this Mac: `main`'s `sigprocmask(SIG_SETMASK, ...)`, its
 * `sigsetjmp(env, 1)` and `siglongjmp`, and its `setjmp` and `longjmp` each
 * let a second thread's held SIGALRM through; its `pthread_sigmask` did not).
 * So a watchdog's first jump on `main` gave every thread `main`'s mask, a
 * thread the program had told to hold the alarm took the next one, and its
 * handler jumped to `main`'s buffer from that thread: two threads on one
 * stack, refused in false words, a sanitizer's deadly signal, a null read or a
 * hang, at every build form (the draft's shapes, 3 of 3 each). And a mask set
 * on one thread so lifts what this runtime holds on another, where it holds
 * every signal while it changes a record a handler reads.
 *
 * So each jump here gives the mask its buffer keeps to the jumping thread
 * alone, as `pthread_sigmask` does, then the thread's on-the-alternate-stack
 * flag as the C library's `_sigunaltstack` does, then jumps by the C library's
 * own `_longjmp`, which touches no mask: the C library's `longjmp` in that
 * order, with the one call that reached every thread made the calling
 * thread's. Only where the words were read before `main`
 * (`hero_rebind_mask_read`, `rebind_decode.c`); elsewhere the C library's
 * own jump, as before this defect. */
#define HERO_REBIND_SET_ALT_STACK 0x40000000
#define HERO_REBIND_RESET_ALT_STACK ((int)0x80000000u)

__attribute__((noreturn, no_sanitize("address"))) static void hero_rebind_masked(void *env, int value) {
    const unsigned char *buf = (const unsigned char *)env;
    uint32_t mask = hero_rebind_word32(buf, HERO_REBIND_JMP_MASK);
    sigset_t set;
    memcpy(&set, &mask, sizeof set < sizeof mask ? sizeof set : sizeof mask);
    pthread_sigmask(SIG_SETMASK, &set, NULL);
    (void)__sigreturn(NULL,
                      (hero_rebind_word32(buf, HERO_REBIND_JMP_ONSTACK) & SS_ONSTACK) != 0 ? HERO_REBIND_SET_ALT_STACK
                                                                                          : HERO_REBIND_RESET_ALT_STACK,
                      0);
    atomic_load_explicit(&hero_rebind_real__longjmp, memory_order_relaxed)((int *)env, value);
    __builtin_unreachable();
}

/* The jump a wrapper makes for `kind` once it has judged it: the masked one
 * above where a mask is given back and its words were read, the C library's
 * `_longjmp` where none is, the C library's own jump where the words were not
 * read. */
static hero_fiber_real_fn hero_rebind_jump_of(int kind, const void *env) {
    bool read = atomic_load_explicit(&hero_rebind_mask_read, memory_order_acquire) != 0;
    hero_rebind_jump_fn real = atomic_load_explicit(&hero_rebind_real__longjmp, memory_order_relaxed);
    if (kind == HERO_UNWIND_SIGLONGJMP) {
        if (!read) {
            real = atomic_load_explicit(&hero_rebind_real_siglongjmp, memory_order_relaxed);
        } else if (hero_rebind_word32((const unsigned char *)env, HERO_REBIND_JMP_SAVED) != 0) {
            return hero_rebind_masked;
        }
    } else if (kind == HERO_UNWIND_LONGJMP) {
        if (read) return hero_rebind_masked;
        real = atomic_load_explicit(&hero_rebind_real_longjmp, memory_order_relaxed);
    }
    return (hero_fiber_real_fn)real;
}

/* A JUMP THAT LEAVES THE ALTERNATE STACK IS MADE FROM THE STACK IT LANDS ON
 * (defect d-lane-sighold-2). Darwin's kernel keeps whether a thread runs on
 * its alternate stack as a flag of the thread's, set where a delivery takes
 * the thread there and given back by the jump out (`hero_rebind_masked`'s
 * `__sigreturn`, the C library's `_sigunaltstack`), never read from the stack
 * pointer as Linux's is. Between that give-back and the move of the stack
 * pointer the thread runs on the alternate stack while the kernel holds it
 * off it, and the mask the jump gave back just before lets a signal in, which
 * the kernel then delivers at the alternate stack's top, its frames laid over
 * the live frames of the jump making it. Measured on this Mac (lane
 * sigjudge's probe, the four-threads watchdog's alternate-stack round at
 * -O2, 5 refusals of 5): the handler's interrupted stack pointer read at
 * `__sigreturn` called from the masked jump, on the alternate stack 0x190
 * bytes below the handler's own frame, the call it interrupted taken for one
 * on the alternate stack, and its jump back to the loop judged to leave the
 * handler's frames (OFFSTACK's words, 3 runs of 20). And a handler that
 * returned there resumed the jump in frames it had overwritten: beside the
 * watchdog a second alarm on the same alternate stack whose handler counts
 * and returns (the lane's `hz.hero`, 20,000 jumps), at -O0 6 runs of 10
 * ended by SIGSEGV with nothing said, in `_longjmp`, a pointer read from the
 * jump's own frame failing its authentication (the crash report), and at -O2
 * 2 of 10 refused at C's return in OFFSTACK's words; with the move, 10 of 10
 * right at each.
 *
 * So, without the sanitizer (whose build leaves by `hero_fiber_leap` alone,
 * `parts/sigfiber.c`, defect d-lane-route-1; the leap stands in every build
 * since defect 3248, and here it is the one made where this move is not),
 * a jump made on the alternate stack registered now that lands off it, on a
 * stack this runtime knows with `HERO_REBIND_LEAVE_ROOM` below the landing,
 * leaves first: every signal but a fault's held, the buffer copied into the
 * frame that moves (a buffer in frames the jump abandons, on either stack, is
 * read nowhere after), the stack pointer moved below the landing, where
 * nothing lives once the jump is made, the mask the thread had given back
 * there, and the jump made from there. A signal taken anywhere in it is
 * delivered where the kernel's flag says, either way off every frame the jump
 * still runs in, and the call it interrupted is read below the landing, on
 * the stack the jump lands on: a jump of its handler's back to that landing
 * lands back in that call. The move takes the target the wrapper judged,
 * never a decode that did not verify, and copies a buffer only where its
 * words were read before `main` (`hero_rebind_mask_read`). Not reached,
 * said: a jump onto a stack of unknown extent or with less room below its
 * landing, a thread nothing claimed, a Darwin whose words did not read so,
 * and a `setcontext`, whose context the C library loads the same way (its
 * flag, its mask, then its stack pointer; unrun). */
#if defined(__aarch64__) && !defined(HERO_REBIND_ASAN)
#define HERO_REBIND_LEAVE_GAP ((uintptr_t)256)
#define HERO_REBIND_LEAVE_ROOM ((uintptr_t)8 << 10)
/* The bytes of a buffer a jump of the setjmp family reads here: `jmp_buf`'s
 * whole, the mask, the save's flag and the alternate-stack flag at its end
 * (`rebind_decode.c`). */
#define HERO_REBIND_JMP_BYTES 192
_Static_assert(sizeof(jmp_buf) == HERO_REBIND_JMP_BYTES, "a buffer of the setjmp family is copied whole");
_Static_assert(HERO_REBIND_JMP_ONSTACK + 4 <= HERO_REBIND_JMP_BYTES, "the words a jump reads lie in the copy");

typedef struct {
    _Alignas(16) unsigned char buf[HERO_REBIND_JMP_BYTES];
    hero_fiber_real_fn real;
    int val;
    sigset_t was;
} HeroRebindLeave;

/* `fn(arg)` called with the stack pointer at `sp`, no frame record above it;
 * `fn` never returns (the twin of `parts/sigfiber.c`'s `hero_fiber_on`,
 * which takes that file's record). */
void hero_rebind_leave_on(uintptr_t sp, HeroRebindLeave *arg, void (*fn)(HeroRebindLeave *));
__asm__(".text\n.p2align 2\n.globl _hero_rebind_leave_on\n.private_extern _hero_rebind_leave_on\n"
        "_hero_rebind_leave_on:\n"
        "mov sp, x0\n"
        "mov x29, xzr\n"
        "mov x30, xzr\n"
        "mov x0, x1\n"
        "br x2\n");

/* `parts/cbstack.c`, later in this unit: the signals a held jump's hook held,
 * let in once the jump stands on the stack it lands on (defect 3248). */
static void hero_cb_hook_unmask(void);

/* On the stack the jump lands on: the move's record copied into this frame
 * before any signal is let in, then the thread's mask given back, and the
 * hook's hold with it where the jump's hook held one (`hero_cb_hook_hold`,
 * defect 3248: until then it was given back where the hook's work ended, on
 * the alternate stack, before this move), and the jump made. */
__attribute__((noreturn, no_sanitize("address"))) static void hero_rebind_left(HeroRebindLeave *from) {
    HeroRebindLeave l;
    memcpy(&l, from, sizeof l);
    pthread_sigmask(SIG_SETMASK, &l.was, NULL);
    hero_cb_hook_unmask();
    l.real(l.buf, l.val);
    __builtin_unreachable();
}

/* The stack pointer a jump to `judged` made from the caller's frame moves to
 * first, where it leaves the alternate stack for a stack this runtime knows
 * with room below the landing; 0 where it is made as before. The kernel is
 * asked for the alternate stack only on a thread a handler ran on one of
 * (`alt_seen`): asked at every jump, it
 * cost a jump outside every handler about 100 ns more, 356 to 387 against 251
 * to 266 (`siglongjmp` and `longjmp` of a buffer saved with its mask, -O2,
 * this Mac, lane sigjudge's `jc.hero`). */
static uintptr_t hero_rebind_leave_at(uintptr_t judged) {
    uintptr_t here = (uintptr_t)__builtin_frame_address(0), al = 0, ah = 0, lo = 0, hi = 0;
    HeroSignalStack *own = hero_rebind_own();
    if (own == NULL || judged == 0 || !own->alt_seen) return 0;
    if (atomic_load_explicit(&hero_rebind_mask_read, memory_order_acquire) == 0) return 0;
    if (!hero_rebind_alt_now(&al, &ah) || here < al || here >= ah) return 0;
    if (judged - 1 >= al && judged - 1 < ah) return 0;
    /* A jump lands on this thread's stacks, which its own record names: never
     * the registry's 8,192 slots on a jump's path (defect 3316). */
    if (!hero_rebind_target_range(own, judged - 1, &lo, &hi) && !hero_cb_mine_of(judged - 1, &lo, &hi)) return 0;
    uintptr_t at = (judged - HERO_REBIND_LEAVE_GAP) & ~(uintptr_t)15;
    if (judged > hi || at < lo || at - lo < HERO_REBIND_LEAVE_ROOM) return 0;
    return at;
}

/* The move off the alternate stack, at `at`: its record, a copy of the
 * buffer among it, in a frame of its own, made only where the jump leaves
 * that stack, so the jump of every other wrapper keeps to a small frame on
 * the stack C jumped from (defect d-lane-r29measure-3: the record's 304 bytes
 * were the largest frame a jump's hook still made there). */
__attribute__((noreturn, noinline, no_sanitize("address"))) static void hero_rebind_leap_off(hero_fiber_real_fn real,
                                                                                            void *env, int value,
                                                                                            uintptr_t at) {
    HeroRebindLeave l;
    sigset_t all;
    sigfillset(&all);
    sigdelset(&all, SIGSEGV);
    sigdelset(&all, SIGBUS);
    sigdelset(&all, SIGILL);
    sigdelset(&all, SIGFPE);
    sigdelset(&all, SIGTRAP);
    pthread_sigmask(SIG_SETMASK, &all, &l.was);
    memcpy(l.buf, env, sizeof l.buf);
    l.real = real;
    l.val = value;
    hero_rebind_leave_on(at, &l, hero_rebind_left);
    __builtin_unreachable();
}

/* The jump a wrapper makes once it is judged, `judged` its target as the
 * wrapper judged it (0 for none): moved first where it leaves the alternate
 * stack (above), else made by `hero_fiber_leap` with `t`. */
__attribute__((noreturn, noinline, no_sanitize("address"))) static void hero_rebind_leap(hero_fiber_real_fn real,
                                                                                        void *env, int value,
                                                                                        uintptr_t t,
                                                                                        uintptr_t judged) {
    uintptr_t at = hero_rebind_leave_at(judged);
    if (at != 0) hero_rebind_leap_off(real, env, value, at);
    hero_fiber_leap(real, env, value, t);
}
#else
__attribute__((noreturn, no_sanitize("address"))) static void hero_rebind_leap(hero_fiber_real_fn real, void *env,
                                                                              int value, uintptr_t t,
                                                                              uintptr_t judged) {
    (void)judged;
    hero_fiber_leap(real, env, value, t);
}
#endif

/* The shadow `parts/unwind.c` clears before its unwind, as a jump's is. */
static void hero_unwind_clear(void) { hero_rebind_leaving(0); }

/* The jump `parts/unwind.c`'s stop makes: the C library's own, after the
 * shadow of what it leaves is cleared, as every wrapper below does; its
 * target judged only where the decode verified. */
__attribute__((no_sanitize("address"))) static _Noreturn void hero_unwind_go(int kind, void *env, int value) {
    hero_cb_hook_left();
    hero_rebind_leaving(0);
    uintptr_t t = hero_rebind_jmp_sp(env);
    hero_rebind_leap(hero_rebind_jump_of(kind, env), env, value, t, hero_rebind_decoding(HERO_REBIND_JMP) ? t : 0);
}

/* THE JUMPS' HOOK, ITS WORK OFF THE STACK THE JUMP IS MADE ON (defect
 * d-lane-r29measure-3): the unwind asked, the handlers judged and what the
 * jump abandons of route (b'') given back, then the unwind where it is asked,
 * all on the thread's decision stack where it is free
 * (`parts/cbstack.c`'s `hero_cb_hook_run`), `here` the wrapper's own frame on
 * the stack the jump is made on, which every judgment reads; the jump itself
 * is made from that stack once the work is back, as before. Made there, the
 * work ran over the frames standing below a stack C carved from its own
 * frame, its addresses inside the thread's: the unwinder alone took about
 * 22 KiB. */
typedef struct HeroRebindJumping {
    int *env;
    int value;
    int kind;
    uintptr_t here;
    uintptr_t t;
    uintptr_t top;
} HeroRebindJumping;


__attribute__((noinline)) static void hero_rebind_jumping(void *arg) {
    HeroRebindJumping *j = (HeroRebindJumping *)arg;
    j->top = hero_handler_top(j->here);
    uintptr_t lo = 0, hi = 0;
    uintptr_t unwinds = hero_rebind_unwinds(j->env, j->here, &lo, &hi);
    j->t = hero_rebind_jump(j->env, j->here);
    if (unwinds != 0) hero_unwind_jump(j->env, j->value, j->kind, unwinds, lo, hi);
}

__attribute__((noreturn, no_sanitize("address"))) static void hero_rebind_siglongjmp(int *env, int value) {
    HeroRebindJumping j = {env, value, HERO_UNWIND_SIGLONGJMP, (uintptr_t)__builtin_frame_address(0), 0, 0};
    hero_cb_hook_run(&j, hero_rebind_jumping);
    hero_rebind_leaving(j.top);
    hero_rebind_leap(hero_rebind_jump_of(HERO_UNWIND_SIGLONGJMP, env), env, value, j.t, j.t);
}

__attribute__((noreturn, no_sanitize("address"))) static void hero_rebind_longjmp(int *env, int value) {
    HeroRebindJumping j = {env, value, HERO_UNWIND_LONGJMP, (uintptr_t)__builtin_frame_address(0), 0, 0};
    hero_cb_hook_run(&j, hero_rebind_jumping);
    hero_rebind_leaving(j.top);
    hero_rebind_leap(hero_rebind_jump_of(HERO_UNWIND_LONGJMP, env), env, value, j.t, j.t);
}

__attribute__((noreturn, no_sanitize("address"))) static void hero_rebind__longjmp(int *env, int value) {
    HeroRebindJumping j = {env, value, HERO_UNWIND__LONGJMP, (uintptr_t)__builtin_frame_address(0), 0, 0};
    hero_cb_hook_run(&j, hero_rebind_jumping);
    hero_rebind_leaving(j.top);
    hero_fiber_leap((hero_fiber_real_fn)atomic_load_explicit(&hero_rebind_real__longjmp, memory_order_relaxed), env, value,
                    j.t);
}

/* A context `makecontext` made, that nothing has run, has its function called
 * through `hero_rebind_ctx_tramp` first, so its range's end is seen
 * (`rebind_entries.c`, the life of a range). The C library's own is called, never reached by a tail call, so its frames link
 * to this one while it switches (defect 2871); it returns only where it
 * refused the context. */
__attribute__((used, visibility("hidden"), noinline, no_sanitize("address"))) int
hero_rebind_set_entered(const void *context, volatile uintptr_t *slots) {
    HeroSignalStack *own = hero_signal_own_now();
    HeroSigSwitch outer;
    if (own != NULL) {
        hero_signal_switch_open(own, (uintptr_t)__builtin_frame_address(0), 0, (uintptr_t)context, &outer, slots);
        hero_rebind_switch_begins(own, "setcontext", (uintptr_t)__builtin_frame_address(0), NULL, context);
    } else {
        hero_signal_entry_done(slots);
        hero_signal_switch_none(&outer);
    }
    uintptr_t top = hero_handler_top((uintptr_t)__builtin_frame_address(0)), t = hero_rebind_set(context);
    if (hero_rebind_decoding(HERO_REBIND_CTX) && hero_rebind_ctx_valid(context)) hero_rebind_watch_end(context);
    hero_rebind_leaving(top);
    hero_fiber_jump(t);
    int r = hero_rebind_set_masked(context);
    hero_fiber_here();
    if (own != NULL) hero_signal_switch_back(own, &outer, (uintptr_t)__builtin_frame_address(0));
    return r;
}

/* THE ENTRIES (defect 2916, `parts/sigguard.c`'s `hero_signal_in_entry`), as
 * Linux's (`sigjump_save.c`): the slots a program's `swapcontext` and
 * `setcontext` are bound to (`rebind_image.c`) are these few instructions,
 * which keep both contexts in a frame of their own before any call, then
 * call the wrappers above with where they lie; each wrapper clears them once
 * its note is published. */
#if defined(HERO_SIG_ENTRY_ASM)
__asm__(".text\n.p2align 2\n"
        ".globl _hero_sig_entry_swap\n.private_extern _hero_sig_entry_swap\n"
        ".globl _hero_sig_entry_swap_back\n.private_extern _hero_sig_entry_swap_back\n"
        "_hero_sig_entry_swap:\n"
        "  adrp x16, _hero_sig_entries_open@PAGE\n"
        "  add x16, x16, _hero_sig_entries_open@PAGEOFF\n"
        "1:\n"
        "  ldxr w17, [x16]\n"
        "  add w17, w17, #1\n"
        "  stxr w9, w17, [x16]\n"
        "  cbnz w9, 1b\n"
        "  stp x29, x30, [sp, #-32]!\n"
        "  mov x29, sp\n"
        "  stp x0, x1, [sp, #16]\n"
        "  add x2, sp, #16\n"
        "  bl _hero_rebind_swap_entered\n"
        "_hero_sig_entry_swap_back:\n"
        "  ldp x29, x30, [sp], #32\n"
        "  ret\n"
        ".p2align 2\n"
        ".globl _hero_sig_entry_set\n.private_extern _hero_sig_entry_set\n"
        ".globl _hero_sig_entry_set_back\n.private_extern _hero_sig_entry_set_back\n"
        "_hero_sig_entry_set:\n"
        "  adrp x16, _hero_sig_entries_open@PAGE\n"
        "  add x16, x16, _hero_sig_entries_open@PAGEOFF\n"
        "1:\n"
        "  ldxr w17, [x16]\n"
        "  add w17, w17, #1\n"
        "  stxr w9, w17, [x16]\n"
        "  cbnz w9, 1b\n"
        "  stp x29, x30, [sp, #-32]!\n"
        "  mov x29, sp\n"
        "  stp xzr, x0, [sp, #16]\n"
        "  add x1, sp, #16\n"
        "  bl _hero_rebind_set_entered\n"
        "_hero_sig_entry_set_back:\n"
        "  ldp x29, x30, [sp], #32\n"
        "  ret\n");
#define HERO_REBIND_SWAP_ENTRY ((void *)hero_sig_entry_swap)
#define HERO_REBIND_SET_ENTRY ((void *)hero_sig_entry_set)
#else
static int hero_rebind_swapcontext(void *from, const void *to) { return hero_rebind_swap_entered(from, to, NULL); }
static int hero_rebind_setcontext(const void *context) { return hero_rebind_set_entered(context, NULL); }
#define HERO_REBIND_SWAP_ENTRY ((void *)hero_rebind_swapcontext)
#define HERO_REBIND_SET_ENTRY ((void *)hero_rebind_setcontext)
#endif

/* The save points: on route A each records, with a frame below its caller's
 * stack pointer (`hero_rebind_below`, called here); on route C each only tells
 * where the thread runs (defect 2855, `hero_rebind_saving`); then it reaches
 * the C library's own by a tail call, so it saves this function's caller and
 * returns twice into it. */
static void hero_rebind_saving(const void *buf, int family) {
    hero_cb_saving((uintptr_t)__builtin_frame_address(0));
    HeroSignalStack *own = hero_rebind_own();
    hero_rebind_ranges_seen(own, (uintptr_t)__builtin_frame_address(0));
    uintptr_t below = hero_rebind_below();
    if (own != NULL && hero_signal_standing_at(own, below)) hero_signal_saved_at(own, below);
    if (!hero_rebind_decoding(family)) {
        hero_rebind_note(buf, below);
        return;
    }
    hero_left_lived(below);
}

static int hero_rebind_setjmp(int *env) {
    hero_rebind_saving(env, HERO_REBIND_JMP);
    __attribute__((musttail)) return atomic_load_explicit(&hero_rebind_real_setjmp, memory_order_relaxed)(env);
}

static int hero_rebind__setjmp(int *env) {
    hero_rebind_saving(env, HERO_REBIND_JMP);
    __attribute__((musttail)) return atomic_load_explicit(&hero_rebind_real__setjmp, memory_order_relaxed)(env);
}

static int hero_rebind_sigsetjmp(int *env, int save) {
    hero_rebind_saving(env, HERO_REBIND_JMP);
    __attribute__((musttail)) return atomic_load_explicit(&hero_rebind_real_sigsetjmp, memory_order_relaxed)(env, save);
}

static int hero_rebind_getcontext(void *context) {
    hero_rebind_saving(context, HERO_REBIND_CTX);
    __attribute__((musttail)) return atomic_load_explicit(&hero_rebind_real_getcontext, memory_order_relaxed)(context);
}

/* `makecontext` names its context's stack, which becomes a known one (rule
 * 7), and under route A for contexts its record goes and its range is held
 * (defect 2745). Its arguments are variadic, which `musttail`
 * refuses, so the wrapper is assembly: the argument registers kept, the stack
 * noted, then a branch to the C library's own with the stack as the caller
 * left it. */
void hero_rebind_made_context(const void *context);
void hero_rebind_made_context(const void *context) {
    const ucontext_t *uc = (const ucontext_t *)context;
    HeroSignalStack *own = hero_rebind_own();
    if (own != NULL && uc != NULL) {
        uintptr_t lo = (uintptr_t)uc->uc_stack.ss_sp;
        hero_signal_switch_remade(own, lo, lo + (uintptr_t)uc->uc_stack.ss_size);
    }
    /* Route A reads no switch's target, so it cannot see the range entered or
     * its coroutine end: the range is held from here on, and a target in it
     * lies on the coroutine (rule 7, defect 2745). */
    hero_rebind_known_stack(context, !hero_rebind_decoding(HERO_REBIND_CTX));
    if (!hero_rebind_decoding(HERO_REBIND_CTX)) hero_rebind_forget(context);
}

#if defined(__aarch64__)
__attribute__((naked)) static void hero_rebind_makecontext(void *context, void (*start)(void), int count, ...) {
    __asm__ volatile("stp x29, x30, [sp, #-48]!\n\t"
                     "mov x29, sp\n\t"
                     "stp x0, x1, [sp, #16]\n\t"
                     "str x2, [sp, #32]\n\t"
                     "bl _hero_rebind_made_context\n\t"
                     "ldp x0, x1, [sp, #16]\n\t"
                     "ldr x2, [sp, #32]\n\t"
                     "ldp x29, x30, [sp], #48\n\t"
                     "adrp x16, _hero_rebind_real_makecontext@GOTPAGE\n\t"
                     "ldr x16, [x16, _hero_rebind_real_makecontext@GOTPAGEOFF]\n\t"
                     "ldr x16, [x16]\n\t"
                     "br x16");
}
#else
#error parts/rebind.c names no makecontext wrapper for this machine
#endif

#endif
