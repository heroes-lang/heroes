/* Defect 2919, lane r264 (panel 264's R5, route A's repair): a watchdog on an
 * alternate stack (`alt` 1) or the thread's own (`alt` 0) cuts a loop of
 * arithmetic the function that saved the point runs itself, with no call
 * between, so the stack pointer the signal interrupts lies at, or a few bytes
 * below, the one the save keeps; the handler `siglongjmp`s back to that save,
 * into the call the signal interrupted (an end by panel 262's R1); then the
 * program's function is called, which MUST RUN. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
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

typedef int64_t (*wm_cb_t)(int64_t);
static sigjmp_buf wm_jb;
static volatile sig_atomic_t wm_in;
static volatile uint64_t wm_acc;

static void wm_handler(int sig) {
    (void)sig;
    if (wm_in) siglongjmp(wm_jb, 1);
}

static inline int64_t wm_run(int32_t alt, wm_cb_t cb) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = wm_handler;
    sigemptyset(&sa.sa_mask);
    if (alt) {
        size_t size = (size_t)256 << 10;
        void *a = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
        if (a == MAP_FAILED) return -2;
        stack_t ss = {.ss_sp = a, .ss_size = size, .ss_flags = 0};
        if (sigaltstack(&ss, NULL) != 0) return -2;
        sa.sa_flags = SA_ONSTACK;
    }
    if (sigaction(SIGALRM, &sa, NULL) != 0) return -2;
    int64_t cuts = 0, got = 0;
    for (int round = 0; round < 3; round += 1) {
        if (sigsetjmp(wm_jb, 1) == 0) {
            struct itimerval it;
            memset(&it, 0, sizeof it);
            it.it_value.tv_usec = 20000;
            setitimer(ITIMER_REAL, &it, NULL);
            wm_in = 1;
            uint64_t x = 1;
            for (;;) x = x * 6364136223846793005u + 1442695040888963407u, wm_acc = x;
        }
        wm_in = 0;
        cuts += 1;
        got += cb(round);
    }
    return cuts * 1000 + got;
}
