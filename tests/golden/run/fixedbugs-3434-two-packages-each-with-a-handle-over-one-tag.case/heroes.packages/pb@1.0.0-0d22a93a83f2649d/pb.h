/* The package `pb`'s header: `ctx` and `point` are typedefs too. The
 * library's own guard keeps the two once where one unit reads two headers. */
#ifndef PB_H
#define PB_H
#include <stdlib.h>
#ifndef LIB_CTX
#define LIB_CTX
struct ctx { int n; };
struct point { int x, y; };
#endif
typedef struct ctx ctx;
typedef struct point point;
static inline struct ctx *pb_new(int n) { struct ctx *c = malloc(sizeof *c); c->n = n; return c; }
static inline int pb_read(struct ctx *c) { return c->n; }
static inline void pb_drop(struct ctx *c) { free(c); }
static inline struct point pb_point(void) { struct point p = { 3, 4 }; return p; }
#endif
