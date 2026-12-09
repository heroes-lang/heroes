/* Defect 3183's third door, written wrong: a value assigned to itself, where
   the writer meant another name. It is held in a `long long`, which clang
   names alike on every platform, where `int64_t` is `long long` on Darwin
   and Windows and `long` on Linux, so the refusal's words are one platform's
   no longer (defect 3210). */
#include <stdint.h>

static inline int64_t door_self(int64_t n) {
    long long m = n;
    m = m;
    return m;
}
