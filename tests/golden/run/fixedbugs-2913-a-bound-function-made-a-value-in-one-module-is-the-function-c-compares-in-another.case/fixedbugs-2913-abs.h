/* Defect 2913, 2026-11-28: a C function comparing a function value it is
 * handed with C's own `abs`, and one calling a callback. */
#include <stdlib.h>

static inline int is_abs2913(int (*f)(int)) { return f == abs; }

static inline int call_back2913(int (*cb)(int), int n) { return cb(n); }
