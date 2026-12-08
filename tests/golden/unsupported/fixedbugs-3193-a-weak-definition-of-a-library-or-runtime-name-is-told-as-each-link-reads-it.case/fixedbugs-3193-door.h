#ifndef FIXEDBUGS_3193_DOOR_H
#define FIXEDBUGS_3193_DOOR_H
#include <stdio.h>
#include <stdint.h>
/* weak definitions of a name the C library defines, one of them hidden,
   and of one the runtime defines, beside a door */
__attribute__((weak)) int putchar(int c) { fputs("[mine]", stdout); return c; }
__attribute__((weak, visibility("hidden"))) int optind = 7;
__attribute__((weak)) void hero_print_end(void) { fputs("[mine-end]", stdout); }
static inline int64_t door_one(void) { putchar('x'); hero_print_end(); return optind; }
#endif
