/* The shared package's header: `node` is a typedef too. */
#ifndef PC_H
#define PC_H
#include <stdlib.h>
#ifndef LIB_NODE
#define LIB_NODE
struct node { int n; };
#endif
typedef struct node node;
static inline node *pc_new(int n) { node *c = malloc(sizeof *c); c->n = n; return c; }
static inline int pc_read(node *c) { return c->n; }
static inline void pc_drop(node *c) { free(c); }
#endif
