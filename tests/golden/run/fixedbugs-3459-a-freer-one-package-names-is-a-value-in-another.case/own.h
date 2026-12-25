/* The program's own `drop`, which takes one from a counter, and a function
 * that calls what it is handed. */
#ifndef OWN_H
#define OWN_H
#include <stdint.h>
static int64_t left = 9;
static inline void *counter(void) { return &left; }
static inline int64_t count(void) { return left; }
static inline void drop(void *p) { *(int64_t *)p -= 1; }
static inline void each(void (*f)(void *), void *p, int32_t times) { while (times-- > 0) f(p); }
#endif
