/* Defect 3423's C: a struct that keeps the pointer it is given, and a reader. */
#include <stdint.h>

typedef struct box { const char *p; int64_t n; } box;

static inline int64_t box_first(const box *b) { return b->p[0]; }
