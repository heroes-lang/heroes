/* Defect 3189: a C library that installs its fault handler before `main`, as
 * a crash reporter or a runtime of another language does from its
 * constructor, so the Heroes runtime's guard finds it and saves it as the
 * handler before its own. A fault it did not make it declines the way Go's
 * archive does for a thread it has never seen: it calls the handler it found
 * before its own where that is a function (AddressSanitizer's under
 * `--sanitize`), and otherwise puts the default back and returns, so the
 * access runs again under the default and the process dies by it.
 *
 * Then a door writes a `const` object through a cast, an access the memory
 * refuses: SIGBUS on this Mac, SIGSEGV on Linux. POSIX alone. */
#include <signal.h>
#include <stdint.h>
#include <string.h>

static struct sigaction fixedbugs_3189_found_segv;
static struct sigaction fixedbugs_3189_found_bus;

static void fixedbugs_3189_declines(int sig, siginfo_t *si, void *ctx) {
    struct sigaction *found = sig == SIGBUS ? &fixedbugs_3189_found_bus : &fixedbugs_3189_found_segv;
    if ((found->sa_flags & SA_SIGINFO) != 0 && found->sa_sigaction != NULL) {
        found->sa_sigaction(sig, si, ctx);
        return;
    }
    struct sigaction dfl;
    memset(&dfl, 0, sizeof dfl);
    dfl.sa_handler = SIG_DFL;
    sigaction(sig, &dfl, NULL);
}

__attribute__((constructor)) static void fixedbugs_3189_install(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = fixedbugs_3189_declines;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaction(SIGSEGV, &sa, &fixedbugs_3189_found_segv);
    sigaction(SIGBUS, &sa, &fixedbugs_3189_found_bus);
}

static const int64_t fixedbugs_3189_limit = 7;

static __attribute__((noinline)) void fixedbugs_3189_limit_set(int64_t v) {
    *(volatile int64_t *)&fixedbugs_3189_limit = v;
}
