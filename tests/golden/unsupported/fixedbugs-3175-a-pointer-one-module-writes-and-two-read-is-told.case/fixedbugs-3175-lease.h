#ifndef FIXEDBUGS_3175_LEASE_H
#define FIXEDBUGS_3175_LEASE_H
#include <stdint.h>
#include <string.h>
static const char *label;
static inline void lease_name(void) { label = "lease"; }
static inline int64_t lease_length(void) { return label == 0 ? -1 : (int64_t)strlen(label); }
#endif
