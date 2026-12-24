/* Defect 3423's C: a struct holding a lock, its initialiser, and one C makes.
   The compiler knows a lock by the name of its type, C11's `mtx_t` here, and
   this header declares that name itself, so the case is one text on every
   platform, the ones without `pthread.h` or `threads.h` among them. */
#include <stdint.h>

typedef struct own_lock { int64_t held; } mtx_t;
typedef struct counter { int64_t n; mtx_t m; } counter;
#define COUNTER_NEW ((counter){ 0, { 0 } })

static inline counter counter_made(int64_t n) { counter c = { n, { 0 } }; return c; }
static inline int64_t counter_up(counter *c) {
    c->m.held = 1;
    int64_t v = ++c->n;
    c->m.held = 0;
    return v;
}
