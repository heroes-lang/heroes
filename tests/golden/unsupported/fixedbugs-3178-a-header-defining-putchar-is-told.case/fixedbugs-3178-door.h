#ifndef FIXEDBUGS_3178_DOOR_H
#define FIXEDBUGS_3178_DOOR_H
#include <stdio.h>
#include <stdint.h>
/* an external definition beside a door, of a name the C library defines */
int putchar(int c) { (void)c; return c; }
static inline int64_t door_one(void) { return 1; }
#endif
