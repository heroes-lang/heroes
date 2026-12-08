/* Defect 3183's third door, written wrong: `n` assigned to itself, where the
   writer meant another name. */
#include <stdint.h>

static inline int64_t door_self(int64_t n) {
    n = n;
    return n;
}
