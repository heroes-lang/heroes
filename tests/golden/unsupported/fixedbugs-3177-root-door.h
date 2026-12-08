/* fixedbugs, defect 3177: a door with a helper of the name
 * `fixedbugs-3177-root.h` declares. Its `root3177` is this header's own, and
 * a unit that reads it before that header gives the declaration there this
 * one's internal linkage (C11 6.2.2). */
#ifndef FIXEDBUGS_3177_ROOT_DOOR_H
#define FIXEDBUGS_3177_ROOT_DOOR_H
static inline double root3177(double x) { (void)x; return 666.0; }
static inline double door_half(double x) { return x / 2.0; }
#endif
