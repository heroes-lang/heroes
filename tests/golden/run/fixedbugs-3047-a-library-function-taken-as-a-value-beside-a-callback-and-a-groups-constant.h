/* Defect 3047 (lane r3047), the shape beside the descriptor: a function that
 * calls back the function it is handed. Plain C11; zlib's own header is the
 * case's other group. */
#include <stdint.h>

static int64_t fixedbugs_3047_twice(int64_t (*cb)(int64_t), int64_t n) {
    return cb(cb(n));
}
