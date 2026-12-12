/* Defect 3264's case: a C function of the program's own header that calls
 * the Heroes function it is handed, so the bound calls that function makes
 * go through the door's other branch, onto the stack C entered it on. */
#include <stdint.h>

static inline int64_t fixedbugs_3264_through(int64_t (*f)(int64_t), int64_t x) {
    return f(x) + 1;
}
