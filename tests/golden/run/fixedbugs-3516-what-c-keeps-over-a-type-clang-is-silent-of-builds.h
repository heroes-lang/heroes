/* The header of the case beside it: types clang is silent of, each given a
 * value C converts to it exactly. */
#include <stdbool.h>
#include <stdint.h>

typedef _BitInt(9) bits_t;
typedef float _Complex pair_t;
typedef _Atomic(int) count_t;
typedef unsigned char byte_t;
typedef enum { MODE_BACK = -1, MODE_ON = 1 } mode_type;
typedef float two_t __attribute__((ext_vector_type(2)));
typedef struct { int32_t a; } unnamed_t;

static inline int32_t lib_bits(bits_t v) { return (int32_t)v; }
static inline int32_t lib_bits_on(bits_t v) { return (int32_t)v; }
static inline int64_t lib_wide(unsigned _BitInt(40) v) { return (int64_t)v; }
static inline double lib_pair(pair_t v) { return (double)(__real__ v + __imag__ v); }
static inline double lib_pair_small(pair_t v) { return (double)(__real__ v + __imag__ v); }
static inline double lib_twice(double _Complex v) { return __real__ v + __imag__ v; }
static inline double lib_twice_count(double _Complex v) { return __real__ v + __imag__ v; }
static inline int32_t lib_whole(int _Complex v) { return __real__ v + __imag__ v; }
static inline int32_t lib_count(count_t v) { return v; }
static inline int32_t lib_count_small(count_t v) { return v; }
static inline int32_t lib_count_byte(_Atomic int v) { return v; }
static inline int32_t lib_count_on(_Atomic int v) { return v; }
static inline int32_t lib_byte(_Atomic(byte_t) v) { return v; }
static inline double lib_real(_Atomic(double) v) { return v; }
static inline double lib_real_count(_Atomic(double) v) { return v; }
static inline int32_t lib_on(_Atomic(bool) v) { return v; }
static inline int32_t lib_mode(_Atomic(mode_type) v) { return (int32_t)v; }
static inline int32_t lib_mode_bare(mode_type v) { return (int32_t)v; }
static inline int32_t lib_none(void *_Atomic v) { return v == (void *)0; }
static inline double lib_two(two_t v) { return (double)(v[0] + v[1]); }
