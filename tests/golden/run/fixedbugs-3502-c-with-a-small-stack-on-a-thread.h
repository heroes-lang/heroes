/* fixedbugs-3502-c-with-a-small-stack-on-a-thread.h: C calls a function of the program's on a stack of 128 KiB of its
 * own (defect 3502). On POSIX a coroutine at the top of a block of 8 MiB, whose other bytes are C's too and marked, so
 * what the call wrote below its stack is counted; on Windows a fibre, whose end the system guards, so a call that runs
 * past it is told as a stack exhausted. Calls may nest, and run on any thread. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define F3502_STACK ((size_t)128 << 10)
typedef struct F3502Co {
    void *caller, *sp;
    int64_t (*call)(int64_t);
    int64_t n, answer;
} F3502Co;
#if defined(_WIN32)
#include <windows.h>
static VOID CALLBACK f3502_entry(PVOID at) {
    F3502Co *me = at;
    me->answer = me->call(me->n);
    for (;;) SwitchToFiber(me->caller);
}
/* What `call(n)` answers, called on a stack of C's own. */
static __attribute__((noinline)) int64_t f3502_run(int64_t (*call)(int64_t), int64_t n) {
    BOOL first = !IsThreadAFiber();
    F3502Co me = {.caller = first ? ConvertThreadToFiber(NULL) : GetCurrentFiber(), .call = call, .n = n};
    me.sp = CreateFiberEx((size_t)64 << 10, F3502_STACK, 0, f3502_entry, &me);
    if (me.caller == NULL || me.sp == NULL) abort();
    SwitchToFiber(me.sp);
    DeleteFiber(me.sp);
    if (first) ConvertFiberToThread();
    return me.answer;
}
static int64_t f3502_written(void) { return 0; }
#else
#include "fixedbugs-coroutines-switched-by-a-librarys-own-switch-on-stacks-carved-from-the-threads-own.h"
#define F3502_BLOCK ((size_t)8 << 20)
static _Thread_local F3502Co *f3502_now;
static _Thread_local int64_t f3502_wrote;
static void f3502_entry(int64_t k) {
    F3502Co *me = f3502_now;
    (void)k;
    me->answer = me->call(me->n);
    for (;;) ow_swap(&me->sp, me->caller);
}
/* What `call(n)` answers, called on a stack of C's own; `f3502_written` adds up the bytes it wrote below that. */
static __attribute__((noinline)) int64_t f3502_run(int64_t (*call)(int64_t), int64_t n) {
    unsigned char *block = malloc(F3502_BLOCK);
    if (block == NULL) abort();
    memset(block, 0x5a, F3502_BLOCK);
    uint64_t *frame = (uint64_t *)(void *)((((uintptr_t)block + F3502_BLOCK) & ~(uintptr_t)15) - OW_FRAME);
    memset(frame, 0, OW_FRAME);
    ow_prime(frame, 0, f3502_entry);
    F3502Co me = {.sp = frame, .call = call, .n = n};
    F3502Co *before = f3502_now;
    f3502_now = &me;
    ow_swap(&me.caller, me.sp);
    f3502_now = before;
    for (size_t i = 0; i < F3502_BLOCK - F3502_STACK; i++) f3502_wrote += block[i] != 0x5a;
    free(block);
    return me.answer;
}
/* How many bytes this thread's calls wrote below their stacks since it was last asked. */
static int64_t f3502_written(void) {
    int64_t n = f3502_wrote;
    f3502_wrote = 0;
    return n;
}
#endif
