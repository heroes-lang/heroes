/* fixedbugs, defect 3177: a door whose `static const` object has the name a
 * later group binds as a constant. */
#ifndef FIXEDBUGS_3177_LIMIT_DOOR_H
#define FIXEDBUGS_3177_LIMIT_DOOR_H
#include <stdint.h>
static const int64_t LIMIT3177 = 666;
static inline int64_t door_one(void) { return 1; }
#endif
