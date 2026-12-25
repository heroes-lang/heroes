/* Defect NNN12's case: pointers the header gives a name of its own, so the
   parameter's text holds no `*`. */
#include <stdint.h>
typedef float *samples;
typedef int64_t *stamps;
typedef void *anything;
typedef struct store { int64_t n; } store;
typedef store **store_out;
static inline void mix(samples s) { s[0] = 0.5f; }
static inline void mark(stamps at) { at[0] = 0x4142434445464748; }
static inline void drop(anything p) { *(int64_t *)p = 7; }
static inline int open_store(store_out out) { static store one = { 41 }; *out = &one; return 0; }
static inline int64_t held(const store *s) { return s->n; }
