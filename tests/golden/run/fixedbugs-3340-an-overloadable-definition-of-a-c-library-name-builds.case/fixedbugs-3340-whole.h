/* Defect 3340: an external overload, one module's alone, of a C library
   name: a mangled symbol of its own, never the library's `labs`. */
#ifndef FIXEDBUGS_3340_WHOLE_H
#define FIXEDBUGS_3340_WHOLE_H
#include <stdint.h>
#include <stdlib.h>
__attribute__((__overloadable__)) long labs(long a, long b) { return a + b; }
static inline int32_t fixedbugs_3340_whole(void) { return (int32_t)labs(30L, 4L) + (int32_t)labs(-2L); }
#endif
