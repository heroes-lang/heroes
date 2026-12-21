/* Defect 3341: a plain declaration of the name, one plain symbol, its
   type spelled alike on every platform. */
#ifndef FIXEDBUGS_3341_LONG_H
#define FIXEDBUGS_3341_LONG_H
#include <stdint.h>
long fixedbugs_3341_pair(long x);
static inline int32_t fixedbugs_3341_long(void) { return 3; }
#endif
