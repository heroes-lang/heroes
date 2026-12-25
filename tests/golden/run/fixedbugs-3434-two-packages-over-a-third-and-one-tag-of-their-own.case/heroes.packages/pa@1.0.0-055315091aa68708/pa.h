/* The package `pa`'s header: `node` is a tag alone. The library's
 * guard keeps the struct once where one unit reads two headers. */
#ifndef PA_H
#define PA_H
#ifndef LIB_NODE
#define LIB_NODE
struct node { int n; };
#endif
static inline struct node *pa_node(void) { static struct node one = { 7 }; return &one; }
static inline int pa_read(struct node *n) { return n->n; }
#endif
