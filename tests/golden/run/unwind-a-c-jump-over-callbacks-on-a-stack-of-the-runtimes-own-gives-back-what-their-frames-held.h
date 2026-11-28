/* Panel 263's R13 item 4 (route (b''), panel 258's R2 across its stacks): the live blocks the runtime counts,
 * read by the program after its rounds, where the exit audit would forgive a callback C jumped over. */
#include "unwind-catch.h"
int64_t hero_runtime_live(void);
static inline int64_t uwr_live(void) { return hero_runtime_live(); }
