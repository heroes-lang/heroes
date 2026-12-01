/* Defect 2913, panel 263's R26 (lane thunkfree, step 259c): the types `fixedbugs-2913-calls-uncounted.h` passes by
 * value, in a header of their own, since every unit that names one of them includes it. */
#ifndef FIXEDBUGS_2913_CALLS_UNCOUNTED_TYPES_H
#define FIXEDBUGS_2913_CALLS_UNCOUNTED_TYPES_H
#include <stdint.h>
typedef struct UD2 { double a, b; } UD2;
typedef struct UF2 { float a, b; } UF2;
#endif
