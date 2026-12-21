/* Defect 3341, lane dt-musl, 2026-12-21: an overload of a name, marked
   `overloadable`, which is no side of the check of two ways. */
#ifndef FIXEDBUGS_3341_OVER_H
#define FIXEDBUGS_3341_OVER_H
#include <stdint.h>
__attribute__((__overloadable__)) int32_t fixedbugs_3341_pair(int32_t x) { return x; }
static inline int32_t fixedbugs_3341_over(void) { return fixedbugs_3341_pair(1); }
#endif
