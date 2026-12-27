/* C that jumps over the callbacks under it by the C library's own jump, which the runtime hears of, back to where C
 * called the first of them; and the peak of the process's memory, `getrusage`'s. */
#include <setjmp.h>
#include <stdint.h>
#if !defined(_WIN32)
#include <sys/resource.h>
#endif
typedef int64_t (*f3530_call_t)(int64_t);
#define F3530_C __attribute__((noinline, unused)) static
static _Thread_local jmp_buf f3530_home;
F3530_C int64_t f3530_through(f3530_call_t call, int64_t n) { return call(n) + 1; }
/* Calls the program: 1000 where C jumped back here. */
F3530_C int64_t f3530_until_jumped(f3530_call_t call, int64_t n) {
    if (setjmp(f3530_home) != 0) return 1000;
    return f3530_through(call, n);
}
F3530_C int64_t f3530_jump(int64_t n) {
    if (n >= 0) longjmp(f3530_home, 1);
    return n;
}
/* How far the peak rose since it was last asked, in KiB; 0 on Windows, and under AddressSanitizer, which keeps what is
 * freed: there the program's own audit at its exit says what is still held. */
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define F3530_KEEPS 1
#endif
#endif
F3530_C int64_t f3530_rose(void) {
#if defined(_WIN32) || defined(F3530_KEEPS)
    return 0;
#else
    static int64_t before;
    struct rusage used;
    getrusage(RUSAGE_SELF, &used);
    int64_t now = (int64_t)used.ru_maxrss;
#if defined(__APPLE__)
    now /= 1024;
#endif
    int64_t rose = now - before;
    before = now;
    return rose;
#endif
}
