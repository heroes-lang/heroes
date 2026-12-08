/* The declaration: named by every other module's group. */
#include <stdint.h>
extern int64_t bumps;
static inline int64_t bump_count(void) { return bumps; }
