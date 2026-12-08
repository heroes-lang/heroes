/* Defect 3114 (lane b-platform, round 268): whether this program is built
 * with AddressSanitizer, whose own start asks the page of `sysconf` and stops
 * on a sandbox's refusal of `sysctl` reads before a program's first line
 * (defect 3108's case, measured that day), so the case asks its question
 * unsandboxed there. */
#include <stdint.h>

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define CPUS_SANITIZED 1
#endif
#endif
#if defined(__SANITIZE_ADDRESS__)
#define CPUS_SANITIZED 1
#endif

/* 1 where this program is built with AddressSanitizer. */
static inline int64_t cpus_sanitized(void) {
#if defined(CPUS_SANITIZED)
    return 1;
#else
    return 0;
#endif
}
