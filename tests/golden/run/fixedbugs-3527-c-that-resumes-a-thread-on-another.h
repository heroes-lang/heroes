/* fixedbugs-3527-c-that-resumes-a-thread-on-another.h: C that suspends the frames of a thread of the program's inside
 * the second of its calls, has the program's function run on that thread meanwhile, and resumes the frames on a thread
 * of its own, where the program makes its next call; and gives them back to the first there, in the call after. As a
 * library does whose tasks move between the threads of a pool (defect 3527's second cause). */
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#define _GNU_SOURCE 1
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <ucontext.h>
#include <unistd.h>

typedef int64_t (*f3527_moving_cb)(int64_t);
static ucontext_t f3527_frames, f3527_side, f3527_other;
static f3527_moving_cb f3527_called;
static int64_t f3527_answer;
static char *f3527_side_stack;
/* 1: the frames are saved, and the first thread is about to call the program; 2: it runs there; 3: the frames have
 * moved on another thread and been saved again. */
static _Atomic int f3527_step = 0;
static void f3527_until(int step) {
    while (atomic_load(&f3527_step) < step) usleep(100);
}
static void f3527_on_the_side(void) {
    f3527_step = 1;
    f3527_answer = f3527_called(20);
    swapcontext(&f3527_side, &f3527_frames);
}
static void *f3527_elsewhere(void *p) {
    f3527_until(2);
    swapcontext(&f3527_other, &f3527_frames);
    f3527_step = 3;
    return p;
}
/* Called by the program, from the function the first thread runs meanwhile. */
static int64_t f3527_held(int64_t n) {
    f3527_step = 2;
    f3527_until(3);
    return n;
}
static int64_t f3527_moves(f3527_moving_cb cb, int64_t n) {
    static pthread_t t;
    if (n == 1) {
        f3527_called = cb;
        if (getcontext(&f3527_side) != 0) abort();
        f3527_side_stack = (char *)malloc(256 * 1024);
        if (f3527_side_stack == NULL) abort();
        f3527_side.uc_stack.ss_size = 256 * 1024;
        f3527_side.uc_stack.ss_sp = f3527_side_stack;
        f3527_side.uc_link = NULL;
        makecontext(&f3527_side, f3527_on_the_side, 0);
        if (pthread_create(&t, NULL, f3527_elsewhere, NULL) != 0) abort();
        swapcontext(&f3527_frames, &f3527_side); /* returns on the other thread */
    } else if (n == 2) {
        swapcontext(&f3527_frames, &f3527_other); /* and here on the first again */
    } else if (n == 3) {
        pthread_join(t, NULL);
        free(f3527_side_stack);
    }
    return n;
}
static int64_t f3527_moved_answer(void) { return f3527_answer; }
