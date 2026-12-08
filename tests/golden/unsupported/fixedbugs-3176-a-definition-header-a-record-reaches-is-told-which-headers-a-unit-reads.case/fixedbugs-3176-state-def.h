/* The one definition: named by the writer's group alone. */
#include <stdint.h>
typedef struct { int64_t n; } Tally;
int64_t bumps = 0;
static inline void bump(void) { bumps += 1; }
