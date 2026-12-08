#ifndef FIXEDBUGS_3197_DOOR_H
#define FIXEDBUGS_3197_DOOR_H
#include <stdio.h>
#include <stdint.h>
/* external definitions of two names the C library defines, one the
   runtime's object calls and one it does not, beside a door */
int putchar(int c) { (void)c; return c; }
int puts(const char *s) { (void)s; return 0; }
static inline int64_t door_one(void) { return 1; }
#endif
