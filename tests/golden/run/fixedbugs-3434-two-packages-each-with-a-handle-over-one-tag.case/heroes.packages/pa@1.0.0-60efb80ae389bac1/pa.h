/* The package `pa`'s header: `ctx` and `point` are struct tags alone. The
 * library's own guard keeps the two once where one unit reads two headers. */
#ifndef PA_H
#define PA_H
#include <stdlib.h>
#ifndef LIB_CTX
#define LIB_CTX
struct ctx { int n; };
struct point { int x, y; };
#endif
static inline struct ctx *pa_new(int n) { struct ctx *c = malloc(sizeof *c); c->n = n; return c; }
static inline int pa_read(struct ctx *c) { return c->n; }
static inline void pa_drop(struct ctx *c) { free(c); }
static inline struct point pa_point(void) { struct point p = { 1, 2 }; return p; }
#endif
