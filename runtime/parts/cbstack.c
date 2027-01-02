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
 *    stack guard tells (`parts/stack.c`'s handler asks `hero_cb_bounds_of`).
 *    It is sized as the room left on the stack C called it on (R11, R17):
 *    from where C called it down to the lowest byte of C's known range, the
 *    thread's own, a Windows fibre's (the range the thread information block
 *    names) or one given to `makecontext`, never under 64 KiB, and 8 MiB
 *    where no range is known (`hero_cb_size_wanted`), as on a stack C
 *    switched to by hand that is no Windows fibre; spec § 13 says so (panel
 *    271's R4, task 3006). On Windows a callback runs on past that size into
 *    `HERO_CB_WIN_LOW`, the reserve below it for the system's growth and the
 *    guarantee, before EXCEPTION_STACK_OVERFLOW is raised: measured on the
 *    box 2026-12-12, 186,512 to 187,840 bytes more on the thread's own stack
 *    with none of it used and where no range is known, 243,344 to 244,304 on
 *    a fibre (what a fibre has beyond the thread, about 56,000 bytes, is its
 *    own guarantee: an inference, unrun); never less.
 *
 * 2. The switch is made before anything is decided on C's stack (P4). C is
 *    handed the callback's TRAMPOLINE, which branches to the stub
 *    `hero_cb_enter_s` with the callback's descriptor (where a switch is
 *    written; elsewhere its THUNK, a function of the callback's own C type
 *    that calls the runner: `HERO_CB_DIRECT`, `heroes_runtime.h`); the
 *    arguments travel in the registers C's convention gave them (P1), those C
 *    passed in memory copied below the runner, the stub moves to the thread's
 *    decision stack before its first store, decides there (`hero_cb_decide`)
 *    and runs the RUNNER, the program's side, on the runtime stack it chose;
 *    what C's stack holds of a callback while it runs is C's call's return
 *    address (none on AArch64, whose call leaves it in a register), refused
 *    past a reserve of 16 bytes above C's known range's lowest byte, told on
 *    the decision stack. One past the deepest a stack of C's holds,
 *    nothing below it but C's own frames (panel 263's item C; lane cposix on
 *    AArch64 and System V, lane bpp-win on Windows x64).
 *
 * 3. Every call the program makes into a bound C function while it runs on
 *    such a stack goes through its door (`emit/callback_door.hero`), a call by
 *    name or through a function value alike, and runs on the stack C entered
 *    the callback on, just below where C called it (below the thunk's frame
 *    where C called the thunk), where the callback's own frame would have
 *    stood had C run it there, so C that measures or
 *    copies its own stack sees its own stack (the ffi-pragmatist's `csh.hero`,
 *    libco's shared stacks, libtask's `needstack`); a door whose C side would
 *    cross the entry's known range is refused before its switch.
 *
 * 4. A callback C calls from inside such a C call continues on the runtime
 *    stack its caller stands on, below the caller's frames, as OCaml 5's
 *    fibre does (the historian, § 6.7), where that stack has the room C's had;
 *    NESTED is told by the frame's identity and never by an order of
 *    addresses: the frame records above where C called it, climbed inside the
 *    C stack's known range, reach the record a door's switch wrote
 *    (`HeroCbDoor.rec_at`), and that door holds no other callback still
 *    standing. Two coroutines' callbacks interleaving (`csh.hero`) are not
 *    nested, and each takes a runtime stack of its own.
 *
 * WHAT THE RUNTIME'S OWN DOORS DO NOT DO. A body `hero_thread_spawn` runs is
 * entered in place on the stack the runtime made for its thread (`parts/spawn.c`
 * says where to `hero_cb_in_place_at` first), so the compiler keeps its 256 MiB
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
 * (`hero_cb_moved`). Until step 221p AArch64 outside Windows alone switched;
 * since then x86-64 does too, System V (Linux, Darwin) and Windows, each with
 * its own stub and door switch below (the amendment's items 14 and 15), every
 * other target running the thunk's runner where C called it, as before this
 * route. Where the bytes C passes the callback in memory cannot be counted
 * from the callback's C type (on System V a record of 16 bytes or less, whose
 * class every member decides), C is handed the trampoline too, and the
 * stub's copy is bounded by C's stack instead of the count: the top of its
 * known range, or what the system says can be read (`hero_cb_bound_copy`;
 * panel 263's R26, lane thunkfree on AArch64, lane sysv on System V), since
 * a copy bounded past those bytes alone would read above C's stack pointer
 * what may be no stack (`HERO_CB_DIRECT`; panel 263's R15, lane widedirect,
 * which counts every other C type exactly, as the convention allocates its
 * arguments). Until lane sysv C was handed the THUNK there on System V,
 * which kept its frame on C's stack while the callback ran.
 *
 * WINDOWS, BESIDE THE FOUR RULES. Its stacks are the system's shape and the
 * thread information block names the stack the frames stand on at every
 * switch, before any call there (`HERO_CB_WIN_LOW`); C is handed the
 * trampoline itself, so C's stack holds of a callback while it runs its
 * call's return address alone, and a door's C side is entered 32 bytes below
 * where that address stands, its frame the one C's own call into the callback
 * would have made: a level of C and the program's code alternating takes of
 * C's stack what the base's took (lane bpp-win, d-lane-bpp-x64-1) and those 32
 * bytes, the home space the convention owes the callee (defect 3426). Its unwind data describes the stub as
 * returning into C from wherever it stands, and a door's return as returning
 * into C where C called the callback, by a machine frame in the home space
 * C's call gave the callback, above the 32 bytes the door's C call is given
 * for its own (`HERO_CB_WIN_HOME`), that call running with every register
 * C keeps as C held it there (`HERO_CB_WIN_KEPT`), so the system's unwinder
 * walks C's frames under a door straight to C's frames above the callback,
 * every frame on C's stack, and a C `longjmp` over a callback, which unwinds
 * by `RtlUnwindEx`,
 * crosses it, the door's handler giving back what the callback held of this
 * runtime's (`hero_cb_door_unwound`); and the nesting question asks the
 * system's unwinder for the frames above the callback, C keeping no frame
 * records there (`hero_cb_reached_win`). */

/* The entry the thread's Heroes code runs under, on a runtime stack; NULL
 * where Heroes code runs on the stack C gave it (the thread's own, before
 * any switch) or where C runs. The door per extern reads it
 * (`heroes_runtime.h`). */
HERO_THREAD_EXPORTED(void *, hero_cb_current);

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

#if defined(__APPLE__)
/* ON DARWIN A HOLD OF THIS FILE DEFERS A SIGNAL, NEVER MASKS IT (defect
 * d-lane-ci13-triage-2; lane sighold, step 247a). Darwin's kernel hands a
 * signal sent to the process to a thread when it is sent: the first thread
 * whose mask lets it through, else the process's first thread, where it waits
 * for that thread alone (this lane's `route.c`, this Mac: a worker holding
 * every signal while `main` held SIGUSR1, a `kill` to the process, 20 rounds
 * of 20 pending on `main` and handled there once `main` let it through, none
 * on the worker; a hold of SIGUSR1 alone the same). Linux keeps such a signal
 * for the process, taken by the first thread that lets it through. So a
 * thread this runtime holds for a few instructions (a callback's switch of
 * stacks under the sanitizer, a stack mapped or given back) took a signal the
 * program left to it alone away from it for good: case 2496 under
 * `--sanitize` read 179 to 199 of its 200 rounds, 10 runs of 10, each
 * missing round a signal pending on `main` right after its sending (the
 * lane's probe, `sigpending` read there, 6 runs of 6), and 200 of 200 with
 * the switch's hold compiled out.
 * So on Darwin a hold counts a window open on its thread (`depth`) and holds
 * by the mask only the signals whose handler the runtime's trampoline does
 * not enter (`hero_cb_held_by_mask`), the mask they joined read into the
 * hold's slot. Every handler a program's C installs through the C library is
 * entered through that trampoline (`parts/rebind.c`), which asks first
 * whether a window is open on its thread, and if one is
 * (`hero_cb_held_defer`) keeps the delivery's information, holds the signal
 * in the mask the kernel gives back at the handler's return, sends it again
 * to its own thread and returns, the program's handler not called. The hold's
 * give-back sets the mask from its slot, the window closed, and the signal is
 * taken there, on the thread the kernel chose, where the stack pointer and
 * the sanitizer name one stack; its handler is handed the information kept
 * (`hero_cb_held_take`), the second sending's own naming no sender (the
 * lane's `defer.c`, this Mac: 50 rounds of 50 taken on the worker, the kept
 * `si_pid` the sender's, the second sending's 0). A fault's five signals are
 * never deferred, as they are never held. A thread with no record keyed (one
 * this runtime never claimed) holds every signal by the mask as before. What
 * it does not reach, said: a signal still held by the mask, its handler
 * installed past the trampoline (`parts/rebind.c`'s list: a raw `__sigaction`
 * naming a trampoline of its own, an interposer's own installs) or its action
 * the default, goes on Darwin to another thread as before when every other
 * thread holds it; a raw install over an action the trampoline entered is
 * not seen, so its handler runs inside a window as it would outside one; and
 * a signal deferred and then ignored by the program before the window closes
 * leaves its information kept for the next delivery of that signal on the
 * thread. */
#include <sys/syscall.h>
#define HERO_CB_DEFERS 1
typedef struct {
    int64_t depth;         /* the windows open on this thread, counted by the stubs at offset 0 */
    uint32_t deferred;     /* bit n - 1: signal n deferred, its information kept below */
    siginfo_t info[NSIG];  /* each deferred signal's information as the kernel gave it */
} HeroCbHeld;
_Static_assert(__builtin_offsetof(HeroCbHeld, depth) == 0, "the stubs count the windows at the record's start");
/* The key whose slot names the thread's record, read by the stubs with no call
 * (`HERO_CB_HOLD`), as the decision stack's key is; made with that key, once. */
static __attribute__((used)) _Atomic pthread_key_t hero_cb_hkey = 0;
static HERO_THREAD_LOCAL(HeroCbHeld, hero_cb_held);
/* The signals a hold on Darwin still holds by the mask: every signal but a
 * fault's whose action the runtime's install has not given its trampoline
 * (`hero_cb_held_seen`), since a handler the trampoline never enters cannot
 * be deferred, and one installed by a raw system call and jumping out of a
 * window left the sanitizer's switch begun (this lane's first form, deferral
 * alone: `run/fixedbugs-a-raw-installed-watchdog-jumping-out-of-callbacks-
 * that-call-c-runs-on-either-stack` at `--sanitize` ended in *starting fiber
 * switch while in fiber switch*, exit 137). Signal n is bit n - 1, the kernel
 * reading the low 32 bits; SIGKILL and SIGSTOP no mask holds. */
#define HERO_CB_HELD_BIT(n) ((uint64_t)1 << ((n) - 1))
static __attribute__((used)) _Atomic uint64_t hero_cb_held_by_mask =
    ~(HERO_CB_HELD_BIT(SIGSEGV) | HERO_CB_HELD_BIT(SIGBUS) | HERO_CB_HELD_BIT(SIGILL) | HERO_CB_HELD_BIT(SIGFPE) |
      HERO_CB_HELD_BIT(SIGTRAP));

/* `parts/rebind_install.c`'s install, once it has asked the kernel for the
 * action of `sig`: deferred where the kernel took the trampoline's install,
 * held by the mask again where the action is the default, ignored or
 * anything else; a fault's signal never held. */
static void hero_cb_held_seen(int sig, bool trampolined) {
    if (sig <= 0 || sig >= NSIG || sig > 64) return;
    if (sig == SIGSEGV || sig == SIGBUS || sig == SIGILL || sig == SIGFPE || sig == SIGTRAP) return;
    if (trampolined) {
        atomic_fetch_and_explicit(&hero_cb_held_by_mask, ~HERO_CB_HELD_BIT(sig), memory_order_release);
    } else {
        atomic_fetch_or_explicit(&hero_cb_held_by_mask, HERO_CB_HELD_BIT(sig), memory_order_release);
    }
}

/* The thread's record, NULL where none is keyed: a thread-local read never,
 * since this is asked inside a signal (`parts/rebind_entries.c`'s
 * `hero_rebind_own`, the same rule). */
__attribute__((no_sanitize("address"))) static HeroCbHeld *hero_cb_held_here(void) {
    pthread_key_t key = atomic_load_explicit(&hero_cb_hkey, memory_order_relaxed);
    return key == 0 ? NULL : (HeroCbHeld *)pthread_getspecific(key);
}

/* The system's own calls, with no frame of their own and nothing the
 * sanitizer intercepts, since a window is where it may not be entered: the
 * calling thread's mask changed by `how`, and a signal sent to the calling
 * thread alone. AArch64's alone: Darwin is arm64 alone, and
 * `heroes_runtime.h` refuses Darwin x86-64 by name (feature 3172). */
__attribute__((always_inline)) static inline void hero_cb_held_mask(int how, const uint32_t *set, uint32_t *old) {
    register uintptr_t x0 __asm__("x0") = (uintptr_t)how;
    register const uint32_t *x1 __asm__("x1") = set;
    register uint32_t *x2 __asm__("x2") = old;
    register uintptr_t x16 __asm__("x16") = SYS___pthread_sigmask;
    __asm__ volatile("svc #0x80" : "+r"(x0), "+r"(x1) : "r"(x2), "r"(x16) : "memory", "cc");
}
__attribute__((always_inline)) static inline void hero_cb_held_send(int sig) {
    uintptr_t port = (uintptr_t)pthread_mach_thread_np(pthread_self());
    register uintptr_t x0 __asm__("x0") = port;
    register uintptr_t x1 __asm__("x1") = (uintptr_t)sig;
    register uintptr_t x16 __asm__("x16") = SYS___pthread_kill;
    __asm__ volatile("svc #0x80" : "+r"(x0), "+r"(x1) : "r"(x16) : "memory", "cc");
}

/* A fault's own signal, which no hold of this runtime holds or defers. */
__attribute__((no_sanitize("address"))) static bool hero_cb_held_fault(int sig) {
    return sig == SIGSEGV || sig == SIGBUS || sig == SIGILL || sig == SIGFPE || sig == SIGTRAP;
}

/* A window opened by C (`hero_cb_hold_all`, and the door's half under the
 * sanitizer): the signals `hero_cb_held_by_mask` names held, the mask they
 * joined read into `was`, then the window counted; false where the thread has
 * no record, the caller holding every signal by the mask. */
static bool hero_cb_held_open(uint32_t *was) {
    HeroCbHeld *h = hero_cb_held_here();
    if (h == NULL) return false;
    uint64_t held = atomic_load_explicit(&hero_cb_held_by_mask, memory_order_acquire);
    hero_cb_held_mask(SIG_BLOCK, (const uint32_t *)&held, was);
    h->depth += 1;
    atomic_signal_fence(memory_order_seq_cst);
    return true;
}

/* And closed, before its mask is given back: a signal deferred inside it is
 * taken at that give-back, or at the next close where an outer window stands. */
static void hero_cb_held_close(void) {
    HeroCbHeld *h = hero_cb_held_here();
    atomic_signal_fence(memory_order_seq_cst);
    if (h != NULL && h->depth > 0) h->depth -= 1;
    atomic_signal_fence(memory_order_seq_cst);
}

/* THE TRAMPOLINE'S FIRST QUESTION (`parts/rebind_entries.c`): a delivery
 * inside a window, deferred as this block's comment says; true where it was,
 * the trampoline then returning to the code the signal interrupted. A signal
 * already deferred in this window keeps the first information, as a pending
 * signal keeps its first sending. A one-shot action (`SA_RESETHAND`) the
 * delivery set back to the default is put back as it stood, the trampoline
 * the runtime's, so the second sending finds the program's handler (this
 * Mac, the lane's `reset.c`: such an action reads `SIG_DFL` inside its
 * handler, its mask and `SA_ONSTACK` and `SA_RESTART` kept). The install
 * that puts the trampoline in keeps the flag from the program's own install,
 * the kernel not reporting it (`parts/rebind_install.c`, defect
 * d-lane-sighold-1, before which no one-shot reached here as one).
 * The signal is held on this thread before it is sent again, so an action of
 * `SA_NODEFER` takes nothing inside this handler. Not instrumented: a window
 * is where the sanitizer may not be entered. */
__attribute__((no_sanitize("address"))) static bool hero_cb_held_defer(hero_rebind_catcher catcher, int style, int sig,
                                                                       const siginfo_t *info, void *context) {
    (void)style;
    HeroCbHeld *h = hero_cb_held_here();
    if (h == NULL || h->depth <= 0 || context == NULL || sig <= 0 || sig >= NSIG || hero_cb_held_fault(sig)) {
        return false;
    }
    uint32_t bit = (uint32_t)1 << (sig - 1);
    if ((h->deferred & bit) == 0) {
        volatile unsigned char *to = (volatile unsigned char *)&h->info[sig];
        const volatile unsigned char *from = (const volatile unsigned char *)info;
        for (size_t i = 0; i < sizeof(siginfo_t); i += 1) to[i] = info != NULL ? from[i] : 0;
        atomic_signal_fence(memory_order_seq_cst);
        h->deferred |= bit;
    }
    struct sigaction now;
    if (catcher != NULL && __sigaction(sig, NULL, &now) == 0 && now.sa_handler == SIG_DFL) {
        struct __sigaction again;
        volatile unsigned char *z = (volatile unsigned char *)&again;
        for (size_t i = 0; i < sizeof again; i += 1) z[i] = 0;
        again.__sigaction_u.__sa_sigaction = catcher;
        again.sa_tramp = (void (*)(void *, int, int, siginfo_t *, void *))(void *)hero_rebind_tramp;
        again.sa_mask = now.sa_mask;
        again.sa_flags = now.sa_flags | SA_RESETHAND | SA_SIGINFO | HERO_REBIND_TOKEN_CHECKED;
        (void)__sigaction(sig, &again, NULL);
    }
    uint32_t one = bit;
    hero_cb_held_mask(SIG_BLOCK, &one, NULL);
    ((ucontext_t *)context)->uc_sigmask |= bit;
    hero_cb_held_send(sig);
    return true;
}

/* THE TRAMPOLINE'S SECOND QUESTION: the information kept for `sig`, written
 * into `into` and dropped, where a deferral kept one; this delivery is its
 * second sending, or one merged with it as a pending signal merges. */
__attribute__((no_sanitize("address"))) static bool hero_cb_held_take(int sig, siginfo_t *into) {
    HeroCbHeld *h = hero_cb_held_here();
    if (h == NULL || sig <= 0 || sig >= NSIG) return false;
    uint32_t bit = (uint32_t)1 << (sig - 1);
    if ((h->deferred & bit) == 0) return false;
    volatile unsigned char *to = (volatile unsigned char *)into;
    const volatile unsigned char *from = (const volatile unsigned char *)&h->info[sig];
    for (size_t i = 0; i < sizeof(siginfo_t); i += 1) to[i] = from[i];
    atomic_signal_fence(memory_order_seq_cst);
    h->deferred &= ~bit;
    return true;
}
#endif

#if defined(HERO_CB_SWITCHED)

/* A number's name written into assembly as the number. */
#define HERO_CB_STR_(x) #x
#define HERO_CB_STR(x) HERO_CB_STR_(x)

/* UNDER MemorySanitizer (task 3171), which no build of `heroes` asks and the
 * CI's instrument leg does (`tests/harness/msan.hero`): the sanitizer keeps a
 * value's shadow beside it in memory, and a parameter's and a result's in
 * slots of the thread that an instrumented caller and callee fill. This
 * file's stub (`hero_cb_enter_s`) is assembly and fills none, so the two
 * functions of C it calls around the runner, `hero_cb_decide` and
 * `hero_cb_left`, are entered through a door built uninstrumented
 * (`hero_cb_msan_keep`, `hero_cb_msan_give_back`): the slots as the stub
 * found them are kept, the C is handed clean ones for its one argument, and
 * the kept ones are put back before the stub goes on, so the runner reads
 * the shadows C's call of the callback gave its arguments, and C the one the
 * runner gave its result, never what the decision's own calls left there.
 * What it keeps true no run has yet shown false without it: the 104 cases of
 * `run/` that call back, at `-O0` and `-O2`, printed the same bytes with the
 * doors and without, and the sanitizer reported nothing either way (Linux
 * arm64, Debian clang 22.1.8, 2026-12-11). The sizes are the sanitizer's,
 * 800 bytes of each kind of slot, eight a parameter's or a result's and four
 * an origin's. And what a raw system call writes, unseen by the sanitizer,
 * is said written (`hero_cb_on_alt`). */
#if defined(__has_feature)
#if __has_feature(memory_sanitizer)
#define HERO_CB_MSAN 1
#define HERO_CB_MSAN_SLOTS 100
extern __thread unsigned long long __msan_param_tls[];
extern __thread unsigned int __msan_param_origin_tls[];
extern __thread unsigned long long __msan_retval_tls[];
extern __thread unsigned int __msan_retval_origin_tls;
void __msan_unpoison(const volatile void *a, size_t size);
void __msan_unpoison_param(size_t n);
/* The slots the stub found, kept in a door's own frame. */
typedef struct {
    unsigned long long param[HERO_CB_MSAN_SLOTS];
    unsigned int param_origin[2 * HERO_CB_MSAN_SLOTS];
    unsigned long long retval[HERO_CB_MSAN_SLOTS];
    unsigned int retval_origin;
} HeroCbMsanSlots;
__attribute__((always_inline, disable_sanitizer_instrumentation)) static inline void
hero_cb_msan_keep(HeroCbMsanSlots *k) {
    for (int i = 0; i < HERO_CB_MSAN_SLOTS; i += 1) {
        k->param[i] = __msan_param_tls[i];
        k->retval[i] = __msan_retval_tls[i];
        k->param_origin[2 * i] = __msan_param_origin_tls[2 * i];
        k->param_origin[2 * i + 1] = __msan_param_origin_tls[2 * i + 1];
    }
    k->retval_origin = __msan_retval_origin_tls;
}
__attribute__((always_inline, disable_sanitizer_instrumentation)) static inline void
hero_cb_msan_give_back(const HeroCbMsanSlots *k) {
    for (int i = 0; i < HERO_CB_MSAN_SLOTS; i += 1) {
        __msan_param_tls[i] = k->param[i];
        __msan_retval_tls[i] = k->retval[i];
        __msan_param_origin_tls[2 * i] = k->param_origin[2 * i];
        __msan_param_origin_tls[2 * i + 1] = k->param_origin[2 * i + 1];
    }
    __msan_retval_origin_tls = k->retval_origin;
}
#endif
#endif

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define HERO_CB_ASAN 1
void __sanitizer_start_switch_fiber(void **fake_stack_save, const void *bottom, size_t size);
void __sanitizer_finish_switch_fiber(void *fake_stack_save, const void **bottom_old, size_t *size_old);
void __asan_unpoison_memory_region(void const volatile *addr, size_t size);
#if !defined(_WIN32)
/* The sanitizer's own clearing of a range, which maps a large one's shadow
 * anew rather than writing it (`hero_cb_unpoison`, defect 3034). */
void __asan_unpoison_stack_memory(uintptr_t addr, uintptr_t size);
#endif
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
    /* A fake stack the sanitizer was making when it was kept (its mark, 1) is
     * never installed: its making will not finish where it is installed, and
     * the next frame took its locals from it, or the thread's end destroyed
     * it as one (defect d-lane-route-sig2-3). */
    __sanitizer_finish_switch_fiber((uintptr_t)take == 1 ? NULL : take, left_at, left_size);
}
void *__asan_get_current_fake_stack(void);
#if !defined(_WIN32)
/* `parts/sigfiber.c`'s, included earlier: what a jump out of callbacks owes
 * the sanitizer's fake stacks (defect d-lane-route-sig2-3). */
static void hero_fiber_owe(void *dead, void *land, uintptr_t lo, uintptr_t hi);
static void hero_fiber_settle_own(void);
static void hero_fiber_drop_own(void *fake);
static bool hero_fiber_told_within(uintptr_t lo, uintptr_t hi);
#endif
#if !defined(_WIN32)
#include <signal.h>
#include <sys/syscall.h>
/* EVERY SIGNAL HELD FROM THE TELLING TO THE STACK IT TELLS (defect d-lane-sig4-2; lane sigdoor, step 228a). A
 * switch is told before it is made or after, never at the instruction that moves the stack pointer, so for a
 * few instructions the sanitizer and the stack pointer name two stacks; and its two calls are two, so between
 * them a switch stands begun. A signal taken there whose handler jumps out of what it interrupted left the
 * switch begun for good, and the next door's start ended the process (*starting fiber switch while in fiber
 * switch*, defect 2873's case 66 of 400 runs at `--sanitize -O0` in Linux arm64); a handler run in the gap
 * reads the stack it stands on against the other one (*ASan is ignoring requested __asan_handle_no_return*).
 * Held only between the two calls (lane sig4's trial), a signal came at their end, in the gap. So each
 * switch holds every signal from before its telling, or before its stack pointer moves where the telling
 * follows, until the stack pointer stands on the stack told and the telling is done, a callback's entry
 * through its decision to the stack its runner runs on (held only to the decision stack, its handlers ran
 * there, on a stack none of the handlers' rules knows, and a `sigaction` watchdog was refused as a handler
 * not seen to end in 39 and 41 of 200 runs on this Mac where it had been in 12 and 2): on C's stack by the
 * system's own call in the stub's words, which takes no frame there, and the mask it replaced kept in the
 * stub's frame on the decision stack, its record on the runtime stack, or the door's record (never a frame
 * the sanitizer's switch may free). A signal sent meanwhile is held and taken at that point, where the two
 * agree; a fault's own signal is never held (`hero_cb_every_learned`), and what it reaches is the stack guard's
 * or a runtime defect's, told as before. Without the sanitizer nothing is told and nothing is held: none of
 * this is built. */
/* The mask every signal the C library lets a program hold is held by, but a fault's five: asked of the C library
 * before `main` (`hero_cb_every_learned`); until then every bit but those five, signal n being bit n - 1 in both
 * systems' sets (glibc's `__sigmask`, Darwin's `__sigbits`), the system dropping those no mask holds. */
#define HERO_CB_SIG_BIT(n) ((uint64_t)1 << ((n) - 1))
__attribute__((used)) static uint64_t hero_cb_every_signal =
    ~(HERO_CB_SIG_BIT(SIGSEGV) | HERO_CB_SIG_BIT(SIGBUS) | HERO_CB_SIG_BIT(SIGILL) | HERO_CB_SIG_BIT(SIGFPE) |
      HERO_CB_SIG_BIT(SIGTRAP));
/* The system's own call, the C library's `pthread_sigmask` with no frame of its own: the thread's mask set to
 * `*set` where `set` is not NULL, the mask it replaced written at `old` where that is not NULL. The stubs'
 * words below make the same call (`HERO_CB_HOLD`, `HERO_CB_LET`). */
__attribute__((always_inline)) static inline void hero_cb_sigs(const uint64_t *set, uint64_t *old) {
#if defined(__aarch64__) && defined(__APPLE__)
    register uintptr_t x0 __asm__("x0") = SIG_SETMASK;
    register const uint64_t *x1 __asm__("x1") = set;
    register uint64_t *x2 __asm__("x2") = old;
    register uintptr_t x16 __asm__("x16") = SYS___pthread_sigmask;
    __asm__ volatile("svc #0x80" : "+r"(x0), "+r"(x1) : "r"(x2), "r"(x16) : "memory", "cc");
#elif defined(__aarch64__)
    register uintptr_t x0 __asm__("x0") = SIG_SETMASK;
    register const uint64_t *x1 __asm__("x1") = set;
    register uint64_t *x2 __asm__("x2") = old;
    register uintptr_t x3 __asm__("x3") = 8;
    register uintptr_t x8 __asm__("x8") = SYS_rt_sigprocmask;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x3), "r"(x8) : "memory");
#elif defined(__x86_64__)
    uintptr_t ax = SYS_rt_sigprocmask;
    register uintptr_t r10 __asm__("r10") = 8;
    __asm__ volatile("syscall" : "+a"(ax) : "D"((uintptr_t)SIG_SETMASK), "S"(set), "d"(old), "r"(r10)
                     : "rcx", "r11", "memory", "cc");
#else
#error "the door's switch is told on AArch64 and x86-64 alone"
#endif
}
/* The C library's own answer, read back from the system: what `pthread_sigmask` holds when a program holds
 * every signal `sigfillset` names but the five a fault raises where it happens, so a signal the C library keeps
 * for itself (glibc's SIGCANCEL and SIGSETXID) is held by no door either. A fault is never held: a fault's
 * signal held is raised all the same, its handler put back to the default (Linux's `force_sig_info_to_task`,
 * as read, unrun here), so a copy of the thunk's arguments run into a runtime stack's guard would end the
 * program unsaid where the stack guard tells it, and a debugger's step would undo the program's own SIGTRAP
 * handler. */
__attribute__((constructor)) static void hero_cb_every_learned(void) {
    sigset_t every, was;
    sigfillset(&every);
    sigdelset(&every, SIGSEGV);
    sigdelset(&every, SIGBUS);
    sigdelset(&every, SIGILL);
    sigdelset(&every, SIGFPE);
    sigdelset(&every, SIGTRAP);
    if (pthread_sigmask(SIG_SETMASK, &every, &was) != 0) return;
    uint64_t held = 0;
    hero_cb_sigs(NULL, &held);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    if (held != 0) hero_cb_every_signal = held;
}
/* The stubs' hold and give-back (`HERO_CB_HOLD`, `HERO_CB_LET`) made from C, the mask kept at `slot`: on
 * Darwin a window of deferral where the thread has a record (the block above `HeroCbHeld`), else the mask. */
static void hero_cb_hold_slot(uint64_t *slot) {
#if defined(HERO_CB_DEFERS)
    if (hero_cb_held_open((uint32_t *)slot)) return;
#endif
    hero_cb_sigs(&hero_cb_every_signal, slot);
}
static void hero_cb_let_slot(const uint64_t *slot) {
#if defined(HERO_CB_DEFERS)
    hero_cb_held_close();
#endif
    hero_cb_sigs(slot, NULL);
}
#if defined(__aarch64__)
#if defined(__APPLE__)
#define HERO_CB_SIGS_CALL "mov x16, #" HERO_CB_STR(SYS___pthread_sigmask) "\nsvc #0x80\n"
#define HERO_CB_EVERY "adrp x1, _hero_cb_every_signal@PAGE\nadd x1, x1, _hero_cb_every_signal@PAGEOFF\n"
#else
#define HERO_CB_SIGS_CALL "mov x3, #8\nmov x8, #" HERO_CB_STR(SYS_rt_sigprocmask) "\nsvc #0\n"
#define HERO_CB_EVERY "adrp x1, hero_cb_every_signal\nadd x1, x1, :lo12:hero_cb_every_signal\n"
#endif
/* Every signal held, the mask it replaced written at the address in register `at` (not x0 or x1); and that
 * mask given back. Each takes x0 to x3 and x8 (Linux) or x16 (Darwin), and writes nothing on the stack. */
#if defined(__APPLE__)
/* Darwin's (the block above `HeroCbHeld`): the thread's record from its key's slot into x3, or a branch to
 * `none` where no key is made or the thread has none; then the hold holds the signals `hero_cb_held_by_mask`
 * names, the mask they joined written into the slot, and counts the window, and the give-back uncounts it
 * before the mask is set from the slot. A thread with no record holds every signal by the mask. The
 * system's call writes x0 and x1 alone, so x2 and x3 outlive it. */
#define HERO_CB_RECORD_OF(none)                                                                         \
    "adrp x3, _hero_cb_hkey@PAGE\n"                                                                     \
    "ldr x3, [x3, _hero_cb_hkey@PAGEOFF]\n"                                                             \
    "cbz x3, " none "\n"                                                                                \
    "mrs x16, TPIDRRO_EL0\n"                                                                            \
    "and x16, x16, #-8\n"                                                                               \
    "ldr x3, [x16, x3, lsl #3]\n"                                                                       \
    "cbz x3, " none "\n"
#define HERO_CB_HOLD(at)                                                                                \
    "mov x2, " at "\n" HERO_CB_RECORD_OF("61f") "mov x0, #" HERO_CB_STR(SIG_BLOCK) "\n"                   \
    "adrp x1, _hero_cb_held_by_mask@PAGE\nadd x1, x1, _hero_cb_held_by_mask@PAGEOFF\n" HERO_CB_SIGS_CALL     \
    "ldr x16, [x3]\nadd x16, x16, #1\nstr x16, [x3]\nb 62f\n"                                             \
    "61:\nmov x0, #" HERO_CB_STR(SIG_SETMASK) "\n" HERO_CB_EVERY HERO_CB_SIGS_CALL "62:\n"
#define HERO_CB_LET(at)                                                                                 \
    "mov x1, " at "\n" HERO_CB_RECORD_OF("63f") "ldr x16, [x3]\ncbz x16, 63f\nsub x16, x16, #1\n"          \
    "str x16, [x3]\n63:\nmov x0, #" HERO_CB_STR(SIG_SETMASK) "\nmov x2, #0\n" HERO_CB_SIGS_CALL
#else
#define HERO_CB_HOLD(at) "mov x0, #" HERO_CB_STR(SIG_SETMASK) "\n" HERO_CB_EVERY "mov x2, " at "\n" HERO_CB_SIGS_CALL
#define HERO_CB_LET(at) "mov x0, #" HERO_CB_STR(SIG_SETMASK) "\nmov x1, " at "\nmov x2, #0\n" HERO_CB_SIGS_CALL
#endif
#else
/* x86-64 is Linux's here: Darwin is arm64 alone (feature 3172). */
#define HERO_CB_SIGS_CALL "movl $8, %r10d\nmovl $" HERO_CB_STR(SYS_rt_sigprocmask) ", %eax\nsyscall\n"
#define HERO_CB_EVERY "leaq hero_cb_every_signal(%rip), %rsi\n"
/* The same, `at` a memory operand: each takes rax, rcx, rdx, rsi, rdi, r10 and r11. */
#define HERO_CB_HOLD(at) "movl $" HERO_CB_STR(SIG_SETMASK) ", %edi\n" HERO_CB_EVERY "leaq " at ", %rdx\n" HERO_CB_SIGS_CALL
#define HERO_CB_LET(at) "movl $" HERO_CB_STR(SIG_SETMASK) ", %edi\nleaq " at ", %rsi\nxorl %edx, %edx\n" HERO_CB_SIGS_CALL
#endif
#define HERO_CB_HELD(words) words
/* Where a door's record keeps that mask (`HeroCbDoor.mask`), which its switch reads by this offset. */
#define HERO_CB_DOOR_MASK 64
#endif
#endif
#endif
#if !defined(HERO_CB_HELD)
#define HERO_CB_HELD(words) ""
#endif

#if defined(__APPLE__)
#define HERO_CB_SYM(x) "_" #x
#define HERO_CB_TYPE(x) ""
#define HERO_CB_SIZE(x) ""
#elif defined(_WIN32)
#define HERO_CB_SYM(x) #x
#define HERO_CB_TYPE(x) ".def " #x "\n.scl 2\n.type 32\n.endef\n"
#define HERO_CB_SIZE(x) ""
#elif defined(__x86_64__)
#define HERO_CB_SYM(x) #x
#define HERO_CB_TYPE(x) ".type " #x ", @function\n"
#define HERO_CB_SIZE(x) ".size " #x ", .-" #x "\n"
#else
#define HERO_CB_SYM(x) #x
#define HERO_CB_TYPE(x) ".type " #x ", %function\n"
#define HERO_CB_SIZE(x) ".size " #x ", .-" #x "\n"
#endif

/* A CALLBACK C JUMPED OVER IS ABANDONED BELOW ITS OWN FRAMES (defect 3419,
 * 2026-12-24). A jump that unwinds nothing (the compiler's own, a library's
 * few instructions of assembly) is seen by nobody, and the callback it left,
 * nested under a door on the same runtime stack, is found only as that door's C
 * call returns (`hero_cb_abandon_under`): by then its frames are dead, and what
 * names its doors is the doors' own records, inside them. So nothing may run
 * on that stack above the deepest of them until they are read. Until this day
 * the switch went back to the door's caller first, and the door's close, the
 * sanitizer's calls and the walk itself stood where they lay. At `--sanitize
 * -O0` they reached them: a correct program that jumps so 50 times stopped on
 * this Mac, *the list meets itself*, and another ended in AddressSanitizer's
 * BUS there and its SEGV in Linux arm64, the walk writing through links it had
 * overwritten. Elsewhere 168 bytes at the least kept them apart, which is no
 * room for a signal's handler: with an alarm every 40 microseconds a million
 * such jumps ended in a fault in 20 runs of 20 on this Mac, 10 at `-O0` and 10
 * at `-O2`, and in none of 20 since. On the box no run showed it.
 *
 * So a door's return asks its record's second word, the callback standing
 * under it, and where there is one calls `hero_cb_door_over` with the stack
 * pointer below everything a door opened on that stack has reached
 * (`HeroCbStack.deep`), the result C returned kept there meanwhile: from C's
 * stack straight to that place, so no handler finds the stack pointer above
 * the frames; on Windows, which has no handlers, from the door's caller's
 * (`hero_cb_door_late`). What it costs a door: 60,000,000 of them took 0.81 s
 * of this Mac at `-O2` before and 0.83 after, the best of 8 runs each, other
 * work running beside them. */
#define HERO_CB_DOOR_OCCUPANT 8
#define HERO_CB_ENTRY_STACK 32
#define HERO_CB_STACK_DEEP 40

#if !defined(_WIN32)
/* AN UNWIND OF C'S OVER A CALLBACK CLOSES WHAT THE CALLBACK HELD (defect 3520,
 * 2026-12-27). C++ throws over a callback and catches further out, glibc ends
 * a thread or cancels it by unwinding it: each walks from C's frames under a
 * door, over the door's switch, the callback's frames on the runtime stack and
 * the stub's record, to C's frames above, and until this day none of the four
 * ran a line of this runtime's. The door stayed open in the thread's list, the
 * record of it in frames that were dead, and the callback's stack was given
 * back by nobody: the next callback read that record. In Linux `caught again`
 * ended in SIGSEGV or in the list's own words; on this Mac a callback that
 * threw from 8 or 16 calls further in did.
 *
 * So the two frames are landed in, as a C++ function with a destructor is: each
 * names C's own cleanup personality and a table of one call, the door's C call
 * and the call of the runner, and the unwinder that passes over that call runs
 * the few instructions that follow, which end the door (`hero_cb_door_passed`)
 * or the callback (`hero_cb_entry_passed`) and send the unwind on. No
 * instruction is added to a call that returns, and none is run by a program
 * nothing unwinds: a table read by an unwinder alone. Not in the runner's
 * cleanup, which every return runs and which stands on one side of the
 * callback's doors alone.
 *
 * C'S CLEANUP PERSONALITY AND NONE OF THIS RUNTIME'S: Apple's linker gives an
 * image three personalities and refuses a fourth (*Too many personality
 * routines for compact unwind to encode*, ld-27200, this Mac), and C++'s,
 * Objective-C's and this one, which the units with callbacks to a C library
 * name already (`compiler/emit/unwind_scope.hero`), are three. A program whose
 * units name none, with no callback or with callbacks to `layer` groups alone,
 * may link a third language beside those two: its link, refused with these
 * frames, is made again with this runtime built `HERO_CB_NO_LANDING`, whose
 * two frames name nobody's and are passed over as they were
 * (`compiler/cli/link_unlanded.hero`). A personality named by an unwind table
 * written by hand is counted too, so there was no fourth to hide.
 *
 * It lands in every unwind alike, this runtime's own after a C jump among them
 * (`parts/unwind.c`, R2), whose jump's hook has closed the doors already: there
 * the two close nothing (`hero_unwind_over_ours`), and the door's sends the
 * unwind on from the stack the hook works on (`hero_cb_ours_from`). In Linux it
 * is named weakly, through a pointer of this runtime's: where a program's
 * libraries hold none, the frames are passed over as they were. */
#if defined(__APPLE__)
#define HERO_CB_LOCAL(x) "L" #x
#define HERO_CB_NAMES(table)                                                                          \
    ".cfi_personality 155, ___gcc_personality_v0\n.cfi_lsda 16, " HERO_CB_SYM(table) "\n"
#define HERO_CB_TABLE_IN ".section __TEXT,__gcc_except_tab\n"
#else
#define HERO_CB_LOCAL(x) ".L" #x
#define HERO_CB_NAMES(table)                                                                          \
    ".cfi_personality 155, hero_cb_cleanup_at\n.cfi_lsda 27, " HERO_CB_SYM(table) "\n"
#define HERO_CB_TABLE_IN ".section .gcc_except_table,\"a\",%progbits\n"
extern __attribute__((weak)) _Unwind_Reason_Code __gcc_personality_v0(int, _Unwind_Action, _Unwind_Exception_Class,
                                                                      struct _Unwind_Exception *,
                                                                      struct _Unwind_Context *);
__attribute__((used, visibility("hidden"))) _Unwind_Personality_Fn const hero_cb_cleanup_at = __gcc_personality_v0;
#endif
#if defined(HERO_CB_NO_LANDING)
#define HERO_CB_LANDS(table) ""
#else
#define HERO_CB_LANDS(table) HERO_CB_NAMES(table)
#endif
/* The table: no type and no base of its own, its numbers in LEB128, and one
 * call, from `name`_call to `name`_called in the function `of`, whose unwind
 * lands at `name`_pad. Its own name is a symbol of the object's: Apple's linker
 * moves such tables one by one by their symbols, and one named by a label of the
 * assembler's alone was looked for where another had been put. */
#define HERO_CB_TABLE(name, of)                                                                       \
    HERO_CB_TABLE_IN ".p2align 2\n" HERO_CB_SYM(name##_table) ":\n"                                   \
    ".byte 0xff\n.byte 0xff\n.byte 1\n"                                                               \
    ".uleb128 " HERO_CB_LOCAL(name##_end) "-" HERO_CB_LOCAL(name##_first) "\n"                        \
    HERO_CB_LOCAL(name##_first) ":\n"                                                                 \
    ".uleb128 " HERO_CB_LOCAL(name##_call) "-" HERO_CB_SYM(of) "\n"                                   \
    ".uleb128 " HERO_CB_LOCAL(name##_called) "-" HERO_CB_LOCAL(name##_call) "\n"                      \
    ".uleb128 " HERO_CB_LOCAL(name##_pad) "-" HERO_CB_SYM(of) "\n"                                    \
    ".uleb128 0\n" HERO_CB_LOCAL(name##_end) ":\n.p2align 2\n.text\n"
#endif

#if defined(__aarch64__)
/* THE DOOR'S SWITCH, from a runtime stack to C's: `fn(arg)` at `top`, and
 * its result handed back as `fn` left it (x0 and x1, v0 to v3, or the memory
 * x8 names, none of which it touches), so the door calls it under the
 * result's own type. It writes nothing on C's stack either: its frame record
 * stays on the runtime's, x29 names it while `fn` runs, so C's first frame
 * links to it, and its address, stored in the first word of `arg`, is the
 * door's identity (`HeroCbDoor.rec`). The stack pointer it left it keeps in
 * x19 for the way back, and x29 holds the same address: the CFI names x29, the
 * frame's address x29 + 32, since a frame record is what every frame between
 * restores (`HERO_CB_LANDS`). Under the
 * sanitizer the door's switches are told from the runtime's stack with every
 * signal held (`hero_cb_door_open`, `_close`): the first word of `arg` names
 * the door until the switch writes its frame there, the door is kept in the
 * frame's fourth word, and the mask is given back once the stack pointer
 * stands on C's stack, and held again before it leaves it, by the system's
 * own call, which writes nothing there (x0, x1 and x8 kept across it). In
 * every build the first word of `arg` names the door, kept in the frame's
 * fourth word, for what the return asks of it
 * (`HERO_CB_DOOR_OCCUPANT`). */
__asm__(".text\n.p2align 2\n.globl " HERO_CB_SYM(hero_cb_door_switch) "\n" HERO_CB_TYPE(hero_cb_door_switch)
        HERO_CB_SYM(hero_cb_door_switch) ":\n"
        ".cfi_startproc\n"
        HERO_CB_LANDS(hero_cb_door_table)
        "stp x29, x30, [sp, #-32]!\n.cfi_def_cfa_offset 32\n.cfi_offset w30, -24\n.cfi_offset w29, -32\n"
        "str x19, [sp, #16]\n.cfi_offset w19, -16\n"
        "mov x29, sp\n"
        "mov x19, sp\n"
        ".cfi_def_cfa w29, 32\n"
        "ldr x9, [x0]\nstr x9, [x19, #24]\n"
        "str x29, [x0]\n"
        "and x2, x2, #-16\n"
        "mov sp, x2\n"
        HERO_CB_HELD("mov x10, x0\nmov x11, x1\nmov x12, x8\nadd x9, x9, #" HERO_CB_STR(HERO_CB_DOOR_MASK) "\n"
                     HERO_CB_LET("x9") "mov x0, x10\nmov x1, x11\nmov x8, x12\n")
        HERO_CB_LOCAL(hero_cb_door_call) ":\n"
        "blr x1\n"
        HERO_CB_LOCAL(hero_cb_door_called) ":\n"
        HERO_CB_HELD("mov x10, x0\nmov x11, x1\nldr x9, [x19, #24]\nadd x9, x9, #" HERO_CB_STR(HERO_CB_DOOR_MASK) "\n"
                     HERO_CB_HOLD("x9") "mov x0, x10\nmov x1, x11\n")
        "ldr x9, [x19, #24]\n"
        "ldr x10, [x9, #" HERO_CB_STR(HERO_CB_DOOR_OCCUPANT) "]\n"
        "cbnz x10, 8f\n"
        "9:\n"
        ".cfi_remember_state\n"
        "mov sp, x19\n"
        ".cfi_def_cfa wsp, 32\n"
        "ldr x19, [sp, #16]\n.cfi_restore w19\n"
        "ldp x29, x30, [sp], #32\n.cfi_def_cfa_offset 0\n.cfi_restore w29\n.cfi_restore w30\n"
        "ret\n"
        ".cfi_restore_state\n"
        "8:\n"
        "ldr x10, [x9]\n"
        "ldr x10, [x10, #" HERO_CB_STR(HERO_CB_ENTRY_STACK) "]\n"
        "ldr x10, [x10, #" HERO_CB_STR(HERO_CB_STACK_DEEP) "]\n"
        "cmp x10, x19\n"
        "csel x10, x10, x19, lo\n"
        "sub x10, x10, #96\n"
        "and x10, x10, #-16\n"
        "mov sp, x10\n"
        "stp x0, x1, [sp]\n"
        "stp q0, q1, [sp, #16]\n"
        "stp q2, q3, [sp, #48]\n"
        "mov x0, x9\n"
        "bl " HERO_CB_SYM(hero_cb_door_over) "\n"
        "ldp x0, x1, [sp]\n"
        "ldp q0, q1, [sp, #16]\n"
        "ldp q2, q3, [sp, #48]\n"
        "b 9b\n"
        /* an unwind passes over the C call, what it unwinds in x0. On C's
         * stack, where the call began and every frame below has ended: is
         * this frame a door's (`hero_cb_door_known`)? Then the door is closed
         * (`hero_cb_door_passed`) and the unwind sent on, both from here,
         * where the unwinder's own frames stood until it landed. The
         * unwinder's own frames are never put on the callback's stack, which
         * may have a page left below this door: until 2026-12-27 the landing
         * moved there first, and a program whose exception C++ caught ended
         * in *stack exhausted* within some 24 KiB of its end. The word kept
         * here is given back first, so that an unwinder which asks about this
         * frame again finds it where it stood (defect 3530,
         * `hero_unwind_stop`) */
        HERO_CB_LOCAL(hero_cb_door_pad) ":\n"
        "str x0, [sp, #-16]!\n"
        "mov x0, x29\n"
        "mov x1, sp\n"
        "bl " HERO_CB_SYM(hero_cb_door_known) "\n"
        "cbz x0, 6f\n"
        "cmp x0, #1\n"
        "b.ne 7f\n"
        HERO_CB_HELD("ldr x9, [x29, #24]\nadd x9, x9, #" HERO_CB_STR(HERO_CB_DOOR_MASK) "\n" HERO_CB_HOLD("x9"))
        "ldr x0, [x29, #24]\n"
        "bl " HERO_CB_SYM(hero_cb_door_passed) "\n"
        "6:\n"
        "ldr x0, [sp], #16\n"
        "bl " HERO_CB_SYM(_Unwind_Resume) "\n"
        "brk #1\n"
        /* this runtime's own unwind, after a C jump: from the stack it began
         * on, never from the one C jumped on (`hero_cb_ours_from`) */
        "7:\n"
        "ldr x9, [sp]\n"
        "mov sp, x0\n"
        "mov x0, x9\n"
        "bl " HERO_CB_SYM(_Unwind_Resume) "\n"
        "brk #1\n"
        ".cfi_endproc\n" HERO_CB_SIZE(hero_cb_door_switch) HERO_CB_TABLE(hero_cb_door, hero_cb_door_switch));
/* THE JUMP HOOK'S SWITCH (defect d-lane-r29measure-3), from the stack a C
 * jump is made on to this thread's decision stack: `fn(arg)` at `top`, and
 * back. The door's switch above without the door: its frame record, the
 * stack pointer it left in x19, stays on the stack it was called on, x29
 * names it while `fn` runs, so the frames there link to it and the unwinder
 * crosses back by its plain CFI (the frame's address is x19 + 32), and its
 * address is stored in the first word of `arg`, by which the walk of frame
 * records crosses (`hero_cb_hook_crossing`). 32 bytes on the stack it was
 * called on, and nothing else. */
__asm__(".text\n.p2align 2\n.globl " HERO_CB_SYM(hero_cb_hook_switch) "\n" HERO_CB_ASM_HIDE(hero_cb_hook_switch)
        HERO_CB_SYM(hero_cb_hook_switch) ":\n"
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
        ".cfi_endproc\n" HERO_CB_SIZE(hero_cb_hook_switch));
#elif defined(__x86_64__) && !defined(_WIN32)
/* THE DOOR'S SWITCH ON x86-64 (System V; panel 263's R13 item 14): AArch64's
 * above, `fn` in rsi, `arg` in rdi, `top` in rdx. Its frame record, the saved
 * rbp with the return address above it, stays on the runtime's stack, rbp
 * names it while `fn` runs, so C's first frame links to it, and its address,
 * stored in the first word of `arg`, is the door's identity. The stack
 * pointer it left it keeps in rbx, saved below the record, and rbp names the
 * record: the frame's address is rbp + 16. The result, rax and rdx, xmm0
 * and xmm1, or the memory rdi named, it never touches. */
/* WHERE ITS ARGUMENTS ARE. The door calls the switch under its result's own
 * type, and a result C returns in memory (System V: an aggregate past 16
 * bytes; Windows: one not of 1, 2, 4 or 8 bytes, the program's `str` among
 * them) takes the first argument register for its address, so `arg`, `fn` and
 * `top` stand one register later; and `fn` must be called with exactly the
 * registers the door's call set, that address included. So the switch asks
 * which register holds `arg`, the door's record `hero_cb_door_open` named last
 * on this thread (`hero_cb_door_pending`), by its identity: the first
 * argument register, or the second where the result's address took the first.
 * Neither is a stop (`ud2`), never a guess. Found on the box: the library's
 * `validated` reaches C through a door returning a `str`, and the switch took
 * `fn` for `top` (exit 0xC0000005 at the switch's first store). Under the
 * sanitizer, AArch64's mask above: the door, named by `arg`'s first word
 * until the switch writes its frame there, kept at rbx - 8 and `fn` at
 * rbx - 24 on the runtime stack, rdi and rsi (`fn`'s arguments) and rax and
 * rdx (its result) kept across the system's call in r8 and r9. The door is
 * kept there in every build, for what the return asks of it
 * (`HERO_CB_DOOR_OCCUPANT`). */
__asm__(".text\n.p2align 4\n.globl " HERO_CB_SYM(hero_cb_door_switch) "\n" HERO_CB_TYPE(hero_cb_door_switch)
        HERO_CB_SYM(hero_cb_door_switch) ":\n"
        ".cfi_startproc\n"
        HERO_CB_LANDS(hero_cb_door_table)
        "pushq %rbp\n.cfi_def_cfa_offset 16\n.cfi_offset %rbp, -16\n"
        "movq %rsp, %rbp\n"
        "pushq %rbx\n.cfi_offset %rbx, -24\n"
        "movq %rsp, %rbx\n"
        ".cfi_def_cfa %rbp, 16\n"
        "subq $40, %rsp\n"
        "movq %rdi, 0(%rsp)\n"
        "movq %rsi, 8(%rsp)\n"
        "movq %rdx, 16(%rsp)\n"
        "movq %rcx, 24(%rsp)\n"
        "callq " HERO_CB_SYM(hero_cb_door_pending) "\n"
        "movq 0(%rsp), %rdi\n"
        "movq 8(%rsp), %rsi\n"
        "cmpq %rdi, %rax\n"
        "je 1f\n"
        "cmpq %rsi, %rax\n"
        "jne 2f\n"
        "movq 16(%rsp), %r11\n"
        "movq 24(%rsp), %r10\n"
        "jmp 3f\n"
        "1:\n"
        "movq %rsi, %r11\n"
        "movq 16(%rsp), %r10\n"
        "3:\n"
        "movq (%rax), %rcx\nmovq %rcx, -8(%rbx)\n"
        HERO_CB_HELD("movq %r11, -24(%rbx)\n")
        "movq %rbp, (%rax)\n"
        "andq $-16, %r10\n"
        "movq %r10, %rsp\n"
        HERO_CB_HELD("movq %rdi, %r8\nmovq %rsi, %r9\nmovq -8(%rbx), %rcx\n"
                     HERO_CB_LET(HERO_CB_STR(HERO_CB_DOOR_MASK) "(%rcx)")
                     "movq %r8, %rdi\nmovq %r9, %rsi\nmovq -24(%rbx), %r11\n")
        HERO_CB_LOCAL(hero_cb_door_call) ":\n"
        "callq *%r11\n"
        HERO_CB_LOCAL(hero_cb_door_called) ":\n"
        HERO_CB_HELD("movq %rax, %r8\nmovq %rdx, %r9\nmovq -8(%rbx), %rcx\n"
                     HERO_CB_HOLD(HERO_CB_STR(HERO_CB_DOOR_MASK) "(%rcx)") "movq %r8, %rax\nmovq %r9, %rdx\n")
        "movq -8(%rbx), %rcx\n"
        "cmpq $0, " HERO_CB_STR(HERO_CB_DOOR_OCCUPANT) "(%rcx)\n"
        "jne 8f\n"
        "9:\n"
        ".cfi_remember_state\n"
        "movq %rbx, %rsp\n"
        ".cfi_def_cfa %rsp, 24\n"
        "popq %rbx\n.cfi_def_cfa_offset 16\n.cfi_restore %rbx\n"
        "popq %rbp\n.cfi_def_cfa_offset 8\n.cfi_restore %rbp\n"
        "retq\n"
        ".cfi_restore_state\n"
        "8:\n"
        "movq (%rcx), %r10\n"
        "movq " HERO_CB_STR(HERO_CB_ENTRY_STACK) "(%r10), %r10\n"
        "movq " HERO_CB_STR(HERO_CB_STACK_DEEP) "(%r10), %r10\n"
        "leaq -40(%rbx), %r11\n"
        "cmpq %r11, %r10\n"
        "cmovaq %r11, %r10\n"
        "subq $64, %r10\n"
        "andq $-16, %r10\n"
        "movq %r10, %rsp\n"
        "movq %rax, 0(%rsp)\n"
        "movq %rdx, 8(%rsp)\n"
        "movaps %xmm0, 16(%rsp)\n"
        "movaps %xmm1, 32(%rsp)\n"
        "movq %rcx, %rdi\n"
        "callq " HERO_CB_SYM(hero_cb_door_over) "\n"
        "movq 0(%rsp), %rax\n"
        "movq 8(%rsp), %rdx\n"
        "movaps 16(%rsp), %xmm0\n"
        "movaps 32(%rsp), %xmm1\n"
        "jmp 9b\n"
        "2:\n"
        "ud2\n"
        /* an unwind passes over the C call, what it unwinds in rax: AArch64's
         * landing, above */
        HERO_CB_LOCAL(hero_cb_door_pad) ":\n"
        "subq $16, %rsp\n"
        "movq %rax, 0(%rsp)\n"
        "movq %rbp, %rdi\n"
        "movq %rsp, %rsi\n"
        "callq " HERO_CB_SYM(hero_cb_door_known) "\n"
        "testq %rax, %rax\n"
        "jz 6f\n"
        "cmpq $1, %rax\n"
        "jne 7f\n"
        HERO_CB_HELD("movq -16(%rbp), %rcx\n" HERO_CB_HOLD(HERO_CB_STR(HERO_CB_DOOR_MASK) "(%rcx)"))
        "movq -16(%rbp), %rdi\n"
        "callq " HERO_CB_SYM(hero_cb_door_passed) "\n"
        "6:\n"
        "movq 0(%rsp), %rdi\n"
        "addq $16, %rsp\n"
        "callq " HERO_CB_SYM(_Unwind_Resume) "@PLT\n"
        "ud2\n"
        "7:\n"
        "movq 0(%rsp), %rdi\n"
        "movq %rax, %rsp\n"
        "callq " HERO_CB_SYM(_Unwind_Resume) "@PLT\n"
        "ud2\n"
        ".cfi_endproc\n" HERO_CB_SIZE(hero_cb_door_switch) HERO_CB_TABLE(hero_cb_door, hero_cb_door_switch));
/* THE JUMP HOOK'S SWITCH ON x86-64 (System V): AArch64's above, `arg` in
 * rdi, `fn` in rsi, `top` in rdx. Its frame record, the saved rbp with the
 * return address above it, and rbx saved below it, stay on the stack it was
 * called on; rbp names the record while `fn` runs and its address is stored
 * in the first word of `arg`; the frame's address is rbx + 24. 24 bytes on the
 * stack it was called on, with the return address. */
__asm__(".text\n.p2align 4\n.globl " HERO_CB_SYM(hero_cb_hook_switch) "\n" HERO_CB_ASM_HIDE(hero_cb_hook_switch)
        HERO_CB_SYM(hero_cb_hook_switch) ":\n"
        ".cfi_startproc\n"
        "pushq %rbp\n.cfi_def_cfa_offset 16\n.cfi_offset %rbp, -16\n"
        "movq %rsp, %rbp\n"
        "pushq %rbx\n.cfi_offset %rbx, -24\n"
        "movq %rsp, %rbx\n"
        ".cfi_def_cfa %rbx, 24\n"
        "movq %rbp, (%rdi)\n"
        "andq $-16, %rdx\n"
        "movq %rdx, %rsp\n"
        "callq *%rsi\n"
        "movq %rbx, %rsp\n"
        ".cfi_def_cfa %rsp, 24\n"
        "popq %rbx\n.cfi_def_cfa_offset 16\n.cfi_restore %rbx\n"
        "popq %rbp\n.cfi_def_cfa_offset 8\n.cfi_restore %rbp\n"
        "retq\n"
        ".cfi_endproc\n" HERO_CB_SIZE(hero_cb_hook_switch));
#elif defined(__x86_64__) && defined(_WIN32)
/* THE DOOR'S SWITCH ON WINDOWS x64 (panel 263's R13 item 15): `fn` in rdx,
 * `arg` in rcx and `top` in r8, or one register later where a result C
 * returns in memory took rcx; `top` is C's stack pointer where C called the
 * callback (`hero_cb_door_open`). The door's C side, `fn`, is entered 32
 * bytes below where that call's return address stands, its own home space
 * (`HERO_CB_WIN_HOME`), as if C had called it in the callback's place: its
 * frame on C's stack is the one C's own call into the callback would have
 * made, the frame of a function calling C, and nothing of this runtime's
 * stands below it. It runs with every register C keeps as
 * C held it where it called the callback (`HeroCbEntry.kept`, written once
 * when C called it), the runtime's own kept in the door's record meanwhile,
 * so its return address is `hero_cb_door_back`'s, the door's return, whose
 * unwind data is a machine frame alone: the return address into C where C
 * called the callback and C's stack pointer then, written in the four words
 * above `top`, the home space C's call gave the callback, this runtime's
 * alone. So the system's
 * unwinder walks from C's frames under the door to C's frames above the
 * callback, every frame on C's stack and every register C keeps C's again
 * there, within the bounds the thread information block names and in the
 * order of their addresses, which `RtlUnwindEx` asks of every frame it
 * unwinds, the door's return's own included: its establisher frame is `top`
 * less the home space.
 * The Heroes frames on the runtime stack between are not walked: an unwind
 * passing the door (a C `longjmp` over the callback, which the C library
 * makes by `RtlUnwindEx`) runs its handler, `hero_cb_door_unwound`, which
 * closes the door and gives back what the callback held of this runtime's,
 * as POSIX's jump hooks do. The machine frame's second word, which the
 * unwinder does not read (recalled from its own code; every unwind across a
 * door on the box, `uwx`'s, holds it), names the door.
 *
 * Until this lane (bpp-win, 2026-11-28) the door wrote a frame of its own on
 * C's stack, 144 bytes below the C call's top, and called `fn` from below it:
 * with the thunk's frame and `fn`'s own, a level of C and the program's code
 * alternating took 288 bytes of C's stack where the base's took 96, and a
 * 256 KiB coroutine's alternation was refused at 909 levels where the base
 * ran 2,728 (`-O2`, the box; d-lane-bpp-x64-1). Kept on the runtime stack
 * and named by a frame register, C's registers left the door's frame
 * outside the thread's stack, and `RtlUnwindEx` refused every C `longjmp`
 * over a callback, STATUS_BAD_STACK (this lane's first build, `uwx`). */
/* It runs on the runtime stack with no frame and no call: it keeps the
 * runtime's registers in the door's record, in the door's own frame (a
 * `HeroCbDoorSpace`), and the stack pointer it left in the door (`r_back`),
 * the place a callback nested under the door begins below, which nothing of
 * the switch's own takes room from (kept below it, 232 bytes, a callback
 * nested under the door took a stack of its own where it had continued on
 * its caller's in 4 of 30 runs of the room's nested case at `-O2` on the box,
 * 0 of 30 with step 221p's switch: the room left below the door is compared
 * with C's at the nested entry, `hero_cb_decide`, and what moves between
 * runs is unread); the door is read
 * from the thread-local `hero_cb_pend` by the sequence the stub reads its
 * slot by; the block's stack fields move to C's (the entry's `c_tib`), the
 * runtime's kept (`r_tib`), as the stack pointer moves, and back as it moves
 * back, C's own as the C call left them kept for the next door. Found on the
 * box: a door whose switch called on the runtime stack with the block naming
 * C's touched the runtime stack's PAGE_GUARD page, which the system then took
 * for no stack's (STATUS_GUARD_PAGE_VIOLATION, the alternation past 335
 * levels at `-O2`).
 *
 * THE TWO WORDS OF C'S IT WRITES IN THE MACHINE FRAME ARE READ BY NAME (defect
 * 3419, 2026-12-23), the return address into C and C's stack pointer, each an
 * offset from the entry the assertion below `HeroCbEntry` holds to the struct.
 * Written as a number, the second was 376 where the word stands at 360, from
 * the switch's first day, so past a door's return the unwinder took for C's
 * stack pointer whatever stood after the entry's own words. A C caller with a
 * frame register is unwound from that register and hid it. One without, on the
 * box, clang 23.1.1, 3 runs of 3 each: a correct program whose C jumped out of
 * a callback over the function that had called it stopped, *a null pointer was
 * read through*, at `-O0` and `-O2`; and a fault in C under a callback ended
 * 0xC0000005 with nothing said at every level. */
#define HERO_CB_WIN_C_RIP 352
#define HERO_CB_WIN_C_RSP 360
/* THE HOME SPACE THE SWITCH LEAVES THE CALLEE, between its return address and
 * the machine frame (defect 3426, 2026-12-24). Microsoft's x64 convention
 * gives every function called the 32 bytes above its return address, to keep
 * its register arguments in or anything else. Until this day the machine
 * frame stood in them, on the word that the door's C side never writes them;
 * and at `-O2` clang makes that function a jump to the C function it calls,
 * whose home space they then are. A C function that keeps its arguments there
 * wrote over the door's address, and its return read through what it had left:
 * on the box, clang 23.1.1, 3 runs of 3 each, a correct program whose callback
 * calls such a function stopped at `-O2`, *a null pointer was read through*,
 * and ended 0xC0000005 with nothing said at `--sanitize -O2`. Any C a program
 * binds may, a system library's among them. */
#define HERO_CB_WIN_HOME 32
__asm__(".text\n.p2align 4\n.globl " HERO_CB_SYM(hero_cb_door_switch) "\n" HERO_CB_TYPE(hero_cb_door_switch)
        HERO_CB_SYM(hero_cb_door_switch) ":\n"
        "movl _tls_index(%rip), %eax\n"
        "movq %gs:0x58, %r10\n"
        "movq (%r10,%rax,8), %r10\n"
        "movq hero_cb_pend@SECREL32(%r10), %rax\n"
        "movq 32(%rax), %r10\n"
        "cmpq %rcx, %r10\n"
        "je 1f\n"
        "cmpq %rdx, %r10\n"
        "jne 2f\n"
        "movq %r8, %r11\n"
        "movq %r9, %r10\n"
        "jmp 3f\n"
        "1:\n"
        "movq %rdx, %r11\n"
        "movq %r8, %r10\n"
        "3:\n"
        "movups %xmm6, 64(%rax)\n"
        "movups %xmm7, 80(%rax)\n"
        "movups %xmm8, 96(%rax)\n"
        "movups %xmm9, 112(%rax)\n"
        "movups %xmm10, 128(%rax)\n"
        "movups %xmm11, 144(%rax)\n"
        "movups %xmm12, 160(%rax)\n"
        "movups %xmm13, 176(%rax)\n"
        "movups %xmm14, 192(%rax)\n"
        "movups %xmm15, 208(%rax)\n"
        "movq %rbx, 224(%rax)\n"
        "movq %rbp, 232(%rax)\n"
        "movq %rsi, 240(%rax)\n"
        "movq %rdi, 248(%rax)\n"
        "movq %r12, 256(%rax)\n"
        "movq %r13, 264(%rax)\n"
        "movq %r14, 272(%rax)\n"
        "movq %r15, 280(%rax)\n"
        "movq %rsp, 56(%rax)\n"
        "movq 32(%rax), %r8\n"
        "movq %r10, (%r8)\n"
        "movq 0(%rax), %r9\n"
        "movq %gs:0x8, %r8\n"
        "movq %r8, 104(%r9)\n"
        "movq %gs:0x10, %r8\n"
        "movq %r8, 112(%r9)\n"
        "movq %gs:0x1478, %r8\n"
        "movq %r8, 120(%r9)\n"
        "movq 88(%r9), %r8\n"
        "movq %r8, %gs:0x10\n"
        "movq 96(%r9), %r8\n"
        "movq %r8, %gs:0x1478\n"
        "movq 80(%r9), %r8\n"
        "movq %r8, %gs:0x8\n"
        "movq " HERO_CB_STR(HERO_CB_WIN_C_RIP) "(%r9), %r8\n"
        "movq %r8, 0(%r10)\n"
        "movq %rax, 8(%r10)\n"
        "movq $0, 16(%r10)\n"
        "movq " HERO_CB_STR(HERO_CB_WIN_C_RSP) "(%r9), %r8\n"
        "movq %r8, 24(%r10)\n"
        "leaq 4f(%rip), %r8\n"
        "movq %r8, -8-" HERO_CB_STR(HERO_CB_WIN_HOME) "(%r10)\n"
        "movaps 192(%r9), %xmm6\n"
        "movaps 208(%r9), %xmm7\n"
        "movaps 224(%r9), %xmm8\n"
        "movaps 240(%r9), %xmm9\n"
        "movaps 256(%r9), %xmm10\n"
        "movaps 272(%r9), %xmm11\n"
        "movaps 288(%r9), %xmm12\n"
        "movaps 304(%r9), %xmm13\n"
        "movaps 320(%r9), %xmm14\n"
        "movaps 336(%r9), %xmm15\n"
        "movq 128(%r9), %rbx\n"
        "movq 136(%r9), %rbp\n"
        "movq 144(%r9), %rsi\n"
        "movq 152(%r9), %rdi\n"
        "movq 160(%r9), %r12\n"
        "movq 168(%r9), %r13\n"
        "movq 176(%r9), %r14\n"
        "movq 184(%r9), %r15\n"
        "leaq -8-" HERO_CB_STR(HERO_CB_WIN_HOME) "(%r10), %rsp\n"
        "jmpq *%r11\n"
        "2:\n"
        "ud2\n"
        /* THE DOOR'S RETURN: `fn` returns to `4:`, past one byte, so a walk
         * that looks a return address up a byte before it finds this function
         * as surely as one that does not; its unwind data, the callee's home
         * space at the stack pointer `fn`'s return leaves, then the machine
         * frame above `top`. */
        ".p2align 4\n.globl " HERO_CB_SYM(hero_cb_door_back) "\n" HERO_CB_TYPE(hero_cb_door_back)
        HERO_CB_SYM(hero_cb_door_back) ":\n"
        ".seh_proc " HERO_CB_SYM(hero_cb_door_back) "\n"
        ".seh_handler " HERO_CB_SYM(hero_cb_door_unwound) ", @unwind\n"
        ".seh_pushframe\n"
        ".seh_stackalloc " HERO_CB_STR(HERO_CB_WIN_HOME) "\n"
        ".seh_endprologue\n"
        "nop\n"
        "4:\n"
        "movq 8+" HERO_CB_STR(HERO_CB_WIN_HOME) "(%rsp), %r11\n"
        "movq 0(%r11), %r10\n"
        "movq %gs:0x8, %r9\n"
        "movq %r9, 80(%r10)\n"
        "movq %gs:0x10, %r9\n"
        "movq %r9, 88(%r10)\n"
        "movq %gs:0x1478, %r9\n"
        "movq %r9, 96(%r10)\n"
        "movq 112(%r10), %r9\n"
        "movq %r9, %gs:0x10\n"
        "movq 120(%r10), %r9\n"
        "movq %r9, %gs:0x1478\n"
        "movq 104(%r10), %r9\n"
        "movq %r9, %gs:0x8\n"
        "movups 64(%r11), %xmm6\n"
        "movups 80(%r11), %xmm7\n"
        "movups 96(%r11), %xmm8\n"
        "movups 112(%r11), %xmm9\n"
        "movups 128(%r11), %xmm10\n"
        "movups 144(%r11), %xmm11\n"
        "movups 160(%r11), %xmm12\n"
        "movups 176(%r11), %xmm13\n"
        "movups 192(%r11), %xmm14\n"
        "movups 208(%r11), %xmm15\n"
        "movq 224(%r11), %rbx\n"
        "movq 232(%r11), %rbp\n"
        "movq 240(%r11), %rsi\n"
        "movq 248(%r11), %rdi\n"
        "movq 256(%r11), %r12\n"
        "movq 264(%r11), %r13\n"
        "movq 272(%r11), %r14\n"
        "movq 280(%r11), %r15\n"
        "movq 56(%r11), %rsp\n"
        "cmpq $0, " HERO_CB_STR(HERO_CB_DOOR_OCCUPANT) "(%r11)\n"
        "jne " HERO_CB_SYM(hero_cb_door_late) "\n"
        "retq\n"
        ".seh_endproc\n"
        /* The door in r11, on its caller's stack as if the caller had called
         * this: a frame its frame register names, so the system unwinds it
         * from wherever its stack pointer stands. The one word it writes above
         * the dead doors is the last of the entry's C jumped over. */
        ".p2align 4\n" HERO_CB_TYPE(hero_cb_door_late)
        HERO_CB_SYM(hero_cb_door_late) ":\n"
        ".seh_proc " HERO_CB_SYM(hero_cb_door_late) "\n"
        "pushq %rbp\n"
        ".seh_pushreg %rbp\n"
        "movq %rsp, %rbp\n"
        ".seh_setframe %rbp, 0\n"
        ".seh_endprologue\n"
        "movq (%r11), %r10\n"
        "movq " HERO_CB_STR(HERO_CB_ENTRY_STACK) "(%r10), %r10\n"
        "movq " HERO_CB_STR(HERO_CB_STACK_DEEP) "(%r10), %r10\n"
        "cmpq %rsp, %r10\n"
        "cmovaq %rsp, %r10\n"
        "subq $64, %r10\n"
        "andq $-16, %r10\n"
        "movq %r10, %rsp\n"
        "movq %rax, 32(%rsp)\n"
        "movaps %xmm0, 48(%rsp)\n"
        "movq %r11, %rcx\n"
        "callq " HERO_CB_SYM(hero_cb_door_over) "\n"
        "movq 32(%rsp), %rax\n"
        "movaps 48(%rsp), %xmm0\n"
        "leaq 0(%rbp), %rsp\n"
        "popq %rbp\n"
        "retq\n"
        ".seh_endproc\n");
#endif

/* The guard below every runtime stack: at least 64 KiB of no access, so a
 * frame of C's library compiled without probes still lands in it. */
#define HERO_CB_GUARD ((size_t)64 << 10)
/* HOW LARGE A RUNTIME STACK IS: the room the callback had on the stack C
 * entered it on, C's stack pointer where it called less the lowest byte of
 * that stack's known range (the thread's own, or `makecontext`'s), so no
 * callback has less room than it had before this route and none more (panel
 * 263's R17, `d-lane-bpp-win-2`: sized as the range's whole size until then,
 * a callback entered deep in C's stack had more, and a nested callback's
 * choice of continuing on its caller's stack compared that whole size with
 * C's room at the nested entry, and the box's nested case took a second
 * stack in 1 run of 30, lane bpp-win's count; with both sides C's room and
 * the stack held to it to the byte, the choice compares the program's own
 * frames alone, the same at every build and stack limit measured); never
 * less than `HERO_CB_SIZE_FLOOR`; and
 * `HERO_CB_SIZE_UNSEEN` where no range is known. The entry stands where that
 * room ends, to the byte, on whatever stack is given (`hero_cb_decide`).
 * Sized at 8 MiB everywhere, each held stack counted 8 MiB and its guard
 * against the room's gibibyte, so the 127th callback left suspended in a
 * coroutine nobody resumes was refused where the base ran 1,000 (lane bpp's
 * `held.hero`, 64 KiB coroutines). */
#define HERO_CB_SIZE_FLOOR ((size_t)64 << 10)
#define HERO_CB_SIZE_UNSEEN ((size_t)8 << 20)
/* How many stacks carved above a door's C call a thread keeps C's left
 * frames on in its own record (`hero_cb_park`); past them the table moves to
 * a mapping of its own and grows, and nothing is forgotten while it stands
 * (defect d-lane-r29measure-2). */
#define HERO_CB_PARKED 64
/* The most it grows to, in slots: 32 bytes each, a gibibyte. */
#define HERO_CB_PARKED_MOST ((uint32_t)1 << 25)
/* THE RESERVE ON C'S STACK (route (e), the panel's (b'') description: *"on
 * a known range with a reserve that holds those frames alone"*). With the
 * decision on a stack of the thread's own (P4), C's stack holds, while a
 * callback runs, what C's call wrote, its return address (none on AArch64)
 * where C was handed the trampoline and the thunk's frame where it was handed
 * the thunk, and a door's C side per C call the callback makes; an entry C
 * calls less than this above the lowest byte of C's known range is refused,
 * told, 0 bytes written below it, which is also where the System V stub's way
 * back writes C's frame pointer and return address before it returns (lane
 * bpp's 1 KiB, 4 KiB under the sanitizer, held the decision's
 * own frames, 440 to 4,480 bytes below the thunk by the critic's `td`, and
 * refused correct programs the base ran: the critic's band). */
#define HERO_CB_RESERVE ((uintptr_t)16)
/* THE DOOR'S ROOM: the frame a door's C side, `hero_ccr_*` (emitted with the
 * program, at its level), takes on C's stack below where C called the
 * callback (below the thunk's frame where C called the thunk) before the C
 * function it calls takes its own, which are C's. A door whose C side
 * would cross the lowest byte of the entry's known range is refused before its
 * switch, told on the runtime stack. Measured by the frames of the doors'
 * C sides at each build (this lane's `otool -tV`, the head of each
 * `hero_ccr_*`). */
/* How far below a door's own frame its C call begins where it is made where
 * the door is (`hero_cb_door_open`): past the frame its switch makes there,
 * 32 bytes on AArch64 and 64 on x86-64, with room to spare. */
#define HERO_CB_DOOR_HERE ((uintptr_t)1024)
#if !defined(_WIN32)
/* HOW FAR BELOW C'S STACK POINTER A DOOR'S C CALL BEGINS (defect 3520,
 * 2026-12-27). An unwinder knows a frame by its stack pointer at its call, and
 * asks for the frame that catches an exception by that number alone: libgcc's
 * second pass compares it at every frame it meets, the switch's among them,
 * and ends the process where a frame of that number does not catch
 * (`unwind.inc`, `gcc_assert (!match_handler)`); LLVM's libunwind compares it
 * at every frame with a personality of its own. A door's call began at `c_sp`
 * itself until this day, so the switch, met first, carried the number of the C
 * function that called the callback: a C++ library that caught there an
 * exception thrown under the callback was ended by SIGABRT in Linux, nothing
 * said, at every level. 16 bytes, the least that keeps the stack pointer
 * aligned: no frame of C's stands between, so the switch's number is no other
 * frame's. Windows' call begins 32 lower already (`HERO_CB_WIN_HOME`). */
#define HERO_CB_DOOR_APART ((uintptr_t)16)
#endif
#define HERO_CB_DOOR_ROOM_SANITIZED 64
#define HERO_CB_DOOR_ROOM_O0 48
#if defined(_WIN32)
/* WINDOWS x64: the door's C side is entered where C's call into the callback
 * left its return address, and takes below it the frame of a function
 * calling C, its callee's 32 bytes of home space included, then writes its
 * call's return address below that: the room is that frame, the slot and the
 * return address, 16 bytes more than the frame, and the 32 of its own home
 * space above them (`HERO_CB_WIN_HOME`). The frames read on the box
 * (lane bpp-win, `clang -S` of the alternation's unit at each build, clang
 * 23.1.1): 40 bytes at `-O2` and `--sanitize -O2`, 56 at `-O0`, 56 and 120 at
 * `--sanitize -O0` (the four-argument door). */
#if defined(__OPTIMIZE__)
#define HERO_CB_DOOR_ROOM ((uintptr_t)88)
#elif defined(HERO_CB_ASAN)
#define HERO_CB_DOOR_ROOM ((uintptr_t)168)
#else
#define HERO_CB_DOOR_ROOM ((uintptr_t)104)
#endif
#elif defined(HERO_CB_ASAN)
#define HERO_CB_DOOR_ROOM ((uintptr_t)HERO_CB_DOOR_ROOM_SANITIZED)
#elif defined(__OPTIMIZE__)
#define HERO_CB_DOOR_ROOM ((uintptr_t)16)
#else
#define HERO_CB_DOOR_ROOM ((uintptr_t)HERO_CB_DOOR_ROOM_O0)
#endif
/* What the door's switch keeps below the record its identity names: nothing
 * on AArch64, whose record is its frame's lowest word; on x86-64 the stack
 * pointer it left, rbx, saved below the record, and 8 bytes of alignment. A
 * callback nested under the door begins below them: begun at the record, its
 * entry's last word overwrote the saved rbx, which the door then gave its
 * caller back (this lane's first emulated x86-64 run of the alternation, `-O0`:
 * *a null function pointer was called*). */
#if defined(__aarch64__)
#define HERO_CB_DOOR_BELOW ((uintptr_t)0)
#else
#define HERO_CB_DOOR_BELOW ((uintptr_t)16)
#endif
#if defined(_WIN32)
/* WINDOWS' STACKS ARE THE SYSTEM'S SHAPE (panel 263's R13 item 15). A runtime
 * stack, and a thread's decision stack, is a reservation whose top part is
 * committed with PAGE_GUARD pages below it (`hero_cb_guard_arm`) and the rest
 * reserved, as a
 * thread's own stack is; while frames run on it the thread information
 * block's StackBase, StackLimit and DeallocationStack name it, so the system
 * commits it a page at a time as it grows and raises EXCEPTION_STACK_OVERFLOW
 * with the thread's guarantee left below, which `parts/stack.c`'s vectored
 * handler tells, and `__chkstk` probes from the StackLimit it names. Measured on
 * the box (2026-11-28, this lane's `grow.c`): a reservation so made, the block
 * naming it, run out by small frames and by 64 KiB frames, raised
 * c00000fd at 72 KiB above its base with a guarantee of 64 KiB, the handler
 * running; a PAGE_NOACCESS guard instead, run out by small frames, ended the
 * process with nothing said (exit 139 in Git Bash's words), the system unable
 * to push the exception's record. `HERO_CB_WIN_LOW` is reserved below a
 * stack's usable size for that growth and the guarantee, address space
 * committed only as frames reach it; `HERO_CB_WIN_COMMIT` is committed at
 * once. The block's fields (`NT_TIB`'s StackBase at 0x8 and StackLimit at
 * 0x10, the TEB's DeallocationStack at 0x1478) were read on the box against
 * `GetCurrentThreadStackLimits` and `VirtualQuery`'s AllocationBase, equal. */
#define HERO_CB_WIN_LOW ((size_t)256 << 10)
/* `parts/stack.c`'s window below a stack within which a fault or a frame
 * counts as that stack's, defined there on POSIX alone. */
#if !defined(HERO_STACK_WINDOW)
#define HERO_STACK_WINDOW ((uintptr_t)1 << 20)
#endif
#define HERO_CB_WIN_COMMIT ((size_t)64 << 10)
#define HERO_CB_TEB_BASE 0x8
#define HERO_CB_TEB_LIMIT 0x10
#define HERO_CB_TEB_DEALLOC 0x1478
typedef struct {
    uintptr_t base;
    uintptr_t limit;
    uintptr_t dealloc;
} HeroCbTib;
static uintptr_t hero_cb_tib_limit(void) {
    return *(volatile uintptr_t *)((volatile char *)NtCurrentTeb() + HERO_CB_TEB_LIMIT);
}
static void hero_cb_tib_lower(uintptr_t limit) {
    volatile uintptr_t *at = (volatile uintptr_t *)((volatile char *)NtCurrentTeb() + HERO_CB_TEB_LIMIT);
    if (limit < *at) *at = limit;
}
static void hero_cb_tib_set(HeroCbTib t) {
    volatile char *teb = (volatile char *)NtCurrentTeb();
    *(volatile uintptr_t *)(teb + HERO_CB_TEB_LIMIT) = t.limit;
    *(volatile uintptr_t *)(teb + HERO_CB_TEB_DEALLOC) = t.dealloc;
    *(volatile uintptr_t *)(teb + HERO_CB_TEB_BASE) = t.base;
}
/* WHAT A DOOR'S C CALL RUNS WITH, kept once per callback in its entry on
 * the runtime stack (`HeroCbEntry.kept`, 16-aligned): the registers C keeps
 * as they were where C called the callback, rbx, rbp, rsi, rdi and r12 to r15
 * from 0 and xmm6 to xmm15 from 64, which the door's switch loads before its
 * C call; and the return address into C at 224 and C's stack pointer at 232,
 * which it writes in the machine frame above `top` the door's return is
 * unwound by. The decision writes rbp, the return address and the stack
 * pointer, which the stub moved; the stub writes the rest straight from the
 * registers once the decision returns the entry, the decision having kept
 * them as C's convention bids (lane costcut, step 238d: copied by the
 * decision from the stub's frame, xmm6 to xmm15 by a call to `memcpy`, they
 * took 38 instructions in `memcpy` and 17 more of the decision's and the
 * stub's a callback on the box, 445 in all where 390 are now). The switch
 * and the stub name these offsets from the entry as numbers
 * (`hero_cb_door_switch`, `hero_cb_enter_body`). */
#define HERO_CB_WIN_KEPT 128
#define HERO_CB_WIN_KEPT_BYTES 240
#define HERO_CB_WIN_KEPT_XMM 64
#define HERO_CB_WIN_KEPT_RIP 224
#define HERO_CB_WIN_KEPT_RSP 232
/* The machine frame a door's switch writes in the four words above `top`: the
 * return address, the door (in the word the unwinder does not read), a word
 * of 0, and C's stack pointer. */
#define HERO_CB_WIN_FRAME_DOOR 8
/* And the word of a record, the decision's or an entry's, that holds C's stack
 * pointer: the machine frame's own, one above the saved rbp. */
#define HERO_CB_WIN_RECORD_C_SP 4
#endif
#if defined(_WIN32)
/* THE GUARD UNDER A STACK OF THIS RUNTIME'S IS AS DEEP AS THE ONE THE SYSTEM
 * KEEPS UNDER A THREAD'S (defect 3492, 2026-12-25): the guarantee this runtime
 * asks and a page, 69,632 bytes, which the system itself arms again below each
 * page such a stack grows by. Until this day it was one page. The system
 * writes an exception's record below the stack pointer that raised it, and a
 * record that reaches past the guard lands in memory only reserved: the
 * process then ends 0xC0000005, no handler asked. On a processor with AMX the
 * record is 11,648 bytes (`parts/stack.c`, `hero_stack_need`), so a fault a
 * handler would have answered was fatal within 7,552 bytes of the lowest one
 * committed, and AddressSanitizer on Windows takes one for every page of its
 * shadow it first touches. Counted on the box at `--sanitize -O0`, clang
 * 20.1.8: 176 such faults in the case of a nested callback entered where its
 * caller was, 512 in defect 2752's of two threads, the two the CI's runners
 * lost. That AMX is what ended them there is an inference, no machine this
 * project holds having it.
 *
 * A guard touched deep is no fault: the system commits down to the page
 * touched and arms a new guard below it (the box: four guard pages first
 * touched 9,000 bytes down, the limit then 12,288 bytes lower and 69,632 of
 * guard under it).
 *
 * Arms the guard whose top is `top`, a page's first byte: the pages committed
 * where they were only reserved, and pages already committed made the guard's,
 * as `SetThreadStackGuarantee` does with this same call. False where the
 * system commits no memory for it. */
#define HERO_CB_WIN_GUARD ((uintptr_t)HERO_STACK_GUARANTEE + hero_page_size())
_Static_assert(HERO_STACK_GUARANTEE <= HERO_CB_WIN_LOW / 2, "the guard under a stack of the least size lies in what is reserved below it");
static bool hero_cb_guard_arm(uintptr_t top) {
    return VirtualAlloc((void *)(top - HERO_CB_WIN_GUARD), HERO_CB_WIN_GUARD, MEM_COMMIT, PAGE_READWRITE | PAGE_GUARD) !=
           NULL;
}
#endif
/* How many free stacks a thread keeps; one more is unmapped. */
#define HERO_CB_SPARES 4
/* The registry the stack guard reads, lock-free: the slots of one part of it,
 * the first the program's own, each next one mapped where every slot is taken
 * (`hero_cb_register`). */
#define HERO_CB_REGISTRY 8192
typedef struct HeroCbSlot {
    _Atomic uintptr_t lo;
    _Atomic uintptr_t hi;
} HeroCbSlot;
/* WHETHER A STACK'S BYTES ARE IN THE ROOM'S COUNT (defect 3505; the block above
 * `hero_cb_room_bytes`): beside its slot, in memory never unmapped, so that a
 * thread that finds the room full may read it of every other thread's. Never
 * read of a thread's own first stack, which is not counted. Two threads' words
 * share no line of the processor's cache. */
#define HERO_CB_STANDS 0u /* counted: a callback stands on it. Its thread's alone to change */
#define HERO_CB_IDLE 1u   /* counted: no callback stands on it. Any thread may take it out of the count */
#define HERO_CB_AWAY 2u   /* idle, and out of the count until its thread takes it for a callback again */
#if defined(__APPLE__)
#define HERO_CB_LINE 128
#else
#define HERO_CB_LINE 64
#endif
typedef struct HeroCbPlace {
    _Alignas(HERO_CB_LINE) _Atomic uint32_t state;
} HeroCbPlace;
typedef struct HeroCbRegistry {
    HeroCbSlot at[HERO_CB_REGISTRY];
    HeroCbPlace place[HERO_CB_REGISTRY];
    _Atomic uint32_t used;
    struct HeroCbRegistry *_Atomic more;
} HeroCbRegistry;

struct HeroCbDoor;

typedef struct HeroCbStack {
    char *map;
    size_t given;   /* the bytes above `lo` given back to the system while its callback waits in C, 0 while it runs
                     * (`hero_cb_count_anew`) */
    size_t counted; /* what it holds of the room: its usable bytes less `given`, and its record's page (R11) */
    uintptr_t lo; /* the lowest usable byte; the guard lies below */
    uintptr_t hi;
    uintptr_t deep; /* every door on it stands above: where the last door opened on it was opened from, or the lowest
                     * byte the deepest of them keeps, where it was counted again since */
    struct HeroCbStack *next_spare;
    int saved; /* its frames may be run again by a way back this runtime cannot name: a save point made while a
                * callback's frames on it were the thread's innermost (`hero_cb_saving`), or a callback that stood on it
                * dropped unseen, C having switched away (`hero_cb_decide`, `hero_cb_door_open`, `hero_cb_over`) */
    size_t map_size;
    HeroCbRegistry *part; /* the part of the registry it stands in, and its slot there */
    HeroCbSlot *slot;
    HeroCbPlace *place;
    struct HeroCbStack *next_mine; /* every stack its thread mapped and has not unmapped (`HeroCbThread.mine`) */
    struct HeroCbStack *prev_mine;
    struct HeroCbStack *next_found; /* `hero_cb_count_anew`'s own, NULL outside it */
    struct HeroCbDoor *deepest;
#if defined(_WIN32)
    HeroCbTib tib; /* the block's stack fields for it where an entry takes it fresh (`hero_cb_stack_tib`) */
#endif
} HeroCbStack;

_Static_assert(__builtin_offsetof(HeroCbStack, deep) == HERO_CB_STACK_DEEP, "a door's return reads its stack here");

/* One callback entered from C onto a runtime stack, written at the top of
 * its frames there. */
typedef struct HeroCbEntry {
    const char *who; /* the Heroes name, for a door's refusal */
    void *ret;   /* the return address into C, for the question */
    /* the first word of its record (`HERO_CB_RECORD_BYTES` below it), which a walk of frame records crosses from the
     * runtime stack to C's by: the thunk's frame record on C's stack where C was handed the thunk, and C's own frame
     * pointer where it called where C was handed the trampoline (`HeroCbDesc.hero_direct`) */
    void *frame;
    struct HeroCbDoor *under; /* the door it is nested under; NULL where it took a stack */
    HeroCbStack *stack;
    struct HeroCbThread *thread; /* the thread that entered it, carried so its end reads no thread-local for it */
    void *prev_current;
    uintptr_t c_sp; /* the lowest byte of C's stack in use: every C call it makes runs below */
    uintptr_t c_lo; /* C's stack's known range, zero where none is known */
    uintptr_t c_hi;
#if defined(_WIN32)
    HeroCbTib c_tib; /* the block's stack fields for C's stack, put back at each door and at the end */
    HeroCbTib r_tib; /* and for the runtime stack, put back where a door's C call returns */
    /* what a door's C call runs with (`HERO_CB_WIN_KEPT`): C's registers where C called the callback, its return
     * address and its stack pointer */
    _Alignas(16) uintptr_t kept[HERO_CB_WIN_KEPT_BYTES / 8];
#endif
#if defined(HERO_CB_ASAN)
    const void *c_bottom;
    size_t c_size;
    void *fake_c;
    const void *r_bottom;
    size_t r_size;
    /* the fake stack its runtime stack took, made where that stack was told (`hero_cb_r_to`), which a jump that
     * abandons the callback destroys (`hero_cb_abandon_entry`); NULL for none */
    void *fake_own;
#endif
    /* the top of what the callback holds of C's stack: C's stack pointer where it called, the trampoline's or the
     * thunk's; a jump landing at or above it leaves the callback (`hero_cb_lands_above`). Last, so the offsets the
     * Windows switch names stand. */
    uintptr_t top;
} HeroCbEntry;
_Static_assert(__builtin_offsetof(HeroCbEntry, stack) == HERO_CB_ENTRY_STACK, "a door's return reads the entry here");
#if defined(_WIN32)
/* The door's switch reads and writes the two by these offsets. */
_Static_assert(__builtin_offsetof(HeroCbEntry, c_tib) == 80, "the door's switch reads C's stack fields here");
_Static_assert(__builtin_offsetof(HeroCbEntry, r_tib) == 104, "the door's switch keeps the runtime stack's here");
_Static_assert(__builtin_offsetof(HeroCbEntry, kept) == HERO_CB_WIN_KEPT, "the door's switch names the kept block here");
_Static_assert(HERO_CB_WIN_KEPT % 16 == 0 && HERO_CB_WIN_KEPT_XMM % 16 == 0, "the switch loads xmm6 to xmm15 aligned");
_Static_assert(HERO_CB_WIN_KEPT + HERO_CB_WIN_KEPT_RIP == HERO_CB_WIN_C_RIP &&
                   HERO_CB_WIN_KEPT + HERO_CB_WIN_KEPT_RSP == HERO_CB_WIN_C_RSP,
               "the door's switch reads C's return address and stack pointer here");
_Static_assert(HERO_CB_WIN_KEPT == 128 && HERO_CB_WIN_KEPT_XMM == 64,
               "the stub writes rbx at 128, rsi, rdi and r12 to r15 from 144 and xmm6 to xmm15 from 192 in "
               "the entry");
#endif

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
#if defined(_WIN32)
    uintptr_t r_back;          /* the runtime stack pointer its switch left: a callback nested under it begins below */
    unsigned char r_regs[224]; /* the registers the runtime's code keeps, xmm6 to xmm15 then rbx, rbp, rsi, rdi and
                                * r12 to r15, while its C call runs with C's */
#endif
#if defined(HERO_CB_ASAN)
    void *fake_r;
#endif
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
    uint64_t mask; /* the signals the thread held before its switches were told (`hero_cb_sigs`) */
#endif
#if !defined(_WIN32)
    /* where a jump made from inside its C call left that call for another stack, the jump's own frame: the call's
     * frames `[left_at, c_top)` wait there to be switched back into (`hero_cb_left_for`); 0 while the call runs */
    uintptr_t left_at;
#endif
} HeroCbDoor;
_Static_assert(sizeof(HeroCbDoor) <= sizeof(HeroCbDoorSpace), "a door's record fits the space its door gives it");
/* The bound of a walk of entries is the doors' (`hero_cb_most`): every entry lies on a runtime stack too. */
_Static_assert(sizeof(HeroCbEntry) >= sizeof(HeroCbDoorSpace), "an entry takes at least a door's space");
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
_Static_assert(__builtin_offsetof(HeroCbDoor, mask) == HERO_CB_DOOR_MASK, "the door's switch reads its mask here");
#endif
_Static_assert(__builtin_offsetof(HeroCbDoor, owner) == 0, "the door's switch reads its entry here");
_Static_assert(__builtin_offsetof(HeroCbDoor, occupant) == HERO_CB_DOOR_OCCUPANT, "a door's return asks it here");
#if defined(_WIN32)
_Static_assert(__builtin_offsetof(HeroCbDoor, rec_at) == 32, "the door's switch reads its record here");
_Static_assert(__builtin_offsetof(HeroCbDoor, r_back) == 56, "the door's switch keeps the runtime stack pointer here");
_Static_assert(__builtin_offsetof(HeroCbDoor, r_regs) == 64, "the door's switch keeps the runtime's registers here");
#endif

/* A JUMP'S HOOK AT WORK ON THE THREAD'S DECISION STACK (`hero_cb_hook_run`,
 * defect d-lane-r29measure-3): the switch's frame record on the stack the
 * jump was made on, which the switch writes (`hero_cb_hook_switch`), the work
 * and its argument, the hold it keeps until the jump stands on its landing,
 * and under the sanitizer that stack's range as the sanitizer knew it, kept
 * while the work runs. Those fields stand where the hook is built, not on
 * Windows, whose C library has no `sigset_t` and no jump's hook (push 5's CI,
 * Windows, the runtime sanitised). */
typedef struct HeroCbHook {
    uintptr_t rec;
    void (*fn)(void *);
    void *arg;
#if !defined(_WIN32)
    /* the signals a held hook held, and under the sanitizer those held from C's stack told again, until the stack
     * pointer stands on the stack the jump lands on (`hero_cb_hook_unmask`), in every build since defect 3248 */
    sigset_t mask;
    bool masked;
#endif
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
    const void *c_bottom;
    size_t c_size;
    bool told;
    /* the signals held from C's stack, before the switch, until the decision stack is told */
    sigset_t mask_in;
    /* made while a handler stands or from the alternate stack: none let in on the decision stack, the hold kept
     * until the jump stands on its landing (`hero_cb_hook_run`) */
    bool held;
#endif
} HeroCbHook;

/* A stack carved above a door's C call whose frames a jump left (`hero_cb_park`). */
typedef struct HeroCbParked {
    uintptr_t lo;
    uintptr_t hi;
    uintptr_t rec[2];
} HeroCbParked;

#if !defined(_WIN32)
/* One runtime stack a thread mapped, `[lo, hi)` (`HeroCbSpans`, defect 3312). */
typedef struct HeroCbSpan {
    uintptr_t lo;
    uintptr_t hi;
} HeroCbSpan;
/* A version of the runtime stacks a thread mapped and has not unmapped, in a
 * mapping of `bytes` of its own: `used` spans in `at`, ascending and disjoint,
 * room for `cap`, which never changes; `older` links a version outgrown, kept
 * until the thread's end finds no stack of its mapped, or until somebody waited
 * for it (`hero_cb_spans_room`). */
typedef struct HeroCbSpans {
    uint32_t used;
    uint32_t cap;
    size_t bytes;
    struct HeroCbSpans *older;
    HeroCbSpan at[];
} HeroCbSpans;
#endif

typedef struct HeroCbThread {
    HeroCbDoor *newest;
    HeroCbStack *spares;
    int spare_count;
    HeroCbStack *retired; /* free past the spares, unmapped once the thread stands on none of them */
    uintptr_t in_place; /* the stack pointer this thread's own function is called from, 0 for none (defect 3502) */
    int64_t held; /* stacks this thread mapped and holds, spares included */
    HeroCbStack *mine; /* those stacks */
    HeroCbStack *first; /* the first of them, its own, outside the room's count while the thread lives (defect 3505) */
    uintptr_t decide_top; /* this thread's decision stack's top, 0 where it has none */
    size_t decide_size;   /* and its usable bytes (`hero_cb_decide_size`) */
    HeroCbStack *taking;  /* the stack a decision took, until its entry is the thread's current one (`hero_cb_take`) */
#if !defined(__aarch64__)
    void *pending; /* the record of the door opened last, which its switch finds its arguments by (x86-64) */
#endif
    /* This thread's own `hero_cb_current` and, outside Windows, its own stack's record (`parts/sigguard.c`'s
     * `hero_signal_stack`), their addresses taken by the claim (`hero_cb_claimed`; lane costcut, step 238c), so
     * an entry's decision and its end reach both through the record they already hold: on Darwin each
     * thread-local this file names is a call to `_tlv_get_addr`, and a callback's decision made three and its
     * end two. Read only through a thread's own record, which a decision is made on only once the thread is
     * claimed. */
    void **current_at;
#if !defined(_WIN32)
    HeroSignalStack *own;
    /* C's frames a jump left on a stack carved above a running door's C call (`hero_cb_park`, defect
     * d-lane-ci14-triage-3), each `[lo, hi)` until a jump switches back into it, `hi` the record of the frame the
     * stack was carved from (or of its caller) and `rec` the two words that record held then; free where `hi` is
     * 0. The table is `parked_in` until it is full, then a mapping of `parked_cap` slots (`parked`, NULL before),
     * which doubles where every slot holds a stack whose frame still stands (defect d-lane-r29measure-2: a table
     * of 64 forgot the oldest, and a switch back into its fibre gave the callback above it back while its frames
     * stood). Only the first `parked_used` slots are ever written. */
    HeroCbParked parked_in[HERO_CB_PARKED];
    HeroCbParked *parked;
    uint32_t parked_cap;
    uint32_t parked_used;
    /* The hook whose work holds this thread's decision stack (`hero_cb_hook_run`), `hook_space`, or NULL. */
    HeroCbHook hook_space;
    HeroCbHook *hook;
    /* whether an open door may stand left (`HeroCbDoor.left_at`), so a door's opening asks the others */
    bool any_left;
    /* the callback one of whose doors an unwind of C's has just passed over, until it leaves that callback
     * (`hero_cb_door_passed`, defect 3520) */
    const HeroCbEntry *passing;
    /* The runtime stacks this thread mapped and has not unmapped, by address: the version a handler reads
     * (`spans`, NULL before the first), the one the next change writes (`spans_next`), the versions outgrown
     * (`spans_old`, linked by `older`), all given back by `hero_cb_spans_gone`, and how many changes were made
     * (`spans_changes`), by which a read a change overtook reads again (`hero_cb_spans_put`,
     * `hero_cb_mine_of`; defect 3312). */
    HeroCbSpans *spans;
    HeroCbSpans *spans_next;
    HeroCbSpans *spans_old;
    uint64_t spans_changes;
#endif
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
    /* While a jump's hook gives back what the jump abandons (`hero_cb_jumped`, defect d-lane-route-sig2-3):
     * whether the jump is made from where the frames it abandons certainly end (`hero_cb_jump_sure`), the only
     * jump whose fake stacks are destroyed; the fake stack current at the jump; the one of them the abandoned
     * callbacks owned, NULL for none; and the fake stack the stack of C's `[jump_land_lo, jump_land_hi)` the
     * jump lands on had, `jump_land_hi` 0 where the landing is not known. */
    bool jump_sure;
    void *jump_cur;
    void *jump_dead;
    void *jump_land;
    uintptr_t jump_land_lo;
    uintptr_t jump_land_hi;
#endif
} HeroCbThread;

static HERO_THREAD_KEPT(HeroCbThread, hero_cb_thread);

/* WHERE A DECISION FINDS ITS THREAD (defects 3496 and 3527, 2026-12-27): at its
 * decision stack's top, the first of what the runtime keeps for a thread the
 * program owns (`HeroOwn`, `parts/own.c`), so the address the stub enters the
 * stack at is the record's, whatever the system has done meanwhile with the
 * thread's own memory. */
#define HERO_CB_THREAD_ABOVE(top) ((HeroCbThread *)(void *)(top))

#if defined(_WIN32)
/* Windows: the record of the door this thread opened last, read by its
 * switch with no call and no stack (the sequence the stub reads its slot
 * by): while the switch runs on the runtime stack the block names C's, so a
 * frame of a call there could touch the runtime stack's PAGE_GUARD page
 * where the system takes it for no stack's (the switch below). */
__attribute__((used)) static _Thread_local void *hero_cb_pend = NULL;
#elif !defined(__aarch64__)
/* The record of the door this thread opened last: its switch's `arg`, by
 * which the switch tells the registers holding its arguments from those a
 * result's address moved (the door's switch, above). Called on the runtime
 * stack, before the switch moves. */
__attribute__((used, noinline, visibility("hidden"))) void *hero_cb_door_pending(void) { return hero_cb_thread.pending; }
#endif

/* Every runtime stack mapped, for the guard's handler: `[lo, hi)`, zero where
 * free. Written by the thread that maps or unmaps, read inside a signal and by
 * other threads, at any instant, while it grows too: no part is ever moved,
 * copied or unmapped, and one added is mapped whole, zeroed, before the one
 * atomic store that names it after the last (`hero_cb_register`), so a reader
 * finds the parts it knew where they were, and the new one empty or not yet. */
static HeroCbRegistry hero_cb_registry;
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
 * the threads' own and not the room's, and so is one stack for callbacks each
 * (below). `hero_cb_room_bytes` is what the
 * stacks hold of the room now, which the room's abort names wherever it is
 * not 0 (`parts/frame.c`, `hero_frame_exhausted`).
 *
 * AND WHILE A CALLBACK WAITS IN C, WHAT IT HOLDS, NOT WHAT IT COULD (defect
 * 3474, 2026-12-25). C may leave a callback inside a call it made for good, by
 * a jump this runtime cannot place, and until then each held 8 MiB of the room
 * on a thread's own stack, so the 128th was refused, where it held two or
 * three pages of memory: 400 such jumps, which v0.6.0 ran, stopped, and so did
 * 200 coroutines waiting at once, a correct program. So when the room is full
 * every stack whose callbacks all wait in C gives the system back the pages
 * below the deepest of them and is counted without those
 * (`hero_cb_count_anew`), and it is counted whole again before a callback runs
 * on it, C's call returned, one nested on it called, or the stack taken anew
 * (`hero_cb_whole_again`): so the room bounds the memory these stacks hold at
 * every instant, as it did. No guess is made of which callbacks C left: C may
 * return into any. A program the room was never full for does none of it, and
 * is refused nothing it was not refused before, since a stack counts at most
 * what it did.
 *
 * ONE STACK A THREAD IS THE THREAD'S OWN, AND NOT COUNTED (defect 3505,
 * 2026-12-25; the coordinator's ruling), as the stack the thread runs on is
 * not: the first it maps (`HeroCbThread.first`), whether a callback stands on it
 * or none does. The room bounds what a program piles up by callbacks inside
 * callbacks and callbacks left, and one stack a thread is bounded by the
 * threads, which the system bounds. Counted, 127 threads alive that had each
 * called back once filled the room with no callback standing, and on Windows,
 * where a thread of `spawn`'s has 64 MiB and so has its callbacks' stack, 15
 * did. Where C leaves the callback on it by a jump nobody hears it stays the
 * thread's own, and the next counts; once the thread is gone it is counted like the
 * others it leaves (`hero_cb_away`).
 *
 * WHAT ELSE STANDS IDLE COUNTS UNTIL THE ROOM IS FULL, then not. A thread keeps
 * the stacks of its ended callbacks, one for each size C's stack left them, and
 * can give them back only as it calls back again or ends. So a thread that
 * finds the room full takes every idle stack of the program out of the count
 * (`hero_cb_idle_uncounted`), and a thread that takes such a one again for a
 * callback counts it first, or is refused as for a new one
 * (`hero_cb_count_again`). It stays mapped and its own thread's: nothing but its
 * bytes in the count is another thread's to touch, by one compare-and-swap of
 * its word, so no step of either can leave the other a stack that is gone. What
 * idle stacks hold outside the count is four a thread at most, and those its
 * coroutines ended since it last called back.
 *
 * WHAT THE COUNT HOLDS AT EVERY STEP (`hero_frame_held`): the bytes of every
 * stack a callback stands on but one a thread, of every value and of every
 * lend, and it is never past the room, but by what a thread left as it ended,
 * after which no ask fits until that much is given back. It may hold more than
 * they do, never less: a stack's bytes before it is mapped and after it is
 * unmapped, an idle one's, and one taken again whose bytes the thread that
 * uncounted it has not taken out yet, counted twice for that moment. An ask
 * that does not fit adds nothing (`hero_frame_room_try`), and one is refused
 * only once no such moment can be the reason: `hero_cb_room_among`.
 *
 * `hero_cb_whole_bytes` is every stack mapped at its whole size, which bounds
 * the walks of the records on them (`hero_cb_most`) whatever they are counted
 * at. */
static _Atomic size_t hero_cb_room_bytes = 0;
static _Atomic int64_t hero_cb_stacks_counted = 0;
static _Atomic size_t hero_cb_whole_bytes = 0;

static size_t hero_cb_room_held(void) { return atomic_load_explicit(&hero_cb_room_bytes, memory_order_relaxed); }
static int64_t hero_cb_room_stacks(void) { return atomic_load_explicit(&hero_cb_stacks_counted, memory_order_relaxed); }

/* The callbacks unreturned and the stacks' part, in panel 263's R13 words,
 * then the buffers lent to C and the large values, each where it holds
 * bytes, and the stack that asked for `asked` (`parts/frame.c`'s
 * `hero_frame_room_parts`, defect 3056): until then a stack refused while
 * lends held the room named the stacks alone, and said *while 0 callbacks C
 * called have not returned, 0 stacks this runtime gave callbacks holding 0
 * bytes of it* where none did, which `hero_frame_exhausted` never says.
 *
 * AND WHERE CALLBACKS HOLD IT, NO STACK IS SAID TO BE EXHAUSTED (defect 3474):
 * none is. The words were *stack exhausted* of a program whose stacks stood
 * almost empty, C having left thousands of callbacks by a jump of its own
 * instructions, and a reader went looking for a recursion. They say how many
 * have not returned, what their stacks hold, and which of C's jumps leave one
 * behind, the one thing the reader can change. */
#define HERO_CB_LEFT_WORDS                                                                                        \
    ". A callback waiting inside C holds its stack, and so does one C left for good where this runtime cannot "   \
    "tell: by a jump of C's own instructions, by a jump with C between the call and its jump that keeps no "      \
    "frame records and carries no unwind tables, or in a coroutine C never resumes"

/* `, while N callbacks C called have not returned, S stacks this runtime gave
 * callbacks holding B bytes`, either half where there is any. */
static void hero_cb_left_words(char *out, size_t size, int64_t left, const char *of) {
    size_t held = hero_cb_room_held();
    int64_t stacks = hero_cb_room_stacks();
    size_t at = 0;
    out[0] = '\0';
    if (left > 0) {
        int put = snprintf(out, size, ", while %lld callback%s C called %s not returned", (long long)left,
                           left == 1 ? "" : "s", left == 1 ? "has" : "have");
        if (put > 0) at = (size_t)put < size ? (size_t)put : size - 1;
    }
    if (held > 0) {
        snprintf(out + at, size - at, ", %lld stack%s this runtime gave callbacks holding %llu bytes%s",
                 (long long)stacks, stacks == 1 ? "" : "s", (unsigned long long)held, of);
    }
}

static _Noreturn void hero_cb_room_full(size_t asked) {
    int64_t left = hero_callbacks_unfinished();
    char tail[256];
    hero_cb_left_words(tail, sizeof tail, left, " of it");
    char parts[256];
    hero_frame_room_parts(parts, sizeof parts, HERO_ROOM_ASK_STACK, asked);
    const char *const said[] = {left > 0 ? "panic: no room for the stack of a callback: what large values, buffers "
                                           "lent to C and the stacks this runtime gives callbacks C calls share is "
                                           "full, 1 GiB for the whole program"
                                         : "panic: stack exhausted: the room large values, buffers lent to C and the "
                                           "stacks this runtime gives callbacks C calls take is full, 1 GiB for the "
                                           "whole program",
                                tail, parts, left > 0 ? HERO_CB_LEFT_WORDS : ""};
    hero_signal_stop(said, sizeof said / sizeof said[0]);
}

/* And where the system refuses the stack before the room is full: a program
 * whose C leaves callbacks for ever meets Linux's bound on the mappings of a
 * process first (`vm.max_map_count`, 65,530 by default), and is told the same
 * two facts. */
static _Noreturn void hero_cb_no_stack(const char *why) {
    int64_t left = hero_callbacks_unfinished();
    char tail[256];
    hero_cb_left_words(tail, sizeof tail, left, "");
    const char *const said[] = {"panic: a callback C called could not be given a stack: ", why, tail,
                                left > 0 ? HERO_CB_LEFT_WORDS : ""};
    hero_signal_stop(said, sizeof said / sizeof said[0]);
}

/* A stack's bytes, which the room already holds, said to be a stack's in the
 * room's words; and a stack's bytes taken out of the room. */
static void hero_cb_count_in(const HeroCbStack *s) {
    atomic_fetch_add_explicit(&hero_cb_room_bytes, s->counted, memory_order_relaxed);
    atomic_fetch_add_explicit(&hero_cb_stacks_counted, 1, memory_order_relaxed);
}
static void hero_cb_count_out(size_t counted) {
    atomic_fetch_sub_explicit(&hero_cb_room_bytes, counted, memory_order_relaxed);
    atomic_fetch_sub_explicit(&hero_cb_stacks_counted, 1, memory_order_relaxed);
    hero_frame_room_free(counted);
}

/* EVERY WALK OF THESE LISTS ENDS (lane route-sig's question, lane route-sig2).
 * The thread's lists are walked by the hook a jump runs (`hero_cb_jumped`)
 * with every signal but a fault's held, by a door's end and a decision with
 * every signal held under the sanitizer, and by an entry's end: the open doors
 * by `older`, the spare and the retired stacks by `next_spare`, the doors a
 * landing passes over by their entries' `under`. A list a defect left in a
 * cycle made such a walk spin for ever, deaf to SIGTERM and to every signal it
 * held, which `timeout` without `-k` then waited out (the shape lane route-sig
 * suspected of `nest-CA`'s 7 h 37 min). So each walk counts its steps against
 * what the records can hold, read when it begins: an open door's record lies
 * in its door's frame on a runtime stack (`hero_cb_door_open` links no other),
 * and every runtime stack's bytes are counted whole while it is mapped
 * (`hero_cb_whole_bytes`), so the
 * thread's open doors are at most those bytes over a door's space; a spare or a
 * retired stack is a stack mapped, counted in `hero_cb_stacks_mapped`. A walk
 * past its bound has met a record twice, and stops the program in words that
 * name the walk, through the one stop every refusal of a signal ends by: never
 * a hang. The walks bounded by construction stay as they were: the frame
 * records climbed upward inside one range (`hero_cb_reached_in`,
 * `hero_cb_from`, `hero_cb_park`) and the doors an unwind crosses by, kept to
 * a fixed count past which it unwinds nothing (`HERO_CB_CROSSINGS`); an
 * abort's own walk across the stacks (`hero_cb_walk_crosses`) ends at its
 * bound and crosses nothing more, since the program is already stopping. No
 * walk that asks which door C runs under asks the newest few: until defect
 * 3453 two did, the newest 16 (`hero_cb_door_of`). */
#define HERO_CB_WALK_DOORS 1
#define HERO_CB_WALK_STACKS 2
static uint64_t hero_cb_most(int kind) {
    if (kind == HERO_CB_WALK_STACKS) return (uint64_t)atomic_load_explicit(&hero_cb_stacks_mapped, memory_order_relaxed);
    return (uint64_t)(atomic_load_explicit(&hero_cb_whole_bytes, memory_order_relaxed) / sizeof(HeroCbDoorSpace));
}

static _Noreturn void hero_cb_walked_past(const char *what, int kind, uint64_t most) {
    char count[25];
    count[hero_calls_decimal(most, count)] = '\0';
    const char *const said[] = {"panic: internal error: this runtime's walk of ", what, " went past the ", count,
                                kind == HERO_CB_WALK_STACKS
                                    ? " stacks it has mapped for callbacks C called: the list meets itself, and "
                                      "the walk, made with signals held, would never have ended"
                                    : " open doors the stacks it gave callbacks C called can hold: the list meets "
                                      "itself, and the walk, made with signals held, would never have ended"};
    hero_signal_stop(said, sizeof said / sizeof said[0]);
}

/* One step of a walk of `what` that began with bound `most`, counted in `*steps`. */
#define HERO_CB_STEP(steps, most, what, kind)                                                                     \
    do {                                                                                                          \
        if (++(steps) > (most)) hero_cb_walked_past((what), (kind), (most));                                      \
    } while (0)

/* EVERY STACK HAS A SLOT (defect 3474). There were 8,192, and a stack mapped
 * past them stood in none, so a callback that ran out of it was not told so.
 * That took stacks of 64 KiB (13,107 of them on this Mac, `held.hero`'s
 * coroutines) until a waiting stack was counted by what it holds; now any
 * program that keeps enough of them. Stopping there would refuse such a
 * program, so the registry grows by a part of as many slots, mapped once and
 * kept. Called with every signal but a fault's held, as the stack is mapped. */
static void hero_cb_register(HeroCbStack *s) {
    HeroCbRegistry *r = &hero_cb_registry;
    for (;;) {
        if (atomic_load_explicit(&r->used, memory_order_relaxed) < HERO_CB_REGISTRY) {
            for (int i = 0; i < HERO_CB_REGISTRY; i += 1) {
                uintptr_t none = 0;
                if (atomic_compare_exchange_strong(&r->at[i].lo, &none, s->lo)) {
                    atomic_store(&r->at[i].hi, s->hi);
                    atomic_fetch_add_explicit(&r->used, 1, memory_order_relaxed);
                    s->part = r;
                    s->slot = &r->at[i];
                    s->place = &r->place[i];
                    return;
                }
            }
        }
        HeroCbRegistry *more = atomic_load(&r->more);
        if (more == NULL) {
#if defined(_WIN32)
            void *made = VirtualAlloc(NULL, sizeof(HeroCbRegistry), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
#else
            void *made = mmap(NULL, sizeof(HeroCbRegistry), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
            if (made == MAP_FAILED) made = NULL;
#endif
            if (made == NULL) hero_cb_no_stack("the system mapped no memory for the record of it");
            if (atomic_compare_exchange_strong(&r->more, &more, (HeroCbRegistry *)made)) {
                more = (HeroCbRegistry *)made;
            } else {
                /* another thread's came first */
#if defined(_WIN32)
                VirtualFree(made, 0, MEM_RELEASE);
#else
                munmap(made, sizeof(HeroCbRegistry));
#endif
            }
        }
        r = more;
    }
}

static void hero_cb_unregister(HeroCbStack *s) {
    atomic_store(&s->place->state, HERO_CB_STANDS); /* as the next stack in the slot must find it */
    atomic_store(&s->slot->hi, 0);
    atomic_store(&s->slot->lo, 0);
    atomic_fetch_sub_explicit(&s->part->used, 1, memory_order_relaxed);
}

#if !defined(_WIN32)
/* THE RUNTIME STACKS THIS THREAD MAPPED, BY ADDRESS, for the guard of a nest
 * of signal handlers (`hero_cb_mine_of`, `parts/signest.c`; defect 3312). A
 * handler entered inside another asks which stack its wrapper's frame stands
 * on, and until this record it asked the registry above, its 8,192 slots read
 * one by one however few were in use: under MemorySanitizer at -O0 that read
 * took 373 to 405 microseconds of the 390 to 425 a nested wrapper held every
 * signal (the first lane's probe in the amd64 container, timed beside a
 * build), so a watchdog's alarm every 100 microseconds, `SA_NODEFER`, was
 * taken at each hold's end as one level more, and the guard refused a nest its
 * own cost had made before the program's handler ever ran
 * (`run/fixedbugs-a-watchdog-on-main-beside-...`, 3 runs of 3).
 *
 * A thread stands only on runtime stacks it mapped itself: a decision takes
 * the thread's own spares or maps one, and a callback resumed on another
 * thread is refused at its first act (`hero_cb_moved`). So the thread's own
 * record of them, sorted, answers by halves, at most 32 reads; and it holds
 * the stacks no other record of the thread names while the thread stands on
 * them: one whose callback a jump suspended through a save point and a later
 * jump resumed, no callback current; one given back to the spares or the
 * retired list as its entry ends, before the stub leaves it.
 *
 * WHOLE AT EVERY INSTRUCTION A HANDLER MAY READ IT. Changed by the thread
 * alone, as it maps a stack and as it unmaps its retired ones, each with
 * every signal but a fault's held (`hero_cb_take`, `hero_cb_unmap_retired`),
 * and in two versions: the next is written whole while the one a handler
 * reads stands, then becomes it by one store, so a handler taken anywhere, a
 * fault's among them, reads a whole version from before the change or after
 * it. The one read that can outlive a change is the guard's, held but for a
 * fault, which a process may send itself: a fault's handler calling back into
 * Heroes may map a stack twice and so write again the version that read
 * stands in, and the count of changes, read before and after, tells the read
 * to begin again (`HERO_CB_SPANS_TRIES`). A version outgrown is kept until the
 * thread ends, never unmapped while such a read may be under way in it, and a
 * version's `cap` never changes, so no index a read takes leaves its mapping.
 * Sixteen bytes a stack, not counted against the room. */

/* How many times a read of the record begins again where changes overtook
 * it, each a fault sent to this thread whose handler mapped two stacks: past
 * them the read answers none, and the guard lets that level in unmeasured
 * rather than wait on signals it cannot hold. */
#define HERO_CB_SPANS_TRIES 4

/* The first span of the `n` in `v` starting above `at`: `n` where none does. */
static uint32_t hero_cb_spans_above(const HeroCbSpans *v, uint32_t n, uintptr_t at) {
    uint32_t a = 0, b = n;
    while (a < b) {
        uint32_t m = a + (b - a) / 2;
        if (v->at[m].lo <= at) {
            a = m + 1;
        } else {
            b = m;
        }
    }
    return a;
}

/* The version the next change writes, with room for `want` spans: a new
 * mapping twice that where the one kept is smaller, the one outgrown kept. A
 * system that maps none refuses, in words, before a stack the guard could not
 * find is used. */
static HeroCbSpans *hero_cb_spans_room(HeroCbThread *t, uint32_t want) {
    HeroCbSpans *next = t->spans_next;
    if (next != NULL && next->cap >= want) return next;
    size_t page = hero_page_size();
    size_t bytes = (sizeof(HeroCbSpans) + 2 * (size_t)want * sizeof(HeroCbSpan) + page - 1) & ~(page - 1);
    void *map = mmap(NULL, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (map == MAP_FAILED) {
        hero_cb_refuse("a callback C called could not be given a stack: the system mapped no memory for this "
                       "thread's record of the stacks it holds, by which a signal's handler finds the stack it "
                       "stands on");
    }
    HeroCbSpans *grown = (HeroCbSpans *)map;
    grown->used = 0;
    grown->cap = (uint32_t)((bytes - sizeof(HeroCbSpans)) / sizeof(HeroCbSpan));
    grown->bytes = bytes;
    grown->older = NULL;
    if (next != NULL) {
        next->older = t->spans_old;
        t->spans_old = next;
    }
    t->spans_next = grown;
    return grown;
}

/* `next`, written whole, made the version a handler reads; the one it was
 * becomes the next to write. */
static void hero_cb_spans_put(HeroCbThread *t, HeroCbSpans *next) {
    HeroCbSpans *was = t->spans;
    atomic_signal_fence(memory_order_seq_cst);
    t->spans = next;
    t->spans_changes += 1;
    atomic_signal_fence(memory_order_seq_cst);
    t->spans_next = was;
}

/* `[lo, hi)`, a stack this thread just mapped, added in its place
 * (`hero_cb_map`, inside `hero_cb_take`'s hold). */
static void hero_cb_spans_add(HeroCbThread *t, uintptr_t lo, uintptr_t hi) {
    const HeroCbSpans *live = t->spans;
    uint32_t n = live != NULL ? live->used : 0;
    HeroCbSpans *next = hero_cb_spans_room(t, n + 1);
    uint32_t at = live != NULL ? hero_cb_spans_above(live, n, lo) : 0;
    if (at > 0) memcpy(next->at, live->at, (size_t)at * sizeof(HeroCbSpan));
    next->at[at].lo = lo;
    next->at[at].hi = hi;
    if (n > at) memcpy(next->at + at + 1, live->at + at, (size_t)(n - at) * sizeof(HeroCbSpan));
    next->used = n + 1;
    hero_cb_spans_put(t, next);
}

/* Every stack of this thread's retired list taken out at once, before the
 * list is unmapped (`hero_cb_unmap_retired`, inside its hold): one copy and
 * one pass whatever their number, where one change each would copy the whole
 * record once a stack. */
static void hero_cb_spans_drop_retired(HeroCbThread *t) {
    const HeroCbSpans *live = t->spans;
    if (live == NULL || t->retired == NULL) return;
    uint32_t n = live->used;
    HeroCbSpans *next = hero_cb_spans_room(t, n);
    if (n > 0) memcpy(next->at, live->at, (size_t)n * sizeof(HeroCbSpan));
    uint64_t most = hero_cb_most(HERO_CB_WALK_STACKS), steps = 0;
    for (const HeroCbStack *s = t->retired; s != NULL; s = s->next_spare) {
        HERO_CB_STEP(steps, most, "this thread's stacks waiting to be unmapped", HERO_CB_WALK_STACKS);
        uint32_t at = hero_cb_spans_above(next, n, s->lo);
        if (at > 0 && next->at[at - 1].lo == s->lo) next->at[at - 1].hi = 0;
    }
    uint32_t kept = 0;
    for (uint32_t i = 0; i < n; i += 1) {
        if (next->at[i].hi != 0) next->at[kept++] = next->at[i];
    }
    next->used = kept;
    hero_cb_spans_put(t, next);
}

/* And every version given back, as a thread with no stack left ends
 * (`hero_cb_thread_leave`) or once it is gone (`hero_cb_away`), the signals held
 * both times and the record named by none first. A stack mapped after
 * that, by what a key's destructor calls back, begins a record anew. */
static void hero_cb_spans_gone(HeroCbThread *t) {
    HeroCbSpans *live = t->spans, *next = t->spans_next, *old = t->spans_old;
    t->spans = NULL;
    t->spans_changes += 1;
    atomic_signal_fence(memory_order_seq_cst);
    t->spans_next = NULL;
    t->spans_old = NULL;
    if (live != NULL) munmap(live, live->bytes);
    if (next != NULL) munmap(next, next->bytes);
    while (old != NULL) {
        HeroCbSpans *older = old->older;
        munmap(old, old->bytes);
        old = older;
    }
}
#endif

/* THE PAGE'S SIZE is the runtime's one reading of it, `hero_page_size`
 * (`parts/page.c`, defect 3108), asked once for the process as panel 263's
 * R13 item 7 asked it here: until 2026-12-05 this file kept its own, cast
 * from `sysconf` unchecked, and a Darwin sandbox refusing `sysctl` reads made
 * it `SIZE_MAX`, every program ending before `main` with *could not be given
 * the stack its callbacks are decided on*. */

/* The usable bytes a callback entered on C's range `[lo, hi)` takes (`known`
 * false where no range is known), rounded up to a page only where a stack is
 * mapped for them (`hero_cb_map`; lane costcut, step 238b): every stack is
 * mapped at a whole number of pages, so a spare holds at least these bytes
 * exactly where it holds them rounded, and an entry a spare serves reads the
 * page's size for nothing. */
static size_t hero_cb_size_wanted(bool known, uintptr_t lo, uintptr_t here) {
    size_t want = HERO_CB_SIZE_UNSEEN;
    if (known) {
        want = here > lo ? here - lo : 0;
        if (want < HERO_CB_SIZE_FLOOR) want = HERO_CB_SIZE_FLOOR;
    }
    return want;
}

/* WHAT A SIGNAL'S HANDLER MAY FIND HALF DONE, AND A JUMP OUT OF IT GIVES BACK
 * (defect d-lane-sig5-1). A handler runs between any two instructions of this
 * file's own code, and a jump out of it never comes back to finish what it
 * found begun, so each record a jump's hook reads (`hero_cb_jumped`) is
 * changed in an order that leaves it whole at every instruction: what a record
 * names is written before the one store that makes it the thread's (the door
 * linked, the entry made current, the stack named taken), the compiler held to
 * that order by a signal fence; a stack is given back before its entry stops
 * being current, and giving back what is already given changes nothing; and
 * the two changes that make system calls, a stack mapped and the retired ones
 * unmapped, are made with every signal but a fault's held, being rare. */
#define HERO_CB_ORDER() atomic_signal_fence(memory_order_seq_cst)
#if !defined(_WIN32)
static void hero_cb_hold_all(sigset_t *was) {
#if defined(HERO_CB_DEFERS)
    /* Darwin: a window of deferral, never the mask (the block above `HeroCbHeld`). */
    if (hero_cb_held_open((uint32_t *)was)) return;
#endif
    sigset_t every;
    sigfillset(&every);
    sigdelset(&every, SIGSEGV);
    sigdelset(&every, SIGBUS);
    sigdelset(&every, SIGILL);
    sigdelset(&every, SIGFPE);
    sigdelset(&every, SIGTRAP);
    pthread_sigmask(SIG_SETMASK, &every, was);
}

/* And given back: on Darwin the window closed first, a signal deferred inside
 * it then taken here, or at the close of a window standing around it. */
static void hero_cb_let_all(const sigset_t *was) {
#if defined(HERO_CB_DEFERS)
    hero_cb_held_close();
#endif
    pthread_sigmask(SIG_SETMASK, was, NULL);
}
#endif

/* THE LOWEST BYTE OF ITS RUNTIME STACK A CALLBACK WAITING IN C KEEPS: what the
 * door's switch keeps there, below the record that is the door's identity
 * (`HERO_CB_DOOR_BELOW`), or on Windows, where the identity is a place on C's
 * stack, the stack pointer the switch left. Below it the stack is free while C
 * runs: a callback nested under the door begins there. */
static uintptr_t hero_cb_door_keeps(const HeroCbDoor *d) {
#if defined(_WIN32)
    return d->r_back;
#else
    return *d->rec_at - HERO_CB_DOOR_BELOW;
#endif
}

/* The bytes of `s` below `low`, a page's first, given back to the system, which
 * hands them out again empty where frames reach them; false where it will not
 * (memory the program locked, say), and the stack goes on counted as it was.
 * Darwin takes them by a mark on the pages, taken off again as the stack is
 * counted whole (`hero_cb_whole_again`), and splits no mapping. On Windows the
 * page at `low` becomes the first of the guard the stack grows by, the rest of
 * it below as under a stack just mapped (`hero_cb_guard_arm`), before what lies
 * below the guard is decommitted. */
static bool hero_cb_pages_away(const HeroCbStack *s, uintptr_t low) {
#if defined(_WIN32)
    MEMORY_BASIC_INFORMATION m;
    if (VirtualQuery((const void *)low, &m, sizeof m) == 0) return false;
    if (m.State != MEM_COMMIT || (m.Protect & PAGE_GUARD) != 0) return true; /* never reached, or its guard already */
    uintptr_t top = low + hero_page_size();
    if (!hero_cb_guard_arm(top)) return false;
    if (!VirtualFree(s->map, top - HERO_CB_WIN_GUARD - (uintptr_t)s->map, MEM_DECOMMIT)) {
        hero_cb_refuse("the system would not take back memory of a stack whose callback waits in C");
    }
    return true;
#elif defined(__APPLE__)
    return madvise((void *)s->lo, low - s->lo, MADV_FREE_REUSABLE) == 0;
#else
    return madvise((void *)s->lo, low - s->lo, MADV_DONTNEED) == 0;
#endif
}

/* EVERY STACK OF THIS THREAD WHOSE CALLBACKS ALL WAIT IN C COUNTED BY WHAT IT
 * HOLDS (defect 3474, the block above `hero_cb_room_bytes`): from the lowest
 * byte its deepest open door keeps, rounded down to a page, to its top. True
 * where the room gained by it. Called with every signal but a fault's held.
 *
 * THE DEEPEST DOOR, NOT THE ONE C RUNS UNDER. A stack may hold several, and
 * those of callbacks C jumped over unheard stand below that one, still linked:
 * counted from the running one, their records came back zero and cut the
 * thread's list of doors in two.
 *
 * A STACK A CALLBACK RUNS ON IS LEFT ALONE. It has no open door, or its deepest
 * door names the callback nested under it that has opened none (`occupant`),
 * whose frames lie below; one a signal interrupted, and whose handler left by
 * a switch, stands the same. So is the stack `at` lies on, the caller's own.
 *
 * AND NOTHING IS DONE WHILE A HANDLER STANDS, nor from the signals' own stack,
 * nor while a door is half open: the handler may have interrupted this file's
 * code opening or closing a door, whose frames lie below a record that reads as
 * a waiting callback's. The room is then full in the words it was. (A handler
 * C installed by the system call itself, on a stack of its own, is one this
 * runtime cannot see: on the callback's stack `at` shows it.)
 *
 * `HERO_CB_TEST_WHOLE` IS THE TESTS': NO PROGRAM IS EVER BUILT WITH IT. Only a
 * copy of the runtime made to be tested may define it, by hand today, and the
 * `runtime` suite refuses it in this one. It leaves every stack counted whole: a
 * program that must give its callbacks' stacks back then stops at the 129th it
 * does not, as it did until this defect, where a program's own runtime now
 * carries thousands. */
#if !defined(_WIN32)
static bool hero_cb_in_handler(void);
static bool hero_cb_on_alt(uintptr_t at);
#else
/* The lowest byte committed of each stack whose pages were given back, in every record that says it. */
static void hero_cb_limits_raised(HeroCbThread *t) {
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    for (HeroCbDoor *d = t->newest; d != NULL; d = d->older) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        HeroCbEntry *e = d->owner;
        if (e->stack->given == 0) continue;
        uintptr_t limit = e->stack->lo + e->stack->given + hero_page_size();
        if (e->r_tib.limit < limit) e->r_tib.limit = limit;
        if (e->stack->tib.limit < limit) e->stack->tib.limit = limit;
    }
}
#endif
__attribute__((noinline)) static bool hero_cb_count_anew(HeroCbThread *t, uintptr_t at) {
#if defined(HERO_CB_TEST_WHOLE)
    (void)at;
    if (t != NULL) return false;
#endif
    if (t->newest == NULL) return false;
#if !defined(_WIN32)
    if (hero_cb_in_handler() || hero_cb_on_alt(at)) return false;
#endif
    size_t page = hero_page_size();
    HeroCbStack *found = NULL;
    bool half = false, gained = false;
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    for (HeroCbDoor *d = t->newest; d != NULL; d = d->older) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        HeroCbStack *s = d->owner->stack;
        if (*d->rec_at == (uintptr_t)d) half = true;
        if (s == t->first) continue;   /* in no count */
        if (s->given != 0) continue; /* counted so already, and nothing has run on it since */
        if (s->deepest == NULL) {
            s->next_found = found;
            found = s;
            s->deepest = d;
        } else if (hero_cb_door_keeps(d) < hero_cb_door_keeps(s->deepest)) {
            s->deepest = d;
        }
    }
    while (found != NULL) {
        HeroCbStack *s = found;
        const HeroCbDoor *d = s->deepest;
        found = s->next_found;
        s->next_found = NULL;
        s->deepest = NULL;
        uintptr_t keep = hero_cb_door_keeps(d);
        if (half || d->occupant != NULL || (at >= s->lo && at < s->hi) || keep <= s->lo || keep > s->hi) continue;
        uintptr_t low = keep & ~(uintptr_t)(page - 1);
#if defined(_WIN32)
        /* What the mapping committed at the top stays so (an entry is written there with the block naming another
         * stack, `hero_cb_decide`), and a page of the guard below, its others under `low` uncounted as a fresh
         * stack's are. */
        if (low > s->hi - HERO_CB_WIN_COMMIT) low = s->hi - HERO_CB_WIN_COMMIT;
        low -= page;
#endif
        if (low <= s->lo || !hero_cb_pages_away(s, low)) continue;
        s->given = low - s->lo;
        s->counted -= s->given;
        if (s->deep < keep) s->deep = keep;
        atomic_fetch_sub_explicit(&hero_cb_room_bytes, s->given, memory_order_relaxed);
        hero_frame_room_free(s->given);
        gained = true;
    }
#if defined(_WIN32)
    if (gained) hero_cb_limits_raised(t);
#endif
    return gained;
}

/* THE COUNTED STACKS A THREAD KEEPS FOR CALLBACKS TO COME, GIVEN BACK (defect
 * 3495): the spares and the retired ones, no callback on any of them. An entry
 * unmaps the retired alone, and only an entry did: 280 coroutines waiting inside
 * callbacks, each run to its end in turn, enter none, and the ended ones held the
 * room the waiting ones needed to run on. As the thread ends (`all`) its own
 * uncounted stack goes with them. Asked with signals held; whether any went.
 *
 * NONE THE THREAD STANDS ON: a stack is given at its entry's end, on that very
 * stack (`hero_cb_give`), and a handler may have come between that and the way
 * off it. So nothing is done while a handler stands, nor on the signals' own
 * stack, nor where `at`, or this frame, lies on one of them. */
static void hero_cb_unmap_retired(HeroCbThread *t);
static bool hero_cb_idle_away(HeroCbThread *t, uintptr_t at, bool all) {
    if (t->spares == NULL && t->retired == NULL) return false;
#if !defined(_WIN32)
    if (hero_cb_in_handler() || hero_cb_on_alt(at)) return false;
#endif
    uintptr_t here = (uintptr_t)__builtin_frame_address(0);
    uint64_t most = hero_cb_most(HERO_CB_WALK_STACKS), steps = 0;
    for (int kept = 0; kept < 2; kept += 1) {
        for (const HeroCbStack *k = kept == 0 ? t->spares : t->retired; k != NULL; k = k->next_spare) {
            HERO_CB_STEP(steps, most, "this thread's idle stacks", HERO_CB_WALK_STACKS);
            if ((at >= k->lo && at < k->hi) || (here >= k->lo && here < k->hi)) return false;
        }
    }
    HeroCbStack *kept = NULL;
    while (t->spares != NULL) {
        HeroCbStack *s = t->spares;
        t->spares = s->next_spare;
        t->spare_count -= 1;
        if (s == t->first && !all) {
            kept = s;
            continue;
        }
        s->next_spare = t->retired;
        t->retired = s;
    }
    if (kept != NULL) {
        kept->next_spare = NULL;
        t->spares = kept;
        t->spare_count = 1;
    }
    if (t->retired == NULL) return false;
    hero_cb_unmap_retired(t);
    return true;
}

/* THE THREADS THAT FIND THE ROOM FULL, ONE AT A TIME: what one takes out of the
 * count no other finds gone and is refused by. No callback waits for it but one
 * that takes a stack again that was taken out of the count, and that only until
 * the thread that took it out is done with its record. */
static hero_aside_mutex hero_cb_full_lock = HERO_ASIDE_LOCK_INIT;
#if !defined(_WIN32)
/* A process forked while another of its threads held it has no thread to drop it
 * (`hero_stack_fork_keep`, `parts/stack.c`). */
static void hero_cb_full_forked(void) {
    static const hero_aside_mutex fresh = HERO_ASIDE_LOCK_INIT;
    memcpy(&hero_cb_full_lock, &fresh, sizeof fresh);
}
#endif
static void hero_cb_full_wait(void) {
    hero_aside_take(&hero_cb_full_lock);
    hero_aside_drop(&hero_cb_full_lock);
}

/* A stack said idle, once its callback has ended or was left; and whether one
 * its thread takes again, or unmaps, is still counted, as it then is until the
 * thread says it idle again. */
static inline void hero_cb_say_idle(const HeroCbStack *s) {
    if (atomic_load_explicit(&s->place->state, memory_order_relaxed) == HERO_CB_STANDS) {
        atomic_store_explicit(&s->place->state, HERO_CB_IDLE, memory_order_release);
    }
}
static inline bool hero_cb_counted_still(const HeroCbStack *s) {
    uint32_t was = HERO_CB_IDLE;
    return atomic_compare_exchange_strong_explicit(&s->place->state, &was, HERO_CB_STANDS, memory_order_acquire,
                                                   memory_order_acquire) ||
           was == HERO_CB_STANDS;
}

/* Every idle stack of the program taken out of the count, the lock held;
 * whether there was one. Its record is read after its word was won and before
 * the lock is dropped, which its thread waits for before it writes the record or
 * unmaps it. */
static bool hero_cb_idle_uncounted(void) {
    bool any = false;
    for (HeroCbRegistry *r = &hero_cb_registry; r != NULL; r = atomic_load(&r->more)) {
        if (atomic_load_explicit(&r->used, memory_order_relaxed) == 0) continue;
        for (int i = 0; i < HERO_CB_REGISTRY; i += 1) {
            uint32_t was = HERO_CB_IDLE;
            if (atomic_load_explicit(&r->place[i].state, memory_order_relaxed) != HERO_CB_IDLE ||
                !atomic_compare_exchange_strong(&r->place[i].state, &was, HERO_CB_AWAY)) {
                continue;
            }
            hero_cb_count_out(((const HeroCbStack *)atomic_load(&r->at[i].hi))->counted);
            any = true;
        }
    }
    return any;
}

/* `bytes` of a room that is full, once it holds nothing it need not, the lock
 * held: the program's idle stacks out of the count, then this thread's waiting
 * ones counted anew. Refused only where, HERO_CB_LOOKS times one after another,
 * neither gained anything and no stack was mapped meanwhile. One look may miss a
 * stack: what it gains another thread may take, end its callback on and leave
 * idle before `bytes` are asked again, and one may be left idle behind the look
 * while another it had still to come to is taken. Refused too after
 * HERO_CB_LOOKS_MOST looks that lost what they gained to other threads: the room
 * was full at each, and a program that goes on starting threads would hold this
 * one here for good. */
#define HERO_CB_LOOKS 64
#define HERO_CB_LOOKS_MOST 4096
static bool hero_cb_room_among(HeroCbThread *t, size_t bytes, uintptr_t at) {
    int still = 0;
    for (int looks = 0; still < HERO_CB_LOOKS && looks < HERO_CB_LOOKS_MOST; looks += 1) {
        int64_t made = atomic_load(&hero_cb_stacks_made);
        bool gained = hero_cb_idle_uncounted();
        if (hero_frame_room_try(bytes)) return true;
        if (hero_cb_count_anew(t, at)) gained = true;
        still = gained || atomic_load(&hero_cb_stacks_made) != made ? 0 : still + 1;
    }
    return false;
}

/* `bytes` of the room for a stack of this thread's, or for a value: where there
 * is not that much, its own idle stacks unmapped, then as above. Signals held;
 * `at` as above. */
static bool hero_cb_room_for(HeroCbThread *t, size_t bytes, uintptr_t at) {
    if (hero_frame_room_try(bytes)) return true;
    if (bytes > HERO_FRAME_ROOM) return false; /* a thread's stack may be larger than the whole room */
    if (hero_cb_idle_away(t, at, false) && hero_frame_room_try(bytes)) return true;
    hero_aside_take(&hero_cb_full_lock);
    bool held = hero_cb_room_among(t, bytes, at);
    hero_aside_drop(&hero_cb_full_lock);
    return held;
}

/* AN IDLE STACK ANOTHER THREAD TOOK OUT OF THE COUNT COUNTED AGAIN, before a
 * callback runs on it, or the program stops here in the room's words; what C's
 * call left in `errno` kept, as below. */
__attribute__((noinline, cold)) static void hero_cb_count_again(HeroCbThread *t, HeroCbStack *s) {
#if defined(_WIN32)
    DWORD last = GetLastError();
#else
    int last = errno;
    sigset_t was;
    hero_cb_hold_all(&was);
#endif
    hero_cb_full_wait();
    if (!hero_cb_room_for(t, s->counted, s->lo)) hero_cb_room_full(s->counted);
    hero_cb_count_in(s);
    atomic_store(&s->place->state, HERO_CB_STANDS);
#if defined(_WIN32)
    SetLastError(last);
#else
    hero_cb_let_all(&was);
    errno = last;
#endif
}

/* A STACK COUNTED BY WHAT IT HOLDS COUNTED WHOLE AGAIN, before a callback runs
 * on it: the room it may need is the room's again, or the program stops here in
 * the room's words. Without this 250 coroutines that waited, ran 60,000 calls
 * deep and waited again held 1,587 MiB, counted at a few pages each (the attack
 * on this design, `co`, this Mac). What C's call left in `errno`, or as
 * Windows's last error, is the program's to read, and is kept. */
__attribute__((noinline, cold)) static void hero_cb_whole_again(HeroCbThread *t, HeroCbStack *s) {
#if defined(_WIN32)
    DWORD last = GetLastError();
#else
    int last = errno;
    sigset_t was;
    hero_cb_hold_all(&was);
#endif
    size_t given = s->given;
    if (s != t->first) { /* in no count, its pages given back as its thread's function ended (`hero_cb_thread_leave`) */
        if (!hero_cb_room_for(t, given, s->lo)) hero_cb_room_full(given);
        atomic_fetch_add_explicit(&hero_cb_room_bytes, given, memory_order_relaxed);
    }
#if defined(__APPLE__)
    (void)madvise((void *)s->lo, given, MADV_FREE_REUSE);
#endif
    s->counted += given;
    s->given = 0;
#if defined(_WIN32)
    SetLastError(last);
#else
    hero_cb_let_all(&was);
    errno = last;
#endif
}

/* `parts/frame.c`'s question where a large value or a lend finds the room full:
 * whether `bytes` of it are held after all. */
__attribute__((noinline, cold)) static bool hero_cb_make_room(size_t bytes) {
    if (atomic_load_explicit(&hero_cb_stacks_mapped, memory_order_relaxed) == 0) return false;
#if !defined(_WIN32)
    sigset_t was;
    hero_cb_hold_all(&was);
#endif
    bool held = hero_cb_room_for(&hero_cb_thread, bytes, (uintptr_t)__builtin_frame_address(0));
#if !defined(_WIN32)
    hero_cb_let_all(&was);
#endif
    return held;
}

__attribute__((noinline)) static HeroCbStack *hero_cb_map(HeroCbThread *t, size_t want, uintptr_t at) {
    size_t page = hero_page_size();
    size_t size = (want + page - 1) & ~(page - 1);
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
    size_t counted = size + page;
    bool own = t->first == NULL; /* the thread's first, in no count */
#if defined(_WIN32)
    /* Reserved whole: the growth below, the usable size, the record's page
     * and the guard above; committed: the stack's top part, the guard the
     * system grows it by below that, and the record's page. */
    size_t whole = HERO_CB_WIN_LOW + size + page + guard;
    if (!own && !hero_cb_room_for(t, counted, at)) hero_cb_room_full(counted);
    char *map = VirtualAlloc(NULL, whole, MEM_RESERVE, PAGE_READWRITE);
    if (map == NULL) {
        if (!own) hero_frame_room_free(counted);
        hero_cb_no_stack("the system reserved no memory for it");
    }
    char *top = map + HERO_CB_WIN_LOW + size;
    size_t first = HERO_CB_WIN_COMMIT < size ? HERO_CB_WIN_COMMIT : size;
    if (VirtualAlloc(top - first, first + page, MEM_COMMIT, PAGE_READWRITE) == NULL ||
        !hero_cb_guard_arm((uintptr_t)(top - first))) {
        VirtualFree(map, 0, MEM_RELEASE);
        if (!own) hero_frame_room_free(counted);
        hero_cb_no_stack("the system committed no memory for it");
    }
    HeroCbStack *s = (HeroCbStack *)top;
    s->map = map;
    s->map_size = whole;
    s->counted = counted;
    s->lo = (uintptr_t)(map + HERO_CB_WIN_LOW);
    s->hi = (uintptr_t)top;
    s->tib.base = (uintptr_t)top;
    s->tib.limit = (uintptr_t)(top - first);
    s->tib.dealloc = (uintptr_t)map;
#else
    size_t whole = guard + size + page + guard; /* the page above holds the stack's own record */
    if (!own && !hero_cb_room_for(t, counted, at)) hero_cb_room_full(counted);
    char *map = mmap(NULL, whole, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (map == MAP_FAILED) {
        if (!own) hero_frame_room_free(counted);
        hero_cb_no_stack("the system mapped no memory for it");
    }
    if (mprotect(map, guard, PROT_NONE) != 0 || mprotect(map + whole - guard, guard, PROT_NONE) != 0) {
        munmap(map, whole);
        if (!own) hero_frame_room_free(counted);
        hero_cb_no_stack("the system placed no guard around it");
    }
    HeroCbStack *s = (HeroCbStack *)(map + whole - guard - page);
    s->map = map;
    s->map_size = whole;
    s->counted = counted;
    s->lo = (uintptr_t)(map + guard);
    s->hi = (uintptr_t)(map + whole - guard - page);
#endif
    atomic_fetch_add_explicit(&hero_cb_whole_bytes, counted, memory_order_relaxed);
    s->given = 0;
    s->next_spare = NULL;
    s->next_found = NULL;
    s->deepest = NULL;
    s->deep = s->hi;
    hero_cb_register(s);
    if (own) {
        t->first = s;
    } else {
        hero_cb_count_in(s);
    }
    s->prev_mine = NULL;
    s->next_mine = t->mine;
    if (t->mine != NULL) t->mine->prev_mine = s;
    t->mine = s;
#if !defined(_WIN32)
    /* And in the thread's own record, by which a nested handler finds it
     * (defect 3312): called only inside `hero_cb_take`'s hold. */
    hero_cb_spans_add(t, s->lo, s->hi);
#endif
    t->held += 1;
    atomic_fetch_add(&hero_cb_stacks_made, 1);
    atomic_fetch_add(&hero_cb_stacks_mapped, 1);
    return s;
}

/* A spare of at least `size` usable bytes, else a new one of `size` rounded
 * up to a page, named
 * the decision's (`HeroCbThread.taking`) before it leaves the spares, so a
 * jump out of the decision from here on gives it back (`hero_cb_taken_back`). */
/* A SPARE OF THE SIZE WANTED, to the page (panel 263's R17): a stack holds
 * the room C's stack gave the callback and no more, so a spare is taken only
 * where it was mapped for that room, rounded to pages as `hero_cb_map`
 * rounds it; the entry then stands less than a page below its top, inside
 * what Windows's mapping committed. A larger spare given to a smaller room
 * would hold its entry there deep below what was committed, or, read by its
 * top, give the callback more room than C did and a nested callback another
 * choice than a fresh stack's. */
static HeroCbStack *hero_cb_take(HeroCbThread *t, size_t size, uintptr_t at) {
    uint64_t most = hero_cb_most(HERO_CB_WALK_STACKS), steps = 0;
    size_t page = hero_page_size();
    size_t fits = (size + page - 1) & ~(page - 1);
    for (HeroCbStack **link = &t->spares; *link != NULL; link = &(*link)->next_spare) {
        HERO_CB_STEP(steps, most, "this thread's spare stacks", HERO_CB_WALK_STACKS);
        HeroCbStack *s = *link;
        if (s->hi - s->lo != fits) continue;
        t->taking = s;
        HERO_CB_ORDER();
        *link = s->next_spare;
        t->spare_count -= 1;
        s->saved = 0;
        if (s != t->first && __builtin_expect(!hero_cb_counted_still(s), 0)) hero_cb_count_again(t, s);
        /* A jump may give back a stack counted by what it held, and as a spare it holds no more. */
        if (__builtin_expect(s->given != 0, 0)) hero_cb_whole_again(t, s);
        return s;
    }
#if !defined(_WIN32)
    sigset_t was;
    hero_cb_hold_all(&was);
#endif
    HeroCbStack *s = hero_cb_map(t, size, at);
    s->saved = 0;
    t->taking = s;
#if !defined(_WIN32)
    hero_cb_let_all(&was);
#endif
    return s;
}

/* A stack given back is kept for the next entry, up to `HERO_CB_SPARES`;
 * one more is RETIRED, never unmapped here: the give is made on that very
 * stack (`hero_cb_left`, a jump's hook on a stack under it), and
 * unmapping it there faulted on the next instruction (lane bpp's first run of
 * the alternation at `-O0`, the guard's handler then faulting in its walk,
 * hung). The next entry unmaps the retired ones from C's stack.
 *
 * **Inlined in its callers** (task 3004): `hero_cb_left` gives the entry's
 * stack back at the end of every callback that took one, and clang had made
 * this a call of its own once its walks were bounded, which a callback paid
 * at `-O2`: by the records, +18 instructions with `hero_cb_left`'s own -9,
 * net +9 on Darwin arm64 (panel 263, the author's word on the cost, again,
 * 2026-12-02). Its four callers are each a callback's end or a jump's. */
__attribute__((always_inline)) static inline void hero_cb_give(HeroCbThread *t, HeroCbStack *s) {
    if (s != t->first) hero_cb_say_idle(s);
    uint64_t most = hero_cb_most(HERO_CB_WALK_STACKS), steps = 0;
    for (const HeroCbStack *k = t->spares; k != NULL; k = k->next_spare) {
        HERO_CB_STEP(steps, most, "this thread's spare stacks", HERO_CB_WALK_STACKS);
        if (k == s) return;
    }
    steps = 0;
    for (const HeroCbStack *k = t->retired; k != NULL; k = k->next_spare) {
        HERO_CB_STEP(steps, most, "this thread's stacks waiting to be unmapped", HERO_CB_WALK_STACKS);
        if (k == s) return;
    }
    if (t->spare_count < HERO_CB_SPARES) {
        s->next_spare = t->spares;
        HERO_CB_ORDER();
        t->spares = s;
        t->spare_count += 1;
        return;
    }
    s->next_spare = t->retired;
    HERO_CB_ORDER();
    t->retired = s;
}

__attribute__((noinline)) static void hero_cb_unmap_retired(HeroCbThread *t) {
#if !defined(_WIN32)
    sigset_t was;
    hero_cb_hold_all(&was);
    /* Out of the thread's own record before any is unmapped (defect 3312). */
    hero_cb_spans_drop_retired(t);
#endif
    uint64_t most = hero_cb_most(HERO_CB_WALK_STACKS), steps = 0;
    while (t->retired != NULL) {
        HERO_CB_STEP(steps, most, "this thread's stacks waiting to be unmapped", HERO_CB_WALK_STACKS);
        HeroCbStack *s = t->retired;
        t->retired = s->next_spare;
        size_t whole = s->map_size;
        size_t counted = s->counted, given = s->given; /* the record lies inside the mapping */
        bool in = false;
        if (s == t->first) {
            t->first = NULL;
        } else {
            in = hero_cb_counted_still(s);
            if (!in) hero_cb_full_wait();
        }
        if (s->next_mine != NULL) s->next_mine->prev_mine = s->prev_mine;
        if (s->prev_mine != NULL) s->prev_mine->next_mine = s->next_mine;
        if (t->mine == s) t->mine = s->next_mine;
        hero_cb_unregister(s);
#if defined(_WIN32)
        (void)whole;
        VirtualFree(s->map, 0, MEM_RELEASE);
#else
        hero_handlers_remade((uintptr_t)s->map, (uintptr_t)s->map + whole); /* one parked on it is over (defect 3539) */
        munmap(s->map, whole);
#endif
        if (in) hero_cb_count_out(counted);
        atomic_fetch_sub_explicit(&hero_cb_whole_bytes, counted + given, memory_order_relaxed);
        t->held -= 1;
        atomic_fetch_sub(&hero_cb_stacks_mapped, 1);
    }
#if !defined(_WIN32)
    hero_cb_let_all(&was);
#endif
}

/* WHETHER A LANDING AT `t` LIES BACK IN THE C CALL THAT ENTERED THE CALLBACK
 * A SIGNAL INTERRUPTED, ACROSS ITS DOOR (panel 264's R1, for
 * `sigentries.c`'s and `rebind_entries.c`'s `back_into`): where the stack
 * pointer the signal interrupted, `int_sp`, lies on the runtime stack the
 * current callback runs on and the landing off it, 1 where the landing lies on
 * C's known stack at or above the lowest byte C had in use when it called the
 * program, for that callback or one it is nested under through a door; -1
 * where none does and C's stack is not known for one of them, or where `t` is
 * route A's bound (`bound`: a frame just below the target's stack pointer,
 * `sigjump_record.c`) and lies on C's known stack below that byte, where the
 * true target may lie at or above it; 0 otherwise, and wherever the signal
 * did not interrupt the current callback's stack. And where the signal
 * interrupted the decision the stub makes on this thread's decision stack,
 * before any callback is current, the call it interrupted is C's into the
 * thunk being decided (`hero_cb_decision_back`). Until route A was asked
 * (panel 264's R5), a watchdog jumping back to C's loop across a door read as
 * a jump elsewhere there, its handler parked and the next callback refused
 * (the sitting's `wd_0` and `wd_1` under route A's simulation).
 * Under route (b'') a callback's frames and the C call that entered it lie on
 * two stacks, so the one-stack question read a watchdog's jump back to C's
 * loop as a jump elsewhere (panel 262's R1 end, `wd_0` and `wd_1`). Plain
 * reads of this thread's own records alone: inside a signal. */
static int hero_cb_decision_back(uintptr_t int_sp, uintptr_t t, bool bound);

__attribute__((unused)) static int hero_cb_back_across(uintptr_t int_sp, uintptr_t t, bool bound) {
    int decided = hero_cb_decision_back(int_sp, t, bound);
    if (decided != -2) return decided;
    const HeroCbEntry *e = (const HeroCbEntry *)hero_cb_current;
    if (e == NULL || e->stack == NULL || int_sp < e->stack->lo || int_sp >= e->stack->hi) return 0;
    if (t >= e->stack->lo && t < e->stack->hi) return 0;
    int unknown = 0;
    for (int depth = 0; e != NULL && depth < 256; depth += 1) {
        if (e->c_hi > e->c_lo) {
            if (t >= e->c_sp && t < e->c_hi) return 1;
            if (bound && t >= e->c_lo && t < e->c_sp) unknown = 1;
        } else {
            unknown = 1;
        }
        e = e->under != NULL ? e->under->owner : NULL;
    }
    return unknown ? -1 : 0;
}

/* Whether `t` lies on the runtime stack of the callback the thread runs or of
 * one it is nested under through a door (`sigentries.c`'s words for a jump it
 * cannot place, panel 264's R5): the chain's own records, never the
 * registry's 8,192 slots, which a jump out of a handler does not read since
 * defect d-lane-sig4-3 (read at every jump, that cost let a watchdog's
 * handlers nest past their stack). */
__attribute__((unused)) static bool hero_cb_chain_holds(uintptr_t t) {
    const HeroCbEntry *e = (const HeroCbEntry *)hero_cb_current;
    for (int depth = 0; e != NULL && depth < 256; depth += 1) {
        if (e->stack != NULL && t > e->stack->lo && t <= e->stack->hi) return true;
        e = e->under != NULL ? e->under->owner : NULL;
    }
    return false;
}

/* The runtime stack holding `at`, its range, for a walk of frames on it (the
 * abort's calls, `parts/calls.c`) and for the stack guard's handler, inside a
 * signal (`parts/stack.c`, `hero_stack_ran_out_of`): atomic loads alone. */
__attribute__((unused)) static bool hero_cb_bounds_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    for (HeroCbRegistry *r = &hero_cb_registry; r != NULL; r = atomic_load(&r->more)) {
        for (int i = 0; i < HERO_CB_REGISTRY; i += 1) {
            uintptr_t l = atomic_load_explicit(&r->at[i].lo, memory_order_relaxed);
            if (l == 0) continue;
            uintptr_t h = atomic_load_explicit(&r->at[i].hi, memory_order_relaxed);
            if (at >= l && at < h) {
                *lo = l;
                *hi = h;
                return true;
            }
        }
    }
    return false;
}

/* This thread's decision stack, where it holds `at`, its range (defect 3293).
 * A signal's handler that interrupts a decision, or that C's `siglongjmp`
 * takes as it gives the mask back, runs there (`hero_cb_decide_size` says why
 * it is as large as the thread's own), so a nest of `SA_NODEFER` handlers grows
 * on it as on any stack, and the floor that stops one (`parts/signest.c`) asks
 * its extent here: the registry above holds only the stacks callbacks run on.
 * Measured in Linux arm64 before this function, the floor in place: 5 runs of
 * 40 of the defect's own reproducer at -O2 and 5 of 40 at -O0 still died by
 * SIGSEGV, every one with its stack pointer inside this stack's mapping and
 * outside every range the floor asked. */
__attribute__((unused)) static bool hero_cb_decide_bounds(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    uintptr_t top = hero_cb_thread.decide_top;
    uintptr_t size = (uintptr_t)hero_cb_thread.decide_size;
    if (top == 0 || size == 0 || size > top || at >= top || at < top - size) return false;
    *lo = top - size;
    *hi = top;
    return true;
}

#if !defined(_WIN32)
/* The runtime stack this thread mapped that holds `at`, its range: the
 * thread's own record of them, by halves (`hero_cb_spans_add`, defect 3312),
 * never the registry's 8,192 slots. A read the count of changes saw move
 * begins again, so the range answered is one a whole version held; the count
 * of spans is held to the version's `cap`, so a read overtaken still indexes
 * inside its mapping. Plain reads of this thread's own record, inside a
 * signal: no lock and no call. */
__attribute__((unused)) static bool hero_cb_mine_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    for (int tries = 0; tries < HERO_CB_SPANS_TRIES; tries += 1) {
        uint64_t changes = hero_cb_thread.spans_changes;
        atomic_signal_fence(memory_order_seq_cst);
        const HeroCbSpans *v = hero_cb_thread.spans;
        bool found = false;
        uintptr_t l = 0, h = 0;
        if (v != NULL) {
            uint32_t n = v->used < v->cap ? v->used : v->cap;
            uint32_t above = hero_cb_spans_above(v, n, at);
            if (above > 0) {
                l = v->at[above - 1].lo;
                h = v->at[above - 1].hi;
                found = at >= l && at < h;
            }
        }
        atomic_signal_fence(memory_order_seq_cst);
        if (hero_cb_thread.spans_changes != changes) continue;
        if (!found) return false;
        *lo = l;
        *hi = h;
        return true;
    }
    return false;
}
#endif

/* THE RANGE OF C'S STACK A WALK MAY READ: the range `makecontext` was handed
 * holding `at` that may hold a coroutine's frames now (a coroutine's, a carved
 * one's), else the thread's own stack where it holds `at`, else none. Every
 * word a walk reads lies between a live frame and the top of the stack it
 * stands on, so it is mapped. A range no switch entered, or whose coroutine
 * ended, is no stack of C's here (lane stalerange): it outlives the memory it
 * names, and asked as known, a callback C called on the thread's own stack
 * where a helper had once carved a coroutine's was given 64 KiB of room for
 * the thread's megabytes, and a door's C call below it was refused as out of
 * room. */
#if defined(_WIN32)
/* WINDOWS: the stack the thread information block named where C called the
 * callback, `c`, as the stub read the block (`HeroCbDecided.c_tib`): the
 * thread's own, or a fibre's, whose bounds `SwitchToFiber` puts there. A
 * block C switched to by hand with the block left naming another is no range
 * known. Asked by the decision alone (lane costcut, step 238f: until then of a
 * copy the decision made in the thread's record first). */
static bool hero_cb_c_range_tib(const HeroCbTib *c, uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    if (c->base > c->dealloc && at >= c->dealloc && at < c->base) {
        *lo = c->dealloc;
        *hi = c->base;
        return true;
    }
    return false;
}
#else
/* `own` is this thread's own stack's record, as a decision reaches it
 * (`HeroCbThread.own`). */
static bool hero_cb_c_range_in(const HeroSignalStack *own, uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
#if defined(HERO_SIG_WRAPS)
    if (hero_sig_live_range(at, lo, hi)) return true;
#elif defined(HERO_SIG_REBIND)
    if (hero_rebind_live_range(at, lo, hi)) return true;
#endif
    if (own->hi > own->lo && at >= own->lo && at < own->hi) {
        *lo = own->lo;
        *hi = own->hi;
        return true;
    }
    return false;
}

static bool hero_cb_c_range(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    return hero_cb_c_range_in(&hero_signal_stack, at, lo, hi);
}
#endif

/* THE OPEN DOOR WHOSE SWITCH'S FRAME RECORD STANDS AT `rec`, among ALL this
 * thread's, NULL where none does (defect 3453, 2026-12-25). The newest 16 were
 * asked until then, as if C ran under one of the last doors opened. C that
 * keeps coroutines runs under any: with 16 waiting, the one resumed stands
 * under the 17th newest or an older one, a `longjmp` it made within its own
 * frames found no door, and `hero_cb_jumped` judged it by the newest, another
 * coroutine's, whose live stack went to the spares and to the next callback
 * (`panic: a null pointer was read through`, 16 and 20 coroutines, right at
 * 15, this Mac at `-O0` and `-O2`). Asked first whether `rec` lies on a
 * runtime stack of this thread's, by halves (`hero_cb_mine_of`), so the doors
 * are walked only for a word that can be such a record. */
__attribute__((unused)) static HeroCbDoor *hero_cb_door_of(HeroCbThread *t, uintptr_t rec) {
#if !defined(_WIN32)
    uintptr_t lo = 0, hi = 0;
    if (!hero_cb_mine_of(rec, &lo, &hi)) return NULL;
#endif
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    for (HeroCbDoor *d = t->newest; d != NULL; d = d->older) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        if (*d->rec_at == rec) return d;
    }
    return NULL;
}

/* THE NESTING QUESTION, BY THE FRAME'S IDENTITY. The frame records above `fp`
 * are climbed inside C's known range, each above the one before, until one
 * links to the frame record of an open door's switch, the newest's or any
 * other's, which stands outside that range: the door the frame stands under.
 * That record is on the runtime's stack, and C's
 * first frame under a door links to it whether or not the C between keeps
 * frame records, since the switch hands C x29 naming it. A walk that leaves
 * the range or goes down answers none, the safe direction: the callback takes
 * a runtime stack of its own. The climb begins at `next`, a frame pointer
 * that must stand above `below`: the first word of a frame record already
 * read, or, where C was handed the trampoline, C's own frame pointer where it
 * called, which stands at or above its stack pointer then (`below` one byte
 * under it), so the climb reads C's chain one step sooner than from a thunk's
 * record, whose first word that same pointer is.
 *
 * Never inlined (lane costcut, step 238a): asked only where a door is open,
 * the array of the doors it asked until defect 3453 made every decision a
 * frame the stack protector guards where the C compiler guards one by default
 * (Darwin's), the guard's word written and checked on every callback C called
 * with no door open; its words are still none of a decision's with none. */
__attribute__((unused, noinline)) static HeroCbDoor *hero_cb_reached_from(HeroCbThread *t, uintptr_t next,
                                                                          uintptr_t below, uintptr_t lo,
                                                                          uintptr_t hi) {
    HeroCbDoor *newest = t->newest;
    if (newest == NULL) return NULL;
    uintptr_t fp = below;
    for (;;) {
        if (*newest->rec_at == next) return newest;
        if (next < lo || next >= hi) return hero_cb_door_of(t, next);
        if (next <= fp || hi - next < 2 * sizeof(uintptr_t) || (next & (sizeof(uintptr_t) - 1)) != 0) return NULL;
        fp = next;
        next = hero_stack_word(fp);
    }
}

/* From the frame record at `fp`, itself inside the range. */
__attribute__((unused)) static HeroCbDoor *hero_cb_reached_in(HeroCbThread *t, uintptr_t fp, uintptr_t lo, uintptr_t hi) {
    if (fp < lo || fp + 2 * sizeof(uintptr_t) > hi || (fp & (sizeof(uintptr_t) - 1)) != 0) return NULL;
    return hero_cb_reached_from(t, hero_stack_word(fp), fp, lo, hi);
}

#if !defined(_WIN32)
/* (Windows asks its own question, `hero_cb_reached_win`, of the range its
 * decision reads from the block, `hero_cb_c_range_tib`.) */
__attribute__((unused)) static HeroCbDoor *hero_cb_reached(HeroCbThread *t, uintptr_t fp, uintptr_t *lo_out,
                                                         uintptr_t *hi_out) {
    if (t->newest == NULL) return NULL;
    uintptr_t lo = 0, hi = 0;
    if (!hero_cb_c_range(fp, &lo, &hi)) return NULL;
    if (lo_out != NULL) *lo_out = lo;
    if (hi_out != NULL) *hi_out = hi;
    return hero_cb_reached_in(t, fp, lo, hi);
}
#endif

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

/* A door unlinked so that a walk by `older` from the newest, the one a jump's
 * hook makes, never meets it half out: the link back to it first, then the
 * one the walk follows. */
static void hero_cb_unlink(HeroCbDoor *d) {
    HeroCbThread *t = d->thread;
    HeroCbDoor *older = d->older;
    HeroCbDoor *newer = d->newer;
    if (older != NULL) older->newer = newer;
    HERO_CB_ORDER();
    if (newer != NULL) newer->older = older;
    else if (t->newest == d) t->newest = older;
    HERO_CB_ORDER();
    d->newer = NULL;
    d->older = NULL;
}

#if defined(_WIN32)
/* THE LOWEST BYTE COMMITTED, KEPT AS THE SYSTEM LOWERS IT (defect 3419,
 * 2026-12-24). The system commits a runtime stack a page at a time as frames
 * reach its PAGE_GUARD page and writes the new lowest byte in the block, once:
 * the page is no guard after. The block is the running stack's alone, so what
 * it said has to be kept as `e` leaves its stack, in the stack's record where
 * `e` took one, and in the entry of the door's caller where `e` was nested on
 * that caller's stack. Until this day the record said the first 64 KiB for
 * ever, and the caller's entry what it had said before the nested callback.
 * The next callback to stand deeper stood below the block's StackLimit on
 * committed pages, no guard left there to say it, and the system, which holds
 * every frame of an exception's dispatch to the block, walked none: a fault
 * 3,000 calls deep, on a stack used 10,000 deep before, ended 0xC0000005 with
 * nothing said and `hero_cb_enter_fault` never asked (the box, 3 runs of 3, at
 * `--sanitize -O0` with clang 23.1.1 and 20.1.8 and at `-O0` with 20.1.8; it
 * was told at the other levels, why unread). */
static inline void hero_cb_limit_kept(const HeroCbEntry *e, uintptr_t limit) {
    uintptr_t *at = e->under != NULL ? &e->under->owner->r_tib.limit : &e->stack->tib.limit;
    if (limit < *at) *at = limit;
}

/* And where C jumped over the callback, asked of the system: nothing left the
 * callback, so what the block last said for it was kept nowhere. */
static uintptr_t hero_cb_committed(const HeroCbStack *s) {
    uintptr_t at = s->tib.dealloc;
    MEMORY_BASIC_INFORMATION m;
    while (at < s->tib.limit && VirtualQuery((const void *)at, &m, sizeof m) != 0) {
        if (m.State == MEM_COMMIT && (m.Protect & PAGE_GUARD) == 0) return at;
        at = (uintptr_t)m.BaseAddress + m.RegionSize;
    }
    return s->tib.limit;
}
#endif

/* FRAMES A JUMP LEFT ON A RUNTIME STACK, UNPOISONED (the sanitizer alone):
 * the frames under a door a jump passed over never returned, so their
 * redzones stand poisoned in the shadow, and the next callback's frames
 * there were reported against them; the report's own walk then failed its
 * frame's check (`asan_thread.cpp:369`, `fixedbugs-2704`'s and
 * `fixedbugs-2756`'s cases at `--sanitize -O0`, lane bpp's first run of the
 * signal guard's cases). As the runtime's own jump hooks clear the shadow of
 * the frames a jump leaves (steps 199e to 199o).
 *
 * THE WHOLE RANGE, CLEARED AS THE SANITIZER CLEARS A LARGE ONE (defect 3034).
 * Each caller clears from the stack's lowest byte, so no redzone below what a
 * jump abandons outlives it, whatever left it there; and a stack is sized as
 * C's room, 8 MiB on this Mac and 16 MiB under Linux's `ulimit -s 16384`, its
 * shadow an eighth of that. `__asan_unpoison_memory_region` writes every byte
 * of that shadow: 2 MiB a jump in Linux arm64 (clang 22.1.8), where a jump
 * out of a callback on the thread's own stack took 33.1 to 35.0 microseconds
 * against C's 0.8 and a watchdog every 60 microseconds spun (the defect's
 * reading). `__asan_unpoison_stack_memory` clears the same bytes, and past the
 * sanitizer's own `clear_shadow_mmap_threshold` gives the shadow's interior
 * back to the system rather than writing it. Measured on this Mac (Apple clang
 * 21), an 8 MiB region poisoned near its top and 4 KiB above its bottom,
 * cleared whole each round: by the first, 10.5 and 8.3 microseconds a clear
 * and every page of its shadow resident after (65 of 65, 64 of 64); by the
 * second, 1.5 and 2.2 microseconds and 2 pages resident; neither left a byte
 * poisoned in 7,000 rounds; and with the threshold raised past the range, the
 * second wrote it whole as the first does (8.2 microseconds, 65 of 65). It
 * takes an 8-aligned start and whole granules, so an unaligned edge, which no
 * caller has today (a stack's page, an entry, a frame record), is cleared by
 * the first as before. Windows keeps the first, unmeasured there. */
static void hero_cb_unpoison(uintptr_t lo, uintptr_t hi) {
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
    if (hi <= lo) return;
    uintptr_t from = (lo + 7) & ~(uintptr_t)7, to = hi & ~(uintptr_t)7;
    if (to <= from) {
        __asan_unpoison_memory_region((const void *)lo, (size_t)(hi - lo));
        return;
    }
    if (from > lo) __asan_unpoison_memory_region((const void *)lo, (size_t)(from - lo));
    __asan_unpoison_stack_memory(from, to - from);
    if (hi > to) __asan_unpoison_memory_region((const void *)to, (size_t)(hi - to));
#elif defined(HERO_CB_ASAN)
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
 * closed; its frames are dead, and the caller's code resumes over them. The
 * doors' records lie in those frames and are read here, so whoever calls this
 * stands where nothing has been written over them: on C's stack
 * (`hero_cb_door_unwound`), or below them all (`hero_cb_door_over`). `d` names
 * the callback until the last is closed, so a callback a handler's C calls
 * meanwhile takes a stack of its own rather than their place.
 *
 * AND THE FAKE STACKS THOSE CALLBACKS OWNED DESTROYED (defect 3475,
 * 2026-12-25), where the frames in them certainly ended (`sure`): the C call
 * returned, or the jump that passes it is one `hero_cb_jump_sure` knows. Left,
 * each such jump lost one for good: 40,000 of them peaked at 1,672,244 KiB in
 * Linux arm64 at `--sanitize -O0` and 720,936 at `-O2`, at 16,084 and 11,836
 * since. A door's record may lie in one of them, so they are kept by their
 * entries, linked through a word the dead callback needs no more, until every
 * record is read. The one current is left as it is, C's from here on
 * (`hero_fiber_drop`), or doomed by the jump (`jump_dead`); so is one a
 * callback still open took for C's (`hero_cb_d_landed`, after a jump out of a
 * handler that nothing heard of). Of a callback that had opened no door
 * nothing is read: its record lies below `deep`, where this runs. */
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
static void hero_cb_fake_gone(HeroCbThread *t, void *fake) {
    if ((uintptr_t)fake <= 1) return;
    if (fake == t->jump_cur) {
        t->jump_dead = fake;
        return;
    }
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    for (const HeroCbDoor *o = t->newest; o != NULL; o = o->older) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        if (o->owner->fake_c == fake) return;
    }
    hero_fiber_drop_own(fake);
}
#endif
static void hero_cb_abandon_under(HeroCbDoor *d, bool sure) {
    HeroCbEntry *gone = d->occupant;
    if (gone == NULL) return;
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
    HeroCbEntry *lost = NULL;
#else
    (void)sure;
#endif
#if defined(_WIN32)
    hero_cb_unpoison(d->owner->stack->lo, d->r_back);
#else
    hero_cb_unpoison(d->owner->stack->lo, *d->rec_at);
#endif
    HeroCbThread *t = d->thread;
    HeroCbDoor *at = t->newest;
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    while (at != NULL && at != d) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        HeroCbDoor *older = at->older;
        uint64_t nested = 0;
        for (HeroCbEntry *e = at->owner; e != NULL; e = e->under != NULL ? e->under->owner : NULL) {
            HERO_CB_STEP(nested, most + 1, "the doors a callback is nested under", HERO_CB_WALK_DOORS);
            if (e == gone) {
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
                HeroCbEntry *o = at->owner;
                if (sure && o->fake_own != NULL) {
                    o->fake_c = o->fake_own;
                    o->fake_own = NULL;
                    o->prev_current = lost;
                    lost = o;
                }
#endif
                at->occupant = NULL;
                hero_cb_unlink(at);
                break;
            }
            if (e->under == NULL) break;
        }
        at = older;
    }
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
    while (lost != NULL) {
        void *fake = lost->fake_c;
        lost = (HeroCbEntry *)lost->prev_current;
        hero_cb_fake_gone(t, fake);
    }
#endif
    HERO_CB_ORDER();
    d->occupant = NULL;
#if defined(_WIN32)
    d->owner->r_tib.limit = hero_cb_committed(d->owner->stack);
#endif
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
 * place, on C's stack), the record: both hold the thunk's frame record and
 * C's stack pointer at the same places, so one CFI holds for both (AArch64:
 * the first three words; x86-64: the first two and the fifth, where the
 * Windows unwinder reads a machine frame's stack pointer). */
#if defined(__aarch64__)
#define HERO_CB_DECIDED_BYTES 288
#elif defined(_WIN32)
#define HERO_CB_DECIDED_BYTES 304
#else
#define HERO_CB_DECIDED_BYTES 272
#endif
#define HERO_CB_RECORD_BYTES 48
#if defined(_WIN32)
/* WINDOWS: the slot is a thread-local of this image, which the stub reads
 * with no call by the sequence clang itself writes for one (`_tls_index`, the
 * block's ThreadLocalStoragePointer at gs:0x58, the variable's offset in the
 * image's thread-local section). */
__attribute__((used)) static _Thread_local uintptr_t hero_cb_dtop = 0;
#elif defined(__APPLE__)
/* Read by the stub on Darwin, by name, so kept as an object whatever clang
 * makes of the C that reads it: unmarked, `-O3` removed it and the stub's
 * reference was undefined at the link (defect d-lane-route-sig2-1). The
 * attribute is spelled after `static`, where `tests/harness/suite_runtime.hero`'s
 * Rule 3 reads a row as an object (d-lane-route-sig2-2: one opening with the
 * attribute is never read). */
#define HERO_CB_NAMED_BY_ASM __attribute__((used))
static HERO_CB_NAMED_BY_ASM pthread_key_t hero_cb_dkey = 0;
#else
__attribute__((used, tls_model("local-exec"))) static _Thread_local uintptr_t hero_cb_dtop = 0;
#endif

/* What the stub saved on the decision stack: the thunk's frame record and
 * return, C's stack pointer at the trampoline's call (below it the thunk's
 * outgoing arguments, which the stub copies to where the runner runs), the
 * descriptor, the slot the decision stack came from, the argument registers,
 * and the sanitizer's record of C's stack. */
#if defined(__aarch64__)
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
    uint64_t mask; /* under the sanitizer, the signals held before the stub's switches were told (`HERO_CB_HOLD`) */
} HeroCbDecided;
_Static_assert(__builtin_offsetof(HeroCbDecided, mask) == 280, "the stub holds the mask here");
#else
/* x86-64: the thunk's rbp and its return address, the entry, a word the
 * Windows record keeps C's stack's bounds by, C's stack pointer where the
 * thunk's call left it, the slot (Darwin: the key), the descriptor, on System
 * V the bytes of C's stack the stub copies where the callback's C type does
 * not count them (`hero_cb_bound_copy`, read by `HERO_CB_RECORD`), then the
 * argument registers (System V: rdi, rsi, rdx, rcx, r8, r9; Windows: rcx,
 * rdx, r8, r9, with rbx and rsi in `x`'s last two words and rdi and r12 to
 * r15 in `q`'s fifth and sixth, the nesting walk's, `hero_cb_reached_win`)
 * and xmm0 to xmm7 (Windows: to xmm3). Windows' xmm6 to xmm15, which a door's
 * C call runs with too, are kept nowhere here: the decision keeps them as C's
 * convention bids, and the stub writes them where the entry keeps them
 * (`HERO_CB_WIN_KEPT`). */
typedef struct {
    uintptr_t fp;
    uintptr_t lr;
    uintptr_t entry;
    uintptr_t tib;
    uintptr_t c_sp;
    uintptr_t slot;
    const HeroCbDesc *desc;
    uintptr_t bounded;
    uintptr_t x[6];
    unsigned char q[8][16];
    const void *c_bottom;
    size_t c_size;
    void *fake_c;
    uint64_t mask; /* under the sanitizer, the signals held before the stub's switches were told (System V) */
#if defined(_WIN32)
    HeroCbTib c_tib; /* the block's stack fields as C left them, the stub naming its own stack */
    uintptr_t pad_tib;
#endif
} HeroCbDecided;
_Static_assert(__builtin_offsetof(HeroCbDecided, c_sp) == 32, "the record's stack pointer, read by the CFI");
#if defined(_WIN32)
_Static_assert(__builtin_offsetof(HeroCbDecided, c_tib) == 272, "the stub's offsets");
_Static_assert(HERO_CB_DECIDE_SIZE == 131072 && HERO_CB_WIN_LOW == 262144, "the stub names the decision stack by these");
#endif
_Static_assert(__builtin_offsetof(HeroCbDecided, q) == 112, "the stub's offsets");
_Static_assert(__builtin_offsetof(HeroCbDecided, bounded) == 56, "the System V stub reads the bounded count here");
_Static_assert(__builtin_offsetof(HeroCbDecided, mask) == 264, "the stub holds the mask here");
#endif
_Static_assert(sizeof(HeroCbDecided) == HERO_CB_DECIDED_BYTES, "the stub's frame on the decision stack");
/* The stub's frame and its record name C's stack pointer in one word, which the runner's question reads
 * (`HERO_CB_ENTERED`, `heroes_runtime.h`). */
#if !defined(_WIN32)
_Static_assert(__builtin_offsetof(HeroCbDecided, c_sp) == HERO_CB_RECORD_SP * sizeof(uintptr_t),
               "the runner's question reads C's stack pointer here");
#endif

#if !defined(_WIN32)
/* The top of what a callback holds of C's stack, from the stub's frame on the
 * decision stack: C's stack pointer where it called the trampoline, or the
 * top of the thunk's frame, its record's two words above it, where it called
 * the thunk (`hero_cb_decide`). */
__attribute__((unused)) static uintptr_t hero_cb_decided_top(const HeroCbDecided *b) {
    return b->desc->hero_direct != 0 ? b->c_sp : b->fp + 2 * sizeof(uintptr_t);
}
#endif

#if !defined(_WIN32)
/* WHERE THE BYTES C PASSED IN MEMORY CANNOT BE COUNTED (`HeroCbDesc.hero_direct`
 * 2; lane thunkfree on AArch64, lane sysv on System V, panel 263's R26). C is
 * handed the trampoline all the same, so no thunk's frame stands on C's stack,
 * and the stub copies from C's stack pointer (above its call's return address
 * on System V) at most the descriptor's bound (`HERO_CB_COPIED`: AArch64's
 * count of parameters, System V's fold's own), never past the top
 * of C's known range (the thread's own or `makecontext`'s, or the runtime
 * stack C runs on under a door) and never past what the system says can be
 * read, asked by the kernel's copy (`mach_vm_read_overwrite`,
 * `process_vm_readv`, as `parts/unwind.c` reads frames) whether a range is
 * known or not: a range is what the runtime was told, and a stack given back
 * since may lie where another now stands (lane thunkfree's case, a block C
 * mapped where a freed `makecontext` stack had been, read past its top into a
 * page of no access at Linux -O0 while the range alone bounded the copy). What
 * C passed lies within both, since C wrote it there. Where the system will
 * not answer, the program stops in words, never reading what may be no stack.
 * The bound is rounded up to 16 first (System V's counts 8-byte slots), and
 * the count is a multiple of 16, as C's stack pointer and the tops are; the
 * stub reads it from the record's tenth argument word on AArch64, from its
 * word `bounded` on System V. */
static int hero_cb_peek_block(uintptr_t at, void *into, size_t size) {
#if defined(__APPLE__)
    mach_vm_size_t got = 0;
    kern_return_t k =
        mach_vm_read_overwrite(mach_task_self(), (mach_vm_address_t)at, size, (mach_vm_address_t)(uintptr_t)into, &got);
    if (k == KERN_SUCCESS && got == size) return 1;
    return k == KERN_INVALID_ADDRESS || k == KERN_PROTECTION_FAILURE || k == KERN_SUCCESS ? 0 : -1;
#else
    int was = errno;
    struct iovec mine = {into, size};
    struct iovec there = {(void *)at, size};
    ssize_t got = process_vm_readv(getpid(), &mine, 1, &there, 1, 0);
    int why = errno;
    errno = was;
    if (got == (ssize_t)size) return 1;
    return got >= 0 || why == EFAULT ? 0 : -1;
#endif
}

static uintptr_t hero_cb_readable(uintptr_t at, uintptr_t want) {
    unsigned char block[256];
    uintptr_t done = 0;
    if (want <= sizeof block && (at & ~(uintptr_t)4095) == ((at + want - 1) & ~(uintptr_t)4095)) {
        int read = want == 0 ? 1 : hero_cb_peek_block(at, block, (size_t)want);
        if (read > 0) return want & ~(uintptr_t)15;
    }
    while (done < want) {
        uintptr_t p = at + done, n = want - done, edge = (p | 4095) + 1;
        if (n > sizeof block) n = sizeof block;
        if (n > edge - p) n = edge - p;
        int read = hero_cb_peek_block(p, block, (size_t)n);
        if (read < 0) {
            hero_panic("the runtime could not ask the system which bytes of the stack C called a callback on can be "
                       "read, and the callback's C type does not say how many C passed there");
        }
        if (read == 0) break;
        done += n;
    }
    return done & ~(uintptr_t)15;
}

static void hero_cb_bound_copy(HeroCbDecided *b) {
    HeroCbThread *t = &hero_cb_thread;
    uintptr_t at = b->c_sp, want = b->desc->hero_args, lo = 0, hi = 0;
    want = want > ~(uintptr_t)15 ? want : (want + 15) & ~(uintptr_t)15;
    const HeroCbEntry *cur = t->current_at != NULL ? (const HeroCbEntry *)*t->current_at : NULL;
    if (t->own != NULL && hero_cb_c_range_in(t->own, at, &lo, &hi) && at <= hi) {
        if (hi - at < want) want = hi - at;
    } else if (cur != NULL && cur->stack != NULL && at >= cur->stack->lo && at <= cur->stack->hi) {
        if (cur->stack->hi - at < want) want = cur->stack->hi - at;
    } else if (t->newest != NULL && t->newest->owner != NULL && t->newest->owner->c_lo != 0 &&
               at >= t->newest->owner->c_lo && at <= t->newest->owner->c_hi) {
        if (t->newest->owner->c_hi - at < want) want = t->newest->owner->c_hi - at;
    }
#if defined(__aarch64__)
    b->x[9] = hero_cb_readable(at, want & ~(uintptr_t)15);
#else
    b->bounded = hero_cb_readable(at, want & ~(uintptr_t)15);
#endif
}
#endif

#if defined(_WIN32)
/* A thread's decision stack, in the system's shape (`HERO_CB_WIN_LOW`),
 * committed whole, with `above` bytes past its top for the thread's record and
 * a page of nothing past those; the top (`hero_own_claim`,
 * `parts/own_record.c`). And given back, once the thread is gone, or, where a
 * callback of its may still be resumed, its memory alone (`named`), no other
 * mapping ever standing at the addresses its records are told apart by. */
static size_t hero_cb_decide_size(uintptr_t lo, uintptr_t hi) {
    (void)lo;
    (void)hi;
    return HERO_CB_DECIDE_SIZE;
}
static char *hero_cb_decide_map(size_t size, size_t above) {
    char *map = VirtualAlloc(NULL, HERO_CB_WIN_LOW + size + above + hero_page_size(), MEM_RESERVE, PAGE_READWRITE);
    char *top = map != NULL ? map + HERO_CB_WIN_LOW + size : NULL;
    if (map == NULL || VirtualAlloc(top - size, size + above, MEM_COMMIT, PAGE_READWRITE) == NULL ||
        !hero_cb_guard_arm((uintptr_t)(top - size))) {
        hero_cb_refuse("a thread of this program could not be given the stack its callbacks are decided on");
    }
    return top;
}
static void hero_cb_decide_away(char *top, size_t size, size_t above, bool named) {
    char *map = top - size - HERO_CB_WIN_LOW;
    if (named) {
        (void)VirtualFree(map, HERO_CB_WIN_LOW + size + above, MEM_DECOMMIT);
    } else {
        VirtualFree(map, 0, MEM_RELEASE);
    }
}

/* `parts/thread.c`'s claim, its half here: the decision stack the stub finds,
 * and the address its decisions read the thread's current callback by
 * (`HeroCbThread.current_at`). */
static void hero_cb_claimed(char *top, size_t size) {
    hero_cb_thread.current_at = &hero_cb_current;
    hero_cb_thread.decide_top = (uintptr_t)top;
    hero_cb_thread.decide_size = size;
    hero_cb_dtop = (uintptr_t)top;
}

/* The block's stack fields for the decision stack whose frame is `b`. */
static HeroCbTib hero_cb_decide_tib(const void *b) {
    HeroCbTib t;
    t.base = (uintptr_t)b + HERO_CB_DECIDED_BYTES;
    t.limit = t.base - HERO_CB_DECIDE_SIZE;
    t.dealloc = t.limit - HERO_CB_WIN_LOW;
    return t;
}

/* A STACK C MADE KEEPS ROOM FOR ITS END TO BE TOLD, ONCE A CALLBACK HAS BEEN
 * ENTERED FROM IT (defect 3491, 2026-12-25). A fibre C made has no guarantee,
 * since nobody asked one on it, and on a processor with AMX what the system
 * leaves such a stack is less than its record of the overflow and its
 * dispatch: C recursing off the end of one, under a callback, ended 0xC0000005
 * with nothing said, `parts/stack.c`'s handler never entered (the CI over
 * 4d602494d, defect 3319's own case, `-O0`; that the runner had AMX is an
 * inference). So the first callback entered from a stack with a smaller
 * guarantee than this machine needs (`hero_stack_need`) asks it there, and the
 * system arms the deeper guard below what the stack has committed; the
 * callback's runtime stack, the same fibre's, runs with it too. Later entries
 * read one word and compare it.
 *
 * ASKED WITH THE STACK POINTER ON C'S STACK, the block naming it, as the
 * system's page has it, never from the decision stack. Where the stack has
 * grown to within the guarantee of its end, `SetThreadStackGuarantee` holds
 * the guard's place to the stack pointer it is called with: on the box, asked
 * from another stack while C stood 18,000 to 24,500 bytes above its fibre's
 * end, it answered yes and made guard pages of C's live frames; asked on C's it
 * refused and changed nothing.
 *
 * A STACK LEFT AS IT WAS, no guarantee asked and nothing refused, the callback
 * running all the same: one with less below C than the guard and two pages for
 * the call; and one that is not the system's shape, its lowest page only
 * reserved, at the base of its reservation, since the system would arm its guard
 * inside a block C allocated and named by hand (on the box C's next write
 * there ended the program, 0x80000001). A block whose named limit is its own
 * first byte is known without asking the system anything.
 *
 * NEVER GIVEN BACK. The system lowers no guarantee once asked, and C running
 * out of its fibre after the callback has returned is told as well. It is the
 * fibre's, which carries it across `SwitchToFiber`, and ends with it; the
 * thread's own, 64 KiB, stands as it did (read on the box). C loses none of
 * its stack to it where the need is 8 KiB, and 8 KiB where it is 16 (`hero_stack_need`). */
BOOL hero_cb_ask_there(uintptr_t sp, ULONG *bytes, BOOL(WINAPI *ask)(PULONG));
__asm__(".text\n.p2align 4\n.globl " HERO_CB_SYM(hero_cb_ask_there) "\n" HERO_CB_TYPE(hero_cb_ask_there)
        HERO_CB_SYM(hero_cb_ask_there) ":\n"
        ".seh_proc " HERO_CB_SYM(hero_cb_ask_there) "\n"
        "pushq %rbx\n"
        ".seh_pushreg %rbx\n"
        "movq %rsp, %rbx\n"
        ".seh_setframe %rbx, 0\n"
        ".seh_endprologue\n"
        "leaq -32(%rcx), %rsp\n"
        "movq %rdx, %rcx\n"
        "callq *%r8\n"
        "leaq 0(%rbx), %rsp\n"
        "popq %rbx\n"
        "retq\n"
        ".seh_endproc\n");

__attribute__((noinline, cold)) static void hero_cb_ask_need(HeroCbDecided *b, uint32_t need) {
    HeroCbTib c = b->c_tib;
    uintptr_t page = hero_page_size(), sp = b->c_sp;
    uintptr_t guard = need + page > 3 * page ? need + page : 3 * page; /* what the system arms for it, three pages the least */
    if (sp < c.limit || sp >= c.base || c.limit <= c.dealloc || sp - c.dealloc < guard + 2 * page) return;
    /* What C's call left as the last error is the program's to read. */
    DWORD last = GetLastError();
    MEMORY_BASIC_INFORMATION m;
    if (VirtualQuery((const void *)c.dealloc, &m, sizeof m) != 0 && m.State == MEM_RESERVE &&
        (uintptr_t)m.AllocationBase == c.dealloc) {
        ULONG bytes = need;
        hero_cb_tib_set(c);
        /* Below the return address C's call left, which the way back writes again. */
        (void)hero_cb_ask_there((sp - 16) & ~(uintptr_t)15, &bytes, SetThreadStackGuarantee);
        /* The limit as the asking left it: lower where the call grew the
         * stack, higher where the guard was armed over pages C had used. */
        b->c_tib.limit = hero_cb_tib_limit();
        hero_cb_tib_set(hero_cb_decide_tib(b));
    }
    SetLastError(last);
}

/* And a runtime stack's, where an entry takes it fresh: its top, the lowest
 * byte committed of it, and its reservation, kept in its record since it was
 * mapped (`HeroCbStack.tib`, `hero_cb_map`; lane costcut, step 238g: worked
 * out again at every entry, 6 instructions of each callback on the box). */
static HeroCbTib hero_cb_stack_tib(const HeroCbStack *s) { return s->tib; }
#else
/* THE DECISION STACK HOLDS WHAT A SIGNAL'S HANDLER WOULD HAVE HAD (defect
 * d-lane-sig4-3). A signal whose handler C installed is delivered wherever
 * the thread stands, so while the stub decides, its handler runs on the
 * decision stack, and so does every handler nested in it: a watchdog's next
 * alarm, taken inside the C library's `siglongjmp` as it gives the mask back
 * and before it moves the stack pointer, runs its handler below the last one.
 * The 128 KiB this stack had until then held twenty such handlers under
 * `--sanitize` (the watchdog of 20,000 jumps, Linux arm64: 5 runs of 20 died
 * of ASan's stack overflow there), and not one whose frame held 200 KiB,
 * which C alone ran every time (this Mac 6 runs of 6 died by a Bus error,
 * Linux arm64 6 of 6 by SIGSEGV, each with nothing said). Without this
 * runtime those handlers would have run on the thread's own stack, so the
 * decision stack is as large as that, never below `HERO_CB_DECIDE_SIZE`, and
 * 8 MiB where the thread's stack was not measured, as a callback's runtime
 * stack is sized (rule 1); mapped whole and touched only where something
 * runs. */
static size_t hero_cb_decide_size(uintptr_t lo, uintptr_t hi) {
    size_t want = HERO_CB_SIZE_UNSEEN;
    if (hi > lo) want = (size_t)(hi - lo);
    if (want < HERO_CB_DECIDE_SIZE) want = HERO_CB_DECIDE_SIZE;
    size_t page = hero_page_size();
    return (want + page - 1) & ~(page - 1);
}

/* A thread's decision stack over a guard, with `above` bytes past its top for
 * the thread's record and a guard past those: C's stack overrun, or a block of
 * C's the system mapped right below or above, stops there and reaches none of
 * the words every callback follows (`hero_cb_map` guards both ends too, and
 * says of the second why). Mapped closed and opened between the two, one call
 * for both guards, and given back by one. The top (`hero_own_claim`, `parts/own_record.c`). */
static size_t hero_cb_decide_guard(void) { return HERO_CB_GUARD > hero_page_size() ? HERO_CB_GUARD : hero_page_size(); }
static char *hero_cb_decide_map(size_t size, size_t above) {
    size_t guard = hero_cb_decide_guard(), whole = guard + size + above + guard;
    char *map = mmap(NULL, whole, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (map == MAP_FAILED || mprotect(map + guard, size + above, PROT_READ | PROT_WRITE) != 0) {
        hero_cb_refuse("a thread of this program could not be given the stack its callbacks are decided on");
    }
    return map + guard + size;
}
/* And given back, once the thread is gone; or, where a callback of its may
 * still be resumed by C on another thread, all but the record's addresses, no
 * memory behind them (`named`): the callback's records are told from another
 * thread's by that address (`hero_cb_moved`), so no other may ever have it. */
static void hero_cb_decide_away(char *top, size_t size, size_t above, bool named) {
    size_t guard = hero_cb_decide_guard();
    if (!named) {
        munmap(top - size - guard, guard + size + above + guard);
        return;
    }
    if (mmap(top, above, PROT_NONE, MAP_PRIVATE | MAP_ANON | MAP_FIXED, -1, 0) == MAP_FAILED) return;
    munmap(top - size - guard, guard + size);
    munmap(top + above, guard);
}

#if defined(__APPLE__)
/* The two keys the stubs read by name, and the one whose slot is
 * `hero_cb_current` (`heroes_runtime.h`). The system empties a key's slot as the
 * thread ends, round after round, while C may still call back: each puts its
 * own back. */
static void hero_cb_dkey_back(void *top) { (void)pthread_setspecific(hero_cb_dkey, top); }
static void hero_cb_hkey_back(void *held) {
    (void)pthread_setspecific(atomic_load_explicit(&hero_cb_hkey, memory_order_relaxed), held);
}
/* A key, never 0, which would read as none: slot 0 holds the thread's own
 * pointer. */
static pthread_key_t hero_cb_key_made(void (*back)(void *)) {
    pthread_key_t key = 0;
    while (key == 0) {
        if (pthread_key_create(&key, back) != 0) {
            hero_cb_refuse("the system refused this runtime a thread key for what it keeps for each thread");
        }
    }
    return key;
}
static void hero_cb_current_back(void *e) { hero_cb_current = e; }
static void hero_cb_keys_make(void) {
    __atomic_store_n(&hero_cb_current_key, hero_cb_key_made(hero_cb_current_back), __ATOMIC_RELEASE);
    hero_cb_dkey = hero_cb_key_made(hero_cb_dkey_back);
    atomic_store_explicit(&hero_cb_hkey, hero_cb_key_made(hero_cb_hkey_back), memory_order_release);
}
#endif

/* `parts/thread.c`'s claim, its half here: the decision stack the stub finds,
 * and the addresses its decisions read the thread's own records by
 * (`HeroCbThread.current_at`). */
static void hero_cb_claimed(char *top, size_t size) {
    hero_cb_thread.current_at = &hero_cb_current;
    hero_cb_thread.own = &hero_signal_stack;
    hero_cb_thread.decide_top = (uintptr_t)top;
    hero_cb_thread.decide_size = size;
#if defined(HERO_CB_ASAN)
    /* The thread's own fake stack made at its claim, before any Heroes code
     * runs on it and, on a worker, with its signals still held (defect
     * d-lane-route-sig2-3): its making is never a handler's to interrupt, and
     * a jump out of callbacks gives it back to the thread's stack. */
    (void)__asan_get_current_fake_stack();
#endif
#if defined(__APPLE__)
    /* The thread's record of deferred signals named in its key's slot, every
     * window of the thread's holds from here on counted there (the block above
     * `HeroCbHeld`); a slot the system refuses leaves the thread holding by the
     * mask. */
    (void)pthread_setspecific(atomic_load_explicit(&hero_cb_hkey, memory_order_relaxed), &hero_cb_held);
    if (pthread_setspecific(hero_cb_dkey, top) != 0) {
        hero_cb_refuse("the system refused this runtime a thread key's slot for the stack callbacks are decided on");
    }
#else
    hero_cb_dtop = (uintptr_t)top;
#endif
}
#endif

/* A DECISION A JUMP ABANDONED GIVES ITS STACK BACK. The stub takes the
 * thread's decision stack by writing 0 into its slot and gives it back once it
 * has left it; a signal's handler that interrupts a decision and jumps out of
 * it (a `siglongjmp` past the stub) would leave the slot 0 for good, and every
 * later callback on the thread would run in place, on the stack C called it
 * on. A decision makes no call that jumps, so where the slot reads 0 at a jump
 * this runtime sees, the jump is made inside a handler whose signal
 * interrupted the decision, and the decision is abandoned only where the jump
 * leaves that handler; then the slot is given its stack back
 * (`hero_cb_jumped`, `target` the landing).
 *
 * BUT NOT WHILE A HANDLER STILL STANDING INTERRUPTED IT (defect 3307). A jump
 * that stays inside such a handler, a local recovery of its own or one made in
 * a coroutine it switched into, leaves the decision interrupted and live, its
 * frames on the decision stack below its record and, where the handler ran
 * there, the handler's signal frame below them. Until this guard, the slot was
 * given back under it, and the next jump's work, reading it free, ran at
 * `top - HERO_CB_DECIDED_BYTES - 16` over those frames (`hero_cb_hook_run`):
 * the 2919 timer case's coroutine recovering by a local jump died under
 * MemorySanitizer at -O0 on Linux x86-64, a SEGV in the decision or a walk of
 * spare stacks that met itself, and on this Mac at plain -O0 with the
 * decision slowed, every run of 5 trapped where Darwin's `sigreturn` refused
 * the handler's context. A handler's entry stands until a jump leaves it
 * (`hero_rebind_prune_at`, `hero_sig_prune_at`, made before this is asked, which
 * follow the switches a handler makes into a coroutine and out), and says
 * whether the decision stack was held as its signal came (`decided`, read as
 * the entry is made): one standing that came while it was held, or whose
 * `int_sp`, the stack pointer its signal interrupted, lies on the decision
 * stack, keeps the slot held, and the stub gives it back as it leaves, as
 * every stub does. The stack pointer alone does not say it: the stub takes
 * the slot on C's stack and gives it back on the callback's runtime stack, so
 * a signal between the take and the switch interrupts it with C's stack
 * pointer, and with that question alone the case died 3 runs of 3 on this Mac
 * with that window widened by a scratch spin, and 1 run of 20 at plain -O0 in
 * Linux x86-64. The landing's address is
 * not asked (`hero_cb_decision_back`): a coroutine a handler carved from a
 * frame of C's own lies above the decided callback's frames on the thread's
 * stack, so a local jump inside it reads as a jump back across the decision,
 * and with that question asked the 2919 case still trapped on this Mac, 3 runs
 * of 3 with the decision slowed. Where a handler is left by a jump the signal
 * layer does not follow, a pinned entry among them, its entry stands though
 * the decision is abandoned and the slot stays held until a later jump finds
 * it gone: the thread's callbacks run in place meanwhile, the route each took
 * before the decision stack, and no live decision's frames are written over.
 * Plain reads, of the handlers this thread is inside: inside a jump. */
#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)
static bool hero_cb_decide_free(void);

/* Whether this thread's decision stack is held now: it has one, and its slot
 * reads 0, from a stub's take to its give, or while a jump's hook works there
 * with the signals held. Asked as a signal's entry is made
 * (`hero_signal_began`): a plain read of this thread's own slot. */
static bool hero_cb_decision_held(void) {
    if (hero_cb_thread.decide_top == 0) return false;
#if defined(__APPLE__)
    return pthread_getspecific(hero_cb_dkey) == NULL;
#else
    return hero_cb_dtop == 0;
#endif
}
#endif

__attribute__((unused)) static bool hero_cb_decision_standing(const HeroCbThread *t) {
#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)
    uintptr_t top = t->decide_top, lo = top - t->decide_size;
    const HeroSignalStack *own = &hero_signal_stack;
    uint64_t number = 0;
    if (own->listed == own->emptied) return false;
    HERO_HANDLERS_OF(i, own->who, true, &number) {
        /* One that began on this thread: another's holds nothing here (defect 3539). */
        const HeroSigEntry *e = &hero_handlers[i];
        if (!hero_handler_began_by(e, hero_handler_state(e), own->who)) continue;
        if (e->decided != 0 || (e->int_sp >= lo && e->int_sp < top)) return true;
    }
#else
    (void)t;
#endif
    return false;
}

__attribute__((unused)) static void hero_cb_decide_restore(HeroCbThread *t) {
    if (t->decide_top == 0) return;
#if !defined(_WIN32)
    /* A jump's hook at work there holds it (`hero_cb_hook_run`). */
    if (t->hook != NULL) return;
#endif
#if defined(HERO_SIG_WRAPS) || defined(HERO_SIG_REBIND)
    if (!hero_cb_decide_free() && hero_cb_decision_standing(t)) return;
#endif
#if defined(__APPLE__)
    if (pthread_getspecific(hero_cb_dkey) == NULL) (void)pthread_setspecific(hero_cb_dkey, (void *)t->decide_top);
#else
    if (hero_cb_dtop == 0) hero_cb_dtop = t->decide_top;
#endif
}

#if !defined(_WIN32)
/* THE JUMP'S HOOK RUNS ON THE THREAD'S DECISION STACK (defect
 * d-lane-r29measure-3, panel 263's R29 item 2). A jump of the setjmp family
 * this runtime sees runs its hook (`parts/rebind_jump.c`,
 * `parts/sigjump_save.c`) inside the jump C made: what the jump abandons of
 * route (b'') given back (`hero_cb_jumped`), the handlers it passes over
 * judged, and the unwind of panel 258's R2 (`parts/unwind.c`), whose
 * unwinder alone took about 22 KiB below the jump on this Mac and 8 to 16 KiB
 * in Linux arm64, the rest about 0.9 KiB. Made on the stack C jumped from,
 * that work took a stack carved from a frame of C's own for the thread's,
 * its addresses lying inside it, and ran past the carved stack's lowest byte
 * over the frames standing below it: a callback C called on a fibre with
 * 16 KiB left, its C call jumping out of it, zeroed the frame record of the
 * door's C call under the fibre, and the program ended *"a null function
 * pointer was called"* (`fib65` with two tasks, every build of this Mac, and
 * in Linux arm64 at 8 KiB or less), where its C alone runs right; nothing in
 * this runtime's records tells such a stack from the thread's own (a fibre
 * carved in a frame of a C call `main` made has no callback below it). So
 * the work runs on this thread's decision stack, as large as the thread's own
 * and guarded, free while no decision runs, through a switch whose frame
 * record stays on C's stack and whose CFI the unwinder crosses back by
 * (`hero_cb_hook_switch`); the jump itself is still made from the stack C
 * jumped from, as before. On C's stack the hook leaves its entry's frame,
 * this function's and the switch's 32 bytes.
 *
 * Where the decision stack is not free, the work runs where the hook was
 * entered, as before: a thread with none (never claimed), a hook entered on
 * the decision stack itself (a handler that interrupted a decision, or a
 * hook's own work), or one whose slot a decision holds (a handler on an
 * alternate stack that interrupted one): the decision's frames there are
 * read by the hook (`hero_cb_from`) and are never written over. And while the
 * work runs the slot is held, so a callback a handler calls meanwhile runs in
 * place rather than over the work's frames. A hook entered while another
 * holds it is a jump out of that one's work, a handler's, which abandons it:
 * it runs where it is, and the other's hold is given back once its own work
 * is done (`hero_cb_hook_left`).
 *
 * A HELD JUMP: one made while a handler stands, or from the alternate stack
 * (defects d-lane-ci17triage-1 and -3), holds every signal but a fault's
 * from before its hook's work until it stands on its landing: under the
 * sanitizer the leap gives the mask back there (`parts/sigfiber.c`), without
 * it the hook gives it back once the work is done, before the C library's own
 * jump. Let in while the work ran, two things broke. (1) Linux reads "on the
 * alternate stack" from the stack pointer, so a signal whose handler was
 * installed with `SA_ONSTACK`, taken while a hook entered on that stack
 * worked on the decision stack, was delivered at the alternate stack's top,
 * over the live frames of the handler that jumped, its jump's wrapper and the
 * switch's own record, and the switch returned through what that delivery
 * wrote (Linux arm64 `--sanitize -O0`, `run/fixedbugs-a-handler-returning-
 * inside-a-watchdogs-jump-off-the-alternate-stack-...`: 50 runs of 50 ended
 * by ASan's SEGV with the program counter, the frame pointer and the link
 * register one stack address; push 4's runtime, whose hook worked in place,
 * 0 of 50). (2) A handler installed with `SA_NODEFER` does not hold its own
 * signal, so its next alarm, taken inside the work, ran a handler there whose
 * jump's hook ran in place over it, and where jumps outlasted the period each
 * nested one level deeper, to the decision stack's end (`run/fixedbugs-a-
 * jump-out-of-a-handler-interrupting-a-callback-gives-its-records-back`,
 * its `SA_NODEFER` shape: ASan's *stack-overflow* at `hero_jmp_jump`'s give-
 * back, the chain repeated). The work of a held jump is the runtime's alone:
 * no unwind is asked while a handler stands (`hero_jmp_unwinds`,
 * `hero_rebind_unwinds`), so nothing of the program's runs while the signals
 * are held. A handler the runtime never saw begin (one installed by a raw
 * system call) is held only where it runs on the alternate stack, which the
 * system is asked of. */
#if defined(HERO_CB_ASAN)
/* How much of the decision stack's top the sanitizer's shadow is cleared of
 * before and after a hook's work there: the work's instrumented frames and the
 * unwinder's, about 22 KiB on Darwin, with room to spare. */
#define HERO_CB_HOOK_WINDOW ((size_t)128 << 10)
#endif

static bool hero_cb_decide_free(void) {
#if defined(__APPLE__)
    return pthread_getspecific(hero_cb_dkey) != NULL;
#else
    return hero_cb_dtop != 0;
#endif
}

static void hero_cb_decide_hold(HeroCbThread *t, bool held) {
#if defined(__APPLE__)
    (void)pthread_setspecific(hero_cb_dkey, held ? NULL : (void *)t->decide_top);
#else
    hero_cb_dtop = held ? 0 : t->decide_top;
#endif
    HERO_CB_ORDER();
}

#if defined(HERO_CB_ASAN)
/* The sanitizer told the stack `[bottom, bottom + size)`, THE FAKE STACK
 * CURRENT HANDED ON, as `parts/sigfiber.c` tells a jump's landing: the
 * hook's work makes its frames where the jump's own did, so what
 * `hero_cb_jumped` reads of the fake stacks (the one current at the jump,
 * the one the callbacks it abandons owned) is what it read before the work
 * moved. Told with a fake stack of its own, the decision stack's, the
 * abandoned callback's was no longer current and was destroyed at once,
 * the hook's own frames standing in it (this lane's run of
 * `fixedbugs-jumps-out-of-callbacks-give-each-thread-its-own-fake-stack-...`
 * at `--sanitize`, a fault at the hook's return, exit 132, 3 runs of 3). A
 * fake stack the sanitizer was making (its mark, 1) is never installed. */
static void hero_cb_asan_range(const void *bottom, size_t size, const void **old_bottom, size_t *old_size) {
    void *fake = NULL;
    __sanitizer_start_switch_fiber(&fake, bottom, size);
    __sanitizer_finish_switch_fiber((uintptr_t)fake == 1 ? NULL : fake, old_bottom, old_size);
}
#endif

/* The hold a hook's work took given back, the sanitizer told C's stack again
 * with its fake frames: where the work returned, and from the forced unwind's
 * stop before it jumps (`hero_unwind_go`), which never returns. */
__attribute__((unused, no_sanitize("address"))) static void hero_cb_hook_left(void) {
    HeroCbThread *t = &hero_cb_thread;
    HeroCbHook *h = t->hook;
    if (h == NULL) return;
#if defined(HERO_CB_ASAN)
    /* C's stack told again with its fake frames, every signal held from there
     * until the stack pointer stands on the stack the jump lands on
     * (`hero_cb_hook_unmask`, which the jump's leap calls there): let in here,
     * on the decision stack or a stack a cleanup ran on, a handler ran there
     * while the sanitizer was told C's, and its own `__asan_handle_no_return`
     * wrote *ASan is ignoring requested __asan_handle_no_return* into a
     * correct program's stderr (this lane's run of
     * `fixedbugs-a-watchdog-on-main-beside-two-threads-...`, `--sanitize`,
     * once in three; the handler deferred by the window of `hero_cb_let_all`
     * and taken at its close). */
    if (h->told) {
        if (!h->masked) {
            hero_cb_hold_all(&h->mask);
            h->masked = true;
        }
        hero_cb_asan_range(h->c_bottom, h->c_size, NULL, NULL);
        h->told = false;
    }
    /* And the shadow of the decision stack the work ran on cleared before the
     * slot is given back: a jump the unwind's stop makes leaves the work's
     * frames there with their redzones, and the next decision's record,
     * written at the stack's top by the stub, was read through them
     * (`__asan_report_load8` in `hero_cb_d_landed`, this lane's first run of
     * the `unwind` cases at `--sanitize`). */
    size_t window = t->decide_size < HERO_CB_HOOK_WINDOW ? t->decide_size : HERO_CB_HOOK_WINDOW;
    __asan_unpoison_memory_region((const void *)(t->decide_top - window), window);
#endif
    h->rec = 0;
    HERO_CB_ORDER();
    t->hook = NULL;
    hero_cb_decide_hold(t, false);
}

/* On the decision stack: the sanitizer told it (as the stub's
 * `hero_cb_d_landed` tells it, but the fake stack handed on), every signal
 * held since before the switch let in only then, the work, and C's stack told
 * again. A signal let in on the decision stack before it was told ran its
 * handler there while the sanitizer was told C's, and the handler's
 * `__asan_handle_no_return` wrote *ASan is ignoring requested ...* into a
 * correct program's stderr (this lane's runs of
 * `fixedbugs-a-watchdog-on-main-beside-two-threads-...`, `--sanitize`: 4 of 30
 * with the hold opened here, 0 of 30 before the move). Not instrumented: no
 * frame of its own in a fake stack. */
__attribute__((noinline, no_sanitize("address"))) static void hero_cb_hook_body(void *arg) {
    HeroCbHook *h = (HeroCbHook *)arg;
#if defined(HERO_CB_ASAN)
    HeroCbThread *t = &hero_cb_thread;
    /* Told nothing while a switch the program's C began itself is not yet
     * finished (`fiber_open`, `parts/sigfiber.c`), as the runtime's every
     * telling holds back then: a start inside a start the sanitizer stops
     * the process for, *starting fiber switch while in fiber switch* (this
     * lane's run of `fixedbugs-2919-a-handler-on-the-alternate-stack-saved-
     * by-boost-...`, `--sanitize`, 4 cases). */
    if (!hero_signal_stack.fiber_open) {
        hero_fiber_settle_own();
        (void)__asan_get_current_fake_stack();
        hero_cb_asan_range((const void *)(t->decide_top - t->decide_size), t->decide_size, &h->c_bottom, &h->c_size);
        h->told = true;
    }
    /* None let in here for a jump made while a handler stands or from the
     * alternate stack (`hero_cb_hook_run`). */
    if (!h->held) hero_cb_let_all(&h->mask_in);
#endif
    h->fn(h->arg);
#if defined(HERO_CB_ASAN)
    /* Held until the switch has brought the stack pointer back to C's
     * stack, where `hero_cb_hook_run` lets them in (`hero_cb_hook_left`):
     * there the mask C's stack had, which a held hook held throughout. */
    if (h->held) {
        h->mask = h->mask_in;
    } else {
        hero_cb_hold_all(&h->mask);
    }
    h->masked = true;
    if (h->told) hero_cb_asan_range(h->c_bottom, h->c_size, NULL, NULL);
    h->told = false;
#endif
}

/* The signals a hook held, let in where the stack pointer stands on the stack
 * the sanitizer was told last: on C's stack once the switch has returned, or
 * on the stack a jump lands on (`parts/sigfiber.c`'s leap, `parts/
 * rebind_jump.c`'s move off the alternate stack). In every build since defect
 * 3248: a held hook's hold, given back where its work ended, let a signal in
 * on the handler's stack before the jump left it, and its handler nested
 * below the one jumping (below, `hero_cb_hook_hold`). */
__attribute__((unused, no_sanitize("address"))) static void hero_cb_hook_unmask(void) {
    HeroCbHook *h = &hero_cb_thread.hook_space;
    if (!h->masked) return;
    h->masked = false;
    hero_cb_let_all(&h->mask);
}

void hero_cb_hook_switch(void *arg, void (*fn)(void *), uintptr_t top);

/* Whether `at` lies on the alternate stack registered now, where a handler
 * installed with `SA_ONSTACK` runs (`hero_cb_hook_run`). Asked at every
 * hook, so in Linux of the system directly, from a frame the sanitizer
 * neither moves to its fake stack nor checks: `hero_sig_alt_now`'s two
 * instrumented frames, a fake frame each where use-after-return detection
 * is on, and the interceptor's check of what the call writes, were a cost of
 * every jump (lldb's samples of a watchdog's jumps at `--sanitize -O0`, Linux
 * arm64: 5 of 30 in them). */
#if defined(__linux__)
#include <sys/syscall.h>
#include <unistd.h>
/* Under MemorySanitizer (`HERO_CB_MSAN`, above) what the kernel writes
 * through a raw system call is unseen, so the answer is said written as the
 * sanitizer's own interceptor of `sigaltstack` would say it. */
#if defined(HERO_CB_MSAN)
#define HERO_CB_ALT_WRITTEN(p) __msan_unpoison((p), sizeof *(p))
#else
#define HERO_CB_ALT_WRITTEN(p) ((void)0)
#endif
__attribute__((no_sanitize("address"))) static bool hero_cb_on_alt(uintptr_t at) {
    stack_t alt;
    if (syscall(SYS_sigaltstack, NULL, &alt) != 0) return false;
    HERO_CB_ALT_WRITTEN(&alt);
    if ((alt.ss_flags & SS_DISABLE) != 0 || alt.ss_size == 0) return false;
    return at >= (uintptr_t)alt.ss_sp && at - (uintptr_t)alt.ss_sp < (uintptr_t)alt.ss_size;
}
#else
static bool hero_cb_on_alt(uintptr_t at) {
    uintptr_t lo = 0, hi = 0;
#if defined(HERO_SIG_WRAPS)
    return hero_sig_alt_now(&lo, &hi) && at >= lo && at < hi;
#elif defined(HERO_SIG_REBIND)
    return hero_rebind_alt_now(&lo, &hi) && at >= lo && at < hi;
#else
    (void)at;
    (void)lo;
    (void)hi;
    return false;
#endif
}
#endif

/* Whether a handler this runtime saw begin stands on the thread: a jump made
 * now is made from inside it (`hero_cb_hook_run`). */
static bool hero_cb_in_handler(void) {
#if defined(HERO_SIG_WRAPS)
    HeroSignalStack *own = hero_sig_own();
    return own != NULL && hero_signal_in_any(own);
#elif defined(HERO_SIG_REBIND)
    HeroSignalStack *own = hero_rebind_own();
    return own != NULL && hero_signal_in_any(own);
#else
    return false;
#endif
}

/* A held jump's hook: every signal but a fault's held from here until the
 * jump stands on its landing (`hero_cb_hook_unmask`, from the leap), the mask
 * kept in `hook_space`, which a hook this jump abandons (one whose work a
 * handler interrupted) shares: its hold, if it took one, stands for both.
 * THE SAME IN EVERY BUILD SINCE DEFECT 3248. Until then, without the
 * sanitizer, the hook gave the mask back once its work was done, on the
 * stack of the handler making the jump, before the leap moved below the
 * landing: an alarm taken there ran its handler below the one jumping, and
 * where every jump outlasted the period they nested to the stack's end. With
 * the leap's own give-back already moved below the landing, this one was
 * left: MemorySanitizer at `-O0`, Linux arm64, lane r-3248's run of the leg,
 * 2 of the 6 cases of the class red 2 runs of 2 each,
 * `run/fixedbugs-a-watchdog-on-main-beside-two-threads-...` and
 * `run/fixedbugs-a-jump-out-of-a-handler-interrupting-a-callback-...`, by
 * *stack-overflow*, the chain the hook's give-back (`hero_cb_hook_let`, gone
 * since), `hero_cb_let_all`, the next alarm's handler, its jump's hook again.
 * Both install their handler `SA_NODEFER`, so the mask given back let the
 * alarm in. */
__attribute__((unused, no_sanitize("address"))) static void hero_cb_hook_hold(void) {
    HeroCbHook *h = &hero_cb_thread.hook_space;
    if (h->masked) return;
    hero_cb_hold_all(&h->mask);
    h->masked = true;
}

/* `fn(arg)`, a jump's hook's work: on this thread's decision stack where it
 * is free, else where it is called. A jump made while a handler stands, or
 * from the alternate stack, is HELD (defect d-lane-ci17triage-3): every
 * signal but a fault's held from here until the jump stands on its landing,
 * where the leap gives the mask back (`parts/sigfiber.c`, in every build
 * since defect 3248, `hero_cb_hook_hold`). */
__attribute__((unused, noinline, no_sanitize("address"))) static void hero_cb_hook_run(void *arg, void (*fn)(void *)) {
    HeroCbThread *t = &hero_cb_thread;
    uintptr_t top = t->decide_top, here = (uintptr_t)__builtin_frame_address(0);
    bool held = hero_cb_in_handler() || hero_cb_on_alt(here);
    if (t->hook != NULL) {
        if (held) hero_cb_hook_hold();
        fn(arg);
        hero_cb_hook_left();
        return;
    }
    if (top == 0 || (here < top && here >= top - t->decide_size) || !hero_cb_decide_free()) {
        if (held) hero_cb_hook_hold();
        fn(arg);
        return;
    }
    HeroCbHook *h = &t->hook_space;
    h->rec = 0;
    h->fn = fn;
    h->arg = arg;
    h->masked = false;
#if defined(HERO_CB_ASAN)
    h->held = held;
    h->c_bottom = NULL;
    h->c_size = 0;
    h->told = false;
    /* The shadow of the stack the work and the unwinder run on cleared of
     * what frames left there before, as a jump's own leaving clears the
     * window below it (`hero_rebind_leaving`): the unwinder is not
     * instrumented, and ASan's own `__bzero` under it stopped on a redzone
     * left in the shadow (`parts/unwind.c`, `hero_unwind_clear`). */
    size_t window = t->decide_size < HERO_CB_HOOK_WINDOW ? t->decide_size : HERO_CB_HOOK_WINDOW;
    __asan_unpoison_memory_region((const void *)(top - window), window);
#endif
    /* Named the thread's hook before the slot is held: a handler's jump in
     * between finds it and gives the hold back (above). */
    t->hook = h;
    HERO_CB_ORDER();
    hero_cb_decide_hold(t, true);
#if defined(HERO_CB_ASAN)
    /* Every signal held on C's stack, before the switch, until the decision
     * stack is told (`hero_cb_hook_body`), as the stub holds them. */
    hero_cb_hold_all(&h->mask_in);
#else
    if (held) hero_cb_hook_hold();
#endif
    /* Below the decision's record and 16 bytes more: no frame of the work
     * stands where a walk of records reads a decision's (`hero_cb_from`'s
     * `decided`), and the unwinder, which reads the switch's frame by the
     * stack pointer it called with (`_Unwind_GetCFA`), never reads it at the
     * stack's top, on no stack the walk stood on: there the walk stopped and
     * nothing was unwound (this lane's first run of
     * `unwind-a-c-jump-over-callbacks-...`, no forced unwind at all). */
    hero_cb_hook_switch(h, hero_cb_hook_body, top - HERO_CB_DECIDED_BYTES - 16);
    hero_cb_hook_left();
    if (!held) hero_cb_hook_unmask();
}

/* For the walk of frame records before an unwind (`parts/unwind.c`,
 * `hero_unwind_chained`): the switch's frame record while a hook's work runs
 * on the decision stack, and that stack's range; 0 otherwise. */
__attribute__((unused)) static uintptr_t hero_cb_hook_rec(uintptr_t *lo, uintptr_t *hi) {
    const HeroCbThread *t = &hero_cb_thread;
    const HeroCbHook *h = t->hook;
    if (h == NULL || h->rec == 0 || t->decide_top == 0) return 0;
    *lo = t->decide_top - t->decide_size;
    *hi = t->decide_top;
    return h->rec;
}

/* For the rules that judge which handlers a jump leaves (`parts/sigentries.c`'s
 * and `parts/rebind_entries.c`'s prune): the frame a jump is made from, as the
 * stack the handler's entry at `at` stands on sees it. A jump made on the
 * decision stack while a hook's work runs there (a handler installed
 * `SA_NODEFER` whose signal came during the work, jumping out of it) is made
 * inside the C jump that hook was entered from, whose frames stand above the
 * hook's switch's record on the stack it was entered on: an entry on any
 * other stack than the decision stack sees the jump made there, below its
 * frame where the hook was entered below it. Read as made on the decision
 * stack, the jump was made off every such handler's frames, which it left
 * standing unmarked, and the next callback was refused as called inside one
 * (this lane's runs of `fixedbugs-a-watchdog-on-main-beside-two-threads-...`,
 * four copies at once: `-O0` 3 to 5 runs of 20, `--sanitize` 15 to 24 of 40;
 * 0 of 20 with the work left where it was entered). */
__attribute__((unused)) static uintptr_t hero_cb_hook_here(uintptr_t here, uintptr_t at) {
    const HeroCbThread *t = &hero_cb_thread;
    const HeroCbHook *h = t->hook;
    if (h == NULL || h->rec == 0 || t->decide_top == 0) return here;
    uintptr_t lo = t->decide_top - t->decide_size, hi = t->decide_top;
    if (here < lo || here >= hi || (at >= lo && at < hi)) return here;
    return h->rec;
}
#endif

/* THE STACKS OF THE RUNTIME'S OWN A SIGNAL CAN INTERRUPT, for the rule that
 * judges a handler left by a jump off the stack it ran on (`sigentries.c`'s
 * and `rebind_entries.c`'s `off_stack`): a runtime stack a callback runs on,
 * and this thread's decision stack, where the stub runs `hero_cb_decide`
 * between C's stack and the runtime stack it chooses (defect d-lane-sig4-3).
 * Until then a handler whose signal landed in a decision, its frames on the
 * decision stack, was judged on a stack the rules did not know, so its jump
 * back to C's loop left its entry standing, and the next callback was refused
 * as called while a handler had not been seen to end: a watchdog jumping out
 * of callbacks 20,000 times, 20 runs of 20 in Linux arm64 at `-O0` and at
 * `-O2` and on this Mac at `-O0`. The decision stack is asked first, being one
 * range against the registry's 8,192 slots. Atomic loads and this thread's
 * own record alone: inside a signal. And the runtime stacks in this thread's
 * own record of the ones it mapped, never the registry (defect 3316): a
 * handler's frame is this thread's, and the slots read one by one on a
 * jump's path out of a handler were most of its time under MemorySanitizer
 * (`parts/sigfiber.c`'s `hero_fiber_leap` measures it). Windows, which keeps
 * no such record and has no caller of this here, asks the registry. */
__attribute__((unused)) static bool hero_cb_own_stack_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    uintptr_t top = hero_cb_thread.decide_top;
    size_t size = hero_cb_thread.decide_size;
    if (top != 0 && at < top && at >= top - size) {
        *lo = top - size;
        *hi = top;
        return true;
    }
#if defined(_WIN32)
    return hero_cb_bounds_of(at, lo, hi);
#else
    return hero_cb_mine_of(at, lo, hi);
#endif
}

/* THE DECISION, on the decision stack: the entry on a runtime stack the
 * runner runs under, or NULL where it runs in place, on the stack C called
 * from. The return address into C and the frame pointer, which the question
 * asks, are C's own as the stub found them where C was handed the trampoline,
 * and read from the thunk's own frame record where it was handed the thunk. A
 * refusal is told here and never returns. */
#if defined(_WIN32)
static HeroCbDoor *hero_cb_reached_win(HeroCbThread *t, const HeroCbDecided *b, uintptr_t hi);
#endif

#if defined(HERO_CB_MSAN)
#define hero_cb_decide hero_cb_decide_c
#endif
__attribute__((used, noinline, visibility("hidden"))) HeroCbEntry *hero_cb_decide(HeroCbDecided *b) {
#if defined(_WIN32)
    /* WINDOWS: the block names the decision stack while the decision runs,
     * named by the stub before its first call there, so `__chkstk` and the
     * system judge every frame made here by it, this function's own prologue
     * among them; C's fields as C left them are the record's, and the stub
     * names C's stack again as it moves back to it to run an entry in place,
     * or the runtime stack's as it moves there. Named here, the decision's own
     * prologue under the sanitizer, past a page, called `__chkstk` with the
     * block still naming C's stack, which probed from C's lowest byte down to
     * the decision stack and faulted between them, every callback C called
     * from a coroutine's stack at `--sanitize -O2` on the box (lane bpp-win,
     * a debugger's reading: `__chkstk` under `hero_cb_decide`, the block
     * naming the coroutine's 256 KiB). A C caller built without frame records
     * keeps its own value in rbp, so neither its return address nor its frame
     * is read from it, and no signal's delivery calls one. */
    HeroCbThread *t = HERO_CB_THREAD_ABOVE(b + 1);
    void **current = t->current_at; /* `hero_cb_current` */
    void *frame = (void *)b->c_sp;
    void *ret = (void *)b->lr;
    uintptr_t c_top = b->c_sp;
    if (*current != NULL) return NULL;
    if (c_top == t->in_place) {
        t->in_place = 0;
        return NULL;
    }
    uint32_t need = atomic_load_explicit(&hero_stack_need, memory_order_acquire);
    if (__builtin_expect(hero_stack_guaranteed() < need, 0)) hero_cb_ask_need(b, need);
#else
    /* WHO CALLED THE STUB (panel 263's item C on POSIX, lane cposix): where C
     * was handed the trampoline itself (`HeroCbDesc.hero_direct`), C, with its
     * own frame pointer, return address and stack pointer, and nothing of the
     * callback's stands on C's stack; where it was handed the thunk, the
     * thunk, whose frame record names C's frame pointer and return address.
     * The entry keeps the frame pointer it was handed, its record's first word,
     * which a walk crosses by; the return address into C, which the question
     * asks; and `c_top`, C's stack pointer where it called, the thunk's frame
     * top where it called the thunk, from which the range is asked and above
     * which a landing leaves the callback. */
    bool direct = b->desc->hero_direct != 0;
    if (b->desc->hero_direct == 2) hero_cb_bound_copy(b);
    void *frame = (void *)b->fp;
    if (direct) {
        /* C's own frame pointer may be no frame record at all (C built
         * without them keeps a value of its own there): only its stack
         * pointer is held to the convention. */
#if defined(__aarch64__)
        if ((b->c_sp & 15) != 0) __builtin_trap();
#endif
    } else {
        /* The thunk's frame record stands above its stack pointer, both
         * aligned as C's convention keeps them: anything else is no thunk's.
         * Its frame may be large (a record of 256 KiB C hands by value is
         * copied there for the runner's call, defect 2286's case), and the
         * stub copies of it only the outgoing arguments the descriptor bounds
         * (`HERO_CB_ARGS`). */
#if defined(__aarch64__)
        if (b->fp < b->c_sp || (b->c_sp & 15) != 0 || (b->fp & 15) != 0) __builtin_trap();
#else
        /* On x86-64 a C caller may call with its stack misaligned, which the
         * convention forbids and the base ran (a handler's own assembly
         * calling the function with rsp 8 bytes off,
         * `fixedbugs-2522-a-frameless-...`): the stub rounds the copy to 16
         * bytes and runs the runner aligned, and the way back restores C's
         * stack pointer exactly, so only a frame record below the stack
         * pointer is no thunk's. */
        if (b->fp < b->c_sp) __builtin_trap();
#endif
    }
    void *ret = direct ? (void *)b->lr : (void *)HERO_RECORD_WORD((const uintptr_t *)frame, 1);
    uintptr_t c_top = hero_cb_decided_top(b);
    /* The thread is one this program claimed: only a claim maps a decision
     * stack (`hero_own_claim`), and the stub reaches here only from one, so the
     * question's first check is not asked twice (item 7: the key's read was 18
     * of the 310). A claim stands until somebody has waited for the thread, so
     * for the calls C makes as the thread ends too (defect 3512). */
    /* A call the signal's delivery made: refused in place, as before. */
    uintptr_t back = (uintptr_t)ret ^ HERO_SIGNAL_MASK;
    uintptr_t plain = atomic_load_explicit(&hero_signal_returns[0], memory_order_acquire);
    if (plain != 0 && (back == plain || back == atomic_load_explicit(&hero_signal_returns[1], memory_order_relaxed) ||
                       back == atomic_load_explicit(&hero_signal_returns[2], memory_order_relaxed) ||
                       back == atomic_load_explicit(&hero_signal_returns[3], memory_order_relaxed))) {
        return NULL;
    }
    HeroCbThread *t = HERO_CB_THREAD_ABOVE(b + 1);
    void **current = t->current_at; /* `hero_cb_current` */
    /* C runs at its stack pointer where it called: a range carved from the
     * thread's own stack below it is gone (lane stalerange). */
#if defined(HERO_SIG_WRAPS)
    hero_sig_ranges_seen(t->own, b->c_sp);
#elif defined(HERO_SIG_REBIND)
    hero_rebind_ranges_seen(t->own, b->c_sp);
#endif
    if (c_top == t->in_place) {
        t->in_place = 0;
        return NULL;
    }
    /* IN PLACE ONLY WHERE THE CURRENT CALLBACK RUNS (defect d-lane-sigdoor-1).
     * An entry made while a callback is current runs in place, on that
     * callback's runtime stack, where C its code called is running; a thunk C
     * called on any other stack shows the current callback was left by a jump
     * or a switch this runtime never saw (an inline jump out of a handler that
     * interrupted it, a `swapcontext` away from one), and run in place the new
     * callback's doors made their C calls where the left one had stood, over
     * C's live frames there. Then nothing of this runtime's runs: the left
     * callback is no longer current, its stack held as an abandoned one is,
     * and the new one takes a stack of its own. */
    const HeroCbEntry *cur = (const HeroCbEntry *)*current;
    if (cur != NULL) {
        if (b->c_sp >= cur->stack->lo && b->c_sp < cur->stack->hi) return NULL;
        cur->stack->saved = 1; /* its frames below its last door may run again */
        *current = NULL;
    }
#endif
    if (t->retired != NULL) hero_cb_unmap_retired(t);
    const char *who = b->desc->hero_who;
    /* C's stack: its known range, and the reserve kept on it below where C
     * called (below the thunk's frame where C called the thunk); below the
     * range a callback nested under a door whose entry knew it is told too. */
    uintptr_t here = b->c_sp;
    uintptr_t lo = 0, hi = 0;
    /* The range is asked of C's stack pointer where it called, the thunk's
     * frame top where C called the thunk, as a range is held, `(lo, hi]`:
     * asked of the thunk's record itself, a thunk whose record stood at the
     * range's lowest byte was in none, and the next entry, knowing no range,
     * checked nothing (lane bpp-land's first run of the alternation one level
     * past its deepest, 49 bytes below at exit 0). */
#if defined(_WIN32)
    bool known = hero_cb_c_range_tib(&b->c_tib, here, &lo, &hi);
#else
    bool known = hero_cb_c_range_in(t->own, c_top, &lo, &hi);
#endif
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
#if defined(_WIN32)
    HeroCbDoor *under = known && t->newest != NULL ? hero_cb_reached_win(t, b, hi) : NULL;
#else
    HeroCbDoor *under = known && t->newest != NULL ? hero_cb_reached_from(t, (uintptr_t)frame, here - 1, lo, hi) : NULL;
#endif
    if (under != NULL && under->occupant != NULL) under = NULL;
    /* Nested, it continues on its caller's runtime stack only where that
     * stack has at least the room left that C's had at the entry, which is
     * what the callback had there before this route; else it takes a stack
     * of its own, sized as a first entry's, so a deep alternation runs on a
     * chain of runtime stacks rather than one per level. */
#if defined(__aarch64__)
    uintptr_t copied = 0;
#elif defined(_WIN32)
    uintptr_t copied = (b->desc->hero_args + 15) & ~(uintptr_t)15;
#else
    /* Where C was handed the trampoline, exactly what C passed in memory, as
     * the stub copies it (`HERO_CB_RECORD`), rounded as it is: the count the
     * decision bounded where its C type does not count it (lane sysv). */
    uintptr_t copied = b->desc->hero_direct == 2                   ? b->bounded
                       : direct                                    ? b->desc->hero_args
                       : b->fp - b->c_sp < b->desc->hero_args ? b->fp - b->c_sp
                                                              : b->desc->hero_args;
    copied = (copied + 15) & ~(uintptr_t)15;
#endif
    /* Where the door's caller stands on the runtime stack: below it the
     * stack is free while C runs (on Windows the switch keeps it in the
     * door's frame on C's stack). On x86-64 the thunk's frame copied below
     * the entry must fit there too: under System V an aggregate C passes in
     * memory is copied whole, any size. */
    uintptr_t below = under != NULL ? hero_cb_door_keeps(under) : 0;
    if (under != NULL && below - under->owner->stack->lo < here - lo) under = NULL;
#if !defined(__aarch64__)
    if (under != NULL && below - under->owner->stack->lo < copied + 2 * sizeof(HeroCbEntry) + HERO_CB_RECORD_BYTES) {
        under = NULL;
    }
#else
    (void)copied;
#endif
    HeroCbStack *s;
    uintptr_t top;
    if (under != NULL) {
        s = under->owner->stack;
        top = below; /* below the door's switch frame the runtime stack is free while C runs */
        if (__builtin_expect(s->given != 0, 0)) hero_cb_whole_again(t, s);
    } else {
        size_t want = hero_cb_size_wanted(known, lo, here);
        s = hero_cb_take(t, want, here);
        top = s->hi;
        /* THE ROOM WANTED, TO THE BYTE (panel 263's R17): the entry stands
         * where it ends, less than a page below the top of a stack mapped or
         * kept for that room (`hero_cb_take`), so no callback runs with more
         * room than C's stack gave it, and a nested callback's choice of
         * continuing on its caller's stack compares the program's own frames
         * alone. */
        uintptr_t room = (uintptr_t)want & ~(uintptr_t)15;
        if (s->hi - s->lo > room) top = s->lo + room;
    }
    HeroCbEntry *e = (HeroCbEntry *)((top - sizeof(HeroCbEntry)) & ~(uintptr_t)15);
#if defined(_WIN32)
    /* The block names the runtime stack before an entry nested under a door
     * is written there: nested deep, the entry lies below the stack's
     * committed part, on its PAGE_GUARD page, which the system commits as the
     * stack's growth only where the block names that stack; written while it
     * named the decision stack, the touch was an unhandled
     * STATUS_GUARD_PAGE_VIOLATION (this lane's first alternation on the box,
     * `-O2` past 335 levels, exit 0x80000001 with nothing said). An entry that
     * takes a stack is written at its top, which the stack's mapping committed
     * and nothing decommits (`hero_cb_map`), so no PAGE_GUARD page lies under
     * it and the block goes on naming the decision stack, where the decision
     * runs (lane costcut, step 238e). */
    HeroCbTib r_tib = under != NULL ? under->owner->r_tib : hero_cb_stack_tib(s);
    if (under != NULL) hero_cb_tib_set(r_tib);
#endif
    e->who = who;
    e->ret = ret;
    e->frame = frame;
    e->top = c_top;
    e->under = under;
    e->stack = s;
    e->thread = t;
    e->c_sp = here;
    e->c_lo = known ? lo : 0;
    e->c_hi = known ? hi : 0;
    e->prev_current = *current;
#if defined(HERO_CB_ASAN)
    e->c_bottom = b->c_bottom;
    e->c_size = b->c_size;
    e->fake_c = b->fake_c;
    e->fake_own = NULL;
#endif
    /* The entry whole, then current, then its stack no longer the decision's
     * alone: a jump from here on finds it by its record or its decision. */
    HERO_CB_ORDER();
    *current = e;
    HERO_CB_ORDER();
    t->taking = NULL;
    if (under != NULL) under->occupant = e;
#if defined(_WIN32)
    /* Of what a door's C call runs with (`HERO_CB_WIN_KEPT`), what the stub
     * moved: C's rbp, its return address and its stack pointer, kept once for
     * every door the callback opens; the stub writes the registers C keeps
     * that nothing moved once this returns. The block's fields for both
     * stacks, and the runtime stack's named from here on. */
    uintptr_t *k = e->kept;
    k[1] = b->fp;
    k[HERO_CB_WIN_KEPT_RIP / 8] = b->lr;
    k[HERO_CB_WIN_KEPT_RSP / 8] = b->c_sp;
    e->c_tib = b->c_tib;
    e->r_tib = r_tib;
    /* And the decision stack named again where a nested entry named another,
     * for what the stub does there before it moves to the runtime stack,
     * which it names as it moves. */
    if (under != NULL) {
        /* the entry's own writes may have committed the page it stands on */
        e->r_tib.limit = hero_cb_tib_limit();
        hero_cb_tib_set(hero_cb_decide_tib(b));
    }
#endif
    return e;
}

#if defined(HERO_CB_MSAN)
#undef hero_cb_decide
/* The decision's door under MemorySanitizer (`HERO_CB_MSAN`, above). */
__attribute__((used, noinline, visibility("hidden"), disable_sanitizer_instrumentation)) HeroCbEntry *
hero_cb_decide(HeroCbDecided *b) {
    HeroCbMsanSlots kept;
    hero_cb_msan_keep(&kept);
    __msan_unpoison_param(1);
    HeroCbEntry *e = hero_cb_decide_c(b);
    hero_cb_msan_give_back(&kept);
    return e;
}
#endif

/* THE ENTRY'S END, on its runtime stack after the runner returned, its result
 * kept by the stub: the thread's Heroes code back where it was, the stack
 * given back where the entry took one, and the sanitizer told C's stack is
 * next, before the stub's switch back to it. */
static _Noreturn void hero_cb_moved(const char *who);

#if defined(HERO_CB_MSAN)
#define hero_cb_left hero_cb_left_c
#endif
__attribute__((used, noinline, visibility("hidden"))) void hero_cb_left(HeroCbEntry *e) {
    HeroCbThread *t = e->thread;
    if (t != &hero_cb_thread) hero_cb_moved(e->who);
    /* Its stack given back while it is still current, so a jump out of a
     * handler taken here finds it current and gives back nothing twice. */
    if (e->under != NULL) {
        if (e->under->occupant == e) e->under->occupant = NULL;
    } else {
        hero_cb_give(t, e->stack);
    }
    HERO_CB_ORDER();
    *t->current_at = e->prev_current; /* `hero_cb_current`: `t` is this thread's own record */
#if defined(HERO_CB_ASAN)
    hero_cb_asan_to(NULL, e->c_bottom, e->c_size, e->fake_c, NULL, NULL);
#endif
#if defined(_WIN32)
    hero_cb_limit_kept(e, hero_cb_tib_limit());
    hero_cb_tib_set(e->c_tib);
#endif
}
#if defined(HERO_CB_MSAN)
#undef hero_cb_left
/* The entry's end's door under MemorySanitizer (`HERO_CB_MSAN`, above): the
 * runner's result's shadow, in its slot, is kept across it. */
__attribute__((used, noinline, visibility("hidden"), disable_sanitizer_instrumentation)) void
hero_cb_left(HeroCbEntry *e) {
    HeroCbMsanSlots kept;
    hero_cb_msan_keep(&kept);
    __msan_unpoison_param(1);
    hero_cb_left_c(e);
    hero_cb_msan_give_back(&kept);
}
#endif

#if defined(HERO_CB_ASAN)
/* THE SANITIZER'S STACKS, told at each of the stub's switches from the stack
 * being left (`hero_cb_asan_to`): on entering the decision stack, C's stack
 * and its fake frames kept for the way back; and, where the decision is in
 * place, back to C's before the switch. */
__attribute__((used, noinline, visibility("hidden"))) void hero_cb_d_landed(HeroCbDecided *b) {
    uintptr_t top = (uintptr_t)b + HERO_CB_DECIDED_BYTES;
    size_t size = HERO_CB_THREAD_ABOVE(top)->decide_size;
#if !defined(_WIN32)
    /* C'S FAKE STACK MADE HERE WHERE IT HAS NONE, every signal held, and a
     * landing's doom destroyed (defect d-lane-route-sig2-3): its making,
     * left to C's first frame in a door's C call, could be interrupted by a
     * handler whose jump abandoned it there for good. */
    hero_fiber_settle_own();
    (void)__asan_get_current_fake_stack();
#endif
    hero_cb_asan_to(&b->fake_c, (const void *)(top - size), size, NULL, &b->c_bottom, &b->c_size);
#if !defined(_WIN32)
    /* C'S STACK AS IT IS, WHERE THE SANITIZER NAMED ANOTHER (defect
     * d-lane-sigdoor-1). After a jump this runtime never saw (the program's
     * own, out of a handler that interrupted a callback), the sanitizer still
     * names the stack told last, the callback's, and the entry's way back and
     * its doors told it that one again as C's: every later handler's
     * `__asan_handle_no_return` on C's stack was read against it. Where the
     * stack the sanitizer named does not hold the thunk's stack pointer, the
     * range C's stack is known by is told instead, so the next callback C
     * calls puts the sanitizer right again. */
    uintptr_t sp = b->c_sp, lo = 0, hi = 0;
    if ((sp < (uintptr_t)b->c_bottom || sp - (uintptr_t)b->c_bottom >= b->c_size) && hero_cb_c_range(sp, &lo, &hi)) {
        b->c_bottom = (const void *)lo;
        b->c_size = (size_t)(hi - lo);
    }
#endif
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
/* AND THE RUNTIME STACK'S FAKE STACK MADE HERE, every signal held, kept in
 * the entry (defect d-lane-route-sig2-3). Left to the runner's first frame,
 * every signal let through, an alarm taken while the sanitizer made it was
 * a jump out of the callback carrying the sanitizer's mark of one being made
 * (1) to C's stack, 816 to 984 tells a run in the watchdog on each of four
 * threads (Linux arm64 `--sanitize`), and the thread's end destroyed the 1.
 * No frame of its own on the stack whose fake stack its switch destroys. */
__attribute__((used, noinline, visibility("hidden"), no_sanitize("address"))) void hero_cb_r_to(HeroCbEntry *e) {
    hero_cb_asan_to(NULL, (const void *)e->stack->lo, (size_t)((uintptr_t)e - e->stack->lo), NULL, NULL, NULL);
    e->fake_own = __asan_get_current_fake_stack();
}
#define HERO_CB_ASAN_AT(call) call
#else
#define HERO_CB_ASAN_AT(call) ""
#endif

#if defined(__aarch64__)
/* The slot holding this thread's decision stack's top, into x11, or a branch
 * to the bare path (label 7) where none can be read. */
#if defined(__APPLE__)
#define HERO_CB_SLOT                                                                               \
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

/* The bytes the stub copies, `x14`, read from the descriptor (`x16`): where
 * C was handed the trampoline, exactly the bytes C passed in memory at its
 * stack pointer, which the descriptor counts (`HERO_CB_STACKED`, lane
 * widedirect), whatever C's frame pointer holds; where it was handed the
 * thunk, the thunk's frame, `x14` on entry, held to the descriptor's bound on
 * its outgoing arguments: the frame may also hold the copy of a record C
 * passes by its address, which the runner reads where it stands. Rounded up
 * to 16 bytes, so the stack pointer below the copy keeps the convention's
 * alignment (C passes 24 bytes of `wide`'s signature, and 41 of a packed
 * Darwin one): C's argument area is itself a multiple of 16 bytes at its
 * stack pointer, so the bytes past the count are C's own frame. Where C was
 * handed the trampoline and its bytes in memory cannot be counted (2), the
 * count the decision made, the record's tenth argument word
 * (`hero_cb_bound_copy`). x17 is no argument's. */
#define HERO_CB_BOUNDED                                                                               \
    "ldr x17, [x16, #24]\n"                                                                           \
    "ldr x16, [x16, #16]\n"                                                                           \
    "cmp x14, x16\n"                                                                                  \
    "csel x14, x16, x14, hi\n"                                                                        \
    "cmp x17, #1\n"                                                                                   \
    "csel x14, x16, x14, eq\n"                                                                        \
    "cmp x17, #2\n"                                                                                   \
    "b.ne 5f\n"                                                                                       \
    "ldr x14, [x29, #120]\n"                                                                          \
    "5:\n"                                                                                            \
    "add x14, x14, #15\n"                                                                             \
    "and x14, x14, #-16\n"

/* The same where no decision was made (the bare path below, x11 the frame
 * pointer the stub was handed and x13 the stack pointer): where C's bytes in
 * memory cannot be counted, C's own frame, between its stack pointer and its
 * frame pointer, held to the descriptor's bound, and nothing where the frame
 * pointer stands at or below the stack pointer, which no frame record of C's
 * does. */
#define HERO_CB_BOUNDED_BARE                                                                          \
    "ldr x17, [x16, #24]\n"                                                                           \
    "ldr x16, [x16, #16]\n"                                                                           \
    "cmp x14, x16\n"                                                                                  \
    "csel x14, x16, x14, hi\n"                                                                        \
    "cmp x11, x13\n"                                                                                  \
    "csel x14, xzr, x14, ls\n"                                                                        \
    "cmp x17, #1\n"                                                                                   \
    "csel x14, x16, x14, eq\n"                                                                        \
    "add x14, x14, #15\n"                                                                             \
    "and x14, x14, #-16\n"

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
 * and the unwinder cross by the CFI above.
 * WHERE C WAS HANDED THE TRAMPOLINE ITSELF (`HeroCbDesc.hero_direct`; panel
 * 263's item C, lane cposix) every word above is the same and names C's
 * own: x29 C's frame pointer, x30 its return address, the stack pointer its
 * own, C's call having written nothing on its stack; the descriptor counts
 * the copy, exactly the bytes C passed in memory at its stack pointer (panel
 * 263's R15, lane widedirect), none where it passed every argument in a
 * register; the record names C's frame pointer and return address, so the CFI above
 * describes a return straight into C, and the way back returns there. */
__asm__(".text\n.p2align 2\n.globl " HERO_CB_SYM(hero_cb_enter_s) "\n" HERO_CB_TYPE(hero_cb_enter_s)
        HERO_CB_SYM(hero_cb_enter_s) ":\n"
        ".cfi_startproc\n"
        HERO_CB_LANDS(hero_cb_runner_table)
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
        /* under the sanitizer, every signal but a fault's held from here,
         * through the decision, until the stack pointer stands on the stack
         * the runner runs on, the runtime's or C's (`HERO_CB_HOLD`), the mask
         * kept in the frame's last word: a handler run on the decision stack,
         * which no rule of the handlers' knows, was held not to have ended */
        HERO_CB_HELD("add x14, x29, #280\n" HERO_CB_HOLD("x14"))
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
        HERO_CB_HELD("ldr x14, [x29, #32]\nadd x14, x14, #280\n" HERO_CB_LET("x14"))
        "ldr x16, [x29, #32]\n"
        HERO_CB_RESTORE
        HERO_CB_LOCAL(hero_cb_runner_call) ":\n"
        "blr x17\n"
        HERO_CB_LOCAL(hero_cb_runner_called) ":\n"
        "stp x0, x1, [sp, #-96]!\n"
        "stp q0, q1, [sp, #16]\n"
        "stp q2, q3, [sp, #48]\n"
        /* under the sanitizer, every signal held from the way back's telling
         * until the stack pointer stands on C's stack, the mask kept in the
         * record's last word and given back there by the system's own call,
         * x0 and x1 kept across it */
        HERO_CB_HELD("add x14, x29, #40\n" HERO_CB_HOLD("x14"))
        "ldr x0, [x29, #24]\n"
        "bl " HERO_CB_SYM(hero_cb_left) "\n"
        "ldp q2, q3, [sp, #48]\n"
        "ldp q0, q1, [sp, #16]\n"
        "ldp x0, x1, [sp], #96\n"
        ".cfi_remember_state\n"
        "ldr x9, [x29, #16]\n"
        HERO_CB_HELD("add x14, x29, #40\n")
        "ldp x29, x30, [x29]\n"
        ".cfi_def_cfa w9, 0\n.cfi_restore w29\n.cfi_restore w30\n"
        "mov sp, x9\n"
        ".cfi_def_cfa wsp, 0\n"
        HERO_CB_HELD("mov x10, x0\nmov x11, x1\n" HERO_CB_LET("x14") "mov x0, x10\nmov x1, x11\n")
        "ret\n"
        ".cfi_restore_state\n"
        /* an unwind passes over the runner, what it unwinds in x0: the
         * callback ended, and the unwind sent on from C's stack, below C's
         * stack pointer, where the callback's record is written again, what
         * is unwound in its fifth word; or from here, where that has no room
         * for it or this frame is no callback's (`hero_cb_entry_passed`) */
        HERO_CB_LOCAL(hero_cb_runner_pad) ":\n"
        "str x0, [sp, #-16]!\n"
        HERO_CB_HELD("add x14, sp, #8\n" HERO_CB_HOLD("x14") "ldr x0, [sp]\n")
        "mov x1, x0\n"
        "mov x0, x29\n"
        "mov x2, sp\n"
        "bl " HERO_CB_SYM(hero_cb_entry_passed) "\n"
        HERO_CB_HELD("add x14, sp, #8\n")
        "cbnz x0, 5f\n"
        HERO_CB_HELD(HERO_CB_LET("x14"))
        "ldr x0, [sp], #16\n"
        "bl " HERO_CB_SYM(_Unwind_Resume) "\n"
        "brk #1\n"
        "5:\n"
        "mov x29, x0\n"
        "mov sp, x0\n"
        HERO_CB_HELD(HERO_CB_LET("x14"))
        "ldr x0, [x29, #32]\n"
        "bl " HERO_CB_SYM(_Unwind_Resume) "\n"
        "brk #1\n"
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
        HERO_CB_HELD("ldr x14, [x29, #32]\nadd x14, x14, #280\n" HERO_CB_LET("x14"))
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
        HERO_CB_BOUNDED_BARE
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
        ".cfi_endproc\n" HERO_CB_SIZE(hero_cb_enter_s) HERO_CB_TABLE(hero_cb_runner, hero_cb_enter_s));
#elif defined(__x86_64__) && !defined(_WIN32)
/* THE STUB ON x86-64 (System V; panel 263's R13 item 14), AArch64's above
 * instruction for instruction where the two machines allow. The trampoline
 * jumps here with the descriptor in r11, the thunk's frame record in rbp and
 * its call's return address at the stack pointer, the arguments in rdi, rsi,
 * rdx, rcx, r8, r9 and xmm0 to xmm7, and the thunk's outgoing arguments above
 * the return address, from C's stack pointer `c_sp` up to the thunk's frame
 * record. The decision stack's top is read from the thread pointer with no
 * call: a word of the executable's own thread-local block (`%fs`,
 * local-exec), Linux's, since Darwin is arm64 alone (feature 3172). Nothing is written on C's stack
 * before the decision; the decision stack's frame and the record on the
 * runtime stack both hold the thunk's rbp at their first word, its return
 * address at their second and `c_sp` at their fifth, so one CFI, three DWARF
 * expressions over rbp, describes the stub wherever its rbp names one. The way
 * back writes the thunk's rbp and return address just below `c_sp`, where the
 * thunk's call had put the return address, and pops and returns from there,
 * so the processor's return predictions stay paired. Where C was handed the
 * trampoline itself (lane cposix), the same words are C's own: its rbp, the
 * return address its call pushed, which a door's C call later stands on, and
 * its stack pointer above it; the bytes C passed in memory above its return
 * address copied, exactly as the descriptor counts them (panel 263's R15, lane
 * widedirect), and the way back writes C's return address where C's call had
 * put it. Where they cannot be counted (`hero_direct` 2), C is handed the
 * trampoline too since lane sysv (panel 263's R26), and the copy is the count
 * the decision bounded by the fold's bound, C's stack and what the system
 * says can be read (`hero_cb_bound_copy`): until then C was handed the thunk
 * there, whose saved rbp and call's return address stood below C's stack
 * where C called it with no room left. */
#define HERO_CB_TAKE                                                                                  \
    "movq %fs:hero_cb_dtop@tpoff, %r10\n"                                                             \
    "testq %r10, %r10\n"                                                                              \
    "jz 7f\n"                                                                                         \
    "movq $0, %fs:hero_cb_dtop@tpoff\n"
/* The decision stack given back from its frame at r10; rax and r10 are no
 * argument's. */
#define HERO_CB_GIVE                                                                                  \
    "leaq 272(%r10), %rax\n"                                                                          \
    "movq %rax, %fs:hero_cb_dtop@tpoff\n"

/* The record's CFI: the caller's stack pointer is the record's fifth word, its
 * rbp and return address the first two (DW_OP_breg6, rbp, then DW_OP_deref;
 * register 16 is the return address's column). */
#define HERO_CB_RECORD_CFI                                                                            \
    ".cfi_escape 0x0f, 0x03, 0x76, 0x20, 0x06\n"                                                      \
    ".cfi_escape 0x10, 0x06, 0x02, 0x76, 0x00\n"                                                      \
    ".cfi_escape 0x10, 0x10, 0x02, 0x76, 0x08\n"

/* The record at r10 from the decision frame at rbp (`entry` its third word),
 * the thunk's frame below `c_sp` copied below it (all of it: the System V
 * argument area holds an aggregate C passes in memory whole), or, where C was
 * handed the trampoline, the bytes above `c_sp` the descriptor counts, or
 * where they cannot be counted the count the decision bounded
 * (`HeroCbDecided.bounded`, `hero_cb_bound_copy`), from its highest
 * 16 bytes down, so a copy that would not fit lands in the guard first; then
 * the stack pointer below the copy and rbp on the record. Every register but
 * rbp and rsp is free here: the arguments wait in the decision frame. */
#define HERO_CB_RECORD(entry)                                                                         \
    "movq 0(%rbp), %r11\n"                                                                            \
    "movq %r11, 0(%r10)\n"                                                                            \
    "movq 8(%rbp), %r11\n"                                                                            \
    "movq %r11, 8(%r10)\n"                                                                            \
    "movq " entry ", 16(%r10)\n"                                                                      \
    "movq %rbp, 24(%r10)\n"                                                                           \
    "movq 32(%rbp), %r11\n"                                                                           \
    "movq %r11, 32(%r10)\n"                                                                           \
    "movq 0(%rbp), %rax\n"                                                                            \
    "subq %r11, %rax\n"                                                                               \
    "movq 48(%rbp), %rdx\n"                                                                           \
    "movq 16(%rdx), %rcx\n"                                                                           \
    "cmpq %rcx, %rax\n"                                                                               \
    "cmovaq %rcx, %rax\n"                                                                             \
    "cmpq $0, 24(%rdx)\n"                                                                             \
    "cmovneq %rcx, %rax\n"                                                                            \
    "cmpq $2, 24(%rdx)\n"                                                                             \
    "cmoveq 56(%rbp), %rax\n"                                                                         \
    "addq $15, %rax\n"                                                                                \
    "andq $-16, %rax\n"                                                                               \
    "movq %r10, %rsp\n"                                                                               \
    "subq %rax, %rsp\n"                                                                               \
    "3:\n"                                                                                            \
    "subq $16, %rax\n"                                                                                \
    "jb 4f\n"                                                                                         \
    "movups (%r11,%rax), %xmm8\n"                                                                     \
    "movups %xmm8, (%rsp,%rax)\n"                                                                     \
    "jmp 3b\n"                                                                                        \
    "4:\n"                                                                                            \
    "movq %r10, %rbp\n"

/* The argument registers back from the decision frame (its address the
 * record's fourth word), the runner into r11, and the decision stack given
 * back to its slot. */
#define HERO_CB_RESTORE                                                                               \
    "movq 24(%rbp), %r10\n"                                                                           \
    "movq 48(%r10), %r11\n"                                                                           \
    "movq (%r11), %r11\n"                                                                             \
    "movq 64(%r10), %rdi\n"                                                                           \
    "movq 72(%r10), %rsi\n"                                                                           \
    "movq 80(%r10), %rdx\n"                                                                           \
    "movq 88(%r10), %rcx\n"                                                                           \
    "movq 96(%r10), %r8\n"                                                                            \
    "movq 104(%r10), %r9\n"                                                                           \
    "movaps 112(%r10), %xmm0\n"                                                                       \
    "movaps 128(%r10), %xmm1\n"                                                                       \
    "movaps 144(%r10), %xmm2\n"                                                                       \
    "movaps 160(%r10), %xmm3\n"                                                                       \
    "movaps 176(%r10), %xmm4\n"                                                                       \
    "movaps 192(%r10), %xmm5\n"                                                                       \
    "movaps 208(%r10), %xmm6\n"                                                                       \
    "movaps 224(%r10), %xmm7\n" HERO_CB_GIVE

/* Back to the thunk from the record at rbp, the result in rax, rdx, xmm0 and
 * xmm1 untouched: its rbp and return address written just below `c_sp`;
 * `there` is what runs once the stack pointer stands on C's stack (the mask
 * given back, under the sanitizer, on the way back from a runtime stack). */
#define HERO_CB_BACK(there)                                                                           \
    "movq 32(%rbp), %r10\n"                                                                           \
    "movq 8(%rbp), %r11\n"                                                                            \
    "movq %r11, -8(%r10)\n"                                                                           \
    "movq 0(%rbp), %r11\n"                                                                            \
    "movq %r11, -16(%r10)\n"                                                                          \
    ".cfi_remember_state\n"                                                                           \
    "leaq -16(%r10), %rsp\n"                                                                          \
    ".cfi_def_cfa %rsp, 16\n.cfi_offset %rbp, -16\n.cfi_offset 16, -8\n"                              \
    there                                                                                             \
    "popq %rbp\n"                                                                                     \
    ".cfi_def_cfa_offset 8\n.cfi_restore %rbp\n"                                                      \
    "retq\n"                                                                                          \
    ".cfi_restore_state\n"

__asm__(".text\n.p2align 4\n.globl " HERO_CB_SYM(hero_cb_enter_s) "\n" HERO_CB_TYPE(hero_cb_enter_s)
        HERO_CB_SYM(hero_cb_enter_s) ":\n"
        ".cfi_startproc\n"
        HERO_CB_LANDS(hero_cb_runner_table)
        ".cfi_remember_state\n"
        HERO_CB_TAKE
        "leaq -272(%r10), %r10\n"
        "movq %rbp, 0(%r10)\n"
        "movq %r11, 48(%r10)\n"
        "movq (%rsp), %r11\n"
        "movq %r11, 8(%r10)\n"
        "leaq 8(%rsp), %r11\n"
        "movq %r11, 32(%r10)\n"
        "movq %rax, 40(%r10)\n"
        "movq %rdi, 64(%r10)\n"
        "movq %rsi, 72(%r10)\n"
        "movq %rdx, 80(%r10)\n"
        "movq %rcx, 88(%r10)\n"
        "movq %r8, 96(%r10)\n"
        "movq %r9, 104(%r10)\n"
        "movaps %xmm0, 112(%r10)\n"
        "movaps %xmm1, 128(%r10)\n"
        "movaps %xmm2, 144(%r10)\n"
        "movaps %xmm3, 160(%r10)\n"
        "movaps %xmm4, 176(%r10)\n"
        "movaps %xmm5, 192(%r10)\n"
        "movaps %xmm6, 208(%r10)\n"
        "movaps %xmm7, 224(%r10)\n"
        "movq %r10, %rbp\n"
        HERO_CB_RECORD_CFI
        /* under the sanitizer, AArch64's mask: held from here, through the
         * decision, until the stack pointer stands on the runner's stack, kept
         * in the frame's last word */
        HERO_CB_HELD(HERO_CB_HOLD("264(%rbp)") "movq %rbp, %r10\n")
        "movq %r10, %rsp\n"
        HERO_CB_ASAN_AT("movq %rbp, %rdi\ncallq " HERO_CB_SYM(hero_cb_d_landed) "\n")
        "movq %rbp, %rdi\n"
        "callq " HERO_CB_SYM(hero_cb_decide) "\n"
        "testq %rax, %rax\n"
        "jz 8f\n"
        "movq %rax, 16(%rbp)\n"
        HERO_CB_ASAN_AT("movq %rax, %rdi\ncallq " HERO_CB_SYM(hero_cb_r_to) "\nmovq 16(%rbp), %rax\n")
        /* switched: the record below the entry, the arguments below it */
        "leaq -48(%rax), %r10\n"
        HERO_CB_RECORD("%rax")
        HERO_CB_HELD("movq 24(%rbp), %r11\n" HERO_CB_LET("264(%r11)"))
        HERO_CB_RESTORE
        HERO_CB_LOCAL(hero_cb_runner_call) ":\n"
        "callq *%r11\n"
        HERO_CB_LOCAL(hero_cb_runner_called) ":\n"
        "subq $48, %rsp\n"
        "movq %rax, 0(%rsp)\n"
        "movq %rdx, 8(%rsp)\n"
        "movaps %xmm0, 16(%rsp)\n"
        "movaps %xmm1, 32(%rsp)\n"
        /* the way back's mask, kept in the record's last word and given back
         * on C's stack, rax and rdx kept across the system's call */
        HERO_CB_HELD(HERO_CB_HOLD("40(%rbp)"))
        "movq 16(%rbp), %rdi\n"
        "callq " HERO_CB_SYM(hero_cb_left) "\n"
        "movq 0(%rsp), %rax\n"
        "movq 8(%rsp), %rdx\n"
        "movaps 16(%rsp), %xmm0\n"
        "movaps 32(%rsp), %xmm1\n"
        HERO_CB_BACK(HERO_CB_HELD("movq %rax, %r8\nmovq %rdx, %r9\n" HERO_CB_LET("40(%rbp)")
                                  "movq %r8, %rax\nmovq %r9, %rdx\n"))
        /* an unwind passes over the runner, what it unwinds in rax: AArch64's
         * landing, above, what is unwound kept in the record's fourth word */
        HERO_CB_LOCAL(hero_cb_runner_pad) ":\n"
        "subq $16, %rsp\n"
        "movq %rax, 0(%rsp)\n"
        HERO_CB_HELD(HERO_CB_HOLD("8(%rsp)"))
        "movq %rbp, %rdi\n"
        "movq 0(%rsp), %rsi\n"
        "movq %rsp, %rdx\n"
        "callq " HERO_CB_SYM(hero_cb_entry_passed) "\n"
        "testq %rax, %rax\n"
        "jnz 5f\n"
        HERO_CB_HELD(HERO_CB_LET("8(%rsp)"))
        "movq 0(%rsp), %rdi\n"
        "addq $16, %rsp\n"
        "callq " HERO_CB_SYM(_Unwind_Resume) "@PLT\n"
        "ud2\n"
        "5:\n"
        "movq %rsp, %r8\n"
        "movq %rax, %rbp\n"
        "movq %rax, %rsp\n"
        HERO_CB_HELD(HERO_CB_LET("8(%r8)"))
        "movq 24(%rbp), %rdi\n"
        "callq " HERO_CB_SYM(_Unwind_Resume) "@PLT\n"
        "ud2\n"
        /* in place, decided: the sanitizer told first, then the record and
         * the arguments on C's stack, below the two words the way back
         * writes */
        "8:\n"
        HERO_CB_ASAN_AT("movq %rbp, %rdi\ncallq " HERO_CB_SYM(hero_cb_d_leaving) "\n")
        "movq 32(%rbp), %r10\n"
        "subq $64, %r10\n"
        "andq $-16, %r10\n"
        HERO_CB_RECORD("$0")
        HERO_CB_HELD("movq 24(%rbp), %r11\n" HERO_CB_LET("264(%r11)"))
        HERO_CB_RESTORE
        "callq *%r11\n"
        HERO_CB_BACK("")
        ".cfi_restore_state\n"
        /* bare: no decision stack; the registers are still the arguments.
         * The record is built on C's stack where the in-place one is, its
         * fifth word C's stack pointer as on every other path, which the
         * runner's question reads where C was handed the trampoline
         * (`HERO_CB_RECORD_SP`); until lane cposix a plain frame stood here,
         * whose fifth word was C's own. rax, r10 and xmm8 are no argument's,
         * and r11 holds the descriptor until the runner's call. Where C's
         * bytes in memory cannot be counted (`hero_direct` 2) and no decision
         * can ask the system, the copy is held to the bound and to the page
         * C's call wrote its return address in, which is mapped since that
         * call wrote there: C's frame pointer may be no frame record on
         * x86-64, so it bounds nothing here (lane sysv). */
        "7:\n"
        "movq %rsp, %rax\n"
        ".cfi_def_cfa %rax, 8\n"
        "leaq 8(%rax), %rax\n"
        ".cfi_def_cfa %rax, 0\n"
        "leaq -64(%rax), %r10\n"
        "andq $-16, %r10\n"
        "movq %rbp, 0(%r10)\n"
        "movq -8(%rax), %xmm8\n"
        "movq %xmm8, 8(%r10)\n"
        "movq $0, 16(%r10)\n"
        "movq $0, 24(%r10)\n"
        "movq %rax, 32(%r10)\n"
        "movq %r10, %rbp\n"
        HERO_CB_RECORD_CFI
        "movq %r10, %rsp\n"
        "movq 32(%rbp), %r10\n"
        "movq 0(%rbp), %rax\n"
        "subq %r10, %rax\n"
        "cmpq 16(%r11), %rax\n"
        "cmovaq 16(%r11), %rax\n"
        "cmpq $0, 24(%r11)\n"
        "cmovneq 16(%r11), %rax\n"
        "cmpq $2, 24(%r11)\n"
        "jne 9f\n"
        "leaq -8(%r10), %rax\n"
        "orq $4095, %rax\n"
        "leaq 1(%rax), %rax\n"
        "subq %r10, %rax\n"
        "andq $-16, %rax\n"
        "cmpq 16(%r11), %rax\n"
        "cmovaq 16(%r11), %rax\n"
        "9:\n"
        "addq $15, %rax\n"
        "andq $-16, %rax\n"
        "subq %rax, %rsp\n"
        "5:\n"
        "subq $16, %rax\n"
        "jb 6f\n"
        "movups (%r10,%rax), %xmm8\n"
        "movups %xmm8, (%rsp,%rax)\n"
        "jmp 5b\n"
        "6:\n"
        "callq *(%r11)\n"
        HERO_CB_BACK("")
        ".cfi_endproc\n" HERO_CB_SIZE(hero_cb_enter_s) HERO_CB_TABLE(hero_cb_runner, hero_cb_enter_s));
#elif defined(__x86_64__) && defined(_WIN32)
/* THE STUB ON WINDOWS x64 (panel 263's R13 item 15), the System V stub's
 * steps in Microsoft's convention: the arguments in rcx, rdx, r8, r9 and xmm0
 * to xmm3, the fifth on at C's stack pointer plus 32 (above the four words of
 * home space the callee owns), at most `HERO_CB_ARGS` bytes of them, every
 * parameter one 8-byte slot. C calls it through the trampoline itself, with
 * no thunk of a frame between (`HERO_CB_HANDED`, `heroes_runtime.h`), so C's
 * stack holds of the callback the call's return address alone. The decision
 * stack's slot is this image's thread-local `hero_cb_dtop`, read with no
 * call. The registers C keeps go where a door's C call reads them
 * (`HERO_CB_WIN_KEPT`): rbp in the record's first word; rbx, rsi, rdi and r12
 * to r15 beside the arguments too, for the nesting walk the decision may make
 * (`hero_cb_reached_win`); and, once the decision returns an entry, all of
 * them but rbp straight into the entry, xmm6 to xmm15 with them, none moved
 * by the stub and each kept by the decision as the convention bids. Then the
 * block's stack fields as C
 * left them, the block naming the decision stack before the stub's first
 * call there (`hero_cb_decide`), the runtime stack as the stub moves there,
 * and C's again as it moves back to run an entry in place.
 *
 * Its unwind data: the entry is a leaf until rbp names the decision frame
 * (nothing of C's stack moved, so the system's rule for a function with no
 * table entry describes it); from there the body (`hero_cb_enter_body`)
 * describes every frame it makes the same way, with rbp the frame register: a
 * push of rbp below a machine frame, whose saved stack pointer is the record's
 * fifth word, C's stack pointer after its call, and whose return address is
 * its second. The decision frame, the record on a runtime stack and the
 * record made in place on C's stack hold those at the same places, so the
 * system's unwinder crosses from the runtime stack to C's frames wherever the
 * body stands. An exception's dispatch does not cross: it walks one stack, and
 * what it finds at the body is `hero_cb_enter_fault`, its handler. The bare
 * path (no decision stack) is a frame of its own, pushed rbp and a frame
 * register. */
#define HERO_CB_W_RECORD(entry)                                                                       \
    "movq 0(%rbp), %r11\n"                                                                            \
    "movq %r11, 0(%r10)\n"                                                                            \
    "movq 8(%rbp), %r11\n"                                                                            \
    "movq %r11, 8(%r10)\n"                                                                            \
    "movq " entry ", 16(%r10)\n"                                                                      \
    "movq %rbp, 24(%r10)\n"                                                                           \
    "movq 32(%rbp), %r11\n"                                                                           \
    "movq %r11, 32(%r10)\n"                                                                           \
    "movq 48(%rbp), %rcx\n"                                                                           \
    "movq 16(%rcx), %rax\n"                                                                           \
    "addq $15, %rax\n"                                                                                \
    "andq $-16, %rax\n"                                                                               \
    "leaq -32(%r10), %rsp\n"                                                                          \
    "subq %rax, %rsp\n"                                                                               \
    "3:\n"                                                                                            \
    "subq $16, %rax\n"                                                                                \
    "jb 4f\n"                                                                                         \
    "movups 32(%r11,%rax), %xmm4\n"                                                                   \
    "movups %xmm4, 32(%rsp,%rax)\n"                                                                   \
    "jmp 3b\n"                                                                                        \
    "4:\n"                                                                                            \
    "movq %r10, %rbp\n"

#define HERO_CB_W_RESTORE                                                                             \
    "movq 24(%rbp), %r10\n"                                                                           \
    "movq 48(%r10), %r11\n"                                                                           \
    "movq (%r11), %r11\n"                                                                             \
    "movq 64(%r10), %rcx\n"                                                                           \
    "movq 72(%r10), %rdx\n"                                                                           \
    "movq 80(%r10), %r8\n"                                                                            \
    "movq 88(%r10), %r9\n"                                                                            \
    "movaps 112(%r10), %xmm0\n"                                                                       \
    "movaps 128(%r10), %xmm1\n"                                                                       \
    "movaps 144(%r10), %xmm2\n"                                                                       \
    "movaps 160(%r10), %xmm3\n"                                                                       \
    "movq 40(%r10), %rax\n"                                                                           \
    "leaq 304(%r10), %r10\n"                                                                          \
    "movq %r10, (%rax)\n"

/* Back to the thunk: its rbp and return address written just below C's
 * stack pointer, popped and returned from there, an epilogue the unwinder
 * reads as one. */
#define HERO_CB_W_BACK                                                                                \
    "movq 32(%rbp), %r10\n"                                                                           \
    "movq 8(%rbp), %r11\n"                                                                            \
    "movq %r11, -8(%r10)\n"                                                                           \
    "movq 0(%rbp), %r11\n"                                                                            \
    "movq %r11, -16(%r10)\n"                                                                          \
    "leaq -16(%r10), %rsp\n"                                                                          \
    "popq %rbp\n"                                                                                     \
    "retq\n"

__asm__(".text\n.p2align 4\n.globl " HERO_CB_SYM(hero_cb_enter_s) "\n" HERO_CB_TYPE(hero_cb_enter_s)
        HERO_CB_SYM(hero_cb_enter_s) ":\n"
        "movl _tls_index(%rip), %eax\n"
        "movq %gs:0x58, %r10\n"
        "movq (%r10,%rax,8), %r10\n"
        "leaq hero_cb_dtop@SECREL32(%r10), %r10\n"
        "movq (%r10), %rax\n"
        "testq %rax, %rax\n"
        "jz " HERO_CB_SYM(hero_cb_enter_bare) "\n"
        "movq $0, (%r10)\n"
        "leaq -304(%rax), %rax\n"
        "movq %rbp, 0(%rax)\n"
        "movq %r11, 48(%rax)\n"
        "movq %r10, 40(%rax)\n"
        "movq (%rsp), %r11\n"
        "movq %r11, 8(%rax)\n"
        "leaq 8(%rsp), %r11\n"
        "movq %r11, 32(%rax)\n"
        "movq %rcx, 64(%rax)\n"
        "movq %rdx, 72(%rax)\n"
        "movq %r8, 80(%rax)\n"
        "movq %r9, 88(%rax)\n"
        "movq %rbx, 96(%rax)\n"
        "movq %rsi, 104(%rax)\n"
        "movaps %xmm0, 112(%rax)\n"
        "movaps %xmm1, 128(%rax)\n"
        "movaps %xmm2, 144(%rax)\n"
        "movaps %xmm3, 160(%rax)\n"
        "movq %rdi, 176(%rax)\n"
        "movq %r12, 184(%rax)\n"
        "movq %r13, 192(%rax)\n"
        "movq %r14, 200(%rax)\n"
        "movq %r15, 208(%rax)\n"
        "movq %gs:0x8, %r10\n"
        "movq %r10, 272(%rax)\n"
        "movq %gs:0x10, %r10\n"
        "movq %r10, 280(%rax)\n"
        "movq %gs:0x1478, %r10\n"
        "movq %r10, 288(%rax)\n"
        "leaq 304(%rax), %r10\n"
        "movq %r10, %gs:0x8\n"
        "subq $131072, %r10\n"
        "movq %r10, %gs:0x10\n"
        "subq $262144, %r10\n"
        "movq %r10, %gs:0x1478\n"
        "movq %rax, %rbp\n"
        ".p2align 4\n.globl " HERO_CB_SYM(hero_cb_enter_body) "\n" HERO_CB_TYPE(hero_cb_enter_body)
        HERO_CB_SYM(hero_cb_enter_body) ":\n"
        ".seh_proc " HERO_CB_SYM(hero_cb_enter_body) "\n"
        ".seh_handler " HERO_CB_SYM(hero_cb_enter_fault) ", @except\n"
        ".seh_pushframe\n"
        ".seh_pushreg %rbp\n"
        ".seh_setframe %rbp, 0\n"
        ".seh_endprologue\n"
        "leaq -32(%rbp), %rsp\n"
        HERO_CB_ASAN_AT("movq %rbp, %rcx\ncallq " HERO_CB_SYM(hero_cb_d_landed) "\n")
        "movq %rbp, %rcx\n"
        "callq " HERO_CB_SYM(hero_cb_decide) "\n"
        "testq %rax, %rax\n"
        "jz 8f\n"
        "movq %rax, 16(%rbp)\n"
        HERO_CB_ASAN_AT("movq %rax, %rcx\ncallq " HERO_CB_SYM(hero_cb_r_to) "\nmovq 16(%rbp), %rax\n")
        "movq 112(%rax), %r10\n"
        "movq %r10, %gs:0x10\n"
        "movq 120(%rax), %r10\n"
        "movq %r10, %gs:0x1478\n"
        "movq 104(%rax), %r10\n"
        "movq %r10, %gs:0x8\n"
        /* what a door's C call runs with, the registers C keeps that nothing
         * moved, C's still: the stub touches none of them and the decision
         * and the sanitizer's call keep them (`HERO_CB_WIN_KEPT`, from 128 in
         * the entry); written with the block naming the runtime stack */
        "movq %rbx, 128(%rax)\n"
        "movq %rsi, 144(%rax)\n"
        "movq %rdi, 152(%rax)\n"
        "movq %r12, 160(%rax)\n"
        "movq %r13, 168(%rax)\n"
        "movq %r14, 176(%rax)\n"
        "movq %r15, 184(%rax)\n"
        "movaps %xmm6, 192(%rax)\n"
        "movaps %xmm7, 208(%rax)\n"
        "movaps %xmm8, 224(%rax)\n"
        "movaps %xmm9, 240(%rax)\n"
        "movaps %xmm10, 256(%rax)\n"
        "movaps %xmm11, 272(%rax)\n"
        "movaps %xmm12, 288(%rax)\n"
        "movaps %xmm13, 304(%rax)\n"
        "movaps %xmm14, 320(%rax)\n"
        "movaps %xmm15, 336(%rax)\n"
        "leaq -48(%rax), %r10\n"
        HERO_CB_W_RECORD("%rax")
        HERO_CB_W_RESTORE
        "callq *%r11\n"
        "subq $64, %rsp\n"
        "movq %rax, 32(%rsp)\n"
        "movaps %xmm0, 48(%rsp)\n"
        "movq 16(%rbp), %rcx\n"
        "callq " HERO_CB_SYM(hero_cb_left) "\n"
        "movq 32(%rsp), %rax\n"
        "movaps 48(%rsp), %xmm0\n"
        HERO_CB_W_BACK
        "8:\n"
        HERO_CB_ASAN_AT("movq %rbp, %rcx\ncallq " HERO_CB_SYM(hero_cb_d_leaving) "\n")
        "movq 280(%rbp), %r10\n"
        "movq %r10, %gs:0x10\n"
        "movq 288(%rbp), %r10\n"
        "movq %r10, %gs:0x1478\n"
        "movq 272(%rbp), %r10\n"
        "movq %r10, %gs:0x8\n"
        "movq 32(%rbp), %r10\n"
        "subq $64, %r10\n"
        "andq $-16, %r10\n"
        HERO_CB_W_RECORD("$0")
        HERO_CB_W_RESTORE
        "callq *%r11\n"
        HERO_CB_W_BACK
        ".seh_endproc\n"
        ".p2align 4\n.globl " HERO_CB_SYM(hero_cb_enter_bare) "\n" HERO_CB_TYPE(hero_cb_enter_bare)
        HERO_CB_SYM(hero_cb_enter_bare) ":\n"
        ".seh_proc " HERO_CB_SYM(hero_cb_enter_bare) "\n"
        "pushq %rbp\n"
        ".seh_pushreg %rbp\n"
        "movq %rsp, %rbp\n"
        ".seh_setframe %rbp, 0\n"
        ".seh_endprologue\n"
        "movq 16(%r11), %rax\n"
        "addq $15, %rax\n"
        "andq $-16, %rax\n"
        "subq %rax, %rsp\n"
        "subq $32, %rsp\n"
        "andq $-16, %rsp\n"
        "leaq 48(%rbp), %r10\n"
        "5:\n"
        "subq $16, %rax\n"
        "jb 6f\n"
        "movups (%r10,%rax), %xmm4\n"
        "movups %xmm4, 32(%rsp,%rax)\n"
        "jmp 5b\n"
        "6:\n"
        "callq *(%r11)\n"
        "leaq 0(%rbp), %rsp\n"
        "popq %rbp\n"
        "retq\n"
        ".seh_endproc\n");
#endif

/* THE DOOR, opened from a runtime stack (`heroes_runtime.h`'s door per
 * extern): the C call is made by `hero_cb_door_switch` at the address this
 * returns, just below where C called the callback (the thunk's frame where C
 * called the thunk) on the stack C entered the callback on, where the
 * callback's own frame would have stood had C run it there, and
 * `HERO_CB_DOOR_APART` bytes under it, so that the switch's own stack pointer
 * at its call, the number an unwinder knows its frame by, is never the one of
 * the C function that called the callback; `x` is the door's record of the
 * call, its first word the one the switch writes its frame's address into. */
void *hero_cb_door_open(HeroCbDoorSpace *space, void *x) {
    HeroCbThread *t = &hero_cb_thread;
    void **current = t->current_at; /* `hero_cb_current`: a door is called where it says a callback runs */
    HeroCbEntry *e = (HeroCbEntry *)*current;
    HeroCbDoor *d = (HeroCbDoor *)space;
    uintptr_t here = (uintptr_t)__builtin_frame_address(0);
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
    /* Every signal held from here until the switch's stack pointer stands
     * on C's stack (`HERO_CB_HOLD`'s comment), the door half open meanwhile. */
    hero_cb_hold_slot(&d->mask);
#endif
#if !defined(_WIN32)
    /* A DOOR OPENS ONLY WHERE ITS CALLBACK RUNS (defect d-lane-sigdoor-1). The
     * thread's current callback is the one whose code calls, and that code
     * runs on its runtime stack; a door called from any other stack shows the
     * current callback was left by a jump this runtime never saw, made while
     * nothing decided where the caller runs (a decision a jump out of a
     * handler abandoned leaves no stack to decide on until the next jump it
     * sees). Its C call made where the left callback had stood would run over
     * C's live frames there: so it is made where the door is, below the frame
     * its switch is about to make, as a call from C's own stack is, and the left
     * callback is current no longer. */
    if (here < e->stack->lo || here >= e->stack->hi) {
        e->stack->saved = 1; /* its frames below its last door may run again */
        *current = NULL;
        d->owner = NULL;
        d->occupant = NULL;
        d->thread = t;
        d->newer = NULL;
        d->older = NULL;
        d->rec_at = (const uintptr_t *)x;
        d->left_at = 0;
        *(uintptr_t *)x = (uintptr_t)d;
#if !defined(__aarch64__)
        t->pending = x;
#endif
        return (void *)((here - HERO_CB_DOOR_HERE) & ~(uintptr_t)15);
    }
#endif
    uintptr_t c_top = e->c_sp & ~(uintptr_t)15;
#if !defined(_WIN32)
    c_top -= HERO_CB_DOOR_APART;
#endif
    uintptr_t room = HERO_CB_DOOR_ROOM;
    if (e->c_lo != 0 && (c_top < e->c_lo || c_top - e->c_lo < room)) {
        hero_cb_told(e->who, c_top > e->c_lo ? c_top - e->c_lo : 0, room, HERO_CB_AT_DOOR);
    }
    d->owner = e;
    d->occupant = NULL;
    /* Of this frame, not of `d`: a door's record may lie in one of the
     * sanitizer's fake frames, which is no place on the stack. */
    e->stack->deep = here;
    d->thread = t;
    d->c_top = c_top;
    d->rec_at = (const uintptr_t *)x;
#if !defined(_WIN32)
    d->left_at = 0;
    /* A CALLBACK OPENING A DOOR RUNS ON PAST EVERY DOOR OF ITS OWN still open
     * (defect d-lane-ci14-triage-3): its code runs again only once a door's C
     * call returned, or was left for good by a jump, so a C call of its own a
     * jump left for another stack (`hero_cb_left_for`) is waited for no
     * longer, and no landing among its old frames switches back into it. */
    if (t->any_left) {
        bool any = false;
        uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
        for (HeroCbDoor *o = t->newest; o != NULL; o = o->older) {
            HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
            if (o->owner == e) o->left_at = 0;
            if (o->left_at != 0) any = true;
        }
        t->any_left = any;
    }
#endif
    /* The door, which its switch reads here before writing its frame, no
     * frame's address: a walk that asks this door in between finds nothing. */
    *(uintptr_t *)x = (uintptr_t)d;
    /* Whole before it is linked (defect d-lane-sig5-1: linked first, a jump
     * out of a handler taken here left the thread's list naming a door whose
     * record was the frame's old bytes, which the next jump's hook read). */
    d->newer = NULL;
    d->older = t->newest;
    HERO_CB_ORDER();
    t->newest = d;
    HERO_CB_ORDER();
    if (d->older != NULL) d->older->newer = d;
#if defined(_WIN32)
    hero_cb_pend = d;
#elif !defined(__aarch64__)
    t->pending = x;
#endif
    *current = NULL;
#if defined(HERO_CB_ASAN)
    d->fake_r = NULL;
    hero_cb_asan_to(&d->fake_r, e->c_bottom, e->c_size, e->fake_c, &e->r_bottom, &e->r_size);
    /* The runtime stack's, as the door keeps it, the entry's too. */
    if ((uintptr_t)d->fake_r > 1) e->fake_own = d->fake_r;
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

/* C returned into the door `d` over a callback nested under it, which it
 * jumped over: called by the door's return with the stack pointer below every
 * frame that callback left (`HERO_CB_DOOR_OCCUPANT`), on the runtime stack,
 * which the sanitizer is not told yet. */
#if defined(HERO_CB_MSAN)
#define hero_cb_door_over hero_cb_door_over_c
#endif
__attribute__((used, noinline, visibility("hidden"))) void hero_cb_door_over(HeroCbDoor *d) {
    if (d->thread != &hero_cb_thread) hero_cb_moved(d->owner->who);
    hero_cb_abandon_under(d, true);
#if defined(_WIN32)
    /* and in the block, which names this stack already: the door's return
     * wrote there what stood before the callback C jumped over */
    hero_cb_tib_lower(d->owner->r_tib.limit);
#endif
}
#if defined(HERO_CB_MSAN)
#undef hero_cb_door_over
/* Its door under MemorySanitizer (`HERO_CB_MSAN`, above): the shadow of what C
 * returned, in its slot, is kept across it. */
__attribute__((used, noinline, visibility("hidden"), disable_sanitizer_instrumentation)) void
hero_cb_door_over(HeroCbDoor *d) {
    HeroCbMsanSlots kept;
    hero_cb_msan_keep(&kept);
    __msan_unpoison_param(1);
    hero_cb_door_over_c(d);
    hero_cb_msan_give_back(&kept);
}
#endif

void hero_cb_door_close(HeroCbDoorSpace *space) {
    HeroCbDoor *d = (HeroCbDoor *)space;
    if (d->thread != &hero_cb_thread) hero_cb_moved(d->owner != NULL ? d->owner->who : NULL);
    if (d->owner == NULL) {
        /* Made where the door is (`hero_cb_door_open`): nothing to close. */
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
        hero_cb_let_slot(&d->mask);
#endif
        return;
    }

#if defined(HERO_CB_ASAN)
    HeroCbEntry *e = d->owner;
    hero_cb_asan_to(&e->fake_c, e->r_bottom, e->r_size, d->fake_r, NULL, NULL);
#endif
    *d->thread->current_at = d->owner; /* `hero_cb_current`: this thread's, asked above */
    /* None stands, the door's return having asked, but where a handler taken
     * since has left one. */
    if (d->occupant != NULL) hero_cb_abandon_under(d, true);
    hero_cb_unlink(d);
    /* The callback runs on from here: its stack counted whole again where the
     * room was full while it waited (defect 3474). */
    if (__builtin_expect(d->owner->stack->given != 0, 0)) hero_cb_whole_again(d->thread, d->owner->stack);
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
    /* The signals held since the switch's stack pointer left C's stack given
     * back, the switch told and the door closed. */
    hero_cb_let_slot(&d->mask);
#endif
}

#if !defined(_WIN32)
/* WHAT AN UNWIND OF C'S PASSES OVER, ENDED (defect 3520; the two landings
 * above, `HERO_CB_LANDS`). Of a door, what its close does but one thing: the
 * callback does not run on, so its stack is not counted whole again, which
 * may stop the program where the room is full; and the frames the unwind is
 * about to leave on the runtime stack are unpoisoned with those C left, since
 * the landings of the program's own functions stand over them next. */
#if defined(HERO_CB_MSAN)
#define hero_cb_door_known hero_cb_door_known_c
#define hero_cb_door_passed hero_cb_door_passed_c
#define hero_cb_entry_passed hero_cb_entry_passed_c
#endif
/* WHETHER THE FRAME AN UNWIND LANDED IN IS THE SWITCH OF AN OPEN DOOR of this
 * thread's, told by the address the switch wrote (`HeroCbDoor.rec_at`), before
 * a word of that frame is read. A C++ exception thrown out of a signal's
 * handler unwinds from an instruction that is no call, which no unwind table
 * promises anything of: on macOS a function interrupted before its first call
 * was walked as if it had made no frame, and the registers named another's
 * (16 of 700 processes at `-O2`, a return address read as a door). Such a
 * landing closes nothing and sends the unwind on, as the walk that came first
 * went on; so does one of a door in no list, whose callback C had left
 * (`hero_cb_door_open`), and one of this runtime's own unwind. Called on C's
 * stack, where the door's call began, and every frame below has ended.
 *
 * AND OF ANOTHER THREAD'S, where C's coroutine waited inside a callback and
 * another thread resumed it, which threw there: no list of this thread's names
 * that door, so until this was asked the landing did nothing, and the next
 * callback read a door that was gone, exit 134 at a null address. Such a
 * callback's *return* is refused in words (`hero_cb_moved`), and so is this,
 * by `hero_cb_door_passed`. It is asked last and rarely, of every stack this
 * runtime mapped (`hero_cb_bounds_of`): the frame has to stand on one, the door
 * its switch kept there on the same, and that door to name this frame. */
#if defined(__aarch64__)
#define HERO_CB_DOOR_KEPT(frame) ((frame) + 24)
#else
#define HERO_CB_DOOR_KEPT(frame) ((frame) - 16)
#endif
__attribute__((no_sanitize("address"))) static bool hero_cb_door_elsewhere(uintptr_t frame) {
    uintptr_t lo = 0, hi = 0;
    if ((frame & (sizeof(uintptr_t) - 1)) != 0 || !hero_cb_bounds_of(frame, &lo, &hi)) return false;
    uintptr_t kept = HERO_CB_DOOR_KEPT(frame);
    if (kept < lo || kept + sizeof(uintptr_t) > hi) return false;
    uintptr_t at = *(const uintptr_t *)kept;
    if (at < lo || at + sizeof(HeroCbDoor) > hi || (at & (sizeof(uintptr_t) - 1)) != 0) return false;
    const HeroCbDoor *d = (const HeroCbDoor *)at;
    uintptr_t rec = (uintptr_t)d->rec_at;
    if (rec < lo || rec + sizeof(uintptr_t) > hi || (rec & (sizeof(uintptr_t) - 1)) != 0) return false;
    return *d->rec_at == frame && d->thread != &hero_cb_thread;
}

/* The room an unwinder's own frames are given on C's stack where none has just
 * run there. */
#define HERO_CB_PASS_ROOM ((uintptr_t)16 << 10)

/* The shadow under a landing, down from its stack pointer `from`, cleared: the
 * frames that stood there have ended, and the unwinder's next ones, which are
 * not instrumented, stand over the redzones those left. AddressSanitizer checks
 * the unwinder's own copy of the registers, 272 bytes on AArch64, and told a
 * correct program of one (2026-12-27, the first whole run of
 * `fixedbugs-3520-an-exception-over-a-callback-c-resumed-as-its-thread-ends-is-
 * caught` at `--sanitize`, 10 runs of 10): a landing whose frame no list knows
 * cleared nothing, on neither stack. So each clears first, whatever it answers
 * after. The window is past the 22 KiB the unwinder takes on Darwin and no
 * wider: C's stack may be a block of `malloc`'s, with others below it. */
#define HERO_CB_PASS_SHADOW ((uintptr_t)32 << 10)
static void hero_cb_pass_clear(uintptr_t from) {
#if defined(HERO_CB_ASAN)
    hero_cb_unpoison(from - HERO_CB_PASS_SHADOW, from);
#else
    (void)from;
#endif
}

/* WHERE THE UNWIND THIS RUNTIME BEGAN AFTER A C JUMP IS SENT ON FROM, out of
 * the door's switch: the stack its hook began it on, this thread's decision
 * stack, which the hook holds until the jump is made and where no frame stands
 * any more once the unwinder has landed. The landing itself stands on C's
 * stack, at the stack pointer C jumped from, and the unwinder's frames sent on
 * from there wrote 23,664 bytes below it on this Mac, over the frames of a
 * fibre carved underneath (2026-12-27, the two cases of defects 3311 and
 * d-lane-r29measure-3, from the day these landings came): C's own jump writes
 * nothing there, which is why the hook has a stack of its own. And never on the
 * callback's stack, which may have a page left below the door. 0 where the
 * hook's work ran in place: so does this. */
static uintptr_t hero_cb_ours_from(void) {
    const HeroCbThread *t = &hero_cb_thread;
    if (t->hook == NULL || t->hook->rec == 0 || t->decide_top == 0) return 0;
    uintptr_t from = (t->decide_top - HERO_CB_DECIDED_BYTES - 16) & ~(uintptr_t)15;
#if defined(HERO_CB_ASAN)
    hero_cb_unpoison(t->decide_size < HERO_CB_HOOK_WINDOW ? t->decide_top - t->decide_size : from - HERO_CB_HOOK_WINDOW,
                     from);
#endif
    return from;
}

/* 0 for no door of anybody's, 1 for a door, and for this runtime's own unwind
 * the stack pointer it is sent on from. */
__attribute__((used, noinline, visibility("hidden"), no_sanitize("address"))) uintptr_t hero_cb_door_known(
    uintptr_t frame, uintptr_t from) {
    hero_cb_pass_clear(from);
    if (hero_unwind_over_ours()) return hero_cb_ours_from();
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    for (const HeroCbDoor *d = hero_cb_thread.newest; d != NULL; d = d->older) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        if (*d->rec_at == frame) return 1;
    }
    if (hero_cb_door_elsewhere(frame)) return 1;
#if defined(HERO_CB_ASAN)
    /* A door no list knows closes nothing, and the unwind goes on into the
     * callback's own frames all the same, each of whose cleanups sends it on
     * over the ones it has left: their stack is cleared as a known door's is,
     * whole (`hero_cb_door_passed`), where the frame stands on one of ours. */
    uintptr_t lo = 0, hi = 0;
    if (hero_cb_bounds_of(frame, &lo, &hi)) hero_cb_unpoison(lo, hi);
#endif
    return 0;
}

/* Called on C's stack too, below the call the unwind passed over: the bytes
 * under this frame are nobody's, and what the frames C left there kept from
 * the sanitizer is given back with the callback's. */
__attribute__((used, noinline, visibility("hidden"), no_sanitize("address"))) void hero_cb_door_passed(HeroCbDoor *d) {
    /* None, of a door in no list (`hero_cb_door_open`), which another thread alone brings here. */
    HeroCbEntry *e = d->owner;
    if (d->thread != &hero_cb_thread) hero_cb_moved(e != NULL ? e->who : NULL);
#if defined(HERO_CB_ASAN)
    hero_cb_asan_to(&e->fake_c, e->r_bottom, e->r_size, d->fake_r, NULL, NULL);
#endif
    hero_cb_current = e;
    if (d->occupant != NULL) hero_cb_abandon_under(d, true);
    hero_cb_unlink(d);
    d->thread->passing = e;
    hero_cb_unpoison(e->stack->lo, (uintptr_t)e);
#if defined(HERO_CB_ASAN)
    uintptr_t here = (uintptr_t)__builtin_frame_address(0) - sizeof(uintptr_t) * 2;
    hero_cb_unpoison(e->c_lo != 0 && e->c_lo < here ? e->c_lo : here - HERO_CB_PASS_ROOM, here);
    hero_cb_let_slot(&d->mask);
#endif
}

/* The word of a record an unwind that lands in it is kept in, once the
 * decision frame's address, which nothing reads after the runner's call. */
#if defined(__aarch64__)
#define HERO_CB_RECORD_WHAT 4
#else
#define HERO_CB_RECORD_WHAT 3
#endif
/* Whether `e` is the callback a door was opened by, or one that one stands
 * under. */
static bool hero_cb_nested_in(const HeroCbDoor *d, const HeroCbEntry *e, uint64_t most) {
    uint64_t nested = 0;
    for (const HeroCbEntry *o = d->owner; o != NULL; o = o->under != NULL ? o->under->owner : NULL) {
        HERO_CB_STEP(nested, most + 1, "the doors a callback is nested under", HERO_CB_WALK_DOORS);
        if (o == e) return true;
    }
    return false;
}

/* AND OF A CALLBACK, WHAT ITS RETURN DOES (`hero_cb_left`): its stack given
 * back, and C's told next. The unwinder's frames go on from where this frame
 * stands, so no frame of theirs may stand on the stack given back, which the
 * next callback a handler of C's calls takes: the record is written again on
 * C's stack, below C's stack pointer where it called, as the stub writes it
 * where a callback runs in place, and its address returned, where the unwind
 * goes on from. C's frames below that place are the ones the unwind left.
 *
 * C'S STACK HAS THE ROOM where a door of this callback was just passed, since
 * the unwind itself began on it further down. One that began on the callback's
 * own stack, in a handler of C's that interrupted it, says nothing of C's: with
 * less than `HERO_CB_PASS_ROOM` above the lowest byte known the unwind goes on
 * from here (0), and the callback's stack stays held, as every stack C leaves
 * unseen does (spec section 13).
 *
 * Such a handler may have found a door half made, linked and its switch not
 * entered, or its call returned and its close not made: no landing passes it,
 * so what is still linked of this callback's, or of one under it, is closed
 * here. Those stand in the list before the door this callback is nested under,
 * the list being newest first, so the walk ends there: one that went on asked
 * every door of every callback an exception passed, and one over 2,000 nested
 * callbacks took 15 seconds. A door of another chain, a coroutine's that waits,
 * says as much of the ones it stands under (`others`).
 *
 * AND THE FRAME MAY BE NO CALLBACK'S (`hero_cb_door_known`): then it is
 * the current one of this thread's nowhere, nor the owner of an open door, no
 * word of it is read or written, and the unwind goes on.
 *
 * IT GOES ON TOO WHERE THIS CALL DOES NOT STAND ON THE CALLBACK'S OWN STACK,
 * below its record, though the frame is the callback's: the walk that brought
 * it here lost a frame on the way, and the record would be written over this
 * call's own. Interrupted at the runner's eighth instruction, its frame made
 * and nothing called yet, macOS's unwinder took the runner for a function with
 * none, landed here once with the runner's frame for the callback's and once
 * more with the callback's and C's stack pointer, and this function returned
 * into the word it had just written over its return address: 5 processes of
 * 2,000 at `-O2`, every one interrupted there and none that was not. */
__attribute__((used, noinline, visibility("hidden"), no_sanitize("address"))) uintptr_t hero_cb_entry_passed(
    uintptr_t *rec, void *what, uintptr_t from) {
    hero_cb_pass_clear(from);
    if (hero_unwind_over_ours()) return 0;
    HeroCbEntry *e = (HeroCbEntry *)((uintptr_t)rec + HERO_CB_RECORD_BYTES);
    /* This thread's own list, and an entry of any other's left to its end's judge
     * (`hero_cb_left`), on C's stack as every return is. */
    HeroCbThread *t = &hero_cb_thread;
    bool known = hero_cb_current == e || t->passing == e;
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), asked = 0, steps = 0;
    for (const HeroCbDoor *d = t->newest; !known && d != NULL; d = d->older) {
        HERO_CB_STEP(asked, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        known = hero_cb_nested_in(d, e, most);
    }
    if (!known) return 0;
    uintptr_t here = (uintptr_t)__builtin_frame_address(0);
    if (here < e->stack->lo || here >= (uintptr_t)rec) return 0;
    const HeroCbDoor *others = NULL;
    for (HeroCbDoor *d = t->newest, *older = NULL; d != NULL && d != e->under; d = older) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        older = d->older;
        if (d == others || !hero_cb_nested_in(d, e, most)) {
            others = d->owner != NULL ? d->owner->under : NULL;
            continue;
        }
        d->occupant = NULL;
        hero_cb_unlink(d);
    }
    hero_cb_unpoison(e->stack->lo, (uintptr_t)rec);
    bool room = e->thread != t || t->passing == e || e->c_lo == 0 ||
                (e->c_sp >= e->c_lo && e->c_sp - e->c_lo >= HERO_CB_PASS_ROOM);
    t->passing = NULL;
    if (!room) {
        *t->current_at = e->prev_current;
#if defined(HERO_CB_ASAN)
        hero_cb_asan_to(NULL, e->c_bottom, e->c_size, e->fake_c, NULL, NULL);
#endif
        return 0;
    }
    uintptr_t at = (e->c_sp & ~(uintptr_t)15) - HERO_CB_RECORD_BYTES;
    hero_cb_unpoison(e->c_lo != 0 && e->c_lo < at ? e->c_lo : at - HERO_CB_PASS_ROOM, e->c_sp);
    for (size_t i = 0; i < HERO_CB_RECORD_BYTES / sizeof(uintptr_t); i += 1) ((uintptr_t *)at)[i] = rec[i];
    ((uintptr_t *)at)[HERO_CB_RECORD_WHAT] = (uintptr_t)what;
    hero_cb_left(e);
    return at;
}
#if defined(HERO_CB_MSAN)
#undef hero_cb_door_known
#undef hero_cb_door_passed
#undef hero_cb_entry_passed
/* Their doors under MemorySanitizer (`HERO_CB_MSAN`, above). */
__attribute__((used, noinline, visibility("hidden"), disable_sanitizer_instrumentation)) uintptr_t
hero_cb_door_known(uintptr_t frame, uintptr_t from) {
    __msan_unpoison_param(2);
    return hero_cb_door_known_c(frame, from);
}
__attribute__((used, noinline, visibility("hidden"), disable_sanitizer_instrumentation)) void
hero_cb_door_passed(HeroCbDoor *d) {
    __msan_unpoison_param(1);
    hero_cb_door_passed_c(d);
}
__attribute__((used, noinline, visibility("hidden"), disable_sanitizer_instrumentation)) uintptr_t
hero_cb_entry_passed(uintptr_t *rec, void *what, uintptr_t from) {
    __msan_unpoison_param(3);
    return hero_cb_entry_passed_c(rec, what, from);
}
#endif

void hero_cb_enter_s(void); /* the stub, by its address alone */
static bool hero_cb_carries(uintptr_t code) {
    return code == (uintptr_t)hero_cb_door_switch || code == (uintptr_t)hero_cb_enter_s;
}
#endif

#if defined(_WIN32)
/* THE NESTING QUESTION ON WINDOWS, BY THE FRAME'S IDENTITY. C's frames there
 * keep no frame records, so the walk above the callback is the system's own
 * unwinder's, from C's return address, C's stack pointer and the registers
 * C keeps, as the stub found them, each frame by the image's unwind data,
 * until one returns into a door (`hero_cb_door_back`): its frame is the
 * machine frame the door's switch wrote above `top`, which names the door,
 * and the callback stands under that door where the door is one of this
 * thread's open ones, any of them (defect 3453), and its switch wrote that
 * `top` as its identity. Bounded by C's known range, read upward
 * from the callback's caller, and by a count of frames; a walk that leaves
 * the range, finds no unwind data where a return address should be, or runs
 * out answers none, the safe direction. Never inlined, as POSIX's walk is not
 * (`hero_cb_reached_from`; lane costcut, step 238a): asked only where a door is
 * open, its context of 1,232 bytes and its calls into the system's unwinder
 * made every decision a frame of 1,496 bytes, 56 without it, though the
 * decision still keeps eight registers and gained one instruction alone
 * on the box. */
#define HERO_CB_WIN_WALK 32
void hero_cb_door_back(void);
__attribute__((noinline)) static HeroCbDoor *hero_cb_reached_win(HeroCbThread *t, const HeroCbDecided *b,
                                                                 uintptr_t hi) {
    if (t->newest == NULL) return NULL;
    const uintptr_t *w = (const uintptr_t *)b;
    CONTEXT ctx;
    memset(&ctx, 0, sizeof ctx);
    ctx.ContextFlags = CONTEXT_FULL;
    ctx.Rip = b->lr;
    ctx.Rsp = b->c_sp;
    ctx.Rbp = b->fp;
    ctx.Rbx = w[12];
    ctx.Rsi = w[13];
    ctx.Rdi = w[22];
    ctx.R12 = w[23];
    ctx.R13 = w[24];
    ctx.R14 = w[25];
    ctx.R15 = w[26];
    for (int step = 0; step < HERO_CB_WIN_WALK; step += 1) {
        if (ctx.Rsp < b->c_sp || ctx.Rsp + 8 > hi || ctx.Rip == 0) return NULL;
        DWORD64 image = 0;
        PRUNTIME_FUNCTION f = RtlLookupFunctionEntry(ctx.Rip, &image, NULL);
        if (f == NULL) return NULL;
        if (image + f->BeginAddress == (DWORD64)(uintptr_t)&hero_cb_door_back) {
            uintptr_t top = (uintptr_t)ctx.Rsp + HERO_CB_WIN_HOME;
            if (top + 32 > hi) return NULL;
            HeroCbDoor *named = *(HeroCbDoor *const *)(top + HERO_CB_WIN_FRAME_DOOR);
            const HeroCbDoor *d = t->newest;
            uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
            for (; d != NULL && d != named; d = d->older) {
                HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
            }
            return d != NULL && *named->rec_at == top ? named : NULL;
        }
        PVOID data = NULL;
        DWORD64 established = 0;
        RtlVirtualUnwind(UNW_FLAG_NHANDLER, image, ctx.Rip, f, &ctx, &data, &established, NULL);
    }
    return NULL;
}

/* AN ABORT'S WALK ACROSS THE STACKS ON WINDOWS (defect d-lane-ci13-triage-3,
 * lane winsan; `parts/calls.c`'s `hero_calls_walk`), the twin of POSIX's
 * `hero_cb_walk_crosses`: the frame the walk stands in, which begins at
 * `begin`, is one of the route's two crossings, each told by its identity and
 * never by an order of addresses. 1: `ctx` moved to the frame above it on
 * another stack, `[lo, hi)` that stack's bounds now; 0: an ordinary frame,
 * unwound by the walk within the stack it stands on; -1: a crossing whose
 * identity does not hold, where the walk ends, the safe direction. `at` is the
 * entry whose stub the walk meets next, NULL for the thread's current one.
 *
 * THE STUB'S FRAME (`hero_cb_enter_body`) on a runtime stack, whose frame
 * register names the record the stub wrote `HERO_CB_RECORD_BYTES` below its
 * entry, the record's third word naming the entry: its unwind data returns
 * into C where C called the callback, on the stack the entry's block fields
 * name (`HeroCbEntry.c_tib`), which bounds the walk from there. A record whose
 * entry is 0 was made in place on C's stack, and one that is not below its
 * entry is the decision's: both are crossed by no switch of stacks here.
 *
 * A DOOR'S RETURN (`hero_cb_door_back`) on C's stack, whose machine frame
 * above `top` names the door, one of this thread's open doors whose switch
 * wrote that `top` as its identity: the walk goes on where the door's caller
 * stands on the runtime stack, at the stack pointer its switch left
 * (`HeroCbDoor.r_back`, the return address into the door's runtime side) with
 * the registers the runtime's code keeps as the switch kept them, so the
 * Heroes calls above a callback nested in a C call are told as POSIX tells
 * them; the system's own unwinder, by the door's unwind data, would go on to
 * C's frames above the outer callback and pass its Heroes frames by. */
void hero_cb_enter_body(void);
static const char hero_cb_walk_none = 0;
static int hero_cb_walk_crosses_win(CONTEXT *ctx, uintptr_t begin, uintptr_t *lo, uintptr_t *hi, const void **at) {
    if (begin == (uintptr_t)&hero_cb_enter_body) {
        uintptr_t rec = (uintptr_t)ctx->Rbp;
        if (rec < *lo || rec >= *hi || *hi - rec < HERO_CB_RECORD_BYTES) return 0;
        const HeroCbEntry *e = ((const HeroCbEntry *const *)rec)[2];
        if (e == NULL || (uintptr_t)e - rec != HERO_CB_RECORD_BYTES) return 0;
        const HeroCbEntry *want = *at != NULL ? (const HeroCbEntry *)*at : (const HeroCbEntry *)hero_cb_current;
        if (e != want) return -1;
        DWORD64 image = 0;
        PRUNTIME_FUNCTION f = RtlLookupFunctionEntry(ctx->Rip, &image, NULL);
        if (f == NULL) return -1;
        PVOID data = NULL;
        DWORD64 established = 0;
        RtlVirtualUnwind(UNW_FLAG_NHANDLER, image, ctx->Rip, f, ctx, &data, &established, NULL);
        uintptr_t c_lo = e->c_tib.dealloc, c_hi = e->c_tib.base;
        if ((uintptr_t)ctx->Rsp < c_lo || (uintptr_t)ctx->Rsp >= c_hi) return -1;
        *lo = c_lo;
        *hi = c_hi;
        /* The next entry the walk may meet is the owner of the door whose
         * return it crosses on this stack, and none before that crossing. */
        *at = &hero_cb_walk_none;
        return 1;
    }
    if (begin == (uintptr_t)&hero_cb_door_back) {
        uintptr_t top = (uintptr_t)ctx->Rsp + HERO_CB_WIN_HOME;
        if (top < *lo || top >= *hi || *hi - top < 4 * sizeof(uintptr_t)) return -1;
        const HeroCbDoor *named = *(const HeroCbDoor *const *)(top + HERO_CB_WIN_FRAME_DOOR);
        const HeroCbDoor *d = hero_cb_thread.newest;
        uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
        while (d != NULL && (d != named || *d->rec_at != top)) {
            if (++steps > most) return -1;
            d = d->older;
        }
        if (d == NULL || d->owner == NULL) return -1;
        const HeroCbStack *s = d->owner->stack;
        uintptr_t back = d->r_back;
        if (back < s->lo || back >= s->hi || s->hi - back < sizeof(uintptr_t)) return -1;
        uintptr_t kept[8];
        memcpy(kept, d->r_regs + 160, sizeof kept);
        ctx->Rbx = kept[0];
        ctx->Rbp = kept[1];
        ctx->Rsi = kept[2];
        ctx->Rdi = kept[3];
        ctx->R12 = kept[4];
        ctx->R13 = kept[5];
        ctx->R14 = kept[6];
        ctx->R15 = kept[7];
        ctx->Rip = *(const uintptr_t *)back;
        ctx->Rsp = back + sizeof(uintptr_t);
        *lo = s->lo;
        *hi = s->hi;
        *at = d->owner;
        return 1;
    }
    return 0;
}

/* A FAULT ON A RUNTIME STACK IS HEARD (Windows; defect 3419, 2026-12-23). The
 * system looks for what handles an exception among the frames of the stack the
 * thread's block names, and ends the process, saying nothing, where it comes
 * to a frame outside it. The body's caller is C's frame, on C's stack, so no
 * fault taken on a runtime stack ever reached the thread's first frame, where
 * the system calls the filter of last resort: the words of `parts/stack.c`'s
 * filter, of `parts/os.c`'s and of AddressSanitizer's report were all lost,
 * 0xC0000005 the whole of what was said. What a vectored handler tells was
 * told, being asked before any frame. A fault on the decision stack meets the
 * same frame, and is unrun. Measured on the box with a C program that holds
 * nothing of this runtime, a stack of its own named by the block and a machine
 * frame on it: the filter heard nothing in 25 runs of 25, the stack above C's
 * and below, near and far, nor did the `__except` ten of them had around C's
 * call; with this handler on that frame the filter heard 4 runs of 4.
 *
 * So the body asks the filter itself, being the last frame the system finds
 * there, as the thread's first frame does on its own stack; what the filter
 * answers, to go on or not, is the system's answer, and where it does not go
 * on the process ends with the exception's own status, as it did. An entry
 * made in place stands on the stack the block names, C's frames still to ask,
 * so there it answers nothing: told by C's stack pointer, which the record
 * holds, lying in that stack or not. A `__except` of C's around the call that
 * called back is not asked, as it was not before: its frame lies past the
 * crossing.
 *
 * Not instrumented, for `hero_stack_asan_veh`'s reason (`parts/stack.c`): it
 * runs on the stack that faulted, and the sanitizer's own work there may be
 * what faulted. */
__attribute__((used, no_sanitize("address"))) EXCEPTION_DISPOSITION hero_cb_enter_fault(EXCEPTION_RECORD *rec,
                                                                                        void *frame, CONTEXT *ctx,
                                                                                        void *dispatch) {
    (void)dispatch;
    if ((rec->ExceptionFlags & EXCEPTION_UNWIND) != 0) return ExceptionContinueSearch;
    const volatile NT_TIB *tib = (const volatile NT_TIB *)NtCurrentTeb();
    uintptr_t c_sp = ((const uintptr_t *)frame)[HERO_CB_WIN_RECORD_C_SP];
    if (c_sp >= (uintptr_t)tib->StackLimit && c_sp < (uintptr_t)tib->StackBase) return ExceptionContinueSearch;
    EXCEPTION_POINTERS taken = {rec, ctx};
    if (UnhandledExceptionFilter(&taken) == EXCEPTION_CONTINUE_EXECUTION) return ExceptionContinueExecution;
    return ExceptionContinueSearch;
}

/* A C JUMP OVER A CALLBACK, SEEN BY ITS DOOR (Windows). The C library's
 * `longjmp` unwinds by `RtlUnwindEx`, which calls the termination handler of
 * every frame it passes: passing a door's return, whose frame is the machine
 * frame its switch wrote above `top`, the door's C call and the
 * callback that made it are abandoned, as POSIX's jump hooks find them
 * (`hero_cb_jumped`). The door is closed, every callback nested under it
 * abandoned with it, and the callback's own runtime stack given back where it
 * took one, or its place under the door it was nested in freed; the thread's
 * Heroes code is where it was when C called the callback. The jump lands on
 * C's stack, which the block already names (`hero_cb_door_switch`).
 *
 * AND THE FRAMES IT ABANDONED ON THE RUNTIME STACK UNPOISONED, a nested
 * callback's as a callback's own stack (the sanitizer alone; defect
 * d-lane-ci13-triage-1, lane winsan). The sanitizer clears, at the jump, the
 * stack it names, C's (`__asan_handle_no_return` before C's `longjmp`): the
 * frames the callback left on the runtime stack, the door's own side
 * (`hero_ccd_*`, its record among its locals) under the callback's, never
 * returned, so their redzones stood poisoned there. Where the callback had a
 * stack of its own the whole stack was cleared before it was given back;
 * nested under an older door, on that door's caller's stack, nothing was, and
 * the caller, going on once its C call returned, put its next frames over
 * them: at `--sanitize -O0` on the box, `deeper`'s first line read 16 bytes
 * reported against `hero_ccd_..._uw_throw`'s right redzone, 0x02840535f408
 * between the nested entry (0x02840535f730) and the door's record
 * (0x02840535f280), the runtime stack `[0x28401360000, 0x28405360000)`, where C's stack
 * was `[0xb448200000, 0xb44c200000)`. Cleared from the stack's lowest byte to
 * the entry's end, as POSIX's jump hook clears a nested callback it abandons
 * (`hero_cb_abandon_entry`): nothing below the entry outlives it, the frames
 * of callbacks nested under its own doors included. */
__attribute__((used)) EXCEPTION_DISPOSITION hero_cb_door_unwound(EXCEPTION_RECORD *rec, void *frame, CONTEXT *ctx,
                                                                 void *dispatch) {
    (void)ctx;
    (void)dispatch;
    if ((rec->ExceptionFlags & EXCEPTION_UNWIND) == 0) return ExceptionContinueSearch;
    HeroCbThread *t = &hero_cb_thread;
    uintptr_t top = (uintptr_t)frame + HERO_CB_WIN_HOME;
    HeroCbDoor *d = *(HeroCbDoor *const *)(top + HERO_CB_WIN_FRAME_DOOR);
    if (d == NULL || d->thread != t || *d->rec_at != top) return ExceptionContinueSearch;
    HeroCbEntry *e = d->owner;
    if (d->occupant != NULL) hero_cb_abandon_under(d, true);
    hero_cb_unlink(d);
    hero_cb_current = e->prev_current;
    hero_cb_limit_kept(e, e->r_tib.limit);
    if (e->under != NULL) {
        if (e->under->occupant == e) e->under->occupant = NULL;
        hero_cb_unpoison(e->stack->lo, (uintptr_t)e + sizeof *e);
    } else {
        hero_cb_unpoison(e->stack->lo, e->stack->hi);
        hero_cb_give(t, e->stack);
    }
    return ExceptionContinueSearch;
}
#endif

#if !defined(_WIN32)
/* PANEL 258'S R2 ACROSS (b'')'S STACKS (panel 263's R13 item 4). A C jump
 * made from inside a door's C call over callbacks is unwound by
 * `parts/unwind.c` over frames on more than one stack: C's frames under the
 * door, the Heroes frames on the runtime stack the door's record stands on,
 * the stub's record of the entry, C's frame that called the trampoline (or the
 * thunk's frame) on C's stack again, and so on outward. Its walk crosses from
 * one stack to another only at those two records, each told by its identity,
 * never by an order of addresses: a door's record by the address its switch
 * wrote (`HeroCbDoor.rec_at`), which C's first frame under the door links to;
 * an entry's by its place below the entry (`HERO_CB_RECORD_BYTES`), with the
 * frame pointer it names (`HeroCbEntry.frame`: C's own where C was handed the
 * trampoline, the thunk's record where it was handed the thunk). The jump's
 * hook (`hero_cb_jumped`) closes the doors and gives the stacks back before
 * the unwind walks, so it first keeps, for that one jump, what the walk
 * crosses by: every open door of the thread, the stack its record stands on,
 * its entry's record and the stack of C's the entry was called on. */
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
static HERO_THREAD_LOCAL(HeroCbCrossings, hero_cb_crossings);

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
        if (e->c_hi <= e->c_lo && hero_signal_stack.hi > hero_signal_stack.lo && e->c_sp >= hero_signal_stack.lo &&
            e->c_sp < hero_signal_stack.hi) {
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

/* Whether `fp` is the frame record of an open door's switch, among the jump
 * to `target`'s kept crossings: R2's walk and stop never take that frame for
 * the one the jump lands in (`parts/unwind.c`), whatever its own stack pointer
 * at its call. Until defect 3520 (2026-12-27) that was C's stack pointer where
 * C called the callback that opened the door, and so the target itself where
 * C, handed the trampoline, called the callback from the frame that saved the
 * jump; it is `HERO_CB_DOOR_APART` bytes under it since, and only a target no
 * frame of C's saved can be it. */
__attribute__((unused)) static bool hero_cb_door_frame(uintptr_t target, uintptr_t fp) {
    const HeroCbCrossings *c = &hero_cb_crossings;
    if (c->target != target) return false;
    for (int i = 0; i < c->n; i += 1) {
        if (fp == c->door_rec[i]) return true;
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
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    for (const HeroCbEntry *e = (const HeroCbEntry *)hero_cb_current; e != NULL && steps++ < most;
         e = (const HeroCbEntry *)e->prev_current) {
        if (hero_cb_entry_crossing(e, fp, next, tlo, thi, lo, hi)) return true;
    }
    steps = 0;
    for (const HeroCbDoor *d = hero_cb_thread.newest; d != NULL && steps++ < most; d = d->older) {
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

#if defined(HERO_CFI)
/* ON LINUX THE SAME WALK CLIMBS C'S FRAMES BY THE TABLES (defect 3452,
 * 2026-12-25; `parts/calls.c`), so it needs of C what a table's row starts
 * from, and an entry kept it: the return address into C, C's stack pointer
 * where it called, and C's frame register, which is C's to use as it likes and
 * so is never read as a record's address; where C was handed the thunk the
 * register is the first word of the thunk's record. The stack is the one that
 * stack pointer stands on. */
static bool hero_cb_walk_range(uintptr_t at, uintptr_t tlo, uintptr_t thi, uintptr_t *lo, uintptr_t *hi) {
    if (thi > tlo && at >= tlo && at < thi) {
        *lo = tlo;
        *hi = thi;
        return true;
    }
    return hero_cb_bounds_of(at, lo, hi) || hero_cb_c_range(at, lo, hi);
}

static bool hero_cb_walk_left(const HeroCbEntry *e, HeroCallsAt *at, uintptr_t tlo, uintptr_t thi) {
    if (at->reg != (uintptr_t)e - HERO_CB_RECORD_BYTES) return false;
    if (e->c_hi > e->c_lo && e->c_sp >= e->c_lo && e->c_sp < e->c_hi) {
        at->lo = e->c_lo;
        at->hi = e->c_hi;
    } else if (!hero_cb_walk_range(e->c_sp, tlo, thi, &at->lo, &at->hi)) {
        return false;
    }
    at->pc = (uintptr_t)e->ret;
    at->sp = e->top;
    at->reg = e->top == e->c_sp ? (uintptr_t)e->frame : hero_stack_word((uintptr_t)e->frame);
    at->sp_known = true;
    return true;
}

static bool hero_cb_walk_entered(HeroCallsAt *at, uintptr_t tlo, uintptr_t thi) {
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    for (const HeroCbEntry *e = (const HeroCbEntry *)hero_cb_current; e != NULL && steps++ < most;
         e = (const HeroCbEntry *)e->prev_current) {
        if (hero_cb_walk_left(e, at, tlo, thi)) return true;
    }
    steps = 0;
    for (const HeroCbDoor *d = hero_cb_thread.newest; d != NULL && steps++ < most; d = d->older) {
        if (hero_cb_walk_left(d->owner, at, tlo, thi)) return true;
    }
    return false;
}
#endif

/* WHAT A JUMP ABANDONS OF ONE CALLBACK (defect d-lane-sig5-1): the doors
 * whose records lie in its frames, closed, newest first; any door whose
 * nested callback stood there, emptied; the thread's current entry, where it
 * stood there; and its stack given back, where it took one, its frames
 * unpoisoned. Asked of the records' places rather than of their links, so no
 * record a half-finished change left names memory the next callback reuses. */
static void hero_cb_abandon_entry(HeroCbThread *t, HeroCbEntry *e) {
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
    /* ITS FAKE STACK (defect d-lane-route-sig2-3): the one current at the
     * jump, owed until the landing is told (`hero_cb_jumped`), any other
     * destroyed now, current nowhere: its doors, which kept it, are closed
     * with it. */
    void *fake = t->jump_sure ? e->fake_own : NULL;
    if (t->jump_sure) e->fake_own = NULL;
    hero_cb_fake_gone(t, fake);
#endif
    HeroCbStack *s = e->stack;
    uintptr_t lo = s->lo;
    uintptr_t hi = e->under == NULL ? s->hi : (uintptr_t)e + sizeof *e;
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    for (HeroCbDoor *d = t->newest; d != NULL;) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        HeroCbDoor *older = d->older;
        if ((uintptr_t)d >= lo && (uintptr_t)d < hi) {
            d->occupant = NULL;
            hero_cb_unlink(d);
        } else if (d->occupant != NULL && (uintptr_t)d->occupant >= lo && (uintptr_t)d->occupant < hi) {
            d->occupant = NULL;
        }
        d = older;
    }
    uintptr_t cur = (uintptr_t)hero_cb_current;
    if (cur >= lo && cur < hi) hero_cb_current = NULL;
    HERO_CB_ORDER();
    if (e->under == NULL) {
        hero_cb_unpoison(lo, s->hi);
        hero_cb_give(t, s);
    } else {
        hero_cb_unpoison(lo, (uintptr_t)e);
    }
}

/* A DECISION A JUMP ABANDONED BEFORE ITS ENTRY WAS CURRENT gives the stack
 * it took back (`HeroCbThread.taking`); one current already is given back as
 * its entry, by the walk below. Every jump abandons the decision it is made
 * from: a decision makes no save point to come back through. */
static void hero_cb_taken_back(HeroCbThread *t) {
    HeroCbStack *s = t->taking;
    if (s == NULL) return;
    const HeroCbEntry *cur = (const HeroCbEntry *)hero_cb_current;
    if (cur == NULL || cur->stack != s) hero_cb_give(t, s);
    HERO_CB_ORDER();
    t->taking = NULL;
}

/* A SAVE POINT (`setjmp` and its family, `getcontext`, a `swapcontext`'s
 * saving half) made while a callback's own frames are the thread's innermost:
 * a handler's, interrupting it, which a jump or a switch may come back through
 * later. Its stack is marked (`HeroCbStack.saved`), and a jump that leaves the
 * callback for another stack then keeps the stack held rather than giving it
 * back to a callback that would write over frames C may resume
 * (`hero_cb_jumped`). The runtime makes no save point of its own. */
__attribute__((unused)) static void hero_cb_saving(uintptr_t at) {
    HeroCbEntry *e = (HeroCbEntry *)hero_cb_current;
    if (e != NULL) {
        e->stack->saved = 1;
        return;
    }
    HeroCbDoor *d = hero_cb_thread.newest;
    if (d != NULL && at >= d->owner->stack->lo && at < d->owner->stack->hi) d->owner->stack->saved = 1;
}

/* WHERE A JUMP IS MADE FROM, BY THE RECORDS' IDENTITY (defect d-lane-sig5-1).
 * The frame records above the jump's own are climbed, across the frame a
 * signal's delivery left (a handler's chain reaches the frame it interrupted,
 * on the thread's stack and on an alternate stack alike, measured on this Mac
 * and in Linux arm64), until the first that is one of this runtime's: an open
 * door's record, which C's frames under the door and the door's switch link to
 * (the jump is made from inside that door's C call); the stub's frame on the
 * thread's decision stack (from a decision); or a callback's record below its
 * entry on its runtime stack (from that callback's own frames, its Heroes
 * code, or the runtime's code of its entry, its doors and its end). Each word
 * is read inside a stack this runtime knows the extent of, each climb upward
 * within one stack, so a walk that finds none answers none and reads nothing
 * unmapped. Until then only a door's record was asked, and only from a frame on
 * C's known stack, so a jump out of a handler that interrupted a callback's
 * own frames gave back none of its records: the callback stayed the thread's
 * current one, every later callback ran in place on C's stack, and one calling
 * C through its door made that call where the abandoned callback had stood,
 * over the live frames there (lane route-sig's instrument: the first such jump,
 * from a handler on the runtime stack, then a panic within three alarms, this
 * Mac and Linux arm64). */
#define HERO_CB_FROM_NONE 0
#define HERO_CB_FROM_DOOR 1
#define HERO_CB_FROM_DECISION 2
#define HERO_CB_FROM_ENTRY 3
/* How many times the climb may leave one stack for another before it meets a
 * record of this runtime's. A handler's stack and the stack it interrupted
 * are two; each climb inside one only goes up, so it ends with the stack and
 * is counted by nothing: counted, 4,096 frames in all, C deeper than that
 * under its door was found under none (defect 3453). */
#define HERO_CB_WALK_CROSSED 64
typedef struct {
    int kind;
    HeroCbDoor *door;
    HeroCbEntry *entry;
    const HeroCbDecided *decided; /* from a decision: the stub's frame, which names where C called */
} HeroCbFrom;

/* THE RECORDS A CLIMB MEETS ON THE RUNTIME STACK `[lo, hi)`, the open doors'
 * switches' or, `entries`, the callbacks' own below their entries: the lowest
 * at or above `from` stands at `at`, `hi` where none does, `door` the open door
 * it was read of. Found in one pass of all the thread's doors and kept while
 * the climb stands below it, so a climb past thousands of frames walks the
 * doors once for each such record it passes and not once a frame. */
typedef struct {
    bool entries;
    uintptr_t lo;
    uintptr_t hi;
    uintptr_t from;
    uintptr_t at;
    HeroCbDoor *door;
} HeroCbMet;

/* Whether a record of `m`'s kind stands at `at`. */
static bool hero_cb_met(HeroCbThread *t, HeroCbMet *m, uintptr_t at) {
    if (at < m->lo || at >= m->hi) {
        if (!hero_cb_mine_of(at, &m->lo, &m->hi)) return false;
        m->from = m->hi;
    }
    if (at < m->from || at > m->at) {
        m->from = at;
        m->at = m->hi;
        m->door = NULL;
        uintptr_t cur = (uintptr_t)hero_cb_current;
        if (m->entries && cur != 0 && cur - HERO_CB_RECORD_BYTES >= at && cur - HERO_CB_RECORD_BYTES < m->at) {
            m->at = cur - HERO_CB_RECORD_BYTES;
        }
        uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
        for (HeroCbDoor *d = t->newest; d != NULL; d = d->older) {
            HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
            uintptr_t rec = m->entries ? (uintptr_t)d->owner - HERO_CB_RECORD_BYTES : *d->rec_at;
            if (rec >= at && rec < m->at) {
                m->at = rec;
                m->door = d;
            }
        }
    }
    return at == m->at;
}

/* The stack holding `at` among those a walk may read: the decision stack, a
 * runtime stack of this thread's (`hero_cb_mine_of`: all of them, where those
 * of the newest 16 doors' callbacks were asked until defect 3453), C's
 * (`hero_cb_c_range`), or the
 * alternate stack registered now, where a handler installed with `SA_ONSTACK`
 * runs (defect d-lane-sigdoor-1: read nowhere, a jump out of such a handler
 * that interrupted a callback's door found nothing, and the door's next C call
 * ran over C's live frames, this Mac and Linux arm64 at `-O0`). */
static bool hero_cb_walk_stack(HeroCbThread *t, uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    if (t->decide_top != 0 && at < t->decide_top && at >= t->decide_top - t->decide_size) {
        *lo = t->decide_top - t->decide_size;
        *hi = t->decide_top;
        return true;
    }
    if (hero_cb_mine_of(at, lo, hi)) return true;
    if (hero_cb_c_range(at, lo, hi)) return true;
#if defined(HERO_SIG_WRAPS)
    return hero_sig_alt_now(lo, hi) && at >= *lo && at < *hi;
#elif defined(HERO_SIG_REBIND)
    return hero_rebind_alt_now(lo, hi) && at >= *lo && at < *hi;
#else
    return false;
#endif
}

/* Whether `at`, what a frame's register holds, is one of this runtime's own
 * records, and which: an open door's switch's, the stub's on the decision
 * stack, or a callback's below its entry. */
static bool hero_cb_known(HeroCbThread *t, HeroCbMet *doors, HeroCbMet *entries, uintptr_t at, HeroCbFrom *f) {
    if (hero_cb_met(t, doors, at)) {
        f->kind = HERO_CB_FROM_DOOR;
        f->door = doors->door;
        return true;
    }
    /* The stub's frame and an entry's record are told by their places before
     * the chain's end is: where C was handed the trampoline the first word of
     * either is C's own frame pointer, 0 at the outermost frame of a stack C
     * keeps no records on. */
    if (t->decide_top != 0 && at == t->decide_top - HERO_CB_DECIDED_BYTES) {
        f->kind = HERO_CB_FROM_DECISION;
        f->decided = (const HeroCbDecided *)at;
        return true;
    }
    if (hero_cb_met(t, entries, at)) {
        HeroCbEntry *e = (HeroCbEntry *)(at + HERO_CB_RECORD_BYTES);
        if (hero_stack_word(at) == (uintptr_t)e->frame) {
            f->kind = HERO_CB_FROM_ENTRY;
            f->entry = e;
            return true;
        }
    }
    return false;
}

/* The climb by the frame records, from the one at `fp`. */
static HeroCbFrom hero_cb_from_records(HeroCbThread *t, uintptr_t fp) {
    HeroCbFrom f = {HERO_CB_FROM_NONE, NULL, NULL, NULL};
    HeroCbMet doors = {.entries = false}, entries = {.entries = true};
    uintptr_t lo = 0, hi = 0;
    for (int crossed = 0;;) {
        if (hero_cb_known(t, &doors, &entries, fp, &f)) return f;
        if (fp < lo || fp >= hi) {
            if (crossed == HERO_CB_WALK_CROSSED || !hero_cb_walk_stack(t, fp, &lo, &hi)) return f;
            crossed += 1;
        }
        if ((fp & (sizeof(uintptr_t) - 1)) != 0 || hi - fp < 2 * sizeof(uintptr_t)) return f;
        uintptr_t next = hero_stack_word(fp);
        if (next == 0) return f;
        if (next >= lo && next < hi && next <= fp) return f;
        fp = next;
    }
}

#if defined(HERO_CFI)
/* AND THE CLIMB BY THE TABLES, where the records reach none (defect 3453): C
 * built without frame records holds anything in the frame register, a
 * distribution's libraries on x86-64 above all, so the chain above breaks at
 * its first function that used it, and a `longjmp` such a library makes over a
 * callback, as Lua's `lua_error` does over the Heroes function it called,
 * was judged by a guess until this defect. The table its own link wrote says
 * where each frame kept that register (`parts/cfi.c`), so the register is
 * followed exactly, frame by frame, until it names a record of this runtime's.
 *
 * From C running at `pc`, a return address, its stack pointer `sp` and its
 * frame register `fp`. It stops, with none, where the landing `target` is
 * reached before any record, since a jump within one C call passes no door;
 * at a frame no table describes, C on a coroutine's stack begun by a library's
 * own assembly among them; and where the stack ends. A signal's delivery is
 * passed by the context the kernel kept above the handler's frames: its return
 * address is the one the runtime learned (`hero_signal_returns`), and that
 * context begins where the handler's first frame does on x86-64, past the
 * `siginfo_t` on AArch64. Rows are kept by return address, as
 * `hero_stack_up_through_c` keeps them and for its reason. */
#define HERO_CB_ROWS 8
#if defined(__aarch64__)
#define HERO_CB_DELIVERED_CONTEXT sizeof(siginfo_t)
#else
#define HERO_CB_DELIVERED_CONTEXT ((size_t)0)
#endif
static bool hero_cb_delivered(uintptr_t pc) {
    uintptr_t back = pc ^ HERO_SIGNAL_MASK;
    uintptr_t plain = atomic_load_explicit(&hero_signal_returns[0], memory_order_acquire);
    return plain != 0 && (back == plain || back == atomic_load_explicit(&hero_signal_returns[1], memory_order_relaxed));
}

static HeroCbFrom hero_cb_from_tables(HeroCbThread *t, uintptr_t pc, uintptr_t sp, uintptr_t fp, uintptr_t target) {
    HeroCbFrom f = {HERO_CB_FROM_NONE, NULL, NULL, NULL};
    HeroCbMet doors = {.entries = false}, entries = {.entries = true};
    uintptr_t lo = 0, hi = 0, tlo = 0, thi = 0, lr = 0;
    if (!hero_cb_walk_stack(t, sp, &lo, &hi)) return f;
    bool lands = target != 0 && hero_cb_walk_stack(t, target - 1, &tlo, &thi);
    bool in_handler = true;
#if defined(HERO_SIG_WRAPS)
    in_handler = t->own == NULL || hero_signal_in_any(t->own);
#endif
    HeroStackRowRead read[HERO_CB_ROWS];
    for (int k = 0; k < HERO_CB_ROWS; k += 1) read[k].at = 0;
    HeroCfiRow row;
    bool called = true; /* `pc` is a return address, and not where a signal stopped its frame */
    for (uintptr_t i = 0; i < HERO_STACK_WALK_CEILING; i += 1) {
        if (hero_cb_known(t, &doors, &entries, fp, &f)) return f;
        if (lands && lo == tlo && hi == thi && sp >= target) return f;
        if (called && hero_cb_delivered(pc)) {
            uintptr_t kept = sp + HERO_CB_DELIVERED_CONTEXT;
            if (kept < sp || kept > hi || hi - kept < offsetof(ucontext_t, uc_mcontext) + sizeof(mcontext_t)) return f;
            hero_stack_regs((void *)kept, &pc, &fp, &sp, &lr);
            if (!hero_cb_walk_stack(t, sp, &lo, &hi)) return f;
            called = false;
            continue;
        }
        HeroStackRowRead *r = &read[(pc ^ (pc >> 5)) & (HERO_CB_ROWS - 1)];
        if (!called) {
            if (!hero_cfi_row_now(pc, 0, in_handler, &row)) return f;
        } else {
            if (r->at != pc) {
                r->at = pc;
                r->ok = hero_cfi_row_now(pc, 1, in_handler, &r->row);
            }
            if (!r->ok) return f;
            row = r->row;
        }
        if (!hero_stack_c_step(&row, &pc, &sp, &fp, &lr, !called, lo, hi)) return f;
        called = true;
    }
    return f;
}

/* Where the function whose frame record is at `here`, the jump's own entry
 * into this runtime, made the call that leads to this one: the return address
 * the record below it holds, on the chain of the runtime's own frames, each of
 * which keeps one, across the hook's switch too (`hero_cb_hook_switch`). */
__attribute__((noinline)) static uintptr_t hero_cb_called_at(uintptr_t here) {
    uintptr_t fp = (uintptr_t)__builtin_frame_address(0);
    for (int i = 0; i < HERO_CB_WALK_CROSSED && fp != 0; i += 1) {
        uintptr_t next = hero_stack_word(fp);
        if (next == here) return hero_stack_unsigned(hero_stack_word(fp + sizeof(uintptr_t)));
        fp = next;
    }
    return 0;
}
#endif

/* Where the jump to `target` made from the frame at `here` is made from: by
 * the records, then by the tables. */
static HeroCbFrom hero_cb_from(HeroCbThread *t, uintptr_t here, uintptr_t target) {
    HeroCbFrom f = hero_cb_from_records(t, here);
#if defined(HERO_CFI)
    if (f.kind == HERO_CB_FROM_NONE) {
        /* Out of the runtime's own function first, whose frame register
         * `here` is: only by a row that finds its caller from that register,
         * its stack pointer being unknown here. */
        uintptr_t pc = hero_cb_called_at(here), sp = here, fp = here, lr = 0, lo = 0, hi = 0;
        HeroCfiRow row;
        if (pc != 0 && hero_cb_walk_stack(t, here, &lo, &hi) && hero_own_cfi_row(pc, 1, &row) &&
            row.cfa_reg == HERO_CFI_FP && hero_stack_c_step(&row, &pc, &sp, &fp, &lr, 0, lo, hi)) {
            f = hero_cb_from_tables(t, pc, sp, fp, target);
        }
    }
#else
    (void)target;
#endif
    return f;
}

/* THE DOOR A CALLBACK WAS CALLED UNDER, asked of C's frames above it while they
 * stand, by the records and then by the tables: `frame` the first word of its
 * record, `ret` the return address into C, `c_sp` the lowest byte of C's stack
 * in use there and `top` C's stack pointer where it called (`HeroCbEntry`); the
 * two are one where C was handed the trampoline, and `frame` is then C's own
 * frame register, else the thunk's record, whose first word that is. */
static HeroCbDoor *hero_cb_called_under(HeroCbThread *t, uintptr_t frame, uintptr_t ret, uintptr_t c_sp, uintptr_t top,
                                        uintptr_t lo, uintptr_t hi, uintptr_t target) {
    if (t->newest == NULL) return NULL;
    HeroCbDoor *up = hero_cb_reached_from(t, frame, c_sp - 1, lo, hi);
#if defined(HERO_CFI)
    if (up == NULL) {
        HeroCbFrom f = hero_cb_from_tables(t, ret, top, top == c_sp ? frame : hero_stack_word(frame), target);
        if (f.kind == HERO_CB_FROM_DOOR) up = f.door;
    }
#else
    (void)ret;
    (void)top;
    (void)target;
#endif
    return up;
}

static HeroCbDoor *hero_cb_up_of(HeroCbThread *t, const HeroCbEntry *e, uintptr_t lo, uintptr_t hi, uintptr_t target) {
    if (e->under != NULL) return e->under;
    return hero_cb_called_under(t, (uintptr_t)e->frame, (uintptr_t)e->ret, e->c_sp, e->top, lo, hi, target);
}

/* Whether `target` lands at or above `top`, the top of what a callback holds
 * of C's stack (`HeroCbEntry.top`: C's stack pointer where it called the
 * trampoline, or the top of the thunk's frame), on the very stack of C's
 * `top` stands in, `[lo, hi)`: the range each lies in asked apart, as the
 * decision asked it, so a landing on a coroutine's stack carved from the
 * thread's own is never read as one on the thread's own stack above it. Then
 * the callback, and the thunk's frame where it called one, are gone for good,
 * wherever the jump is made from. A landing at `top` itself is C's frame that
 * called, its stack pointer as it was at the call. */
static bool hero_cb_lands_above(uintptr_t top, uintptr_t target, uintptr_t *lo, uintptr_t *hi) {
    uintptr_t tlo = 0, thi = 0;
    return top != 0 && target >= top && hero_cb_c_range(top, lo, hi) && hero_cb_c_range(target - 1, &tlo, &thi) &&
           tlo == *lo && thi == *hi;
}

/* A HANDLER WHOSE SIGNAL INTERRUPTED A DECISION, for `hero_cb_back_across`:
 * -2 where the stack pointer the signal interrupted, `int_sp`, does not lie on
 * this thread's decision stack; else whether a landing at `t` lies back in the
 * call the signal interrupted, C's call into the thunk the stub was deciding
 * for, whose frame record the decision's own record links (`hero_cb_from`
 * reads it the same way): 1 where it lands above that thunk on the stack of
 * C's its record stands in, as a jump that abandons the decision does
 * (`hero_cb_jumped`); -1 where that stack is not known, or where `t` is route
 * A's bound (`bound`) and lies on it at or below the thunk, the true target
 * possibly above; 0 otherwise. Panel 264's R1 asked this of a callback that
 * was current, and the decision stack, which step 229a made a stack of the
 * runtime's own to the rule judging a handler left (defect d-lane-sig4-3),
 * had no answer there: a watchdog jumping back to C's loop out of a decision,
 * an end by panel 262's R1, was parked and the next callback refused in
 * OFFSTACK's words (lane r264's gate: three run cases of lane-route,
 * `fixedbugs-a-watchdog-jumping-out-of-callbacks-as-they-are-decided` among
 * them, at -O0). This thread's own record and its stack's words alone:
 * inside a signal. */
static int hero_cb_decision_back(uintptr_t int_sp, uintptr_t t, bool bound) {
    const HeroCbThread *th = &hero_cb_thread;
    uintptr_t top = th->decide_top;
    if (top == 0 || int_sp < top - th->decide_size || int_sp >= top) return -2;
    uintptr_t thunk = ((const uintptr_t *)(top - HERO_CB_DECIDED_BYTES))[0];
#if !defined(_WIN32)
    /* AND A JUMP'S HOOK AT WORK THERE (`hero_cb_hook_run`, defect
     * d-lane-r29measure-3): the call the signal interrupted is the C jump the
     * hook was entered from, whose frames stand above the hook's switch's
     * record on C's stack, read in the decision's place; the decision's
     * record there is an older decision's. Read as the decision's, a watchdog
     * installed `SA_NODEFER` whose alarm came while a jump's work ran there
     * left its handler standing, and the next callback was refused as called
     * inside it (this lane's run of `fixedbugs-a-watchdog-on-main-beside-...`,
     * `--sanitize`, four copies at once: 19 runs of 40). */
    if (th->hook != NULL && th->hook->rec != 0) thunk = th->hook->rec;
#endif
    uintptr_t lo = 0, hi = 0;
    if (hero_cb_lands_above(thunk, t, &lo, &hi)) return 1;
    if (thunk == 0 || !hero_cb_c_range(thunk + 2 * sizeof(uintptr_t), &lo, &hi)) return -1;
    if (bound && t >= lo && t <= thunk) return -1;
    return 0;
}

/* THE DOORS A LANDING PASSES OVER, from `d`, the innermost the jump is made
 * under, on C's stack `[lo, hi)`, which holds the landing: where it lands
 * above that door's C call, the C call and the callback that made it are
 * abandoned, and every one nested above them the landing passes over. */
static void hero_cb_passed(HeroCbThread *t, HeroCbDoor *d, uintptr_t target, uintptr_t lo, uintptr_t hi) {
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    while (d != NULL && d->c_top <= target) {
        HERO_CB_STEP(steps, most, "the doors a jump passes over", HERO_CB_WALK_DOORS);
        HeroCbEntry *e = d->owner;
        /* A callback C had jumped over under this door, seen by nobody then,
         * goes with it, its doors closed by their links while their frames
         * still stand (`hero_cb_abandon_under`): `hero_cb_abandon_entry`
         * finds them by where they lie, and the sanitizer's fake frames lie on
         * no stack. Left linked there, the next jump's hook read a door whose
         * entry another callback had written over (defect 3419: Linux arm64,
         * `--sanitize`, a watchdog's jumps out of such callbacks, the
         * sanitizer's report in `hero_cb_keep_crossings` in 6 runs of 6, and
         * in none of 6 since). */
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
        hero_cb_abandon_under(d, t->jump_sure);
#else
        hero_cb_abandon_under(d, true);
#endif
        hero_cb_unlink(d);
        hero_cb_unpoison(e->stack->lo, *d->rec_at);
        if (target < e->top) return;
        HeroCbDoor *up = e->under;
        /* NESTED ON A STACK OF ITS OWN, IT STILL STANDS UNDER A DOOR (lane
         * bpp-hmc): a callback C called from inside an older door's C call
         * takes a stack of its own where its caller's has less room left
         * than C's had (`hero_cb_decide`), and then names no door, so the
         * landing above both gave back the inner one alone and held the
         * outer, its stack with it, for good: on a coroutine's 256 KiB
         * stack, a callback calling C that calls a callback, both left by
         * C's `longjmp` or `setcontext` to a context saved above them, was
         * refused with 3,855 stacks held and 7,709 callbacks left, where
         * 20,000 were asked (the lane's shapes 11 and 2, this Mac; the same
         * on the thread's own stack ran right). The door it stands under
         * is found as the decision found its nesting, by the frame records
         * above where C called it on this same stack, or by C's tables where
         * they reach none (`hero_cb_called_under`, defect 3453), and the walk
         * goes on from there while the landing lies above it. */
        if (up == NULL) up = hero_cb_up_of(t, e, lo, hi, target);
        hero_cb_abandon_entry(t, e);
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

#if defined(HERO_CB_ASAN) && !defined(_WIN32)
/* WHETHER THE FRAMES A JUMP ABANDONS CERTAINLY END THERE (defect
 * d-lane-route-sig2-3), so their fake stacks may be destroyed: the jump is
 * made, at `here`, from a stack of the runtime's own (a callback's, or the
 * decision stack), from the alternate stack a handler runs on, or, below
 * `door`'s C call's top on the range `[lo, ...)` that call runs on, from
 * inside that call. Anywhere else the thread reached by a switch this runtime
 * never saw: a handler that interrupted a callback and switched by the
 * program's own assembly into a coroutine carved from a frame above it, whose
 * jump within the coroutine the hook reads as leaving the callback for C's
 * stack above it, while the handler and the callback wait to be switched back
 * to (`fixedbugs-2919-a-timer-whose-handler-switches-into-its-own-transcribed-
 * boost-coroutine-carved-from-the-runners-frame-...`: their fake stack
 * destroyed, the handler's switch back wrote into it, Linux arm64
 * `--sanitize`). There the records are given back as before and no fake
 * stack is destroyed or owed: the current one is handed on, as every switch
 * was until this defect. */
static bool hero_cb_jump_sure(const HeroCbThread *t, uintptr_t here, const HeroCbDoor *door, uintptr_t lo) {
    /* Asked cheapest first: the stacks of the callback current and of the
     * newest door's owner, the decision stack, the door's C call, the
     * alternate stack (a system call), every runtime stack this thread mapped
     * last, in its own record, never the registry's 8,192 slots (defect
     * 3316: `here` is this thread's frame). */
    const HeroCbEntry *cur = (const HeroCbEntry *)hero_cb_current;
    if (cur != NULL && here >= cur->stack->lo && here < cur->stack->hi) return true;
    const HeroCbEntry *owner = t->newest != NULL ? t->newest->owner : NULL;
    if (owner != NULL && here >= owner->stack->lo && here < owner->stack->hi) return true;
    if (t->decide_top != 0 && here < t->decide_top && here >= t->decide_top - t->decide_size) return true;
    if (door != NULL && here >= lo && here < door->c_top) return true;
    stack_t alt;
    if (sigaltstack(NULL, &alt) == 0 && (alt.ss_flags & SS_DISABLE) == 0 && here >= (uintptr_t)alt.ss_sp &&
        here - (uintptr_t)alt.ss_sp < (uintptr_t)alt.ss_size) {
        return true;
    }
    uintptr_t rlo = 0, rhi = 0;
    return hero_cb_mine_of(here, &rlo, &rhi);
}

/* The fake stack the stack of C's `[lo, hi)` a jump lands on had, `fake`,
 * owed by the jump's hook (defect d-lane-route-sig2-3); the first found, the
 * innermost callback's, kept. */
static void hero_cb_land_on(HeroCbThread *t, void *fake, uintptr_t lo, uintptr_t hi) {
    if (!t->jump_sure || t->jump_land_hi > t->jump_land_lo || hi <= lo) return;
    t->jump_land = fake;
    t->jump_land_lo = lo;
    t->jump_land_hi = hi;
}
#endif

/* A DOOR'S C CALL LEFT FOR ANOTHER STACK, AND SWITCHED BACK INTO (defect
 * d-lane-ci14-triage-3). A jump made from inside a door's C call, at `here`,
 * that lands outside the call's frames `[here, c_top)` and leaves the door
 * open went to another stack: a jump within one stack lands above the frame
 * it is made from, and one landing above the call's top that leaves the door
 * open lands on another stack than the call's (`hero_cb_jumped`). A fibre's
 * switch from inside the call, then (OpenSSL's ASYNC, a coroutine of the
 * program's own assembly yielding from a function it called back or switching
 * to another), and the call's frames wait to be switched back into
 * (`HeroCbDoor.left_at`). A jump that later lands among them switches back
 * into that call (`hero_cb_resumes`): it leaves the stack it is made from for
 * another, wherever the two lie, and gives back nothing it would give back
 * landing in C's frames above the callbacks it is made under. Until then a
 * fibre carved from a C frame above the callback that switched to it lay
 * inside the thread's own range by its addresses alone, so the switch into it
 * read as a landing in C's frames above that callback, which was given back
 * while its frames stood: its runtime stack to the spares, and since lane
 * fakestack's step 243a its fake stack destroyed, the record of the door it
 * switched from inside it (Linux arm64 `--sanitize`, SEGV in
 * `hero_cb_door_close`, 10 runs of 10). A landing on a stack `makecontext` was
 * handed is told apart by its range, and passes no door either way. `lo` is
 * the low end of the range `d`'s call runs on. */
static void hero_cb_left_for(HeroCbDoor *d, uintptr_t target, uintptr_t here, uintptr_t lo) {
    if (target != 0 && here >= lo && here < d->c_top && (target < here || target >= d->c_top)) {
        d->left_at = here;
        d->thread->any_left = true;
    }
}

/* THE PARKED TABLE (defect d-lane-r29measure-2). Its slots: the thread
 * record's own, or the mapping it moved to once they were full. */
static HeroCbParked *hero_cb_parked_slots(HeroCbThread *t, uint32_t *cap) {
    if (t->parked != NULL) {
        *cap = t->parked_cap;
        return t->parked;
    }
    *cap = HERO_CB_PARKED;
    return t->parked_in;
}

/* A slot no longer kept; the slots in use end at the last one kept. */
static void hero_cb_parked_free(HeroCbThread *t, HeroCbParked *p, uint32_t at) {
    p[at].hi = 0;
    while (t->parked_used > 0 && p[t->parked_used - 1].hi == 0) t->parked_used -= 1;
}

/* A slot for one more stack where every slot is kept. First the slots whose
 * frame is gone, by the frame's record, read where it lies on the thread's
 * own stack, which stands while the thread does (a record on a coroutine's
 * stack is not read: that stack may be given back, and its slot stays kept);
 * then, with none, the table moved to a mapping twice its size, the old one
 * given back once copied. Nothing kept is ever forgotten: a stack the table
 * no longer held, switched back into, read as a landing in C's frames above
 * the callback, which was given back while its frames stood (the 65th park
 * of a table of 64, `fib65`: the run hung or faulted at every build, nothing
 * said). Where the system maps no more, or the table reaches
 * `HERO_CB_PARKED_MOST`, the program is refused in words here. Every signal
 * is held by the caller (`hero_cb_jumped`). */
__attribute__((no_sanitize("address"))) static uint32_t hero_cb_parked_room(HeroCbThread *t) {
    uint32_t cap = 0;
    HeroCbParked *p = hero_cb_parked_slots(t, &cap);
    const HeroSignalStack *own = t->own;
    uint32_t free_at = cap;
    for (uint32_t i = 0; i < t->parked_used; i += 1) {
        uintptr_t hi = p[i].hi;
        if (hi == 0 || own == NULL || own->hi <= own->lo || hi < own->lo || hi + 2 * sizeof(uintptr_t) > own->hi) continue;
        const uintptr_t *rec = (const uintptr_t *)hi;
        if (HERO_RECORD_WORD(rec, 0) != p[i].rec[0] || HERO_RECORD_WORD(rec, 1) != p[i].rec[1]) {
            p[i].hi = 0;
            if (free_at == cap) free_at = i;
        }
    }
    if (free_at != cap) {
        while (t->parked_used > 0 && p[t->parked_used - 1].hi == 0) t->parked_used -= 1;
        return free_at;
    }
    if (cap >= HERO_CB_PARKED_MOST) {
        hero_cb_refuse("a thread of this program left C's frames on more stacks carved above a callback's C call "
                       "than this runtime keeps (33,554,432), none of them switched back into: each was left by a "
                       "jump and is remembered until a jump switches back into it, so a switch into it is never "
                       "taken for a landing that gives the callback back; switch back into the stacks C parked, or "
                       "let their frames return, before parking more");
    }
    uint32_t grown = cap * 2;
    size_t page = hero_page_size();
    size_t bytes = ((size_t)grown * sizeof(HeroCbParked) + page - 1) & ~(page - 1);
    void *map = mmap(NULL, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (map == MAP_FAILED) {
        hero_cb_refuse("a thread of this program left C's frames on more stacks carved above a callback's C call "
                       "than the room it had to remember them, and the system mapped no more: each is remembered "
                       "until a jump switches back into it, so a switch into it is never taken for a landing that "
                       "gives the callback back, and the program ends here rather than forget one");
    }
    memcpy(map, p, (size_t)cap * sizeof(HeroCbParked));
    if (t->parked != NULL) {
        size_t old = ((size_t)cap * sizeof(HeroCbParked) + page - 1) & ~(page - 1);
        munmap(t->parked, old);
    }
    t->parked = (HeroCbParked *)map;
    t->parked_cap = (uint32_t)(bytes / sizeof(HeroCbParked));
    return cap;
}

/* And the table, where `hero_cb_spans_gone` gives its own back: its mapping given back where it had grown into one, no slot kept. */
static void hero_cb_parked_gone(HeroCbThread *t) {
    HeroCbParked *grown = t->parked;
    size_t page = hero_page_size();
    size_t bytes = ((size_t)t->parked_cap * sizeof(HeroCbParked) + page - 1) & ~(page - 1);
    t->parked = NULL;
    t->parked_cap = 0;
    t->parked_used = 0;
    if (grown != NULL) munmap(grown, bytes);
}

/* AND C'S FRAMES LEFT ON A STACK CARVED ABOVE A DOOR'S C CALL: a fibre
 * parked by C itself, its function called back and returned (the same
 * defect's shapes). With no callback current, C running at `here`, at or
 * above an open door's C call's top on the range that call runs on, runs on a
 * stack carved from a frame above the callback that opened the door, since no
 * frame of C's own stands below a callback's caller while the callback lives;
 * a jump from there landing below `here` leaves that stack, its frames
 * waiting from `here` up. Kept as `[here, top)`, `top` the first frame record
 * above `here` on the chain of C's frames that callback was called from, the
 * record of the frame the stack was carved from or of its caller: C's frames
 * above a callback are reached by a jump only at a frame's own stack pointer,
 * which for a frame making its record at its top (clang's) lies below the
 * carved stack, and for one making it at its foot (GCC's) is its caller's,
 * that very record. So nothing between `here` and `top` is a frame a jump
 * returns into while that frame stands (`hero_cb_resumes` asks it). The doors
 * are asked oldest first, whose callback C called on the thread's own stack
 * where any was: a callback called on a fibre is called from a chain that
 * ends at its fibre's top. Not kept where no chain climbs past `here` inside
 * its range. */
__attribute__((no_sanitize("address"))) static void hero_cb_park(HeroCbThread *t, uintptr_t target, uintptr_t here) {
    if (target == 0 || target >= here || t->newest == NULL) return;
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    HeroCbDoor *d = t->newest;
    while (d->older != NULL) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        d = d->older;
    }
    uintptr_t top = 0;
    steps = 0;
    for (; d != NULL && top == 0; d = d->newer) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        const HeroCbEntry *o = d->owner;
        uintptr_t lo = 0, hi = 0;
        if (o == NULL || here < d->c_top || !hero_cb_c_range(d->c_top, &lo, &hi) || here >= hi) continue;
        uintptr_t fp = (uintptr_t)o->frame, below = o->c_sp - 1;
        while (top == 0) {
            if (fp <= below || fp < lo || fp >= hi || hi - fp < 2 * sizeof(uintptr_t) ||
                (fp & (sizeof(uintptr_t) - 1)) != 0) {
                break;
            }
            if (fp > here) top = fp;
            below = fp;
            fp = HERO_RECORD_WORD((const uintptr_t *)fp, 0);
        }
    }
    if (top == 0) return;
    uint32_t cap = 0;
    HeroCbParked *p = hero_cb_parked_slots(t, &cap);
    uint32_t at = t->parked_used;
    for (uint32_t i = 0; i < t->parked_used && at == t->parked_used; i += 1) {
        if (p[i].hi == 0 || (p[i].lo == here && p[i].hi == top)) at = i;
    }
    if (at == cap) {
        at = hero_cb_parked_room(t);
        p = hero_cb_parked_slots(t, &cap);
    }
    if (at == t->parked_used) t->parked_used = at + 1;
    p[at].lo = here;
    p[at].hi = top;
    p[at].rec[0] = HERO_RECORD_WORD((const uintptr_t *)top, 0);
    p[at].rec[1] = HERO_RECORD_WORD((const uintptr_t *)top, 1);
}

/* Whether a landing at `target` switches back into frames a jump left: a
 * door's C call (`hero_cb_left_for`), `from` the door whose C call the jump
 * is made from, which a jump within its own call does not switch back into;
 * or C's frames on a stack carved above a door's call (`hero_cb_park`), the
 * innermost kept below `target`, where the frame it was carved from still
 * stands. Neither where `judged`, the callback whose landing above it the
 * jump is asked of, was called from among those frames: C runs there again,
 * and they wait for nothing. What it lands among runs again, and is left no
 * longer. */
__attribute__((no_sanitize("address"))) static bool hero_cb_resumes(HeroCbThread *t, const HeroCbDoor *from,
                                                                     const HeroCbEntry *judged, uintptr_t target) {
    uint64_t most = hero_cb_most(HERO_CB_WALK_DOORS), steps = 0;
    for (HeroCbDoor *d = t->newest; d != NULL; d = d->older) {
        HERO_CB_STEP(steps, most, "this thread's open doors", HERO_CB_WALK_DOORS);
        if (d != from && d->left_at != 0 && target >= d->left_at && target < d->c_top &&
            (judged == NULL || judged->top < d->left_at || judged->top >= d->c_top)) {
            d->left_at = 0;
            return true;
        }
    }
    if (judged == NULL) return false;
    uint32_t cap = 0;
    HeroCbParked *p = hero_cb_parked_slots(t, &cap);
    for (;;) {
        uint32_t in = t->parked_used;
        for (uint32_t i = 0; i < t->parked_used; i += 1) {
            if (p[i].hi != 0 && target >= p[i].lo && target < p[i].hi && (in == t->parked_used || p[i].lo > p[in].lo)) {
                in = i;
            }
        }
        if (in == t->parked_used) return false;
        /* The frame it was carved from standing: its record holding what it
         * held (another frame at that address names another caller or another
         * return; a record changed is a frame gone, and its stack with it, so
         * the next innermost is asked: a fibre carved inside another's frame
         * gone, the landing is among the outer one's). Not asked of the chain
         * the callback was called from, which a callback on another fibre
         * reaches no record above its own fibre's top by (a task switching to
         * another from inside its function). */
        const uintptr_t *rec = (const uintptr_t *)p[in].hi;
        if (HERO_RECORD_WORD(rec, 0) != p[in].rec[0] || HERO_RECORD_WORD(rec, 1) != p[in].rec[1]) {
            hero_cb_parked_free(t, p, in);
            continue;
        }
        if (judged->top >= p[in].lo) return false;
        hero_cb_parked_free(t, p, in);
        return true;
    }
}

/* A JUMP LEAVING ONE CALLBACK'S OWN FRAMES, `e`'s (or the decision that made
 * it current), for `target`. Landing on its runtime stack it leaves nothing.
 * Landing at or above where C called it on C's stack, the callback is
 * abandoned for good, and so is what the landing passes over
 * beyond it. Landing anywhere else, on another stack, its frames can be
 * resumed only through a save point made inside them, a handler's: with none
 * the callback is abandoned for good; with one it is suspended, its stack held
 * for that resumption, and no longer the thread's current callback, so the
 * callbacks C calls meanwhile take stacks of their own. */
static void hero_cb_leaves(HeroCbThread *t, HeroCbEntry *e, uintptr_t target, bool back) {
    HeroCbStack *s = e->stack;
    if (target - 1 >= s->lo && target - 1 < s->hi) return;
    uintptr_t lo = 0, hi = 0;
    bool above = !back && hero_cb_lands_above(e->top, target, &lo, &hi);
    if (!above && s->saved) {
        uintptr_t cur = (uintptr_t)hero_cb_current;
        if (cur >= s->lo && cur < s->hi) hero_cb_current = NULL;
        return;
    }
    HeroCbDoor *up = above ? hero_cb_up_of(t, e, lo, hi, target) : NULL;
#if defined(HERO_CB_ASAN) && !defined(_WIN32)
    /* Landing on C's stack it was entered from, that stack's fake stack is the
     * one its entry kept, the newest kept of it (defect d-lane-route-sig2-3). */
    if (above) hero_cb_land_on(t, e->fake_c, lo, hi);
#endif
    /* AND C'S FRAMES IT LEFT, BETWEEN THE CALLBACK AND THE LANDING, CLEARED
     * OF THE SANITIZER'S MARKS (defect 3476, 2026-12-25). At a jump
     * the sanitizer clears the stack it was told of, which a handler that
     * interrupted the callback's own code leaves from: the callback's. C's
     * frames above kept theirs, all but the 64 KiB the leap clears below its
     * landing (`HERO_FIBER_CLEAR`), and what C built without the sanitizer,
     * or a signal's frame, laid over them was reported: a correct program
     * ended in 14 of 40 runs in Linux arm64 at `--sanitize -O0`, by a
     * watchdog out of a callback 400 of C's frames deep, 0 of 40 since. A
     * jump made from inside a C call the callback makes needs nothing here
     * (`hero_cb_passed`): the stack told is C's own there. */
    if (above) hero_cb_unpoison(e->c_sp, target);
    hero_cb_abandon_entry(t, e);
    if (up != NULL) hero_cb_passed(t, up, target, lo, hi);
}

/* A JUMP OF THE SETJMP FAMILY to `target` (the stack pointer it installs),
 * made from the frame at `here`, from the jump's own hook (Darwin's
 * `parts/rebind_jump.c`, Linux's `parts/sigjump_save.c`): what it abandons of
 * route (b'')'s records is given back, by where it is made from
 * (`hero_cb_from`): from inside a door's C call, the doors and callbacks the
 * landing passes over (`hero_cb_passed`); from a callback's own frames, or the
 * decision that made it current, that callback and what lies beyond it
 * (`hero_cb_leaves`); from a decision with no callback current yet, the stack
 * it took. A jump whose landing the walk cannot place, or made under no door
 * it finds (defect 3453), gives nothing back, and what it abandoned stays
 * held, counted, as the end of the program reads it. */
__attribute__((unused)) static void hero_cb_jumped(uintptr_t target, uintptr_t here) {
    HeroCbThread *t = &hero_cb_thread;
    hero_cb_decide_restore(t);
    hero_cb_keep_crossings(t, target);
    if (hero_cb_current == NULL && t->newest == NULL && t->taking == NULL) return;
    /* Every signal but a fault's held while the records are given back: a
     * handler installed with `SA_NODEFER` runs again inside this one, and its
     * jump left this hook half done for good, the callback no longer current
     * and its stack never given back (lane route-sig's instrument, Linux arm64
     * `--sanitize`: the sanitizer's clearing of a stack's shadow outlasted the
     * alarm's period, and every abandoned stack was mapped anew, 127 of 127,
     * until the room's gibibyte was full). */
    sigset_t was;
    hero_cb_hold_all(&was);
#if defined(HERO_CB_ASAN)
    /* THE FAKE STACKS (defect d-lane-route-sig2-3): a landing's doom left
     * from before destroyed; the one current now, which the callback the jump
     * abandons may own, read before anything is given back; what the jump
     * owes said to `parts/sigfiber.c` once it is. */
    hero_fiber_settle_own();
    t->jump_sure = false;
    t->jump_cur = __asan_get_current_fake_stack();
    t->jump_dead = NULL;
    t->jump_land = NULL;
    t->jump_land_lo = 0;
    t->jump_land_hi = 0;
#endif
    if (target != 0) {
        HeroCbFrom f = hero_cb_from(t, here, target);
        /* A LANDING THAT SWITCHES BACK INTO FRAMES A JUMP LEFT, a door's C
         * call or C's own on a stack carved above one (`hero_cb_resumes`,
         * defect d-lane-ci14-triage-3), lands on another stack than the one
         * the jump is made from, wherever the two lie: never in C's frames
         * above what the jump is made under. Asked once, of the callback
         * whose landing above it would be judged. */
        const HeroCbEntry *judged = (const HeroCbEntry *)hero_cb_current;
        if (f.kind == HERO_CB_FROM_DOOR) {
            judged = f.door->owner;
        } else if (f.kind == HERO_CB_FROM_ENTRY) {
            judged = f.entry;
        } else if (f.kind == HERO_CB_FROM_NONE && hero_cb_current == NULL && t->newest != NULL) {
            judged = t->newest->owner;
        }
        bool back = hero_cb_resumes(t, f.kind == HERO_CB_FROM_DOOR ? f.door : NULL, judged, target);
        if (f.kind == HERO_CB_FROM_DOOR) {
            /* A LANDING ON THE STACK THE DOOR'S C CALL RUNS ON, asked of the
             * landing's own range as every other branch asks it (defect
             * d-lane-route-sig2-3): a coroutine's stack `makecontext` was
             * handed, carved from a frame of C's above the callback, lies
             * inside the thread's own range by its addresses alone, and a
             * `_longjmp` from the door's C call into it, a switch that C
             * comes back from (OpenSSL's ASYNC: `fixedbugs-2852-fibres-carved-
             * ...` and two of 2853's), gave the callback back while its frames
             * stood, and its fake stack, the door's record in it, destroyed
             * (Linux arm64 `--sanitize`, SEGV in `hero_cb_door_close`). */
            HeroCbEntry *o = f.door->owner;
            uintptr_t lo = o->c_lo, hi = o->c_hi, tlo = 0, thi = 0;
            uintptr_t c_top = f.door->c_top;
            bool known = lo != 0 || hero_cb_c_range(c_top, &lo, &hi);
            bool passes = !back && known && target >= lo && target < hi && hero_cb_c_range(target - 1, &tlo, &thi) &&
                          tlo == lo && thi == hi;
            if (passes) {
#if defined(HERO_CB_ASAN)
                t->jump_sure = hero_cb_jump_sure(t, here, f.door, lo);
#endif
                hero_cb_passed(t, f.door, target, lo, hi);
            }
            /* The door left open, its call is left for another stack where
             * the landing is not among its frames (`hero_cb_left_for`); a
             * door passed is gone, its record with the frames it stood in. */
            if (known && !(passes && c_top <= target)) hero_cb_left_for(f.door, target, here, lo);
        } else if (f.kind == HERO_CB_FROM_ENTRY) {
#if defined(HERO_CB_ASAN)
            t->jump_sure = hero_cb_jump_sure(t, here, NULL, 0);
#endif
            hero_cb_leaves(t, f.entry, target, back);
        } else if (f.kind == HERO_CB_FROM_DECISION && hero_cb_decision_standing(t)) {
            /* A JUMP THAT STAYS INSIDE THE HANDLER WHOSE SIGNAL INTERRUPTED THE
             * DECISION (defect 3307, as `hero_cb_decide_restore` reads it):
             * the decision lives under the handler and resumes when it
             * returns, so nothing of it is given back, not the callback it
             * made current, whose stack it is about to switch onto. Given
             * back, the case's alarm on an alternate stack died 1 run of 3
             * at plain -O2 in Linux x86-64, and under MemorySanitizer at -O0
             * read a wild record as the current callback's in
             * `hero_cb_decide_c`. */
        } else if (f.kind == HERO_CB_FROM_DECISION) {
            HeroCbEntry *e = (HeroCbEntry *)hero_cb_current;
            const HeroCbDecided *b = f.decided;
            uintptr_t lo = 0, hi = 0;
#if defined(HERO_CB_ASAN)
            /* The decision stack's fake stack, current where it is the stack
             * told, abandoned with the decision. */
            t->jump_sure = hero_cb_jump_sure(t, here, NULL, 0);
            if (t->jump_sure && hero_fiber_told_within(t->decide_top - t->decide_size, t->decide_top)) {
                t->jump_dead = t->jump_cur;
            }
#endif
            if (e != NULL && (uintptr_t)e->frame == b->fp) {
                hero_cb_leaves(t, e, target, back);
            } else if (!back && hero_cb_lands_above(hero_cb_decided_top(b), target, &lo, &hi)) {
#if defined(HERO_CB_ASAN)
                hero_cb_land_on(t, b->fake_c, lo, hi);
#endif
                hero_cb_taken_back(t);
                uintptr_t top = hero_cb_decided_top(b);
                uintptr_t ret = top == b->c_sp ? b->lr : hero_stack_word(b->fp + sizeof(uintptr_t));
                HeroCbDoor *up = hero_cb_called_under(t, b->fp, ret, b->c_sp, top, lo, hi, target);
                if (up != NULL) hero_cb_passed(t, up, target, lo, hi);
            }
        } else if (hero_cb_current != NULL) {
            /* AND WHERE THE WALK FINDS NONE OF THEM: a chain of frame records
             * broken by code built without them, as the sanitizer's own runtime
             * is, which a handler interrupted (`__asan::FakeStack::GC` under
             * `__asan_handle_no_return`, 5 of 20,000 jumps of an `SA_NODEFER`
             * watchdog, Linux arm64 `--sanitize`, each one stack held for good).
             * A landing at or above where C called the current callback, on
             * C's stack, leaves that callback for good wherever the jump is
             * made from; one anywhere else gives nothing back, as before. */
            HeroCbEntry *e = (HeroCbEntry *)hero_cb_current;
            uintptr_t lo = 0, hi = 0;
#if defined(HERO_CB_ASAN)
            t->jump_sure = hero_cb_jump_sure(t, here, NULL, 0);
#endif
            if (!back && hero_cb_lands_above(e->top, target, &lo, &hi)) hero_cb_leaves(t, e, target, false);
        } else if (t->newest != NULL) {
            /* AND WITH NO CALLBACK CURRENT, MADE UNDER NO DOOR EITHER CLIMB
             * FOUND (defect 3453): NOTHING IS GIVEN BACK. Until then the newest
             * door was taken for the one the jump was made under, and a landing
             * above its C call gave its callback back: with C under no door, as
             * a scheduler `main` called that jumps within its own frames while
             * a coroutine it copied out waits inside a callback, that callback
             * was alive. What is left here of C that is under a door is C that
             * neither keeps frame records nor is described by a table, or runs
             * on a stack of its own begun by such C: what its jump abandons is
             * held, counted, as what a jump nobody hears leaves (defect 3474),
             * until C returns through an older door over it
             * (`hero_cb_abandon_under`). A stop in words at worst, and never a
             * live callback's frames written over. A fibre C parks above a
             * door's call is kept (`hero_cb_park`). */
            hero_cb_park(t, target, here);
        }
    }
    hero_cb_taken_back(t);
    int spares = 0;
    uint64_t most = hero_cb_most(HERO_CB_WALK_STACKS), steps = 0;
    for (const HeroCbStack *k = t->spares; k != NULL; k = k->next_spare) {
        HERO_CB_STEP(steps, most, "this thread's spare stacks", HERO_CB_WALK_STACKS);
        spares += 1;
    }
    t->spare_count = spares;
#if defined(HERO_CB_ASAN)
    hero_fiber_owe(t->jump_dead, t->jump_land, t->jump_land_lo, t->jump_land_hi);
    t->jump_sure = false;
    t->jump_cur = NULL;
    t->jump_dead = NULL;
#endif
    hero_cb_let_all(&was);
}
#if defined(HERO_CB_TEST_HOOKS)
/* THE TESTS' HOOK, built only where the build defines `HERO_CB_TEST_HOOKS`
 * (the `special` suite's copy of the runtime, `tests/harness/special_walks.hero`),
 * never in a program's own runtime: this thread's list `which` made to meet
 * itself, as a defect might leave it, so a test proves the walks' bounds
 * live. 1: the oldest open door's `older` names that door; 2: the first spare
 * stack's `next_spare` names that stack. 1 where the list had a record to
 * corrupt, 0 where it had none. */
int64_t hero_cb_test_cycle(int64_t which);
int64_t hero_cb_test_cycle(int64_t which) {
    HeroCbThread *t = &hero_cb_thread;
    if (which == 1) {
        HeroCbDoor *d = t->newest;
        while (d != NULL && d->older != NULL) d = d->older;
        if (d == NULL) return 0;
        d->older = d;
        return 1;
    }
    if (which == 2 && t->spares != NULL) {
        t->spares->next_spare = t->spares;
        return 1;
    }
    return 0;
}
#endif
#else
/* Windows: no jump hook calls these; a C jump over callbacks is seen by the
 * doors' handler above. */
static int hero_cb_decision_back(uintptr_t int_sp, uintptr_t t, bool bound) {
    (void)int_sp;
    (void)t;
    (void)bound;
    return -2;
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

__attribute__((unused)) static bool hero_cb_door_frame(uintptr_t target, uintptr_t fp) {
    (void)target;
    (void)fp;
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

__attribute__((unused)) static void hero_cb_jumped(uintptr_t target, uintptr_t here) {
    (void)target;
    (void)here;
}

__attribute__((unused)) static void hero_cb_saving(uintptr_t at) { (void)at; }
#endif

/* `parts/spawn.c`: the body the runtime's own thread runs is entered where it
 * is, the one entry C's stack pointer stands at `at` for. */
static void hero_cb_in_place_at(uintptr_t at) { hero_cb_thread.in_place = at; }

/* THE PAGES OF `s` BELOW WHAT THE CALLBACKS WAITING ON IT KEEP, given back to
 * the system, `s` counted without them from here on; how many bytes went, 0
 * where none did. No door is read, only the stack's own record: where its last
 * door was opened from (`deep`, that function's frame, and what the door's
 * switch keeps lies less than `HERO_CB_DEEP_KEEPS` below it), every other door
 * on it standing above. That frame itself was taken for the lowest byte until
 * defect 3527: where the switch's few words lay across a page's edge, one stack
 * in 256 on Linux and one in 1,024 on Darwin, the page they reached into came
 * back zero, and the call they return from with it.
 *
 * NOT WHERE FRAMES MAY STAND BELOW ITS LAST DOOR (`saved`): a callback a
 * signal interrupted, whose handler saved a place among its frames or left for
 * another context without coming back, may be resumed there. It stays whole,
 * counted whole. */
#define HERO_CB_DEEP_KEEPS ((uintptr_t)128)
static size_t hero_cb_below_away(HeroCbStack *s) {
    uintptr_t page = hero_page_size();
    if (s->given != 0 || s->saved != 0) return 0;
    uintptr_t low = (s->deep - HERO_CB_DEEP_KEEPS) & ~(page - 1);
#if defined(_WIN32)
    if (low > s->hi - HERO_CB_WIN_COMMIT) low = s->hi - HERO_CB_WIN_COMMIT; /* as `hero_cb_count_anew` */
    low -= page;
#endif
    if (low <= s->lo || low > s->hi || !hero_cb_pages_away(s, low)) return 0;
    s->given = low - s->lo;
    s->counted -= s->given;
    return s->given;
}

/* A THREAD'S FUNCTION IS OVER, or C ends the thread, its record still its own
 * and its claim standing (defects 3474, 3495 and 3527). C's destructors run on
 * it after this, and may call the program back, or resume a callback that
 * waited inside C. So what goes back here is what nobody can need again: the
 * idle stacks, which no other thread can use, and of each stack a callback of
 * the thread waits on the pages below what it keeps, taken again if it goes on
 * (`hero_cb_whole_again`), so that threads that have ended and are not waited
 * for yet hold what they hold and not what they could: whole, the 129th thread
 * to leave a callback was refused.
 *
 * AND THE THREAD'S OWN TABLES, each a mapping of its own: the record of the
 * stacks it mapped (`HeroCbThread.spans`, defect 3312) and the stacks C parked
 * where they grew past the first 64 (`parked`), where it holds no stack any
 * more; a callback after this begins them anew.
 *
 * ASKED AGAIN in the last round of the thread's destructors, for what those
 * called back left idle (`hero_own_round`, `parts/own_record.c`). The rest goes
 * once somebody has waited for the thread (`hero_cb_away`). */
static void hero_cb_thread_leave(void) {
    HeroCbThread *t = &hero_cb_thread;
    /* A thread C never called back holds none of it, and pays no system call. */
#if !defined(_WIN32)
    if (t->mine == NULL && t->spans == NULL && t->spans_next == NULL && t->parked_used == 0) return;
    sigset_t was;
    hero_cb_hold_all(&was);
#endif
    if (t->mine != NULL) {
        uintptr_t at = (uintptr_t)__builtin_frame_address(0);
#if defined(_WIN32)
        bool may = true;
#else
        bool may = !hero_cb_in_handler() && !hero_cb_on_alt(at);
#endif
        (void)hero_cb_idle_away(t, at, true);
        uint64_t most = hero_cb_most(HERO_CB_WALK_STACKS), steps = 0;
        for (HeroCbStack *s = may ? t->mine : NULL; s != NULL; s = s->next_mine) {
            HERO_CB_STEP(steps, most, "this thread's stacks", HERO_CB_WALK_STACKS);
            bool own = s == t->first; /* in no count */
            if (!own && atomic_load(&s->place->state) != HERO_CB_STANDS) continue;
            if (at >= s->lo && at < s->hi) continue;
            size_t given = hero_cb_below_away(s);
            if (own || given == 0) continue;
            atomic_fetch_sub_explicit(&hero_cb_room_bytes, given, memory_order_relaxed);
            hero_frame_room_free(given);
        }
#if defined(_WIN32)
        hero_cb_limits_raised(t);
#endif
    }
#if !defined(_WIN32)
    if (t->mine == NULL) {
        hero_cb_spans_gone(t);
        hero_cb_parked_gone(t);
    }
    hero_cb_let_all(&was);
#endif
}

/* `hero_thread_over`'s half in this file (`parts/own_record.c`), every signal
 * but a fault's held. A callback the thread leaves current was left by a jump or
 * a switch this runtime never saw, and may be resumed where it was.
 *
 * WHERE C ENDS THE THREAD (`by_c`: `pthread_exit`, a cancellation), no call that
 * stood returns: no callback is current, no decision and no jump's work stands,
 * and the thread's list of doors ends here, unread. glibc unwinds such a
 * thread, whose landings run the callbacks' clean-ups on their runtime stacks
 * and write over the doors below them, which still stood linked, and a walk of
 * them read a null owner (Linux arm64, 3 runs of 3, defect 3474). A callback
 * that waits inside C on a coroutine's stack keeps its door, which no list
 * names any more, and may still be resumed. The decision stack a handler of C's
 * left held is given back, but where this runs on it. */
static void hero_cb_over(bool by_c) {
    HeroCbThread *t = &hero_cb_thread;
    t->in_place = 0;
#if !defined(_WIN32)
    HeroCbEntry *left = (HeroCbEntry *)hero_cb_current;
    if (left != NULL) left->stack->saved = 1;
#endif
    if (by_c) {
        t->newest = NULL;
        hero_cb_current = NULL;
        t->taking = NULL;
#if !defined(_WIN32)
        t->hook = NULL;
        t->any_left = false;
        uintptr_t at = (uintptr_t)__builtin_frame_address(0);
        if (at >= t->decide_top || at < t->decide_top - t->decide_size) hero_cb_decide_restore(t);
#endif
    }
    hero_cb_thread_leave();
}

/* WHAT THE CALLBACKS OF A THREAD THAT IS GONE HELD, given back by whoever
 * waited for it, `t` its record: its idle stacks, its tables, and of each stack
 * a callback of its still waits on the pages that callback does not keep. That
 * stack stands, counted in the room by what it holds, the thread's first with
 * the others now, past the room where it must (defects 3474 and 3505): this
 * runtime cannot tell that C keeps no way back into the callback, though none
 * can run again, one resumed on another thread being refused. Whether any
 * stands. No other thread touches the record: this one's signals are held for
 * the lists' sake alone, the walks' and the unmapping's (`hero_cb_most`). */
static bool hero_cb_away(HeroCbThread *t) {
#if !defined(_WIN32)
    sigset_t was;
    hero_cb_hold_all(&was);
    hero_cb_spans_gone(t);
    hero_cb_parked_gone(t);
#endif
    uint64_t most = hero_cb_most(HERO_CB_WALK_STACKS), steps = 0;
    while (t->spares != NULL) {
        HERO_CB_STEP(steps, most, "an ended thread's spare stacks", HERO_CB_WALK_STACKS);
        HeroCbStack *s = t->spares;
        t->spares = s->next_spare;
        s->next_spare = t->retired;
        t->retired = s;
    }
    t->spare_count = 0;
    hero_cb_unmap_retired(t);
    steps = 0;
    for (HeroCbStack *s = t->mine; s != NULL; s = s->next_mine) {
        HERO_CB_STEP(steps, most, "an ended thread's stacks", HERO_CB_WALK_STACKS);
        size_t given = hero_cb_below_away(s);
        if (s == t->first) {
            t->first = NULL;
            atomic_fetch_add(&hero_frame_held, s->counted);
            hero_cb_count_in(s);
        } else if (given != 0) {
            atomic_fetch_sub_explicit(&hero_cb_room_bytes, given, memory_order_relaxed);
            hero_frame_room_free(given);
        }
    }
#if !defined(_WIN32)
    hero_cb_let_all(&was);
#endif
    return t->mine != NULL;
}

/* How many runtime stacks the process mapped, for a run's own counts. */
int64_t hero_cb_stacks_count(void) { return atomic_load(&hero_cb_stacks_made); }

#else

/* Every other target: no switch; the thunk calls its runner itself
 * (`HERO_CB_IN`, `heroes_runtime.h`), and no thread needs a decision stack. */

/* No decision stack, so a jump's hook works where it is called. */
__attribute__((unused)) static void hero_cb_hook_run(void *arg, void (*fn)(void *)) { fn(arg); }
__attribute__((unused)) static void hero_cb_hook_left(void) {}
__attribute__((unused)) static void hero_cb_hook_unmask(void) {}
__attribute__((unused)) static uintptr_t hero_cb_hook_here(uintptr_t here, uintptr_t at) {
    (void)at;
    return here;
}
__attribute__((unused)) static uintptr_t hero_cb_hook_rec(uintptr_t *lo, uintptr_t *hi) {
    (void)lo;
    (void)hi;
    return 0;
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

__attribute__((unused)) static int hero_cb_back_across(uintptr_t int_sp, uintptr_t t, bool bound) {
    (void)int_sp;
    (void)t;
    (void)bound;
    return 0;
}

__attribute__((unused)) static bool hero_cb_chain_holds(uintptr_t t) {
    (void)t;
    return false;
}

__attribute__((unused)) static bool hero_cb_bounds_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    (void)at;
    (void)lo;
    (void)hi;
    return false;
}

/* The two stacks `parts/signest.c` asks after the thread's own and the
 * alternate one, none where nothing switches: no decision stack is made and no
 * runtime stack mapped (defect 3312; the first was named by defect 3293 for
 * the targets that switch alone). */
__attribute__((unused)) static bool hero_cb_decide_bounds(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    (void)at;
    (void)lo;
    (void)hi;
    return false;
}

__attribute__((unused)) static bool hero_cb_mine_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    (void)at;
    (void)lo;
    (void)hi;
    return false;
}

__attribute__((unused)) static bool hero_cb_own_stack_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi) {
    (void)at;
    (void)lo;
    (void)hi;
    return false;
}

__attribute__((unused)) static void hero_cb_jumped(uintptr_t target, uintptr_t here) {
    (void)target;
    (void)here;
}

__attribute__((unused)) static void hero_cb_saving(uintptr_t at) { (void)at; }

__attribute__((unused)) static bool hero_cb_crosses(uintptr_t target, uintptr_t fp, uintptr_t next, uintptr_t *lo,
                                                    uintptr_t *hi) {
    (void)target;
    (void)fp;
    (void)next;
    (void)lo;
    (void)hi;
    return false;
}

__attribute__((unused)) static bool hero_cb_door_frame(uintptr_t target, uintptr_t fp) {
    (void)target;
    (void)fp;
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

static void hero_cb_in_place_at(uintptr_t at) { (void)at; }

int64_t hero_cb_stacks_count(void) { return 0; }

static size_t hero_cb_room_held(void) { return 0; }
static bool hero_cb_make_room(size_t bytes) {
    (void)bytes;
    return false;
}
static int64_t hero_cb_room_stacks(void) { return 0; }
#if !defined(_WIN32)
static void hero_cb_full_forked(void) {}
#endif


#endif
