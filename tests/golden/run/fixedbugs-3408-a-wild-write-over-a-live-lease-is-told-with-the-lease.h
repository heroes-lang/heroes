/* Defect 3408: a door of the program's own writes to a page it gave back to
 * the system, while the program holds a `.lease()` it never saw: a refused
 * access, the fault guard's to tell, SIGSEGV on macOS and in glibc and an
 * access violation on Windows. musl's `free` of a lease's pointer ends the
 * same way, a fault, where the other two raise a signal. The page is the
 * system's own answer, never an address the case presumes unmapped, and
 * `volatile` keeps the write at `-O2`. */
#include <stdint.h>
#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/mman.h>
#endif

static __attribute__((noinline)) void fixedbugs_3408_write_given_back(int64_t v) {
#if defined(_WIN32)
    void *page = VirtualAlloc(NULL, 65536, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (page == NULL) return;
    VirtualFree(page, 0, MEM_RELEASE);
#else
    void *page = mmap(NULL, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (page == MAP_FAILED) return;
    munmap(page, 65536);
#endif
    *(volatile int64_t *)page = v;
}
