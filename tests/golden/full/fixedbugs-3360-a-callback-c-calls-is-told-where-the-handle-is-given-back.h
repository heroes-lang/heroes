/* Defect 3360's cell (panel 275's `alias.h` with `cell_visit`): one
 * `int64_t`, an open, a close, a read, and `cell_visit`, which calls the
 * function it is given with the cell it is given and answers what it answers. */
#include <stdint.h>
#include <stdlib.h>

typedef struct cell {
    int64_t v;
} cell;

static inline cell *cell_open(int64_t v) {
    cell *c = malloc(sizeof *c);
    c->v = v;
    return c;
}

static inline void cell_close(cell *c) { free(c); }

static inline int64_t cell_value(cell *c) { return c->v; }

static inline int64_t cell_visit(cell *c, int64_t (*f)(cell *)) { return f(c); }
