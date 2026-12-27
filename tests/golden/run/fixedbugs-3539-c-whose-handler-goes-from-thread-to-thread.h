/* fixedbugs-3539-c-whose-handler-goes-from-thread-to-thread.h: a task of C's on a stack of its own, the signal handler
 * that interrupts it and parks, as a scheduler's does on its timer, and two threads of the program's that go on with it
 * by a plan (defect 3539).
 *
 * THE THREADS' PLAN is words, each the letter of the thread whose turn it is and what it does: `+` it goes on with the
 * task; `d` it does too, and the task parks 32 KiB deeper than it did; `b` it does too, and the task jumps back to the
 * save point its handler made; `c` it calls the program back; `a` it registers an alternate stack, and handlers run
 * there from now on. A thread with no word left returns, whatever the other still has.
 * THE HANDLER'S PLAN is letters, one after another: `p` it parks the task, back to whichever thread went on with it; `c`
 * it calls the program back; `n` a second signal is taken inside it, whose handler goes on with the plan; `m` it makes a
 * save point; `x` it leaves for that thread by a `setcontext` nothing comes back from. And how it ends: `r` it returns;
 * `j`, `l` and `s` it leaves for where the task was before the signal, by `siglongjmp`, `longjmp` and `setcontext`; `J`
 * as `j`, from frames 64 KiB deeper. */
#ifndef F3539_FROM_THREAD_TO_THREAD
#define F3539_FROM_THREAD_TO_THREAD
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#define _GNU_SOURCE 1
#include <setjmp.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>

typedef int64_t (*f3539_called)(int64_t);
static char f3539_words[64], f3539_letters[16];
static _Atomic int f3539_turn;
static volatile int f3539_letter;
static volatile int64_t f3539_steps, f3539_inside;
static f3539_called f3539_back;
static struct sigaction f3539_action;
static char f3539_alternate[2][64 * 1024];

/* The task, the threads' own contexts, and which of them the task runs on. */
static ucontext_t f3539_task, f3539_from[2], f3539_before;
static volatile int f3539_on, f3539_taken;
static volatile char f3539_goes; /* the word the task was gone on with by */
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

static void f3539_handler(int sig) {
    (void)sig;
    for (;;) {
        char what = f3539_letters[f3539_letter];
        if (what != 0) f3539_letter += 1;
        f3539_steps += 1;
        if (what == 'p') f3539_park();
        else if (what == 'c') f3539_inside += f3539_back(1);
        else if (what == 'n') raise(SIGUSR2);
        else if (what == 'm') (void)sigsetjmp(f3539_inside_it, 1);
        else if (what == 'x') setcontext(&f3539_from[f3539_on]);
        else if (what == 'j') siglongjmp(f3539_masked, 1);
        else if (what == 'J') f3539_deeper(16, 1);
        else if (what == 'l') longjmp(f3539_plain, 1);
        else if (what == 's') setcontext(&f3539_before);
        else return;
    }
}
static void f3539_taken_once(void) {
    if (getcontext(&f3539_before) != 0) abort();
    if (f3539_taken) return;
    f3539_taken = 1;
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

static void f3539_installs(int flags) {
    memset(&f3539_action, 0, sizeof f3539_action);
    f3539_action.sa_handler = f3539_handler;
    f3539_action.sa_flags = SA_NODEFER | flags;
    sigemptyset(&f3539_action.sa_mask);
    if (sigaction(SIGUSR1, &f3539_action, NULL) != 0 || sigaction(SIGUSR2, &f3539_action, NULL) != 0) abort();
}

/* A new task, and the two plans it is taken through. */
static int64_t f3539_plan(const char *threads, const char *handler) {
    f3539_installs(0);
    if (strlen(threads) >= sizeof f3539_words || strlen(handler) >= sizeof f3539_letters) abort();
    strcpy(f3539_words, threads);
    strcpy(f3539_letters, handler);
    f3539_turn = 0;
    f3539_letter = 0;
    f3539_taken = 0;
    f3539_steps = 0;
    f3539_inside = 0;
    if (getcontext(&f3539_task) != 0) abort();
    free(f3539_stack);
    f3539_stack = (char *)malloc(256 * 1024);
    if (f3539_stack == NULL) abort();
    f3539_task.uc_stack.ss_sp = f3539_stack;
    f3539_task.uc_stack.ss_size = 256 * 1024;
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

/* The thread `who` takes its turns; how many times the program answered it. */
static int64_t f3539_thread(f3539_called back, int64_t who) {
    char mine = who == 0 ? 'A' : 'B';
    int64_t answered = 0;
    int words = ((int)strlen(f3539_words) + 1) / 3;
    for (int at = 0; at < words; at += 1) {
        if (f3539_words[3 * at] != mine) continue;
        while (atomic_load(&f3539_turn) < at) usleep(50);
        char does = f3539_words[3 * at + 1];
        if (does == 'c') {
            answered += back(1);
        } else if (does == 'a') {
            stack_t alternate;
            memset(&alternate, 0, sizeof alternate);
            alternate.ss_sp = f3539_alternate[who];
            alternate.ss_size = sizeof f3539_alternate[who];
            if (sigaltstack(&alternate, NULL) != 0) abort();
            f3539_installs(SA_ONSTACK);
        } else {
            f3539_goes = does;
            f3539_back = back;
            f3539_on = (int)who;
            swapcontext(&f3539_from[who], &f3539_task);
        }
        atomic_store(&f3539_turn, at + 1);
    }
    return answered;
}
#endif
