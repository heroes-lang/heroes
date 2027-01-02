/* C that calls the program back from under a frame of 1,200 bytes, so that callbacks nested thousands deep share one
 * runtime stack, and the processor's time the process has used, in milliseconds. */
#include "fixedbugs-3520-thrown.h"
#include <time.h>
TH_C void th_uses(volatile char *at) { at[0] = 1; }
TH_C int64_t th_through_wide(th_call_t call, int64_t n) {
    volatile char held[1200];
    th_uses(held);
    int64_t got = call(n) + held[0];
    th_uses(held);
    return got;
}
/* On Windows `clock` counts the time gone by since the process began, whatever else ran meanwhile, and not the time of
 * the processor: the system is asked, which answers in tenths of a microsecond. */
#if defined(_WIN32)
TH_C int64_t th_spent(void) {
    FILETIME made, ended, kernel, user;
    if (!GetProcessTimes(GetCurrentProcess(), &made, &ended, &kernel, &user)) abort();
    ULARGE_INTEGER in_kernel = {{kernel.dwLowDateTime, kernel.dwHighDateTime}};
    ULARGE_INTEGER in_user = {{user.dwLowDateTime, user.dwHighDateTime}};
    return (int64_t)((in_kernel.QuadPart + in_user.QuadPart) / 10000);
}
#else
TH_C int64_t th_spent(void) { return (int64_t)((double)clock() * 1000.0 / CLOCKS_PER_SEC); }
#endif
