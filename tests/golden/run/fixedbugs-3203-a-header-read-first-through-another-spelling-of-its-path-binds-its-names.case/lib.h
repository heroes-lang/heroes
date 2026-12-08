/* Declares `extra` only where `WANT_EXTRA` is defined before it (defect 3203). */
#ifndef FIXEDBUGS_3203_LIB_H
#define FIXEDBUGS_3203_LIB_H
#ifdef WANT_EXTRA
static inline long long extra(void) { return 7; }
#endif
static inline long long plain(void) { return 1; }
#endif
