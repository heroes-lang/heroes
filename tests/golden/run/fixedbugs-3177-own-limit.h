/* Defect 3177, 2026-12-08, lane b-fix: a header whose `static` object and
 * function stand under a switch another header defines before including it
 * (`fixedbugs-3177-own-switch.h`), read once, there. */
#ifndef FIXEDBUGS_3177_OWN_LIMIT_H
#define FIXEDBUGS_3177_OWN_LIMIT_H
#include <stdint.h>
#ifdef WANT_OWN_LIMIT
static const int64_t OWN_LIMIT = 4;
static inline int64_t own_twice(int64_t x) { return 2 * x; }
#endif
#endif
