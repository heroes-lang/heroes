#ifndef FIXEDBUGS_NNN10_R
#define FIXEDBUGS_NNN10_R

#include <stdbool.h>
#include <stdint.h>

typedef float reading;
struct part { int held; };

static struct part nnn10_part = {9};

static inline void give_float(float *out) { *out = 0.5f; }
static inline void give_reading(reading *out) { *out = 0.5f; }
static inline void give_double(double *out) { *out = 0.25; }
static inline void give_int(int *out) { *out = 2; }
static inline void give_wide(int64_t *out) { *out = 3; }
static inline void give_flag(bool *out) { *out = true; }
static inline const char *no_name(void) { return ""; }
static inline void give_name(const char **out) { *out = "nine"; }
static inline void give_part(struct part **out) { *out = &nnn10_part; }
static inline int held(struct part *p) { return p->held; }
static inline void give_any(void **out) { *out = 0; }

#endif
