#ifndef FIXEDBUGS_3175_ST_H
#define FIXEDBUGS_3175_ST_H
#include <stdint.h>
typedef struct { int64_t v; } Box;
extern int64_t counter;
static inline void st_set(int64_t v) { counter = v; }
static inline int64_t st_get(void) { return counter; }
#endif
