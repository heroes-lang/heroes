/* One C function every binding of this case declares. */
#ifndef KEEP_H
#define KEEP_H
#include <string.h>
static inline int keep(const void *s) { return (int)strlen(s); }
#endif
