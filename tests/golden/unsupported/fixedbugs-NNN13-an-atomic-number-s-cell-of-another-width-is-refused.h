/* An `_Atomic` number, for a cell of another width and one of another kind. */
#ifndef FIXEDBUGS_NNN13_U_H
#define FIXEDBUGS_NNN13_U_H

#include <stdatomic.h>
#include <stdint.h>

static inline void bump(_Atomic int32_t *n) { atomic_fetch_add(n, 1); }

static inline void scale(_Atomic float *by) { atomic_store(by, 1.0f); }

#endif
