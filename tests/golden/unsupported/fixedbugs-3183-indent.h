/* Defect 3183's second door, written wrong: the second line is indented as
   if the branch held it, and the branch holds the first alone. */
#include <stdint.h>

static inline int64_t door_indent(int64_t n) {
    int64_t r = 0;
    if (n > 1)
        r = 1;
        r = r + 10;
    return r;
}
