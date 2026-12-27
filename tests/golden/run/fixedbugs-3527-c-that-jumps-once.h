/* fixedbugs-3527-c-that-jumps-once.h: C's own jump out of the callback that calls this, the first time alone, to the
 * place its thread's end called it from (`f3512_throw`). */
#include "fixedbugs-3512-c-that-calls-back-as-a-thread-ends.h"
static void f3527_jumps_once(void) {
    static _Atomic int jumped = 0;
    if (atomic_exchange(&jumped, 1) == 0) f3512_throw();
}
