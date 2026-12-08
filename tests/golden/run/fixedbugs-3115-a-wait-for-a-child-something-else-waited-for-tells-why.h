/* Defect 3115 (lane b-platform, round 268): the C the case calls. A child
 * the process layer started, `/bin/sh -c "exit 3"`, whose status a C
 * `waitpid` takes behind the layer, as a program's own reaping or SIGCHLD
 * set to be ignored takes it; then the layer's four calls that wait for it
 * or look at it, each asked. Each function answers 1 where every step held,
 * else the number of the step that did not. Windows reaps no child behind a
 * handle, so there each answers 1 and asks nothing, and the words are the
 * POSIX row's, unrun. */
#ifndef FIXEDBUGS_3115_H
#define FIXEDBUGS_3115_H

#include "hero_proc.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#if !defined(_WIN32)
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>
#endif

#define LOST_PROGRAM "/bin/sh"

/* The words the layer's table gives the reason the last call left, said of
 * `LOST_PROGRAM`, into `out`; "" where it gives none. */
static inline void lost_words_of(int64_t why, int64_t number, char *out, size_t room) {
    int64_t n = hero_proc_why_words(why, number, LOST_PROGRAM, "", "", out, (uint64_t)(room - 1));

    out[n > 0 && (size_t)n < room ? (size_t)n : 0] = '\0';
}

#if !defined(_WIN32)

/* The child started and reaped behind the layer, its handle into `*out`: 1,
 * or the step that failed. */
static inline int64_t lost_child(hero_proc **out) {
    static const char words[] = "-c\0exit 3";
    int status = 0;

    *out = hero_proc_start(LOST_PROGRAM, words, sizeof words, HERO_PROC_ENV_PARENT, NULL, 0, "",
                           HERO_PROC_STDIO_NOTHING, NULL, HERO_PROC_STDIO_NOTHING, NULL, HERO_PROC_STDIO_NOTHING,
                           NULL, HERO_PROC_GROUP_PARENT, NULL);
    if (*out == NULL) return 2;
    pid_t pid = (pid_t)hero_proc_id(*out);
    pid_t reaped;

    do {
        reaped = waitpid(pid, &status, 0);
    } while (reaped < 0 && errno == EINTR);
    return reaped == pid ? 1 : 3;
}

/* Whether the last call failed `HERO_PROC_OTHER` for the reason
 * `HERO_PROC_WHY_LOST`, ECHILD its number. */
static inline int lost_told(void) {
    return hero_proc_last_error() == HERO_PROC_OTHER && hero_proc_last_why() == HERO_PROC_WHY_LOST &&
           hero_proc_last_os_error() == ECHILD;
}

#endif

/* The wait for the child something else waited for first fails, and says
 * why: 1, or the step that failed. */
static inline int64_t lost_wait(void) {
#if defined(_WIN32)
    return 1;
#else
    hero_proc *p = NULL;
    int64_t code = 0;
    int64_t by_signal = 0;
    int64_t made = lost_child(&p);

    if (made != 1) {
        if (p != NULL) (void)hero_proc_release(p);
        return made;
    }
    int64_t waited = hero_proc_wait(p, &code, &by_signal);
    int told = lost_told();
    int64_t again = hero_proc_wait(p, &code, &by_signal);
    int told_again = lost_told();

    (void)hero_proc_release(p);
    if (waited != -1 || code != -1 || by_signal != 0) return 4;
    if (!told) return 5;
    if (again != -1 || !told_again) return 6;
    return 1;
#endif
}

/* The look at its state, the wait a counted signal ends and its CPU time
 * fail the same way: 1, or the step that failed. */
static inline int64_t lost_looks(void) {
#if defined(_WIN32)
    return 1;
#else
    hero_proc *p = NULL;
    int64_t stop = 0;
    int64_t user_ns = 0;
    int64_t system_ns = 0;
    int64_t made = lost_child(&p);

    if (made != 1) {
        if (p != NULL) (void)hero_proc_release(p);
        return made;
    }
    int64_t looked = hero_proc_state(p, 0, &stop);
    int told_look = lost_told();
    int64_t waited = hero_proc_state(p, 1, &stop);
    int told_wait = lost_told();
    int64_t heeded = hero_proc_heed(p, 0, &stop);
    int told_heed = lost_told();
    int64_t timed = hero_proc_cpu(p, &user_ns, &system_ns);
    int told_time = lost_told();

    (void)hero_proc_release(p);
    if (looked != -1 || !told_look) return 4;
    if (waited != -1 || !told_wait) return 5;
    if (heeded != -1 || !told_heed) return 6;
    if (timed != -1 || !told_time || user_ns != -1 || system_ns != -1) return 7;
    return 1;
#endif
}

/* The words the layer gives that reason, ECHILD its number, which Rebel's
 * `process` tells after what was asked: 1 where they are these, 2 where it
 * gives none, 3 where it gives others. */
#define LOST_OWED                                                                                                 \
    "something else in this program waited for \"" LOST_PROGRAM "\" first, so the system no longer knows it and " \
    "cannot tell how it ended: a `waitpid` of its own, or SIGCHLD set to be ignored (system error "

static inline int64_t lost_words(void) {
#if defined(_WIN32)
    return 1;
#else
    char out[512];
    char owed[512];

    lost_words_of(HERO_PROC_WHY_LOST, ECHILD, out, sizeof out);
    (void)snprintf(owed, sizeof owed, "%s%d)", LOST_OWED, ECHILD);
    if (out[0] == '\0') return 2;
    return strcmp(out, owed) == 0 ? 1 : 3;
#endif
}

#endif
