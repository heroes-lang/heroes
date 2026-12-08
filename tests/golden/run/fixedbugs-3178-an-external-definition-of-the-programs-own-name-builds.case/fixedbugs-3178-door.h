#ifndef FIXEDBUGS_3178_DOOR_H
#define FIXEDBUGS_3178_DOOR_H
#include <stdint.h>
/* an external definition of a name the link finds nowhere else */
int64_t door_twice(int64_t x) { return 2 * x; }
#endif
