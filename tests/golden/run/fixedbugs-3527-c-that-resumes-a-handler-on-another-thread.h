/* fixedbugs-3527-c-that-resumes-a-handler-on-another-thread.h: C whose signal handler switches away from the frames it
 * interrupted, as a scheduler does that takes the processor from a task on a timer, and which resumes them, the handler
 * first, on whichever thread asks (defect 3527). */
#ifndef F3527_RESUMES_A_HANDLER
#define F3527_RESUMES_A_HANDLER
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

typedef int64_t (*f3527_after_cb)(int64_t);
static ucontext_t f3527_task, f3527_scheduler;
static char *f3527_task_stack;
static volatile int64_t f3527_steps;

/* How the handler ends once it is resumed: it returns; it leaves by a jump; it switches away once more first. */
enum { F3527_RETURNS, F3527_JUMPS, F3527_GOES_BACK };
static int f3527_how;
static sigjmp_buf f3527_before;

static void f3527_taken_from(int sig) {
    (void)sig;
    f3527_steps += 1;
    swapcontext(&f3527_task, &f3527_scheduler);
    f3527_steps += 10; /* on the thread that resumed it */
    if (f3527_how == F3527_JUMPS) siglongjmp(f3527_before, 1);
    if (f3527_how == F3527_GOES_BACK) swapcontext(&f3527_task, &f3527_scheduler);
}
static void f3527_tasks_own(void) {
    /* A handler that jumps is taken at a trap: macOS sends a thread that is ending no other signal. */
    if (f3527_how == F3527_JUMPS) {
        if (sigsetjmp(f3527_before, 1) == 0) __builtin_trap();
    } else {
        raise(SIGUSR1);
    }
    f3527_steps += 100;
    swapcontext(&f3527_task, &f3527_scheduler);
}
/* The task begun on the thread that asks, which its handler then takes it from. */
static void f3527_begin(void) {
    struct sigaction action;
    memset(&action, 0, sizeof action);
    action.sa_handler = f3527_taken_from;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGUSR1, &action, NULL) != 0) abort();
    if (sigaction(SIGTRAP, &action, NULL) != 0) abort();
    if (sigaction(SIGILL, &action, NULL) != 0) abort();
    f3527_steps = 0;
    if (getcontext(&f3527_task) != 0) abort();
    f3527_task_stack = (char *)malloc(256 * 1024);
    if (f3527_task_stack == NULL) abort();
    f3527_task.uc_stack.ss_sp = f3527_task_stack;
    f3527_task.uc_stack.ss_size = 256 * 1024;
    f3527_task.uc_link = NULL;
    makecontext(&f3527_task, f3527_tasks_own, 0);
    swapcontext(&f3527_scheduler, &f3527_task);
}
/* The rest of it: 111 steps where the handler and the task both ran to their ends. */
static int64_t f3527_end(void) {
    swapcontext(&f3527_scheduler, &f3527_task);
    free(f3527_task_stack);
    return f3527_steps;
}

/* One thread of the program's begins it and waits here; another resumes it, and ends it but where it goes back. */
static _Atomic int f3527_stage = 0;
static void f3527_until(int stage) {
    while (atomic_load(&f3527_stage) < stage) usleep(100);
}
static int64_t f3527_begins_and_waits(f3527_after_cb cb, int64_t n) {
    f3527_begin();
    f3527_stage = 1;
    f3527_until(2);
    if (f3527_how == F3527_GOES_BACK) n += f3527_end();
    return cb(n);
}
static int64_t f3527_resumes(f3527_after_cb cb, int64_t n) {
    f3527_until(1);
    if (f3527_how == F3527_GOES_BACK) {
        swapcontext(&f3527_scheduler, &f3527_task);
        n += f3527_steps;
    } else {
        n += f3527_end();
    }
    f3527_stage = 2;
    return cb(n);
}

/* It is begun as the thread that calls ends, and ended by whoever asks after that. */
static void f3527_as_it_ends(void *p) {
    (void)p;
    f3527_begin();
    f3527_stage = 1;
}
static int64_t f3527_begins_as_the_thread_ends(int64_t n) {
    pthread_key_t key;
    if (pthread_key_create(&key, f3527_as_it_ends) != 0) abort();
    if (pthread_setspecific(key, &f3527_stage) != 0) abort();
    return n;
}
static int64_t f3527_returns(void) { return f3527_how = F3527_RETURNS; }
static int64_t f3527_jumps(void) { return f3527_how = F3527_JUMPS; }
static int64_t f3527_goes_back(void) { return f3527_how = F3527_GOES_BACK; }
#endif
