/* Defect 3259's costs: a switch the runtime sees answers which carved range it
 * leaves from the thread's own hints only where the hint's range, read as it
 * stands, holds the frame the switch is made from (`runtime/parts/sigentries.c`,
 * `hero_sig_range_moved`). `lh59_go(cb, n, shape)` carves a coroutine's 256 KiB
 * from its own frame and switches into it, which the runtime sees. The
 * coroutine then moves by C's own means, a call of assembly that sets the stack
 * pointer, onto a second stack (`lh59_onto`), and from there switches back
 * home, a switch the runtime sees made from that stack; home switches back to
 * where that switch saved, and the assembly call returns to the coroutine's
 * own stack, unseen again, where the coroutine calls `cb(n)` back:
 *   0: the second stack the heap's;
 *   1: the second stack carved from the thread's own beside the first.
 * The hint, the coroutine's range, does not hold the frame the switch home is
 * made from, so it is not believed: the range is not marked left while its
 * coroutine runs. A coroutine of 256 KiB holds a callback 200 deep and not one
 * 20,000 deep. POSIX on AArch64 and x86-64: Darwin (`_XOPEN_SOURCE`) and
 * glibc. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#define LH59_SYM(s) "_" #s
#else
#if !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#define LH59_SYM(s) #s
#endif
#include <alloca.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>

typedef int64_t (*lh59_cb)(int64_t);
#define LH59_BLOCK ((size_t)256 << 10)
static ucontext_t lh59_home, lh59_co, lh59_side, lh59_aside;
static lh59_cb lh59_fn;
static int64_t lh59_n, lh59_got;
static uintptr_t lh59_side_top;

/* Calls `fn` with the stack pointer at `top`, 16-aligned, and puts it back
 * when `fn` returns: a move between stacks no switch of the C library makes. */
void lh59_onto(uintptr_t top, void (*fn)(void));
#if defined(__aarch64__)
__asm__(".text\n.p2align 2\n.globl " LH59_SYM(lh59_onto) "\n" LH59_SYM(lh59_onto) ":\n"
        "  stp x29, x30, [sp, #-32]!\n  mov x29, sp\n  str x19, [sp, #16]\n"
        "  mov x19, sp\n  mov sp, x0\n  blr x1\n  mov sp, x19\n"
        "  ldr x19, [sp, #16]\n  ldp x29, x30, [sp], #32\n  ret\n");
#elif defined(__x86_64__)
__asm__(".text\n.p2align 4\n.globl " LH59_SYM(lh59_onto) "\n" LH59_SYM(lh59_onto) ":\n"
        "  pushq %rbp\n  movq %rsp, %rbp\n  pushq %rbx\n  pushq %rbx\n"
        "  movq %rsp, %rbx\n  movq %rdi, %rsp\n  callq *%rsi\n  movq %rbx, %rsp\n"
        "  popq %rbx\n  popq %rbx\n  popq %rbp\n  ret\n");
#else
#error "defect 3259's costs: the assembly call is AArch64's and x86-64's"
#endif

/* On the second stack: a switch home the runtime sees, made from here. */
static void lh59_aside_run(void) { swapcontext(&lh59_aside, &lh59_home); }

static void lh59_side_entry(void) {}

static void lh59_entry(void) {
    lh59_onto(lh59_side_top, lh59_aside_run);
    lh59_got = lh59_fn(lh59_n);
}

__attribute__((noinline)) static int64_t lh59_run(int64_t shape) {
    unsigned char *block = alloca(LH59_BLOCK);
    unsigned char *side = shape == 1 ? alloca(LH59_BLOCK) : malloc(LH59_BLOCK);
    if (side == NULL) return -5;
    memset(block, 0, 64);
    if (getcontext(&lh59_side) != 0) return -1;
    lh59_side.uc_stack.ss_sp = side;
    lh59_side.uc_stack.ss_size = LH59_BLOCK;
    lh59_side.uc_link = &lh59_home;
    makecontext(&lh59_side, lh59_side_entry, 0);
    lh59_side_top = ((uintptr_t)side + LH59_BLOCK - 256) & ~(uintptr_t)15;
    if (getcontext(&lh59_co) != 0) return -1;
    lh59_co.uc_stack.ss_sp = block;
    lh59_co.uc_stack.ss_size = LH59_BLOCK;
    lh59_co.uc_link = &lh59_home;
    makecontext(&lh59_co, lh59_entry, 0);
    lh59_got = -1;
    if (swapcontext(&lh59_home, &lh59_co) != 0) return -2;
    if (swapcontext(&lh59_home, &lh59_aside) != 0) return -3;
    if (shape != 1) free(side);
    return lh59_got;
}

static int64_t lh59_go(lh59_cb cb, int64_t n, int64_t shape) {
    lh59_fn = cb;
    lh59_n = n;
    return lh59_run(shape);
}
