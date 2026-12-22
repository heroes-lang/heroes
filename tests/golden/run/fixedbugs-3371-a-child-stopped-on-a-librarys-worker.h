/* Defect 3371: the case's own C. The harness reads a death by SIGABRT and an
 * exit of 134 as one status, so the case runs its own program again, as a
 * child whose stdout and stderr go into a pipe, and says how the child ended
 * as `waitpid` reads it. The child hands a Heroes function to the platform's
 * own facility, whose worker thread, one the library made, calls it: Darwin's
 * libdispatch (`dispatch_async_f` on a global queue), and elsewhere POSIX's
 * `timer_create` with `SIGEV_THREAD`, as `a-callback-a-librarys-own-worker-
 * thread-calls.h` hands it. Spec § 13 refuses that call, and the runtime's
 * stop ends the child. Before the repair, on this Mac, the child said the
 * stop's line and ended by `exit 134` in 20 runs of 20 at -O0 and -O2, where
 * the same stop on a thread `pthread_create` made died of SIGABRT. POSIX
 * alone: the Windows target's C library has no `spawn.h` or `sys/wait.h`, and
 * it ends every stop by `abort` (defect 3309). */
#if !defined(__APPLE__) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <dispatch/dispatch.h>
#include <mach-o/dyld.h>
#else
#include <limits.h>
#include <time.h>
#endif

extern char **environ;

typedef int64_t (*sw_body)(int64_t);

static sw_body sw_wanted = 0;
static volatile int64_t sw_out = -1;
static volatile int sw_done = 0;

/* 1 where this process is the child the case started. */
static inline int64_t sw_is_child(void) {
    const char *mark = getenv("HERO_CASE_STOP_CHILD");
    return mark != 0 && strcmp(mark, "1") == 0;
}

#if defined(__APPLE__)
static void sw_fired(void *unused) {
    (void)unused;
    sw_out = sw_wanted(4);
    sw_done = 1;
}
#else
static void sw_fired(union sigval unused) {
    (void)unused;
    sw_out = sw_wanted(4);
    sw_done = 1;
}
#endif

/* `body` handed to the library, which calls it on a worker thread of its
 * own: what it returned, -1 where it was not called within five seconds, -2
 * where the library refused the request. */
static inline int64_t sw_hand(sw_body body) {
    sw_wanted = body;
#if defined(__APPLE__)
    dispatch_async_f(dispatch_get_global_queue(QOS_CLASS_DEFAULT, 0), 0, sw_fired);
#else
    struct sigevent ev;
    memset(&ev, 0, sizeof ev);
    ev.sigev_notify = SIGEV_THREAD;
    ev.sigev_notify_function = sw_fired;
    timer_t timer;
    if (timer_create(CLOCK_MONOTONIC, &ev, &timer) != 0) return -2;
    struct itimerspec its;
    memset(&its, 0, sizeof its);
    its.it_value.tv_nsec = 10 * 1000 * 1000;
    if (timer_settime(timer, 0, &its, 0) != 0) return -2;
#endif
    for (int i = 0; i < 5000 && !sw_done; i++) usleep(1000);
    return sw_done ? sw_out : -1;
}

/* Whether the child's output held the stop's words, set by `sw_run_child`. */
static int64_t sw_said_stop = 0;

/* The child started, its output read to its end and searched for the stop's
 * words, and waited for: the number of the signal that killed it, 256 and
 * its status where it exited, -1 where it could not be started. */
static inline int64_t sw_run_child(void) {
    char self[4096];
#if defined(__APPLE__)
    uint32_t room = sizeof self;
    if (_NSGetExecutablePath(self, &room) != 0) return -1;
#else
    ssize_t got = readlink("/proc/self/exe", self, sizeof self - 1);
    if (got <= 0) return -1;
    self[got] = 0;
#endif
    int ends[2];
    if (pipe(ends) != 0) return -1;
    size_t count = 0;
    while (environ[count] != 0) count++;
    char **env = calloc(count + 2, sizeof *env);
    if (env == 0) return -1;
    for (size_t i = 0; i < count; i++) env[i] = environ[i];
    env[count] = "HERO_CASE_STOP_CHILD=1";
    posix_spawn_file_actions_t acts;
    posix_spawn_file_actions_init(&acts);
    posix_spawn_file_actions_adddup2(&acts, ends[1], 1);
    posix_spawn_file_actions_adddup2(&acts, ends[1], 2);
    posix_spawn_file_actions_addclose(&acts, ends[0]);
    char *argv[] = {self, 0};
    pid_t child;
    int started = posix_spawn(&child, self, &acts, 0, argv, env);
    posix_spawn_file_actions_destroy(&acts);
    free(env);
    close(ends[1]);
    if (started != 0) {
        close(ends[0]);
        return -1;
    }
    /* Read to the end, keeping the first 64 KiB: the stop's line is one. */
    static char heard[65536];
    static char spill[4096];
    size_t held = 0;
    for (;;) {
        size_t room = sizeof heard - 1 - held;
        ssize_t n = room > 0 ? read(ends[0], heard + held, room) : read(ends[0], spill, sizeof spill);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) break;
        if (room > 0) held += (size_t)n;
    }
    heard[held] = 0;
    close(ends[0]);
    sw_said_stop = strstr(heard, "ran on a thread this program did not start") != 0;
    int status = 0;
    while (waitpid(child, &status, 0) < 0) {
        if (errno != EINTR) return -1;
    }
    if (WIFSIGNALED(status)) return WTERMSIG(status);
    if (WIFEXITED(status)) return 256 + WEXITSTATUS(status);
    return -1;
}

/* 1 where the child's output held the stop's words. */
static inline int64_t sw_child_said(void) { return sw_said_stop; }
