#ifndef FIXEDBUGS_3175_TLS_H
#define FIXEDBUGS_3175_TLS_H
#include <stdint.h>
static _Thread_local int64_t depth;
static inline void tls_set(int64_t v) { depth = v; }
static inline int64_t tls_get(void) { return depth; }
#endif
