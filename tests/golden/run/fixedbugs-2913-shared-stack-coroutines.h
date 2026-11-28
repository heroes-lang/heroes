/* Defect 2913, panel 263's R13 items 11 and 12: the ffi-pragmatist's shared-stack coroutine library (`csh.h`,
 * modelled on libco's shared mode and libtask's `needstack`), two coroutines on one block C took from `malloc`, each
 * yielding from inside the program's callback: a yield copies the running coroutine's part of the block out and the
 * next one's in, measuring it from where its own frame stands, and `csh_needstack` refuses where less than `n`
 * bytes of the block are left below its frame. C that measures or copies its own stack must run on that stack: run
 * anywhere else, `needstack` reads a stack hundreds of gigabytes deep or none, and the copy reads and writes the
 * wrong bytes. Portable: no assembly, the frame's own address for the stack pointer, the copies made byte by byte
 * outside the sanitizer, which would read the stack's redzones as the copy reads them. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>
typedef int64_t (*csh_cb_t)(int64_t);
#define CSH_SIZE ((size_t)256 << 10)
typedef struct {
    ucontext_t ctx;
    char *stack_sp, *save;
    size_t save_len;
    int done;
} CshCo;
static char *csh_block, *csh_bp;
static CshCo csh_cos[2], *csh_occupy, *csh_cur;
static ucontext_t csh_sched;
static csh_cb_t csh_fn;
static int64_t csh_res[2];
__attribute__((no_sanitize("address"))) static void csh_copy(volatile char *to, const volatile char *from, size_t n) {
    for (size_t i = 0; i < n; i++) to[i] = from[i];
}
static void csh_save(CshCo *c) {
    size_t len = (size_t)(csh_bp - c->stack_sp);
    if (len > CSH_SIZE) {
        fprintf(stderr, "csh: a stack pointer outside the block: %zu bytes\n", len);
        abort();
    }
    free(c->save);
    c->save = malloc(len);
    csh_copy(c->save, c->stack_sp, len);
    c->save_len = len;
}
static inline void csh_yield(void) {
    char *sp = (char *)__builtin_frame_address(0);
    csh_cur->stack_sp = sp - 16384; /* room for the switch's own frames below, the sanitizer's at -O0 the widest */
    swapcontext(&csh_cur->ctx, &csh_sched);
}
static inline int64_t csh_needstack(int64_t n) {
    char *here = (char *)__builtin_frame_address(0);
    if (here <= csh_block || here - csh_block < 256 + n) {
        fprintf(stderr, "task stack overflow\n");
        abort();
    }
    return (int64_t)(here - csh_block);
}
static void csh_entry0(void) {
    csh_res[0] = csh_fn(0);
    csh_cos[0].done = 1;
    swapcontext(&csh_cos[0].ctx, &csh_sched);
}
static void csh_entry1(void) {
    csh_res[1] = csh_fn(1);
    csh_cos[1].done = 1;
    swapcontext(&csh_cos[1].ctx, &csh_sched);
}
static void csh_resume(CshCo *c) {
    if (csh_occupy != NULL && csh_occupy != c && !csh_occupy->done) csh_save(csh_occupy);
    if (csh_occupy != c && c->save != NULL) csh_copy(c->stack_sp, c->save, c->save_len);
    csh_occupy = c;
    csh_cur = c;
    swapcontext(&csh_sched, &c->ctx);
}
/* Runs f(0) and f(1) as two coroutines on the one block, round-robin; returns f(0) * 10000 + f(1). */
static inline int64_t csh_run(csh_cb_t f) {
    csh_fn = f;
    csh_block = malloc(CSH_SIZE);
    csh_bp = csh_block + CSH_SIZE;
    void (*e[2])(void) = {csh_entry0, csh_entry1};
    for (int k = 0; k < 2; k++) {
        getcontext(&csh_cos[k].ctx);
        csh_cos[k].ctx.uc_stack.ss_sp = csh_block;
        csh_cos[k].ctx.uc_stack.ss_size = CSH_SIZE;
        csh_cos[k].ctx.uc_link = NULL;
        makecontext(&csh_cos[k].ctx, e[k], 0);
    }
    for (int round = 0; round < 4; round++) {
        for (int k = 0; k < 2; k++) {
            if (!csh_cos[k].done) csh_resume(&csh_cos[k]);
        }
    }
    return csh_res[0] * 10000 + csh_res[1];
}
