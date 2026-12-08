/* Defect 3177, 2026-12-08: the first header including the shared file. */
#include "fixedbugs-3177-common.h"
static inline int64_t first_one(void) { return 1; }
