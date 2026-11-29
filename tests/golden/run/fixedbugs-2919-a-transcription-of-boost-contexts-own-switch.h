/* Defect 2919's shapes over Boost.Context's own switch with no library at all
 * (lane r264, at the coordinator's word of 2026-11-29 after the Linux arm64
 * image read the cases over the library refused at their build, the image
 * having no Boost): the same door the cases over the library take
 * (`fixedbugs-2919-a-door-to-boost-contexts-own-switch.h`: `bk_switch`,
 * `bk_entered`, the stacks Boost's way), its switch the library's own code
 * transcribed into this header, so the shapes run wherever this compiles. A
 * switch this runtime never sees either way. */
#ifndef FIXEDBUGS_2919_BKTRANSCRIBED_H
#define FIXEDBUGS_2919_BKTRANSCRIBED_H

#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>

typedef void *bk_fctx;
typedef struct bk_transfer {
    bk_fctx fctx;
    void *data;
} bk_transfer;

/* The transcription's own names, so a program holding it never meets the
 * library's; `ontop_fcontext`, which no shape calls, is left out. */
bk_transfer bk_jump_fcontext(bk_fctx to, void *vp);
bk_fctx bk_make_fcontext(void *sp, size_t size, void (*fn)(bk_transfer));

#if defined(__APPLE__)
#define BKT_SYM(s) "_" #s
#define BKT_FUNC(s) ".globl " BKT_SYM(s) "\n" BKT_SYM(s) ":\n"
#define BKT_END(s) ""
#define BKT_EXIT "__exit"
#else
#define BKT_SYM(s) #s
#define BKT_FUNC(s) ".globl " #s "\n.type " #s ", %function\n" #s ":\n"
#define BKT_END(s) ".size " #s ", .-" #s "\n"
#if defined(__x86_64__)
#define BKT_EXIT "_exit@PLT"
#else
#define BKT_EXIT "_exit"
#endif
#endif

#if defined(__aarch64__)
/* Darwin arm64's `libboost_context.dylib` (Boost 1.92.0) as `otool -tV`
 * printed it on 2026-11-28, the sitting's `bkfctx_elf.S`, instruction for
 * instruction, written for both object formats. */
__asm__(".text\n.p2align 2\n" BKT_FUNC(bk_make_fcontext)
        "  and x0, x0, #0xfffffffffffffff0\n  sub x0, x0, #0xb0\n  str x2, [x0, #0xa0]\n"
        "  adr x1, 1f\n  str x1, [x0, #0x98]\n  ret\n"
        "1:\n  mov x0, #0x0\n  bl " BKT_EXIT "\n" BKT_END(bk_make_fcontext)
        ".p2align 2\n" BKT_FUNC(bk_jump_fcontext)
        "  sub sp, sp, #0xb0\n"
        "  stp d8, d9, [sp]\n  stp d10, d11, [sp, #0x10]\n  stp d12, d13, [sp, #0x20]\n  stp d14, d15, [sp, #0x30]\n"
        "  stp x19, x20, [sp, #0x40]\n  stp x21, x22, [sp, #0x50]\n  stp x23, x24, [sp, #0x60]\n"
        "  stp x25, x26, [sp, #0x70]\n  stp x27, x28, [sp, #0x80]\n  stp x29, x30, [sp, #0x90]\n"
        "  str x30, [sp, #0xa0]\n  mov x4, sp\n  mov sp, x0\n"
        "  ldp d8, d9, [sp]\n  ldp d10, d11, [sp, #0x10]\n  ldp d12, d13, [sp, #0x20]\n  ldp d14, d15, [sp, #0x30]\n"
        "  ldp x19, x20, [sp, #0x40]\n  ldp x21, x22, [sp, #0x50]\n  ldp x23, x24, [sp, #0x60]\n"
        "  ldp x25, x26, [sp, #0x70]\n  ldp x27, x28, [sp, #0x80]\n  ldp x29, x30, [sp, #0x90]\n"
        "  mov x0, x4\n  ldr x4, [sp, #0xa0]\n  add sp, sp, #0xb0\n  ret x4\n" BKT_END(bk_jump_fcontext));
#elif defined(__x86_64__) && !defined(_WIN32)
/* The System V x86-64 switch as Boost.Context's own source writes it
 * (`jump_x86_64_sysv_elf_gas.S`, `make_x86_64_sysv_elf_gas.S`, the forms
 * with no shadow stack), the same layout: no x86-64 build of the library was
 * read on this Mac, which has none, so these lines are written from that
 * source, not from a binary, and are first run on the CI's x86-64 legs. */
__asm__(".text\n.p2align 4\n" BKT_FUNC(bk_make_fcontext)
        "  movq %rdi, %rax\n  andq $-16, %rax\n  leaq -0x40(%rax), %rax\n  movq %rdx, 0x28(%rax)\n"
        "  stmxcsr (%rax)\n  fnstcw 0x4(%rax)\n"
        "  leaq 1f(%rip), %rcx\n  movq %rcx, 0x38(%rax)\n  leaq 2f(%rip), %rcx\n  movq %rcx, 0x30(%rax)\n  ret\n"
        "1:\n  push %rbp\n  jmp *%rbx\n"
        "2:\n  xorq %rdi, %rdi\n  call " BKT_EXIT "\n  hlt\n" BKT_END(bk_make_fcontext)
        ".p2align 4\n" BKT_FUNC(bk_jump_fcontext)
        "  leaq -0x38(%rsp), %rsp\n  stmxcsr (%rsp)\n  fnstcw 0x4(%rsp)\n"
        "  movq %r12, 0x8(%rsp)\n  movq %r13, 0x10(%rsp)\n  movq %r14, 0x18(%rsp)\n  movq %r15, 0x20(%rsp)\n"
        "  movq %rbx, 0x28(%rsp)\n  movq %rbp, 0x30(%rsp)\n"
        "  movq %rsp, %rax\n  movq %rdi, %rsp\n  movq 0x38(%rsp), %r8\n"
        "  ldmxcsr (%rsp)\n  fldcw 0x4(%rsp)\n"
        "  movq 0x8(%rsp), %r12\n  movq 0x10(%rsp), %r13\n  movq 0x18(%rsp), %r14\n  movq 0x20(%rsp), %r15\n"
        "  movq 0x28(%rsp), %rbx\n  movq 0x30(%rsp), %rbp\n  leaq 0x40(%rsp), %rsp\n"
        "  movq %rsi, %rdx\n  movq %rax, %rdi\n  jmp *%r8\n" BKT_END(bk_jump_fcontext));
#else
#error this header transcribes Boost.Context's switch for arm64 and System V x86-64 alone
#endif

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define BK_ASAN 1
#endif
#endif
#if !defined(BK_ASAN) && defined(__SANITIZE_ADDRESS__)
#define BK_ASAN 1
#endif
#if defined(BK_ASAN)
#include <sanitizer/common_interface_defs.h>
#endif

/* A stack's lowest byte and size, as the sanitizer's fiber calls take it. */
typedef struct bk_stack {
    const void *lo;
    size_t size;
} bk_stack;

/* Switch to `to`, on stack `to_st`; back here, `*from` holds the stack of
 * the context that switched back (when sanitized; zeros otherwise). */
static inline bk_transfer bk_switch(bk_fctx to, void *data, bk_stack to_st, bk_stack *from) {
#if defined(BK_ASAN)
    void *fake = NULL;
    __sanitizer_start_switch_fiber(&fake, to_st.lo, to_st.size);
    bk_transfer t = bk_jump_fcontext(to, data);
    const void *lo = NULL;
    size_t size = 0;
    __sanitizer_finish_switch_fiber(fake, &lo, &size);
    if (from != NULL) {
        from->lo = lo;
        from->size = size;
    }
    return t;
#else
    (void)to_st;
    if (from != NULL) {
        from->lo = NULL;
        from->size = 0;
    }
    return bk_jump_fcontext(to, data);
#endif
}

/* The first line of a context's function: the sanitizer learns it arrived,
 * and `*from` the stack it came from. */
static inline void bk_entered(bk_stack *from) {
#if defined(BK_ASAN)
    const void *lo = NULL;
    size_t size = 0;
    __sanitizer_finish_switch_fiber(NULL, &lo, &size);
    if (from != NULL) {
        from->lo = lo;
        from->size = size;
    }
#else
    if (from != NULL) {
        from->lo = NULL;
        from->size = 0;
    }
#endif
}

/* A stack as Boost's `protected_fixedsize_stack` makes one: mapped, its
 * lowest page a guard. */
static inline int bk_stack_new(bk_stack *st, size_t size) {
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    size = (size + page - 1) / page * page + page;
    void *p = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (p == MAP_FAILED) return -1;
    if (mprotect(p, page, PROT_NONE) != 0) return -1;
    st->lo = (char *)p + page;
    st->size = size - page;
    return 0;
}

/* A context on `st` running `fn`, made as Boost makes one: from the top. */
static inline bk_fctx bk_make(bk_stack st, void (*fn)(bk_transfer)) {
    return bk_make_fcontext((char *)st.lo + st.size, st.size, fn);
}

#endif
