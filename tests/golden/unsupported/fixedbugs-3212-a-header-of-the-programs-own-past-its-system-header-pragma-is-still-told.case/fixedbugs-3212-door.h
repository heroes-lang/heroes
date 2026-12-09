/* Defect 3212, lane c-windows, 2026-12-09: a header of the program's own
   that calls itself a system header and defines the runtime's own name.
   clang enters it without the system flag, which its markers carry only
   past the pragma, so its definition stays the program's. */
#pragma GCC system_header
#ifndef FIXEDBUGS_3212_DOOR_H
#define FIXEDBUGS_3212_DOOR_H
#include <stdint.h>
void hero_print_end(void) { }
static inline int64_t door_one(void) { return 1; }
#endif
