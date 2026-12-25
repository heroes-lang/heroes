/* Defect 3344's case: C's own names of a fixed width, each `long` on 64-bit
   Linux and `long long` on macOS and Windows, behind a pointer. */
#include <stdint.h>
static inline void lib_now(int64_t *out) { *out = 7; }
static inline uint64_t lib_sum(const uint64_t *xs, int n) { uint64_t s = 0; for (int i = 0; i < n; i++) s += xs[i]; return s; }
static inline void lib_flag(volatile int64_t *at) { *at = 1; }
static inline void lib_seen(const _Atomic(int64_t) *at) { (void)at; }
static inline void lib_tick(volatile _Atomic(uint64_t) *at) { (void)at; }
