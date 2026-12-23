/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * parts/launch.c — the longest line POSIX starts a program with, and the
 * measure the system takes of one (defect 3405, 2026-12-23).
 * `platform/hero_layer_launch.h` says what each function answers and why
 * there is one way; this file says where each number comes from.
 *
 * LINUX'S LIMIT IS COMPUTED HERE FROM THE STACK'S, never asked of `sysconf`.
 * The kernel takes a quarter of the soft `RLIMIT_STACK` of the process that
 * calls `execve`, at least 131,072 bytes and at most three quarters of its
 * `_STK_LIM`, 8 MiB, so 6 MiB (execve(2), man-pages 6.20, *Limits on size of
 * arguments and environment*; `bprm_stack_limits` in Linux 7.0's
 * `fs/exec.c`). Musl's `sysconf(_SC_ARG_MAX)` answers 131,072 whatever the
 * stack, and glibc 2.41's the kernel's number. Measured 2026-12-23 to the
 * byte, by the longest line that starts, on Linux 7.0.14 arm64 under glibc
 * 2.41 and musl 1.2.6 alike: 131,072 with a stack of 256 KiB, 262,144 with 1
 * MiB, 2,097,152 with 8 MiB, 6,291,456 with 64 MiB and with none. A kernel
 * from before the 6 MiB ceiling (4.13, the page says) is unrun.
 *
 * WHAT IS COUNTED, measured the same way that day. Both kernels count each
 * word and each variable with its zero, and a pointer, 8 bytes, with each.
 * Linux counts the path handed to `execve` once more, with its zero; Darwin
 * (27.2.0, arm64) counts no path and the NULL that ends each of the two
 * lists, 16 bytes. `posix_spawn` reads as `execve` on all three. Where the
 * file is a script each adds the interpreter's words of its `#!` line, which
 * only the file tells, so a line within them of the limit is refused with a
 * count that is not past it, and its sentence says so (`parts/run.c`). */

#if !defined(_WIN32)
#include <limits.h>
#include <string.h>
#include <sys/resource.h>
#include <unistd.h>

#if defined(__linux__)
/* The kernel's own `ARG_MAX`, in bytes on every page size, and three
 * quarters of its `_STK_LIM`. */
#define HERO_LAUNCH_LEAST ((int64_t)131072)
#define HERO_LAUNCH_CEILING ((int64_t)6 * 1024 * 1024)
#endif

static int64_t hero_launch_add(hero_launch_line *line, char *const list[]) {
    int64_t count = 0;

    for (; list != NULL && list[count] != NULL; count += 1) {
        int64_t held = (int64_t)strlen(list[count]) + 1;

        line->bytes += held;
        if (held > line->longest) line->longest = held;
    }
    return count;
}

void hero_launch_measure(hero_launch_line *line, char *const words[], char *const variables[]) {
    line->bytes = 0;
    line->longest = 0;
    line->words = hero_launch_add(line, words);
    line->variables = hero_launch_add(line, variables);
}

int64_t hero_launch_counted(const hero_launch_line *line, const char *path) {
    int64_t pointers = line->words + line->variables;
    int64_t once_more = 0;

#if defined(__linux__)
    if (path[0] != '\0') once_more = (int64_t)strlen(path) + 1;
#else
    (void)path;
    pointers += 2;
#endif
    return line->bytes + pointers * (int64_t)sizeof(char *) + once_more;
}

const char *hero_launch_counts(void) {
#if defined(__linux__)
    return "each with the zero that ends it and a pointer of 8 bytes, and the program's path";
#else
    return "each with the zero that ends it and a pointer of 8 bytes, and a pointer that ends each list";
#endif
}

int64_t hero_launch_most(void) {
#if defined(__linux__)
    struct rlimit stack;

    if (getrlimit(RLIMIT_STACK, &stack) != 0) return -1;
    /* RLIM_INFINITY is the greatest `rlim_t`, so its quarter is past the
     * ceiling as any large stack's is. */
    rlim_t quarter = stack.rlim_cur / 4;
    if (quarter >= (rlim_t)HERO_LAUNCH_CEILING) return HERO_LAUNCH_CEILING;
    return quarter > (rlim_t)HERO_LAUNCH_LEAST ? (int64_t)quarter : HERO_LAUNCH_LEAST;
#else
    long most = sysconf(_SC_ARG_MAX);

    /* Darwin's `sysconf` reads the number by `sysctl`, which a sandbox may
     * refuse (-1, EPERM), while its kernel holds the line to `ARG_MAX` all
     * the same (defect 3108's shape, measured 2026-12-23). */
#if defined(ARG_MAX)
    if (most <= 0) return (int64_t)ARG_MAX;
#endif
    return most > 0 ? (int64_t)most : -1;
#endif
}

const char *hero_launch_from(int64_t most) {
#if defined(__linux__)
    if (most == HERO_LAUNCH_CEILING) return "the most Linux takes, whatever the stack's limit";
    if (most == HERO_LAUNCH_LEAST) return "the least Linux takes, whatever the stack's limit";
    return "a quarter of the stack's limit";
#else
    if ((int64_t)sysconf(_SC_ARG_MAX) == most) return "`sysconf(_SC_ARG_MAX)`";
    return "`ARG_MAX` of `limits.h`";
#endif
}

int64_t hero_launch_most_alone(void) {
#if defined(__linux__)
    int64_t page = hero_memory_page();

    return page > 0 ? 32 * page : 0;
#else
    return 0;
#endif
}
#endif
