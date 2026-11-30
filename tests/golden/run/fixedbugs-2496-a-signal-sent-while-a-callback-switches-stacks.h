/* Defect d-lane-ci13-triage-2: the program's own C for its case. Its handler,
 * installed by `sigaction` with its information, counts its runs, keeps the
 * thread it ran on, and counts the runs whose information names this process
 * as the sender (`si_pid`; Darwin's `si_code` for a `kill` a process sends
 * itself reads 0 where Linux's reads `SI_USER`, this Mac, lane sighold's
 * `info.c`), as every sending here was. A worker's C
 * loop calls the program's callback until told to stop, and the callback
 * calls C again each turn, so the worker stands inside a callback's switches
 * of stacks most of its time. Each sending waits for its handling, bounded,
 * and answers whether the worker ran the handler. */
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

static _Atomic int64_t sw_heard = 0;
static _Atomic int64_t sw_informed = 0;
static _Atomic uintptr_t sw_last = 0;
static _Atomic uintptr_t sw_worker = 0;
static _Atomic int64_t sw_turned = 0;
static _Atomic int64_t sw_stop = 0;

/* The handler: the information first, then the thread, then the count, so a
 * sender that sees the count sees both. */
static void sw_on_signal(int sig, siginfo_t *info, void *context) {
    (void)sig;
    (void)context;
    if (info != NULL && info->si_signo == SIGUSR1 && info->si_pid == getpid()) atomic_fetch_add(&sw_informed, 1);
    atomic_store(&sw_last, (uintptr_t)pthread_self());
    atomic_fetch_add(&sw_heard, 1);
}

static inline int64_t sw_install(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = sw_on_signal;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);
    return sigaction(SIGUSR1, &sa, NULL) == 0 ? 1 : 0;
}

/* SIGUSR1 held off the calling thread, the others untouched; and let through. */
static inline int64_t sw_hold(void) {
    sigset_t one;
    sigemptyset(&one);
    sigaddset(&one, SIGUSR1);
    return pthread_sigmask(SIG_BLOCK, &one, NULL) == 0 ? 1 : 0;
}

static inline int64_t sw_free(void) {
    sigset_t one;
    sigemptyset(&one);
    sigaddset(&one, SIGUSR1);
    return pthread_sigmask(SIG_UNBLOCK, &one, NULL) == 0 ? 1 : 0;
}

/* The worker's C: the callback called until `sw_end`, its turns summed. */
static inline int64_t sw_drive(int64_t (*turn)(int64_t), int64_t arg) {
    atomic_store(&sw_worker, (uintptr_t)pthread_self());
    int64_t sum = 0;
    while (atomic_load(&sw_stop) == 0) sum += turn(arg);
    return sum;
}

/* C the callback calls each turn. */
static inline int64_t sw_tick(int64_t n) {
    atomic_fetch_add(&sw_turned, 1);
    return n;
}

/* 1 once the worker's callback has turned, bounded at ten million yields. */
static inline int64_t sw_started(void) {
    for (int64_t tries = 0; atomic_load(&sw_turned) == 0 && tries < 10000000; tries += 1) sched_yield();
    return atomic_load(&sw_turned) > 0 ? 1 : 0;
}

/* One sending, to the process (0) or to the worker (1), and the wait for its
 * handling, bounded at ten million yields, seconds: 1 where the worker ran
 * the handler. Then the wait for the worker's next turn, bounded the same, so
 * the next sending finds its handler returned: a signal sent to the process
 * while the one thread letting it through runs its handler, which holds it,
 * every other thread holding it too, is handed to another thread by Darwin's
 * kernel alone, with no runtime (this Mac, lane sighold's `inhandler.c`: 20
 * of 20 pending on `main`). */
static inline int64_t sw_send(int64_t to_worker) {
    int64_t want = atomic_load(&sw_heard) + 1;
    int sent = to_worker != 0 ? pthread_kill((pthread_t)atomic_load(&sw_worker), SIGUSR1) : kill(getpid(), SIGUSR1);
    if (sent != 0) return 0;
    for (int64_t tries = 0; atomic_load(&sw_heard) < want && tries < 10000000; tries += 1) sched_yield();
    int64_t ran = atomic_load(&sw_heard) >= want && atomic_load(&sw_last) == atomic_load(&sw_worker) ? 1 : 0;
    int64_t turned = atomic_load(&sw_turned);
    for (int64_t tries = 0; atomic_load(&sw_turned) == turned && tries < 10000000; tries += 1) sched_yield();
    return ran;
}

static inline int64_t sw_end(void) {
    atomic_store(&sw_stop, 1);
    return 1;
}

static inline int64_t sw_informed_count(void) {
    return atomic_load(&sw_informed);
}
