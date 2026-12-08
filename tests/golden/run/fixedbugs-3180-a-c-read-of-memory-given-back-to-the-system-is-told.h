/* Defect 3180, beside it: a door reads a page it mapped and gave back to the
 * system, an address nothing maps any more. SIGSEGV on this Mac, exit 139,
 * with both streams empty before the repair. The page is the system's own
 * answer, never an address the case presumes unmapped, and far above the null
 * window on every platform, so the null arm cannot claim it. `volatile` keeps
 * the read at `-O2`. */
#include <stdint.h>
#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/mman.h>
#endif

static __attribute__((noinline)) int64_t fixedbugs_3180_read_given_back(void) {
#if defined(_WIN32)
    void *page = VirtualAlloc(NULL, 65536, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (page == NULL) return -1;
    VirtualFree(page, 0, MEM_RELEASE);
#else
    void *page = mmap(NULL, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (page == MAP_FAILED) return -1;
    munmap(page, 65536);
#endif
    return *(volatile int64_t *)page;
}
