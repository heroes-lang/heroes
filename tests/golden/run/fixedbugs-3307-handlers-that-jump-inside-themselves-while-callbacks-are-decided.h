/* Defect 3307: an alarm repeating every 100 microseconds while a loop of C
 * calls a Heroes function back that never allocates. The alarm lands sooner
 * or later while the runtime decides where the callback runs, on the thread's
 * decision stack (`runtime/parts/cbstack.c`), and its handler, installed by
 * `sigaction` on an alternate stack, makes two jumps the runtime sees that
 * stay inside it, `sigsetjmp` then `siglongjmp` in its own frame, as a
 * handler's own error recovery does, then returns into what the signal
 * interrupted. `hj_run(cb, want, alt)` takes `want` alarms and returns `want`;
 * `alt` 0 runs the handler on the stack the signal interrupted instead.
 *
 * The first jump's work runs in place, the decision holding its stack, and
 * gave that stack back as if the decision were abandoned; the second jump's
 * work, reading it free, ran there over the decision's live frames, and the
 * handler's return resumed a decision written over. On the handler's own
 * stack the work of both runs in place and nothing is written over, the
 * shape beside it, which passed before the repair.
 *
 * IT ENDS ON THE ALARMS IT TOOK, NEVER ON A COUNT OF LANDINGS IN A DECISION,
 * which C cannot see: at the `want`th entry the handler stops the timer and
 * the loop ends at its next return from the callback, so the round ends
 * whatever a decision costs; the alarm is held from then on and set aside
 * before it is let through, so none lands once the loop has ended (the
 * watchdog of `fixedbugs-a-watchdog-jumping-out-of-callbacks-as-they-are-
 * decided`, defect d-lane-ci14-triage-2). */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
typedef int64_t (*hj_cb_t)(int64_t);
static volatile sig_atomic_t hj_done;
static volatile int64_t hj_entries, hj_want, hj_recovered;
static void hj_alarm(int sig) {
    (void)sig;
    hj_entries = hj_entries + 1;
    if (hj_entries >= hj_want) {
        struct itimerval none;
        memset(&none, 0, sizeof none);
        setitimer(ITIMER_REAL, &none, NULL);
        hj_done = 1;
    }
    sigjmp_buf here;
    /* Two recoveries of the handler's own, each landing in this frame. */
    if (sigsetjmp(here, 0) == 0) siglongjmp(here, 1);
    hj_recovered = hj_recovered + 1;
    if (sigsetjmp(here, 0) == 0) siglongjmp(here, 1);
    hj_recovered = hj_recovered + 1;
}
/* Calls cb until `want` alarms have been taken, each handler recovering twice
 * inside itself, and returns `want` where every recovery landed, -1 where one
 * did not; below -1, the set-up failed. */
static inline int64_t hj_run(hj_cb_t cb, int64_t want, int64_t alt) {
    static volatile uint64_t sum;
    void *alt_stack = NULL;
    if (alt != 0) {
        size_t size = (size_t)256 << 10;
        alt_stack = malloc(size);
        if (alt_stack == NULL) return -2;
        stack_t ss;
        memset(&ss, 0, sizeof ss);
        ss.ss_sp = alt_stack;
        ss.ss_size = size;
        if (sigaltstack(&ss, NULL) != 0) {
            free(alt_stack);
            return -3;
        }
    }
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = hj_alarm;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = alt != 0 ? SA_ONSTACK : 0;
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -4;
    sigset_t alarm;
    sigemptyset(&alarm);
    sigaddset(&alarm, SIGALRM);
    hj_done = 0;
    hj_entries = 0;
    hj_recovered = 0;
    hj_want = want;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = 100;
    t.it_interval.tv_usec = 100;
    if (setitimer(ITIMER_REAL, &t, NULL) != 0) return -5;
    int64_t i = 0;
    while (!hj_done) {
        sum = sum + (uint64_t)cb(i);
        i += 1;
    }
    /* An alarm already due is discarded with the handler set aside, so none
     * lands once it is let through again. */
    pthread_sigmask(SIG_BLOCK, &alarm, NULL);
    memset(&t, 0, sizeof t);
    setitimer(ITIMER_REAL, &t, NULL);
    sa.sa_handler = SIG_IGN;
    sa.sa_flags = 0;
    sigaction(SIGALRM, &sa, NULL);
    pthread_sigmask(SIG_UNBLOCK, &alarm, NULL);
    if (alt_stack != NULL) {
        stack_t off;
        memset(&off, 0, sizeof off);
        off.ss_flags = SS_DISABLE;
        sigaltstack(&off, NULL);
        free(alt_stack);
    }
    return hj_recovered == 2 * hj_entries ? want : -1;
}
