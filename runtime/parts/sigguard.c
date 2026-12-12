/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sigguard.c — no Heroes code runs inside a signal handler (panel 246's
 * R4, enforced by panel 247's R1, R2 and R9; defect 2494).
 *
 * WHAT IT IS FOR. A Heroes function handed to C may be called by C from inside
 * a signal: given to `signal` or to the program's own `sigaction`, or called by
 * a handler written in C. There it reaches C the signal may have interrupted
 * half way: this runtime's allocator (`parts/alloc.c` brackets it, panel 247's
 * D), the buffers lent to C (`parts/lend.c`), `snprintf` in every number
 * formatted, stdio, `exit`. On Darwin the C library then kills the process by
 * SIGKILL with nothing said (a recursive `os_unfair_lock` in `snprintf`'s
 * locale, 10 runs of 10 of panel 247's `clocale` and `wraplocale`); on Linux
 * the same program goes on, its stdio corrupted in silence (the sitting's
 * ffi-pragmatist, 50 million lines where 32 stood).
 *
 * WHERE THE QUESTION IS ASKED: the first line of every THUNK, the one door from
 * C into Heroes code (`compiler/emit/callback_thunk.hero`), so a Heroes call by
 * name or through a value never asks it, and a program that hands C no
 * function has no thunk and no probe. Three questions, the cheapest first:
 *
 *   1. THE EXACT TEST. Is the thunk's own return address the delivery's? A
 *      signal's delivery calls a handler from one place in the system, Darwin's
 *      `_sigtramp`, Linux's `__kernel_rt_sigreturn` or glibc's `__restore_rt`,
 *      the same for a plain and an `SA_SIGINFO` handler, on any stack (315,846
 *      deliveries on Darwin arm64 and 2,001,938 on Linux arm64, one address
 *      each, never a call that was not a delivery: panel 247's ffi-pragmatist).
 *      It is learned once, below, and it needs no frame record and no list of
 *      the functions that install a handler: `signal`, `sigset`, `bsd_signal`,
 *      `sigvec`, a library's or the program's own `sigaction` alike.
 *   2. ONSTACK. Where the thunk's frame lies outside its thread's own stack,
 *      is the thread running on an alternate signal stack? Only a delivery
 *      puts it there (POSIX's `sigaltstack`, `SS_ONSTACK`), so a handler of
 *      C's on an alternate stack the program made, which no walk can climb out
 *      of, is answered by the kernel exactly (panel 247's `fown`).
 *   3. THE WALK. Was one of the HERO_SIGNAL_WALK frame records above the thunk
 *      entered by the delivery: a handler of C's that called the Heroes
 *      function, directly or through `exit`'s `atexit` list, `fork`'s
 *      `pthread_atfork` list or `qsort`? Bounded by the thread's own stack,
 *      read once per thread as it is claimed, never inside a signal.
 *
 * AND A FOURTH, ASKED WHERE A ROUTE STANDS (panel 251's R1, ratified
 * 2026-11-19; defect 2522): is this thread inside a handler of C's that the
 * runtime saw begin and has not seen end? On Linux this runtime wraps every
 * handler a program's C installs and keeps the wrappers' frames
 * (`parts/siginstall.c`); on Darwin it rewrites the pointers every image
 * outside the shared cache calls `sigaction` and `signal` through, and the
 * kernel enters every handler through its trampoline (`parts/rebind.c`). A
 * handler left by a jump is told from one jumped within by the record of the
 * jump's buffer, validated (`parts/sigjump.c` on Linux, `parts/rebind.c` on
 * Darwin): a jump to a buffer with no trusted record keeps the entry, so a
 * miss is a told refusal and never Heroes code inside a signal.
 *
 * WHAT IT DOES NOT SEE, said, and `parts/alloc.c`'s guard (D) stays beneath it
 * for that (panel 247's R2 and R3): where no route stands or a route's own
 * residue lies (defect 2522's rows: a handler installed by a raw system call,
 * by a `sigaction` a library reached by `dlvsym` or by a `dlsym` made inside
 * Darwin's shared cache, or by the cache on its own account), a handler whose
 * frames keep no record (a library built
 * `-fomit-frame-pointer`), one more than HERO_SIGNAL_WALK frames below the
 * Heroes function (glibc's `qsort` of 10,000 values), and Windows,
 * where a console's Ctrl-C runs on a thread Windows makes, which
 * `parts/thread.c`'s guard refuses, and a fault's handler runs on the faulting
 * thread. A thread C made, which nothing claimed, is refused here too, in that
 * guard's words and through the stop below, since a handler of C's may be
 * running on it (below, THE THUNK FINDS IT THROUGH A THREAD KEY).
 *
 * THE ONE STOP. Every refusal of a re-entrance by a signal, this file's, the
 * allocator's and the lend tracking's, ends through `hero_signal_stop`, which
 * is async-signal-safe from its first call to its last (spec § 6, *"An abort
 * ends the program at once, saying why"*): its words assembled from fixed parts
 * and a name copied byte by byte, one `write(2)`, no `snprintf`, no stdio, no
 * `abort()`; SIGABRT's default put back, raised, `_exit(134)` if that returns.
 * It is LATCHED ONCE PER PROCESS: two threads inside a refusal at once wrote
 * their words over each other (panel 247's critic, pid 74286), so the second
 * writes nothing and waits for the end the first is making. And every refusal
 * carries the one remedy (panel 247's R9), naming no C header: a header two
 * modules include holds two of its `static` flags, and the second module's
 * handler is then never read (panel 247's spec-warden, `swp6`). */

#include <signal.h>
#if defined(_WIN32)
#include <io.h>
#include <windows.h>
#else
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
#endif

/* What to write instead, the last words of every refusal below: spec § 13's
 * own sentence, byte for byte (panel 247's R5), each door named with its
 * header and its Heroes signature, as panel 247's R9 asks, and no C header,
 * the trap a `static` flag in one sets for a second module. Each refusal's
 * own first words say which way the function was reached, run as a handler
 * or called from one, so the sentence needs no clause of its own for that.
 * **A copy, held to the spec's line by the compiler's test** (defect 2533,
 * `compiler/emit/callback_thunk.hero`): batch 36 moved the spec's sentence
 * (cd693eec1) and this one stayed behind, telling every program refused
 * that Ctrl-C and SIGTERM alone make the stop answer, where
 * `hero_net_ask_stop` makes it too. */
#define HERO_SIGNAL_REMEDY                                                                                   \
    "No function of the program is a signal handler: after `hero_net_catch_stop() -> i64` (`hero_net.h`), " \
    "Ctrl-C, SIGTERM and `hero_net_ask_stop() -> ()` only make `hero_net_stop_asked() -> i64` answer 1 "    \
    "and a waiting call of that layer, or a mailbox's `receive` that finds it empty, answer stopped; "      \
    "`hero_signal_watch(sig: i32) -> i64` (`hero_os.h`) counts any other signal, and "                      \
    "`hero_signal_take(sig: i32) -> i64` gives the count since its last call."

/* 0 until the first refusal takes the stop. */
static _Atomic int hero_signal_stopping = 0;

/* C RETURNING INTO THE PROGRAM WHILE A HANDLER OF ITS THREAD STANDS (panel
 * 264's R3; lane as8). The emitted C asks after every call of an `extern`
 * function, before the program's next line: `hero_c_watched` is 0 until a
 * handler of C's first runs through this runtime's wrapper or trampoline (an
 * entry pushed, `parts/sigentries.c`, `parts/rebind_entries.c`), and never 0
 * again, so a program whose C runs no handler pays one load and one branch a
 * call; from then on each return asks `hero_c_returned`, below. 0 for ever on
 * Windows, where no entry is pushed. Shared by every thread and written by
 * each push only while it reads 0, so `_Atomic` (the `runtime` suite's rule
 * 3); read by the emitted C as C reads an `_Atomic int`, one load: a thread's
 * own entries are pushed on that thread, before the return that asks. */
_Atomic int hero_c_watched = 0;

/* Every byte of `text` to stderr: by `write(2)` through `hero_stderr_put`
 * (`parts/panic.c`), which never waits for a reader that takes nothing
 * (defect 2606); by `_write` on Windows. */
static void hero_signal_say(const char *text) {
    size_t left = 0;
    while (text[left] != '\0') left++;
#if defined(_WIN32)
    while (left > 0) {
        int put = _write(2, text, (unsigned int)left);
        if (put <= 0) return;
        text += put;
        left -= (size_t)put;
    }
#else
    hero_stderr_put(text, left);
#endif
}

/* The stop. `parts` are written one after another, then a line feed: one
 * line, since the latch admits one writer, and no buffer, so a refusal made
 * on a small alternate signal stack the program gave takes none of it.
 *
 * Every signal is held off the calling thread before the latch is taken, so a
 * second signal cannot run a second refusal on the thread already making the
 * first, which would wait on the latch for ever; SIGABRT alone is let through
 * again to end the process. */
static _Noreturn void hero_signal_stop(const char *const *parts, size_t count) {
#if !defined(_WIN32)
    sigset_t all;
    sigfillset(&all);
    pthread_sigmask(SIG_BLOCK, &all, NULL);
#endif
    if (atomic_exchange_explicit(&hero_signal_stopping, 1, memory_order_acq_rel) != 0) {
        for (;;) {
#if defined(_WIN32)
            Sleep(INFINITE);
#else
            pause();
#endif
        }
    }
    hero_runtime_spoke = 1;
    for (size_t i = 0; i < count; i++) hero_signal_say(parts[i]);
    hero_signal_say("\n");
    signal(SIGABRT, SIG_DFL);
#if !defined(_WIN32)
    sigset_t abort_only;
    sigemptyset(&abort_only);
    sigaddset(&abort_only, SIGABRT);
    pthread_sigmask(SIG_UNBLOCK, &abort_only, NULL);
#endif
    raise(SIGABRT);
    _exit(134);
}

#if !defined(_WIN32)
/* Every signal but a fault's held on this thread, the mask it had kept in
 * `was`: the jump hooks judge the handlers a jump passes over with it held
 * (`parts/sigjump_save.c`, `parts/rebind_jump.c`), so a handler installed
 * with `SA_NODEFER`, whose next signal lands inside that judgement, runs
 * after it rather than inside it. Asked since panel 264's R1 made the
 * judgement ask every older handler standing: a watchdog whose alarm repeats
 * every 100 microseconds, its handler jumping again from inside the judging
 * of its own last jump, nested on one stack until it overflowed, under Guard
 * Malloc on this Mac 3 runs of 6 at -O0 (lane r264's gate,
 * `fixedbugs-a-jump-out-of-a-handler-interrupting-a-callback-gives-its-
 * records-back`, the stack lldb read 40 frames deep in that judgement).
 * No fake frame of AddressSanitizer's (the empty statement): a handler's
 * wrapper calls it before anything is held, where a signal may land, and the
 * sanitizer's fake-stack allocation is no code a signal may re-enter (defect
 * d-lane-closeprep3-8, `parts/siginstall.c`'s wrapper). */
static void hero_signal_hold_all(sigset_t *was) {
    __asm__ volatile("");
    sigset_t every;
    sigfillset(&every);
    sigdelset(&every, SIGSEGV);
    sigdelset(&every, SIGBUS);
    sigdelset(&every, SIGILL);
    sigdelset(&every, SIGFPE);
    sigdelset(&every, SIGTRAP);
    pthread_sigmask(SIG_SETMASK, &every, was);
}
#endif

/* A HANDLER OF C'S RETURNED THAT THIS RUNTIME HAD SEEN A JUMP LEAVE (panel
 * 264's R1, defect 2919; `sigentries.c`'s `hero_sig_returned`, Darwin's
 * `hero_rebind_returned`): a handler that returns through its wrapper ran in
 * its own frames, so where this runtime had judged it left by a jump out of
 * it, or held it parked by one with no save point it saw to switch back
 * through, a save it cannot see brought the handler back, and the program's
 * code may have run while it was still to run again. Said from inside the
 * handler, async-signal-safe, as every refusal of this file. */
__attribute__((unused)) static _Noreturn void hero_signal_returned_refuse(void) {
    const char *const said[] = {
        "panic: a signal handler of C's returned after this runtime had judged it left by a jump out of "
        "it, or held it parked by one with no save point it saw to come back through: C brought the "
        "handler back by a save point this runtime cannot see (one written in assembly, or a library's "
        "own context switch), so the program's code may have run while the handler was still to run "
        "again, where neither this runtime's memory nor the C library's is safe to use. ",
        HERO_SIGNAL_REMEDY,
    };
    hero_signal_stop(said, sizeof said / sizeof said[0]);
}

/* A JUMP OUT OF A HANDLER THAT INTERRUPTED THIS RUNTIME'S ALLOCATOR (panel
 * 258's R1, provisional, author ratification pending; defect 2755). A handler
 * of C's that `siglongjmp`s out of the code it interrupted (a watchdog's
 * `SIGALRM`) abandons that code at whatever instruction the signal found, and
 * where that was inside this runtime's allocator, or its record of the buffers
 * lent to C, the bracket the code had opened was never closed: the landing
 * code's next allocation found it open and stopped the program saying *a
 * Heroes function given to C as a signal handler*, of a program that has none
 * (`alarm`, 8 processes of 8 at exit 134, or killed by the C library's own
 * allocator with nothing said). POSIX leaves everything after such a jump
 * undefined, and the C library's allocator the code was inside holds its own
 * lock (the sitting's ffi-pragmatist: 10 processes of 10 die with no Heroes
 * code at all, on Darwin and Linux). So the jump hooks (`parts/sigjump_save.c`
 * on Linux, `parts/rebind_jump.c` on Darwin) ask here, after a jump has left
 * every handler the thread stood in, and the program stops before the jump,
 * saying what happened, from inside the handler: async-signal-safe, as every
 * refusal of this file. A jump the hooks never see leaves the bracket open,
 * and its next use says the words below with the re-entrance they name
 * (`parts/alloc.c`'s `hero_alloc_reentered`). */
#if !defined(_WIN32)
static int hero_alloc_interrupted(void); /* `parts/alloc.c` */
static int hero_lend_interrupted(void);  /* `parts/lend.c` */

static void hero_signal_jump_checked(void) {
    int alloc = hero_alloc_interrupted();
    if (!alloc && !hero_lend_interrupted()) return;
    static const char *const said[] = {
        "panic: a signal handler jumped out of the code it interrupted while that code was inside this runtime's ",
        NULL,
        ", which nothing will ever finish: what runs after such a jump is undefined, the allocator's lock and "
        "lists may be left half written, so the program stops here, before the jump. A handler that ends work by "
        "jumping (`siglongjmp`, `longjmp`) may leave only code it is safe to abandon, and this runtime's "
        "allocation is not: count the signal instead, with `hero_signal_watch(sig: i32) -> i64` and "
        "`hero_signal_take(sig: i32) -> i64` (`hero_os.h`), and let the function return",
    };
    const char *parts[3] = {said[0], alloc ? "allocator" : "record of the buffers lent to C", said[2]};
    hero_signal_stop(parts, 3);
}
#endif

/* WHICH ROUTE STANDS (panel 251's R1): B' with J on Linux and every POSIX
 * system but Darwin, D-rebind with J on Darwin, none on Windows. */
#if defined(__APPLE__)
#define HERO_SIG_REBIND 1
#elif !defined(_WIN32)
#define HERO_SIG_WRAPS 1
#endif

#if !defined(_WIN32)

/* How many frame records above the thunk the walk reads. Eight reaches a
 * handler calling the function directly (one), through `exit` (three on both
 * POSIX legs), `fork` (three or four) and `qsort` of a few values (two to
 * five); glibc's `qsort` of many is deeper, and D is what stands there. */
#define HERO_SIGNAL_WALK 8

/* THE LEARNED ADDRESSES ARE KEPT MASKED (defect d-lane-sig-family-3). The walk
 * below compares words of the thread's stack with the delivery's return
 * address, and the runtime's own copies of that address, the locals of the
 * learning and of every thunk's question spilled in frames that are gone,
 * lay in such words: a fibre a program's own assembly started with its frame
 * pointer at its stack's top led the walk onto two of them, and a correct
 * program with no signal handler was refused in a handler's words
 * (`fm_top`, panel 262's compiler-engineer, under `--sanitize` on this Mac).
 * So every learned address is stored, and every word compared with it read,
 * XORed with this mask, which no code address equals (its high bits are no
 * user address's on either architecture): a spilled copy holds the masked
 * value, which unmasks to none. The probe's own delivery is made on an
 * alternate stack of its own, cleared after, so its frame is not left on the
 * thread's stack either. */
#define HERO_SIGNAL_MASK ((uintptr_t)0xa5c3000000000000ull)

/* The delivery's return address, for a plain handler and an `SA_SIGINFO` one,
 * 0 until learned; and whether it is: 0 not yet, 1 being learned, 2 learned.
 * Where B' stands, [2] and [3] are its wrapper's two calls of a program's
 * handler, plain and `SA_SIGINFO`, which call it on the system's behalf: a
 * Heroes function the program itself installed is called from there, and is
 * told as the system's call, as it is where no wrapper stands. */
static _Atomic uintptr_t hero_signal_returns[4];
static _Atomic int hero_signal_state = 0;
/* Which pair the probe running now learns: 0 the delivery's, 2 the wrapper's. */
static _Atomic int hero_signal_probing = 0;

static void hero_signal_probe_plain(int sig) {
    (void)sig;
    int at = atomic_load_explicit(&hero_signal_probing, memory_order_relaxed);
    atomic_store_explicit(&hero_signal_returns[at], (uintptr_t)__builtin_return_address(0) ^ HERO_SIGNAL_MASK,
                          memory_order_relaxed);
}

static void hero_signal_probe_info(int sig, siginfo_t *info, void *context) {
    (void)sig;
    (void)info;
    (void)context;
    int at = atomic_load_explicit(&hero_signal_probing, memory_order_relaxed);
    atomic_store_explicit(&hero_signal_returns[at + 1], (uintptr_t)__builtin_return_address(0) ^ HERO_SIGNAL_MASK,
                          memory_order_relaxed);
}

typedef int (*HeroSignalInstall)(int, const struct sigaction *, struct sigaction *);

#if defined(HERO_SIG_WRAPS)
/* `parts/siginstall.c`, below: the C library's own `sigaction`. */
static int hero_sig_real(int sig, const struct sigaction *act, struct sigaction *old);
#endif

/* One probe: SIGURG to `probe` through `install`, and the action the program
 * had put back the same way. A thread-directed `raise` is delivered before it
 * returns. The delivery's pair is learned through the C library's own
 * `sigaction`, never through B''s definition (a runtime that learned only its
 * own wrapper's address refused nothing: panel 247's critic); on Darwin the
 * call reaches D-rebind's rewritten slot, so the delivery learned is its
 * trampoline's, which enters every handler there. */
static char hero_signal_probe_stack[(size_t)64 << 10] __attribute__((aligned(16)));

static void hero_signal_probe(struct sigaction *probe, HeroSignalInstall install) {
    struct sigaction before;
    sigemptyset(&probe->sa_mask);
    stack_t own = {0}, was = {0};
    own.ss_sp = hero_signal_probe_stack;
    own.ss_size = sizeof hero_signal_probe_stack;
    bool alt = sigaltstack(&own, &was) == 0;
    if (alt) probe->sa_flags |= SA_ONSTACK;
    if (install(SIGURG, probe, &before) == 0) {
        raise(SIGURG);
        install(SIGURG, &before, NULL);
    }
    if (alt) {
        sigaltstack((was.ss_flags & SS_DISABLE) != 0 ? &(stack_t){.ss_flags = SS_DISABLE} : &was, NULL);
        memset(hero_signal_probe_stack, 0, sizeof hero_signal_probe_stack);
    }
}

/* Both kinds of handler probed through `install`, into the pair `at` names. */
static void hero_signal_probe_both(HeroSignalInstall install, int at) {
    atomic_store_explicit(&hero_signal_probing, at, memory_order_relaxed);
    struct sigaction probe;
    memset(&probe, 0, sizeof probe);
    probe.sa_handler = hero_signal_probe_plain;
    hero_signal_probe(&probe, install);
    memset(&probe, 0, sizeof probe);
    probe.sa_sigaction = hero_signal_probe_info;
    probe.sa_flags = SA_SIGINFO;
    hero_signal_probe(&probe, install);
}

/* LEARNED ONCE PER PROCESS, at the first crossing of a function into C (the
 * emitted `hero_callback_of`), on the thread making it, with SIGURG let
 * through there for the two probes and its mask put back: a program that hands
 * C no function never raises it. Before that crossing no thunk's address is
 * anywhere C can call it. SIGURG is ignored by default and passed on without a
 * stop by lldb (panel 247's compiler-engineer); one sent from outside during
 * the two probes is taken by them, and a program's own handler and an ignored
 * SIGURG stay as they were (the ffi-pragmatist's `urg.c`, 100 of 100). */
void hero_signal_learn(void) {
    if (atomic_load_explicit(&hero_signal_state, memory_order_acquire) == 2) return;
    int expect = 0;
    if (!atomic_compare_exchange_strong(&hero_signal_state, &expect, 1)) {
        while (atomic_load_explicit(&hero_signal_state, memory_order_acquire) != 2) sched_yield();
        return;
    }
    sigset_t urg;
    sigset_t was;
    sigemptyset(&urg);
    sigaddset(&urg, SIGURG);
    pthread_sigmask(SIG_UNBLOCK, &urg, &was);
#if defined(HERO_SIG_WRAPS)
    hero_signal_probe_both(hero_sig_real, 0);
    hero_signal_probe_both(sigaction, 2);
#else
    hero_signal_probe_both(sigaction, 0);
#endif
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    /* A probe the system refused learns nothing, and its kind is asked by the
     * other's address, the same on every leg measured; two refused leave the
     * questions below unasked rather than matching a frame whose return is 0.
     * The plain one is published last, with a release, so a thunk on any
     * thread that reads it with an acquire reads both. */
    uintptr_t plain = atomic_load_explicit(&hero_signal_returns[0], memory_order_relaxed);
    uintptr_t info = atomic_load_explicit(&hero_signal_returns[1], memory_order_relaxed);
    atomic_store_explicit(&hero_signal_returns[1], info != 0 ? info : plain, memory_order_relaxed);
    atomic_store_explicit(&hero_signal_returns[0], plain != 0 ? plain : info, memory_order_release);
    atomic_store_explicit(&hero_signal_state, 2, memory_order_release);
}

/* THE THREAD'S OWN STACK, read once as the thread is claimed (`parts/thread.c`:
 * `main`'s from `hero_args_set`, a worker's from `hero_spawn_enter` while its
 * signals are still held off), never inside a signal: glibc's
 * `pthread_getattr_np` allocates. Asked of the system rather than of
 * `parts/stack.c`'s guard, which `--sanitize` empties and the walk was then
 * blind (panel 247's compiler-engineer).
 *
 * THE THUNK FINDS IT THROUGH A THREAD KEY, NEVER A THREAD-LOCAL ACCESS, because
 * on a thread C made, which nothing claimed, the first access of a
 * thread-local is made inside the signal, and Darwin makes a thread's
 * thread-locals at their first access with `malloc` (dyld's
 * `instantiateVariable`): a thread interrupted inside the allocator was then
 * killed by SIGKILL with nothing said, 9 crash reports of plain C on this Mac,
 * 2026-11-13 (`_os_unfair_lock_recursive_abort < mfm_alloc <
 * instantiateVariable < _tlv_get_addr < handler < _sigtramp < mfm_free`). The
 * claim stores the record's address under the key; `pthread_getspecific`
 * reads a slot of the thread's own and allocates nothing, so a thread whose
 * slot is empty is one nothing claimed, told by 2492's words, and no
 * thread-local of this runtime is touched there. One read of the slot, where
 * the record was one thread-local access (four of those cost a `qsort`
 * comparator 3.7 times D's instructions, the compiler-engineer). */
#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)
/* How many of a route's handlers one thread may be inside at once; a deeper one
 * runs its handler without an entry (`parts/siginstall.c`, `parts/rebind.c`). */
#define HERO_SIG_DEPTH 8

/* How many save points' buffers J remembers per thread (`parts/sigjump.c`);
 * a full record overwrites its oldest pair. */
#define HERO_SIG_JUMPS 32

/* How many spans of frames of handlers left by a jump one thread keeps
 * (defect 2855); a full record merges two spans of one stack rather than
 * forget one (defect d-lane-sig-family-4). */
#define HERO_SIG_LEFT 16
#endif

/* One handler of C's this thread is inside, on both routes (Darwin's trampoline,
 * `parts/rebind.c`; Linux's wrapper, `parts/siginstall.c`; panel 255's R1 and
 * R3, defects 2679 and 2702). Its frame, compared and never read through;
 * its serial, one per push and never reused, which a record of route A names;
 * the alternate stack it was pushed on (none where `alt_lo == alt_hi`); how
 * many swaps made while it stood have not yet returned in their own frames
 * (rule 5); whether a `setcontext` into a coroutine's stack holds it until it
 * ends (rule 6); `unsure`, 1 where a jump this runtime could not follow passed
 * over it, 2 where the entry is itself a re-entry (a jump landed in frames
 * the thread had left), 3 where a jump onto a coroutine's stack passed over
 * it and did not leave it (defect 2705) and 4 the same onto a stack route A
 * holds a coroutine's with no switch into it seen (defect 2745), 5 where a jump
 * made inside its frames on a coroutine's stack landed off that stack while a
 * save point made inside them could still switch back (defect 2872), 6 where
 * a jump made inside its frames with no save point seen there landed off the
 * stack they lie on, not back into the call its signal interrupted (panel
 * 264's R1, defect 2919: a save point this runtime cannot see may switch back);
 * whether such a save point was made (`saved`); `kept`, why a jump this
 * runtime followed and judged left the entry standing with none of those marks
 * (`HERO_SIG_KEPT_UNPLACED`, `HERO_SIG_KEPT_AWAY`), for the refusal's words
 * alone; and whether it is gone, one store, so a nested signal never sees an
 * entry half moved. */
typedef struct {
    uintptr_t at;
    uint64_t serial;
    uintptr_t alt_lo;
    uintptr_t alt_hi;
    _Atomic int suspended;
    unsigned gen; /* bumped where a landing resumes the handler, so a swap's late return releases nothing */
    int held;
    int unsure;
    int saved;
    int kept;
    int dead;
    /* Where the signal interrupted a switch of contexts this thread was
     * making, the contexts that switch saves into and loads (defect 2871);
     * `cut_to` 0 elsewhere. */
    uintptr_t cut_from;
    uintptr_t cut_to;
    /* The stack pointer the signal interrupted, read from the context the
     * kernel hands the handler (defect 2918); 0 where none was read (an entry
     * a landing pushed). */
    uintptr_t int_sp;
} HeroSigEntry;

/* A switch of contexts a wrapper of `swapcontext` or `setcontext` has begun
 * (defect 2871): the wrapper's frame, 0 for none; the stack it lies on; the
 * context it saves into (0 for `setcontext`) and the one it loads. */
typedef struct {
    uintptr_t frame;
    uintptr_t lo;
    uintptr_t hi;
    uintptr_t from;
    uintptr_t to;
} HeroSigSwitch;

#if defined(HERO_SIG_REBIND)
typedef HeroSigEntry HeroRebindEntry;
#endif

typedef struct {
    uintptr_t lo;
    uintptr_t hi;
    /* This thread's slot in the claimed threads' stacks (`hero_signal_threads_lo`) plus one, 0 where it holds none. */
    int thread_at;
#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)
    /* The switch of contexts this thread has begun and not yet been seen to
     * end (defect 2871). */
    HeroSigSwitch switching;
    /* The carved ranges the last switch or jump this runtime saw on this
     * thread entered (`range_in`) and left (`range_out`), each its slot plus
     * one, 0 for none: hints, believed only where the slot as it stands still
     * holds the address asked (`hero_sig_range_moved`, defect 3259's costs). */
    volatile sig_atomic_t range_in;
    volatile sig_atomic_t range_out;
    /* What AddressSanitizer was last told of this thread's stack, under the
     * sanitizer alone (defect 2896, `parts/sigfiber.c`): the stack told last,
     * `fiber_lo == fiber_hi` for none; the sanitizer's own extent of the
     * thread's stack, learned where a switch was first told, `fiber_known`
     * once it is; and `fiber_open`, 1 while a switch the program's C began
     * itself (`__sanitizer_start_switch_fiber`) is not yet finished. */
    uintptr_t fiber_lo;
    uintptr_t fiber_hi;
    uintptr_t fiber_own_lo;
    uintptr_t fiber_own_hi;
    int fiber_known;
    int fiber_open;
    /* What a jump out of callbacks owes the sanitizer's fake stacks until it
     * lands (defect d-lane-route-sig2-3, `parts/sigfiber.c`'s
     * `hero_fiber_owe`): `fiber_owed` while it stands; the fake stack current
     * at the jump where the callback the jump abandons owned it
     * (`fiber_dead`, NULL for none); and the fake stack of the stack of C's it
     * lands on, `fiber_land`, kept by the callback's entry for the stack
     * `[fiber_land_lo, fiber_land_hi)`, empty where the landing is not known.
     * And `fiber_doomed`, a fake stack a landing left current nowhere, until
     * it is destroyed where no frame of the jump returns. */
    int fiber_owed;
    void *fiber_dead;
    void *fiber_land;
    uintptr_t fiber_land_lo;
    uintptr_t fiber_land_hi;
    void *fiber_doomed;
#endif
#if defined(HERO_SIG_WRAPS)
    /* B': the handlers this thread is inside, innermost last, `depth` past the
     * last one not gone; how many run with no entry because the record was
     * full (each refuses until it ends); the last serial given; whether a
     * handler of this thread ever ran on an alternate stack (only then can a
     * jump land in a handler's frames from outside). */
    HeroSigEntry entries[HERO_SIG_DEPTH];
    int depth;
    int lost;
    uint64_t serial;
    int alt_seen;
    /* The frames of the handlers this thread left by a jump (defect 2855):
     * each a span [left_lo, left_hi) of the stack [left_slo, left_shi) it lay
     * on, shrunk as the thread is seen running there again; a landing inside
     * one is that handler re-entered (rule 6). */
    uintptr_t left_lo[HERO_SIG_LEFT];
    uintptr_t left_hi[HERO_SIG_LEFT];
    uintptr_t left_slo[HERO_SIG_LEFT];
    uintptr_t left_shi[HERO_SIG_LEFT];
    int left_n;
    /* Set once a span could be kept by no merge within its own stack: every
     * one of the record's spans on a stack of its own (defect
     * d-lane-sig-family-4); from then on a landing below the frame making the
     * jump, on that frame's stack, is held a re-entry too, as before 2855. */
    int left_lost;
    /* J, route A only: which buffer each save point filled, the serial of the
     * innermost entry standing at the save (0 for none), the buffer's bytes
     * as the C library left them (0 until read at this thread's next save
     * point or jump or at a handler's begin), how many bytes it holds, and a
     * frame just below the stack pointer the save wrote, on the stack it
     * wrote it on (defect 2745); `jump_next` is the pair a full record
     * overwrites next. */
    uintptr_t jump_buf[HERO_SIG_JUMPS];
    uint64_t jump_entry[HERO_SIG_JUMPS];
    uint64_t jump_print[HERO_SIG_JUMPS];
    uint32_t jump_size[HERO_SIG_JUMPS];
    uintptr_t jump_sp[HERO_SIG_JUMPS];
    unsigned jump_next;
#elif defined(HERO_SIG_REBIND)
    /* Darwin's route: the handlers this thread is inside, innermost
     * last, `depth` past the last one not gone; how many run with no entry
     * because the record was full (each refuses until it ends); the last
     * serial given; whether a handler of this thread ever ran on an alternate
     * stack (only then can a jump land in a handler's frames from outside). */
    HeroSigEntry entries[HERO_SIG_DEPTH];
    int depth;
    int lost;
    uint64_t serial;
    int alt_seen;
    /* The frames of the handlers this thread left by a jump (defect 2855):
     * each a span [left_lo, left_hi) of the stack [left_slo, left_shi) it lay
     * on, shrunk as the thread is seen running there again; a landing inside
     * one is that handler re-entered (rule 6). */
    uintptr_t left_lo[HERO_SIG_LEFT];
    uintptr_t left_hi[HERO_SIG_LEFT];
    uintptr_t left_slo[HERO_SIG_LEFT];
    uintptr_t left_shi[HERO_SIG_LEFT];
    int left_n;
    /* Set once a span could be kept by no merge within its own stack: every
     * one of the record's spans on a stack of its own (defect
     * d-lane-sig-family-4); from then on a landing below the frame making the
     * jump, on that frame's stack, is held a re-entry too, as before 2855. */
    int left_lost;
#endif
} HeroSignalStack;

static _Thread_local HeroSignalStack hero_signal_stack;

/* The fourth question's four answers: no handler stands; one stands that
 * this runtime saw begin and no jump since passed over; one stands that a
 * jump it could not follow passed over, which may have left it; or one stands
 * that switched to another context and has not been seen to switch back or
 * to end (both routes count the switches); or one stands that a jump landed
 * back into, in frames the thread had left (both routes push such an entry);
 * or one stands that a jump onto a coroutine's stack passed over, a stack a
 * switch entered (ONSTACK) or one route A holds with no switch seen (HELD); or
 * one a jump off the coroutine's stack it runs on left with a save point inside
 * its frames (PARKED); or one a jump off the stack it runs on, with no save
 * point seen inside its frames, left for anywhere but back into the call its
 * signal interrupted (OFFSTACK, panel 264's R1); or one a jump left standing
 * that landed on a stack this runtime was never handed (UNPLACED), or that
 * was made off the handler's frames after a switch it cannot see (AWAY). */
#define HERO_SIG_OUTSIDE 0
#define HERO_SIG_INSIDE 1
#define HERO_SIG_UNSURE 2
#define HERO_SIG_SWITCHED 3
#define HERO_SIG_REENTERED 4
#define HERO_SIG_ONSTACK 5
#define HERO_SIG_HELD 6
#define HERO_SIG_PARKED 7
#define HERO_SIG_OFFSTACK 8
#define HERO_SIG_UNPLACED 9
#define HERO_SIG_AWAY 10

/* Why a jump this runtime followed left an entry standing with no mark
 * (`kept`): its landing lay on a stack the runtime was never handed, so it
 * could not place it against the handler's frames (UNPLACED); or it was made
 * off the handler's frames, from where a switch the runtime cannot see had
 * taken the thread (AWAY, the ffi-pragmatist's (e) of panel 264). */
#define HERO_SIG_KEPT_UNPLACED 1
#define HERO_SIG_KEPT_AWAY 2

#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)
/* A HANDLER THAT SWITCHES CONTEXTS INSIDE A SWITCH IT INTERRUPTED (defect
 * 2871, 2026-11-27; panel 262's ffi-pragmatist, `gtc`). A switch loads the
 * target's signal mask before its registers, Darwin's `setcontext` and
 * glibc's `swapcontext` alike, so a signal pending while blocked is delivered
 * inside the switch, on the stack being left, as soon as the target's mask
 * lets it through. A green-thread scheduler whose `SIGALRM` handler
 * `swapcontext`s to a thread never run before, whose context `getcontext`
 * made with the signal let through, meets that whenever its next tick is
 * already due: the handler runs again there with the scheduler's current
 * thread already the new one, saves into that thread's context, the one the
 * interrupted switch has yet to load, and the switch, resumed later, loads
 * the frames of a handler that has returned. Measured: `gtc` with the tick
 * forced due there (a wait of 7 ms in its handler) died at 134 with nothing
 * said, 3 runs of 3 on this Mac, which lldb read in a fourth as
 * `__stack_chk_fail` at the return of the runtime's `swapcontext` on a green
 * thread's stack, the very end of the one failure of 640 runs under
 * `--sanitize` there (its crash report); and as C alone, with
 * no Heroes runtime, by Bus error or Segmentation fault, 6 of 6 at `-O0` and
 * `-O2`; in Linux arm64, 139 plain, 3 of 3, and as C alone 2,222 ticks
 * found on another thread's stack than the scheduler's current one when its
 * output was cut at 20,000 bytes, 3 of 3. Neither
 * function is async-signal-safe, and POSIX leaves a call of one by a handler
 * that interrupted one undefined.
 *
 * So each wrapper of `swapcontext` and `setcontext` notes the switch it
 * begins, first of all its own frame and the two contexts, then the stack
 * that frame lies on once it has looked it up, until the switch is seen to
 * end (`parts/rebind_jump.c`, `parts/sigjump_save.c`); a delivery whose
 * interrupted frame records reach that frame within HERO_SIG_SWITCH_WALK
 * records interrupted the switch (each record read lies on that stack below
 * the frame, or, while the stack is not yet known, between the interrupted
 * stack pointer and the frame, copied by the kernel), and its entry keeps
 * the two contexts; and a `swapcontext` or `setcontext` its handler then
 * calls naming either of them stops the program before it switches, saying
 * why. A handler's switch naming other contexts runs, as it ran before: no
 * context the interrupted switch has yet to finish is touched, and both
 * libraries finish it when the handler returns
 * (`run/fixedbugs-2871-a-handler-swapping-other-contexts-inside-a-swapcontext-runs`,
 * which ran before this repair too). The end is seen where the switch returns
 * into a wrapper's frame, which puts back the switch it was made inside of,
 * or where a jump lands at or above the noted frame on its stack, or where
 * `makecontext` names that stack again; a switch to a context no wrapper
 * saved (a coroutine `makecontext` made, one `getcontext` saved) leaves the
 * note behind, and only a delivery whose own frame records reach that very
 * frame again reads it.
 *
 * What it does not reach, said: a jump out of such a handler, which panel
 * 258's refusal of the allocator's bracket sees and nothing here; a scheduler
 * whose first tick is due before its first switch begins (`gtc` arms its
 * timer and then switches, its current thread already the first), whose
 * handler interrupts the program's own code and saves the thread that is
 * running into another's context, a race of the program's own that C alone
 * dies of too (forced: Bus error on this Mac, SIGTRAP as C alone, 3 of 3); the
 * same race wherever the signal lands after the program chose the context it
 * will switch to and before its call of `swapcontext` or `setcontext` begins,
 * in the program's own code, where no runtime has seen a switch begin (`gt.h`
 * of panel 263 with that window of its own widened by a loop of 2000, Linux
 * arm64, `-O0`: 20 runs of 20 died of SIGSEGV with nothing said; lane
 * sig-family-3, step 199t; and once defect 2916's entries stood, the five
 * runs of 14,359 of `gt.hero` mode 0 at `-O0` and `-O2` in Linux arm64 that
 * died outside the stop's words, every one at a delivery in the program's own
 * code, read from their cores: `gt_switch_next` after `gt_cur = next`, and
 * `setitimer` before the first switch); a load the C library makes of a
 * context no wrapper asked for (glibc's of a coroutine's `uc_link` when its
 * function returns) and the load's last steps where its bounds are not known
 * (a Darwin whose `setcontext` reads otherwise than `rebind_decode.c`
 * expects); the first steps of a call on an architecture
 * with no entry of assembly (glibc's others); and a handler installed where
 * no route stands. */
#define HERO_SIG_SWITCH_WALK 8

/* A wrapper's own note of the switch it is made inside of, empty, in the
 * wrapper's frame. The wrappers carry no redzones (defect 2853: a switch may
 * never return, and redzones left behind would poison later frames), so
 * AddressSanitizer clears nothing of their frames on entry, and the shadow
 * there may still mark the redzones of instrumented frames a switch abandoned
 * (a handler that swapped away to a context its runner took above it leaves
 * every frame below that context poisoned). So the note's bytes are cleared in
 * the shadow before anything writes them: until then the C library's `memset`
 * of the note, which ASan checks, read a redzone of `gr_raise_deep`'s abandoned
 * frame as an overflow in `setcontext`, a correct program stopped at exit 1
 * (`run/fixedbugs-2702-a-handler-swapped-away-from-and-resumed-after-it-was-
 * left-form-2-on-the-own-stack-is-refused` at `--sanitize -O0` in Linux arm64,
 * lane sig-family-3, step 199p, once that case's padding was kept whole). */
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define HERO_SIG_ASAN 1
void __asan_unpoison_memory_region(void const volatile *addr, size_t size);
#endif
#endif
static void hero_signal_switch_none(HeroSigSwitch *note) {
#if defined(HERO_SIG_ASAN)
    __asan_unpoison_memory_region(note, sizeof *note);
#endif
    note->frame = 0;
    note->lo = 0;
    note->hi = 0;
    note->from = 0;
    note->to = 0;
}

/* THE ENTRIES STANDING BEFORE THEIR NOTE (defect 3019). A delivery reads the
 * frame records above the stack pointer it interrupted only to find an entry
 * of assembly whose wrapper has not yet published its note
 * (`hero_signal_in_entry`, below), and it read them, each word copied by the
 * kernel, at every delivery once any entry had run in the process: about
 * 2,600 ns more a delivery in Linux arm64 once a process had switched
 * contexts (lane h2916, step 264a), 2,300 to 2,700 ns on this Mac. So each
 * entry counts itself here as its first instructions, one atomic add on this
 * word before its frame (`sigjump_save.c`, `rebind_jump.c`), and its wrapper
 * takes itself off once its note is published and its two words cleared, and
 * a delivery while the count is 0 has no entry before its note on any thread,
 * its own included, and reads no record. The count is the process's and not
 * the thread's, which the entry's few instructions could not reach: an entry
 * standing on another thread makes a delivery here read the records as every
 * delivery did, a cost and never a miss. And an entry its wrapper never
 * reaches the note of (a handler that interrupted it jumping out) keeps the
 * count above 0 for good: every delivery then reads the records, as before
 * this defect. What it costs, said: two atomic adds on one shared word a
 * switch of contexts. */
#if (defined(__aarch64__) || defined(__x86_64__)) && !defined(HERO_SIG_ENTRY_IN_C)
#define HERO_SIG_ENTRY_ASM 1
#endif

#if defined(HERO_SIG_ENTRY_ASM)
__attribute__((visibility("hidden"), used)) _Atomic uint32_t hero_sig_entries_open = 0;
#endif

/* The entry whose two words `slots` are, taken off the count: only an entry of
 * assembly hands its wrapper its words, and only it counted itself. */
__attribute__((always_inline)) static inline void hero_signal_entry_closed(volatile uintptr_t *slots) {
#if defined(HERO_SIG_ENTRY_ASM)
    if (slots != NULL) atomic_fetch_sub_explicit(&hero_sig_entries_open, 1, memory_order_relaxed);
#else
    (void)slots;
#endif
}

/* The switch a wrapper begins, noted as the first thing the wrapper does: its
 * frame `frame` and its two contexts, the stack that frame lies on not yet
 * known (`lo` and `hi` 0, which `hero_signal_in_switch` then reads by the
 * kernel), the switch it is made inside of kept in `prev`. Until panel 263's gap
 * (d-p263-switch-stop-gap) the note was written only once the wrapper had
 * looked its frame's stack up among the ranges `makecontext` handed out and
 * asked every entry whether the switch must stop, and a delivery landing in
 * those steps found no switch noted: its handler's switch went through, and
 * the program died of the race with nothing said, or the runtime's next read
 * through a frame the race had reused faulted in words that blame a handle
 * (Linux arm64, `gt.hero` mode 0, `main` at beecb6c30: 7 runs of 100 at `-O0`,
 * the dying runs' deliveries read from their cores in `hero_sig_range_slot`
 * and in the stop's own loop; 7 of 50 under `--sanitize`).
 * WHAT CAME BEFORE THE NOTE IS THE ENTRY'S (defect 2916): the wrapper's own
 * first steps, the look-up of the thread's record and the copy of the note
 * it replaces, still came before it, and every run of `gt.hero` mode 0 that
 * died outside the stop's words died at a delivery landing there (Linux
 * arm64, push 6's tree: the cores of 9 of 10, at `swapcontext+0`, in
 * `pthread_getspecific`, in the record's look-up and in the C library's
 * `memcpy` of the old note; this Mac, 2 of 2). So the wrapper is reached
 * through an entry of assembly that keeps both contexts in a frame of its own
 * before any call (`hero_sig_entry_swap`, `hero_sig_entry_set`), the record
 * is looked up inline (`hero_signal_own_now`), and the old note is read into
 * registers, never copied by the C library, before the new one is published;
 * then the entry's two words are cleared (`slots`, NULL where none), and only
 * then is the frame's copy of the old note written, its shadow cleared first
 * as `hero_signal_switch_none` clears it. */
__attribute__((always_inline, no_sanitize("address"))) static inline void
hero_signal_switch_open(HeroSignalStack *own, uintptr_t frame, uintptr_t from, uintptr_t to, HeroSigSwitch *prev,
                        volatile uintptr_t *slots) {
    uintptr_t was_frame = own->switching.frame, was_lo = own->switching.lo, was_hi = own->switching.hi;
    uintptr_t was_from = own->switching.from, was_to = own->switching.to;
    own->switching.frame = 0;
    atomic_signal_fence(memory_order_seq_cst);
    own->switching.lo = 0;
    own->switching.hi = 0;
    own->switching.from = from;
    own->switching.to = to;
    atomic_signal_fence(memory_order_seq_cst);
    own->switching.frame = frame;
    atomic_signal_fence(memory_order_seq_cst);
    if (slots != NULL) {
        slots[0] = 0;
        slots[1] = 0;
    }
    atomic_signal_fence(memory_order_seq_cst);
    hero_signal_entry_closed(slots);
    hero_signal_switch_none(prev);
    prev->frame = was_frame;
    prev->lo = was_lo;
    prev->hi = was_hi;
    prev->from = was_from;
    prev->to = was_to;
}

/* An entry whose wrapper notes no switch (a thread this runtime never
 * claimed) clears its two words all the same, so no later delivery reads
 * them as a switch begun. */
__attribute__((always_inline)) static inline void hero_signal_entry_done(volatile uintptr_t *slots) {
    if (slots == NULL) return;
    slots[0] = 0;
    slots[1] = 0;
    atomic_signal_fence(memory_order_seq_cst);
    hero_signal_entry_closed(slots);
}

/* The switch `next` begins, the wrapper of `call` asking: refused where the
 * handler the thread runs now interrupted a switch and `next` names either
 * context of it, which the C library has yet to finish saving or loading;
 * else its note, opened by `hero_signal_switch_open`, takes the stack its
 * frame lies on, `lo` before `hi` (a delivery between them reads the stack as
 * not yet known), or is dropped where that stack is not known. A switch
 * naming other contexts is no harm the runtime sees, and runs. */
static void hero_signal_switch_begin(HeroSignalStack *own, const char *call, const HeroSigSwitch *next) {
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        const HeroSigEntry *e = &own->entries[i];
        if (e->dead) continue;
        if (e->cut_to == 0) break;
        bool named = (next->from != 0 && (next->from == e->cut_from || next->from == e->cut_to)) ||
                     next->to == e->cut_from || next->to == e->cut_to;
        if (!named) break;
        const char *const said[] = {
            "panic: a signal handler called `",
            call,
            "` naming a context that the code the signal interrupted was itself switching from or to, inside a "
            "`swapcontext` or `setcontext` of this thread that had not yet loaded the context it switches to: "
            "neither is async-signal-safe, and that switch, resumed, would save or load a context this one "
            "changes and resume frames that have returned, so the program stops here, before the switch. A "
            "handler that switches contexts may interrupt only code that is not switching: keep its signal "
            "blocked around every switch made outside a handler, and in the `uc_sigmask` of every context given "
            "to `makecontext` until that context runs",
        };
        hero_signal_stop(said, sizeof said / sizeof said[0]);
    }
    if (next->hi > next->lo && next->frame >= next->lo && next->frame < next->hi) {
        own->switching.lo = next->lo;
        atomic_signal_fence(memory_order_seq_cst);
        own->switching.hi = next->hi;
    } else {
        own->switching.frame = 0;
    }
}

/* The switch noted has ended, its wrapper's frame `frame` running again: the
 * switch it was made inside of, where that one's frame lies above it on its
 * stack (a handler's switch inside the switch it interrupted), is the one in
 * progress again; else none is. */
static void hero_signal_switch_back(HeroSignalStack *own, const HeroSigSwitch *prev, uintptr_t frame) {
    own->switching.frame = 0;
    if (prev->frame == 0 || frame < prev->lo || frame >= prev->frame) return;
    atomic_signal_fence(memory_order_seq_cst);
    own->switching.lo = prev->lo;
    own->switching.hi = prev->hi;
    own->switching.from = prev->from;
    own->switching.to = prev->to;
    atomic_signal_fence(memory_order_seq_cst);
    own->switching.frame = prev->frame;
}

/* A jump landing at `t`: at or above the noted frame on its stack, it leaves
 * the switch there for good. */
static void hero_signal_switch_left(HeroSignalStack *own, uintptr_t t) {
    if (own->switching.frame != 0 && t >= own->switching.frame && t < own->switching.hi) own->switching.frame = 0;
}

/* `makecontext` names `[lo, hi)` a coroutine's stack: a switch noted on it is
 * gone with it. */
static void hero_signal_switch_remade(HeroSignalStack *own, uintptr_t lo, uintptr_t hi) {
    if (own->switching.frame != 0 && lo < own->switching.hi && own->switching.lo < hi) own->switching.frame = 0;
}

/* `sigjump_record.c`, `rebind_record.c`: one word at `at`, copied by the
 * kernel, never loaded; false where the kernel refuses the copy. */
static bool hero_signal_word(uintptr_t at, uintptr_t *word);

/* Whether the code a delivery interrupted, its context `context`, is inside
 * the switch noted: its frame pointer is the noted frame, or links up to it
 * within HERO_SIG_SWITCH_WALK records, each read on the noted stack below the
 * noted frame and above the one before. While the note's stack is not yet
 * known (its wrapper's first steps) the records are read between the
 * interrupted stack pointer and the noted frame, each word copied by the
 * kernel (`hero_signal_word`): a word a race left wrong is an answer, never a
 * fault. The words read are other frames',
 * whose shadow AddressSanitizer may hold poisoned for their own locals, so
 * the walk is not instrumented: instrumented, it was told as an
 * `unknown-crash` inside the runtime under `--sanitize` at `-O2`, where a
 * handler resumes frames it left (`run/fixedbugs-2702-a-handler-swapped-away-
 * from-and-resumed-after-it-was-left-form-0-on-the-own-stack-is-refused` and
 * its form 2, this repair's first run of them). */
__attribute__((no_sanitize("address"))) static bool hero_signal_in_noted(const HeroSignalStack *own, uintptr_t fp,
                                                                        uintptr_t sp) {
    uintptr_t f = own->switching.frame;
    if (f == 0) return false;
    bool known = own->switching.hi > own->switching.lo;
    uintptr_t lo = known ? own->switching.lo : sp, hi = known ? own->switching.hi : f + 16;
    for (int i = 0; i < HERO_SIG_SWITCH_WALK; i += 1) {
        if (fp == f) return true;
        if (fp < lo || fp > f || fp + 16 > hi || (fp & 7) != 0) return false;
        uintptr_t next = 0;
        if (known) {
            next = HERO_RECORD_WORD((const uintptr_t *)fp, 0);
        } else if (!hero_signal_word(fp, &next)) {
            return false;
        }
        if (next <= fp) return false;
        fp = next;
    }
    return false;
}

/* THE C LIBRARY'S LOAD OF THE TARGET (defect 2916). A switch's last steps
 * are the C library's own load of the context it switches to, and the load
 * takes the target's frame pointer before it branches there: glibc 2.41's
 * `setcontext` on Linux arm64, which its `swapcontext` ends in, loads x29 at
 * +76, the stack pointer at +88 and branches at +292; Darwin's `_setcontext`
 * the stack pointer at +76, x29 at +88, and returns at +144 (both read in
 * lldb). From there the interrupted frame records are the target's, and the
 * walk above never reached the noted frame: one death of four at `-O2` in
 * Linux arm64 was a delivery at `setcontext+84`, its handler's switch let
 * through. So the code of each such load is known by its bounds (glibc's
 * `swapcontext` and `setcontext` by their symbols' sizes, `sigjump.c`;
 * Darwin's `_setcontext` by its words, `rebind_decode.c`), and a delivery
 * there is inside the switch noted where the C library is loading the very
 * context the note names: the interrupted stack pointer is that context's
 * own (above it by what x86-64 pushes, 16 bytes at most), or its frame
 * pointer is while the stack pointer still lies on the noted stack below the
 * noted frame. A load the C library makes of another context, as glibc's of
 * a coroutine's `uc_link` when its function returns, is no switch noted. The
 * two words of the target are copied by the kernel, and only for a delivery
 * inside such a load. Where no load's bounds are known (a Darwin whose
 * `setcontext` reads otherwise) this reaches nothing, as before. */
static _Atomic uintptr_t hero_signal_load_lo[2];
static _Atomic uintptr_t hero_signal_load_hi[2];

static void hero_signal_load_is(int k, uintptr_t lo, uintptr_t hi) {
    if (k < 0 || k > 1 || hi <= lo) return;
    atomic_store_explicit(&hero_signal_load_hi[k], hi, memory_order_relaxed);
    atomic_store_explicit(&hero_signal_load_lo[k], lo, memory_order_release);
}

/* Where a context keeps its stack and frame pointers, which the load takes. */
#if defined(__APPLE__) && defined(__aarch64__)
#define HERO_SIG_CTX_SP ((uintptr_t)0x148)
#define HERO_SIG_CTX_FP ((uintptr_t)0x138)
static inline uintptr_t hero_signal_strip(uintptr_t p) {
    __asm__("xpacd %0" : "+r"(p));
    return p;
}
#elif defined(__linux__) && defined(__aarch64__)
#define HERO_SIG_CTX_SP ((uintptr_t)offsetof(ucontext_t, uc_mcontext.sp))
#define HERO_SIG_CTX_FP ((uintptr_t)offsetof(ucontext_t, uc_mcontext.regs) + 29 * sizeof(uintptr_t))
static inline uintptr_t hero_signal_strip(uintptr_t p) { return p; }
#elif defined(__linux__) && defined(__x86_64__)
#define HERO_SIG_CTX_SP ((uintptr_t)offsetof(ucontext_t, uc_mcontext.gregs) + REG_RSP * sizeof(greg_t))
#define HERO_SIG_CTX_FP ((uintptr_t)offsetof(ucontext_t, uc_mcontext.gregs) + REG_RBP * sizeof(greg_t))
static inline uintptr_t hero_signal_strip(uintptr_t p) { return p; }
#else
#define HERO_SIG_CTX_SP ((uintptr_t)0)
#define HERO_SIG_CTX_FP ((uintptr_t)0)
static inline uintptr_t hero_signal_strip(uintptr_t p) { return p; }
#endif

__attribute__((no_sanitize("address"))) static bool hero_signal_loading(const HeroSignalStack *own, uintptr_t pc,
                                                                       uintptr_t fp, uintptr_t sp) {
    uintptr_t f = own->switching.frame, lo = own->switching.lo, hi = own->switching.hi, to = own->switching.to;
    if (f == 0 || hi <= lo || to == 0 || HERO_SIG_CTX_SP == 0) return false;
    bool in = false;
    for (int k = 0; k < 2; k += 1) {
        uintptr_t at = atomic_load_explicit(&hero_signal_load_lo[k], memory_order_acquire);
        if (at != 0 && pc >= at && pc < atomic_load_explicit(&hero_signal_load_hi[k], memory_order_relaxed)) in = true;
    }
    if (!in) return false;
    uintptr_t its_sp = 0, its_fp = 0;
    if (hero_signal_word(to + HERO_SIG_CTX_SP, &its_sp)) {
        its_sp = hero_signal_strip(its_sp);
        if (its_sp != 0 && sp <= its_sp && its_sp - sp <= 16) return true;
    }
    if (sp < lo || sp >= f || !hero_signal_word(to + HERO_SIG_CTX_FP, &its_fp)) return false;
    its_fp = hero_signal_strip(its_fp);
    return its_fp != 0 && fp == its_fp;
}

/* THE ENTRY'S OWN STEPS (defect 2916). A program's `swapcontext` and
 * `setcontext` reach this runtime's wrappers through an entry of assembly
 * (`sigjump_save.c` on Linux, `rebind_jump.c` on Darwin) whose first
 * instructions keep both contexts in a frame of its own, `from` (0 for
 * `setcontext`) and `to`, then call the wrapper, which clears them once its
 * note is published. So a delivery before the note reads the switch here: in
 * the entry's own instructions, from the registers the contexts came in; in
 * the wrapper's first steps or the one call it makes before its note, the
 * C library's leaf `pthread_getspecific`, from the entry's frame, found as
 * the frame record whose return address is the entry's own, or, inside the
 * wrapper's prologue before its record stands, as the frame pointer itself
 * where the return address is still in the link register (x86-64: on top of
 * the stack, or under the frame pointer the prologue pushed). Two records at
 * most are read above the interrupted stack pointer, within
 * HERO_SIG_ENTRY_REACH bytes, each word copied by the kernel, and only while
 * an entry stands before its note (`hero_sig_entries_open`, defect 3019). */
#if defined(HERO_SIG_ENTRY_ASM)
extern char hero_sig_entry_swap[], hero_sig_entry_swap_back[], hero_sig_entry_set[], hero_sig_entry_set_back[];
#define HERO_SIG_ENTRY_WALK 2
#define HERO_SIG_ENTRY_REACH ((uintptr_t)64 << 10)
#if defined(__aarch64__)
#define HERO_SIG_ENTRY_SLOTS 16
#else
#define HERO_SIG_ENTRY_SLOTS (-16)
#endif

/* The first two arguments the interrupted code holds. */
static void hero_signal_args(void *ctx, uintptr_t *a0, uintptr_t *a1) {
    ucontext_t *uc = (ucontext_t *)ctx;
#if defined(__APPLE__) && defined(__aarch64__)
    *a0 = (uintptr_t)uc->uc_mcontext->__ss.__x[0];
    *a1 = (uintptr_t)uc->uc_mcontext->__ss.__x[1];
#elif defined(__linux__) && defined(__x86_64__)
    *a0 = (uintptr_t)uc->uc_mcontext.gregs[REG_RDI];
    *a1 = (uintptr_t)uc->uc_mcontext.gregs[REG_RSI];
#elif defined(__linux__) && defined(__aarch64__)
    *a0 = (uintptr_t)uc->uc_mcontext.regs[0];
    *a1 = (uintptr_t)uc->uc_mcontext.regs[1];
#else
#error "the Heroes runtime does not build for this machine: parts/sigguard.c reads the interrupted code's first two arguments on Darwin arm64 and on Linux's AArch64 and x86-64 alone (hero_signal_args; feature 3172)"
#endif
}

static bool hero_signal_entry_back(uintptr_t w) {
    return w == (uintptr_t)hero_sig_entry_swap_back || w == (uintptr_t)hero_sig_entry_set_back;
}

__attribute__((no_sanitize("address"))) static bool hero_signal_in_entry(void *context, uintptr_t pc, uintptr_t fp,
                                                                        uintptr_t sp, uintptr_t lr, uintptr_t *from,
                                                                        uintptr_t *to) {
    uintptr_t a0 = 0, a1 = 0;
    if (pc >= (uintptr_t)hero_sig_entry_swap && pc < (uintptr_t)hero_sig_entry_swap_back) {
        hero_signal_args(context, &a0, &a1);
        *from = a0;
        *to = a1;
        return a1 != 0;
    }
    if (pc >= (uintptr_t)hero_sig_entry_set && pc < (uintptr_t)hero_sig_entry_set_back) {
        hero_signal_args(context, &a0, &a1);
        *from = 0;
        *to = a0;
        return a0 != 0;
    }
    if (atomic_load_explicit(&hero_sig_entries_open, memory_order_relaxed) == 0) return false;
    uintptr_t s = 0, r = fp;
    for (int i = 0; i < HERO_SIG_ENTRY_WALK; i += 1) {
        if (r < sp || r - sp > HERO_SIG_ENTRY_REACH || (r & 7) != 0) break;
        uintptr_t up = 0, back = 0;
        if (!hero_signal_word(r + 8, &back) || !hero_signal_word(r, &up)) break;
        if (hero_signal_entry_back(back)) {
            s = up;
            break;
        }
        if (up <= r) break;
        r = up;
    }
    /* The wrapper's prologue, before its own record stands: the frame pointer
     * is still the entry's, which the walk read as the program's. */
#if defined(__aarch64__)
    if (s == 0 && hero_signal_entry_back(lr)) s = fp;
#else
    (void)lr;
    uintptr_t top = 0;
    if (s == 0 && hero_signal_word(sp, &top) && hero_signal_entry_back(top)) s = fp;
    if (s == 0 && hero_signal_word(sp + 8, &top) && hero_signal_entry_back(top)) s = fp;
#endif
    if (s == 0 || s < sp || s - sp > HERO_SIG_ENTRY_REACH || (s & 7) != 0) return false;
    uintptr_t was_from = 0, was_to = 0;
    uintptr_t at = (uintptr_t)((intptr_t)s + HERO_SIG_ENTRY_SLOTS);
    if (!hero_signal_word(at + 8, &was_to) || was_to == 0 || !hero_signal_word(at, &was_from)) return false;
    *from = was_from;
    *to = was_to;
    return true;
}
#endif

/* Whether a delivery, its context `context`, interrupted a switch of this
 * thread before it loaded its target, and that switch's two contexts: one
 * its wrapper noted, the frame records reaching the noted frame or the C
 * library loading the noted target; or one whose entry has not yet reached
 * its note. */
__attribute__((no_sanitize("address"))) static bool hero_signal_in_switch(const HeroSignalStack *own, void *context,
                                                                         uintptr_t *from, uintptr_t *to) {
    *from = 0;
    *to = 0;
    if (context == NULL) return false;
    uintptr_t pc = 0, fp = 0, sp = 0, lr = 0;
    hero_stack_regs(context, &pc, &fp, &sp, &lr);
    if (hero_signal_in_noted(own, fp, sp) || hero_signal_loading(own, pc, fp, sp)) {
        *from = own->switching.from;
        *to = own->switching.to;
        return true;
    }
#if defined(HERO_SIG_ENTRY_ASM)
    return hero_signal_in_entry(context, pc, fp, sp, lr, from, to);
#else
    (void)lr;
    return false;
#endif
}

/* A delivery's entry, `mine` its serial, given the stack pointer the signal
 * interrupted, read from the kernel's context (defect 2918): a jump out of
 * the handler that lands at or above it, on the stack it lies on, lands back
 * in the call the signal interrupted. */
__attribute__((no_sanitize("address"))) static void hero_signal_mark_from(HeroSignalStack *own, uint64_t mine,
                                                                         void *context) {
    if (mine == 0 || context == NULL) return;
    uintptr_t pc = 0, fp = 0, sp = 0, lr = 0;
    hero_stack_regs(context, &pc, &fp, &sp, &lr);
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        if (own->entries[i].serial == mine) {
            own->entries[i].int_sp = sp;
            return;
        }
    }
}

/* A delivery's entry, `mine` its serial, given the contexts of the switch
 * the signal interrupted (`cut`, the two `hero_signal_in_switch` read). */
static void hero_signal_mark_cut(HeroSignalStack *own, uint64_t mine, bool cut, uintptr_t from, uintptr_t to) {
    if (!cut || mine == 0) return;
    for (int i = own->depth - 1; i >= 0; i -= 1) {
        if (own->entries[i].serial == mine) {
            own->entries[i].cut_from = from;
            own->entries[i].cut_to = to;
            return;
        }
    }
}
#endif

#if defined(HERO_SIG_WRAPS)
/* `parts/sigentries.c`, below: is this thread inside a wrapped handler? And
 * the top of the coroutine range a frame lies on (defect 2852). */
static int hero_sig_inside(HeroSignalStack *own);
static bool hero_sig_coroutine_top(uintptr_t frame, uintptr_t *top);
#elif defined(HERO_SIG_REBIND)
/* `parts/rebind.c`, below: is this thread inside a trampolined handler? */
static int hero_rebind_inside(void);
static bool hero_rebind_coroutine_top(uintptr_t frame, uintptr_t *top);
#endif

/* The key, made once by the first claim, `main`'s, before any thunk exists;
 * and whether it is: 0 not yet, 1 being made, 2 made. */
static _Atomic pthread_key_t hero_signal_key;
static _Atomic int hero_signal_keyed = 0;

#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)
/* The claimed thread's record, as `hero_sig_own` and `hero_rebind_own` find
 * it, through the thread key, never a thread-local access; inline, so the
 * switch's wrappers make no call of their own before their note but the C
 * library's leaf `pthread_getspecific` (defect 2916). */
__attribute__((always_inline)) static inline HeroSignalStack *hero_signal_own_now(void) {
    if (atomic_load_explicit(&hero_signal_keyed, memory_order_acquire) != 2) return NULL;
    return pthread_getspecific(atomic_load_explicit(&hero_signal_key, memory_order_relaxed));
}
#endif

/* 2492's refusal (`parts/thread.c`), async-signal-safe. */
static _Noreturn void hero_thread_refuse(const char *what);

/* EVERY CLAIMED THREAD'S OWN STACK, FOR A JUMP THAT LANDS ON ANOTHER'S
 * (defect d-lane-route-sig-1). A signal the program did not hold on a thread is
 * delivered there, wherever the buffer its handler jumps to was saved: on
 * Darwin a watchdog's jump on `main` gave every thread `main`'s mask until
 * this defect (`rebind_jump.c`), and on any system a thread the program never
 * told to hold the alarm may take it. Its handler's jump to a save point
 * another thread made then runs the jumping thread on that thread's stack, over
 * its live frames: two threads on one stack, which C leaves undefined and which
 * read as this runtime's false refusals, a sanitizer's deadly signal, a null
 * read or a hang. So each claimed thread's own stack is kept here while the
 * thread stands, a slot taken at its claim and given back at its end
 * (`parts/spawn.c`), and a jump of the setjmp family or a `setcontext`
 * landing on another's, on no stack of the jumping thread's own and no
 * coroutine's, is refused before it is made (`hero_signal_jumped_across`,
 * asked by each route's jumps, `rebind_jump.c` and `sigjump_save.c`). A slot
 * is read inside a signal: atomic loads alone, `lo` written after `hi` and
 * cleared before it.
 * The runtime starts 256 threads at most at once (`parts/spawn.c`), and with
 * `main` they take 257 of these slots; a thread that finds none keeps none,
 * and a jump onto its stack is judged as before. */
#define HERO_SIGNAL_THREADS 512
static _Atomic uintptr_t hero_signal_threads_lo[HERO_SIGNAL_THREADS];
static _Atomic uintptr_t hero_signal_threads_hi[HERO_SIGNAL_THREADS];
static _Atomic int hero_signal_threads_taken[HERO_SIGNAL_THREADS];

#if defined(HERO_SIG_WRAPS)
static void hero_sig_ranges_claimed(uintptr_t lo, uintptr_t hi);
#elif defined(HERO_SIG_REBIND)
static void hero_rebind_ranges_claimed(uintptr_t lo, uintptr_t hi);
#endif

static void hero_signal_thread_kept(HeroSignalStack *own) {
    own->thread_at = 0;
    if (own->hi <= own->lo) return;
    /* A range named over this thread's own stack before it was claimed is
     * memory given back and taken again (lane stalerange). */
#if defined(HERO_SIG_WRAPS)
    hero_sig_ranges_claimed(own->lo, own->hi);
#elif defined(HERO_SIG_REBIND)
    hero_rebind_ranges_claimed(own->lo, own->hi);
#endif
    for (int i = 0; i < HERO_SIGNAL_THREADS; i += 1) {
        int none = 0;
        if (atomic_compare_exchange_strong(&hero_signal_threads_taken[i], &none, 1)) {
            atomic_store(&hero_signal_threads_hi[i], own->hi);
            atomic_store(&hero_signal_threads_lo[i], own->lo);
            own->thread_at = i + 1;
            return;
        }
    }
}

/* At the thread's end, its slot given back. */
static void hero_signal_thread_ended(void) {
    int i = hero_signal_stack.thread_at - 1;
    if (i < 0 || i >= HERO_SIGNAL_THREADS) return;
    hero_signal_stack.thread_at = 0;
    atomic_store(&hero_signal_threads_lo[i], 0);
    atomic_store(&hero_signal_threads_hi[i], 0);
    atomic_store(&hero_signal_threads_taken[i], 0);
}

/* Whether `at` lies on the own stack of a claimed thread other than the one
 * whose record is `own`. Inside a signal. */
__attribute__((unused)) static bool hero_signal_on_another(const HeroSignalStack *own, uintptr_t at) {
    if (at >= own->lo && at < own->hi) return false;
    for (int i = 0; i < HERO_SIGNAL_THREADS; i += 1) {
        if (i == own->thread_at - 1) continue;
        uintptr_t lo = atomic_load_explicit(&hero_signal_threads_lo[i], memory_order_relaxed);
        if (lo == 0 || at < lo) continue;
        uintptr_t hi = atomic_load_explicit(&hero_signal_threads_hi[i], memory_order_relaxed);
        if (at < hi) return true;
    }
    return false;
}

/* THE FRAME A CARVED RANGE LIES IN (lane stalerange, d-lane-stalerange-2). A
 * range `makecontext` is handed inside the calling thread's own stack lies in
 * the frame of a function of that thread, which carved it (an `alloca`, a
 * local array); it is memory only while that frame stands, and nothing the
 * runtime sees marks the frame's return. So at `makecontext` the chain of
 * frame records is climbed from the call to the first record at or above the
 * range's top: the carving function's own, or a caller's, every one of them a
 * frame that stands at least as long as the carving one, since the frames
 * between the call and the range are the carving function's callees. Its two
 * words, the frame pointer and the return address it saved, are kept; a frame
 * writes them in its prologue and never again while it stands, so once they
 * differ the carving frame has returned and the range names memory that is no
 * longer the coroutine's: dead to every question of its life, whatever a
 * switch once did. Measured before it was written (lane stalerange's `chain`
 * probe, the four builds, this Mac and Linux arm64, clang): the first record
 * above a block carved by `alloca` or as a local array is the carving
 * helper's own, and its words change once the helper returned and another
 * call stood there.
 *
 * On AArch64, whose two systems here keep frame records (Darwin's ABI, and
 * clang's default on Linux, measured), and on x86-64, where the units this
 * compiler builds and its runtime keep them (`-fno-omit-frame-pointer`,
 * `compiler/cli/flags.hero`; measured under Rosetta, Linux x86-64, glibc
 * 2.39, step 261c); a record is believed only where it is 16-aligned, rises
 * inside the thread's stack, and the return address it saved follows a call
 * instruction (`BL`, `BLR` or an authenticated `BLR`; `CALL`), so a register
 * holding something else is never read as one. Where the chain
 * is not so (C built without frame records between the call and the carving
 * frame) no record is kept, and the range is read by its life alone, as
 * before. A record that comes back unchanged though its frame returned (the
 * same call made again at the same depth, lane stalerange's ABA probes, this
 * Mac and Linux arm64 at `-O0`) is answered by the coroutine's base, 16 bytes
 * the runtime writes at the range's top as the coroutine first runs
 * (`hero_stack_base_make`, defect 3259); and every hook that sees the thread
 * run on its own stack above a carved range ends it. */
#if defined(__aarch64__)
static bool hero_stack_called(uintptr_t ret) {
    if ((ret & 3) != 0 || ret < 8) return false;
    uintptr_t at = ret - 4, word = 0;
    if (!hero_signal_word(at & ~(uintptr_t)7, &word)) return false;
    uint32_t insn = (uint32_t)((at & 4) != 0 ? word >> 32 : word);
    return (insn & 0xFC000000u) == 0x94000000u || (insn & 0xFFFFFC1Fu) == 0xD63F0000u ||
           (insn & 0xFEFFF800u) == 0xD63F0800u;
}
#elif defined(__x86_64__)
/* On x86-64 the return address follows a `call`: `E8` and a 32-bit offset, or
 * `FF` with a ModRM byte whose reg field is 2, its length read from the ModRM
 * (and SIB) byte, a REX prefix before it moving nothing (Intel's manual, the CALL
 * instruction). The eight bytes before `ret` copied by the kernel. */
static bool hero_stack_called(uintptr_t ret) {
    if (ret < 16) return false;
    uintptr_t lo = (ret - 8) & ~(uintptr_t)7, w[2] = {0, 0};
    if (!hero_signal_word(lo, &w[0]) || !hero_signal_word(lo + 8, &w[1])) return false;
    const unsigned char *bytes = (const unsigned char *)w;
    size_t end = (size_t)(ret - lo);
    if (end >= 5 && bytes[end - 5] == 0xE8) return true;
    for (size_t len = 2; len <= 7 && len <= end; len += 1) {
        size_t at = end - len;
        if (bytes[at] != 0xFF || at + 1 >= end) continue;
        unsigned modrm = bytes[at + 1], mod = modrm >> 6, rm = modrm & 7;
        if ((modrm & 0x38) != 0x10) continue;
        size_t want = 2;
        if (mod != 3 && rm == 4) {
            want += 1;
            if (at + 2 >= end) continue;
            if (mod == 0 && (bytes[at + 2] & 7) == 5) want += 4;
        }
        if (mod == 0 && rm == 5) want += 4;
        if (mod == 1) want += 1;
        if (mod == 2) want += 4;
        if (want == len) return true;
    }
    return false;
}
#endif

/* A RECORD IS BELIEVED ONLY WHERE THE UNWINDER AGREES (defect 3259). A word
 * pair the climb meets is a frame record only if a frame wrote it, and a C
 * function built without records (`-fomit-frame-pointer`, and x86-64's
 * default at `-O2`: Apple clang 21, `-target x86_64-linux-gnu`, names rbp on
 * no line of such a function) leaves in the frame register whatever its
 * caller left there, or a value of its own where the register is free: a
 * pointer to two words of a live frame, the second a saved return address,
 * passes every test the climb puts (16-aligned, rising, the second word after
 * a call). Kept as the carving frame's record, the pair's change while the
 * coroutine lived read the range as ended, and a callback 20,000 deep in a
 * 256 KiB coroutine ran past the block at exit 0 (task 3012's item 5: this Mac
 * at the four builds, the library at `-O2` and `-O0`, and Linux arm64).
 *
 * So the record is asked of the C library's unwinder, which steps a frame by
 * its unwind tables and not by the frame register, and is that frame's only
 * where the frame holding its address returns to the record's second word. A pair a frame did not write names no frame's return
 * address there: a stale one names a call long returned, a forged one a call
 * of its writer's choosing. A record a live caller wrote (item 1's helpers,
 * built without records, below a caller that keeps them) agrees, and its
 * witness stays. A frame with no unwind table ends the walk (this Mac's
 * libunwind, `_URC_END_OF_STACK` at a function of assembly with none: lane
 * r-3259's probe), and the range is then read by its life alone, as one with
 * no record is: the side that never reads a live range as ended.
 *
 * The unwinder is libunwind's on Darwin (`_Unwind_Backtrace`, libSystem,
 * re-exported from `/usr/lib/system/libunwind.dylib`) and libgcc's on Linux.
 * It is called from `makecontext`'s hook, never inside a signal, with every
 * signal held but the faults (`hero_signal_hold_all`), so no handler of this
 * thread runs while it holds whatever lock its tables' search takes; and a
 * fault's handler asks no name of the loader while it walks
 * (`hero_stack_unwinding`, `parts/stack.c`). */
#if defined(__aarch64__) || defined(__x86_64__)
typedef struct {
    uintptr_t at;
    uintptr_t ret;
    uintptr_t last;
    int frames;
    bool agreed;
} HeroStackAgreed;

/* `_Unwind_GetCFA` reads a frame's own stack pointer at its call, on
 * Darwin's unwinder and GNU's alike (`parts/unwind.c`): a frame spans from
 * its own to its caller's. So the first frame met whose stack pointer lies
 * above the record is the caller of the frame holding it, and its resume, the
 * address `_Unwind_GetIP` reads, is that frame's return address. The first
 * frame met is this walk's own, never the caller asked of. */
static _Unwind_Reason_Code hero_stack_agreed_step(struct _Unwind_Context *ctx, void *arg) {
    HeroStackAgreed *walk = (HeroStackAgreed *)arg;
    uintptr_t ip = (uintptr_t)_Unwind_GetIP(ctx), sp = (uintptr_t)_Unwind_GetCFA(ctx);
    if (walk->frames > 0 && sp > walk->at) {
        walk->agreed = ip == walk->ret;
        return _URC_NORMAL_STOP;
    }
    walk->frames += 1;
    if (walk->frames > 4096 || (walk->frames > 1 && sp <= walk->last)) return _URC_NORMAL_STOP;
    walk->last = sp;
    return _URC_NO_REASON;
}

__attribute__((noinline)) static bool hero_stack_agreed(uintptr_t at, uintptr_t ret) {
    HeroStackAgreed walk = {.at = at, .ret = ret, .last = 0, .frames = 0, .agreed = false};
    sigset_t was;
    hero_signal_hold_all(&was);
    hero_stack_unwinding = 1;
    _Unwind_Backtrace(hero_stack_agreed_step, &walk);
    hero_stack_unwinding = 0;
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    return walk.agreed;
}
#endif

/* The record above `[range_lo, range_hi)` in the chain from `fp`, on the
 * stack `[lo, hi)`: true with its address and its two words where every
 * record on the way is believed and the unwinder agrees the record is a
 * frame's (`hero_stack_agreed`, defect 3259). Called by `makecontext`'s hook,
 * never inside a signal; the words below `hi` and above the calling frame are
 * mapped. */
__attribute__((unused)) static bool hero_stack_anchor_find(uintptr_t fp, uintptr_t lo, uintptr_t hi, uintptr_t range_lo,
                                                           uintptr_t range_hi, uintptr_t *at, uintptr_t *w0,
                                                           uintptr_t *w1) {
#if defined(__aarch64__) || defined(__x86_64__)
    for (int step = 0; step < 4096; step += 1) {
        if ((fp & 15) != 0 || fp < lo || hi - fp < 16) return false;
        if (fp >= range_lo && fp < range_hi) return false;
        uintptr_t next = hero_stack_word(fp), ret = hero_stack_word(fp + sizeof(uintptr_t));
        if (!hero_stack_called(ret)) return false;
        if (fp >= range_hi) {
            if (!hero_stack_agreed(fp, ret)) return false;
            *at = fp;
            *w0 = next;
            *w1 = ret;
            return true;
        }
        if (next <= fp) return false;
        fp = next;
    }
#else
    (void)fp, (void)lo, (void)hi, (void)range_lo, (void)range_hi, (void)at, (void)w0, (void)w1;
#endif
    return false;
}

/* Whether the record kept at `at` no longer holds `w0` and `w1`: its frame
 * returned. Read by a load on the thread whose stack `[lo, hi)` (`own`, NULL
 * for none) holds it, else copied by the kernel (`hero_signal_word`), which
 * answers for a stack already gone rather than faulting: a record the kernel
 * cannot copy where it copies this frame's own word is memory that is gone. A
 * kernel refusing every copy says nothing, and the record stands. Atomic
 * loads and system calls alone: inside a signal. */
__attribute__((unused)) static bool hero_stack_anchor_moved(const HeroSignalStack *own, uintptr_t at, uintptr_t w0,
                                                            uintptr_t w1) {
    if (own != NULL && own->hi > own->lo && at >= own->lo && own->hi - at >= 16) {
        return hero_stack_word(at) != w0 || hero_stack_word(at + sizeof(uintptr_t)) != w1;
    }
    uintptr_t a = 0, b = 0;
    if (hero_signal_word(at, &a) && hero_signal_word(at + sizeof(uintptr_t), &b)) return a != w0 || b != w1;
    uintptr_t probe = 0;
    return hero_signal_word((uintptr_t)&probe, &probe);
}

/* The refusal, said as every refusal of a signal is (async-signal-safe). */
__attribute__((unused)) static _Noreturn void hero_signal_jumped_across(void) {
    const char *const said[] = {
        "panic: a jump (`longjmp`, `siglongjmp`, `_longjmp` or `setcontext`) made on one thread of this program "
        "lands on another thread's own stack, at a save point that thread made: C allows a jump only back into the "
        "thread that saved the buffer, and made, the jump would run two threads on one stack. A signal's handler runs "
        "on whichever thread takes the signal, so where a handler jumps, every thread but the one whose buffer it "
        "jumps to holds that signal (`pthread_sigmask` before the thread starts, which a thread it starts inherits), "
        "or the buffer is the taking thread's own (`_Thread_local`)"};
    hero_signal_stop(said, 1);
}

static void hero_signal_measure(void) {
#if defined(__APPLE__)
    pthread_t self = pthread_self();
    uintptr_t top = (uintptr_t)pthread_get_stackaddr_np(self);
    hero_signal_stack.lo = top - pthread_get_stacksize_np(self);
    hero_signal_stack.hi = top;
#else
    pthread_attr_t attr;
    void *addr = NULL;
    size_t size = 0;
    if (pthread_getattr_np(pthread_self(), &attr) == 0) {
        pthread_attr_getstack(&attr, &addr, &size);
        pthread_attr_destroy(&attr);
    }
    hero_signal_stack.lo = (uintptr_t)addr;
    hero_signal_stack.hi = (uintptr_t)addr + size;
#endif
    int expect = 0;
    if (atomic_compare_exchange_strong(&hero_signal_keyed, &expect, 1)) {
        pthread_key_t key;
        if (pthread_key_create(&key, NULL) != 0) hero_panic("the system refused this runtime a thread key");
        atomic_store_explicit(&hero_signal_key, key, memory_order_relaxed);
        atomic_store_explicit(&hero_signal_keyed, 2, memory_order_release);
    } else {
        while (atomic_load_explicit(&hero_signal_keyed, memory_order_acquire) != 2) sched_yield();
    }
    if (pthread_setspecific(atomic_load_explicit(&hero_signal_key, memory_order_relaxed), &hero_signal_stack) != 0) {
        hero_panic("the system refused this runtime a thread key's slot");
    }
    hero_signal_thread_kept(&hero_signal_stack);
}

/* How a refusal was reached, which its first words say. */
#define HERO_SIGNAL_CALLED 0    /* the delivery's own frame is live beneath it */
#define HERO_SIGNAL_DELIVERED 1 /* the system called it itself */
#define HERO_SIGNAL_UNFOLLOWED 2
#define HERO_SIGNAL_STANDING 3
#define HERO_SIGNAL_SWITCHED 4
#define HERO_SIGNAL_REENTERED 5
#define HERO_SIGNAL_ONSTACK 6
#define HERO_SIGNAL_HELD 7
#define HERO_SIGNAL_PARKED 8
#define HERO_SIGNAL_OFFSTACK 9
#define HERO_SIGNAL_UNPLACED 10
#define HERO_SIGNAL_AWAY 11

/* EVERY REFUSAL THE FOURTH QUESTION MAKES SAYS WHAT THE RUNTIME KNOWS, never
 * more (the author's ruling B of 2026-11-20 on defect 2522's rows 1 and 2).
 * The runtime saw the handler begin and has not seen it end; it cannot tell a
 * handler still running from one C left by a jump it sees no event for, and
 * running the function would then be a bet on memory, so the refusal stands,
 * a known cost of a correct program (robustness ranks first, CLAUDE.md §
 * Precedence), and its words are true of both.
 *
 * HERO_SIGNAL_STANDING: no jump since the handler began is known to have
 * passed over it. R1's words, *C called it while handling a signal*, were
 * false where C left the handler by a jump that is no call of the C
 * library's: the inline `__builtin_setjmp` pair at `-O0` on x86-64 refused a
 * correct jump out 20 runs of 20 in the emulated Linux x86-64 image
 * (lane-signals, 2026-11-20), and a jump made inside a system library or a
 * C++ exception leaves no event either. R1's words stay for the exact test,
 * ONSTACK and the walk, which find the delivery's own frame live beneath the
 * function, so are true.
 *
 * And since panel 264's R5 (defect 2919) STANDING's examples begin with a
 * library's own context switch, which leaves no event either: a handler that
 * switched away by Boost.Context's `jump_fcontext` and waits there while C
 * calls the program elsewhere was refused in words naming three causes it had
 * none of (the sitting's critic, its §§ 7 and 8).
 *
 * HERO_SIGNAL_UNPLACED: a jump this runtime followed (`longjmp`,
 * `siglongjmp`, `_longjmp` or `setcontext`) left the handler standing because
 * it landed on a stack the runtime was never handed (one a library's own
 * switch or the program's own assembly runs on, not `makecontext`'s), which
 * it cannot place against the handler's frames (panel 262's R1, *unless this
 * runtime cannot tell*: the sitting's `un_0`, the ffi-pragmatist's
 * `ljback_own`). STANDING's words named three causes those programs have none
 * of, and no jump the runtime followed.
 *
 * HERO_SIGNAL_AWAY: a jump this runtime followed was made off the handler's
 * frames, from where a switch it cannot see had taken the thread (a library's
 * own context switch, or one written in assembly), so it left the handler
 * standing (the ffi-pragmatist's (e) of panel 264): 2919's shapes over
 * Boost.Context, whose handler's point Boost's own assembly keeps while the
 * jump runs elsewhere and the program is called there.
 *
 * HERO_SIGNAL_SWITCHED: the handler switched to another context (`swapcontext`
 * or `setcontext` into a context `makecontext` made) and this runtime has not
 * seen it switch back or end (panel 255's R4, defect 2702). The function may
 * be called on that other context, inside the signal's own frames, or the
 * handler may have been abandoned by a switch the runtime cannot tell from
 * one that comes back: a handler swapped away from and never resumed, then
 * the function called from the context the program returned to, is correct C
 * and is refused, for the author's ruling R4. STANDING's words, *C left the
 * handler in a way this runtime does not follow*, were false of it: the
 * runtime followed the switch.
 *
 * HERO_SIGNAL_REENTERED: C jumped into frames the thread had already left, or
 * onto the alternate stack from outside it, where only a signal's delivery puts
 * frames (a handler left by a jump and jumped back into, panel 255's R3,
 * defect 2702): the runtime decoded the target and saw where it lands, so
 * UNFOLLOWED's words, *a buffer this runtime holds no record of*, were false of
 * it. The handler is held to be running again, and the function to be called
 * from inside it: spec § 13's sentence on a callback called after a jump says a
 * refusal says *the handler was not seen to end, or that C called it from
 * inside one* (panel 257's R1), and these words, which said neither, now keep
 * the second. `tests/harness/spec_refusals.hero` holds every arm of this
 * message but DELIVERED's to one of the two.
 *
 * HERO_SIGNAL_ONSTACK: C jumped (`longjmp`, `siglongjmp`, `_longjmp`) out of
 * the handler onto a stack a context switch had entered and none saw end, a
 * coroutine's that `makecontext` was given (panel 257's `as_0`, defect 2705):
 * the runtime followed the jump and judged it, and a jump onto another stack
 * proves no handler left where a save point was made inside the handler's
 * frames, since it cannot tell it from a jump onto frames the handler itself
 * switched to, through that save. With none made, nothing can switch back
 * into the handler's frames, and the jump leaves it (the mirror of defect
 * 2872's `ck`, lane sig-family-3): `as_0`, refused in these words until then,
 * runs. STANDING's words, *C left the handler in a way
 * this runtime does not follow (an inline `__builtin_longjmp`, a C++
 * exception, a jump inside a system library)*, named three causes the program
 * has none of.
 *
 * HERO_SIGNAL_HELD: the same jump onto a stack `makecontext` was given, where
 * this system's contexts fall to route A (defect 2745): the runtime cannot
 * read where a context switch lands, so it holds every such stack to be a
 * coroutine's for as long as it stands, and saw no switch into this one.
 * ONSTACK's words, *a stack a context switch had entered*, were false of a
 * stack no switch was seen to enter (`fixedbugs-2706`'s program whose stack
 * `makecontext` was given and never switched to, built with
 * `HERO_JMP_FORCE_UNCALIBRATED` 2 on this Mac, lane-d2745).
 *
 * HERO_SIGNAL_PARKED: C jumped out of a handler running on a coroutine's stack
 * (`makecontext`'s) to another stack, from inside the handler's frames, after
 * a save point (`setjmp`, `getcontext`, `swapcontext` and their kin) was made
 * inside those frames: the frames stay on the coroutine's stack and that save
 * can switch back into them, so whether the jump left the handler is not
 * known (defect 2872). The same of a handler on an alternate stack whose jump
 * lands anywhere but back in the call the signal interrupted (defect 2918:
 * until then any jump off the alternate stack left its handler, and the
 * function ran while the handler was still to run again, `mx_3` in Linux
 * arm64); the words name either stack since. With no such save the jump leaves the handler, its
 * frames kept as a span a landing back into reads as a re-entry (rule 6), and
 * the function runs: panel 262's critic's `ck`, a handler on a coroutine's
 * heap stack leaving by `siglongjmp` or `setcontext` to the runner's save,
 * was refused 3 runs of 3 in STANDING's words, *C left the handler in a way
 * this runtime does not follow (an inline `__builtin_longjmp`, a C++
 * exception, a jump inside a system library)*, three causes it had none of.
 *
 * HERO_SIGNAL_OFFSTACK: C jumped out of a handler off the stack it ran on
 * (a coroutine's, a stack of this runtime's, the thread's own, or an alternate
 * stack), from inside the handler's frames, with no save point seen inside
 * them, to a place this runtime can tell is not back in the call the signal
 * interrupted (panel 264's R1, defect 2919): a save point it cannot see, the
 * program's own assembly or a library's own context switch, may switch back
 * into those frames, so the handler is held to be running and the function is
 * refused before it runs. Until then such a jump left the handler, and a save
 * written in assembly brought it back after the function had run (lane sig4's
 * `as_0` to `as_3`). PARKED's words claim a save point the runtime saw, which
 * this program never made (`ck`, `q4`), so these name the one it cannot see.
 *
 * HERO_SIGNAL_UNFOLLOWED: C jumped, while the handler ran, to a buffer this
 * runtime holds no trusted record of (panel 251's R1: such a jump keeps every
 * entry), so whether the jump left the handler or landed inside it is not
 * known. R1's words were false of a correct program that copied its buffer
 * with `memcpy`, jumped out of the handler through the copy and later called
 * the function: 40 runs of 40 at `-O0` and at `-O2` on this Mac and 20 of 20
 * at `-O0` in Linux arm64, 2026-11-20 (defect 2522's row 1, step 70d). And
 * *a buffer this runtime never saw filled*, the words of that day, was false
 * of a buffer it saw filled and that was refilled since, or whose record a
 * full table overwrote: the record is of the buffer as it now stands. And
 * since defect 2867 a record is read wherever the system lets the runtime
 * copy its bytes, so a buffer it could not read is the fourth cause the words
 * name: until then a buffer on the heap was never read, and a correct program
 * leaving its handler by a `setcontext` to its runner's heap context was
 * refused in words naming three causes it had none of. */
static _Noreturn void hero_signal_refuse(const char *what, int how) {
    const char *const said[] = {
        "panic: ",
        what,
        how == HERO_SIGNAL_DELIVERED
            ? " ran as a signal handler: the system called it inside a signal, where neither this "
              "runtime's memory nor the C library's is safe to use. "
        : how == HERO_SIGNAL_STANDING
            ? " was called while a signal handler of C's that this runtime saw begin had not been seen "
              "to end: either C called it from inside that handler, or C left the handler, or switched "
              "away from it, in a way this runtime does not follow (a library's own context switch, an "
              "inline `__builtin_longjmp`, a C++ exception, a jump inside a system library). A handler "
              "not seen to end is held to be running, where neither this runtime's memory nor the C "
              "library's is safe to use. "
        : how == HERO_SIGNAL_UNPLACED
            ? " was called after C, inside a signal handler, jumped (`longjmp`, `siglongjmp`, `_longjmp` "
              "or `setcontext`) onto a stack this runtime was never handed (one a library's own context "
              "switch or the program's own assembly runs on, not `makecontext`'s), where it followed the "
              "jump and could not place where it landed against the handler's frames, so the handler "
              "was not seen to end: a handler not seen to end is held to be running, where neither this "
              "runtime's memory nor the C library's is safe to use. "
        : how == HERO_SIGNAL_AWAY
            ? " was called after C switched away from a signal handler's frames by a switch this "
              "runtime cannot see (a library's own context switch, or one written in assembly) and then "
              "jumped (`longjmp`, `siglongjmp`, `_longjmp` or `setcontext`) from where that switch had "
              "taken it, off those frames, so the jump did not leave them and the handler was not seen "
              "to end: a handler not seen to end is held to be running, where neither this runtime's "
              "memory nor the C library's is safe to use. "
        : how == HERO_SIGNAL_SWITCHED
            ? " was called while a signal handler of C's that this runtime saw begin had switched to "
              "another context (`swapcontext`, or `setcontext` into a context `makecontext` made) and "
              "had not been seen to switch back or to end: either C called it on that other context, or "
              "C abandoned the handler by a switch this runtime cannot tell from one that comes back. A "
              "handler not seen to end is held to be running, where neither this runtime's memory nor "
              "the C library's is safe to use. "
        : how == HERO_SIGNAL_REENTERED
            ? " was called after C jumped into stack frames the thread had already left (a handler left by a "
              "jump and jumped back into, or frames only a signal's delivery "
              "puts on the alternate stack): the handler is held to be running again, and the function to be "
              "called from inside it, where neither this runtime's memory nor the C library's is safe to use. "
        : how == HERO_SIGNAL_ONSTACK
            ? " was called after C, inside a signal handler, jumped (`longjmp`, `siglongjmp` or `_longjmp`) "
              "onto a stack a context switch had entered and this runtime has not seen end (a coroutine's, "
              "`makecontext`'s), where it cannot tell that jump from one onto frames the handler itself "
              "switched to, so whether the jump left the handler is not known: a handler not seen to end is "
              "held to be running, where neither this runtime's memory nor the C library's is safe to use. "
        : how == HERO_SIGNAL_HELD
            ? " was called after C, inside a signal handler, jumped (`longjmp`, `siglongjmp` or `_longjmp`) "
              "onto a stack `makecontext` was given, which this runtime holds may still be a coroutine's, "
              "since on this system it cannot read where a context switch lands or see a coroutine end, so "
              "whether the jump left the handler is not known: a handler not seen to end is held to be "
              "running, where neither this runtime's memory nor the C library's is safe to use. "
        : how == HERO_SIGNAL_PARKED
            ? " was called after C, inside a signal handler, jumped off the stack the handler ran on (a "
              "coroutine's, `makecontext`'s, or an alternate stack) to anywhere but back into the call the "
              "signal interrupted, leaving the handler's frames there with a save point made inside them "
              "(`setjmp`, `getcontext`, `swapcontext`) that can switch back into them, so the handler was not "
              "seen to end: a handler not seen to end is held to be running, where neither this runtime's "
              "memory nor the C library's is safe to use. "
        : how == HERO_SIGNAL_OFFSTACK
            ? " was called after C, inside a signal handler, jumped off the stack the handler ran on (a "
              "coroutine's, `makecontext`'s, a stack of this runtime's, the thread's own, or an alternate "
              "stack) to anywhere but back into the call the signal interrupted, leaving the handler's "
              "frames there, where a save point this runtime cannot see (one written in assembly, or a "
              "library's own context switch) may switch back into them, so the handler was not seen to "
              "end: a handler not seen to end is held to be running, where neither this runtime's memory "
              "nor the C library's is safe to use. "
        : how == HERO_SIGNAL_UNFOLLOWED
            ? " was called after C, inside a signal handler, jumped to a buffer this runtime holds no "
              "record of as it now stands (copied with `memcpy`, refilled where the runtime does not "
              "look, saved before more save points than it keeps, or in memory the system would not let "
              "it read), so whether the jump left the handler is not known: a handler not seen to end is "
              "held to be running, where neither this runtime's memory nor the C library's is safe to use. "
            : " was called from inside a signal handler: C called it while handling a signal, where "
              "neither this runtime's memory nor the C library's is safe to use. ",
        HERO_SIGNAL_REMEDY,
    };
    hero_signal_stop(said, sizeof said / sizeof said[0]);
}

/* The thunk's first line: returns where no signal's delivery is found, and
 * otherwise does not return. `ret` and `frame` are the thunk's own
 * `__builtin_return_address(0)` and `__builtin_frame_address(0)`. Each read
 * of the walk is a word between the thunk's frame and the top of its thread's
 * stack, above the stack pointer, so it reads memory the thread has used.
 * WHERE C WAS HANDED THE TRAMPOLINE ITSELF (`direct`; panel 263's item C,
 * lane cposix) no thunk's frame record stands on C's stack: `ret` is C's own
 * return address, `at` C's stack pointer where it called, and `link` C's own
 * frame pointer then, the first record the walk reads, which stands at or
 * above `at`; otherwise `at` is the thunk's frame record and `link` is read
 * from its first word, above it. Inlined into each of its two callers, so
 * the question costs a callback what it cost when it had one: called from
 * both, it took a frame of its own, 7 instructions a callback more by lldb's
 * count on this Mac at `-O2` (503 against the route's 499; 496 inlined). */
static inline __attribute__((always_inline)) void hero_callback_asked(const char *what, void *ret, uintptr_t at,
                                                                     uintptr_t link, bool direct);

/* The thunk's first line: the question, then the count (`parts/callback.c`):
 * the count is begun only for a call the question let through, which the
 * thunk's own last line then ends. Nothing is judged given back by the
 * thunk's address (panel 259's R1, `parts/frame.c`). */
void hero_callback_entered(const char *what, void *ret, void *frame) {
    hero_callback_asked(what, ret, (uintptr_t)frame, 0, false);
    hero_callback_in();
}

/* And where C was handed the trampoline: the stub's record names C's frame
 * pointer, its return address and its stack pointer (`HERO_CB_ENTERED`,
 * `heroes_runtime.h`). Where no switch is written C is never handed one and
 * no runner names this; it reads the record as a frame record then. */
void hero_callback_entered_c(const char *what, const void *record) {
    const uintptr_t *r = (const uintptr_t *)record;
#if defined(HERO_CB_RECORD_SP)
    hero_callback_asked(what, (void *)HERO_RECORD_WORD(r, 1), HERO_RECORD_WORD(r, HERO_CB_RECORD_SP),
                        HERO_RECORD_WORD(r, 0), true);
#else
    hero_callback_asked(what, (void *)HERO_RECORD_WORD(r, 1), (uintptr_t)record, 0, false);
#endif
    hero_callback_in();
}

static inline __attribute__((always_inline)) void hero_callback_asked(const char *what, void *ret, uintptr_t at,
                                                                     uintptr_t link, bool direct) {
    uintptr_t plain = atomic_load_explicit(&hero_signal_returns[0], memory_order_acquire);
    uintptr_t info = atomic_load_explicit(&hero_signal_returns[1], memory_order_relaxed);
    uintptr_t wrapped = atomic_load_explicit(&hero_signal_returns[2], memory_order_relaxed);
    uintptr_t wrapped_info = atomic_load_explicit(&hero_signal_returns[3], memory_order_relaxed);
    uintptr_t back = (uintptr_t)ret ^ HERO_SIGNAL_MASK;
    if (plain != 0 && (back == plain || back == info)) hero_signal_refuse(what, HERO_SIGNAL_DELIVERED);
    if (wrapped != 0 && (back == wrapped || back == wrapped_info)) hero_signal_refuse(what, HERO_SIGNAL_DELIVERED);
    HeroSignalStack *own = NULL;
    if (atomic_load_explicit(&hero_signal_keyed, memory_order_acquire) == 2) {
        own = pthread_getspecific(atomic_load_explicit(&hero_signal_key, memory_order_relaxed));
        if (own == NULL) hero_thread_refuse(what);
    }
#if defined(HERO_SIG_WRAPS)
    int inside = hero_sig_inside(own);
#elif defined(HERO_SIG_REBIND)
    int inside = hero_rebind_inside();
#else
    int inside = HERO_SIG_OUTSIDE;
#endif
    if (inside != HERO_SIG_OUTSIDE) {
        hero_signal_refuse(what, inside == HERO_SIG_UNSURE       ? HERO_SIGNAL_UNFOLLOWED
                                 : inside == HERO_SIG_SWITCHED   ? HERO_SIGNAL_SWITCHED
                                 : inside == HERO_SIG_REENTERED  ? HERO_SIGNAL_REENTERED
                                 : inside == HERO_SIG_ONSTACK    ? HERO_SIGNAL_ONSTACK
                                 : inside == HERO_SIG_HELD       ? HERO_SIGNAL_HELD
                                 : inside == HERO_SIG_PARKED     ? HERO_SIGNAL_PARKED
                                 : inside == HERO_SIG_OFFSTACK   ? HERO_SIGNAL_OFFSTACK
                                 : inside == HERO_SIG_UNPLACED   ? HERO_SIGNAL_UNPLACED
                                 : inside == HERO_SIG_AWAY       ? HERO_SIGNAL_AWAY
                                                                 : HERO_SIGNAL_STANDING);
    }
    if (plain == 0 || own == NULL) return;
    uintptr_t lo = own->lo;
    uintptr_t hi = own->hi;
    if (at < lo || at >= hi) {
        stack_t now;
        if (sigaltstack(NULL, &now) == 0 && (now.ss_flags & SS_ONSTACK) != 0) hero_signal_refuse(what, HERO_SIGNAL_CALLED);
        return;
    }
    /* A record is two words, so the highest one the walk may read starts at
     * `top`; each step climbs, so the walk ends inside the stack. And where
     * the thunk runs on a coroutine's stack `makecontext` handed out, carved
     * from the thread's own, the walk ends at that range's top (defect 2852):
     * the coroutine's first record is `makecontext`'s, none on glibc and the
     * range's very top on Darwin, so the walk climbed past it into words of
     * the thread's stack a call before had left, where one naming the
     * delivery refused a correct program in a handler's words it does not
     * have (`mj_carved` under `--sanitize` on this Mac). A frame of the
     * coroutine's lies inside its range; a delivery that called the function
     * there put its frame there too. */
    uintptr_t top = hi - 2 * sizeof(uintptr_t);
    uintptr_t coroutine = 0;
#if defined(HERO_SIG_WRAPS)
    bool on_coroutine = hero_sig_coroutine_top(at, &coroutine);
#else
    bool on_coroutine = hero_rebind_coroutine_top(at, &coroutine);
#endif
    if (on_coroutine && coroutine - 2 * sizeof(uintptr_t) < top) top = coroutine - 2 * sizeof(uintptr_t);
    /* And it looks for the kernel's own delivery alone (defect
     * d-lane-sig-family-3): a delivery a route makes, Linux's wrapper or
     * Darwin's trampoline, stands as an entry while its handler runs, and the
     * question above has already refused every call made while one stands, so
     * a word naming it here is a copy left in a frame that is gone. On Darwin
     * the route's trampoline is the only delivery learned, so no walk is
     * made. */
#if defined(HERO_SIG_REBIND)
    (void)link;
    (void)direct;
    return;
#endif
    /* The first record C's own may be the one at its stack pointer, so the
     * climb starts one byte below it; a thunk's names the next above it. */
    uintptr_t fp = direct ? at - 1 : at;
    uintptr_t next = direct ? link : hero_stack_word(at);
    for (int up = 0; up < HERO_SIGNAL_WALK; up += 1) {
        if (next <= fp || next > top || (next & (sizeof(uintptr_t) - 1)) != 0) return;
        uintptr_t above = hero_stack_word(next + sizeof(uintptr_t)) ^ HERO_SIGNAL_MASK;
        if (above == plain || above == info) hero_signal_refuse(what, HERO_SIGNAL_CALLED);
        fp = next;
        next = hero_stack_word(fp);
    }
}

/* The decimal digits of `n`, written into `out` (at least 21 bytes), its end
 * a zero: no allocation, since the allocator of the C library may be the
 * very code the handler interrupted. */
static const char *hero_c_digits(int64_t n, char *out) {
    char rev[21];
    int k = 0;
    uint64_t u = n < 0 ? (uint64_t)0 - (uint64_t)n : (uint64_t)n;
    do {
        rev[k++] = (char)('0' + (int)(u % 10));
        u /= 10;
    } while (u != 0 && k < 20);
    int at = 0;
    if (n < 0) out[at++] = '-';
    while (k > 0) out[at++] = rev[--k];
    out[at] = '\0';
    return out;
}

/* WHAT EACH STANDING ENTRY SAYS AT A RETURN (panel 264's R3): the clause of
 * `hero_signal_refuse`'s arm for the same state, said of the handler, since
 * here no function was called: the program's code is about to run on. Each
 * keeps *not seen to end*, spec § 13's claim. */
static _Noreturn void hero_c_returned_refuse(const HeroPlace *here, const char *name, int inside) {
    char line[24];
    char column[24];
    const char *const said[] = {
        "panic: C returned into the program from `",
        name,
        "` while a signal handler of C's on this thread ",
        inside == HERO_SIG_UNSURE
            ? "was passed over by a jump to a buffer this runtime holds no record of as it now stands, so "
              "whether the jump left the handler is not known"
        : inside == HERO_SIG_SWITCHED
            ? "had switched to another context (`swapcontext`, or `setcontext` into a context `makecontext` "
              "made) and had not been seen to switch back or to end"
        : inside == HERO_SIG_REENTERED
            ? "was running again, C having jumped into stack frames the thread had already left (a handler "
              "left by a jump and jumped back into)"
        : inside == HERO_SIG_ONSTACK
            ? "was left by a jump (`longjmp`, `siglongjmp` or `_longjmp`) onto a stack a context switch had "
              "entered and this runtime has not seen end (a coroutine's, `makecontext`'s), which it cannot "
              "tell from a jump onto frames the handler itself switched to"
        : inside == HERO_SIG_HELD
            ? "was left by a jump onto a stack `makecontext` was given, which this runtime holds may still be "
              "a coroutine's, since on this system it cannot read where a context switch lands"
        : inside == HERO_SIG_PARKED
            ? "was left by a jump off the stack it ran on (a coroutine's, `makecontext`'s, or an alternate "
              "stack) to anywhere but back into the call the signal interrupted, with a save point made "
              "inside its frames (`setjmp`, `getcontext`, `swapcontext`) that can switch back into them"
        : inside == HERO_SIG_OFFSTACK
            ? "was left by a jump off the stack it ran on (a coroutine's, `makecontext`'s, a stack of this "
              "runtime's, the thread's own, or an alternate stack) to anywhere but back into the call the "
              "signal interrupted, leaving its frames there, where a save point this runtime cannot see (one "
              "written in assembly, or a library's own context switch) may switch back into them"
        : inside == HERO_SIG_UNPLACED
            ? "was left by a jump (`longjmp`, `siglongjmp`, `_longjmp` or `setcontext`) onto a stack this "
              "runtime was never handed (one a library's own context switch or the program's own assembly runs "
              "on, not `makecontext`'s), which it followed and could not place against the handler's frames"
        : inside == HERO_SIG_AWAY
            ? "was switched away from by a switch this runtime cannot see (a library's own context switch, or "
              "one written in assembly), and C then jumped (`longjmp`, `siglongjmp`, `_longjmp` or "
              "`setcontext`) from where that switch had taken it, off the handler's frames, which does not "
              "leave them"
            : "began, and C left it, or switched away from it, in a way this runtime does not follow (a "
              "library's own context switch, an inline `__builtin_longjmp`, a C++ exception, a jump inside a "
              "system library)",
        ", so the handler was not seen to end, and the program's code would run while it may still run "
        "again, where neither this runtime's memory nor the C library's is safe to use. A function of C lets "
        "every handler of C's that runs inside it end before it returns to the program: by returning, or by "
        "a jump of the C library's (`longjmp`, `siglongjmp`, `_longjmp`) back into the call its signal "
        "interrupted.\n  at ",
        here->path,
        ":",
        hero_c_digits(here->line, line),
        ":",
        hero_c_digits(here->column, column),
        ", in ",
        here->name,
    };
    hero_signal_stop(said, sizeof said / sizeof said[0]);
}

#if defined(HERO_SIG_WRAPS)
static void hero_sig_ranges_seen(const HeroSignalStack *own, uintptr_t sp);
#elif defined(HERO_SIG_REBIND)
static void hero_rebind_ranges_seen(const HeroSignalStack *own, uintptr_t sp);
#endif

/* The question at a return from C (panel 264's R3), asked only once
 * `hero_c_watched` reads 1: any entry of this thread standing refuses, as at
 * a callback (`hero_callback_asked`), told in the words of the state of the
 * innermost. A thread nothing claimed has no entries, so nothing to ask; and
 * the record's depth and lost count are read first, here, so a return with
 * nothing standing, every return of a correct program, asks the thread key
 * once and walks nothing. */
void hero_c_returned(const HeroPlace *here, const char *name) {
    if (atomic_load_explicit(&hero_signal_keyed, memory_order_acquire) != 2) return;
    HeroSignalStack *own = pthread_getspecific(atomic_load_explicit(&hero_signal_key, memory_order_relaxed));
    if (own == NULL) return;
    /* THE PROGRAM'S OWN CODE RUNS HERE (defect 3259): a range carved from the
     * thread's own stack that lies wholly below this frame, which is the
     * thread's own, is gone (`hero_sig_ranges_seen`); where a range is carved
     * `hero_c_watched` reads 1, so every return from C asks. Until then only C's
     * stack pointer was read, at a hook or a callback, and a helper that
     * carved a block and returned into the program before C called back over
     * the block left its range alive wherever no unwind table agreed. */
#if defined(HERO_SIG_WRAPS)
    hero_sig_ranges_seen(own, (uintptr_t)__builtin_frame_address(0));
#elif defined(HERO_SIG_REBIND)
    hero_rebind_ranges_seen(own, (uintptr_t)__builtin_frame_address(0));
#endif
    if (own->depth == 0 && own->lost == 0) return;
#if defined(HERO_SIG_WRAPS)
    int inside = hero_sig_inside(own);
#elif defined(HERO_SIG_REBIND)
    int inside = hero_rebind_inside();
#else
    int inside = HERO_SIG_OUTSIDE;
#endif
    if (inside != HERO_SIG_OUTSIDE) hero_c_returned_refuse(here, name, inside);
}

#else

/* Windows: no probe and no walk (panel 247's R10). A console's Ctrl-C runs its
 * handler on a thread Windows makes, which `parts/thread.c`'s guard refuses,
 * and a fault's on the faulting thread, which D's guard stands under; whether
 * UCRT's `raise` leaves a delivery's address to learn is the box's question,
 * unrun. */
void hero_signal_learn(void) {}

void hero_callback_entered(const char *what, void *ret, void *frame) {
    (void)what;
    (void)ret;
    (void)frame;
    hero_callback_in();
}

void hero_callback_entered_c(const char *what, const void *record) {
    (void)what;
    (void)record;
    hero_callback_in();
}

/* No entry is pushed on Windows, so `hero_c_watched` stays 0 and the emitted
 * C never calls this; defined for the link. */
void hero_c_returned(const HeroPlace *here, const char *name) {
    (void)here;
    (void)name;
}

static void hero_signal_measure(void) {}

#endif
