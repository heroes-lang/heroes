/* Defect 3177, 2026-12-08, lane b-fix: defines the switch of
 * `fixedbugs-3177-own-limit.h` and includes it by another spelling of its
 * path, `./`. */
#define WANT_OWN_LIMIT 1
#include "./fixedbugs-3177-own-limit.h"
