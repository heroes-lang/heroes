/* Defect 3508: a handler C installed before the runtime's, for a fault C's own
 * library makes on purpose and recovers, on C's own alternate stack of 8 KiB.
 *
 * The constructor installs it before `main`, `SA_ONSTACK`, SIGUSR1 in its
 * mask. It keeps what it was called with: whether its frame lies on C's stack
 * and the kernel says the thread stands on that one, the signals held, and
 * whether the context is the one the fault interrupted, its stack pointer
 * below the frame that made the fault; then it leaves by a jump
 * (`heroes_recover`, 0) or steps the program over the access by the context
 * the kernel resumes from (1, on Linux; a jump elsewhere). A fault that is not
 * C's own is passed to whoever is asked next: under AddressSanitizer, whose
 * handler this one took the place of, that is the sanitizer's, put back. */
#define HEROES_HANDLED 1
#include "fixedbugs-3508-an-alternate-stack-of-c-s.h"

static sigjmp_buf heroes_back;
static volatile sig_atomic_t heroes_wants, heroes_steps, heroes_there, heroes_named, heroes_held, heroes_its;
static volatile uintptr_t heroes_frame;
static char *volatile heroes_shut;
static struct sigaction heroes_was;

static void heroes_prior(int sig, siginfo_t *si, void *context) {
    char *here = __builtin_frame_address(0);
    stack_t now;
    sigset_t mask;
    ucontext_t *uc = (ucontext_t *)context;
    if (!heroes_wants) {
#if defined(HEROES_ASAN)
        sigaction(sig, &heroes_was, NULL);
#endif
        return;
    }
    heroes_there += here >= heroes_low && here < heroes_low + heroes_size;
    heroes_named += sigaltstack(NULL, &now) == 0 && now.ss_sp == (void *)heroes_low && (now.ss_flags & SS_ONSTACK) != 0;
    pthread_sigmask(SIG_SETMASK, NULL, &mask);
    heroes_held += sigismember(&mask, SIGUSR1) == 1 && sigismember(&mask, sig) == 1 && sigismember(&mask, SIGUSR2) == 0 &&
                   sigismember(&mask, SIGALRM) == 0;
    heroes_wants = 0;
#if defined(__linux__) && defined(__aarch64__)
    heroes_its += si->si_addr == (void *)heroes_shut && uc->uc_mcontext.sp <= heroes_frame && uc->uc_mcontext.sp > heroes_frame - 4096;
    if (heroes_steps) {
        uc->uc_mcontext.pc += 4;
        return;
    }
#elif defined(__linux__) && defined(__x86_64__)
    heroes_its += si->si_addr == (void *)heroes_shut && (uintptr_t)uc->uc_mcontext.gregs[REG_RSP] <= heroes_frame &&
                  (uintptr_t)uc->uc_mcontext.gregs[REG_RSP] > heroes_frame - 4096;
    if (heroes_steps) {
        uc->uc_mcontext.gregs[REG_RIP] += 2;
        return;
    }
#else
    (void)uc;
    heroes_its += si->si_addr == (void *)heroes_shut;
#endif
    siglongjmp(heroes_back, 1);
}

__attribute__((constructor)) static void heroes_first_here(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = heroes_prior;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaddset(&sa.sa_mask, SIGUSR1);
    sigaction(SIGBUS, &sa, NULL);
    sigaction(SIGSEGV, &sa, &heroes_was);
}

/* One access C recovers: an instruction of a known length, that the handler
 * may step over. */
__attribute__((noinline)) static void heroes_touch(char *at) {
    heroes_frame = (uintptr_t)__builtin_frame_address(0);
#if defined(__aarch64__)
    __asm__ volatile("ldrb w9, [%0]" : : "r"(at) : "x9", "memory");
#else
    __asm__ volatile("movb (%0), %%cl" : : "a"(at) : "rcx", "memory");
#endif
}

static inline int64_t heroes_recover(int64_t times, int64_t steps) {
    volatile int64_t back = 0;
    heroes_there = heroes_named = heroes_held = heroes_its = 0;
    if (heroes_shut == NULL) heroes_shut = mmap(NULL, 65536, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0);
    for (volatile int64_t i = 0; i < times; i++) {
        heroes_steps = (sig_atomic_t)steps;
        heroes_wants = 1;
        if (sigsetjmp(heroes_back, 1) == 0) heroes_touch(heroes_shut);
        back += heroes_wants == 0;
    }
    return back;
}
static inline int64_t heroes_stood(int64_t of) {
    return of == 0 ? heroes_there : of == 1 ? heroes_named : of == 2 ? heroes_held : heroes_its;
}
