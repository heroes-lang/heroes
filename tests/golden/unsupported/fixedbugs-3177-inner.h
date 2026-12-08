/* fixedbugs, defect 3177: the file a door includes, defining a `static` of a
 * name the C library defines. */
#ifndef FIXEDBUGS_3177_INNER_H
#define FIXEDBUGS_3177_INNER_H
static inline double sqrt(double x) { (void)x; return 666.0; }
#endif
