/* Defect 2522's two raw-installed storm cases (panel 251's R1), their sender
 * and their count, rewritten for defect 3147: the program's own C for the
 * allocator's case (`fixedbugs-2522-a-handler-installed-by-a-raw-system-call-in-a-storm.h`)
 * and the lend tracking's (`...-in-a-storm-of-lends.h`), each of which
 * includes this file and gives it `PACED_TOUCH`, one call into the runtime
 * whose body is the guard the case judges, and `PACED_GUARD`, that guard in
 * the case's words.
 *
 * WHY PACED, AND WHY COUNTED (defect 3147). Until 2026-12-05 a thread sent
 * SIGUSR1 to `main` as fast as `pthread_kill` returned, for 20 seconds, while
 * `main` built rows or lent buffers in Heroes, and the case printed one line,
 * *no signal met the allocator* (or *the lend tracking*), whether no send had
 * landed, sends had landed and none inside the guard, or the guard had let one
 * through: the CI's Linux x86-64 leg printed it for the lend case at
 * `--sanitize` (main at 9f9b90525 and 089476783) and its arm64 leg for the
 * allocator's case (089476783), where this Mac and `heroes-linux-gtk:arm64`
 * stopped every run. A storm with no pause redelivers its signal as each
 * handler returns, before `main` runs one instruction, so `main` stands where
 * the first send found it for as long as the sender outruns the handler: a
 * first landing outside the guard could hold it outside for the storm's whole
 * 20 seconds. So:
 *
 * - ONE SEND AT A TIME: the sender sends, waits until the handler has begun
 *   (`paced_landed`) and returned (`paced_returned`), then lets `main` run for
 *   a gap of a pseudo-random length, so each send lands where `main` has got
 *   to, never where the last one stood;
 * - `MAIN` STANDS IN THE GUARD ALMOST ALL THE TIME: its loop is the header's
 *   C calling, under a mark of its own (`paced_inside`), the runtime entry
 *   whose body is the guard's bracket (`PACED_TOUCH`), so the mark is the
 *   bracket and a few instructions of call and return around it, a witness
 *   that reads the world (where `main` is), never the guard's own flag: a
 *   guard taken out whole leaves the mark standing;
 * - EVERY OUTCOME HAS ITS OWN WORDS, printed by the case's `main` from the
 *   counts below: no send could land (SIGUSR1 held from `main`'s start), no
 *   send landed, sends landed and none inside the mark, sends landed inside
 *   the mark and none was stopped; and, from the sender, a handler that
 *   never came back. The guard standing, the first send inside its bracket
 *   stops the program by name, the case's one green;
 * - BOUNDED: the sender stops after `PACED_SECONDS`, after `PACED_ENOUGH`
 *   sends inside the mark, or after one send not delivered, or one handler
 *   not back, within `PACED_WAIT_SECONDS`.
 *
 * The thread sending holds SIGUSR1 itself, so it never runs the handler. The
 * handler calls the Heroes function it was handed through DEEP_FRAMES frames
 * of its own, more than the thunk's walk reads, so only the guard stands
 * (panel 247's R2). POSIX's signals and threads: the Windows target's C
 * refuses this file, and both cases are on `tests/harness/platform_skips.hero`'s
 * list for the raw system call. Included by the program's own headers;
 * POSIX's, whose includers ask `unistd.h` first. */
#include "fixedbugs-2522-a-raw-install.h"
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define DEEP_FRAMES 24
#define PACED_SECONDS 20
#define PACED_WAIT_SECONDS 5
#define PACED_ENOUGH 64

static pthread_t paced_target;
static void (*paced_called)(int32_t) = NULL;
static volatile int paced_depth_seen = 0;
/* `main`'s mark: 1 from just before its call into the runtime's guarded
 * entry to just after it returns, read by the handler on `main`'s thread. */
static volatile sig_atomic_t paced_inside = 0;
static atomic_long paced_sent_count = 0;
static atomic_long paced_landed_count = 0;
static atomic_long paced_inside_count = 0;
static atomic_long paced_returned_count = 0;
static atomic_int paced_go = 0;
static atomic_int paced_done = 0;
static int paced_held_at_start = 0;
static int paced_lost = 0;

__attribute__((noinline, disable_tail_calls)) static int paced_down(int left, int sig) {
    if (left == 0) {
        paced_called((int32_t)sig);
        return 0;
    }
    int below = paced_down(left - 1, sig);
    paced_depth_seen = left;
    return below + 1;
}

/* Counts before it calls, since a guard standing never lets the call return. */
static void paced_handler(int sig) {
    int inside = paced_inside;
    atomic_fetch_add(&paced_landed_count, 1);
    if (inside) atomic_fetch_add(&paced_inside_count, 1);
    (void)paced_down(DEEP_FRAMES, sig);
    atomic_fetch_add(&paced_returned_count, 1);
}

/* The handler, installed for SIGUSR1 by a raw system call: 0, or -1 where
 * the system refused. */
static inline int32_t paced_install(void (*called)(int32_t)) {
    paced_called = called;
    return raw_install(SIGUSR1, paced_handler) == 0 ? 0 : -1;
}

static double paced_seconds_since(const struct timespec *from) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (double)(now.tv_sec - from->tv_sec) + (double)(now.tv_nsec - from->tv_nsec) / 1e9;
}

/* Waits until `*count` passes `seen`: 1, or 0 where `PACED_WAIT_SECONDS`
 * passed first. */
static int paced_wait_past(atomic_long *count, long seen) {
    struct timespec began;
    clock_gettime(CLOCK_MONOTONIC, &began);
    while (atomic_load(count) <= seen) {
        sched_yield();
        if (paced_seconds_since(&began) >= PACED_WAIT_SECONDS) return 0;
    }
    return 1;
}

/* A handler that never came back: `main` is stuck inside it, so the words
 * are this thread's, and so is the end. */
static _Noreturn void paced_never_back(void) {
    char line[256];
    int n = snprintf(line, sizeof line,
                     "%ld sends landed, %ld of them while main stood inside a call into " PACED_GUARD
                     ", and the last handler never came back in %d seconds: nothing stopped it\n",
                     atomic_load(&paced_landed_count), atomic_load(&paced_inside_count), PACED_WAIT_SECONDS);
    if (n > 0) (void)write(1, line, (size_t)n < sizeof line ? (size_t)n : sizeof line - 1);
    _exit(3);
}

static void *paced_send(void *unused) {
    (void)unused;
    while (!atomic_load(&paced_go)) sched_yield();
    struct timespec began;
    clock_gettime(CLOCK_MONOTONIC, &began);
    uint64_t gap = (uint64_t)(uintptr_t)&began ^ (uint64_t)began.tv_nsec;
    while (paced_seconds_since(&began) < PACED_SECONDS && atomic_load(&paced_inside_count) < PACED_ENOUGH) {
        long landed = atomic_load(&paced_landed_count);
        long returned = atomic_load(&paced_returned_count);
        if (pthread_kill(paced_target, SIGUSR1) != 0) break;
        atomic_fetch_add(&paced_sent_count, 1);
        if (!paced_wait_past(&paced_landed_count, landed)) {
            paced_lost = 1;
            break;
        }
        if (!paced_wait_past(&paced_returned_count, returned)) paced_never_back();
        gap = gap * UINT64_C(6364136223846793005) + UINT64_C(1442695040888963407);
        for (volatile uint64_t spin = gap >> 52; spin > 0; spin -= 1) {
        }
    }
    atomic_store(&paced_done, 1);
    return 0;
}

/* 1 once the sender is aimed at the calling thread and let go; 0 where it
 * could not be started. Reads first whether that thread holds SIGUSR1. */
static inline int paced_start(void) {
    sigset_t usr1;
    sigset_t was;
    pthread_sigmask(SIG_BLOCK, NULL, &was);
    paced_held_at_start = sigismember(&was, SIGUSR1) == 1;
    paced_target = pthread_self();
    sigemptyset(&usr1);
    sigaddset(&usr1, SIGUSR1);
    pthread_sigmask(SIG_BLOCK, &usr1, &was);
    pthread_t sender;
    int made = pthread_create(&sender, NULL, paced_send, NULL);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    if (made != 0) return 0;
    pthread_detach(sender);
    atomic_store(&paced_go, 1);
    return 1;
}

/* `main`'s loop: the guarded call under the mark, until the sender is done.
 * 1, or 0 where the sender could not be started. */
static inline int64_t paced_run(void) {
    if (!paced_start()) return 0;
    while (!atomic_load(&paced_done)) {
        PACED_TOUCH();
    }
    return 1;
}

/* What the case's `main` prints its words from. */
static inline int64_t paced_sent(void) { return (int64_t)atomic_load(&paced_sent_count); }
static inline int64_t paced_landed(void) { return (int64_t)atomic_load(&paced_landed_count); }
static inline int64_t paced_landed_inside(void) { return (int64_t)atomic_load(&paced_inside_count); }
static inline int64_t paced_held(void) { return (int64_t)paced_held_at_start; }
static inline int64_t paced_lost_one(void) { return (int64_t)paced_lost; }
