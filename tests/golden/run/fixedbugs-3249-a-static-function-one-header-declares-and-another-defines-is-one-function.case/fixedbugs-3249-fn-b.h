#ifndef FIXEDBUGS_3249_FN_B_H
#define FIXEDBUGS_3249_FN_B_H
#include <stdint.h>
static int64_t fn3249_helper(void) { return 2; }
static inline int64_t fn_b_two(void) { return fn3249_helper(); }
#endif
