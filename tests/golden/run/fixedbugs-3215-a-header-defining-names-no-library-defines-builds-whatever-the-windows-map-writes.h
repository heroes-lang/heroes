/* Defect 3215, lane c-windows, 2026-12-09: a header of the program's own
   defining a function and an object no library and no runtime defines. The
   probe link that asks who else supplies them leaves both unresolved, and
   lld-link's map writes each at address 0 as `<absolute>`. */
#ifndef FIXEDBUGS_3215_H
#define FIXEDBUGS_3215_H
#include <stdint.h>
int64_t fixedbugs_3215_base = 40;
int64_t fixedbugs_3215_plus(int64_t x) { return fixedbugs_3215_base + x; }
#endif
