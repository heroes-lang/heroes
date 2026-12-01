/* Defect 2913, panel 263's R26 (lane thunkfree): the three types `fixedbugs-2913-calls-at-records.h` passes by value,
 * in a header of their own, since every unit that names one of them includes it. */
#ifndef FIXEDBUGS_2913_CALLS_AT_RECORDS_TYPES_H
#define FIXEDBUGS_2913_CALLS_AT_RECORDS_TYPES_H
#include <stdint.h>
typedef struct D2 { double a, b; } D2;
typedef struct A16 { _Alignas(16) int64_t a; int64_t b; } A16;
typedef union U8 { int64_t n; double d; } U8;
#endif
