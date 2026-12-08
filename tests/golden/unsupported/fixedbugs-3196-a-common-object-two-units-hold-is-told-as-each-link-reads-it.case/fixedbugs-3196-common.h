#include <stdint.h>
__attribute__((common)) int64_t total;
__attribute__((common)) int64_t beside;
static inline void bump(void) { total += 10; beside += 1; }
static inline int64_t count(void) { return total + beside; }
