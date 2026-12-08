/* Defect 3194: a C door that writes through a null pointer at a small
 * offset, a field of a struct C was handed as null. The null arm said *a
 * null pointer was read through* whatever the access was. */
#include <stdint.h>

typedef struct fixedbugs_3194_box {
    int64_t count;
    int64_t limit;
} fixedbugs_3194_box;

static __attribute__((noinline)) fixedbugs_3194_box *fixedbugs_3194_none(void) {
    return (fixedbugs_3194_box *)0;
}

static __attribute__((noinline)) void fixedbugs_3194_limit_set(int64_t v) {
    ((volatile fixedbugs_3194_box *)fixedbugs_3194_none())->limit = v;
}
