#ifndef FIXEDBUGS_3175_B_H
#define FIXEDBUGS_3175_B_H
#include <stdint.h>
static int64_t n;   /* b's own counter, another object of the same name */
static inline int64_t b_bump(void) { n = n + 10; return n; }
#endif
