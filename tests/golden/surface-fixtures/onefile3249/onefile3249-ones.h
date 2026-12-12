#ifndef ONEFILE3249_ONES_H
#define ONEFILE3249_ONES_H
#include <stdint.h>
static int64_t n;   /* this header's own counter */
static inline int64_t ones_bump(void) { n = n + 1; return n; }
#endif
