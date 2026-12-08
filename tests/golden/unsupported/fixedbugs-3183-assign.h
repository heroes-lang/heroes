/* Defect 3183's first door, written wrong: `=` where the condition meant
   `==`, so the branch is taken whenever `n` is not zero and `r` is `n`. */
#include <stdint.h>

static inline int64_t door_assign(int64_t n) {
    int64_t r = 0;
    if (r = n) {
        return r;
    }
    return 0;
}
