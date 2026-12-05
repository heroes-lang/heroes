/* Defect 3153: the program's own C for its case. A handler installed by a
 * raw system call (`fixedbugs-2522-a-raw-install.h`), which no route of the
 * runtime sees begin, so only the allocator's guard stands there (panel
 * 247's R2), calls a Heroes function that drops an array while `main`'s
 * thread stands inside a drop that hands an array to the runtime's drop list.
 *
 * WHERE `MAIN` STANDS. `main`'s thread runs `dropped_run`, which builds an
 * array of `DROPPED_HELD` elements through the runtime and drops it, again and
 * again: the drop drains the array (`runtime/parts/drop.c`), and each element
 * is released by this file's descriptor, whose `drop` gives back the inner
 * array the element holds by `hero_array_decref` under a mark of this file's
 * own (`dropped_inside`). With the drain standing, that call hands the inner
 * array to the drop list and returns, so the mark holds the list's push and
 * no call into the allocator: every allocation and every `free` of the cycle
 * runs outside it. A witness that reads the world, where `main` is, never the
 * runtime's own flag.
 *
 * THE HANDLER calls the Heroes function only while the mark stands, through
 * DEEP_FRAMES frames of its own, more than the thunk's walk reads, and
 * returns at once elsewhere, so a send that meets the allocator outside the
 * mark is no outcome of this case. It counts before it calls, since a guard
 * standing never lets the call return.
 *
 * THE SENDER, as `fixedbugs-2522-a-sender-paced-into-a-guard.h` paces its
 * own (defect 3147 says why): one SIGUSR1 at a time, sent after the last
 * handler has begun and returned and a gap of a pseudo-random length; it stops
 * after `DROPPED_SECONDS`, after `DROPPED_ENOUGH` sends inside the mark, after
 * one send not delivered or one handler not back within
 * `DROPPED_WAIT_SECONDS`, or when `main` asks it to. The thread sending holds
 * SIGUSR1 itself, so it never runs the handler.
 *
 * THE COUNT. Before the sender starts, `main` reads the runtime's live-block
 * count (`hero_runtime_live`), and after each drop it reads it again: a block
 * the handler dropped and the drain gave back leaves it where it was, so a
 * count above it is a block given back by nobody, and `main` stops the sender
 * and says how many. With the guard over the drop list's push, the first send
 * that lands inside it stops the program by name instead.
 *
 * POSIX's signals and threads, and the raw system call's `sys/syscall.h`: the
 * Windows target's C refuses this file, and the case is on
 * `tests/harness/platform_skips.hero`'s list. Included by the program's own
 * headers; POSIX's, whose includers ask `unistd.h` first. */
#include <unistd.h>
#include "fixedbugs-2522-a-raw-install.h"
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define DEEP_FRAMES 24
#define DROPPED_HELD 16
#define DROPPED_SECONDS 20
#define DROPPED_WAIT_SECONDS 5
#define DROPPED_ENOUGH 256

static pthread_t dropped_target;
static void (*dropped_called)(int32_t) = NULL;
static volatile int dropped_depth_seen = 0;
/* `main`'s mark: 1 from just before an element's release hands its inner
 * array to the drop list to just after, read by the handler on `main`'s
 * thread. */
static volatile sig_atomic_t dropped_inside = 0;
static atomic_long dropped_sent_count = 0;
static atomic_long dropped_landed_count = 0;
static atomic_long dropped_inside_count = 0;
static atomic_long dropped_returned_count = 0;
static atomic_int dropped_go = 0;
static atomic_int dropped_stop_asked = 0;
static atomic_int dropped_done = 0;
static int dropped_held_at_start = 0;
static int64_t dropped_lost_count = 0;

/* The element: one inner array, held. Its copy takes a reference, its drop
 * gives one back under the mark; it is never compared or hashed. */
static void dropped_copy(void *dst, const void *src) {
    HeroArrayHeader *held = *(HeroArrayHeader *const *)src;
    hero_array_incref(held);
    memcpy(dst, &held, sizeof held);
}

static void dropped_drop(void *elem) {
    HeroArrayHeader *held;
    memcpy(&held, elem, sizeof held);
    dropped_inside = 1;
    atomic_signal_fence(memory_order_seq_cst);
    hero_array_decref(held);
    atomic_signal_fence(memory_order_seq_cst);
    dropped_inside = 0;
}

static bool dropped_eq(const void *a, const void *b) { return memcmp(a, b, sizeof(HeroArrayHeader *)) == 0; }

static uint64_t dropped_hash(const void *elem) {
    (void)elem;
    return 0;
}

static const HeroDesc dropped_desc = {sizeof(HeroArrayHeader *), dropped_copy, dropped_drop, dropped_eq,
                                      dropped_hash};

__attribute__((noinline, disable_tail_calls)) static int dropped_down(int left, int sig) {
    if (left == 0) {
        dropped_called((int32_t)sig);
        return 0;
    }
    int below = dropped_down(left - 1, sig);
    dropped_depth_seen = left;
    return below + 1;
}

static void dropped_handler(int sig) {
    int inside = dropped_inside;
    atomic_fetch_add(&dropped_landed_count, 1);
    if (inside) {
        atomic_fetch_add(&dropped_inside_count, 1);
        (void)dropped_down(DEEP_FRAMES, sig);
    }
    atomic_fetch_add(&dropped_returned_count, 1);
}

/* The handler, installed for SIGUSR1 by a raw system call: 0, or -1 where
 * the system refused. */
static inline int32_t dropped_install(void (*called)(int32_t)) {
    dropped_called = called;
    return raw_install(SIGUSR1, dropped_handler) == 0 ? 0 : -1;
}

static double dropped_seconds_since(const struct timespec *from) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (double)(now.tv_sec - from->tv_sec) + (double)(now.tv_nsec - from->tv_nsec) / 1e9;
}

/* Waits until `*count` passes `seen`: 1, or 0 where `DROPPED_WAIT_SECONDS`
 * passed first. */
static int dropped_wait_past(atomic_long *count, long seen) {
    struct timespec began;
    clock_gettime(CLOCK_MONOTONIC, &began);
    while (atomic_load(count) <= seen) {
        sched_yield();
        if (dropped_seconds_since(&began) >= DROPPED_WAIT_SECONDS) return 0;
    }
    return 1;
}

/* A handler that never came back: `main` is stuck inside it, so the words
 * are this thread's, and so is the end. */
static _Noreturn void dropped_never_back(void) {
    char line[256];
    int n = snprintf(line, sizeof line,
                     "%ld sends landed, %ld of them while main stood inside a drop that hands an array to the drop "
                     "list, and the last handler never came back in %d seconds: nothing stopped it\n",
                     atomic_load(&dropped_landed_count), atomic_load(&dropped_inside_count), DROPPED_WAIT_SECONDS);
    if (n > 0) (void)write(1, line, (size_t)n < sizeof line ? (size_t)n : sizeof line - 1);
    _exit(3);
}

static void *dropped_send(void *unused) {
    (void)unused;
    while (!atomic_load(&dropped_go)) sched_yield();
    struct timespec began;
    clock_gettime(CLOCK_MONOTONIC, &began);
    uint64_t gap = (uint64_t)(uintptr_t)&began ^ (uint64_t)began.tv_nsec;
    while (dropped_seconds_since(&began) < DROPPED_SECONDS && atomic_load(&dropped_inside_count) < DROPPED_ENOUGH &&
           !atomic_load(&dropped_stop_asked)) {
        long landed = atomic_load(&dropped_landed_count);
        long returned = atomic_load(&dropped_returned_count);
        if (pthread_kill(dropped_target, SIGUSR1) != 0) break;
        atomic_fetch_add(&dropped_sent_count, 1);
        if (!dropped_wait_past(&dropped_landed_count, landed)) break;
        if (!dropped_wait_past(&dropped_returned_count, returned)) dropped_never_back();
        gap = gap * UINT64_C(6364136223846793005) + UINT64_C(1442695040888963407);
        for (volatile uint64_t spin = gap >> 52; spin > 0; spin -= 1) {
        }
    }
    atomic_store(&dropped_done, 1);
    return 0;
}

/* 1 once the sender is aimed at the calling thread and let go; 0 where it
 * could not be started. Reads first whether that thread holds SIGUSR1. */
static inline int dropped_start(void) {
    sigset_t usr1;
    sigset_t was;
    pthread_sigmask(SIG_BLOCK, NULL, &was);
    dropped_held_at_start = sigismember(&was, SIGUSR1) == 1;
    dropped_target = pthread_self();
    sigemptyset(&usr1);
    sigaddset(&usr1, SIGUSR1);
    pthread_sigmask(SIG_BLOCK, &usr1, &was);
    pthread_t sender;
    int made = pthread_create(&sender, NULL, dropped_send, NULL);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    if (made != 0) return 0;
    pthread_detach(sender);
    atomic_store(&dropped_go, 1);
    return 1;
}

/* One cycle: an array of `DROPPED_HELD` elements built, each holding an inner
 * array of one number, and dropped, the drain releasing every element under
 * the mark. */
static void dropped_cycle(void) {
    HeroArrayHeader *outer = hero_array_new(&dropped_desc, DROPPED_HELD);
    for (int k = 0; k < DROPPED_HELD; k += 1) {
        int64_t n = k;
        HeroArrayHeader *inner = hero_array_new(&hero_desc_int, 1);
        hero_array_push_owned(&inner, &n);
        hero_array_push_owned(&outer, &inner);
        hero_array_decref(inner);
    }
    hero_array_decref(outer);
}

/* `main`'s loop: cycles until the sender is done, the live count read after
 * each, and the sender asked to stop at the first count above the one read
 * before it started. 1, or 0 where the sender could not be started. */
static inline int64_t dropped_run(void) {
    int64_t before = hero_runtime_live();
    if (!dropped_start()) return 0;
    while (!atomic_load(&dropped_done)) {
        dropped_cycle();
        int64_t now = hero_runtime_live();
        if (now != before && dropped_lost_count == 0) {
            dropped_lost_count = now - before;
            atomic_store(&dropped_stop_asked, 1);
        }
    }
    return 1;
}

/* What the case's `main` prints its words from. */
static inline int64_t dropped_sent(void) { return (int64_t)atomic_load(&dropped_sent_count); }
static inline int64_t dropped_landed(void) { return (int64_t)atomic_load(&dropped_landed_count); }
static inline int64_t dropped_landed_inside(void) { return (int64_t)atomic_load(&dropped_inside_count); }
static inline int64_t dropped_lost(void) { return dropped_lost_count; }
static inline int64_t dropped_held(void) { return (int64_t)dropped_held_at_start; }
