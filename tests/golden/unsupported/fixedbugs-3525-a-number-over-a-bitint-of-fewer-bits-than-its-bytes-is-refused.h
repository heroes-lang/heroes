/* The header of the case beside it: functions that read a `_BitInt(N)` through
 * a pointer, `N` fewer bits than the bytes it stands in. */
#include <stdint.h>

typedef _BitInt(9) bits_t;

static inline int32_t lib_bits(_BitInt(9) *v) { return (int32_t)*v; }
static inline int32_t lib_own(const bits_t *v) { return (int32_t)*v; }
static inline int32_t lib_count(unsigned _BitInt(9) *v) { return (int32_t)*v; }
static inline int32_t lib_few(_BitInt(5) *v) { return (int32_t)*v; }
static inline int32_t lib_one(unsigned _BitInt(1) *v) { return (int32_t)*v; }
static inline int32_t lib_three(_BitInt(24) *v) { return (int32_t)*v; }
static inline int32_t lib_five(_BitInt(40) *v) { return (int32_t)*v; }
static inline int32_t lib_wide(_BitInt(9) *v) { return (int32_t)*v; }
