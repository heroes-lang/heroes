/* Defect 2464, 2026-11-10: defect 584's door, with fortification off, whose
 * `sprintf` this Mac's SDK marks deprecated. Alpine's clang defines the macro
 * as 2 itself at `-O2`, and a macro defined again another way is refused
 * (defect 3401), so it is undefined first (2026-12-23). */
#undef _FORTIFY_SOURCE
#define _FORTIFY_SOURCE 0
#include <stdio.h>
#include <stdlib.h>
static inline int print_number(char *buf, long long n) {
    return sprintf(buf, "%lld", n);
}
