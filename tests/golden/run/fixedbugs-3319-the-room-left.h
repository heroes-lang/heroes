/* Defect 3319: a stack run out, told with a kibibyte of it left to the
 * handler. On Windows the runtime's vectored handler is entered on the stack
 * that ran out, below the record the system pushed there, and its telling
 * needed 2,015 bytes of what the system leaves below the last guard page of a
 * stack nobody asked a guarantee of (measured on the box with defect 3252's
 * fibre at -O0); on the CI's runner the process ended 0xC0000005 with
 * nothing said, as a handler run past its room ends on the box. How much the
 * system leaves, and how large its record is, is the machine's, so this
 * header leaves the handler FR_ROOM bytes on any machine: C's own vectored
 * handler, first in line, takes the stack overflow on a fibre it made and
 * hands it on from deeper, by
 * `RaiseException`, so that the next handler is entered FR_ROOM bytes above
 * the stack's lowest committed byte. What a raise takes is measured first by
 * an exception of C's own raised the same way (FR_CALIBRATE), which the same
 * handler continues, on the thread's own stack before the fibre runs:
 * measured on the stack that had run out, as it was until 2026-12-25, it took
 * 4,880 bytes there before the header knew what was left, and with the first
 * record made 3,500 to 7,000 bytes larger on the box it ended the program
 * 0xC0000005 with nothing said, where the runtime's own way was still told
 * (defect 3491). Before it runs out the fibre says on stderr which processor
 * this is, the states the system enabled, the size of a context that holds
 * them and the guarantee the fibre has, so a red names its machine.
 * Where the fibre leaves C's handler too little room to
 * hand it on, it passes the overflow on where it stands, defect 3252's shape.
 * Neither that handler nor the function it raises from is instrumented by
 * ASan: instrumented, the handler, first in line, ended the program
 * 0xC0000005 with nothing said even where it handed nothing on (the box,
 * `--sanitize -O0`, 3 runs of 3), and not instrumented the runtime's line
 * was said, 3 of 3 at `--sanitize -O0` and at `--sanitize -O2`. What ends it
 * is the read through `ep`, and C alone ends the same way: an instrumented
 * handler that reads nothing and returns is told (defect 3339, 2026-12-25,
 * corrected here, where this said *even where it only returned*).
 * On POSIX the handler runs on the thread's alternate stack, so the half
 * below is defect 3252's: a stack of 256 KiB `mmap`'d with a page of no
 * access below it, run by `makecontext`. `fr_run` switches to the stack C
 * made and calls `cb(n)` there; the callback calls `fr_down(n)`, C recursing
 * n levels with 64 bytes of locals each, deep enough to run past the stack
 * at every build. Portable: Darwin (`_XOPEN_SOURCE`), glibc (`_GNU_SOURCE`)
 * and Windows. */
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
#include <intrin.h>
#include <stdio.h>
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

#if defined(_WIN32)
#define FR_ROOM ((uintptr_t)1024)
#define FR_CALIBRATE ((DWORD)0xE3319001UL)
static void *fr_home, *fr_fibre;
static volatile uintptr_t fr_entered; /* the stack pointer a vectored handler was entered on, the calibration's */
static volatile uintptr_t fr_pad;     /* the lowest byte `fr_raise_from` took, its last call */
static uintptr_t fr_cost;             /* from that byte down to where a handler is entered */
static volatile LONG fr_handed;       /* 1 once the overflow is handed on */

/* Raises `code` with the stack taken down to `at`, or where it stands for an
 * `at` of 0; nothing raised where the stack stands below `at` already. */
__attribute__((no_sanitize("address"))) __attribute__((noinline)) static void fr_raise_from(uintptr_t at, DWORD code) {
    volatile char *pad = __builtin_alloca(16);
    pad[0] = 0;
    if (at != 0) {
        if ((uintptr_t)pad <= at + 64) return;
        pad = __builtin_alloca((uintptr_t)pad - at);
        pad[0] = 0;
    }
    fr_pad = (uintptr_t)pad;
    RaiseException(code, 0, 0, NULL);
}

__attribute__((no_sanitize("address"))) static LONG CALLBACK fr_first(EXCEPTION_POINTERS *ep) {
    DWORD code = ep->ExceptionRecord->ExceptionCode;
    if (code == FR_CALIBRATE) {
        fr_entered = (uintptr_t)_AddressOfReturnAddress();
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (code != EXCEPTION_STACK_OVERFLOW || InterlockedExchange(&fr_handed, 1) != 0) return EXCEPTION_CONTINUE_SEARCH;
    uintptr_t lowest = (uintptr_t)((NT_TIB *)NtCurrentTeb())->StackLimit;
    fr_raise_from(lowest + FR_ROOM + fr_cost, EXCEPTION_STACK_OVERFLOW);
    return EXCEPTION_CONTINUE_SEARCH;
}

/* The machine, on stderr, in one line. */
static __attribute__((noinline)) void fr_say(void) {
    char name[49] = "a processor this header reads no name of";
#if defined(__x86_64__)
    int r[4];
    memset(name, 0, sizeof name);
    for (int i = 0; i < 3; i += 1) {
        __cpuid(r, (int)(0x80000002U + (unsigned)i));
        memcpy(name + 16 * i, r, 16);
    }
    for (int i = 47; i > 0 && (name[i] == ' ' || name[i] == 0); i -= 1) name[i] = 0;
#endif
    PCONTEXT none = NULL;
    DWORD length = 0;
    ULONG kept = 0;
    (void)InitializeContext(NULL, CONTEXT_ALL | CONTEXT_XSTATE, &none, &length);
    (void)SetThreadStackGuarantee(&kept);
    fprintf(stderr, "running out a fibre of C's on %s, states 0x%llx, a context of %lu bytes, a guarantee of %lu\n", name,
            (unsigned long long)GetEnabledXStateFeatures(), length, kept);
    fflush(stderr);
}

static inline int64_t fr_down(int64_t n) {
    fr_say();
    return fr_down_(n);
}

static VOID CALLBACK fr_entry(PVOID unused) {
    (void)unused;
    fr_out = fr_fn(fr_arg);
    SwitchToFiber(fr_home);
}

static inline int64_t fr_run(fr_cb cb, int64_t n) {
    fr_fn = cb;
    fr_arg = n;
    if (AddVectoredExceptionHandler(1, fr_first) == NULL) return -3;
    fr_raise_from(0, FR_CALIBRATE);
    fr_cost = fr_pad - fr_entered;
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
static inline int64_t fr_down(int64_t n) { return fr_down_(n); }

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
