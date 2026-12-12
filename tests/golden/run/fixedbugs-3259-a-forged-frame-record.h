/* Defect 3259: `makecontext` called below a helper that keeps no frame record
 * of its own, the frame register (x29, rbp) holding what the helper chose.
 * `fr59_carve_told` and `fr59_carve_bare` are that helper, in assembly so the
 * register is the case's to set whatever the build's flags: each pushes its
 * caller's register and return address, sets the register by `how` (0 left as
 * the caller's, a record of a live frame; 1 pointed at the pair it just
 * pushed, a record of its own; 2 pointed at `pair`, two words shaped as a
 * record), carves 256 KiB below itself and calls `fr59_run` with the block.
 * `told` carries unwind directives, so the C library's unwinder steps past
 * it; `bare` carries none, so the unwinder stops there.
 *
 * `fr59_go(cb, n, shape)` writes `pair` (its first word the caller's own frame,
 * its second the return address of a call it made, which follows a call
 * instruction) and runs a coroutine on the block whose body calls `cb(n)`:
 *   0: the pair above the block, in this frame, left as written;
 *   1: the same, changed after `makecontext` and before the switch in;
 *   2: the pair inside the block, 64 bytes under its top, left;
 *   3: the same, changed before the switch;
 *   4: the pair above, the coroutine suspended at once through a context
 *      saved inside it, the pair changed, then resumed through that context;
 *   5: no pair, the bare helper leaving the register as its caller's;
 *   6: no pair, the bare helper writing a record of its own.
 * Shapes 0 to 4 go through `told`, 5 and 6 through `bare`. A coroutine of
 * 256 KiB holds a callback 200 deep and not one 20,000 deep, in every shape.
 * POSIX on AArch64 and x86-64: Darwin (`_XOPEN_SOURCE`) and glibc. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#define FR59_SYM(s) "_" #s
#else
#if !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#define FR59_SYM(s) #s
#endif
#include <stdint.h>
#include <string.h>
#include <ucontext.h>

typedef int64_t (*fr59_cb)(int64_t);
#define FR59_BLOCK ((uintptr_t)256 << 10)
static ucontext_t fr59_home, fr59_made, fr59_inside;
static fr59_cb fr59_fn;
static int64_t fr59_n, fr59_got;
static int64_t fr59_shape;
static volatile uintptr_t *fr59_pair;
static volatile uintptr_t fr59_probed;

int64_t fr59_carve_told(int64_t how, volatile uintptr_t *pair, int64_t probe);
int64_t fr59_carve_bare(int64_t how, volatile uintptr_t *pair, int64_t probe);
int64_t fr59_run(uintptr_t block, int64_t probe);

static void fr59_entry(void) {
    if (fr59_shape == 4) swapcontext(&fr59_inside, &fr59_home);
    fr59_got = fr59_fn(fr59_n);
}

static void fr59_change(void) {
    fr59_pair[0] += 16;
    fr59_pair[1] += 4;
}

/* Called by the helper with the block's lowest byte. A probe answers where
 * the block stands, so a pair can be put inside it before the real call,
 * made through the same helper from the same frame. */
__attribute__((noinline, used)) int64_t fr59_run(uintptr_t block, int64_t probe) {
    if (probe != 0) {
        fr59_probed = block;
        return 0;
    }
    if (getcontext(&fr59_made) != 0) return -2;
    fr59_made.uc_stack.ss_sp = (void *)block;
    fr59_made.uc_stack.ss_size = FR59_BLOCK;
    fr59_made.uc_link = &fr59_home;
    makecontext(&fr59_made, fr59_entry, 0);
    if (fr59_shape == 1 || fr59_shape == 3) fr59_change();
    if (swapcontext(&fr59_home, &fr59_made) != 0) return -3;
    if (fr59_shape == 4) {
        fr59_change();
        if (swapcontext(&fr59_home, &fr59_inside) != 0) return -4;
    }
    return fr59_got;
}

#if defined(__aarch64__)
#define FR59_HOW                                                                                                       \
    "  cmp x0, #1\n  b.ne 1f\n  mov x29, sp\n1:\n"                                                                     \
    "  cmp x0, #2\n  b.ne 2f\n  mov x29, x1\n2:\n"
__asm__(".text\n.p2align 2\n.globl " FR59_SYM(fr59_carve_told) "\n" FR59_SYM(fr59_carve_told) ":\n"
        "  .cfi_startproc\n"
        "  stp x29, x30, [sp, #-16]!\n  .cfi_def_cfa_offset 16\n  .cfi_offset w30, -8\n  .cfi_offset w29, -16\n" FR59_HOW
        "  sub sp, sp, #64, lsl #12\n  .cfi_def_cfa_offset 262160\n"
        "  mov x0, sp\n  mov x1, x2\n  bl " FR59_SYM(fr59_run) "\n"
        "  add sp, sp, #64, lsl #12\n  .cfi_def_cfa_offset 16\n"
        "  ldp x29, x30, [sp], #16\n  .cfi_def_cfa_offset 0\n  .cfi_restore w30\n  .cfi_restore w29\n"
        "  ret\n  .cfi_endproc\n");
__asm__(".text\n.p2align 2\n.globl " FR59_SYM(fr59_carve_bare) "\n" FR59_SYM(fr59_carve_bare) ":\n"
        "  stp x29, x30, [sp, #-16]!\n" FR59_HOW "  sub sp, sp, #64, lsl #12\n"
        "  mov x0, sp\n  mov x1, x2\n  bl " FR59_SYM(fr59_run) "\n"
        "  add sp, sp, #64, lsl #12\n  ldp x29, x30, [sp], #16\n  ret\n");
#elif defined(__x86_64__)
#define FR59_HOW                                                                                                       \
    "  cmpq $1, %rdi\n  jne 1f\n  movq %rsp, %rbp\n1:\n"                                                               \
    "  cmpq $2, %rdi\n  jne 2f\n  movq %rsi, %rbp\n2:\n"
__asm__(".text\n.p2align 4\n.globl " FR59_SYM(fr59_carve_told) "\n" FR59_SYM(fr59_carve_told) ":\n"
        "  .cfi_startproc\n"
        "  pushq %rbp\n  .cfi_def_cfa_offset 16\n  .cfi_offset %rbp, -16\n" FR59_HOW
        "  subq $0x40000, %rsp\n  .cfi_def_cfa_offset 262160\n"
        "  movq %rsp, %rdi\n  movq %rdx, %rsi\n  call " FR59_SYM(fr59_run) "\n"
        "  addq $0x40000, %rsp\n  .cfi_def_cfa_offset 16\n"
        "  popq %rbp\n  .cfi_def_cfa_offset 8\n  .cfi_restore %rbp\n"
        "  ret\n  .cfi_endproc\n");
__asm__(".text\n.p2align 4\n.globl " FR59_SYM(fr59_carve_bare) "\n" FR59_SYM(fr59_carve_bare) ":\n"
        "  pushq %rbp\n" FR59_HOW "  subq $0x40000, %rsp\n"
        "  movq %rsp, %rdi\n  movq %rdx, %rsi\n  call " FR59_SYM(fr59_run) "\n"
        "  addq $0x40000, %rsp\n  popq %rbp\n  ret\n");
#else
#error "defect 3259's helper is AArch64's and x86-64's"
#endif

__attribute__((noinline)) static uintptr_t fr59_after_call(void) { return (uintptr_t)__builtin_return_address(0); }

__attribute__((noinline)) static int64_t fr59_go(fr59_cb cb, int64_t n, int64_t shape) {
    volatile uintptr_t pair[2] __attribute__((aligned(16)));
    volatile uintptr_t *at = pair;
    if (shape == 2 || shape == 3) {
        fr59_carve_told(2, pair, 1);
        at = (volatile uintptr_t *)((fr59_probed + FR59_BLOCK - 64) & ~(uintptr_t)15);
    }
    uintptr_t ret = fr59_after_call();
    at[0] = (uintptr_t)__builtin_frame_address(0);
    at[1] = ret;
    fr59_pair = at;
    fr59_fn = cb;
    fr59_n = n;
    fr59_shape = shape;
    fr59_got = -1;
    if (shape == 5) return fr59_carve_bare(0, at, 0);
    if (shape == 6) return fr59_carve_bare(1, at, 0);
    return fr59_carve_told(2, at, 0);
}
