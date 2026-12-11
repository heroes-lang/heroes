#ifndef ONEFILE3249INIT_COUNT_H
#define ONEFILE3249INIT_COUNT_H
#include <stdint.h>
static int64_t n;   /* a counter from zero */
static inline int64_t count_bump(void) { n = n + 1; return n; }
#endif
