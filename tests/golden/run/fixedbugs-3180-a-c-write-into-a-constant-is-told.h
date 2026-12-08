/* Defect 3180: a door of the program's own writes a `const` object through a
 * cast, panel 268's critic's `k-constcast` in one module. The object lies in
 * memory the program may only read, so the write is refused: SIGBUS on this
 * Mac, exit 138, with both streams empty before the repair. `volatile` keeps
 * the write at `-O2`, where clang may otherwise fold a write to a constant
 * away, and `noinline` keeps the door a frame of its own at every level. */
#include <stdint.h>

static const int64_t fixedbugs_3180_limit = 7;

static __attribute__((noinline)) void fixedbugs_3180_limit_set(int64_t v) {
    *(volatile int64_t *)&fixedbugs_3180_limit = v;
}
