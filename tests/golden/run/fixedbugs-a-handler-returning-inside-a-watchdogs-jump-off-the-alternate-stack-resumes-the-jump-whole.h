/* Defect d-lane-sighold-2 (lane sigjudge): a watchdog on `main` whose alarm
 * comes 100 microseconds after each landing (1 millisecond under Linux's
 * sanitizer, as in the watchdog on each of four threads) `siglongjmp`s 20,000
 * times (2,000 there) from an alternate
 * stack back into its loop, beside a second alarm (SIGPROF, asked every
 * `HZ_PROF_US` microseconds of the process's time, so it comes as often as the
 * system's profiling clock gives it) whose handler, on the same alternate
 * stack, counts and returns. A second alarm taken while the watchdog's jump
 * is leaving the alternate stack returns into the jump, which must go on
 * whole; one taken while the jump's hook works off the alternate stack must
 * not be delivered over the hook's frames (defect d-lane-ci17triage-1: asked
 * every third of the watchdog's period, the second alarm read right at the
 * plain `-O0` build in push 5's CI, where asked every 7 microseconds it ended
 * 9 runs of 10 by SIGSEGV on push 6's runtime, Linux arm64). POSIX's
 * signals, timers and alternate stacks, which a platform without them lacks:
 * such a platform is told the header is missing and skips the case. Nothing
 * here allocates or prints.
 *
 * ONE WATCHDOG ALARM AT A TIME, ARMED AT EACH LANDING (defect 3290). Until
 * then the watchdog's alarm repeated, and its handler jumped whenever the
 * loop had once been reached, so an alarm that came while a jump was still
 * under way began the jump again: a jump that cost the period or more never
 * landed, and the case would have ended only at the harness's limit, as
 * defect 3248's watchdog did on the CI's Linux arm64 at `--sanitize -O0`.
 * The subject here is the SECOND alarm, which still repeats and still comes
 * inside the jumps; the watchdog's needs only to interrupt the loop, so it is
 * armed once per landing, after the handler can jump, and no alarm of its
 * own can overtake a jump. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/time.h>
/* 20,000 jumps, and 2,000 under Linux's sanitizer, whose period is ten times
 * longer. */
#if defined(__linux__) && defined(__has_feature)
#if __has_feature(address_sanitizer)
#define HZ_PERIOD_US 1000
#define HZ_WANT 2000
#endif
#endif
#ifndef HZ_PERIOD_US
#define HZ_PERIOD_US 100
#define HZ_WANT 20000
#endif
/* The second alarm's interval, below every system's profiling tick. */
#define HZ_PROF_US 7
static sigjmp_buf hz_env;
static volatile int hz_armed;
static volatile int64_t hz_jumps;
static volatile int64_t hz_counted;

static void hz_alarm(int sig) {
    (void)sig;
    if (hz_armed) siglongjmp(hz_env, 1);
}

static void hz_count(int sig) {
    (void)sig;
    hz_counted += 1;
}

/* The watchdog's one alarm, `period` microseconds from now; 0 disarms it. */
static inline void hz_watchdog(int64_t period) {
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = (int)period;
    setitimer(ITIMER_REAL, &t, NULL);
}

/* The second alarm, every `HZ_PROF_US` of the process's time; 0 stops it. */
static inline void hz_second(int64_t on) {
    struct itimerval t;
    memset(&t, 0, sizeof t);
    t.it_value.tv_usec = on ? HZ_PROF_US : 0;
    t.it_interval.tv_usec = t.it_value.tv_usec;
    setitimer(ITIMER_PROF, &t, NULL);
}

/* `HZ_WANT` jumps back into the loop, both alarms on an alternate stack: 1
 * where every one was made, 0 where fewer were, -1 where the alternate stack
 * could not be had. */
static inline int64_t hz_run(void) {
    const int64_t want = HZ_WANT;
    static volatile uint64_t sum;
    size_t alt_size = (size_t)1 << 18;
    void *alt = mmap(NULL, alt_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (alt == MAP_FAILED) return -1;
    stack_t s, before;
    memset(&s, 0, sizeof s);
    memset(&before, 0, sizeof before);
    s.ss_sp = alt;
    s.ss_size = alt_size;
    if (sigaltstack(&s, &before) != 0) return -1;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_flags = SA_ONSTACK;
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = hz_alarm;
    sigaction(SIGALRM, &sa, NULL);
    sa.sa_handler = hz_count;
    sigaction(SIGPROF, &sa, NULL);
    hz_jumps = 0;
    hz_second(1);
    sigsetjmp(hz_env, 1);
    if (hz_jumps >= want) {
        hz_armed = 0;
        hz_watchdog(0);
        hz_second(0);
        sigaltstack(&before, NULL);
        munmap(alt, alt_size);
        return hz_jumps == want ? 1 : 0;
    }
    hz_jumps = hz_jumps + 1;
    hz_armed = 1;
    hz_watchdog(HZ_PERIOD_US);
    for (;;) sum = sum + 1;
}

/* Whether the second alarm's handler ran and returned: 1, else 0. */
static inline int64_t hz_returned(void) { return hz_counted > 0 ? 1 : 0; }
