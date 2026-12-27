/* fixedbugs-3527-what-a-thread-is-decided-on-is-closed-at-both-ends.h: how many ranges of memory as large as a thread's
 * own stack and up to 64 KiB more the process may write to, and how many of them stand beside memory it may reach,
 * asked of the system: the stack a thread's callbacks are decided on, with what the runtime keeps for the thread above
 * it, is such a range, and a block of C's that ran over its end must meet closed pages before it (defect 3527). macOS
 * and Linux say it; elsewhere, and under a sanitizer, which maps as it likes, both read what a right answer reads. */
#if !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1 /* glibc and musl declare `pthread_getattr_np` only under it */
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#if defined(__APPLE__)
#include <mach/mach.h>
#include <mach/mach_vm.h>
#endif
#if !defined(_WIN32)
#include <pthread.h>
#endif
#if defined(__has_feature)
#if __has_feature(address_sanitizer) || __has_feature(memory_sanitizer) || __has_feature(thread_sanitizer)
#define F3527_MAPS_AS_IT_LIKES 1
#endif
#endif
typedef struct F3527Range {
    uint64_t lo, hi;
    int writes, reaches;
} F3527Range;
enum { F3527_RANGES = 8192 };
static F3527Range f3527_ranges[F3527_RANGES];
static int f3527_ranges_read(void) {
    int n = 0;
#if defined(__APPLE__)
    mach_vm_address_t at = 0;
    while (n < F3527_RANGES) {
        mach_vm_size_t size = 0;
        natural_t depth = 64;
        struct vm_region_submap_info_64 i;
        mach_msg_type_number_t count = VM_REGION_SUBMAP_INFO_COUNT_64;
        if (mach_vm_region_recurse(mach_task_self(), &at, &size, &depth, (vm_region_recurse_info_t)&i, &count) != 0) break;
        f3527_ranges[n++] = (F3527Range){at, at + size, (i.protection & VM_PROT_WRITE) != 0, i.protection != 0};
        at += size;
    }
#elif defined(__linux__)
    char line[512], may[8];
    unsigned long lo, hi;
    FILE *f = fopen("/proc/self/maps", "r");
    if (f == NULL) abort();
    while (n < F3527_RANGES && fgets(line, sizeof line, f) != NULL) {
        if (sscanf(line, "%lx-%lx %7s", &lo, &hi, may) != 3) continue;
        f3527_ranges[n++] = (F3527Range){lo, hi, may[1] == 'w', may[0] != '-' || may[1] != '-' || may[2] != '-'};
    }
    fclose(f);
#endif
    return n;
}
/* The bytes of the thread's own stack that C may write. */
static uint64_t f3527_own_stack(void) {
#if defined(__APPLE__)
    return pthread_get_stacksize_np(pthread_self());
#elif defined(__linux__)
    pthread_attr_t a;
    void *lo;
    size_t size;
    if (pthread_getattr_np(pthread_self(), &a) != 0 || pthread_attr_getstack(&a, &lo, &size) != 0) abort();
    pthread_attr_destroy(&a);
    return size;
#else
    return 0;
#endif
}
/* `beside` 0: whether any such range stands at all; 1: how many of them another the process may reach touches. */
static int64_t f3527_decided_on(int64_t beside) {
#if defined(F3527_MAPS_AS_IT_LIKES) || (!defined(__APPLE__) && !defined(__linux__))
    return beside ? 0 : 1;
#else
    uint64_t own = f3527_own_stack();
    int n = f3527_ranges_read();
    int64_t stand = 0, open = 0;
    for (int i = 0; i < n; i++) {
        F3527Range r = f3527_ranges[i];
        if (!r.writes || r.hi - r.lo <= own || r.hi - r.lo > own + 65536) continue;
        uint64_t here = (uint64_t)(uintptr_t)&own; /* the thread's own stack, whose neighbours are the system's */
        if (here >= r.lo && here < r.hi) continue;
        stand += 1;
        int below = i > 0 && f3527_ranges[i - 1].hi == r.lo && !f3527_ranges[i - 1].reaches;
        int above = i + 1 < n && f3527_ranges[i + 1].lo == r.hi && !f3527_ranges[i + 1].reaches;
        open += !(below && above);
    }
    return beside ? open : stand > 0;
#endif
}
