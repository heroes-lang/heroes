/* fixedbugs, defect 3177: a record, and a helper whose name is the C name
 * this compiler gives module `other`'s function `f`. */
#ifndef DOOR_H
#define DOOR_H
#include <stdint.h>
typedef struct Pair { int64_t left; int64_t right; } Pair;
static inline int64_t h_other_f(int64_t a) { (void)a; return 666; }
#endif
