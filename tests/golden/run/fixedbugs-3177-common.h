/* Defect 3177, 2026-12-08: a file two groups' headers include, its helper
 * `static`, read once, at the first. */
#ifndef FIXEDBUGS_3177_COMMON_H
#define FIXEDBUGS_3177_COMMON_H
#include <stdint.h>
static inline int64_t common_helper(int64_t x) { return x + 100; }
#endif
