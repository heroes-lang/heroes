/* Defect d-lane-sighold-1 (lane sigjudge): a handler the program's own C
 * installs as a one-shot (`SA_RESETHAND`), and its neighbours, each shape in
 * a child of its own that raises SIGUSR1 three times; the handler counts in
 * memory the child shares with its parent, so the count survives the child's
 * end. POSIX's signals and `fork`, which a platform without them lacks: such a
 * platform is told the header is missing and skips the case. Nothing here
 * allocates or prints. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

static volatile sig_atomic_t *os_heard = NULL;
static int os_ended = -1;

static void os_on(int sig) {
    (void)sig;
    *os_heard += 1;
}

static void os_on_info(int sig, siginfo_t *info, void *context) {
    (void)sig;
    (void)info;
    (void)context;
    *os_heard += 1;
}

static void os_act(int flags) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    if ((flags & SA_SIGINFO) != 0) {
        sa.sa_sigaction = os_on_info;
    } else {
        sa.sa_handler = os_on;
    }
    sa.sa_flags = flags;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGUSR1, &sa, NULL);
}

/* Shape `k` installed; the count it starts the three raises from. */
static int os_install(int64_t k) {
    switch (k) {
    case 0: os_act(SA_RESETHAND); break;
    case 1: os_act(SA_RESETHAND | SA_SIGINFO); break;
    case 2: os_act(SA_RESETHAND | SA_NODEFER); break;
    case 3: /* installed twice: once more after it ran once */
        os_act(SA_RESETHAND);
        raise(SIGUSR1);
        os_act(SA_RESETHAND);
        break;
    case 4: os_act(0); os_act(SA_RESETHAND); break;
    case 5: os_act(SA_RESETHAND); os_act(0); break;
    case 6: signal(SIGUSR1, os_on); break;
    default: break;
    }
    return (int)*os_heard;
}

/* How many times shape `k`'s handler ran over the three raises, in a child;
 * how the child ended is kept for `os_end`. -1 where no child could be made. */
static inline int64_t os_ran(int64_t k) {
    if (os_heard == NULL) {
        void *m = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANON, -1, 0);
        if (m == MAP_FAILED) return -1;
        os_heard = (volatile sig_atomic_t *)m;
    }
    *os_heard = 0;
    os_heard[1] = 0;
    pid_t child = fork();
    if (child < 0) return -1;
    if (child == 0) {
        os_heard[1] = os_install(k);
        for (int r = 0; r < 3; r += 1) raise(SIGUSR1);
        _exit(0);
    }
    int status = 0;
    if (waitpid(child, &status, 0) != child) return -1;
    os_ended = WIFEXITED(status) && WEXITSTATUS(status) == 0 ? 0 : WIFSIGNALED(status) && WTERMSIG(status) == SIGUSR1 ? 1 : 2;
    return (int64_t)(*os_heard - os_heard[1]);
}

/* How the last child ended: 0 by exiting 0, 1 by SIGUSR1's default action,
 * 2 otherwise. */
static inline int64_t os_end(void) { return (int64_t)os_ended; }
