/* Defect 3202's second door, written wrong: `sizeof` of an array parameter,
   which is a pointer's size, taken for the array's: 8 where 32 was meant.
   The array is of `long long`, which clang names alike on every platform,
   where `int64_t` is `long long` on Darwin and Windows and `long` on Linux,
   so the refusal's words are one platform's no longer (defect 3210). */
#include <stdint.h>

static inline int64_t door_length(long long a[4]) {
    return (int64_t)sizeof(a);
}

static inline int64_t door_sizeof(int64_t n) {
    long long a[4] = {n, n, n, n};
    return door_length(a);
}
