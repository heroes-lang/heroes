/* fixedbugs, defect 3177: a door, and a helper whose name is the C name this
 * compiler gives module `other`'s function `f`. */
#ifndef DOOR_H
#define DOOR_H
#include <stdint.h>
static inline int64_t door_twice(int64_t n) { return n * 2; }
static inline int64_t h_other_f(int64_t a) { (void)a; return 666; }
#endif
