/* Defect 3044: a thread of the program's own C sends SIGPROF to the thread
 * that started it, `PC_SENDS` times, each send as soon as the handler has
 * counted the last, with no pause; the handler, installed with `SA_NODEFER`,
 * counts and notes how deep it stands, and the thread it interrupts only
 * waits for the last count. In C alone a send arrives after the handler's
 * last instruction, at its epilogue or past its return, and its handler stands
 * where the last one stood. POSIX's signals and threads, none of C11's (C11
 * 7.14 holds `signal` and `raise` alone, read): the Windows target's C
 * refuses this header, so the net builds the case nowhere there
 * (`tests/harness/platform_skips.hero`, `unbuildable_on_windows`). Nothing
 * here allocates or prints.
 *
 * HOW DEEP IS READ FROM THE FRAMES THEMSELVES, `__builtin_frame_address(0)`,
 * never from a local's address (lane b41-linuxci): where AddressSanitizer's
 * use-after-return detection is on, Linux's default and Darwin's where
 * `ASAN_OPTIONS` asks, an instrumented function's locals stand on the
 * sanitizer's fake stack, one region a frame size, and the distance between
 * the handler's local and `pc_run`'s was the distance between two regions:
 * 4097 KiB on the CI's Linux x86-64 leg at `--sanitize` (main at 089476783),
 * 2048 on this Mac with `detect_stack_use_after_return=1`, where no handler
 * nested. A frame's own address is the thread's stack under every sanitizer:
 * read so, the case reads 1 there and at -O0 and -O2, and a handler made to
 * nest on purpose, 300 deep, reads 374 KiB plain and 375 under the fake
 * stack (lane b41-linuxci's control, 2026-12-05). */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <string.h>

#define PC_SENDS 100000
#define PC_DEEPEST_KIB 64
static atomic_long pc_count = 0;
static pthread_t pc_target;
static _Atomic uintptr_t pc_low = UINTPTR_MAX;

static void pc_counted(int sig) {
    (void)sig;
    uintptr_t a = (uintptr_t)__builtin_frame_address(0);
    uintptr_t was = atomic_load(&pc_low);
    while (a < was && !atomic_compare_exchange_weak(&pc_low, &was, a)) {
    }
    atomic_fetch_add(&pc_count, 1);
}

/* One send at a time: the next one waits until this one was counted, so no
 * two are ever pending at once and none merges with another. */
static void *pc_send(void *unused) {
    (void)unused;
    for (long sent = 0; sent < PC_SENDS; sent += 1) {
        long seen = atomic_load(&pc_count);
        if (pthread_kill(pc_target, SIGPROF) != 0) return 0;
        while (atomic_load(&pc_count) == seen) {
        }
    }
    return 0;
}

/* 1 where every send was counted and the handler never stood more than
 * `PC_DEEPEST_KIB` KiB below this function's frame; else how many KiB it
 * stood there, 0 where a send was not counted, or -1 where the handler or
 * the sender could not be had. */
static inline int64_t pc_run(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = pc_counted;
    sa.sa_flags = SA_NODEFER;
    if (sigaction(SIGPROF, &sa, NULL) != 0) return -1;
    pc_target = pthread_self();
    uintptr_t from = (uintptr_t)__builtin_frame_address(0);
    sigset_t prof, was;
    sigemptyset(&prof);
    sigaddset(&prof, SIGPROF);
    pthread_sigmask(SIG_BLOCK, &prof, &was);
    pthread_t sender;
    int made = pthread_create(&sender, NULL, pc_send, NULL);
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    if (made != 0) return -1;
    while (atomic_load(&pc_count) < PC_SENDS) {
    }
    pthread_join(sender, NULL);
    if (atomic_load(&pc_count) != PC_SENDS) return 0;
    uintptr_t low = atomic_load(&pc_low);
    int64_t kib = low == UINTPTR_MAX || low > from ? 0 : (int64_t)((from - low) >> 10);
    return kib < PC_DEEPEST_KIB ? 1 : kib;
}
