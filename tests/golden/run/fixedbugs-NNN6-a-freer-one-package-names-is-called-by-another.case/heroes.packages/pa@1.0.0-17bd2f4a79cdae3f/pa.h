/* A string of C's own making, the caller's to free. */
#ifndef PA_H
#define PA_H
#include <stdlib.h>
#include <string.h>
static inline char *pa_copy(void) { char *p = malloc(4); memcpy(p, "abc", 4); return p; }
#endif
