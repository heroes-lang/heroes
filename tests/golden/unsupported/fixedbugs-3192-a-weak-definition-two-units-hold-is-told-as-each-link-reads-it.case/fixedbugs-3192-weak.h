#include <stdint.h>
__attribute__((weak)) int64_t twice(int64_t x) { return x * 2; }
static inline int64_t via_weak(int64_t x) { return twice(x); }
