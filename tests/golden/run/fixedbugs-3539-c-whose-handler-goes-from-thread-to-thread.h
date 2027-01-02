/* fixedbugs-3539-c-whose-handler-goes-from-thread-to-thread.h: a task of C's on a stack of its own, the signal handler
 * that interrupts it and parks, as a scheduler's does on its timer, and two threads of the program's that go on with it
 * by a plan (defect 3539).
 *
 * THE THREADS' PLAN is words, each the letter of the thread whose turn it is and what it does: `+` it goes on with the
 * task; `d` it does too, and the task parks 32 KiB deeper than it did; `b` it does too, and the task jumps back to the
 * save point its handler made; `c` it calls the program back; `a` it registers an alternate stack, and handlers run
 * there from now on; `o` the same on the one it has already, the runtime's; `i` as `a`, for the second signal's handler
 * alone; `h` a thread of C's own, which nothing told the runtime of, goes on with the task in its place; `e` it goes on
 * with it as it ends, from the destructor of a thread key, this its last word. And while the other's word is not done,
 * its handler waiting at `w`: `t` it swaps to a second task of its own, which lets the handler go on, waits there until
 * that word is done and swaps back; `u` the same by `setcontext`. A thread with no word left returns, whatever the other
 * still has, and one that returns into the program with its handler standing is stopped there (panel 264's R3).
 * THE HANDLER'S PLAN is letters, one after another: `p` it parks the task, back to whichever thread went on with it; `c`
 * it calls the program back; `n` a second signal is taken inside it, whose handler goes on with the plan; `m` it makes a
 * save point; `w` it waits for the first thread's second task; `x` it leaves for that thread by a `setcontext` nothing
 * comes back from. And how it ends: `r` it returns; `j`, `l` and `s` it leaves for where the task was before the signal,
 * by `siglongjmp`, `longjmp` and `setcontext`; `J` as `j`, from frames 64 KiB deeper. */
#ifndef F3539_FROM_THREAD_TO_THREAD
#define F3539_FROM_THREAD_TO_THREAD
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#define _GNU_SOURCE 1
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>

/* AS A THREAD ENDS the address sanitizer takes back the alternate stack it gave it, and gives the system whatever is
 * registered there by then: in Linux the one registered here (*failed to deallocate*); and on macOS, which goes on
 * saying a thread is on its alternate stack where a handler begun there is left on another, the call is refused (EINVAL)
 * and the sanitizer stops. Both with C alone over this header (2027-01-02), so it is asked to give none. */
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
__attribute__((used, visibility("default"), no_sanitize("address", "undefined"))) const char *
__asan_default_options(void) {
    return "use_sigaltstack=0";
}
#endif
#endif

typedef int64_t (*f3539_called)(int64_t);
enum { F3539_STACK = 1024 * 1024 };
static char f3539_words[64], f3539_letters[64];
static _Atomic int f3539_turn, f3539_waits; /* 1: the handler waits at `w`; 2: it may go on */
static volatile int f3539_letter;
static volatile int64_t f3539_steps, f3539_inside;
static f3539_called f3539_back;
static struct sigaction f3539_action;
static char f3539_alternate[2][64 * 1024];

/* The task, the threads' own contexts, and which of them the task runs on; the second task, and where it was left for. */
static ucontext_t f3539_task, f3539_from[2], f3539_before, f3539_second, f3539_home;
static char f3539_second_stack[256 * 1024];
static volatile int f3539_second_at, f3539_second_sets;
static volatile int f3539_on, f3539_taken, f3539_untold; /* `f3539_untold`: a thread of C's own runs the task */
static volatile char f3539_goes; /* the word the task was gone on with by */
static volatile int f3539_traps; /* the thread is ending: macOS gives it no signal but one its own instruction raises */
static pthread_key_t f3539_key;
static pthread_once_t f3539_once = PTHREAD_ONCE_INIT;
static int64_t f3539_ends_who;
static int f3539_ends_at;
static char *f3539_stack;
static sigjmp_buf f3539_masked, f3539_inside_it;
static jmp_buf f3539_plain;

static void f3539_park(void) { swapcontext(&f3539_task, &f3539_from[f3539_on]); }

/* `pages` pages of frames, then the task parks, or its handler leaves. */
__attribute__((noinline)) static void f3539_deeper(int pages, int leaves) {
    volatile char page[4096];
    page[0] = (char)pages;
    if (pages > 1) f3539_deeper(pages - 1, leaves);
    else if (leaves) siglongjmp(f3539_masked, 1);
    else f3539_park();
    page[4095] = page[0];
}

/* How a handler leaves for where the task was: made as C's own code is compiled, and once more with nothing asked of
 * the address sanitizer, for a thread of C's own, which the runtime has no record of and so tells it of no stack. */
#define F3539_LEAVES(how)                          \
    if (how == 'j') siglongjmp(f3539_masked, 1);   \
    else if (how == 'J') f3539_deeper(16, 1);      \
    else if (how == 'l') longjmp(f3539_plain, 1);  \
    else setcontext(&f3539_before)
__attribute__((noinline)) static void f3539_leaves(char how) { F3539_LEAVES(how); }
__attribute__((noinline, no_sanitize("address"))) static void f3539_leaves_untold(char how) { F3539_LEAVES(how); }

/* The handler's letters, one after another. */
__attribute__((noinline)) static void f3539_spells(void) {
    for (;;) {
        char what = f3539_letters[f3539_letter];
        if (what != 0) f3539_letter += 1;
        f3539_steps += 1;
        if (what == 'p') f3539_park();
        else if (what == 'c') f3539_inside += f3539_back(1);
        else if (what == 'n') raise(SIGUSR2);
        else if (what == 'm') (void)sigsetjmp(f3539_inside_it, 1);
        else if (what == 'w') {
            atomic_store(&f3539_waits, 1);
            while (atomic_load(&f3539_waits) != 2) usleep(50);
        }
        else if (what == 'x') setcontext(&f3539_from[f3539_on]);
        else if (what == 'r' || what == 0) return;
        else if (f3539_untold) f3539_leaves_untold(what);
        else f3539_leaves(what);
    }
}
/* The same from 64 KiB below, out of reach of the frames the task makes once its handler is left: a save point of the
 * handler's is jumped back to, and what its frame held is read there before the program is called. */
__attribute__((noinline)) static void f3539_spells_below(int pages) {
    volatile char page[4096];
    page[0] = (char)pages;
    if (pages > 1) f3539_spells_below(pages - 1);
    else f3539_spells();
    page[4095] = page[0];
}
static void f3539_handler(int sig) {
#if defined(__APPLE__)
    if (sig == SIGTRAP && !f3539_traps) { /* not the task's: an abort's own, which a catcher would take for ever */
        signal(SIGTRAP, SIG_DFL);
        return;
    }
#endif
    (void)sig;
    if (strchr(f3539_letters, 'm') != NULL) f3539_spells_below(16);
    else f3539_spells();
}
static void f3539_taken_once(void) {
    if (getcontext(&f3539_before) != 0) abort();
    if (f3539_taken) return;
    f3539_taken = 1;
#if defined(__APPLE__)
    if (f3539_traps) __builtin_trap();
#endif
    raise(SIGUSR1);
}
static void f3539_runs(void) {
    if (sigsetjmp(f3539_masked, 1) == 0) {
        if (setjmp(f3539_plain) == 0) f3539_taken_once();
    }
    f3539_steps += 100; /* the handler is over, and the task goes on */
    for (;;) {
        if (f3539_goes == 'd') f3539_deeper(8, 0);
        else if (f3539_goes == 'b') siglongjmp(f3539_inside_it, 1);
        else f3539_park();
    }
}

static void f3539_install(int sig, int flags) {
    memset(&f3539_action, 0, sizeof f3539_action);
    f3539_action.sa_handler = f3539_handler;
    f3539_action.sa_flags = SA_NODEFER | flags;
    sigemptyset(&f3539_action.sa_mask);
    if (sigaction(sig, &f3539_action, NULL) != 0) abort();
}
static void f3539_installs(int first, int second) {
    f3539_install(SIGUSR1, first);
#if defined(__APPLE__)
    f3539_install(SIGTRAP, first);
#endif
    f3539_install(SIGUSR2, second);
}

/* A new task, and the two plans it is taken through. */
static int64_t f3539_plan(const char *threads, const char *handler) {
    f3539_installs(0, 0);
    if (strlen(threads) >= sizeof f3539_words || strlen(handler) >= sizeof f3539_letters) abort();
    strcpy(f3539_words, threads);
    strcpy(f3539_letters, handler);
    f3539_turn = 0;
    f3539_waits = 0;
    f3539_letter = 0;
    f3539_taken = 0;
    f3539_steps = 0;
    f3539_inside = 0;
    if (getcontext(&f3539_task) != 0) abort();
    free(f3539_stack);
    f3539_stack = (char *)malloc(F3539_STACK);
    if (f3539_stack == NULL) abort();
    f3539_task.uc_stack.ss_sp = f3539_stack;
    f3539_task.uc_stack.ss_size = F3539_STACK;
    f3539_task.uc_link = NULL;
    makecontext(&f3539_task, f3539_runs, 0);
    return 0;
}
/* What a task took: 100 where it was seen past its handler, and one for each letter. The plan is over. */
static int64_t f3539_took(void) {
    free(f3539_stack);
    f3539_stack = NULL;
    return f3539_steps + f3539_inside * 1000;
}

/* The task gone on with, by the word `does`, for the thread `who`. */
static void f3539_goes_on(int64_t who, char does) {
    f3539_goes = does;
    f3539_on = (int)who;
    swapcontext(&f3539_from[who], &f3539_task);
}
static void *f3539_a_thread_of_cs(void *who) {
    f3539_untold = 1;
    f3539_goes_on(*(const int64_t *)who, '+');
    f3539_untold = 0;
    return NULL;
}
static void f3539_as_it_ends(void *unused) {
    (void)unused;
    f3539_traps = 1;
    f3539_goes_on(f3539_ends_who, '+');
    f3539_traps = 0;
    atomic_store(&f3539_turn, f3539_ends_at + 1);
}
static void f3539_key_made(void) {
    if (pthread_key_create(&f3539_key, f3539_as_it_ends) != 0) abort();
}

/* A second task of a thread's, gone to while the handler waits at `w`: it lets the handler go on, waits until the other
 * thread's word is done, and gives the thread back. */
static void f3539_second_runs(void) {
    atomic_store(&f3539_waits, 2);
    while (atomic_load(&f3539_turn) < f3539_second_at) usleep(50);
    if (f3539_second_sets) setcontext(&f3539_home);
    swapcontext(&f3539_second, &f3539_home);
}
static void f3539_to_the_second(int at, int sets) {
    volatile int been = 0;
    if (getcontext(&f3539_second) != 0) abort();
    f3539_second.uc_stack.ss_sp = f3539_second_stack;
    f3539_second.uc_stack.ss_size = sizeof f3539_second_stack;
    f3539_second.uc_link = NULL;
    makecontext(&f3539_second, f3539_second_runs, 0);
    f3539_second_at = at;
    f3539_second_sets = sets;
    if (!sets) {
        swapcontext(&f3539_home, &f3539_second);
        return;
    }
    if (getcontext(&f3539_home) != 0) abort();
    if (been) return;
    been = 1;
    setcontext(&f3539_second);
}

static void f3539_alternates(int64_t who) {
    stack_t alternate;
    memset(&alternate, 0, sizeof alternate);
    alternate.ss_sp = f3539_alternate[who];
    alternate.ss_size = sizeof f3539_alternate[who];
    if (sigaltstack(&alternate, NULL) != 0) abort();
}

/* The thread `who` takes its turns; how many times the program answered it. */
static int64_t f3539_thread(f3539_called back, int64_t who) {
    char mine = who == 0 ? 'A' : 'B';
    int64_t answered = 0;
    int words = ((int)strlen(f3539_words) + 1) / 3;
    for (int at = 0; at < words; at += 1) {
        if (f3539_words[3 * at] != mine) continue;
        char does = f3539_words[3 * at + 1];
        if (does == 't' || does == 'u') {
            while (atomic_load(&f3539_waits) != 1) usleep(50);
        } else {
            while (atomic_load(&f3539_turn) < at) usleep(50);
        }
        f3539_back = back;
        if (does == 'c') {
            answered += back(1);
        } else if (does == 'a' || does == 'i') {
            f3539_alternates(who);
            f3539_installs(does == 'a' ? SA_ONSTACK : 0, SA_ONSTACK);
        } else if (does == 'o') {
            f3539_installs(SA_ONSTACK, SA_ONSTACK);
        } else if (does == 't' || does == 'u') {
            f3539_to_the_second(at, does == 'u');
        } else if (does == 'h') {
            pthread_t of_cs;
            if (pthread_create(&of_cs, NULL, f3539_a_thread_of_cs, &who) != 0) abort();
            pthread_join(of_cs, NULL);
        } else if (does == 'e') {
            pthread_once(&f3539_once, f3539_key_made);
            f3539_ends_who = who;
            f3539_ends_at = at;
            if (pthread_setspecific(f3539_key, &f3539_key) != 0) abort();
            return answered;
        } else {
            f3539_goes_on(who, does);
        }
        atomic_store(&f3539_turn, at + 1);
    }
    return answered;
}
#endif
