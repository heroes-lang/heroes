/* Defect 3259, the shapes beside it: the frame register forged where C calls
 * back from inside a LIVE coroutine, rather than where `makecontext` was
 * called. A callback's decision hands C's stack pointer and frame register to
 * `hero_sig_ranges_seen` (`runtime/parts/cbstack.c`, `parts/sigentries.c`),
 * which on glibc AArch64 reads a range carved from the thread's own stack as
 * gone where a frame whose stack pointer lies in the range names, by its frame
 * register or by the chain climbed from it, a 16-aligned record above the
 * range's top; and a C function built without frame records may hold any word
 * in that register. `fx59_call` is such a function, in assembly so the
 * register is the case's to set whatever the build's flags: it saves its
 * caller's register and return address (with unwind directives), sets the
 * register to `fake`, calls `cb(n)`, and restores both.
 *
 * `fx59_go(cb, n, shape)` writes two words shaped as a record in its own
 * frame (`pair`: its first word the frame's own address, its second the
 * return address of a call it made), carves 256 KiB of the thread's own stack
 * below a helper, runs a coroutine on the block, and the coroutine's body
 * calls `cb(n)` through `fx59_call` with the register:
 *   0: `pair`, 16-aligned, above the block;
 *   1: a pair inside the block, in the body's own frame, whose first word
 *      names `pair` above the block;
 *   2: `pair` 8 bytes on, above the block and not 16-aligned;
 *   3: 0;
 *   4: `pair`, the carving helper also pointing the register at `pair` where
 *      it calls `makecontext` (defect 3259's first shapes), so the pair is
 *      forged at both.
 * The carving helper leaves the register as its caller's in shapes 0 to 3, a
 * record of a live frame. A coroutine of 256 KiB holds a callback 200 deep and
 * not one 20,000 deep, in every shape.
 * POSIX on AArch64 and x86-64: Darwin (`_XOPEN_SOURCE`) and glibc. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#define FX59_SYM(s) "_" #s
#else
#if !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#define FX59_SYM(s) #s
#endif
#include <stdint.h>
#include <string.h>
#include <ucontext.h>

typedef int64_t (*fx59_cb)(int64_t);
#define FX59_BLOCK ((uintptr_t)256 << 10)
static ucontext_t fx59_home, fx59_made;
static fx59_cb fx59_fn;
static int64_t fx59_n, fx59_got;
static int64_t fx59_shape;
static volatile uintptr_t *fx59_above;

int64_t fx59_call(fx59_cb cb, int64_t n, uintptr_t fake);
int64_t fx59_carve(int64_t how, volatile uintptr_t *pair);
int64_t fx59_run(uintptr_t block);

/* The coroutine's body: the register is set by `fx59_call` alone, so no
 * frame of C's own but that one holds the forged word. */
__attribute__((noinline)) static void fx59_entry(void) {
    volatile uintptr_t inside[2] __attribute__((aligned(16)));
    uintptr_t above = (uintptr_t)fx59_above, fake = above;
    if (fx59_shape == 1) {
        inside[0] = above;
        inside[1] = fx59_above[1];
        fake = (uintptr_t)inside;
    } else if (fx59_shape == 2) {
        fake = above + 8;
    } else if (fx59_shape == 3) {
        fake = 0;
    }
    fx59_got = fx59_call(fx59_fn, fx59_n, fake);
}

/* Called by the carving helper with the block's lowest byte. */
__attribute__((noinline, used)) int64_t fx59_run(uintptr_t block) {
    if (getcontext(&fx59_made) != 0) return -2;
    fx59_made.uc_stack.ss_sp = (void *)block;
    fx59_made.uc_stack.ss_size = FX59_BLOCK;
    fx59_made.uc_link = &fx59_home;
    makecontext(&fx59_made, fx59_entry, 0);
    if (swapcontext(&fx59_home, &fx59_made) != 0) return -3;
    return fx59_got;
}

#if defined(__aarch64__)
__asm__(".text\n.p2align 2\n.globl " FX59_SYM(fx59_call) "\n" FX59_SYM(fx59_call) ":\n"
        "  .cfi_startproc\n"
        "  stp x29, x30, [sp, #-16]!\n  .cfi_def_cfa_offset 16\n  .cfi_offset w30, -8\n  .cfi_offset w29, -16\n"
        "  mov x3, x0\n  mov x0, x1\n  mov x29, x2\n  blr x3\n"
        "  ldp x29, x30, [sp], #16\n  .cfi_def_cfa_offset 0\n  .cfi_restore w30\n  .cfi_restore w29\n"
        "  ret\n  .cfi_endproc\n");
__asm__(".text\n.p2align 2\n.globl " FX59_SYM(fx59_carve) "\n" FX59_SYM(fx59_carve) ":\n"
        "  .cfi_startproc\n"
        "  stp x29, x30, [sp, #-16]!\n  .cfi_def_cfa_offset 16\n  .cfi_offset w30, -8\n  .cfi_offset w29, -16\n"
        "  cmp x0, #2\n  b.ne 1f\n  mov x29, x1\n1:\n"
        "  sub sp, sp, #64, lsl #12\n  .cfi_def_cfa_offset 262160\n"
        "  mov x0, sp\n  bl " FX59_SYM(fx59_run) "\n"
        "  add sp, sp, #64, lsl #12\n  .cfi_def_cfa_offset 16\n"
        "  ldp x29, x30, [sp], #16\n  .cfi_def_cfa_offset 0\n  .cfi_restore w30\n  .cfi_restore w29\n"
        "  ret\n  .cfi_endproc\n");
#elif defined(__x86_64__)
__asm__(".text\n.p2align 4\n.globl " FX59_SYM(fx59_call) "\n" FX59_SYM(fx59_call) ":\n"
        "  .cfi_startproc\n"
        "  pushq %rbp\n  .cfi_def_cfa_offset 16\n  .cfi_offset %rbp, -16\n"
        "  movq %rdi, %rax\n  movq %rsi, %rdi\n  movq %rdx, %rbp\n  call *%rax\n"
        "  popq %rbp\n  .cfi_def_cfa_offset 8\n  .cfi_restore %rbp\n"
        "  ret\n  .cfi_endproc\n");
__asm__(".text\n.p2align 4\n.globl " FX59_SYM(fx59_carve) "\n" FX59_SYM(fx59_carve) ":\n"
        "  .cfi_startproc\n"
        "  pushq %rbp\n  .cfi_def_cfa_offset 16\n  .cfi_offset %rbp, -16\n"
        "  cmpq $2, %rdi\n  jne 1f\n  movq %rsi, %rbp\n1:\n"
        "  subq $0x40000, %rsp\n  .cfi_def_cfa_offset 262160\n"
        "  movq %rsp, %rdi\n  call " FX59_SYM(fx59_run) "\n"
        "  addq $0x40000, %rsp\n  .cfi_def_cfa_offset 16\n"
        "  popq %rbp\n  .cfi_def_cfa_offset 8\n  .cfi_restore %rbp\n"
        "  ret\n  .cfi_endproc\n");
#else
#error "defect 3259's helpers are AArch64's and x86-64's"
#endif

__attribute__((noinline)) static uintptr_t fx59_after_call(void) { return (uintptr_t)__builtin_return_address(0); }

__attribute__((noinline)) static int64_t fx59_go(fx59_cb cb, int64_t n, int64_t shape) {
    volatile uintptr_t pair[2] __attribute__((aligned(16)));
    uintptr_t ret = fx59_after_call();
    pair[0] = (uintptr_t)__builtin_frame_address(0);
    pair[1] = ret;
    fx59_above = pair;
    fx59_fn = cb;
    fx59_n = n;
    fx59_shape = shape;
    fx59_got = -1;
    return fx59_carve(shape == 4 ? 2 : 0, pair);
}
