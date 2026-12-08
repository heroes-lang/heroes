/* Defect 3183's fourth door, written wrong: a comparison whose result
   nothing reads, where the writer meant the assignment `n = 3`. */
#include <stdint.h>

static inline int64_t door_compare(int64_t n) {
    n == 3;
    return n;
}
