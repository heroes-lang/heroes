#ifndef ONEFILE3249EXTERN_OWN_H
#define ONEFILE3249EXTERN_OWN_H
#include <stdint.h>
static int rand(void) { return -4; }   /* this header's own, of the C library's name */
static inline int64_t own_rand(void) { return rand(); }
#endif
