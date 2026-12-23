/* Defect 3408, the shapes beside it that say nothing of leases: a SIGSEGV the
 * program sends itself, one another process sends, and a fault with no lease
 * live. A child of the program's own dies of each, its stderr read here, since
 * a case's expectation says what a report holds and never what it lacks.
 * Answers 1 where the report speaks of leases, 0 where it does not, and a
 * number below 0 where the question could not be put. POSIX alone. */
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#if defined(__has_feature)
#if __has_feature(address_sanitizer) || __has_feature(memory_sanitizer)
#define FIXEDBUGS_3408_SANITIZED 1
#endif
#endif

static __attribute__((noinline)) void fixedbugs_3408_fault(void) {
    void *page = mmap(NULL, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (page == MAP_FAILED) return;
    munmap(page, 65536);
    *(volatile int64_t *)page = 7;
}

/* `how`: 1 the child raises the signal, 2 this process sends it, 3 the child
 * makes a refused access. */
static __attribute__((noinline)) int64_t fixedbugs_3408_speaks_of_leases(int64_t how) {
    int ends[2];
    if (pipe(ends) != 0) return -1;
    pid_t child = fork();
    if (child < 0) return -2;
    if (child == 0) {
        dup2(ends[1], 2);
        close(ends[0]);
        close(ends[1]);
        /* Its stderr is the pipe's from here, and the parent waits to be told. */
        if (write(2, "!", 1) != 1) _exit(0);
        if (how == 1) raise(SIGSEGV);
        if (how == 3) fixedbugs_3408_fault();
        while (how == 2) pause();
        _exit(0);
    }
    close(ends[1]);
    static char said[65536];
    size_t held = 0;
    ssize_t got = read(ends[0], said, 1);
    if (got == 1 && how == 2) kill(child, SIGSEGV);
    while (got > 0 && held + 1 < sizeof said) {
        held += (size_t)got;
        got = read(ends[0], said + held, sizeof said - 1 - held);
    }
    said[held] = '\0';
    close(ends[0]);
    int status = 0;
    if (waitpid(child, &status, 0) != child) return -3;
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) return -4;
#if !defined(FIXEDBUGS_3408_SANITIZED)
    /* The guard's report is there to be read; under the sanitizer the guard
     * yields, and the report is the sanitizer's. */
    if (strstr(said, "process is dying of SIGSEGV") == NULL) return -5;
#endif
    return strstr(said, "lease(s) still live") != NULL;
}
