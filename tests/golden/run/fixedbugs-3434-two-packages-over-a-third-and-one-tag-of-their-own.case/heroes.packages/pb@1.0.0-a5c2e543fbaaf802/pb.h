/* The package `pb`'s header: `node` is a tag alone. The library's
 * guard keeps the struct once where one unit reads two headers. */
#ifndef PB_H
#define PB_H
#ifndef LIB_NODE
#define LIB_NODE
struct node { int n; };
#endif
#endif
