/* The header of the case beside it: one function and nothing else, over which
 * Apple's clang 21 writes the parameter `_Bool *`, where over the longer header
 * of 3509's other case it writes `bool *`. */
#include <stdbool.h>
#include <stdint.h>

static inline int32_t lib_flag(bool *on) { return *on; }
