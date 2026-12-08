/* fixedbugs, defect 3177: a door including the file that defines it. */
#ifndef FIXEDBUGS_3177_OUTER_H
#define FIXEDBUGS_3177_OUTER_H
#include "fixedbugs-3177-inner.h"
static inline double outer_half(double x) { return x / 2.0; }
#endif
