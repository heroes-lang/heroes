/* Defect 2913, panel 263's item C (lane cposix): C calling the program's callback with exactly `room` bytes of a
 * coroutine's stack left below its stack pointer. A `makecontext` coroutine runs on the upper half of a block C took
 * from `malloc`, 64 KiB, its lower half filled with 0xA5 and counted where the run returns (`at_below`); the
 * coroutine's entry calls the callback through `at_call`, which sets the stack pointer to the stack's lowest byte plus
 * `room` and calls there, as a C function whose frames had used the stack down to that point would. Where C is handed
 * the callback's trampoline, its call writes nothing below its stack pointer on AArch64 and its return address alone
 * on x86-64, so 16 bytes of room leave nothing written below the stack, where a thunk's frame written there by C's
 * call took the room the runtime keeps (16 bytes at -O2 and 32 at -O0 on this Mac, lane cposix). `at_call` is
 * AArch64's and System V's; elsewhere the callback is called where C stands, and the count is 0 by construction. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>

typedef int64_t (*at_cb)(int64_t);
#define AT_SIZE ((size_t)64 << 10)
static ucontext_t at_home, at_co;
static at_cb at_fn;
static int64_t at_arg, at_out, at_room;
static unsigned char *at_block;

/* `fn(n)` called with the stack pointer at `sp`, 16-aligned; the caller's frame pointer and return address kept on
 * the stack it was called on, so the callback's question finds C's frame record above `sp`. */
int64_t at_call(at_cb fn, int64_t n, uintptr_t sp);
#if defined(__aarch64__) && !defined(_WIN32)
#if defined(__APPLE__)
#define AT_SYM "_at_call"
#else
#define AT_SYM "at_call"
#endif
__asm__(".text\n.p2align 2\n.globl " AT_SYM "\n" AT_SYM ":\n"
        ".cfi_startproc\n"
        "stp x29, x30, [sp, #-32]!\n.cfi_def_cfa_offset 32\n.cfi_offset w30, -24\n.cfi_offset w29, -32\n"
        "str x19, [sp, #16]\n.cfi_offset w19, -16\n"
        "mov x29, sp\n.cfi_def_cfa w29, 32\n"
        "mov x19, sp\n"
        "mov sp, x2\n"
        "mov x9, x0\n"
        "mov x0, x1\n"
        "blr x9\n"
        "mov sp, x19\n"
        "ldr x19, [sp, #16]\n"
        "ldp x29, x30, [sp], #32\n"
        ".cfi_def_cfa wsp, 0\n.cfi_restore w29\n.cfi_restore w30\n.cfi_restore w19\n"
        "ret\n"
        ".cfi_endproc\n");
#elif defined(__x86_64__) && !defined(_WIN32)
#if defined(__APPLE__)
#define AT_SYM "_at_call"
#else
#define AT_SYM "at_call"
#endif
__asm__(".text\n.p2align 4\n.globl " AT_SYM "\n" AT_SYM ":\n"
        ".cfi_startproc\n"
        "pushq %rbp\n.cfi_def_cfa_offset 16\n.cfi_offset %rbp, -16\n"
        "movq %rsp, %rbp\n.cfi_def_cfa_register %rbp\n"
        "pushq %rbx\n.cfi_offset %rbx, -24\n"
        "pushq %r12\n"
        "movq %rsp, %rbx\n"
        "movq %rdx, %rsp\n"
        "movq %rdi, %rax\n"
        "movq %rsi, %rdi\n"
        "callq *%rax\n"
        "movq %rbx, %rsp\n"
        "popq %r12\n"
        "popq %rbx\n"
        "popq %rbp\n"
        ".cfi_def_cfa %rsp, 8\n.cfi_restore %rbp\n.cfi_restore %rbx\n"
        "retq\n"
        ".cfi_endproc\n");
#else
int64_t at_call(at_cb fn, int64_t n, uintptr_t sp) {
    (void)sp;
    return fn(n);
}
#endif

static void at_entry(void) { at_out = at_call(at_fn, at_arg, (uintptr_t)at_block + AT_SIZE + (uintptr_t)at_room); }

/* `cb(n)` called by C with `room` bytes of the coroutine's stack left, a multiple of 16. */
static inline int64_t at_run(at_cb cb, int64_t n, int64_t room) {
    at_block = malloc(2 * AT_SIZE);
    if (at_block == NULL) return -2;
    memset(at_block, 0xA5, AT_SIZE);
    at_fn = cb;
    at_arg = n;
    at_room = room;
    if (getcontext(&at_co) != 0) return -4;
    at_co.uc_stack.ss_sp = at_block + AT_SIZE;
    at_co.uc_stack.ss_size = AT_SIZE;
    at_co.uc_link = &at_home;
    makecontext(&at_co, at_entry, 0);
    if (swapcontext(&at_home, &at_co) != 0) return -5;
    return at_out;
}

/* How many of the 64 KiB below the coroutine's stack the last run wrote, its block given back. */
static inline int64_t at_below(void) {
    int64_t written = 0;
    for (size_t i = 0; i < AT_SIZE; i++) written += at_block[i] != 0xA5;
    free(at_block);
    at_block = NULL;
    return written;
}
