/* fixedbugs-3527-c-that-resumes-a-callback-as-its-thread-ends.h: a C library that runs the program's function on a
 * coroutine of its own, as one that waits for a socket does, and lets go of what it kept for a thread as the thread
 * ends: a coroutine still waiting then is resumed there, from the destructor of a thread key, in the round asked for
 * (defect 3527). POSIX's `ucontext.h`, and a key made as the program runs, after the runtime's own. */
#ifndef F3527_RESUMES_AS_A_THREAD_ENDS
#define F3527_RESUMES_AS_A_THREAD_ENDS
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#define _GNU_SOURCE 1
#include <limits.h>
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <ucontext.h>

typedef int64_t (*f3527_cb)(int64_t);
typedef struct F3527 {
    ucontext_t co, back;
    f3527_cb call;
    int64_t n, answer;
    int64_t round; /* of the destructors, the one it is resumed in */
    char *stack;
    struct F3527 *next;
} F3527;
enum { F3527_STACK = 256 * 1024, F3527_WAITING = -1 };

static pthread_key_t f3527_key;
static pthread_once_t f3527_once = PTHREAD_ONCE_INIT;
static _Atomic int64_t f3527_sum = 0;
static _Atomic(F3527 *) f3527_left = NULL; /* what waits still, once its thread's destructors have run */
static _Thread_local F3527 *f3527_now;

#if defined(PTHREAD_DESTRUCTOR_ITERATIONS)
static int64_t f3527_rounds(void) { return PTHREAD_DESTRUCTOR_ITERATIONS; }
#else
static int64_t f3527_rounds(void) { return _POSIX_THREAD_DESTRUCTOR_ITERATIONS; }
#endif

static void f3527_body(void) {
    F3527 *c = f3527_now;
    c->answer = c->call(c->n);
    swapcontext(&c->co, &c->back);
}
static void f3527_go(F3527 *c) {
    f3527_now = c;
    swapcontext(&c->back, &c->co);
}
static void f3527_away(F3527 *c) {
    munmap(c->stack, F3527_STACK);
    free(c);
}
static F3527 *f3527_new(f3527_cb cb, int64_t n) {
    F3527 *c = (F3527 *)calloc(1, sizeof *c);
    if (c == NULL || getcontext(&c->co) != 0) abort();
    c->call = cb;
    c->n = n;
    c->answer = F3527_WAITING;
    /* the system's own pages, so that a coroutine let go of holds none of them */
    c->stack = (char *)mmap(NULL, F3527_STACK, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (c->stack == (char *)MAP_FAILED) abort();
    c->co.uc_stack.ss_sp = c->stack;
    c->co.uc_stack.ss_size = F3527_STACK;
    c->co.uc_link = NULL;
    makecontext(&c->co, f3527_body, 0);
    return c;
}

/* As the thread ends: resumed in its round, and where it waits again, left. */
static void f3527_gone(void *p) {
    F3527 *c = (F3527 *)p;
    if (--c->round > 0) {
        if (pthread_setspecific(f3527_key, c) != 0) abort();
        return;
    }
    f3527_go(c);
    if (c->answer != F3527_WAITING) {
        f3527_sum += c->answer;
        f3527_away(c);
        return;
    }
    c->next = atomic_load(&f3527_left);
    while (!atomic_compare_exchange_weak(&f3527_left, &c->next, c)) {
    }
}
static void f3527_make(void) {
    if (pthread_key_create(&f3527_key, f3527_gone) != 0) abort();
}

/* `cb(n)` on a coroutine, which waits; the thread's end resumes it, in round `round`. Answers `n`. */
static int64_t f3527_start(f3527_cb cb, int64_t n, int64_t round) {
    pthread_once(&f3527_once, f3527_make);
    F3527 *c = f3527_new(cb, n);
    c->round = round;
    f3527_go(c);
    if (pthread_setspecific(f3527_key, c) != 0) abort();
    return n;
}
/* What the program's function calls to wait. Answers `n`. */
static __attribute__((noinline)) int64_t f3527_wait(int64_t n) {
    F3527 *c = f3527_now;
    swapcontext(&c->co, &c->back);
    return n;
}
/* C between the program and the program. */
static __attribute__((noinline)) int64_t f3527_through(f3527_cb cb, int64_t n) {
    volatile int64_t kept = n;
    int64_t answer = cb(n);
    if (kept != n) abort();
    return answer;
}
static __attribute__((noinline)) int64_t f3527_exit(int64_t n) {
    pthread_exit(NULL);
    return n;
}
/* What the functions resumed answered in all, since last asked. */
static int64_t f3527_answered(void) { return atomic_exchange(&f3527_sum, 0); }
/* How many wait still, their memory given back, for nothing resumes them now; how many there were. */
static int64_t f3527_dropped(void) {
    int64_t n = 0;
    for (F3527 *c = atomic_exchange(&f3527_left, NULL); c != NULL; n++) {
        F3527 *next = c->next;
        f3527_away(c);
        c = next;
    }
    return n;
}
/* One that waits still, resumed on a thread of C's. */
static void *f3527_resumes(void *p) {
    f3527_go((F3527 *)p);
    return NULL;
}
static int64_t f3527_resumed_elsewhere(void) {
    F3527 *c = atomic_exchange(&f3527_left, NULL);
    pthread_t t;
    if (c == NULL || pthread_create(&t, NULL, f3527_resumes, c) != 0) abort();
    pthread_join(t, NULL);
    return c->answer;
}
#endif
