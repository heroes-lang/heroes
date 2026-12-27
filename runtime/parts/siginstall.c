/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/siginstall.c — a wrapper of this runtime's around every handler a
 * program's C installs, on Linux and every POSIX system but Darwin (route B',
 * panel 249; adopted with route J by panel 251's R1, ratified 2026-11-19;
 * defect 2522; design.md §1.12, §4.19).
 *
 * WHAT IT IS FOR. `parts/sigguard.c`'s thunk asks whether a Heroes function
 * is running inside a signal. Its exact test and its walk see a handler that
 * calls the function directly or through a few frames with records; a
 * library's handler built without frame records, or one that reaches the
 * function through more than HERO_SIGNAL_WALK frames, passed both, and the
 * Heroes function ran inside the signal: 247's `fliblocale` killed in silence
 * on Darwin and run inside 1.35 to 2.17 million signals in Linux arm64, and
 * the tree's own three 2494 cases on the CI's Linux x86-64 leg at `-O2`.
 *
 * HOW. This runtime defines the C library's installers (`sigaction`, `signal`,
 * `siginterrupt`, and glibc's `bsd_signal`, `ssignal`, `__sigaction`,
 * `__sysv_signal`, `sysv_signal`, `sigset`, `sigignore`). An install of a
 * function keeps the program's handler and flags in a table and gives the
 * kernel this runtime's wrapper instead, with the program's own flags
 * (`SA_SIGINFO` added) and mask; a query answers the table's handler, so the
 * program reads back what it installed. The wrapper pushes its own frame's
 * address on the claimed thread's entries (`HeroSignalStack`,
 * `parts/sigguard.c`), calls the program's handler with the kernel's own
 * `siginfo_t` and context, and pops; the thunk refuses wherever an entry
 * stands (`hero_sig_inside`), whatever the handler kept of frame records.
 *
 * THE ENTRIES, AND WHAT DROPS ONE (`parts/sigentries.c`, panel 255's R3,
 * defect 2702): a handler's entry is dropped when its wrapper ends, and by
 * the jump or the swap this runtime sees (`parts/sigjump_save.c`) that
 * proves the handler left, judged by the stack the target lies on and never
 * by comparing two addresses on two stacks. No frame's address alone drops
 * an entry, neither the wrapper's nor the thunk's: a context switched where
 * this runtime cannot see it would pass for the same stack. A correct program
 * that jumped out of a handler by a jump this runtime sees and later called
 * a Heroes function deeper than the dead entry is not refused (panel 249's
 * twelve depth programs); one that left it by a jump this runtime does not
 * see is, in words that name that jump.
 *
 * THE C LIBRARY'S OWN `sigaction` is found by the C library's own
 * `dlsym(RTLD_NEXT)` (`parts/siglookup.c`) before `main` (a constructor),
 * never inside a signal; a shared library's
 * constructor that installs before this one runs finds it there, once. Every
 * step below is an atomic load or store or one system call, so each
 * definition is async-signal-safe, in a handler and in a forked child alike
 * (`parts/run.c`'s child, `platform/hero_proc.c`'s).
 *
 * WHAT IT DOES NOT REACH, said (defect 2522's rows): a raw `rt_sigaction`
 * system call, a `sigaction` a library reaches by `dlvsym` (`dlsym` is
 * answered with this file's since the author's ruling C of 2026-11-20,
 * `parts/siglookup.c`), glibc's own internal installs, a thread nothing claimed (the thunk refuses there in
 * defect 2492's words), and Darwin, whose two-level namespace binds a
 * library's call to libSystem's own name (`parts/rebind.c` is Darwin's). A
 * program library that defines one of these names is told
 * `ffi_defined_elsewhere` (panel 239's member, which reads the link's own
 * duplicate). */

#if !defined(_WIN32) && !defined(__APPLE__)

#include <dlfcn.h>

typedef int (*hero_sig_action_fn)(int, const struct sigaction *, struct sigaction *);
typedef void (*hero_sig_handler_fn)(int);
typedef void (*hero_sig_info_fn)(int, siginfo_t *, void *);

/* UNDER MemorySanitizer (task 3171): these definitions displace the C
 * library's installers, so the sanitizer's own `sigaction` interceptor never
 * runs, and with it neither what it does to keep its reading true: it marks
 * an old action the C library wrote as written, and it enters every handler
 * through a wrapper of its own that marks the kernel's three arguments, its
 * `siginfo_t` and its context written before the handler reads them. Both are
 * done here (`hero_sig_real`, `hero_sig_entry`); without them the first
 * program read in Linux arm64 under it, with this file's `before` written by
 * the C library alone, was reported at its first install (Debian clang 22.1.8,
 * 2026-12-11). No build of `heroes` asks the sanitizer; the CI's instrument
 * leg does (`tests/harness/msan.hero`). */
#if defined(__has_feature)
#if __has_feature(memory_sanitizer)
#define HERO_SIG_MSAN 1
void __msan_unpoison(const volatile void *a, size_t size);
void __msan_unpoison_param(size_t n);
#endif
#endif

/* The program's own action per signal, as the kernel would hold it if this
 * runtime were not there: the handler (0 where the kernel holds no wrapper of
 * ours) and its flags. */
static _Atomic uintptr_t hero_sig_handlers[NSIG];
static _Atomic int hero_sig_flags[NSIG];

/* glibc's `_sigintr`, mirrored: the signals `siginterrupt` asked to
 * interrupt, which `signal` then installs without `SA_RESTART`. */
static _Atomic uint64_t hero_sig_interrupting = 0;

static _Atomic(hero_sig_action_fn) hero_sig_real_action = NULL;

/* `parts/siglookup.c`, below: the definition after the executable's, asked of
 * the C library's own `dlsym`, which `dlsym` itself would answer with this
 * runtime's. */
static void *hero_dl_next(const char *name);

static void hero_sig_find(void) {
    if (atomic_load_explicit(&hero_sig_real_action, memory_order_acquire) != NULL) return;
    void *found = hero_dl_next("sigaction");
    if (found == NULL) {
        hero_signal_say("panic: the C library's own sigaction was not found\n");
        _exit(134);
    }
    atomic_store_explicit(&hero_sig_real_action, (hero_sig_action_fn)found, memory_order_release);
}

__attribute__((constructor)) static void hero_sig_find_early(void) { hero_sig_find(); }

/* The C library's own `sigaction`: `parts/sigguard.c`'s delivery probes go
 * through it, never through the definitions below. */
static int hero_sig_real(int sig, const struct sigaction *act, struct sigaction *old) {
    hero_sig_find();
    int answer = atomic_load_explicit(&hero_sig_real_action, memory_order_acquire)(sig, act, old);
#if defined(HERO_SIG_MSAN)
    if (answer == 0 && old != NULL) __msan_unpoison(old, sizeof *old);
#endif
    return answer;
}

/* Whether `act` gives the kernel a function to run, rather than a default,
 * an ignore or a hold. */
static bool hero_sig_runs_code(const struct sigaction *act) {
    if ((act->sa_flags & SA_SIGINFO) != 0) return act->sa_sigaction != NULL;
    hero_sig_handler_fn h = act->sa_handler;
    if (h == SIG_DFL || h == SIG_IGN || h == SIG_ERR || h == NULL) return false;
#if defined(SIG_HOLD)
    if (h == SIG_HOLD) return false;
#endif
    return true;
}

static void hero_sig_wrapper(int sig, siginfo_t *info, void *context);

/* What the kernel is given to run for a handler: the wrapper, and under
 * MemorySanitizer an entry before it that marks what the kernel hands it
 * written, built uninstrumented so that it reads nothing before it has. */
#if defined(HERO_SIG_MSAN)
__attribute__((disable_sanitizer_instrumentation)) static void hero_sig_entry(int sig, siginfo_t *info, void *context) {
    if (info != NULL) __msan_unpoison(info, sizeof *info);
    if (context != NULL) __msan_unpoison(context, sizeof(ucontext_t));
    __msan_unpoison_param(3);
    hero_sig_wrapper(sig, info, context);
}
#define HERO_SIG_ENTRY hero_sig_entry
#else
#define HERO_SIG_ENTRY hero_sig_wrapper
#endif

/* AND FOR THE RUNTIME'S OWN FAULT HANDLERS, ONE THAT LEAVES C'S ALTERNATE STACK
 * FIRST (defect 3508, `parts/stack_apart.c`): on one as small as the kernel
 * takes, the kernel's record leaves less than the wrapper's own frame. What is
 * the program's fault is told there and then; where the handler C installed
 * before ours is to be asked, or the thread stands on no stack of C's, the
 * wrapper goes on as for any handler. */
#if defined(HERO_STACK_APART)
static void hero_lease_crash(int signum, siginfo_t *si, void *ctx);
static int hero_lease_first(int signum, siginfo_t *si, void *ctx);
HERO_STACK_BARE static void hero_sig_own_entry(int sig, siginfo_t *info, void *context) {
#if defined(HERO_SIG_MSAN)
    __msan_unpoison_param(3);
#endif
    if (sig == SIGSEGV || sig == SIGBUS) {
        if (hero_stack_first(sig, info, context)) return;
    } else if (hero_lease_first(sig, info, context)) {
        return;
    }
    HERO_SIG_ENTRY(sig, info, context);
}
#define HERO_SIG_ENTRY_OF(h) \
    ((h) == (uintptr_t)hero_stack_handler || (h) == (uintptr_t)hero_lease_crash ? hero_sig_own_entry : HERO_SIG_ENTRY)
#else
#define HERO_SIG_ENTRY_OF(h) HERO_SIG_ENTRY
#endif

#if defined(HERO_STACK_APART)
/* Whether a handler of C's this thread entered on `[lo, hi)` may still stand
 * there, switched away from to a context C made and to be switched back to:
 * its frames are no report's to write over (defect 3508). One no entry was
 * kept for (`lost`) is taken to. */
HERO_STACK_BARE static bool hero_sig_stands_on(uintptr_t lo, uintptr_t hi) {
    const HeroSignalStack *own = hero_sig_own();
    if (own == NULL) return false;
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        if (!own->entries[i].dead && own->entries[i].at - lo < hi - lo) return true;
    }
    return own->lost > 0;
}
#endif

/* Whether the kernel holds an entry of this runtime's. */
static bool hero_sig_is_entry(const struct sigaction *held) {
    if ((held->sa_flags & SA_SIGINFO) == 0) return false;
#if defined(HERO_STACK_APART)
    if (held->sa_sigaction == hero_sig_own_entry) return true;
#endif
    return held->sa_sigaction == HERO_SIG_ENTRY;
}

/* The kernel's answer made the program's: where it holds the wrapper, the
 * table's handler and flags stand in its place. */
static void hero_sig_answer(int sig, struct sigaction *old) {
    if (!hero_sig_is_entry(old)) return;
    uintptr_t h = atomic_load_explicit(&hero_sig_handlers[sig], memory_order_acquire);
    int flags = atomic_load_explicit(&hero_sig_flags[sig], memory_order_relaxed);
    old->sa_flags = (old->sa_flags & ~SA_SIGINFO) | (flags & SA_SIGINFO);
    if ((flags & SA_SIGINFO) != 0) {
        old->sa_sigaction = (hero_sig_info_fn)h;
    } else {
        old->sa_handler = h == 0 ? SIG_DFL : (hero_sig_handler_fn)h;
    }
}

/* `parts/sigjump_record.c`: under route A, the pending buffers read by the
 * kernel, at a handler's begin (`x_unseen0`: a refill by a save no
 * slot sees, with no save or jump between, is told by its bytes). */
static void hero_jmp_observe(HeroSignalStack *own);

/* `parts/signest.c`, below: the floor a nest of handlers stops at. */
static void hero_signal_nest_floor(const HeroSignalStack *own, int sig, uintptr_t handler, uintptr_t me);

/* A HANDLER RETURNS WITH THE ALTERNATE STACK OF THE THREAD IT RETURNS ON (defect
 * 3527, its second reader's finding, 2026-12-27). Linux writes the thread's into
 * the frame as the signal arrives and `rt_sigreturn` puts that one back, so a
 * handler begun on another thread would leave this one the stack mapped for
 * that thread, which whoever waits for it unmaps: the next fault here would have
 * no stack to be told on, and the program would end with nothing said. The frame
 * is given what this thread has now. */
static void hero_sig_alt_here(void *context) {
    stack_t here;
    if (context != NULL && sigaltstack(NULL, &here) == 0) ((ucontext_t *)context)->uc_stack = here;
}

/* What the kernel runs for every handler a program's C installed: the entry
 * pushed (no prune by this wrapper's own frame, rule 5), the handler called as
 * the program asked, the entry dropped with every entry pushed after it that
 * nothing suspends (`parts/sigentries.c`). The signal fences order the entry
 * before the depth that publishes it, for a nested signal on this thread.
 *
 * THE CALL IS THE KERNEL'S, SO ITS TYPE IS NOT CHECKED: the kernel calls a
 * handler's address whatever C type its program gave it, and a handler a
 * Heroes binding hands over is a thunk typed by the binding (`ptr` for the
 * `siginfo_t *`), which UndefinedBehaviorSanitizer's `function` check called
 * a mismatch under `--sanitize` once this wrapper made the call (Linux arm64,
 * 2026-11-19, `fixedbugs-2494-a-heroes-function-with-siginfo-...`), where the
 * kernel's own call is never checked.
 *
 * NO FAKE FRAME, SO NOTHING OF THE SANITIZER'S RUNS BEFORE THE HOLD (defect
 * d-lane-closeprep3-8): where use-after-return detection is on (Linux's
 * default), AddressSanitizer takes an instrumented frame's locals from its
 * fake stack in the prologue (`__asan_stack_malloc_N`), which collects the
 * frames a jump left first (`FakeStack::GC`, a walk of every frame) and is
 * no code a signal may re-enter: a signal taken inside it, a handler's under
 * `SA_NODEFER` or another's, entered this wrapper, whose prologue entered the
 * collection again from its start, before the hold below could begin, nested
 * until the collection read an address it could not (step 265d's case at
 * `--sanitize`, the CI's Linux x86-64 leg, push 6: `hero_sig_wrapper`,
 * `__asan_stack_malloc_4`, `__asan::FakeStack::GC`, repeating down the report).
 * A function holding inline assembly takes no fake frame (LLVM's
 * AddressSanitizer, as `compiler/emit/callback_door.hero`'s door; `clang -S
 * -fsanitize=address` at -O0 and -O2 for Linux x86-64 and arm64 and Darwin
 * arm64 and x86-64, run: no `__asan_stack_malloc` where the empty statement
 * stands), and keeps every check and redzone of its frame on the thread's
 * stack, so what it hands its callees by pointer lies where the sanitizer
 * was told; `hero_signal_hold_all` takes none either. */
__attribute__((no_sanitize("function"))) static void hero_sig_wrapper(int sig, siginfo_t *info, void *context) {
    __asm__ volatile("");
    if (sig <= 0 || sig >= NSIG) return;
    uintptr_t h = atomic_load_explicit(&hero_sig_handlers[sig], memory_order_acquire);
    int flags = atomic_load_explicit(&hero_sig_flags[sig], memory_order_relaxed);
    if ((flags & (int)SA_RESETHAND) != 0) atomic_store_explicit(&hero_sig_handlers[sig], 0, memory_order_release);
    if (h == 0) return;
    HeroSignalStack *own = hero_sig_own();
    uint64_t mine = 0;
    bool lost = false;
    if (own != NULL) {
        /* THE RECORD KEPT WITH EVERY SIGNAL BUT A FAULT'S HELD (defect
         * d-lane-ci17triage-4), here and at the return below: a handler taken
         * inside this bookkeeping (a second signal, or the same one under
         * `SA_NODEFER`) kept the record too, and the two interleaved: its
         * push took the slot this one had read (`hero_sig_push` reads the
         * depth, fills the slot, then stores the depth), its drop loop then
         * dropped this entry, and this handler's return was refused as made
         * after a jump had left it (*"a signal handler of C's returned after
         * this runtime had judged it left by a jump"*, a correct program);
         * its walk removed the span this one's walk was removing, which then
         * wrote one slot before the arrays. Measured with a thread of the
         * program's sending SIGPROF (`SA_NODEFER`) beside handlers left by
         * jumps, Linux arm64: every run refused or out of bounds before,
         * none after (`run/fixedbugs-a-signal-taken-inside-another-handlers-
         * entry-...`). */
        sigset_t was;
        hero_signal_hold_all(&was);
        uintptr_t me = (uintptr_t)__builtin_frame_address(0);
        /* AND NO HANDLER ENTERED INSIDE ANOTHER BELOW THE STACK'S FLOOR
         * (defect 3293, `parts/signest.c`): asked before anything of this
         * entry's is kept, so a handler slower than its signal stops the
         * program told, where its nest ran on to the stack's end. */
        hero_signal_nest_floor(own, sig, h, me);
        hero_jmp_observe(own);
        hero_sig_relived(own, me);
        uintptr_t cut_from = 0, cut_to = 0;
        bool cut = hero_signal_in_switch(own, context, &cut_from, &cut_to);
        uintptr_t al = 0, ah = 0;
        if (!hero_sig_alt_now(&al, &ah) || me < al || me >= ah) al = ah = 0;
        if (!hero_sig_push(own, me, al, ah, 0, &mine)) {
            own->lost += 1;
            lost = true;
        }
        hero_signal_mark_cut(own, mine, cut, cut_from, cut_to);
        hero_signal_mark_from(own, mine, context);
        pthread_sigmask(SIG_SETMASK, &was, NULL);
    }
    uint64_t who = own != NULL ? own->who : 0;
    if ((flags & SA_SIGINFO) != 0) {
        ((hero_sig_info_fn)h)(sig, info, context);
    } else {
        ((hero_sig_handler_fn)h)(sig);
    }
    /* C may have switched away from the handler and resumed it on another
     * thread (defect 3527), whose record holds nothing of it. */
    HeroSignalStack *now = hero_signal_own_anew();
    if (now == NULL || now->who != who) {
        hero_signal_ended_elsewhere(own, who, mine);
        /* Two threads of C's own have no record to be told apart by, and their stacks are C's. */
        if (own != NULL || now != NULL) hero_sig_alt_here(context);
    } else {
        /* AND THE RETURN'S HOLD IS GIVEN BACK BY THE KERNEL'S RETURN FROM THE
         * HANDLER, NEVER HERE (defect 3044): `rt_sigreturn` sets the mask the
         * signal interrupted from the context, in one step with this frame's
         * going, so a signal sent while this bookkeeping held it is taken
         * where the signal interrupted the program, as C alone takes one sent
         * after its handler's last instruction. Given back here, it was taken
         * inside this frame, the kernel's below it still standing: a sender
         * paced by the handler, each send as soon as the handler had counted
         * the last, nested `SA_NODEFER` handlers one level a send until the
         * stack ended (Darwin's twin, `hero_rebind_ended`, measured: SIGILL,
         * exit 132, 3 runs of 3, where C alone ran right). What it costs, said:
         * such a sender, faster than this bookkeeping and the return, finds
         * its next signal taken at the return, before the program runs again,
         * as C alone finds it for any handler still working when it sends, so
         * the program goes on as C's does, more slowly (Darwin: 14 to 47 s
         * where C alone took 6 to 10). A caller that calls this wrapper as a
         * function from a handler of its own (a library that read it by a raw
         * `rt_sigaction` and chains to it) keeps the hold until its own return
         * from that handler gives it back. */
        sigset_t was;
        hero_signal_hold_all(&was);
        if (mine != 0) hero_sig_returned(own, mine);
        if (mine != 0) {
            for (int i = own->depth - 1; i >= 0; i -= 1) {
                HeroSigEntry *e = &own->entries[i];
                if (e->dead) continue;
                if (e->serial == mine || (e->serial > mine && !hero_sig_pinned(e))) hero_sig_drop(own, i);
            }
        }
        if (lost && own->lost > 0) own->lost -= 1;
    }
}

int sigaction(int sig, const struct sigaction *restrict act, struct sigaction *restrict old) {
    if (sig <= 0 || sig >= NSIG) return hero_sig_real(sig, act, old);
    if (act == NULL) {
        int answer = hero_sig_real(sig, NULL, old);
        if (answer == 0 && old != NULL) hero_sig_answer(sig, old);
        return answer;
    }
    struct sigaction before;
    int answer;
    if (!hero_sig_runs_code(act)) {
        answer = hero_sig_real(sig, act, &before);
        if (answer == 0) {
            hero_sig_answer(sig, &before);
            atomic_store_explicit(&hero_sig_handlers[sig], 0, memory_order_release);
        }
    } else {
        uintptr_t h = (act->sa_flags & SA_SIGINFO) != 0 ? (uintptr_t)act->sa_sigaction : (uintptr_t)act->sa_handler;
        struct sigaction mine = *act;
        mine.sa_flags |= SA_SIGINFO;
        mine.sa_sigaction = HERO_SIG_ENTRY_OF(h);
        uintptr_t was_h = atomic_load_explicit(&hero_sig_handlers[sig], memory_order_acquire);
        int was_flags = atomic_load_explicit(&hero_sig_flags[sig], memory_order_relaxed);
        atomic_store_explicit(&hero_sig_flags[sig], act->sa_flags, memory_order_relaxed);
        atomic_store_explicit(&hero_sig_handlers[sig], h, memory_order_release);
        answer = hero_sig_real(sig, &mine, &before);
        if (answer != 0) {
            atomic_store_explicit(&hero_sig_flags[sig], was_flags, memory_order_relaxed);
            atomic_store_explicit(&hero_sig_handlers[sig], was_h, memory_order_release);
        } else if (hero_sig_is_entry(&before)) {
            before.sa_flags = (before.sa_flags & ~SA_SIGINFO) | (was_flags & SA_SIGINFO);
            if ((was_flags & SA_SIGINFO) != 0) {
                before.sa_sigaction = (hero_sig_info_fn)was_h;
            } else {
                before.sa_handler = was_h == 0 ? SIG_DFL : (hero_sig_handler_fn)was_h;
            }
        }
    }
    if (answer == 0 && old != NULL) *old = before;
    return answer;
}

static bool hero_sig_interrupts(int sig) {
    return sig > 0 && sig < 64 && (atomic_load_explicit(&hero_sig_interrupting, memory_order_relaxed) & (1ull << sig)) != 0;
}

/* glibc 2.41's `__bsd_signal` (`sysdeps/posix/signal.c`), through the
 * definition above: the signal masked in its own handler, `SA_RESTART`
 * unless `siginterrupt` asked otherwise. */
static hero_sig_handler_fn hero_sig_bsd(int sig, hero_sig_handler_fn h) {
    if (h == SIG_ERR || sig <= 0 || sig >= NSIG) {
        errno = EINVAL;
        return SIG_ERR;
    }
    struct sigaction act;
    struct sigaction old;
    memset(&act, 0, sizeof act);
    act.sa_handler = h;
    sigemptyset(&act.sa_mask);
    sigaddset(&act.sa_mask, sig);
    act.sa_flags = hero_sig_interrupts(sig) ? 0 : SA_RESTART;
    if (sigaction(sig, &act, &old) < 0) return SIG_ERR;
    return old.sa_handler;
}

hero_sig_handler_fn signal(int sig, hero_sig_handler_fn h) { return hero_sig_bsd(sig, h); }

int siginterrupt(int sig, int interrupt) {
    struct sigaction act;
    if (sig <= 0 || sig >= NSIG || sigaction(sig, NULL, &act) < 0) return -1;
    if (interrupt) {
        atomic_fetch_or_explicit(&hero_sig_interrupting, 1ull << sig, memory_order_relaxed);
        act.sa_flags &= ~SA_RESTART;
    } else {
        atomic_fetch_and_explicit(&hero_sig_interrupting, ~(1ull << sig), memory_order_relaxed);
        act.sa_flags |= SA_RESTART;
    }
    return sigaction(sig, &act, NULL) < 0 ? -1 : 0;
}

hero_sig_handler_fn bsd_signal(int sig, hero_sig_handler_fn h) { return hero_sig_bsd(sig, h); }

hero_sig_handler_fn ssignal(int sig, hero_sig_handler_fn h) { return hero_sig_bsd(sig, h); }

int __sigaction(int sig, const struct sigaction *act, struct sigaction *old);
int __sigaction(int sig, const struct sigaction *act, struct sigaction *old) { return sigaction(sig, act, old); }

/* glibc's `__sysv_signal`: one-shot, unmasked, interrupting. */
hero_sig_handler_fn __sysv_signal(int sig, hero_sig_handler_fn h);
hero_sig_handler_fn __sysv_signal(int sig, hero_sig_handler_fn h) {
    if (h == SIG_ERR || sig <= 0 || sig >= NSIG) {
        errno = EINVAL;
        return SIG_ERR;
    }
    struct sigaction act;
    struct sigaction old;
    memset(&act, 0, sizeof act);
    act.sa_handler = h;
    sigemptyset(&act.sa_mask);
    act.sa_flags = (int)(SA_RESETHAND | SA_NODEFER);
    if (sigaction(sig, &act, &old) < 0) return SIG_ERR;
    return old.sa_handler;
}

hero_sig_handler_fn sysv_signal(int sig, hero_sig_handler_fn h) { return __sysv_signal(sig, h); }

/* glibc's `sigset` (`sysdeps/posix/sigset.c`). */
hero_sig_handler_fn sigset(int sig, hero_sig_handler_fn disp) {
    if (disp == SIG_ERR || sig <= 0 || sig >= NSIG) {
        errno = EINVAL;
        return SIG_ERR;
    }
    sigset_t one;
    sigset_t was;
    struct sigaction act;
    struct sigaction old;
    sigemptyset(&one);
    sigaddset(&one, sig);
    if (disp == SIG_HOLD) {
        if (sigprocmask(SIG_BLOCK, &one, &was) < 0) return SIG_ERR;
        if (sigismember(&was, sig)) return SIG_HOLD;
        if (sigaction(sig, NULL, &old) < 0) return SIG_ERR;
        return old.sa_handler;
    }
    memset(&act, 0, sizeof act);
    act.sa_handler = disp;
    sigemptyset(&act.sa_mask);
    if (sigaction(sig, &act, &old) < 0) return SIG_ERR;
    if (sigprocmask(SIG_UNBLOCK, &one, &was) < 0) return SIG_ERR;
    return sigismember(&was, sig) ? SIG_HOLD : old.sa_handler;
}

int sigignore(int sig) {
    struct sigaction act;
    memset(&act, 0, sizeof act);
    act.sa_handler = SIG_IGN;
    sigemptyset(&act.sa_mask);
    return sigaction(sig, &act, NULL);
}

#endif
