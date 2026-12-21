/* Defect 3341, lane dt-musl, 2026-12-21: one module's overload of a name,
   marked `overloadable`, external, its symbol mangled by its type. */
#ifndef FIXEDBUGS_3341_WHOLE_H
#define FIXEDBUGS_3341_WHOLE_H
#include <stdint.h>
__attribute__((__overloadable__)) int32_t fixedbugs_3341_twin(int32_t x) { return x + 1; }
static inline int32_t fixedbugs_3341_whole(void) { return fixedbugs_3341_twin(1); }
#endif
