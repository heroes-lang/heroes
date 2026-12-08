#include <stdint.h>
__attribute__((selectany)) int64_t total = 0;
__attribute__((selectany)) int64_t beside = 0;
static inline void bump(void) { total += 10; beside += 1; }
static inline int64_t count(void) { return total + beside; }
