/* Defect 2913, panel 263's R13 item 11 (R23 item 12): callbacks left suspended in coroutines C never resumes.
 * `held_run(cb, n)` starts n coroutines one after another, each by `makecontext` on a stack of 4 MiB C took from
 * `malloc`; each calls the program's `cb`, which calls `held_yield`, and C `swapcontext`s back to the main context
 * from inside that call; no coroutine is ever resumed, its stack and its context kept. A correct C program. The
 * critic's fourth reading's `held.h` (`docs/panel/263-reports/evidence-fourth.tar.xz`, `p/held/held.h`, lane bpp's),
 * its stacks 4 MiB here where they were 64 KiB, and its count fixed by the program where `HELD_N` replaced it. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#include <stdlib.h>
#include <ucontext.h>
typedef int64_t (*held_cb_t)(int64_t);
#define HELD_STACK ((size_t)4 << 20)
static held_cb_t held_fn;
static ucontext_t held_main;
static ucontext_t *held_cur;
static int64_t held_k;
static void held_entry(void) { held_fn(held_k); }
static inline void held_yield(void) { swapcontext(held_cur, &held_main); }
static inline int64_t held_run(held_cb_t cb, int64_t n) {
    held_fn = cb;
    for (int64_t i = 0; i < n; i += 1) {
        ucontext_t *c = calloc(1, sizeof(ucontext_t));
        if (c == NULL) return -1;
        getcontext(c);
        c->uc_stack.ss_sp = malloc(HELD_STACK);
        if (c->uc_stack.ss_sp == NULL) return -2;
        c->uc_stack.ss_size = HELD_STACK;
        c->uc_link = NULL;
        makecontext(c, held_entry, 0);
        held_cur = c;
        held_k = i;
        swapcontext(&held_main, c);
    }
    return n;
}
/* The same while the program lends C `md`, which holds what the case leaves of the room (defect 3474). */
static inline int64_t held_run_beside(unsigned char *md, held_cb_t cb, int64_t n) {
    md[0] = 1;
    return held_run(cb, n);
}
