/* Defect 3341: the other module's overload of the same name, of another
   type, so another mangled symbol: two functions, one in each unit. */
#ifndef FIXEDBUGS_3341_HALF_H
#define FIXEDBUGS_3341_HALF_H
#include <stdint.h>
__attribute__((__overloadable__)) int32_t fixedbugs_3341_twin(double x) { return (int32_t)(x * 2.0); }
static inline int32_t fixedbugs_3341_half(void) { return fixedbugs_3341_twin(3.5); }
#endif
