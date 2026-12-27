/* fixedbugs-3496-what-is-mapped.h: how many ranges of memory the process has mapped, and how many bytes, asked of the
 * system (defect 3496): the addresses a program holds, touched or not. And how much memory of its own it holds, as the
 * system counts it, which `malloc`'s blocks are part of. And a thread C starts and waits for.
 * Under a sanitizer the bytes mapped alone are counted: it keeps what is freed, and it splits the ranges of its own
 * tables with no byte more (on macOS 32 ranges over 400 threads that call nothing, 109 over 400 that C calls back in
 * every round of their destructors, 64 KiB over either). And on macOS a thread that starts one leaves 57 KiB of the
 * sanitizer's, in plain C too (57,680 KiB over 1,000), so there none is started. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#if defined(_WIN32)
#include <windows.h>
#include <psapi.h>
#else
#include <pthread.h>
#include <unistd.h>
#endif
#if defined(__APPLE__)
#include <mach/mach.h>
#include <mach/mach_vm.h>
#endif

typedef struct F3496Mapped {
    int64_t ranges, bytes;
} F3496Mapped;

static __attribute__((noinline)) F3496Mapped f3496_mapped(void) {
    F3496Mapped all = {0, 0};
#if defined(_WIN32)
    MEMORY_BASIC_INFORMATION m;
    for (char *at = NULL; VirtualQuery(at, &m, sizeof m) != 0; at = (char *)m.BaseAddress + m.RegionSize) {
        if (m.State == MEM_FREE) continue;
        all.ranges += 1;
        all.bytes += (int64_t)m.RegionSize;
    }
#elif defined(__APPLE__)
    mach_vm_address_t at = 0;
    for (;;) {
        mach_vm_size_t size = 0;
        natural_t depth = 0;
        struct vm_region_submap_info_64 i;
        mach_msg_type_number_t count = VM_REGION_SUBMAP_INFO_COUNT_64;
        if (mach_vm_region_recurse(mach_task_self(), &at, &size, &depth, (vm_region_recurse_info_t)&i, &count) != 0) break;
        all.ranges += 1;
        all.bytes += (int64_t)size;
        at += size;
    }
#else
    char line[512];
    unsigned long lo, hi;
    FILE *f = fopen("/proc/self/maps", "r");
    if (f == NULL) abort();
    while (fgets(line, sizeof line, f) != NULL) {
        if (sscanf(line, "%lx-%lx ", &lo, &hi) != 2) continue;
        all.ranges += 1;
        all.bytes += (int64_t)(hi - lo);
    }
    fclose(f);
#endif
    return all;
}

#if defined(__has_feature)
#if __has_feature(address_sanitizer) || __has_feature(memory_sanitizer)
#define F3496_KEEPS_WHAT_IS_FREED 1
#endif
#endif
static int64_t f3496_ranges(void) {
#if defined(F3496_KEEPS_WHAT_IS_FREED)
    return 0;
#else
    return f3496_mapped().ranges;
#endif
}
static int64_t f3496_kibibytes(void) { return f3496_mapped().bytes >> 10; }

static int64_t f3496_held(void) {
#if defined(F3496_KEEPS_WHAT_IS_FREED)
    return 0;
#elif defined(_WIN32)
    PROCESS_MEMORY_COUNTERS m;
    if (!K32GetProcessMemoryInfo(GetCurrentProcess(), &m, sizeof m)) abort();
    return (int64_t)(m.PagefileUsage >> 10);
#elif defined(__APPLE__)
    task_vm_info_data_t i;
    mach_msg_type_number_t count = TASK_VM_INFO_COUNT;
    if (task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&i, &count) != KERN_SUCCESS) abort();
    return (int64_t)(i.phys_footprint >> 10);
#else
    long all = 0, here = 0;
    FILE *f = fopen("/proc/self/statm", "r");
    if (f == NULL || fscanf(f, "%ld %ld", &all, &here) != 2) abort();
    fclose(f);
    return here * (int64_t)(sysconf(_SC_PAGESIZE) >> 10);
#endif
}

#if defined(_WIN32)
static DWORD WINAPI f3496_nothing(LPVOID p) {
    (void)p;
    return 0;
}
static int64_t f3496_thread_of_c(int64_t n) {
    HANDLE t = CreateThread(NULL, 0, f3496_nothing, NULL, 0, NULL);
    if (t == NULL) abort();
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);
    return n;
}
#else
static void *f3496_nothing(void *p) { return p; }
static int64_t f3496_thread_of_c(int64_t n) {
    pthread_t t;
#if defined(__APPLE__) && defined(F3496_KEEPS_WHAT_IS_FREED)
    if (n >= 0) return n;
#endif
    if (pthread_create(&t, NULL, f3496_nothing, NULL) != 0) abort();
    pthread_join(t, NULL);
    return n;
}
#endif
