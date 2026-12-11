/* Defect 3252: C's own recursion, under a callback, runs past a stack C made
 * for a coroutine of its own. On Windows a fibre from `CreateFiberEx`, 64 KiB
 * committed and 256 KiB reserved, which the runtime asked no stack guarantee
 * of, so a vectored handler has about a page there; on POSIX a stack of
 * 256 KiB `mmap`'d with a page of no access below it, run by `makecontext`
 * (defect 2870's shape). `fr_run` switches to it and calls `cb(n)` there, and
 * hands back what it answered; the callback calls `fr_down(n)`, C recursing n
 * levels with 64 bytes of locals each, deep enough to run past the stack at
 * every build. No handler of C's own is installed.
 * Portable: Darwin (`_XOPEN_SOURCE`), glibc (`_GNU_SOURCE`) and Windows. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_WIN32) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#include <string.h>
#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>
#endif

typedef int64_t (*fr_cb)(int64_t);
#define FR_STACK ((size_t)256 << 10)
static fr_cb fr_fn;
static int64_t fr_arg, fr_out;

__attribute__((noinline)) static int64_t fr_down_(int64_t n) {
    volatile char room[64];
    memset((char *)room, (int)(n & 0x7f), sizeof room);
    if (n == 0) return room[0];
    return fr_down_(n - 1) + room[n & 63];
}

static inline int64_t fr_down(int64_t n) { return fr_down_(n); }

#if defined(_WIN32)
static void *fr_home, *fr_fibre;

static VOID CALLBACK fr_entry(PVOID unused) {
    (void)unused;
    fr_out = fr_fn(fr_arg);
    SwitchToFiber(fr_home);
}

static inline int64_t fr_run(fr_cb cb, int64_t n) {
    fr_fn = cb;
    fr_arg = n;
    fr_home = ConvertThreadToFiber(NULL);
    if (fr_home == NULL) return -1;
    fr_fibre = CreateFiberEx((SIZE_T)64 << 10, FR_STACK, 0, fr_entry, NULL);
    if (fr_fibre == NULL) return -2;
    SwitchToFiber(fr_fibre);
    DeleteFiber(fr_fibre);
    ConvertFiberToThread();
    return fr_out;
}
#else
static ucontext_t fr_home, fr_co;

static void fr_entry(void) { fr_out = fr_fn(fr_arg); }

static inline int64_t fr_run(fr_cb cb, int64_t n) {
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    char *map = mmap(NULL, FR_STACK + page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (map == MAP_FAILED) return -2;
    if (mprotect(map, page, PROT_NONE) != 0) return -3;
    fr_fn = cb;
    fr_arg = n;
    if (getcontext(&fr_co) != 0) return -4;
    fr_co.uc_stack.ss_sp = map + page;
    fr_co.uc_stack.ss_size = FR_STACK;
    fr_co.uc_link = &fr_home;
    makecontext(&fr_co, fr_entry, 0);
    if (swapcontext(&fr_home, &fr_co) != 0) return -5;
    return fr_out;
}
#endif
