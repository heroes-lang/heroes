#ifndef FIXEDBUGS_3249_LOCAL_B_H
#define FIXEDBUGS_3249_LOCAL_B_H
#include <stdint.h>
static inline int64_t local_b_bump(void) { static int64_t n; n = n + 10; return n; }
#endif
