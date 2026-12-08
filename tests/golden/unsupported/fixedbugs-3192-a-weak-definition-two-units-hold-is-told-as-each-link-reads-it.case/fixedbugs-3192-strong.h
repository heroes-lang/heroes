#include <stdint.h>
int64_t twice(int64_t x) { return x * 3; }
static inline int64_t via_strong(int64_t x) { return twice(x); }
