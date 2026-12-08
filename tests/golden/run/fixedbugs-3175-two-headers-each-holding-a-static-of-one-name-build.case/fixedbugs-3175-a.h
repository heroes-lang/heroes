#ifndef FIXEDBUGS_3175_A_H
#define FIXEDBUGS_3175_A_H
#include <stdint.h>
static int64_t n;   /* a's own counter */
static inline int64_t a_bump(void) { n = n + 1; return n; }
#endif
