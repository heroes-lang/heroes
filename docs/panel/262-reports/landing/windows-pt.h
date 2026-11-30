/* pt.h for Windows, lane land262 (2026-11-27): panel 262's ffi-pragmatist's `pt` row `timer` as Windows makes it.
 * The registered pt.h's `timer` is `timer_create` with SIGEV_THREAD, which the box's C library (MSVC's UCRT) does
 * not have; Windows' own counterpart is the thread pool's timer, `CreateThreadpoolTimer`, whose callback a worker
 * thread the system's pool made runs, the program's C never starting one. P262_PT picks the row:
 *   inline    C calls the function on this thread (the control)
 *   timer     CreateThreadpoolTimer, due in 10 ms; the pool's worker calls the function
 * A row this header has not answers -100 without calling anything. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
typedef int64_t (*pt_cb_t)(int64_t);
static pt_cb_t pt_fn;
static volatile int64_t pt_out = -1;
static volatile LONG pt_done;
static void CALLBACK pt_timer_fired(PTP_CALLBACK_INSTANCE instance, PVOID context, PTP_TIMER timer) {
    (void)instance;
    (void)timer;
    pt_out = pt_fn((int64_t)(intptr_t)context);
    InterlockedExchange(&pt_done, 1);
}
static inline int64_t pt_run(pt_cb_t f) {
    pt_fn = f;
    const char *row = getenv("P262_PT");
    if (row == NULL || strcmp(row, "inline") == 0) return pt_fn(0);
    if (strcmp(row, "timer") == 0) {
        PTP_TIMER t = CreateThreadpoolTimer(pt_timer_fired, (PVOID)(intptr_t)1, NULL);
        if (t == NULL) return -2;
        ULARGE_INTEGER due;
        due.QuadPart = (ULONGLONG)(-(LONGLONG)(10 * 1000 * 10)); /* 10 ms, relative, in 100 ns units */
        FILETIME ft;
        ft.dwLowDateTime = due.LowPart;
        ft.dwHighDateTime = due.HighPart;
        SetThreadpoolTimer(t, &ft, 0, 0);
        for (int i = 0; i < 5000 && !pt_done; i++) Sleep(1);
        return pt_done ? pt_out : -1;
    }
    return -100;
}
