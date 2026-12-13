/* Panel 262's R5 (lane land262, step 215a): a `run` golden of panel 258's
 * stop, the abort spec § 13 promises at the jump where C jumps out of a
 * signal handler whose signal interrupted this runtime's allocator and this
 * runtime saw the handler begin and the jump. Defect 2873's watchdog
 * (`fixedbugs-2873-a-watchdog-installed-by-a-raw-system-call.h`) with its
 * handler installed by `sigaction`, so the runtime sees it begin: an alarm
 * armed after each landing `siglongjmp`s out of whatever it interrupted, a
 * loop of C calling a Heroes function that only allocates, back to the
 * loop's head. A jump that leaves code outside the allocator ends
 * the handler and the loop goes on; the first that leaves the allocator
 * itself MUST STOP the program at the jump, in panel 258's words. The timer
 * cannot be aimed at the allocator's window, and the runtime offers no raise
 * inside it, so the alarm repeats until one lands there.
 *
 * ONE ALARM AT A TIME, ITS MOMENT WALKING OVER THE LOOP'S CALL (defect
 * 3290). Until then the alarm repeated every 200 microseconds, and a jump
 * whose way out took the period or more was overtaken by the next alarm
 * before it landed, every time, so the loop and the allocator inside it
 * never ran again and the stop never came (defect 3248's case so ended at the
 * CI's 600 s limit on Linux arm64 at `--sanitize -O0`). Now one alarm is
 * armed at a time, after the first call of `cb` that follows each landing,
 * so none is due while a jump is under way and none falls in what a landing
 * leaves the next call to pay. Its moment is 200 microseconds plus a step
 * per landing, modulo a span: the step is a 256th of `cb`'s call as this
 * machine runs it (the mean of 64 calls, after 64 that warm it, all made
 * before the handler is installed and the timer first armed, so no alarm
 * can fall inside the measurement), and 1 microsecond at least; the span is
 * two calls. So in every span of landings, 513 at most, the moment sweeps
 * two whole calls at that step, and no fixed point of the loop can keep the
 * alarm out of the allocator, on a machine of any speed. A landing costs at
 * most 200 microseconds, three calls and one jump, so a sweep stays far
 * inside the harness's 600 s, and the million landings the run allows
 * before it answers -1 are 1,949 sweeps. Measured with the 200 replaced by
 * every moment from 1000 microseconds down to 10, at each of the four
 * builds: the stop came within 1 to 28 landings, the span 2 to 34 (Darwin
 * arm64). An alarm armed at each landing at a fixed moment after it instead
 * never stopped the run in 40 s once that moment was 50 microseconds or
 * less (Linux arm64, `--sanitize -O0`), where at 100 it stopped it at once:
 * a fixed moment rests on the machine's speed. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#define WDS_DELAY_US 200
typedef int64_t (*wds_cb_t)(int64_t);
static sigjmp_buf wds_env;
static void wds_alarm(int sig) {
    (void)sig;
    siglongjmp(wds_env, 1);
}
/* `cb`'s call on this machine, in nanoseconds: the mean of 64 calls, after
 * 64 that warm it. */
static int64_t wds_call_ns(wds_cb_t cb) {
    struct timespec a, b;
    for (int i = 0; i < 64; i += 1) cb(0);
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (int i = 0; i < 64; i += 1) cb(0);
    clock_gettime(CLOCK_MONOTONIC, &b);
    int64_t ns = ((int64_t)b.tv_sec - (int64_t)a.tv_sec) * 1000000000;
    ns += (int64_t)b.tv_nsec - (int64_t)a.tv_nsec;
    return ns / 64;
}
/* Calls cb until stopped; returns -1 where a million alarms jumped and none
 * landed inside the allocator. */
static inline int64_t wds_run(wds_cb_t cb) {
    const int64_t call = wds_call_ns(cb);
    const int64_t step = call > 256000 ? (call + 255999) / 256000 : 1;
    const int64_t span = 2 * call / 1000 / step + 1;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = wds_alarm;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -2;
    static volatile int64_t jumps = 0;
    struct itimerval t;
    memset(&t, 0, sizeof t);
    sigsetjmp(wds_env, 1);
    jumps = jumps + 1;
    if (jumps > 1000000) {
        memset(&t, 0, sizeof t);
        setitimer(ITIMER_REAL, &t, NULL);
        return -1;
    }
    cb(jumps);
    const int64_t after = WDS_DELAY_US + (jumps % span) * step;
    t.it_value.tv_sec = (time_t)(after / 1000000);
    t.it_value.tv_usec = (suseconds_t)(after % 1000000);
    if (setitimer(ITIMER_REAL, &t, NULL) != 0) return -3;
    for (;;) cb(jumps);
}
