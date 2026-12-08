/* fixedbugs, defect 3177: a door that includes no <math.h>, with a helper of
 * a name the C library defines. Its `sqrt` is this header's own, and a unit
 * that reads it before a header declaring `sqrt` again gives that declaration
 * this one's internal linkage (C11 6.2.2). */
#ifndef FIXEDBUGS_3177_DOOR_H
#define FIXEDBUGS_3177_DOOR_H
static inline double sqrt(double x) { (void)x; return 666.0; }
static inline double door_half(double x) { return x / 2.0; }
#endif
