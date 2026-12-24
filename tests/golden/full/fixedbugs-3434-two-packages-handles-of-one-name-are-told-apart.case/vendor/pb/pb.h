/* The package `pb`'s header over the library's struct. */
#ifndef PB_H
#define PB_H
#include <stdlib.h>
struct ctx { int n; };
static inline struct ctx *pb_new(int n) { struct ctx *c = malloc(sizeof *c); c->n = n; return c; }
static inline int pb_read(struct ctx *c) { return c->n; }
static inline void pb_drop(struct ctx *c) { free(c); }
#endif
