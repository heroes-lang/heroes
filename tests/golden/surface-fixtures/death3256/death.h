/* A write to a page the system grants no access, for death3256/. The runtime
   passes such a fault on rather than stopping, so the test's process dies of
   it: SIGSEGV or SIGBUS on Linux and on an Apple system, 0xC0000005 on
   Windows. A write through null would not do: the runtime reports one and
   stops by abort, which the line leaves unsaid. */
#if defined(_WIN32)
#include <windows.h>
static inline void *death3256_no_access(void) {
    return VirtualAlloc(NULL, 4096, MEM_RESERVE | MEM_COMMIT, PAGE_NOACCESS);
}
#else
#include <sys/mman.h>
static inline void *death3256_no_access(void) {
    return mmap(NULL, 4096, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0);
}
#endif

static inline void death3256_fault(void) {
    *(volatile int *)death3256_no_access() = 1;
}
