/* The header of defect 3477's case (2026-12-25): C forks, the child goes on in
 * the program and runs out of its stack, and the parent reads what the child
 * said on stderr and how it ended.
 *
 * macOS takes a thread's alternate signal stack away across `fork` and Linux
 * copies it, so on macOS the child's fault had no stack to be told on: it
 * ended by SIGILL with nothing said. The child always ends: `alarm` stops one
 * that neither runs out nor returns.
 *
 * POSIX: no `fork` on Windows, where the case is not built. */
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static int heroes_said[2];

/* The child's number in the parent, 0 in the child, whose stderr is the
 * parent's to read. */
static inline int64_t heroes_split(void) {
    fflush(NULL);
    if (pipe(heroes_said) != 0) return -1;
    pid_t child = fork();
    if (child != 0) return (int64_t)child;
    alarm(60);
    dup2(heroes_said[1], 2);
    close(heroes_said[0]);
    close(heroes_said[1]);
    return 0;
}

/* 1 where the child told its stack exhausted in `down` and died of the
 * runtime's own stop (under `--sanitize`, of the sanitizer's report of the
 * same fault); else a negative number that says what it did: -1 no child, -2
 * it returned, -3 it was stopped by the alarm, -4 other words, and -100 less
 * the signal it died of where it said nothing. */
static inline int64_t heroes_told(int64_t child) {
    static char said[1 << 16];
    size_t n = 0;
    ssize_t got = 0;
    int status = 0;
    if (child < 0) return -1;
    close(heroes_said[1]);
    while (n < sizeof said - 1 && (got = read(heroes_said[0], said + n, sizeof said - 1 - n)) > 0) n += (size_t)got;
    said[n] = '\0';
    close(heroes_said[0]);
    if (waitpid((pid_t)child, &status, 0) != (pid_t)child) return -1;
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) return -2;
    if (WIFSIGNALED(status) && WTERMSIG(status) == SIGALRM) return -3;
    if (n == 0) return WIFSIGNALED(status) ? -100 - WTERMSIG(status) : -4;
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
    return strstr(said, "AddressSanitizer: stack-overflow") != NULL ? 1 : -4;
#endif
#endif
    const char *line = strstr(said, "panic: stack exhausted in ");
    const char *name = line == NULL ? NULL : strstr(line, ".down\n");
    return name != NULL && memchr(line, '\n', (size_t)(name - line)) == NULL && WIFSIGNALED(status) &&
                   WTERMSIG(status) == SIGABRT
               ? 1
               : -4;
}

/* Whether a child forked while an alternate stack of C's own stands has that
 * one: 1, or 0. The stack that stood before is set again. */
static inline int64_t heroes_own_kept(void) {
    static char own[1 << 17];
    stack_t mine = {.ss_sp = own, .ss_size = sizeof own}, was, now;
    int status = 0;
    if (sigaltstack(&mine, &was) != 0) return -1;
    pid_t child = fork();
    if (child == 0) _exit(sigaltstack(NULL, &now) == 0 && now.ss_sp == (void *)own && now.ss_flags == 0 ? 1 : 0);
    sigaltstack(&was, NULL);
    if (child < 0 || waitpid(child, &status, 0) != child || !WIFEXITED(status)) return -1;
    return WEXITSTATUS(status);
}
