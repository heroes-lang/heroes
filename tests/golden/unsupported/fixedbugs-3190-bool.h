/* Defect 3190, the shape beside, lane blk-msg2, 2026-12-08: a header of C
   whose configuration header is found nowhere, and which uses `bool` and
   `true` as that header would give them. C++ has both built in, so clang
   reading this as C++ reads it whole where reading it as C stops at
   `bool`; the header is C, and what is missing is its configuration. */
#include <stdint.h>
#include <fixedbugs_3190_config_found_nowhere.h>
bool fixedbugs_3190_ready(void);
static inline bool fixedbugs_3190_on(void) { return true; }
int32_t fixedbugs_3190_count(void);
