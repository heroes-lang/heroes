/* A callback C suspends inside a call it made and resumes on another thread, where that call throws and C, one frame
 * above the callback, catches: defect 2913's coroutine, entered through `th_catch`. */
#include "fixedbugs-2913-a-callback-resumed-on-another-thread.h"
#include "fixedbugs-3520-thrown.h"
static th_call_t xt_fn;
TH_C int64_t xt_caught(int64_t n) { return th_catch(xt_fn, n); }
TH_C int64_t xt_run(th_call_t f) {
    xt_fn = f;
    return xr_run(xt_caught);
}
TH_C int64_t xt_waits_and_raises(int64_t n) {
    xr_yield();
    return th_raise(n);
}
