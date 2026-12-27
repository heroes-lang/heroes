/* The calls of `fixedbugs-3419-callbacks.h`, and how far the process's peak of
 * memory rose since it was last asked: resident memory by `getrusage`, and on
 * Windows the bytes committed. A peak only rises, so what a thread gave back
 * late still shows in it.
 *
 * UNDER THE SANITIZER IT READS 0, and the threads are a tenth: AddressSanitizer
 * keeps some 40 KiB for each thread that ended and gives them back when it
 * likes, more or less than is looked for here from one run to the next. What
 * those builds ask is that nothing given back is read again. */
#include "fixedbugs-3419-callbacks.h"
#if defined(_WIN32)
#include <psapi.h>
#else
#include <sys/resource.h>
#include <unistd.h>
#endif
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define LEFT_SANITIZED 1
#endif
#endif

/* How many threads to start where `n` are asked. */
static int64_t left_threads(int64_t n) {
#if defined(LEFT_SANITIZED)
    return n / 10;
#else
    return n;
#endif
}

/* In KiB. */
static int64_t left_rose(void) {
#if defined(LEFT_SANITIZED)
    return 0;
#else
    static int64_t before;
#if defined(_WIN32)
    PROCESS_MEMORY_COUNTERS held;
    held.cb = sizeof held;
    if (!K32GetProcessMemoryInfo(GetCurrentProcess(), &held, sizeof held)) return INT64_MAX;
    int64_t now = (int64_t)(held.PeakPagefileUsage / 1024);
#else
    struct rusage used;
    if (getrusage(RUSAGE_SELF, &used) != 0) return INT64_MAX;
    int64_t now = (int64_t)used.ru_maxrss;
#if defined(__APPLE__)
    now /= 1024;
#endif
#endif
    int64_t rose = now - before;
    before = now;
    return rose;
#endif
}

/* What a callback C left for good may hold, in KiB: its frames and its record,
 * two pages and less than 8 KiB more, by what was read (32 on macOS arm64, 12
 * in Linux arm64); on Windows the pages the system commits of a new stack and
 * the guard under them. */
static int64_t left_holds(void) {
#if defined(_WIN32)
    return 256;
#else
    return 2 * (int64_t)sysconf(_SC_PAGESIZE) / 1024 + 8;
#endif
}
