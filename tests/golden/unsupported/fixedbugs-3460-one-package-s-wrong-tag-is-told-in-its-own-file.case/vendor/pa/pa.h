/* The package `pa`'s header: `node` is a struct. */
#ifndef PA_H
#define PA_H
struct node { int n; };
static inline struct node *pa_node(void) { static struct node one = { 1 }; return &one; }
static inline int pa_read(struct node *n) { return n->n; }
#endif
