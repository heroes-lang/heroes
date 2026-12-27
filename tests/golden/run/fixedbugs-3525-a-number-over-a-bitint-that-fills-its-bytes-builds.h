/* The header of the case beside it: `_BitInt(N)` whose bits are its bytes',
 * which a number of that width and sign is, cell for cell. */
#include <stdint.h>

static inline void few_twice(_BitInt(8) *v) { *v = (_BitInt(8))(*v * 2); }
static inline void few_next(unsigned _BitInt(8) *v) { *v += 1; }
static inline void small_twice(_BitInt(16) *v) { *v = (_BitInt(16))(*v * 2); }
static inline void whole_twice(_BitInt(32) *v) { *v *= 2; }
static inline void whole_next(unsigned _BitInt(32) *v) { *v += 1; }
static inline void wide_twice(_BitInt(64) *v) { *v *= 2; }
static inline void wide_next(unsigned _BitInt(64) *v) { *v += 1; }
