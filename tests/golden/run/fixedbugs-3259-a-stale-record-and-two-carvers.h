/* Defect 3259, two more shapes beside it, where a word C chooses would read a
 * LIVE coroutine's range as gone, and a callback 20,000 deep in a coroutine
 * of 256 KiB would then be given the thread's room.
 *
 * `fz59_reused(cb, n)`: a helper carves 256 KiB of the thread's own stack and
 * runs two coroutines on the block, one after the other. The first writes,
 * low in its own frame, two words shaped as its outermost frame record (its
 * second word the return its function was called with, the runtime's own
 * trampoline) and returns, ending. The second leaves the block by
 * `swapcontext` with the frame register pointed at those stale words
 * (`fz59_swap_at`, assembly), saving into a context of its own; resumed
 * through that context, it writes over the stale words with its own frame and
 * calls `cb(n)`. A climb of the frame register from the switch that left the
 * block found the stale words as the coroutine's base, and the coroutine's
 * own frame written over them read the range as gone.
 *
 * `fz59_nested(cb, n)`: a helper carves block B, then calls a second helper
 * that carves block A below it. A coroutine on A switches into a coroutine on
 * B, saving into a context of its own; the coroutine on B calls `cb(1)`, then
 * switches back to A through that context, and the coroutine on A calls
 * `cb(n)`. While B runs, the thread's stack pointer stands above A's top, on
 * a block C chose, and A's carving helper stands suspended below A.
 *
 * Each returns what the last `cb` returned. POSIX on AArch64 and x86-64:
 * Darwin (`_XOPEN_SOURCE`) and glibc. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#define FZ59_SYM(s) "_" #s
#else
#if !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#define FZ59_SYM(s) #s
#endif
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <ucontext.h>

typedef int64_t (*fz59_cb)(int64_t);
#define FZ59_BLOCK ((size_t)256 << 10)
static ucontext_t fz59_home, fz59_made, fz59_saved, fz59_home_a, fz59_made_a, fz59_saved_a, fz59_made_b, fz59_saved_b;
static fz59_cb fz59_fn;
static int64_t fz59_n, fz59_got;
static volatile uintptr_t *fz59_stale;

/* `then(block)` called with the lowest byte of 256 KiB carved below this
 * frame; its answer returned. */
int64_t fz59_carve(int64_t (*then)(uintptr_t));
/* `swapcontext(from, to)` called with the frame register set to `fake`. */
int fz59_swap_at(ucontext_t *from, const ucontext_t *to, uintptr_t fake);

#if defined(__aarch64__)
__asm__(".text\n.p2align 2\n.globl " FZ59_SYM(fz59_carve) "\n" FZ59_SYM(fz59_carve) ":\n"
        "  .cfi_startproc\n"
        "  stp x29, x30, [sp, #-16]!\n  .cfi_def_cfa_offset 16\n  .cfi_offset w30, -8\n  .cfi_offset w29, -16\n"
        "  mov x9, x0\n"
        "  sub sp, sp, #64, lsl #12\n  .cfi_def_cfa_offset 262160\n"
        "  mov x0, sp\n  blr x9\n"
        "  add sp, sp, #64, lsl #12\n  .cfi_def_cfa_offset 16\n"
        "  ldp x29, x30, [sp], #16\n  .cfi_def_cfa_offset 0\n  .cfi_restore w30\n  .cfi_restore w29\n"
        "  ret\n  .cfi_endproc\n");
__asm__(".text\n.p2align 2\n.globl " FZ59_SYM(fz59_swap_at) "\n" FZ59_SYM(fz59_swap_at) ":\n"
        "  .cfi_startproc\n"
        "  stp x29, x30, [sp, #-16]!\n  .cfi_def_cfa_offset 16\n  .cfi_offset w30, -8\n  .cfi_offset w29, -16\n"
        "  mov x29, x2\n  bl " FZ59_SYM(swapcontext) "\n"
        "  ldp x29, x30, [sp], #16\n  .cfi_def_cfa_offset 0\n  .cfi_restore w30\n  .cfi_restore w29\n"
        "  ret\n  .cfi_endproc\n");
#elif defined(__x86_64__)
__asm__(".text\n.p2align 4\n.globl " FZ59_SYM(fz59_carve) "\n" FZ59_SYM(fz59_carve) ":\n"
        "  .cfi_startproc\n"
        "  pushq %rbp\n  .cfi_def_cfa_offset 16\n  .cfi_offset %rbp, -16\n"
        "  movq %rdi, %rax\n"
        "  subq $0x40000, %rsp\n  .cfi_def_cfa_offset 262160\n"
        "  movq %rsp, %rdi\n  call *%rax\n"
        "  addq $0x40000, %rsp\n  .cfi_def_cfa_offset 16\n"
        "  popq %rbp\n  .cfi_def_cfa_offset 8\n  .cfi_restore %rbp\n"
        "  ret\n  .cfi_endproc\n");
__asm__(".text\n.p2align 4\n.globl " FZ59_SYM(fz59_swap_at) "\n" FZ59_SYM(fz59_swap_at) ":\n"
        "  .cfi_startproc\n"
        "  pushq %rbp\n  .cfi_def_cfa_offset 16\n  .cfi_offset %rbp, -16\n"
        "  movq %rdx, %rbp\n  call " FZ59_SYM(swapcontext) "\n"
        "  popq %rbp\n  .cfi_def_cfa_offset 8\n  .cfi_restore %rbp\n"
        "  ret\n  .cfi_endproc\n");
#else
#error "defect 3259's helpers are AArch64's and x86-64's"
#endif

static int fz59_made_on(ucontext_t *uc, uintptr_t block, ucontext_t *link, void (*fn)(void)) {
    if (getcontext(uc) != 0) return -1;
    uc->uc_stack.ss_sp = (void *)block;
    uc->uc_stack.ss_size = FZ59_BLOCK;
    uc->uc_link = link;
    makecontext(uc, fn, 0);
    return 0;
}

/* The first coroutine on the reused block: two words low in its frame,
 * shaped as its outermost record, then its end. */
__attribute__((noinline)) static void fz59_first(void) {
    volatile uintptr_t deep[128] __attribute__((aligned(16)));
    deep[0] = 0;
    deep[1] = (uintptr_t)__builtin_return_address(0);
    fz59_stale = deep;
}

/* The second: it leaves naming the stale words, and once resumed writes over
 * them with its own frame and calls back. */
__attribute__((noinline)) static void fz59_second(void) {
    volatile unsigned char pad[8192];
    pad[0] = 1;
    fz59_swap_at(&fz59_saved, &fz59_home, (uintptr_t)fz59_stale);
    for (size_t i = 0; i < sizeof pad; i += 1) pad[i] = 0x5a;
    fz59_got = fz59_fn(fz59_n);
}

static int64_t fz59_reused_on(uintptr_t block) {
    if (fz59_made_on(&fz59_made, block, &fz59_home, fz59_first) != 0) return -2;
    if (swapcontext(&fz59_home, &fz59_made) != 0) return -3;
    if (fz59_made_on(&fz59_made, block, &fz59_home, fz59_second) != 0) return -4;
    if (swapcontext(&fz59_home, &fz59_made) != 0) return -5;
    if (swapcontext(&fz59_home, &fz59_saved) != 0) return -6;
    return fz59_got;
}

static inline int64_t fz59_reused(fz59_cb cb, int64_t n) {
    fz59_fn = cb;
    fz59_n = n;
    fz59_got = -1;
    return fz59_carve(fz59_reused_on);
}

/* The coroutine on the upper block: a callback while the thread stands on
 * it, then back to the lower coroutine through its own save. */
__attribute__((noinline)) static void fz59_upper(void) {
    if (fz59_fn(1) != 1) fz59_got = -7;
    swapcontext(&fz59_saved_b, &fz59_saved_a);
}

/* The coroutine on the lower block: into the upper one, then the callback. */
__attribute__((noinline)) static void fz59_lower(void) {
    swapcontext(&fz59_saved_a, &fz59_made_b);
    if (fz59_got == -1) fz59_got = fz59_fn(fz59_n);
}

static int64_t fz59_lower_on(uintptr_t block) {
    if (fz59_made_on(&fz59_made_a, block, &fz59_home_a, fz59_lower) != 0) return -2;
    if (swapcontext(&fz59_home_a, &fz59_made_a) != 0) return -3;
    return fz59_got;
}

static int64_t fz59_upper_on(uintptr_t block) {
    if (fz59_made_on(&fz59_made_b, block, &fz59_home, fz59_upper) != 0) return -4;
    return fz59_carve(fz59_lower_on);
}

static inline int64_t fz59_nested(fz59_cb cb, int64_t n) {
    fz59_fn = cb;
    fz59_n = n;
    fz59_got = -1;
    return fz59_carve(fz59_upper_on);
}
