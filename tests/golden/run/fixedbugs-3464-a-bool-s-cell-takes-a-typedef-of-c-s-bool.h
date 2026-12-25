#ifndef FIXEDBUGS_3464_A
#define FIXEDBUGS_3464_A

#include <stdbool.h>
#include <string.h>

typedef bool ready_t;

static inline void as_byte(unsigned char *out) { *out = 2; }
static inline void as_int(int *out) { *out = 1; }
static inline void as_any(void *out) { memset(out, 1, 1); }
static inline void as_bool(bool *out) { *out = true; }
static inline void as_ready(ready_t *out) { *out = !*out; }

#endif
