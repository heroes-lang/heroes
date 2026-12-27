/* fixedbugs-3527-c-that-runs-several-callbacks-as-a-thread-ends.h: the library of
 * `fixedbugs-3527-c-that-resumes-a-callback-as-its-thread-ends.h`, which as a thread ends starts coroutines there, each
 * waiting inside C, and finishes them in the order they were started; or has the program finish one from inside another
 * function it calls. The same while the thread runs (`here`). */
#include "fixedbugs-3527-c-that-resumes-a-callback-as-its-thread-ends.h"
typedef struct F3527Several {
    f3527_cb waits, second, after;
    int64_t many;
} F3527Several;
static pthread_key_t f3527_several_key;
static pthread_once_t f3527_several_once = PTHREAD_ONCE_INIT;
static _Thread_local F3527 *f3527_one;

static void f3527_several(const F3527Several *s) {
    F3527 *of[8];
    for (int64_t i = 0; i < s->many; i++) f3527_go(of[i] = f3527_new(s->waits, i));
    for (int64_t i = 0; i < s->many; i++) {
        f3527_go(of[i]);
        f3527_sum += of[i]->answer;
        f3527_away(of[i]);
    }
    if (s->second == NULL) return;
    F3527 *one = f3527_one = f3527_new(s->waits, 0);
    f3527_go(one);
    f3527_sum += f3527_through(s->second, 1);
    f3527_sum += f3527_through(s->after, 7);
    f3527_away(one);
}
static void f3527_several_gone(void *p) {
    f3527_several((const F3527Several *)p);
    free(p);
}
static void f3527_several_make(void) {
    if (pthread_key_create(&f3527_several_key, f3527_several_gone) != 0) abort();
}
/* What the program calls to finish the one that waits. Answers `n` and its answer. */
static int64_t f3527_finish(int64_t n) {
    f3527_go(f3527_one);
    return n + f3527_one->answer;
}
/* C between the program and the program, 16 KiB of its own. */
static __attribute__((noinline)) int64_t f3527_wide(f3527_cb cb, int64_t n) {
    volatile char room[16384];
    for (int i = 0; i < 16384; i++) room[i] = (char)n;
    int64_t answer = cb(n);
    for (int i = 0; i < 16384; i++) {
        if (room[i] != (char)n) abort();
    }
    return answer;
}
/* `many` coroutines at a time as the thread ends, or `here`, now. Answers `n`. */
static int64_t f3527_many(f3527_cb waits, int64_t n, int64_t many, int64_t here) {
    F3527Several s = {waits, NULL, NULL, many};
    if (here) {
        f3527_several(&s);
        return n;
    }
    pthread_once(&f3527_several_once, f3527_several_make);
    F3527Several *kept = (F3527Several *)malloc(sizeof *kept);
    if (kept == NULL) abort();
    *kept = s;
    if (pthread_setspecific(f3527_several_key, kept) != 0) abort();
    return n;
}
/* One that waits, finished by `second`, and then `after`. */
static int64_t f3527_between(f3527_cb waits, f3527_cb second, f3527_cb after, int64_t n, int64_t here) {
    F3527Several s = {waits, second, after, 0};
    if (here) {
        f3527_several(&s);
        return n;
    }
    pthread_once(&f3527_several_once, f3527_several_make);
    F3527Several *kept = (F3527Several *)malloc(sizeof *kept);
    if (kept == NULL) abort();
    *kept = s;
    if (pthread_setspecific(f3527_several_key, kept) != 0) abort();
    return n;
}
