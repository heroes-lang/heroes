/* The header of defect 3323's case (the review of defect 3321's repair, item
 * M4, 2026-12-17): `heroes_matched` calls the C library's `fnmatch`, a
 * function of a shared object, which on Debian's glibc for x86-64 keeps no
 * frame record and holds its own words in the frame register, so a stack that
 * runs out inside it leaves the walk up the frame records nothing to climb,
 * and only that library's call frame information steps out of it. On Darwin,
 * whose ABI keeps a frame record in every function, and on Linux AArch64,
 * whose link register names the caller, the report named the program's
 * function already. On Windows, where the case is skipped (its guard names no
 * function, `tests/harness/platform_skips.hero`) and every suite still builds
 * it, plain C, since its C library has no `fnmatch`. */
#include <stdint.h>

#if defined(_WIN32)

static inline int64_t heroes_matched(int64_t n) {
    volatile int64_t room[64];
    room[0] = n;
    return room[0] - n;
}

#else

#include <fnmatch.h>

static inline int64_t heroes_matched(int64_t n) {
    return (int64_t)fnmatch("*a*b*c*d*e*", "xxaxxbxxcxxdxxe", 0) + n - n;
}

#endif
