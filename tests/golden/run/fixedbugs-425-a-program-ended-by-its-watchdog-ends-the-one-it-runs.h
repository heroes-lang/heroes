/* Defect 425's case's clock (defect 3317, 2026-12-14): nanoseconds on a
 * clock that never goes back, -1 where it cannot be read. A header of the
 * program's own, compiled into its unit, so the MemorySanitizer leg builds
 * the case with its C and the runtime alone, where the platform layer's
 * `hero_time.h` would leave its names to a link that leg does not make
 * (`tests/harness/msan_build.hero`). `clock_gettime` on the platforms that
 * have it, a call MemorySanitizer intercepts and so sees the bytes it writes;
 * C11's `timespec_get` on Windows, whose C library has no `clock_gettime`, a
 * wall clock there, where a step of the machine's time moves one beat. */
#ifndef FIXEDBUGS_425_CLOCK_H
#define FIXEDBUGS_425_CLOCK_H

#include <stdint.h>
#include <time.h>

static inline int64_t f425_now_ns(void) {
    struct timespec ts;
#if defined(_WIN32)
    if (timespec_get(&ts, TIME_UTC) != TIME_UTC) return -1;
#else
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return -1;
#endif
    return (int64_t)ts.tv_sec * 1000000000 + (int64_t)ts.tv_nsec;
}

#endif
