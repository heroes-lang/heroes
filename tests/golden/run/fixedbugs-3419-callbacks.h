/* fixedbugs-3419-callbacks.h: C that calls a callback of the program's from a
 * function that needs no frame register, C that jumps over it or faults under
 * it, and C that takes away memory the program goes on to read (defect 3419).
 * At `-O2` the Windows x64 target gives `f3419_through` no frame register, so
 * what unwinds through it needs its stack pointer exact. */
#include <setjmp.h>
#include <stdint.h>
#include <string.h>
#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/mman.h>
#endif

typedef int64_t (*f3419_cb)(int64_t);

static _Thread_local jmp_buf f3419_env;

/* A page the system lets nobody read, kept mapped so that nothing else is
 * ever mapped there: never an address the case presumes unmapped, and above
 * the null window. */
static __attribute__((noinline)) void *f3419_refused_page(void) {
#if defined(_WIN32)
    return VirtualAlloc(NULL, 65536, MEM_RESERVE, PAGE_NOACCESS);
#else
    void *page = mmap(NULL, 65536, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0);
    return page == MAP_FAILED ? NULL : page;
#endif
}

/* Takes away 16 KiB inside the `len` bytes at `text`, so the program's next
 * read there faults where the program's own code runs; what was refused, or 0. */
static __attribute__((noinline)) int64_t f3419_refuse(const char *text, int64_t len) {
    uintptr_t from = ((uintptr_t)text + 16383) / 16384 * 16384;
    if (from + 16384 > (uintptr_t)text + (uintptr_t)len) return 0;
#if defined(_WIN32)
    DWORD before;
    return VirtualProtect((void *)from, 16384, PAGE_NOACCESS, &before) ? 16384 : 0;
#else
    return mprotect((void *)from, 16384, PROT_NONE) == 0 ? 16384 : 0;
#endif
}

/* A read of C's that faults where C runs. */
static __attribute__((noinline)) int64_t f3419_read_refused(void) { return *(volatile int64_t *)f3419_refused_page(); }

/* Calls `cb(n)` with values of its own standing across the call. */
static __attribute__((noinline)) int64_t f3419_through(f3419_cb cb, int64_t n) {
    volatile int64_t kept[4] = {n, n + 1, n + 2, n + 3};
    int64_t answer = cb(n);
    return answer + kept[n & 3];
}

/* The same at a save point one frame out: 1000 where something jumped here. */
static __attribute__((noinline)) int64_t f3419_try(f3419_cb cb, int64_t n) {
    if (setjmp(f3419_env) == 0) return f3419_through(cb, n);
    return 1000;
}

static __attribute__((noinline)) void f3419_throw(void) { longjmp(f3419_env, 1); }

/* A JUMP OF THIS FILE'S OWN, a few instructions as a coroutine library or an
 * interpreter carries them: the registers C keeps are put back, nothing is
 * unwound, and no hook of the runtime's hears of it, so it learns of the jump
 * only as C returns. The C library's `longjmp` is heard on every system, and
 * clang's `__builtin_longjmp` is no answer here: it has none for arm64, and on
 * Windows it faults under `-fsanitize=address,undefined` in a C program that
 * holds nothing of the runtime's (clang 23.1.1). */
#if defined(__APPLE__)
#define F3419_NAME(x) "_" #x
#else
#define F3419_NAME(x) #x
#endif
int f3419_mark_at(void *) __attribute__((returns_twice));
_Noreturn void f3419_leap_to(void *);
#if defined(__aarch64__)
__asm__(".text\n.p2align 2\n" F3419_NAME(f3419_mark_at) ":\n"
        "stp x19, x20, [x0]\nstp x21, x22, [x0, #16]\nstp x23, x24, [x0, #32]\n"
        "stp x25, x26, [x0, #48]\nstp x27, x28, [x0, #64]\nstp x29, x30, [x0, #80]\n"
        "mov x9, sp\nstr x9, [x0, #96]\n"
        "stp d8, d9, [x0, #112]\nstp d10, d11, [x0, #128]\nstp d12, d13, [x0, #144]\nstp d14, d15, [x0, #160]\n"
        "mov w0, #0\nret\n"
        ".p2align 2\n" F3419_NAME(f3419_leap_to) ":\n"
        "ldp x19, x20, [x0]\nldp x21, x22, [x0, #16]\nldp x23, x24, [x0, #32]\n"
        "ldp x25, x26, [x0, #48]\nldp x27, x28, [x0, #64]\nldp x29, x30, [x0, #80]\n"
        "ldr x9, [x0, #96]\nmov sp, x9\n"
        "ldp d8, d9, [x0, #112]\nldp d10, d11, [x0, #128]\nldp d12, d13, [x0, #144]\nldp d14, d15, [x0, #160]\n"
        "mov w0, #1\nret\n");
#elif defined(_WIN32)
__asm__(".text\n.p2align 4\nf3419_mark_at:\n"
        "movq (%rsp), %rax\nmovq %rax, (%rcx)\nleaq 8(%rsp), %rax\nmovq %rax, 8(%rcx)\n"
        "movq %rbx, 16(%rcx)\nmovq %rbp, 24(%rcx)\nmovq %rsi, 32(%rcx)\nmovq %rdi, 40(%rcx)\n"
        "movq %r12, 48(%rcx)\nmovq %r13, 56(%rcx)\nmovq %r14, 64(%rcx)\nmovq %r15, 72(%rcx)\n"
        "movups %xmm6, 80(%rcx)\nmovups %xmm7, 96(%rcx)\nmovups %xmm8, 112(%rcx)\nmovups %xmm9, 128(%rcx)\n"
        "movups %xmm10, 144(%rcx)\nmovups %xmm11, 160(%rcx)\nmovups %xmm12, 176(%rcx)\nmovups %xmm13, 192(%rcx)\n"
        "movups %xmm14, 208(%rcx)\nmovups %xmm15, 224(%rcx)\n"
        "xorl %eax, %eax\nretq\n"
        ".p2align 4\nf3419_leap_to:\n"
        "movq 16(%rcx), %rbx\nmovq 24(%rcx), %rbp\nmovq 32(%rcx), %rsi\nmovq 40(%rcx), %rdi\n"
        "movq 48(%rcx), %r12\nmovq 56(%rcx), %r13\nmovq 64(%rcx), %r14\nmovq 72(%rcx), %r15\n"
        "movups 80(%rcx), %xmm6\nmovups 96(%rcx), %xmm7\nmovups 112(%rcx), %xmm8\nmovups 128(%rcx), %xmm9\n"
        "movups 144(%rcx), %xmm10\nmovups 160(%rcx), %xmm11\nmovups 176(%rcx), %xmm12\nmovups 192(%rcx), %xmm13\n"
        "movups 208(%rcx), %xmm14\nmovups 224(%rcx), %xmm15\n"
        "movq 8(%rcx), %rsp\nmovl $1, %eax\njmpq *(%rcx)\n");
#else
__asm__(".text\n.p2align 4\nf3419_mark_at:\n"
        "movq (%rsp), %rax\nmovq %rax, (%rdi)\nleaq 8(%rsp), %rax\nmovq %rax, 8(%rdi)\n"
        "movq %rbx, 16(%rdi)\nmovq %rbp, 24(%rdi)\n"
        "movq %r12, 32(%rdi)\nmovq %r13, 40(%rdi)\nmovq %r14, 48(%rdi)\nmovq %r15, 56(%rdi)\n"
        "xorl %eax, %eax\nretq\n"
        ".p2align 4\nf3419_leap_to:\n"
        "movq 16(%rdi), %rbx\nmovq 24(%rdi), %rbp\n"
        "movq 32(%rdi), %r12\nmovq 40(%rdi), %r13\nmovq 48(%rdi), %r14\nmovq 56(%rdi), %r15\n"
        "movq 8(%rdi), %rsp\nmovl $1, %eax\njmpq *(%rdi)\n");
#endif
static _Thread_local uint64_t f3419_marked[30];

/* Calls `cb(n)`; 1000 where `f3419_leap` jumped here. */
static __attribute__((noinline)) int64_t f3419_mark(f3419_cb cb, int64_t n) {
    if (f3419_mark_at(f3419_marked) == 0) return f3419_through(cb, n);
    return 1000;
}

/* The same below 64 KiB of C's own, so that a callback called here has less
 * room on C's stack than its caller's stack has, and runs on that one. The
 * empty instructions, handed its address, keep the array standing at `-O2`. */
static __attribute__((noinline)) int64_t f3419_mark_low(f3419_cb cb, int64_t n) {
    char own[65536];
    __asm__ volatile("" : : "r"(own) : "memory");
    int64_t answer = f3419_mark(cb, n);
    __asm__ volatile("" : : "r"(own) : "memory");
    return answer;
}

static __attribute__((noinline)) void f3419_leap(void) { f3419_leap_to(f3419_marked); }

/* Calls `cb(n)`, which leaps, and once it has landed throws over its own
 * caller too, to `f3419_try`. */
static __attribute__((noinline)) int64_t f3419_mark_low_then_throw(f3419_cb cb, int64_t n) {
    int64_t answer = f3419_mark_low(cb, n);
    if (answer >= 1000) f3419_throw();
    return answer;
}

#if !defined(_WIN32)
#include <signal.h>
#include <sys/time.h>
/* Writes 3,000 bytes wherever the program stood. */
static void f3419_rang(int sig) {
    char room[3000];
    memset(room, 0x5a, sizeof room);
    __asm__ volatile("" : : "r"(room) : "memory");
    (void)sig;
}
#endif

/* An alarm every `every` microseconds, or none more where it is 0. Windows
 * has no such signal, and this does nothing there. */
static void f3419_alarms(int64_t every) {
#if defined(_WIN32)
    (void)every;
#else
    struct sigaction taken;
    memset(&taken, 0, sizeof taken);
    taken.sa_handler = f3419_rang;
    taken.sa_flags = SA_RESTART;
    sigaction(SIGALRM, &taken, 0);
    struct itimerval at = {{0, (int)every}, {0, (int)every}};
    setitimer(ITIMER_REAL, &at, 0);
#endif
}
