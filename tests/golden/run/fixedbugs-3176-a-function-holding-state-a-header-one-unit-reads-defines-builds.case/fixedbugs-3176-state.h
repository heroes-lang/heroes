#ifndef FIXEDBUGS_3176_STATE_H
#define FIXEDBUGS_3176_STATE_H
#include <stdint.h>
int64_t *bump_slot(void);
static inline void bump(void) { *bump_slot() += 1; }
static inline int64_t bump_count(void) { return *bump_slot(); }
#endif
