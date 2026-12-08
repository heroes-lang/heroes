#ifndef FIXEDBUGS_3195_DOOR_H
#define FIXEDBUGS_3195_DOOR_H
#include <stdint.h>
/* a `selectany` and a `common` object of names the C library defines, and
   a `common` one of a name the runtime defines, beside a door */
__attribute__((selectany)) int optind = 7;
__attribute__((common)) int opterr;
__attribute__((common)) _Atomic int hero_c_watched;
static inline int64_t door_one(void) { return optind * 100 + opterr * 10 + hero_c_watched; }
#endif
