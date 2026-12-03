/* Defect 3047 (lane r3047): a group with a constant and a function that calls
 * back the function it is handed. Plain C11, so every platform builds it. */
#include <stdint.h>

#define FIXEDBUGS_3047_START 20

static int64_t fixedbugs_3047_apply(int64_t (*cb)(int64_t), int64_t n) {
    return cb(n) + 1;
}
