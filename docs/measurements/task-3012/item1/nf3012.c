/* Task 3012, item 1: the carving helper and the coroutine body with no frame
 * record on either side, built apart (`-fomit-frame-pointer`) and linked as a
 * library. `nf3012_carve(kind)` carves 256 KiB from the calling thread's own
 * stack as a local array (no `alloca`, so no frame pointer is needed), hands
 * it to `makecontext`, and: kind 1 runs the coroutine to its end, kind 2
 * enters it and is switched back to from 8 frames below its entry, the
 * coroutine abandoned, kind 3 makes the context and never switches to it.
 * `nf3012_lo()` is the block's lowest byte. The switch back is made from a
 * depth where no frame keeps a record, so a climb of records from there does
 * not reach the coroutine's own outermost frame. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#include <string.h>
#include <ucontext.h>

#define NF_SIZE ((size_t)256 << 10)
static ucontext_t nf_home, nf_made;
static uintptr_t nf_lo_at;
static volatile int nf_ran;
static int nf_kind;

__attribute__((noinline)) static int nf_down(int depth) {
    volatile char pad[48];
    pad[0] = (char)depth;
    if (depth > 0) return nf_down(depth - 1) + pad[0];
    swapcontext(&nf_made, &nf_home);
    return pad[0];
}

static void nf_entry(void) {
    nf_ran = 1;
    if (nf_kind == 2) nf_down(8);
}

__attribute__((noinline)) int64_t nf3012_carve(int64_t kind) {
    unsigned char block[NF_SIZE];
    memset(block, 0, 64);
    nf_lo_at = (uintptr_t)block;
    nf_ran = 0;
    nf_kind = (int)kind;
    if (getcontext(&nf_made) != 0) return -1;
    nf_made.uc_stack.ss_sp = block;
    nf_made.uc_stack.ss_size = NF_SIZE;
    nf_made.uc_link = &nf_home;
    makecontext(&nf_made, nf_entry, 0);
    if (kind == 3) return 3;
    if (swapcontext(&nf_home, &nf_made) != 0) return -2;
    return nf_ran;
}

uintptr_t nf3012_lo(void) { return nf_lo_at; }
