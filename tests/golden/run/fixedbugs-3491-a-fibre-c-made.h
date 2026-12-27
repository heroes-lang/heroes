/* fixedbugs-3491-a-fibre-c-made.h: the room a stack C made keeps for its end to
 * be told, asked of the system itself (defect 3491).
 *
 * On Windows the system writes its record of an exception on the stack that
 * raised it, before any handler runs: 3,440 bytes at the most on a machine
 * without AMX and 11,648 with it, of the 12,288 a stack nobody asked a guarantee
 * for is left. Whether a stack keeps room for it is the guarantee the system
 * answers, `SetThreadStackGuarantee` asked with 0, held here to the size of a
 * context on this machine and a page beside it, for the rest of the record,
 * the walk to a handler and the handler: a stack that keeps none is told so
 * on every Windows machine, where one run out showed it on a processor with
 * AMX alone.
 *
 * `fm_lacks()` is how many bytes of it the running stack lacks, and `fm_on` runs
 * `cb(n)` on a stack C made: a fibre of 256 KiB, one of 64 KiB that C has used to
 * within `left` bytes of its end, or a block C allocated and named as the
 * stack by hand. `fm_through` calls `cb(n)` where C stands. On POSIX, whose
 * handler has a stack of its own, nothing is lacked and every one of them does.
 * Portable: every system the compiler builds for. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef int64_t (*fm_cb)(int64_t);

static __attribute__((noinline)) int64_t fm_through(fm_cb cb, int64_t n) {
    volatile int64_t kept = n;
    int64_t answer = cb(n);
    return answer + kept - n;
}

#if defined(_WIN32)
#include <windows.h>
#include <malloc.h>

/* What a stack must keep: this machine's context, every state the system has
 * enabled in it, and a page. */
static __attribute__((noinline)) int64_t fm_owed(void) {
    PCONTEXT none = NULL;
    DWORD length = 0;
    (void)InitializeContext(NULL, CONTEXT_ALL | CONTEXT_XSTATE, &none, &length);
    return length < sizeof(CONTEXT) ? -1 : (int64_t)length + 4096;
}

static __attribute__((noinline)) int64_t fm_lacks(void) {
    ULONG kept = 0;
    int64_t owed = fm_owed();
    if (owed < 0 || !SetThreadStackGuarantee(&kept)) return -1;
    return (int64_t)kept >= owed ? 0 : owed - (int64_t)kept;
}

typedef struct {
    fm_cb cb;
    int64_t n;
    int64_t left; /* 0, or how far above its end the fibre calls back */
    int64_t answer;
    void *home;
} FmRun;

/* Not instrumented by ASan, which on Windows takes a fault for each page of
 * its shadow it first touches, its record on the stack it was taken on: near a
 * fibre's end that alone ran it out (the box, `--sanitize`, the runtime before
 * this defect's repair and since alike). */
#define FM_BARE __attribute__((noinline, no_sanitize("address")))

/* Called with the stack pointer moved down to `left` bytes above the fibre's
 * end; every byte of its own frame read again once the callback has returned. */
static FM_BARE void fm_call(FmRun *r) {
    volatile unsigned char kept[256];
    for (int i = 0; i < 256; i += 1) kept[i] = (unsigned char)(i * 7);
    int64_t answer = r->cb(r->n);
    for (int i = 0; i < 256; i += 1) {
        if (kept[i] != (unsigned char)(i * 7)) answer = -2;
    }
    r->answer = answer;
}

static FM_BARE void fm_deep(FmRun *r) {
    ULONG_PTR low = 0, high = 0;
    GetCurrentThreadStackLimits(&low, &high);
    char here;
    int64_t down = (int64_t)((ULONG_PTR)&here - low) - r->left;
    if (down > 0) {
        volatile char *room = _alloca((size_t)down);
        room[0] = 1;
    }
    fm_call(r);
}

static FM_BARE VOID CALLBACK fm_entry(PVOID at) {
    FmRun *r = (FmRun *)at;
    if (r->left == 0) fm_call(r);
    else fm_deep(r);
    SwitchToFiber(r->home);
}

/* From a thread, or from another fibre, which it comes back to. */
static __attribute__((noinline)) int64_t fm_on(fm_cb cb, int64_t n, int64_t left) {
    FmRun run = {cb, n, left, -1, NULL};
    BOOL mine = !IsThreadAFiber();
    run.home = mine ? ConvertThreadToFiber(NULL) : GetCurrentFiber();
    if (run.home == NULL) return -3;
    void *fibre = left == 0 ? CreateFiberEx((SIZE_T)64 << 10, (SIZE_T)256 << 10, 0, fm_entry, &run)
                            : CreateFiberEx((SIZE_T)4 << 10, (SIZE_T)64 << 10, 0, fm_entry, &run);
    if (fibre == NULL) return -4;
    SwitchToFiber(fibre);
    DeleteFiber(fibre);
    if (mine) ConvertFiberToThread();
    return run.answer;
}

#if defined(__x86_64__)
/* `f(arg)` with the stack pointer at `top`, and the thread's block naming
 * `[low, top)`, its lowest byte the limit and the reservation's alike, as a
 * program that switches stacks by hand may name memory of its own. */
void fm_switch(void *arg, void *top, void *low, void (*f)(void *));
__asm__(".text\n.p2align 4\n.globl fm_switch\nfm_switch:\n"
        ".seh_proc fm_switch\n"
        "pushq %rbx\n.seh_pushreg %rbx\n"
        "pushq %gs:0x8\n.seh_stackalloc 8\n"
        "pushq %gs:0x10\n.seh_stackalloc 8\n"
        "pushq %gs:0x1478\n.seh_stackalloc 8\n"
        "movq %rsp, %rbx\n.seh_setframe %rbx, 0\n"
        ".seh_endprologue\n"
        "movq %rdx, %gs:0x8\n"
        "movq %r8, %gs:0x10\n"
        "movq %r8, %gs:0x1478\n"
        "leaq -32(%rdx), %rsp\n"
        "callq *%r9\n"
        "leaq 0(%rbx), %rsp\n"
        "popq %gs:0x1478\n"
        "popq %gs:0x10\n"
        "popq %gs:0x8\n"
        "popq %rbx\n"
        "retq\n"
        ".seh_endproc\n");
static void fm_in_block(void *at) { fm_call((FmRun *)at); }

/* Called on a fibre, whose guarantee is none: `cb(n)` on a block of 256 KiB of
 * C's, every byte of the block written again afterwards and read. */
static __attribute__((noinline)) int64_t fm_in_a_block(fm_cb cb, int64_t n) {
    size_t size = (size_t)256 << 10;
    char *block = malloc(size);
    if (block == NULL) return -5;
    memset(block, 1, size);
    FmRun run = {cb, n, 0, -1, NULL};
    uintptr_t top = ((uintptr_t)block + size) & ~(uintptr_t)15;
    fm_switch(&run, (void *)top, block, fm_in_block);
    memset(block, 3, size);
    int64_t threes = 0;
    for (size_t i = 0; i < size; i += 4096) threes += block[i];
    free(block);
    return threes == 192 ? run.answer : -6;
}

static __attribute__((noinline)) VOID CALLBACK fm_block_entry(PVOID at) {
    FmRun *r = (FmRun *)at;
    r->answer = fm_in_a_block(r->cb, r->n);
    SwitchToFiber(r->home);
}

static __attribute__((noinline)) int64_t fm_on_a_block(fm_cb cb, int64_t n) {
    FmRun run = {cb, n, 0, -1, ConvertThreadToFiber(NULL)};
    if (run.home == NULL) return -3;
    void *fibre = CreateFiberEx((SIZE_T)64 << 10, (SIZE_T)256 << 10, 0, fm_block_entry, &run);
    if (fibre == NULL) return -4;
    SwitchToFiber(fibre);
    DeleteFiber(fibre);
    ConvertFiberToThread();
    return run.answer;
}
#else
static int64_t fm_on_a_block(fm_cb cb, int64_t n) { return cb(n); }
#endif
#else
static int64_t fm_lacks(void) { return 0; }
static int64_t fm_on(fm_cb cb, int64_t n, int64_t left) { return left < 0 ? -1 : cb(n); }
static int64_t fm_on_a_block(fm_cb cb, int64_t n) { return cb(n); }
#endif
