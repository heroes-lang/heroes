#include <stdint.h>
static inline int32_t lib_both(int32_t a, uint32_t b, double c, const char *d) { return a + (int32_t)b + (int32_t)c + d[0]; }
static inline int32_t lib_kept(const char *name, int32_t n) { return name[0] + n; }
