#ifndef FIXEDBUGS_3175_ST_H
#define FIXEDBUGS_3175_ST_H
#include <stdint.h>
/* one counter, as a C reader of this header expects: a static object at the
 * top level, and one inside a function */
static int64_t counter;
static inline void st_set(int64_t v) { counter = v; }
static inline int64_t st_get(void) { return counter; }
static inline int64_t st_bump(void) { static int64_t n; n = n + 1; return n; }
#endif
