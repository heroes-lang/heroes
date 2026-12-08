#ifndef FIXEDBUGS_3178_DOOR_H
#define FIXEDBUGS_3178_DOOR_H
#include <stdint.h>
/* an object of the program's own name, and one the C library defines */
int64_t door_count = 0;
char **environ = 0;
static inline int64_t door_one(void) { return environ == 0; }
#endif
