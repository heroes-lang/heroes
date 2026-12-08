#ifndef FIXEDBUGS_3179_ST_H
#define FIXEDBUGS_3179_ST_H
#include <stdio.h>
#include <stdint.h>
typedef struct { int64_t v; } Box;
/* a library initialised once, as a C reader of this header expects */
__attribute__((constructor)) static void st_init(void) { fputs("st_init ran\n", stderr); }
static inline Box st_box(int64_t v) { Box b = { v }; return b; }
#endif
