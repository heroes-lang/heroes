#include <stdint.h>
int64_t *bump_slot(void) { static int64_t slot; return &slot; }
static inline void bump(void) { *bump_slot() += 1; }
static inline int64_t bump_count(void) { return *bump_slot(); }
