/* Task 3012, item 5: a false record believed. Built apart, -O2
 * -fomit-frame-pointer. `f5_forged(cb, n, pair, move)` sets x29 to `pair`, a
 * 16-aligned word pair in its caller's frame shaped as a frame record (its
 * second word a return address that follows a `bl`), and calls `f5_carve_run`,
 * which keeps no record and so leaves x29 as it found it: the climb from
 * `makecontext`'s wrapper meets `pair` as the first record above the block.
 * `f5_carve_run` carves 256 KiB as a local array, makes a coroutine on it
 * whose body calls `cb(n)`, then, where `move`, changes both words of the
 * pair while the coroutine lives, and runs the coroutine to its end. x29 on
 * AArch64, rbp on x86-64. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#define F5_SYM(s) "_" #s
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#define F5_SYM(s) #s
#else
#define F5_SYM(s) #s
#endif
#include <stdint.h>
#include <string.h>
#include <ucontext.h>

#define F5_SIZE ((size_t)256 << 10)
typedef int64_t (*f5_cb_t)(int64_t);
static ucontext_t f5_home, f5_made;
static f5_cb_t f5_cb;
static int64_t f5_n, f5_got;
static volatile uintptr_t f5_probe_at;

static void f5_entry(void) { f5_got = f5_cb(f5_n); }

__attribute__((noinline, used)) int64_t f5_carve_run(f5_cb_t cb, int64_t n, volatile uintptr_t *pair, int move) {
    unsigned char block[F5_SIZE];
    /* move -1: a probe, made through the same trampoline from the same frame,
     * answering where the block stands, so a pair can be put inside it. */
    if (move < 0) {
        f5_probe_at = (uintptr_t)block;
        return (int64_t)f5_probe_at;
    }
    memset(block, 0, 64);
    f5_cb = cb;
    f5_n = n;
    f5_got = -1;
    if (getcontext(&f5_made) != 0) return -2;
    f5_made.uc_stack.ss_sp = block;
    f5_made.uc_stack.ss_size = F5_SIZE;
    f5_made.uc_link = &f5_home;
    makecontext(&f5_made, f5_entry, 0);
    if (move) {
        pair[0] += 16;
        pair[1] += 4;
    }
    if (swapcontext(&f5_home, &f5_made) != 0) return -3;
    return f5_got;
}

#if defined(__aarch64__)
int64_t f5_forged(f5_cb_t cb, int64_t n, volatile uintptr_t *pair, int move);
__asm__(".text\n.p2align 2\n.globl " F5_SYM(f5_forged) "\n" F5_SYM(f5_forged) ":\n"
        "  stp x29, x30, [sp, #-16]!\n"
        "  mov x29, x2\n"
        "  bl " F5_SYM(f5_carve_run) "\n"
        "  ldp x29, x30, [sp], #16\n"
        "  ret\n");
#elif defined(__x86_64__)
/* x86-64: the same with rbp, the stack 16-aligned at the call. */
int64_t f5_forged(f5_cb_t cb, int64_t n, volatile uintptr_t *pair, int move);
__asm__(".text\n.p2align 4\n.globl " F5_SYM(f5_forged) "\n" F5_SYM(f5_forged) ":\n"
        "  pushq %rbp\n"
        "  movq %rdx, %rbp\n"
        "  call " F5_SYM(f5_carve_run) "\n"
        "  popq %rbp\n"
        "  ret\n");
#else
#error "item 5's trampoline is AArch64's and x86-64's"
#endif
