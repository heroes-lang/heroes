/* Defect 3341: a second plain declaration of the name, of another type,
   which C joins to the first's symbol. */
#ifndef FIXEDBUGS_3341_REAL_H
#define FIXEDBUGS_3341_REAL_H
#include <stdint.h>
double fixedbugs_3341_pair(double x);
static inline int32_t fixedbugs_3341_real(void) { return 4; }
#endif
