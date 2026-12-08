/* Defect 3202's second door, written wrong: `sizeof` of an array parameter,
   which is a pointer's size, taken for the array's: 8 where 32 was meant. */
#include <stdint.h>

static inline int64_t door_length(int64_t a[4]) {
    return (int64_t)sizeof(a);
}

static inline int64_t door_sizeof(int64_t n) {
    int64_t a[4] = {n, n, n, n};
    return door_length(a);
}
