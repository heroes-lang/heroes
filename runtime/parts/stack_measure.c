/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/stack_measure.c — the calling thread's stack, asked of the system in
 * one place (design.md §1.12; defects 3353 and 3357). Needs page.c above it;
 * asked by stack.c's guard, sigguard.c's record of the thread and spawn.c's
 * floor below.
 *
 * ONE ANSWER FOR THREE QUESTIONS (defect 3357). Until that defect the three
 * each asked the C library themselves, and where it is musl the answer for
 * the thread the kernel started was short (below). Defect 3353 repaired
 * sigguard.c's question alone, and the other two kept the short answer:
 * stack.c's guard took a stack run out for a memory access refused, exit 139
 * where `panic: stack exhausted`, exit 134, was owed
 * (`run/fixedbugs-2371-a-generic-instance-that-recurses-for-ever-is-named`,
 * `run/fixedbugs-2253-a-frame-larger-than-every-stack-aborts-in-main`), and
 * spawn.c's floor gave every spawned thread 132 KiB where panel 115 promises
 * the stack `main` runs on, so a recursion of 40,000 levels ran on `main` and
 * stopped on a thread (Alpine 3.25.0 arm64, musl 1.2.6, 2026-12-21). So the
 * question is asked here, and the three take this answer. Compiled on every
 * POSIX build, under the sanitizer too: stack.c's guard yields to it there,
 * and the other two still ask. */

#if !defined(_WIN32)

#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

#if !defined(__APPLE__) && !defined(__GLIBC__)
#include <fcntl.h>
#include <sys/resource.h>

/* THE STACK OF THE THREAD THE KERNEL STARTED, WHERE THE C LIBRARY IS NOT
 * glibc (defect 3353). musl's `pthread_getattr_np` answers for that thread
 * the stack as it is mapped when asked, the kernel's `[stack]` line of
 * `/proc/self/maps` and no more: 132 KiB in Alpine 3.25 arm64 (musl 1.2.6),
 * the soft `RLIMIT_STACK` being 8 MiB (measured 2026-12-21). The kernel grows
 * that mapping down as the thread's frames reach it, so every frame further
 * down lay on no stack this runtime knew: a handler's, where rule 4
 * (`sigentries.c`) compares no two addresses on two stacks, so a jump from a
 * handler 300 KiB down back to a save point on the thread's own stack left
 * no entry, and correct programs were stopped (`run/fixedbugs-2706-*`, gdb in
 * Alpine arm64: the entry 196 KiB below the low end musl gave); and the
 * guard's, and the floor's (defect 3357, above). glibc answers the same
 * question with the soft limit below the top of the mapping, 8 MiB where
 * 132 KiB was mapped (glibc 2.41, Debian arm64, the same day). So here: the
 * mapping holding `hi - 1` is read from `/proc/self/maps`, and where the
 * kernel names it `[stack]`, the mapping that grows with the process's stack,
 * its low end is taken down to its top less the soft limit, a page boundary,
 * never below the end of the mapping beneath it and never above what musl
 * answered. Any other thread's stack is one musl allocated and answers whole,
 * which no line names `[stack]`; a file that cannot be read, or a limit that
 * cannot be asked, leaves musl's answer as it was. Read once, as the thread
 * is claimed or the program begins, never inside a signal. */
static bool hero_stack_maps_hex(const char **p, char end, uintptr_t *out) {
    uintptr_t v = 0;
    const char *s = *p;
    if (*s == end) return false;
    for (; *s != end; s += 1) {
        int d = *s >= '0' && *s <= '9' ? *s - '0' : *s >= 'a' && *s <= 'f' ? *s - 'a' + 10 : -1;
        if (d < 0 || v > (UINTPTR_MAX >> 4)) return false;
        v = (v << 4) | (uintptr_t)d;
    }
    *out = v;
    *p = s + 1;
    return true;
}

/* One line of `/proc/self/maps`, `n` bytes, `whole` where none was cut: its
 * range, and whether its last field is `[stack]`. */
static bool hero_stack_maps_line(const char *line, size_t n, bool whole, uintptr_t *from, uintptr_t *to,
                                 bool *stack) {
    const char *p = line;
    if (!hero_stack_maps_hex(&p, '-', from) || !hero_stack_maps_hex(&p, ' ', to) || *to <= *from) return false;
    while (n > 0 && line[n - 1] == ' ') n -= 1;
    *stack = whole && n >= 7 && memcmp(line + n - 7, "[stack]", 7) == 0;
    return true;
}

static uintptr_t hero_stack_grown_low(uintptr_t lo, uintptr_t hi) {
    struct rlimit rl;
    if (hi <= lo || getrlimit(RLIMIT_STACK, &rl) != 0) return lo;
    int fd = open("/proc/self/maps", O_RDONLY | O_CLOEXEC);
    if (fd < 0) return lo;
    char buf[4096], line[256];
    size_t n = 0;
    bool whole = true, done = false, stack = false;
    uintptr_t below = 0, top = 0;
    while (!done) {
        ssize_t got = read(fd, buf, sizeof buf);
        if (got < 0 && errno == EINTR) continue;
        if (got <= 0) break;
        for (ssize_t i = 0; i < got && !done; i += 1) {
            if (buf[i] != '\n') {
                if (n < sizeof line - 1) {
                    line[n++] = buf[i];
                } else {
                    whole = false;
                }
                continue;
            }
            line[n] = '\0';
            uintptr_t from = 0, to = 0;
            bool named = false;
            if (hero_stack_maps_line(line, n, whole, &from, &to, &named)) {
                if (from <= hi - 1 && hi - 1 < to) {
                    done = true;
                    stack = named;
                    top = to;
                } else if (to <= hi - 1) {
                    below = to;
                }
            }
            n = 0;
            whole = true;
        }
    }
    close(fd);
    if (!stack || top < hi) return lo;
    uintptr_t page = (uintptr_t)hero_page_size();
    uintptr_t low = below;
    if (rl.rlim_cur != RLIM_INFINITY && (uintptr_t)rl.rlim_cur < top) {
        low = (top - (uintptr_t)rl.rlim_cur + page - 1) & ~(page - 1);
        if (low < below) low = below;
    }
    return low < lo ? low : lo;
}
#endif

/* The calling thread's stack, its lowest address and the one past its
 * highest, asked of the system once as the thread is claimed or the program
 * begins: glibc's `pthread_getattr_np` allocates for the main thread, and
 * this one reads a file where the C library is neither, so never inside a
 * signal or an abort. */
static void hero_stack_measure(uintptr_t *lo, uintptr_t *hi) {
#if defined(__APPLE__)
    pthread_t self = pthread_self();
    uintptr_t top = (uintptr_t)pthread_get_stackaddr_np(self);
    size_t size = pthread_get_stacksize_np(self);
    *hi = top;
    *lo = top - size;
#else
    pthread_attr_t attr;
    void *addr = NULL;
    size_t size = 0;
    if (pthread_getattr_np(pthread_self(), &attr) == 0) {
        pthread_attr_getstack(&attr, &addr, &size);
        pthread_attr_destroy(&attr);
    }
    *lo = (uintptr_t)addr;
    *hi = (uintptr_t)addr + size;
#if !defined(__GLIBC__)
    *lo = hero_stack_grown_low(*lo, *hi);
#endif
#endif
}

/* THE ALTERNATE STACK `was` NAMES PUT BACK, OR NONE WHERE IT NAMES NONE (defect
 * 3496, 2026-12-27): 0, or what the system refused with. Taking a thread's off
 * names a size, which POSIX says is not read: Darwin reads it, and refuses one
 * under its least (ENOMEM), so asked with 0 the stack stayed the thread's
 * (this Mac), and every thread that ended kept its 257 KiB. */
__attribute__((unused)) static int hero_stack_alt_back(const stack_t *was) {
    stack_t to;
    memset(&to, 0, sizeof to);
    to.ss_size = (size_t)64 << 10;
    if (was->ss_sp != NULL && (was->ss_flags & SS_DISABLE) == 0) {
        to = *was;
        to.ss_flags &= ~SS_ONSTACK;
    } else {
        to.ss_flags = SS_DISABLE;
    }
    return sigaltstack(&to, NULL);
}

#endif
