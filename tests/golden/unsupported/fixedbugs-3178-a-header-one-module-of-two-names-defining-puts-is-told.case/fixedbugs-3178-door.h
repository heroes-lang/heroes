#ifndef FIXEDBUGS_3178_DOOR_H
#define FIXEDBUGS_3178_DOOR_H
#include <stdio.h>
#include <stdint.h>
int puts(const char *s) { (void)s; return 0; }
static inline int64_t door_one(void) { return 1; }
#endif
