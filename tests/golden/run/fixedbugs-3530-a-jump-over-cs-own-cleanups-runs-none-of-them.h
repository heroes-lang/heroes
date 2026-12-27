/* C with cleanups of its own (`__attribute__((cleanup))`, in a unit built `-fexceptions`), which jumps over them and the
 * callbacks under them by the C library's own jump. A jump of C's runs no cleanup, so where one lands this header gives
 * back by hand what the functions it left had taken. On Windows the system's own jump unwinds C's functions and runs
 * them itself: there these have none, and the case asks the same answers of the plain functions. */
#include <setjmp.h>
#include <stdint.h>
#include <stdlib.h>
typedef int64_t (*c3530_call_t)(int64_t);
#define C3530_C __attribute__((noinline, unused)) static
#if defined(_WIN32)
#define C3530_LEFT(f)
#else
#define C3530_LEFT(f) __attribute__((cleanup(f)))
#endif
static _Thread_local jmp_buf c3530_home;
static _Thread_local char *volatile c3530_block;
static _Thread_local int64_t c3530_ran;
struct c3530_undone { c3530_call_t undo; int64_t n; };
C3530_C void c3530_free(char **p) { c3530_ran += 1; free(*p); }
C3530_C void c3530_undo(struct c3530_undone *u) { c3530_ran += 1; (void)u->undo(u->n); }
C3530_C void c3530_count(int64_t *n) { c3530_ran += 1; (void)n; }
/* Its block is the cleanup's to free, or the landing's. */
C3530_C int64_t c3530_block_of(c3530_call_t call, c3530_call_t undo, int64_t n) {
    C3530_LEFT(c3530_free) char *p = malloc(100);
    (void)undo;
    c3530_block = p;
    int64_t got = call(n) + 1;
    c3530_block = NULL;
    return got;
}
/* Its cleanup calls the program back. */
C3530_C int64_t c3530_calls_back(c3530_call_t call, c3530_call_t undo, int64_t n) {
    C3530_LEFT(c3530_undo) struct c3530_undone u = {undo, n};
    return call(n) + u.n + 1;
}
/* A cleanup that no longer stands where it calls the program: a table and nothing to run. */
C3530_C int64_t c3530_ended(c3530_call_t call, c3530_call_t undo, int64_t n) {
    volatile int64_t before = 0;
    (void)undo;
    {
        C3530_LEFT(c3530_count) int64_t m = n;
        before = m;
    }
    c3530_ran = 0; /* that one ran as its block ended */
    return call(n) + before + 1;
}
C3530_C int64_t c3530_apart(int64_t which, c3530_call_t call, c3530_call_t undo, int64_t n, int64_t apart) {
    if (apart > 0) {
        volatile int64_t got = c3530_apart(which, call, undo, n, apart - 1);
        return got + 1;
    }
    return which == 0 ? c3530_block_of(call, undo, n) : which == 1 ? c3530_calls_back(call, undo, n) : c3530_ended(call, undo, n);
}
/* Calls the program from the function `which` names, `apart` plain ones further in: 1000 and `n` where C jumped back. */
C3530_C int64_t c3530_until_jumped(int64_t which, c3530_call_t call, c3530_call_t undo, int64_t n, int64_t apart) {
    c3530_block = NULL;
    c3530_ran = 0;
    if (setjmp(c3530_home) != 0) {
        free(c3530_block);
        c3530_block = NULL;
        return 1000 + n;
    }
    return c3530_apart(which, call, undo, n, apart);
}
C3530_C int64_t c3530_jump(int64_t n) {
    if (n >= 0) longjmp(c3530_home, 1);
    return n;
}
/* How many cleanups ran since the last call of the function above. */
C3530_C int64_t c3530_cleanups(void) { return c3530_ran; }
