/* Callbacks whose C type clang prints with something between the result and
 * the list other than ` (*)(`: a pointer given back, which stands against the
 * bracket, or a pointer that is `const` itself. */
#ifndef FIXEDBUGS_3462_H
#define FIXEDBUGS_3462_H

#include <stddef.h>

struct cell { long long held; };

static struct cell nnn9_cells[2] = {{40}, {50}};

/* An allocator's shape: `size_t` in, `void *` out. */
static inline int through_alloc(void *(*make)(void *user, size_t size), void *user) {
    return *(int *)make(user, sizeof(int));
}

/* A struct of the header's own given back. */
static inline long long held_by(struct cell *(*pick)(struct cell *cells, long long at), long long at) {
    return pick(nnn9_cells, at)->held;
}

static inline struct cell *cell_at(struct cell *cells, long long at) { return cells + at; }

static inline int nnn9_seven(void *cell) { *(int *)cell = 7; return 0; }

static inline long long kept(long long (*const f)(long long), long long n) { return f(n); }

#endif
