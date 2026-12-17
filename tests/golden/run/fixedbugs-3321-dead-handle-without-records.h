/* The header of defect 3321's dead handle (the review of its repair, item
 * M3, 2026-12-17): the object of `dead-handle-read-by-c-at-a-field-past-the-first.h`,
 * its field at offset 72 read through the cell by `ob_far_cell`, which on
 * Linux saves the frame register and the link register, zeroes both and
 * reads, keeping no frame record, so the report names the program's function
 * that called it only by climbing the executable's call frame information
 * (`runtime/parts/cfi.c`); the runtime of `dc5d1f4b1`, which climbs no
 * table, named the C function or none. On Darwin it keeps the frame record
 * that platform's ABI asks of every function; on Windows, where the case is
 * skipped (its reports name no function, `tests/harness/platform_skips.hero`)
 * and every suite still builds it, plain C. Written in assembly, with the
 * call frame information every compiler writes, by the directives `.cfi_*`. */
#include <stdint.h>

typedef struct ob ob;

struct ob {
    int64_t refs;
    int64_t alive;
    char pad[56];
    int64_t far;
};

static inline __attribute__((noinline)) ob *ob_new(void) {
    static ob pool[4];
    static int64_t next = 0;
    ob *o = &pool[next++];
    o->refs = 1;
    o->alive = 1;
    return o;
}

static inline __attribute__((noinline)) void ob_put(ob *o) {
    o->refs--;
    if (o->refs == 0) o->alive = 0;
}

static inline __attribute__((noinline)) int64_t ob_refs(ob *o) { return o->refs; }

#if defined(_WIN32)

static inline __attribute__((noinline)) int32_t ob_far_cell(ob **o) { return (int32_t)((*o)->far + 1); }

#elif defined(__x86_64__)

__attribute__((naked, noinline)) static int32_t ob_far_cell(ob **o) {
    __asm__("pushq %rbp\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset %rbp, -16\n"
            "xorl %ebp, %ebp\n"
            "movq (%rdi), %rax\n"
            "movq 72(%rax), %rax\n"
            "addl $1, %eax\n"
            "popq %rbp\n"
            ".cfi_def_cfa_offset 8\n"
            ".cfi_restore %rbp\n"
            "retq\n");
}

#elif defined(__aarch64__) && defined(__APPLE__)

__attribute__((naked, noinline)) static int32_t ob_far_cell(ob **o) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, sp\n"
            ".cfi_def_cfa w29, 16\n"
            "mov x30, xzr\n"
            "ldr x0, [x0]\n"
            "ldr x0, [x0, #72]\n"
            "add w0, w0, #1\n"
            ".cfi_def_cfa sp, 16\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

#elif defined(__aarch64__)

__attribute__((naked, noinline)) static int32_t ob_far_cell(ob **o) {
    __asm__("stp x29, x30, [sp, #-16]!\n"
            ".cfi_def_cfa_offset 16\n"
            ".cfi_offset w30, -8\n"
            ".cfi_offset w29, -16\n"
            "mov x29, xzr\n"
            "mov x30, xzr\n"
            "ldr x0, [x0]\n"
            "ldr x0, [x0, #72]\n"
            "add w0, w0, #1\n"
            "ldp x29, x30, [sp], #16\n"
            ".cfi_def_cfa_offset 0\n"
            ".cfi_restore w30\n"
            ".cfi_restore w29\n"
            "ret\n");
}

#else
#error "defect 3321's dead handle writes its function of C for x86-64 and AArch64"
#endif

static inline __attribute__((noinline)) int64_t one(void) { return 1; }
