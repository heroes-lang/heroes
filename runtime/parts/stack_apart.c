/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/stack_apart.c — a fault told from the runtime's own signal stack,
 * whatever alternate stack C gave the thread (design.md §1.12; defect 3508,
 * 2026-12-25). Needs stack.c above it, whose handler asks it; asked by
 * siginstall.c and os.c below.
 *
 * THE DEFECT. A C library gives the thread an alternate signal stack of its
 * own, for a handler of its own, and gives it 8,192 bytes, glibc's `SIGSTKSZ`
 * on x86-64 for thirty years. The runtime's handler ran wherever the kernel
 * delivered the fault, and there needs more: on Linux arm64 the kernel's
 * record takes 4,736 bytes of them and the report 4,400 to 5,700 more at
 * `-O2`, so a recursion, a null read in C and a refused access in C ended the
 * program at 139 with nothing said, where v0.7.0 said the first two. And where
 * C's own memory lay under its stack the report was told and that memory
 * written, up to 1,432 bytes of it.
 *
 * SO THE HANDLER LEAVES C'S STACK BEFORE IT WORKS: the 256 KiB signal stack
 * the thread was given as it began is still mapped once C has replaced it
 * (`hero_stack_alt`), and a thread C made, which was given none, is mapped one
 * then and there, as is a thread whose own still holds a handler of C's that
 * switched away from it and may be switched back to: judged on that one, a fault
 * wrote over the waiting handler's frame (Linux x86-64). What stays on C's is the
 * kernel's record, the entry's frames and the switch's 32 bytes, which 5,120
 * bytes hold on Linux arm64, the least that kernel takes, and the least the
 * emulated x86-64 image takes hold there, at `-O0` and `-O2` (2026-12-27).
 *
 * WHERE THE REPORT'S FRAMES WERE MADE SMALLER INSTEAD, nothing would be told
 * on the least stack Linux takes, 5,120 bytes on arm64: the kernel's record
 * leaves 384, and the walk of a fault's frames alone keeps a row of a table.
 *
 * THREE RULES OF THE MOVE.
 *
 * 1. The runtime's stack is named the thread's alternate one while the work
 *    runs there, and C's again before it is left. The kernel tells *on the
 *    alternate stack* by the stack pointer alone, so a signal taken by work
 *    moved off a stack still named was delivered at that stack's top, over the
 *    record and the frames the work goes back to (what defects
 *    d-lane-ci17triage-1 and -3 cost `parts/cbstack.c`'s hook); and
 *    `parts/sigguard.c`, which asks the kernel whether a handler stands there,
 *    has its answer. From before the switch until both are back every signal
 *    but a fault's is held.
 *
 * 2. A handler of C's, there before the runtime's, is never called from here.
 *    `tell` returns where it is to be asked (`HeroStackFault.ask`), and the
 *    caller asks it on C's own stack: Go's asks the kernel which stack it
 *    stands on, and a handler that leaves by a jump leaves nothing behind it on
 *    the runtime's.
 *
 * 3. Only where the thread stands on an alternate stack that is not the
 *    runtime's, which the record the kernel wrote says (`uc_stack`, right under
 *    `SS_AUTODISARM` too, where the kernel's own answer is that there is none).
 *    Anywhere else the work runs where it is, as it did: on the runtime's own
 *    stack, a second fault inside a report among them, and on the thread's,
 *    where C took the alternate stack away.
 *
 * LINUX ALONE. macOS refuses an alternate stack under 32,768 bytes, where every
 * report has its room, and Windows has none. Under AddressSanitizer the fault
 * is the sanitizer's to tell (`parts/stack.c`).
 *
 * WHAT IT DOES NOT REACH, said: a stack the kernel cannot write its record on,
 * its memory unmapped by C or too small for this processor's registers, where
 * the kernel ends the process itself and no handler runs. */

#if !defined(_WIN32)

#if defined(__linux__) && defined(HERO_CB_SWITCHED) && !defined(HERO_STACK_GUARD_YIELDS_TO_ASAN)
#define HERO_STACK_APART 1

/* `parts/cbstack.c`, included later: `fn(arg)` at `top`, and back; the first
 * word of `arg` is the switch's. */
void hero_cb_hook_switch(void *arg, void (*fn)(void *), uintptr_t top);

/* The move, kept at the top of the runtime's stack and not on C's. */
typedef struct {
    void *record;
    void (*tell)(void *);
    HeroStackFault *fault;
    char *own;
    void *alt;
    size_t alt_size;
    stack_t was;
    long named;
} HeroStackApart;

/* UNDER MEMORYSANITIZER WHAT RUNS ON C'S STACK IS BUILT UNINSTRUMENTED, and what
 * the kernel and it wrote is marked written on the runtime's: instrumented, the
 * signal wrapper's bookkeeping overran C's 8,192 bytes before the runtime had
 * left them, and the fault repeated for ever (Linux arm64, `-O0`,
 * 2026-12-27). */
#if defined(__has_feature)
#if __has_feature(memory_sanitizer)
#define HERO_STACK_MSAN 1
void __msan_unpoison(const volatile void *a, size_t size);
void __msan_unpoison_param(size_t n);
#endif
#endif
#if defined(HERO_STACK_MSAN)
#define HERO_STACK_BARE __attribute__((disable_sanitizer_instrumentation))
#else
#define HERO_STACK_BARE
#endif

/* `parts/siginstall.c`, included later: whether a handler of C's this thread
 * entered on `[lo, hi)` still stands there, switched away from. */
static bool hero_sig_stands_on(uintptr_t lo, uintptr_t hi);

/* The kernel's set of signals, a bit each: every one but a fault's and the C
 * library's own, 32 to 34, whose handlers run where the thread stands. */
#define HERO_STACK_SIGNAL(s) ((uint64_t)1 << ((s) - 1))
#define HERO_STACK_HELD                                                                                       \
    (~(HERO_STACK_SIGNAL(SIGSEGV) | HERO_STACK_SIGNAL(SIGBUS) | HERO_STACK_SIGNAL(SIGILL) |                    \
       HERO_STACK_SIGNAL(SIGFPE) | HERO_STACK_SIGNAL(SIGTRAP) | HERO_STACK_SIGNAL(32) | HERO_STACK_SIGNAL(33) | \
       HERO_STACK_SIGNAL(34)))

/* A system call made here and through no function of the C library's: the first
 * call of one is bound by the loader, whose own frames took 1,000 bytes of C's
 * stack on Linux arm64 (glibc 2.41, 2026-12-25), and musl's `sigaltstack`
 * refuses a stack the kernel takes and C may have named. The answer is the
 * kernel's, an error below 0; `errno` is not touched. */
HERO_STACK_BARE static inline long hero_stack_system(long number, uintptr_t a, uintptr_t b, uintptr_t c, uintptr_t d) {
#if defined(__aarch64__)
    register long x8 __asm__("x8") = number;
    register uintptr_t x0 __asm__("x0") = a, x1 __asm__("x1") = b, x2 __asm__("x2") = c, x3 __asm__("x3") = d;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2), "r"(x3) : "memory", "cc");
    return (long)x0;
#else
    long answer = number;
    register uintptr_t r10 __asm__("r10") = d;
    __asm__ volatile("syscall" : "+a"(answer) : "D"(a), "S"(b), "d"(c), "r"(r10) : "rcx", "r11", "memory", "cc");
    return answer;
#endif
}

/* `size` bytes mapped, or an error of the kernel's as an address no mapping has.
 * A call of its own with its words in the code, since on the least stack its
 * frame must fit what the entry's leave. Not the C library's `mmap`: called
 * here, which MemorySanitizer wraps, a null read on a thread C made still ended
 * silent on 8,192 bytes under it (Linux arm64, 2026-12-27). */
HERO_STACK_BARE static char *hero_stack_apart_map(size_t size) {
    char *mem;
#if defined(__aarch64__)
    __asm__ volatile("mov x1, %1\n\tmov x0, #0\n\tmov x2, %2\n\tmov x3, %3\n\tmov x4, #-1\n\tmov x5, #0\n\t"
                     "mov x8, %4\n\tsvc #0\n\tmov %0, x0"
                     : "=r"(mem)
                     : "r"(size), "i"(PROT_READ | PROT_WRITE), "i"(MAP_PRIVATE | MAP_ANONYMOUS), "i"(SYS_mmap)
                     : "x0", "x1", "x2", "x3", "x4", "x5", "x8", "memory", "cc");
#else
    __asm__ volatile("xorl %%edi, %%edi\n\tmovl %2, %%edx\n\tmovl %3, %%r10d\n\tmovq $-1, %%r8\n\t"
                     "xorl %%r9d, %%r9d\n\tmovl %4, %%eax\n\tsyscall"
                     : "=&a"(mem)
                     : "S"(size), "i"(PROT_READ | PROT_WRITE), "i"(MAP_PRIVATE | MAP_ANONYMOUS), "i"(SYS_mmap)
                     : "rdi", "rdx", "r8", "r9", "r10", "rcx", "r11", "memory", "cc");
#endif
    return mem;
}

/* On the runtime's stack. */
HERO_STACK_BARE static void hero_stack_apart_on(void *arg) {
    HeroStackApart *a = (HeroStackApart *)arg;
    int kept = errno;
    stack_t own = {.ss_sp = a->own, .ss_flags = 0, .ss_size = HERO_STACK_ALT_BYTES};
    a->named = hero_stack_system(SYS_sigaltstack, (uintptr_t)&own, (uintptr_t)&a->was, 0, 0);
#if defined(HERO_STACK_MSAN)
    __msan_unpoison(a->fault, sizeof *a->fault);
    __msan_unpoison(a->fault->si, sizeof *a->fault->si);
    __msan_unpoison(a->fault->ctx, sizeof(ucontext_t));
    __msan_unpoison_param(1);
#endif
    a->tell(a->fault);
    errno = kept;
}

HERO_STACK_BARE static int hero_stack_apart(void (*tell)(void *), HeroStackFault *fault) {
    const stack_t *at = &((const ucontext_t *)fault->ctx)->uc_stack;
    uintptr_t here = (uintptr_t)__builtin_frame_address(0);
    char *mem = (char *)hero_stack_alt;
    if (here - (uintptr_t)at->ss_sp >= at->ss_size || here - (uintptr_t)mem < hero_stack_alt_size) return 0;
    size_t page = hero_stack_alt_size - HERO_STACK_ALT_BYTES;
    if (mem == NULL || hero_sig_stands_on((uintptr_t)mem, (uintptr_t)mem + hero_stack_alt_size)) {
        page = hero_page_size();
        mem = hero_stack_apart_map(page + HERO_STACK_ALT_BYTES);
        if ((uintptr_t)mem >= (uintptr_t)-4095) return 0;
        if (hero_stack_system(SYS_mprotect, (uintptr_t)mem, page, PROT_NONE, 0) != 0) {
            hero_stack_system(SYS_munmap, (uintptr_t)mem, page + HERO_STACK_ALT_BYTES, 0, 0);
            return 0;
        }
    }
    HeroStackApart *a = (HeroStackApart *)(void *)(mem + page + HERO_STACK_ALT_BYTES) - 1;
    uint64_t mask = HERO_STACK_HELD;
    hero_stack_system(SYS_rt_sigprocmask, SIG_BLOCK, (uintptr_t)&mask, (uintptr_t)&mask, sizeof mask);
    a->tell = tell;
    a->fault = fault;
    a->own = mem + page;
    a->alt = hero_stack_alt;
    a->alt_size = hero_stack_alt_size;
    hero_stack_alt = mem;
    hero_stack_alt_size = page + HERO_STACK_ALT_BYTES;
    hero_cb_hook_switch(a, hero_stack_apart_on, (uintptr_t)a);
    hero_stack_alt = a->alt;
    hero_stack_alt_size = a->alt_size;
    if (a->named == 0) hero_stack_system(SYS_sigaltstack, (uintptr_t)&a->was, 0, 0, 0);
    hero_stack_system(SYS_rt_sigprocmask, SIG_SETMASK, (uintptr_t)&mask, 0, sizeof mask);
    if (hero_stack_alt != mem && a->named == 0) {
        hero_stack_system(SYS_munmap, (uintptr_t)mem, page + HERO_STACK_ALT_BYTES, 0, 0);
    }
    return 1;
}

/* The first question of a fault the kernel hands this runtime
 * (`parts/siginstall.c`): judged on the runtime's stack where it was taken on
 * one of C's, and 1 where nothing is left to ask. */
HERO_STACK_BARE static int hero_stack_first(int signum, siginfo_t *si, void *ctx) {
    HeroStackFault f = {signum, si, ctx, HERO_STACK_ASK_NOBODY, 0};
    return hero_stack_apart(hero_stack_judge, &f) && f.ask == HERO_STACK_ASK_NOBODY;
}
#else
static int hero_stack_apart(void (*tell)(void *), HeroStackFault *fault) {
    (void)tell;
    (void)fault;
    return 0;
}
#endif

#endif
