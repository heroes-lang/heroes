#ifndef FIXEDBUGS_3178_DOOR_H
#define FIXEDBUGS_3178_DOOR_H
#include <stdint.h>
/* an external definition of a name the runtime defines */
void hero_print_end(void) { }
static inline int64_t door_one(void) { return 1; }
#endif
