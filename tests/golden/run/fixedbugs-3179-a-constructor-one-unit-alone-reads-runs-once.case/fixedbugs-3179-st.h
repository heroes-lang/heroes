#ifndef FIXEDBUGS_3179_ST_H
#define FIXEDBUGS_3179_ST_H
#include <stdint.h>
static int64_t loads;
__attribute__((constructor)) static void st_init(void) { loads = loads + 1; }
static inline int64_t st_loads(void) { return loads; }
#endif
