#ifndef ONEFILE3249EXTERN_DRAWN_H
#define ONEFILE3249EXTERN_DRAWN_H
#include <stdint.h>
static inline int64_t drawn_rand(void) { extern int rand(void); return rand() >= 0; }
#endif
