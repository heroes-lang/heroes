/* The program's own header over the library's two structs, tags alone. The
 * library's own guard keeps the two once where one unit reads two headers. */
#ifndef OWN_H
#define OWN_H
#include <stdlib.h>
#ifndef LIB_CTX
#define LIB_CTX
struct ctx { int n; };
struct point { int x, y; };
#endif
static inline struct ctx *own_new(int n) { struct ctx *c = malloc(sizeof *c); c->n = n; return c; }
static inline int own_read(struct ctx *c) { return c->n; }
static inline void own_drop(struct ctx *c) { free(c); }
static inline struct point own_point(void) { struct point p = { 5, 6 }; return p; }
#endif
