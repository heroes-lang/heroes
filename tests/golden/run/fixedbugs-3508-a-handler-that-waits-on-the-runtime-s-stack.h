/* Defect 3508, a shape of its repair's own: a handler of C's that waits on the
 * signal stack the runtime gave the thread, switched away from, while C sets
 * an alternate stack of its own and recovers faults there.
 *
 * `heroes_waited(times)` switches to a coroutine that raises SIGUSR1, whose
 * handler, on the runtime's signal stack since C has set none yet, marks 16 KiB
 * of its frame and switches back here; C's alternate stack of 8,192 bytes is
 * set and `times` faults are recovered on it; and the handler is switched to
 * again and answers how many of those bytes it found changed. In one call of
 * C's, since the runtime refuses C that returns to the program while a handler
 * waits. Linux's glibc alone: a thread that left a signal stack by a switch may
 * set another there, where Darwin's kernel refuses it (EPERM), and musl has no
 * such switch; elsewhere nothing waits, and nothing is changed. */
#include "fixedbugs-3508-a-handler-of-c-s-there-first.h"

#if defined(__linux__) && defined(__GLIBC__)
#include <ucontext.h>
#define HEROES_FRAME 16384
static ucontext_t heroes_home, heroes_coroutine, heroes_waiting;
static int64_t heroes_changed = -4;

static void heroes_waits(int sig, siginfo_t *si, void *context) {
    volatile char frame[HEROES_FRAME];
    int64_t n = 0;
    (void)si;
    (void)context;
    for (int i = 0; i < HEROES_FRAME; i++) frame[i] = (char)(i * 7 + sig);
    swapcontext(&heroes_waiting, &heroes_home);
    for (int i = 0; i < HEROES_FRAME; i++) n += frame[i] != (char)(i * 7 + sig);
    heroes_changed = n;
}
static void heroes_raises(void) { raise(SIGUSR1); }

static int64_t heroes_wait(void) {
    size_t size = (size_t)256 << 10;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = heroes_waits;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    char *mem = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (mem == MAP_FAILED || sigaction(SIGUSR1, &sa, NULL) != 0 || getcontext(&heroes_coroutine) != 0) return -1;
    heroes_coroutine.uc_stack.ss_sp = mem;
    heroes_coroutine.uc_stack.ss_size = size;
    heroes_coroutine.uc_link = &heroes_home;
    makecontext(&heroes_coroutine, heroes_raises, 0);
    return swapcontext(&heroes_home, &heroes_coroutine);
}
static int64_t heroes_resume(void) {
    return swapcontext(&heroes_home, &heroes_waiting) != 0 ? -2 : heroes_changed;
}
#else
static int64_t heroes_wait(void) { return 0; }
static int64_t heroes_resume(void) { return 0; }
#endif

static inline int64_t heroes_waited(int64_t times) {
    heroes_how = 0;
    if (heroes_wait() != 0 || heroes_map(8192) != 0 || heroes_set(0) != 0) return -1;
    return heroes_recover(times, 0) == times ? heroes_resume() : -3;
}
