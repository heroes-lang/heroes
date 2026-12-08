#ifndef FIXEDBUGS_3179_ST_H
#define FIXEDBUGS_3179_ST_H
#include <stdio.h>
#include <stdint.h>
__attribute__((destructor)) static void st_fini(void) { fputs("st_fini ran\n", stderr); }
static inline int64_t st_one(void) { return 1; }
#endif
