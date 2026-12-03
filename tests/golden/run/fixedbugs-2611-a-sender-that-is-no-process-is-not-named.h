/* Defect 2611: the runtime's lease handler for SIGTRAP, handed the
 * `siginfo_t` the Linux x86-64 image under emulation delivered, a signal a
 * process sent (`si_code` 0, `SI_USER` on Linux and what Darwin writes for a
 * sent one) whose sender is a number that is no process (`si_pid` below 0).
 *
 * No kernel of this Mac delivers such a sender, so the handler is reached
 * the way the kernel would reach it, from inside a real handler: SIGUSR1 is
 * raised, and its handler asks for SIGTRAP's action, which is the runtime's,
 * and calls it with the forged information and the context SIGUSR1 arrived
 * with. The runtime's handler tells the death, puts the default back and
 * raises SIGTRAP, which SIGUSR1's handler does not block, so the program dies
 * of it there.
 *
 * POSIX alone: `siginfo_t`, `SA_SIGINFO` and SIGUSR1 are none of C11's, and a
 * Windows program has no sender to read. */
#include <signal.h>
#include <string.h>

static void heroes_2611_forged(int signum, siginfo_t *si, void *ctx) {
    (void)signum;
    (void)si;
    struct sigaction trap;
    memset(&trap, 0, sizeof trap);
    if (sigaction(SIGTRAP, NULL, &trap) != 0) return;
    if ((trap.sa_flags & SA_SIGINFO) == 0 || trap.sa_sigaction == NULL) return;
    siginfo_t forged;
    memset(&forged, 0, sizeof forged);
    forged.si_signo = SIGTRAP;
    forged.si_code = 0;
    forged.si_pid = -1118630236;
    trap.sa_sigaction(SIGTRAP, &forged, ctx);
}

static __attribute__((noinline)) void sent_by_no_process(void) {
    struct sigaction user;
    memset(&user, 0, sizeof user);
    user.sa_sigaction = heroes_2611_forged;
    user.sa_flags = SA_SIGINFO;
    sigemptyset(&user.sa_mask);
    if (sigaction(SIGUSR1, &user, NULL) != 0) return;
    raise(SIGUSR1);
}
