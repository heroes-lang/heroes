/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/signest.c — the floor a nest of signal handlers stops at (defect 3293,
 * 2026-12-13; design.md §1.12, a program must not segfault).
 *
 * WHAT IT CLOSES. A handler is entered inside itself where its own signal
 * arrives before it returns (`SA_NODEFER`), and inside another handler where
 * that one's `sa_mask` does not hold its signal. A handler slower than its
 * signal so nests one level a signal, each level a frame the kernel writes and
 * the handler's own, until the stack ends, where the kernel cannot write the
 * next signal's frame: Linux sends SIGSEGV in its place (`si_code` SI_KERNEL,
 * address 0), taken on the alternate stack where the nest ran on the thread's
 * own and ending the process where the nest ran on the alternate stack itself,
 * which then holds no room for it; Darwin ends it by SIGILL (defect 3044).
 * And an alternate stack a program set in its own memory has no guard page
 * below it, so the frames run past its end over what lies there. Measured on
 * this Mac before this file, with the lane's two cases (`tests/golden/run/
 * fixedbugs-3293-*`): the nest on the thread's own stack died by SIGILL with
 * nothing written, 6 runs of 6 at -O0 and -O2; on a 256 KiB static alternate
 * stack it hung until `timeout` ended it at 30 seconds, 6 of 6, and
 * AddressSanitizer read the reason, `global-buffer-overflow`, 3 of 3.
 * Measured in Linux arm64 before this file (round 274's compiler, sources
 * `70df33f620bf81e4`; a handler spinning 50 microseconds under an alarm every
 * 10, `SA_NODEFER`): 12 runs of 12 died by SIGSEGV with nothing written, on the
 * thread's own stack, on the runtime's alternate stack and with no alternate
 * stack; gdb read that SIGSEGV at SI_KERNEL and the runtime's fault handler
 * never entered, the alarms nesting inside its wrapper before its first line.
 *
 * SO A WRAPPER ASKS THE ROOM LEFT BEFORE IT ENTERS A HANDLER INSIDE ANOTHER:
 * where the stack its frame stands on is known (a coroutine's `makecontext` was
 * handed, the thread's own, the alternate stack, one this runtime gives
 * callbacks, the thread's decision stack, where a handler interrupting a
 * callback's decision or C's `siglongjmp` runs) and fewer bytes are left below
 * the wrapper's frame than the floor, the handler is not entered and the
 * program stops, `panic: stack exhausted`, exit 134, as a recursion of its own
 * Heroes code stops. The floor is 64 KiB,
 * or a quarter of a stack smaller than 256 KiB (AddressSanitizer's alternate
 * stack is 80 KiB): room for the handler entered at that level, the kernel's
 * frame for the next signal and the next wrapper's frame up to its question.
 * One level took 16 to 19 KiB on this Mac (defect 3044) and 18 KiB under
 * Linux's AddressSanitizer at -O0 (defect 3293, entries 590 to 608).
 *
 * ONLY INSIDE ANOTHER HANDLER. A first handler entered near its stack's end, a
 * signal taken at the deepest point of a recursion of C's, is a correct
 * program's, which C runs and so does this runtime; only a handler entered
 * while one this thread is inside has not returned is asked, so what is
 * refused is a nest, never a stack used deep.
 *
 * WHAT IT DOES NOT REACH, said: a thread no runtime claimed, which keeps no
 * record of the handlers it is inside (`own` NULL, a thread C made); a stack
 * whose extent is unknown (a library's own switch); a handler installed past
 * this runtime's `sigaction`, by the system call itself, whose levels no
 * wrapper sees; and one level larger than the floor, which runs into the guard
 * page below, a fault this runtime tells on the thread's own stack and one that
 * ends the process unsaid on the alternate stack, or, on a stack with no guard
 * page, over the memory beneath. */

#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)

#define HERO_SIG_NEST_FLOOR ((uintptr_t)64 * 1024)

#if defined(HERO_SIG_WRAPS)
#define HERO_SIG_NEST_RANGE(own, t, lo, hi) hero_sig_target_range(own, t, lo, hi)
#define HERO_SIG_NEST_ALT(lo, hi) hero_sig_alt_now(lo, hi)
#else
#define HERO_SIG_NEST_RANGE(own, t, lo, hi) hero_rebind_target_range(own, t, lo, hi)
#define HERO_SIG_NEST_ALT(lo, hi) hero_rebind_alt_now(lo, hi)
#endif

/* `parts/cbstack.c`, below: this thread's decision stack where it holds an
 * address, and the runtime stack this thread mapped for callbacks holding it,
 * found in the thread's own record of them (defect 3312). */
static bool hero_cb_decide_bounds(uintptr_t at, uintptr_t *lo, uintptr_t *hi);
static bool hero_cb_mine_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi);

/* `v` in decimal, written into `out` from its end: the first digit. */
static const char *hero_signal_dec(char out[24], uint64_t v) {
    int at = 23;
    out[at] = '\0';
    do {
        out[--at] = (char)('0' + v % 10);
        v /= 10;
    } while (v > 0 && at > 0);
    return out + at;
}

/* A signal's name, where POSIX gives it one on both systems; NULL for a
 * number alone (a real-time signal, a system's own). */
static const char *hero_signal_name(int sig) {
    switch (sig) {
    case SIGHUP: return "SIGHUP";
    case SIGINT: return "SIGINT";
    case SIGQUIT: return "SIGQUIT";
    case SIGILL: return "SIGILL";
    case SIGTRAP: return "SIGTRAP";
    case SIGABRT: return "SIGABRT";
    case SIGBUS: return "SIGBUS";
    case SIGFPE: return "SIGFPE";
    case SIGUSR1: return "SIGUSR1";
    case SIGSEGV: return "SIGSEGV";
    case SIGUSR2: return "SIGUSR2";
    case SIGPIPE: return "SIGPIPE";
    case SIGALRM: return "SIGALRM";
    case SIGTERM: return "SIGTERM";
    case SIGCHLD: return "SIGCHLD";
    case SIGCONT: return "SIGCONT";
    case SIGTSTP: return "SIGTSTP";
    case SIGTTIN: return "SIGTTIN";
    case SIGTTOU: return "SIGTTOU";
    case SIGURG: return "SIGURG";
    case SIGXCPU: return "SIGXCPU";
    case SIGXFSZ: return "SIGXFSZ";
    case SIGVTALRM: return "SIGVTALRM";
    case SIGPROF: return "SIGPROF";
    case SIGWINCH: return "SIGWINCH";
    case SIGIO: return "SIGIO";
    case SIGSYS: return "SIGSYS";
    default: return NULL;
    }
}

/* The handlers this thread is inside and has not returned from: the entries of
 * those it runs or began, and those counted in one of them. Two reads where it is
 * inside none, as at every handler no other stands under. */
static int hero_signal_standing(const HeroSignalStack *own) {
    int n = 0;
    uint64_t number = 0;
    if (own->listed == own->emptied) return 0;
    HERO_HANDLERS_OF(i, own->who, true, &number) n += 1 + atomic_load(&hero_handlers[i].inner);
    return n;
}

/* The question, asked by `hero_sig_wrapper` (`parts/siginstall.c`) and by
 * Darwin's `hero_rebind_entered` (`parts/rebind_entries.c`) with every signal
 * but a fault's held, before the entry of `handler`, taking `sig`, is pushed;
 * `me` is the wrapper's frame. Returns where the handler may be entered. */
static void hero_signal_nest_floor(const HeroSignalStack *own, int sig, uintptr_t handler, uintptr_t me) {
#if !defined(HERO_STACK_GUARD_YIELDS_TO_ASAN)
    /* The runtime's own fault handler, which tells the fault it was entered
     * for (`parts/stack.c`). */
    if (handler == (uintptr_t)hero_stack_handler) return;
#endif
    int standing = hero_signal_standing(own);
    if (standing == 0) return;
    /* WHICH STACK THE FRAME STANDS ON, ASKED AT A COST THAT STAYS SMALL
     * (defect 3312). This question runs with every signal held, so its cost is
     * a hold, and a signal sent meanwhile is taken at the hold's end as one
     * level more: a question slower than a watchdog's period makes the nest it
     * then refuses. Until this defect the runtime stacks were asked by the
     * registry's 8,192 slots, read one by one, before the decision stack:
     * under MemorySanitizer at -O0 that read was 373 to 405 microseconds of a
     * nested wrapper's 390 to 425 (the first lane's probe, the amd64
     * container), each alarm of a 100-microsecond watchdog taken inside the
     * last, and `run/fixedbugs-a-watchdog-on-main-beside-...` refused on the
     * decision stack with 978 handlers standing, the program's own never run.
     * So the innermost range first, then the stacks this runtime maps, each
     * apart from every other, whose order is only their cost:
     * - a coroutine's range, the thread's own stack, the alternate stack
     *   (`HERO_SIG_NEST_RANGE`): a range `makecontext` was handed may be carved
     *   from any stack below, so it is asked before them, by its table's 256
     *   slots and only once a range was ever named; the two others are a
     *   compare and a system call;
     * - this thread's decision stack, one range;
     * - the runtime stacks this thread mapped for callbacks, its own record of
     *   them by halves (`hero_cb_mine_of`), at most 32 reads a pass and a pass
     *   again only where a change overtook it, never the registry: the record
     *   names every one the thread can stand on, a callback's suspended by a
     *   jump and resumed with none current and one given back as its entry
     *   ends among them, which no other record of the thread names while it
     *   stands there. */
    uintptr_t lo = 0, hi = 0;
    bool callbacks = false, deciding = false;
    if (!HERO_SIG_NEST_RANGE(own, me, &lo, &hi)) {
        if (hero_cb_decide_bounds(me, &lo, &hi)) {
            deciding = true;
        } else if (hero_cb_mine_of(me, &lo, &hi)) {
            callbacks = true;
        } else {
            return;
        }
    }
    if (me <= lo || hi <= lo) return;
    uintptr_t size = hi - lo, room = me - lo;
    uintptr_t floor = size / 4 < HERO_SIG_NEST_FLOOR ? size / 4 : HERO_SIG_NEST_FLOOR;
    if (room >= floor) return;
    uintptr_t al = 0, ah = 0;
    const char *stack = "a coroutine's stack `makecontext` was handed";
    if (callbacks) {
        stack = "a stack this runtime gives callbacks C calls";
    } else if (deciding) {
        stack = "the stack this runtime decides callbacks on";
    } else if (HERO_SIG_NEST_ALT(&al, &ah) && al == lo && ah == hi) {
        stack = "the alternate signal stack";
    } else if (own->lo == lo && own->hi == hi) {
        stack = "the thread's own stack";
    }
    const char *name = hero_signal_name(sig);
    const char *who = hero_stack_symbol(handler);
    char room_s[24], size_s[24], floor_s[24], sig_s[24], standing_s[24];
    hero_signal_stop_begin();
    hero_signal_say("panic: stack exhausted: signal handlers nested one inside another until ");
    hero_signal_say(stack);
    hero_signal_say(" had ");
    hero_signal_say(hero_signal_dec(room_s, room));
    hero_signal_say(" bytes left of its ");
    hero_signal_say(hero_signal_dec(size_s, size));
    hero_signal_say(", under the ");
    hero_signal_say(hero_signal_dec(floor_s, floor));
    hero_signal_say(" this runtime keeps for a handler: the handler of signal ");
    hero_signal_say(hero_signal_dec(sig_s, (uint64_t)sig));
    if (name != NULL) {
        hero_signal_say(" (");
        hero_signal_say(name);
        hero_signal_say(")");
    }
    if (who != NULL && who[0] != '\0') {
        hero_signal_say(", ");
        if (hero_stack_is_heroes(who)) {
            hero_stack_say_heroes_name(who);
        } else {
            hero_signal_say("`");
            hero_signal_say(who);
            hero_signal_say("`");
        }
    }
    hero_signal_say(", was taken inside ");
    hero_signal_say(hero_signal_dec(standing_s, (uint64_t)standing));
    hero_signal_say(standing == 1 ? " handler" : " handlers");
    hero_signal_say(" that had not returned, and is not entered. A handler's own signal arrives inside it where "
                    "`SA_NODEFER` is set, and another signal arrives inside it where its `sa_mask` does not hold "
                    "that signal, so a handler slower than its signals is entered again before it returns, one level "
                    "a signal, until the stack ends, past which the kernel writes the next signal's frame over "
                    "whatever memory lies below or can write none, and the program corrupts that memory, hangs or "
                    "dies, with nothing said: install the handler without `SA_NODEFER` and with its other "
                    "signals in `sa_mask`, so the kernel holds each until the handler returns, or send the signal "
                    "less often than the handler takes to run");
    hero_signal_stop_end();
}

#endif
