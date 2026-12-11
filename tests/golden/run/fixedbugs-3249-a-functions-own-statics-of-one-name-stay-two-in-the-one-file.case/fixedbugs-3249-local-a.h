#ifndef FIXEDBUGS_3249_LOCAL_A_H
#define FIXEDBUGS_3249_LOCAL_A_H
#include <stdint.h>
static inline int64_t local_a_bump(void) { static int64_t n; n = n + 1; return n; }
#endif
