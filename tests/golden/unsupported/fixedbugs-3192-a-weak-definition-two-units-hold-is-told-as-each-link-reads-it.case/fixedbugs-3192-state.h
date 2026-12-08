#include <stdint.h>
__attribute__((weak)) int64_t *bump_slot(void) { static int64_t slot; return &slot; }
__attribute__((weak)) int64_t total = 0;
static inline void bump(void) { *bump_slot() += 1; total += 10; }
static inline int64_t bump_count(void) { return *bump_slot() + total; }
