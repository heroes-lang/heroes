/* Defect 3408, the shape beside it that must stay silent: a C library that
 * faults on purpose and recovers, as one does that shuts its pages and opens
 * each at the first write. Its handler stands before `main`, from its
 * constructor, so the Heroes runtime's guard finds it and calls it first; it
 * opens the page and returns, and the write runs again and succeeds. SIGBUS on
 * macOS, SIGSEGV on Linux. POSIX alone. */
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#define FIXEDBUGS_3408_ROOM 65536

static void *fixedbugs_3408_page = NULL;

static void fixedbugs_3408_opens(int sig, siginfo_t *si, void *ctx) {
    (void)ctx;
    uintptr_t at = (uintptr_t)si->si_addr, page = (uintptr_t)fixedbugs_3408_page;
    if (page != 0 && at >= page && at < page + FIXEDBUGS_3408_ROOM &&
        mprotect(fixedbugs_3408_page, FIXEDBUGS_3408_ROOM, PROT_READ | PROT_WRITE) == 0) {
        return;
    }
    struct sigaction dfl;
    memset(&dfl, 0, sizeof dfl);
    dfl.sa_handler = SIG_DFL;
    sigaction(sig, &dfl, NULL);
}

__attribute__((constructor)) static void fixedbugs_3408_install(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = fixedbugs_3408_opens;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaction(SIGSEGV, &sa, NULL);
    sigaction(SIGBUS, &sa, NULL);
}

static __attribute__((noinline)) int64_t fixedbugs_3408_write_shut(int64_t v) {
    fixedbugs_3408_page = mmap(NULL, FIXEDBUGS_3408_ROOM, PROT_READ, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (fixedbugs_3408_page == MAP_FAILED) return -1;
    *(volatile int64_t *)fixedbugs_3408_page = v;
    return *(volatile int64_t *)fixedbugs_3408_page;
}
