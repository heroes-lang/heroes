/* The one definition, named by the writer's group alone. */
#ifndef FIXEDBUGS_3176_SLOT_H
#define FIXEDBUGS_3176_SLOT_H
#include "fixedbugs-3176-state.h"
int64_t *bump_slot(void) { static int64_t slot; return &slot; }
#endif
