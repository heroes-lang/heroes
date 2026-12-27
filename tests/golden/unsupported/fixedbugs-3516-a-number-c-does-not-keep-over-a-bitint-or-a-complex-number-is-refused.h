/* The header of the case beside it: functions taking by value the types C
 * converts another number to with no word from clang, a `_BitInt(N)` and a
 * complex number, and a vector of `bool`, each of whose elements is given the
 * number. */
#include <stdbool.h>
#include <stdint.h>

typedef _BitInt(9) bits_t;
typedef float _Complex pair_t;
typedef bool mask_t __attribute__((ext_vector_type(8)));

static inline int32_t lib_bits(bits_t v) { return (int32_t)v; }
static inline int32_t lib_bits_half(const bits_t v) { return (int32_t)v; }
static inline int32_t lib_wide(unsigned _BitInt(40) v) { return (int32_t)v; }
static inline int32_t lib_few(_BitInt(5) v) { return (int32_t)v; }
static inline double lib_pair(pair_t v) { return (double)__real__ v; }
static inline double lib_pair_count(pair_t v) { return (double)__real__ v; }
static inline double lib_pair_small(float _Complex v) { return (double)__real__ v; }
static inline double lib_twice(double _Complex v) { return __real__ v; }
static inline double lib_twice_count(double _Complex v) { return __real__ v; }
static inline int32_t lib_whole(int _Complex v) { return __real__ v; }
static inline int32_t lib_whole_count(int _Complex v) { return __real__ v; }
static inline int32_t lib_whole_sign(int _Complex v) { return __real__ v; }
static inline int32_t lib_mask(mask_t v) { return v[0]; }
