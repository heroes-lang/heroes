/* The package `pa`'s header over the library's struct. */
#ifndef PA_H
#define PA_H
#include <stdlib.h>
struct ctx { int n; };
static inline struct ctx *pa_new(int n) { struct ctx *c = malloc(sizeof *c); c->n = n; return c; }
static inline int pa_read(struct ctx *c) { return c->n; }
static inline void pa_drop(struct ctx *c) { free(c); }
#endif
