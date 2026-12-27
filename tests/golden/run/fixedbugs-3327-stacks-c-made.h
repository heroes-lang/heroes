/* Defect 3327: stacks C made, run out of under a function of the program that
 * did not run out of its own.
 *
 * `heroes_first` runs a callback on a coroutine `makecontext` started, on a
 * stack of 256 KiB with a page of no access below it. A callback runs on a
 * stack of the runtime's, and an earlier one's is used again: so the cases
 * call it with `quiet` first, and the stack `inner` runs on then lies above
 * every stack C maps after it, C's second one less than a mebibyte below.
 *
 * `heroes_second_co` runs C's own recursion out of a second coroutine's stack.
 * On x86-64 glibc's `makecontext` keeps the frame register `getcontext` saved,
 * so the second stack's outermost frame record names a frame of the first's.
 * `heroes_second_on` does it on a stack C switched to itself, its record naming
 * the frame that switched, as a trampoline onto another stack does: no
 * `makecontext` was handed that stack, so nothing of the runtime's names it.
 *
 * `heroes_under` does the last on a stack placed right under the one the
 * thread runs on, a page between them, where that place is free (Linux's
 * main thread), and anywhere else where it is not. The thread's own is as deep
 * as its limit lets it grow, which glibc answers and musl does not: musl gives
 * what is mapped so far, 132 KiB, and a stack placed under that lies inside
 * the thread's own, another shape. `keep` 0: C that keeps no frame record and
 * that no table describes, so the frame register still names the frame that
 * switched as the stack runs out.
 *
 * `heroes_told` runs one of the last two in a child process and reads what the
 * child said, and 0 is one report alone: the access refused, told by the
 * runtime with no function named, or, where a sanitizer's own handler tells the
 * fault in the runtime's place, its report of a stack that ran out. 1 where a
 * function is named. -1 where there is no child or it ended well, -3 where
 * nobody told the fault, -4 where the child was stopped by something else, as
 * musl's lack of `getcontext` stops it before any stack runs out. In a child,
 * because the system decides the signal it dies of, and the address in the
 * report is no run's twice. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <ucontext.h>
#include <unistd.h>

typedef int64_t (*heroes_cb)(int64_t);
#define HEROES_STACK ((size_t)256 << 10)
static ucontext_t heroes_home1, heroes_co1, heroes_home2, heroes_co2;
static heroes_cb heroes_fn;
static int64_t heroes_out;

int64_t heroes_on(char *top, int64_t (*fn)(int64_t), int64_t n);
int64_t heroes_bare(int64_t n);
#if defined(__x86_64__)
__asm__(".text\n.p2align 4\n.globl heroes_on\n.hidden heroes_on\n.type heroes_on,@function\nheroes_on:\n"
        "pushq %rbp\nmovq %rsp, %rbp\nmovq %rdi, %rsp\nmovq %rdx, %rdi\ncallq *%rsi\n"
        "movq %rbp, %rsp\npopq %rbp\nretq\n.size heroes_on, .-heroes_on\n"
        ".globl heroes_bare\n.hidden heroes_bare\n.type heroes_bare,@function\nheroes_bare:\n"
        "subq $264, %rsp\nmovq %rdi, (%rsp)\nincq %rdi\ncallq heroes_bare\naddq (%rsp), %rax\n"
        "addq $264, %rsp\nretq\n.size heroes_bare, .-heroes_bare\n");
#else
#if defined(__APPLE__)
#define HEROES_FN(name) ".p2align 2\n.globl _" name "\n.private_extern _" name "\n_" name ":\n"
#define HEROES_BL "bl _heroes_bare\n"
#else
#define HEROES_FN(name) ".p2align 4\n.globl " name "\n.hidden " name "\n.type " name ",%function\n" name ":\n"
#define HEROES_BL "bl heroes_bare\n"
#endif
__asm__(".text\n" HEROES_FN("heroes_on")
        "stp x29, x30, [sp, #-16]!\nmov x29, sp\nmov sp, x0\nmov x0, x2\nblr x1\n"
        "mov sp, x29\nldp x29, x30, [sp], #16\nret\n" HEROES_FN("heroes_bare")
        "sub sp, sp, #272\nstr x30, [sp]\nstr x0, [sp, #8]\nadd x0, x0, #1\n" HEROES_BL
        "ldr x30, [sp]\nadd sp, sp, #272\nret\n");
#endif

__attribute__((noinline)) static int64_t heroes_down(int64_t n) {
    volatile int64_t room[32];
    room[0] = n;
    if (n == 0) return 0;
    return heroes_down(n + 1) + room[0];
}

/* A stack of C's, its top one past its highest byte, a page of no access below
 * it: at `at` where that place is free and `at` is not NULL. */
static inline char *heroes_top(char *at) {
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    char *map = MAP_FAILED;
#if defined(MAP_FIXED_NOREPLACE)
    if (at != NULL) {
        map = mmap(at - HEROES_STACK - page, HEROES_STACK + page, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANON | MAP_FIXED_NOREPLACE, -1, 0);
    }
#else
    (void)at;
#endif
    if (map == MAP_FAILED) map = mmap(NULL, HEROES_STACK + page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (map == MAP_FAILED || mprotect(map, page, PROT_NONE) != 0) return NULL;
    return map + page + HEROES_STACK;
}

static void heroes_entry1(void) { heroes_out = heroes_fn(1); }
static void heroes_entry2(void) { heroes_out = heroes_down(1); }

static inline int64_t heroes_co(ucontext_t *home, ucontext_t *co, void (*entry)(void)) {
    char *top = heroes_top(NULL);
    if (top == NULL || getcontext(co) != 0) return -2;
    co->uc_stack.ss_sp = top - HEROES_STACK;
    co->uc_stack.ss_size = HEROES_STACK;
    co->uc_link = home;
    makecontext(co, entry, 0);
    if (swapcontext(home, co) != 0) return -3;
    return heroes_out;
}

static inline int64_t heroes_first(heroes_cb cb) {
    heroes_fn = cb;
    return heroes_co(&heroes_home1, &heroes_co1, heroes_entry1);
}

static inline int64_t heroes_second_co(int64_t n) { return heroes_co(&heroes_home2, &heroes_co2, heroes_entry2) + n; }

static inline int64_t heroes_second_on(int64_t n) {
    char *top = heroes_top(NULL);
    return top == NULL ? -2 : heroes_on(top, heroes_down, 1) + n;
}

static inline int64_t heroes_under(int64_t keep) {
    char *at = NULL;
#if defined(__linux__)
    pthread_attr_t attr;
    void *lo = NULL;
    size_t size = 0;
    if (pthread_getattr_np(pthread_self(), &attr) == 0) {
        pthread_attr_getstack(&attr, &lo, &size);
        pthread_attr_destroy(&attr);
#if !defined(__GLIBC__)
        struct rlimit most;
        if (getrlimit(RLIMIT_STACK, &most) == 0 && most.rlim_cur != RLIM_INFINITY && most.rlim_cur > size) {
            lo = (char *)lo + size - most.rlim_cur;
        }
#endif
        at = (char *)lo - (size_t)sysconf(_SC_PAGESIZE);
    }
#endif
    char *top = heroes_top(at);
    return top == NULL ? -2 : heroes_on(top, keep != 0 ? heroes_down : heroes_bare, 1);
}

static int heroes_said[2];
static pid_t heroes_child;

/* Whether this is the child: its stderr is the parent's to read. */
static inline int64_t heroes_split(void) {
    if (pipe(heroes_said) != 0) return -1;
    heroes_child = fork();
    if (heroes_child != 0) return heroes_child < 0 ? -1 : 0;
    dup2(heroes_said[1], 2);
    close(heroes_said[0]);
    close(heroes_said[1]);
    return 1;
}

#define HEROES_REFUSED "panic: an access to memory was refused at address "
static inline int64_t heroes_told(void) {
    static char said[1 << 16];
    size_t n = 0;
    ssize_t got = 0;
    int status = 0;
    close(heroes_said[1]);
    while (n < sizeof said - 1 && (got = read(heroes_said[0], said + n, sizeof said - 1 - n)) > 0) n += (size_t)got;
    said[n] = '\0';
    close(heroes_said[0]);
    if (waitpid(heroes_child, &status, 0) != heroes_child || (WIFEXITED(status) && WEXITSTATUS(status) == 0)) return -1;
    char *line = strstr(said, "panic: ");
    if (line == NULL) {
        /* AddressSanitizer's guard stands in place of the runtime's. Under
         * MemorySanitizer the runtime's stands, and hands a fault on no stack
         * it knows to the handler that was there before it, the sanitizer's;
         * a stack it takes for its own it tells itself, by a `panic: `. */
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
        if (strstr(said, "AddressSanitizer: stack-overflow") != NULL) return 0;
#elif __has_feature(memory_sanitizer)
        if (strstr(said, "MemorySanitizer: stack-overflow") != NULL) return 0;
#endif
#endif
        return -3;
    }
    line[strcspn(line, "\n")] = '\0';
    if (strstr(line, "stack exhausted in ") != NULL || strstr(line, ", under ") != NULL) return 1;
    return strncmp(line, HEROES_REFUSED, sizeof HEROES_REFUSED - 1) == 0 ? 0 : -4;
}
