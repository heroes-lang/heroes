/* fixedbugs-3496-what-is-mapped.h: how many ranges of memory the process has mapped, and how many bytes, asked of the
 * system (defect 3496): the addresses a program holds, touched or not. And how much memory of its own it holds, as the
 * system counts it, which `malloc`'s blocks are part of. And a thread C starts and waits for.
 * ON macOS `malloc`'S OWN RANGES ARE LEFT OUT, and of its memory only the blocks in use are counted: it maps 8 MiB more
 * for each processor a thread of the program first allocates on, and keeps them, so a busy machine, which moves the
 * threads about, read 27 KiB a thread over 300 threads that left nothing (run at a load of 88, 2026-12-27). A block
 * nobody gave back is still counted, and so is every mapping of the runtime's.
 * UNDER A SANITIZER ALL OF IT READS 0, and the threads are a tenth: it maps for each thread that ended and keeps what
 * is freed as it likes (on macOS, in plain C, a thread that starts one leaves 57 KiB, and ranges of its tables are split
 * with no byte more). What those builds ask is that nothing given back is read again.
 * UNDER GUARD MALLOC THE MEMORY OF ITS OWN READS 0 (macOS, `libgmalloc` in `DYLD_INSERT_LIBRARIES`): it puts each block
 * on pages of its own and keeps an account of every one there ever was, which is no block in use, so 300 threads that
 * left nothing read 1 KiB a thread in 3 runs of 3, and 16 in one (2026-12-27). What is mapped is asked there too. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
#include <malloc/malloc.h>
#endif

/* `kept`: the memory `malloc`'s own ranges hold, macOS alone. */
typedef struct F3496Mapped {
    int64_t ranges, bytes, kept;
} F3496Mapped;

static __attribute__((noinline)) F3496Mapped f3496_mapped(void) {
    F3496Mapped all = {0, 0, 0};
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
        at += size;
        if (i.user_tag >= VM_MEMORY_MALLOC && i.user_tag <= VM_MEMORY_MALLOC_PROB_GUARD) {
            all.kept += ((int64_t)i.pages_dirtied + (int64_t)i.pages_swapped_out) * (int64_t)vm_page_size;
            continue;
        }
        all.ranges += 1;
        all.bytes += (int64_t)size;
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
/* How many threads to start where `n` are asked. */
static int64_t f3496_threads(int64_t n) {
#if defined(F3496_KEEPS_WHAT_IS_FREED)
    return n / 10;
#else
    return n;
#endif
}
static int64_t f3496_ranges(void) {
#if defined(F3496_KEEPS_WHAT_IS_FREED)
    return 0;
#else
    return f3496_mapped().ranges;
#endif
}
static int64_t f3496_kibibytes(void) {
#if defined(F3496_KEEPS_WHAT_IS_FREED)
    return 0;
#else
    return f3496_mapped().bytes >> 10;
#endif
}

static int64_t f3496_held(void) {
#if defined(F3496_KEEPS_WHAT_IS_FREED)
    return 0;
#elif defined(_WIN32)
    PROCESS_MEMORY_COUNTERS m;
    if (!K32GetProcessMemoryInfo(GetCurrentProcess(), &m, sizeof m)) abort();
    return (int64_t)(m.PagefileUsage >> 10);
#elif defined(__APPLE__)
    const char *put_in = getenv("DYLD_INSERT_LIBRARIES");
    if (put_in != NULL && strstr(put_in, "libgmalloc") != NULL) return 0;
    task_vm_info_data_t i;
    mach_msg_type_number_t count = TASK_VM_INFO_COUNT;
    if (task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&i, &count) != KERN_SUCCESS) abort();
    malloc_statistics_t blocks;
    malloc_zone_statistics(NULL, &blocks);
    return ((int64_t)i.phys_footprint - f3496_mapped().kept + (int64_t)blocks.size_in_use) >> 10;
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
    if (pthread_create(&t, NULL, f3496_nothing, NULL) != 0) abort();
    pthread_join(t, NULL);
    return n;
}
#endif
