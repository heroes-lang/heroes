#ifndef ONEFILE3249_TENS_H
#define ONEFILE3249_TENS_H
#include <stdint.h>
static int64_t n;   /* another object of the same name */
static inline int64_t tens_bump(void) { n = n + 10; return n; }
#endif
