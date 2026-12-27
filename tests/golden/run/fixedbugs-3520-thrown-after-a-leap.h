/* C that jumps over the callbacks under it by a jump nothing hears of (`f3419_leap`), and then raises over the callback
 * it was called from; and C that leaves the program's callbacks by a forced unwind, as glibc ends a thread and cancels
 * one, whose last frame is reached by a jump. */
#include "fixedbugs-3419-callbacks.h"
#include "fixedbugs-3520-thrown.h"
TH_C int64_t th_leap_then_raise(th_call_t call, int64_t n) {
    (void)f3419_mark_low(call, n);
    return th_raise(n);
}
static _Thread_local jmp_buf th_home;
static _Thread_local void *th_home_at;
/* Calls the program: 2000 where C left it so. */
TH_C int64_t th_until_left(th_call_t call, int64_t n) {
    th_home_at = __builtin_frame_address(0);
    if (setjmp(th_home) == 0) return call(n) + 1;
    return 2000;
}
#if defined(_WIN32)
TH_C int64_t th_leave(int64_t n) {
    longjmp(th_home, 1);
    return n;
}
#else
/* The frame register's number in an unwinder's words, by which the frame to stop at is known: Apple's linker gives
 * functions of one shape one entry, so the function's address does not tell it. */
#if defined(__aarch64__)
#define TH_FRAME 29
#else
#define TH_FRAME 6
#endif
static _Unwind_Reason_Code th_stop(int version, _Unwind_Action does, _Unwind_Exception_Class kind,
                                   struct _Unwind_Exception *raised, struct _Unwind_Context *at, void *none) {
    (void)version;
    (void)kind;
    (void)raised;
    (void)none;
    if ((does & _UA_END_OF_STACK) != 0) abort();
    if (_Unwind_GetGR(at, TH_FRAME) == (uintptr_t)th_home_at) longjmp(th_home, 1);
    return _URC_NO_REASON;
}
TH_C int64_t th_leave(int64_t n) {
    static _Thread_local struct _Unwind_Exception leaving;
    leaving = (struct _Unwind_Exception){.exception_class = TH_KIND + 1};
    (void)_Unwind_ForcedUnwind(&leaving, th_stop, NULL);
    return n;
}
#endif
