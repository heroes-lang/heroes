/* The header of defect 3542's case of a stale frame (2026-12-27): a give-back
 * to the C library's allocator, 100 calls deep, that a handler jumps out of,
 * so the bracket the runtime opened around it is never closed and the frame it
 * names is gone; then a routine of C no table describes, called from higher
 * up, whose room reaches below that frame (defect 3452's header, whose places
 * and routines these are).
 *
 * THE INTERRUPT IS NOT LEFT TO CHANCE. The block given back starts a page
 * whose neighbour below cannot be read, and both glibc and musl read a block's
 * header there, so the fault lands inside `free` every time. Its handler is
 * installed by a raw system call, which no route of the runtime sees (defect
 * 2522's header): it puts back what was installed before it, notes where the
 * stack stood, and jumps.
 *
 * On Darwin and Windows the bracket holds no frame, and `heroes_leaves` is
 * defect 3452's `heroes_mark`. */
#include "fixedbugs-3452-a-register-kept-as-any-other.h"

#if defined(__linux__)

#include <setjmp.h>
#include <signal.h>
#include <sys/mman.h>
#include <unistd.h>
#include "fixedbugs-2522-a-raw-install.h"

extern void hero_layer_free(void *block); /* `runtime/platform/hero_layer_alloc.h`'s */

static sigjmp_buf heroes_out;
static struct raw_install_action heroes_before;

static void heroes_interrupts(int sig) {
    syscall(SYS_rt_sigaction, sig, &heroes_before, NULL, sizeof heroes_before.mask);
    heroes_left = (uintptr_t)__builtin_frame_address(0);
    siglongjmp(heroes_out, 1);
}

/* 0 where the give-back was left by the jump, which the case expects. */
static __attribute__((noinline)) int64_t heroes_leaves(int64_t n) {
    long page = sysconf(_SC_PAGESIZE);
    char *two = mmap(NULL, (size_t)page * 2, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (two == MAP_FAILED || mprotect(two, (size_t)page, PROT_NONE) != 0) return n + 1000;
    if (sigsetjmp(heroes_out, 1) != 0) return n;
    syscall(SYS_rt_sigaction, SIGSEGV, NULL, &heroes_before, sizeof heroes_before.mask);
    raw_install(SIGSEGV, heroes_interrupts);
    hero_layer_free(two + page);
    return n + 2000;
}

#else

static __attribute__((noinline)) int64_t heroes_leaves(int64_t n) { return heroes_mark(n); }

#endif
