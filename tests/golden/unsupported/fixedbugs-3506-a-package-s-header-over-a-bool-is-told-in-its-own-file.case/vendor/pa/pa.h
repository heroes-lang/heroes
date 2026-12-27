/* The package `pa`'s header. `level` names a value below zero, which makes it
 * an `int` on every platform. */
#ifndef PA_H
#define PA_H
#include <stdbool.h>
enum level { LEVEL_LOW = -1, LEVEL_HIGH = 1 };
static inline int pa_flag(bool on) { return on; }
static inline int pa_level(enum level level) { return level; }
#endif
