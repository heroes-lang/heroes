/* Defect 3202's first door, written wrong: a `char` used as an index. Under
   the build's `-fsigned-char` a byte of 0x80 and above is negative, and the
   read lands before the table. */
#include <stdint.h>

static inline int64_t door_subscript(int64_t n) {
    static const int64_t table[256] = {0};
    char c = (char)n;
    return table[c];
}
