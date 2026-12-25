/* Counters C keeps `_Atomic`, each a number of its own width: C11's
 * `atomic_int`, a flag, and one through a typedef of a pointer. */
#ifndef FIXEDBUGS_NNN13_H
#define FIXEDBUGS_NNN13_H

#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>

typedef _Atomic uint64_t *total_at;

static inline void bump(atomic_int *n) { atomic_fetch_add(n, 1); }

static inline void add_to(total_at total, uint64_t more) { atomic_fetch_add(total, more); }

static inline void raise_flag(_Atomic bool *up) { atomic_store(up, true); }

#endif
