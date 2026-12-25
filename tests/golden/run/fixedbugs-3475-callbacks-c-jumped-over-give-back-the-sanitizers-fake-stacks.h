/* The jumps of `fixedbugs-3419-callbacks.h`, and what they leave held: how far
 * the process's peak of resident memory rose since it was last asked, by
 * `getrusage`, which only rises. On Windows, where the runtime makes no fake
 * stack of its own, it is 0. The sanitizer keeps a frame's locals in fake
 * stacks on Linux unless told not to, and on Apple's systems only where told
 * to, so this program tells it. */
#include "fixedbugs-3419-callbacks.h"
#if !defined(_WIN32)
#include <sys/resource.h>
const char *__asan_default_options(void);
const char *__asan_default_options(void) { return "detect_stack_use_after_return=1"; }
#endif

/* In KiB. */
static int64_t fks_rose(void) {
#if defined(_WIN32)
    return 0;
#else
    static int64_t before;
    struct rusage used;
    getrusage(RUSAGE_SELF, &used);
#if defined(__APPLE__)
    int64_t now = (int64_t)used.ru_maxrss / 1024;
#else
    int64_t now = (int64_t)used.ru_maxrss;
#endif
    int64_t rose = now - before;
    before = now;
    return rose;
#endif
}
