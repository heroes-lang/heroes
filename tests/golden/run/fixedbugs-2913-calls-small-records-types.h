/* Defect 2913, panel 263's R26 (lane sysv): the types `fixedbugs-2913-calls-small-records.h` passes by value, in a
 * header of their own, since every unit that names one of them includes it. Each is 16 bytes or less, so on System V
 * its class is what its members decide, and `SPK`, packed with a member it misplaces, goes in memory whole where a
 * twin of its size, alignment and named integer goes in two registers. */
#ifndef FIXEDBUGS_2913_CALLS_SMALL_RECORDS_TYPES_H
#define FIXEDBUGS_2913_CALLS_SMALL_RECORDS_TYPES_H
#include <stdint.h>
typedef struct SD2 { double a, b; } SD2;
typedef struct SDI { double a; int64_t b; } SDI;
typedef union SU8 { int64_t n; double d; } SU8;
typedef struct SA16 { _Alignas(16) int64_t a; int64_t b; } SA16;
typedef struct __attribute__((packed, aligned(8))) SPK { int8_t c; int64_t x; } SPK;
#endif
