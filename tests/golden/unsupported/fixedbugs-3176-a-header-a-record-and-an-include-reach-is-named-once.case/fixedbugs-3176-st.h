#ifndef FIXEDBUGS_3176_ST_H
#define FIXEDBUGS_3176_ST_H
#include <stdint.h>
typedef struct { int64_t v; } Box;
int64_t counter = 0;
static inline void st_set(int64_t v) { counter = v; }
static inline int64_t st_get(void) { return counter; }
#endif
