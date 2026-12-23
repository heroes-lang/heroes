/* Defect 3401, 2026-12-23: the C library's fortification turned off by the
   program's own header, with no `#undef` before it. Alpine's clang defines
   `_FORTIFY_SOURCE` as 2 where it optimises, and Apple's as 0 under the
   address sanitizer. */
#define _FORTIFY_SOURCE 0
#include <stdio.h>

static inline int fixedbugs_3401_level(void) { return _FORTIFY_SOURCE; }

static inline int fixedbugs_3401_written(long long n) {
    char buf[32];
    return snprintf(buf, sizeof buf, "%lld", n);
}
