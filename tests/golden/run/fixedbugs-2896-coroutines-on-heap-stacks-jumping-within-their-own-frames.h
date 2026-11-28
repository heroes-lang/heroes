/* Defect 2896 (lane sig4): coroutines on heap stacks whose own C leaves
 * frames holding arrays by every jump of the setjmp family, each back to a
 * save point of its own, and frames of another layout then run where they
 * stood; the coroutine then leaves its stack as `run` asks: through
 * `uc_link` (0), by a `swapcontext` back and forth (1), by a `setcontext` to
 * the runner for good (2), or by ending the program on its own stack (3).
 * Back on the thread's own stack the runner jumps within its own frames too.
 * Every jump here is the program's own, compiled with clang's
 * AddressSanitizer under `--sanitize`, which asks the sanitizer before each
 * to clear the stack's shadow (`__asan_handle_no_return`). Correct: under
 * `--sanitize` nothing may be written on stderr, neither the sanitizer's
 * warning that it ignored that call on a stack it does not know nor a report
 * from the redzones of a frame that is gone, nor LeakSanitizer's on Linux.
 * Every block allocated stays reachable from a static. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>

typedef int64_t (*hs_cb_t)(int64_t);
static hs_cb_t hs_cb;
static jmp_buf hs_env;
static sigjmp_buf hs_senv;
static ucontext_t hs_main, hs_co;
static void *hs_kept[4];
static volatile int64_t hs_got;
static int hs_leave;

__attribute__((noinline)) static int64_t hs_deep(int n, int how) {
    volatile char a[40];
    volatile int64_t b[3];
    for (int i = 0; i < 40; i++) a[i] = (char)(n + i);
    b[0] = n;
    b[2] = a[39];
    if (n == 0) {
        if (how == 0) longjmp(hs_env, 1);
        if (how == 1) _longjmp(hs_env, 1);
        siglongjmp(hs_senv, 1);
    }
    int64_t r = hs_deep(n - 1, how);
    return r + a[5] + b[2];
}

__attribute__((noinline)) static int64_t hs_after(int n) {
    volatile char c[300];
    for (int i = 0; i < 300; i++) c[i] = (char)(i & 63);
    int64_t s = c[7] + c[299];
    if (n > 0) s += hs_after(n - 1);
    return s;
}

/* Three jumps on the stack this runs on, each followed by frames of another
 * layout where the left ones stood: 3 * 450 = 1350. */
static int64_t hs_jumps(void) {
    int64_t got = 0;
    if (setjmp(hs_env) == 0) hs_deep(8, 0);
    got += hs_after(8);
    if (_setjmp(hs_env) == 0) hs_deep(8, 1);
    got += hs_after(8);
    if (sigsetjmp(hs_senv, 1) == 0) hs_deep(8, 2);
    got += hs_after(8);
    return got;
}

static void hs_body(void) {
    hs_got = hs_jumps();
    if (hs_leave == 1) {
        swapcontext(&hs_co, &hs_main);
        hs_got += hs_jumps();
    }
    hs_got += hs_cb(hs_leave);
    if (hs_leave == 2) setcontext(&hs_main);
    if (hs_leave == 3) {
        printf("left on the coroutine's stack: %lld\n", (long long)hs_got);
        fflush(stdout);
        exit(0);
    }
}

/* The coroutine started on a heap stack, left as `leave` says, and the
 * runner's own jumps after it: what the coroutine got, plus 1350. */
static inline int64_t hs_run(int32_t leave, hs_cb_t cb) {
    hs_cb = cb;
    hs_leave = leave;
    hs_got = 0;
    volatile int entered = 0;
    void *stack = malloc((size_t)1 << 18);
    hs_kept[leave & 3] = stack;
    if (stack == NULL || getcontext(&hs_co) != 0) return -1;
    hs_co.uc_stack.ss_sp = stack;
    hs_co.uc_stack.ss_size = (size_t)1 << 18;
    hs_co.uc_link = &hs_main;
    makecontext(&hs_co, hs_body, 0);
    if (getcontext(&hs_main) != 0) return -1;
    if (entered == 0) {
        entered = 1;
        swapcontext(&hs_main, &hs_co);
        if (leave == 1) swapcontext(&hs_main, &hs_co);
    }
    return hs_got + hs_jumps();
}
