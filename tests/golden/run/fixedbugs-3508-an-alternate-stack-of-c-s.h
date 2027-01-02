/* Defect 3508: an alternate signal stack C gave the thread, and what a fault
 * says on it.
 *
 * `heroes_child(from, bytes, how)` forks. The child, 1, has its stderr read by
 * the parent and stands with an alternate stack of `bytes` C set, none where
 * `bytes` is 0, or, where the system refuses so few, twice as many until it
 * takes them. `how` says what lies under it: 0, a page of no access; 1, 64 KiB
 * of C's own memory, marked; 2, the rest of its page, 512 bytes or more, for
 * the least the system takes, where the kernel's own record may leave less than
 * a function's frame; no less than that record has on this processor and 384
 * bytes (`heroes_recorded`), since x86-64's takes 2,048 where the record of a
 * processor with wider registers does not fit, and ends the process there with
 * no handler run. Or how C set it: 3, `SS_AUTODISARM` where the system has
 * it; 4, set and then the one before given back; 5, set and then disabled,
 * the fault then told on the thread's own stack with its calls. That child may
 * open no file, or its calls would go into the one `heroes run` reads of its
 * own program; its report names no function then on Linux.
 * `from` 1: nothing is set here, `heroes_set` sets it where the fault is.
 *
 * `heroes_first(words)` waits for the child and keeps what it said and how it
 * ended: `told` where the report's first line is `words`, whose `*` stands for
 * anything, and else that line. `heroes_again()` waits for the next child and
 * compares: `told whole` where every byte and the ending are the first one's.
 * An address is no run's twice, so the digits of one are read as one mark.
 * `heroes_written()` counts what is no longer as C left it.
 *
 * In a child because the system decides the signal it dies of. Under
 * AddressSanitizer the fault is the sanitizer's to tell, on whatever stack C
 * set, and takes more than C's: C sets 256 KiB there, and what is read and
 * compared is the kind of error the sanitizer names. Under MemorySanitizer the
 * runtime tells its own but two, a refused access and a null read on a thread
 * C made, which the sanitizer's handler, there before the runtime's, is asked
 * first and takes: C sets 256 KiB for those (`heroes_roomy`), as it does for a
 * handler of its own (`HEROES_HANDLED`), which is instrumented there. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <errno.h>
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define HEROES_ASAN 1
#define HEROES_SANITIZER "AddressSanitizer: "
/* The report names no function: what is read of it is the kind of error, and in
 * Linux x86-64 the sanitizer's own child, forked to start the program it asks
 * for the names, went round for ever in a run of the CI's (2026-12-28) and in
 * most of them emulated, with C alone over this header too (clang 22.1.8:
 * 6 of 6, and none of 4 with no names asked for). */
__attribute__((used, visibility("default"), no_sanitize("address", "undefined"))) const char *
__asan_default_options(void) {
    return "symbolize=0";
}
#elif __has_feature(memory_sanitizer)
#define HEROES_MSAN 1
#define HEROES_SANITIZER "MemorySanitizer: "
#endif
#endif
#define HEROES_UNDER ((size_t)64 << 10)
#define HEROES_SAID ((size_t)1 << 16)

typedef int64_t (*heroes_cb)(int64_t);
static char *heroes_low;
static size_t heroes_size, heroes_under;
static int64_t heroes_how;
static int heroes_pipe[2];
static pid_t heroes_pid;

/* What the kernel's own record of a signal takes of an alternate stack on this
 * processor: the lower of the two addresses a handler is given, on a stack of
 * 256 KiB. Read, since Linux's `AT_MINSIGSTKSZ` is not said by every kernel. */
static char *volatile heroes_record;
static void heroes_records(int sig, siginfo_t *si, void *context) {
    (void)sig;
    heroes_record = (char *)si < (char *)context ? (char *)si : (char *)context;
}
static inline size_t heroes_recorded(void) {
    static size_t known;
    size_t size = (size_t)256 << 10;
    struct sigaction sa, had;
    stack_t ss, was;
    if (known != 0) return known;
    memset(&ss, 0, sizeof ss);
    memset(&sa, 0, sizeof sa);
    ss.ss_size = size;
    ss.ss_sp = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    sa.sa_sigaction = heroes_records;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    if (ss.ss_sp == MAP_FAILED || sigaltstack(&ss, &was) != 0) return 0;
    if (sigaction(SIGURG, &sa, &had) == 0 && raise(SIGURG) == 0 && sigaction(SIGURG, &had, NULL) == 0) {
        known = (size_t)((char *)ss.ss_sp + size - heroes_record);
    }
    sigaltstack(&was, NULL);
    munmap(ss.ss_sp, size);
    return known;
}

/* The memory of an alternate stack of `bytes`, or of the fewest the system
 * takes, shared so that the parent reads what the child left of it. */
static inline int64_t heroes_map(int64_t bytes) {
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    heroes_size = (size_t)bytes;
#if defined(HEROES_ASAN) || (defined(HEROES_MSAN) && defined(HEROES_HANDLED))
    if (heroes_size < (size_t)256 << 10) heroes_size = (size_t)256 << 10;
#endif
    while (heroes_how == 2 && heroes_size < heroes_recorded() + 384) heroes_size *= 2;
    for (; heroes_size <= (size_t)1 << 24; heroes_size *= 2) {
        heroes_under = heroes_how == 1 ? HEROES_UNDER : 0;
        if (heroes_how == 2) heroes_under = 512 + (page - (heroes_size + 512) % page) % page;
        size_t whole = page + (heroes_under + heroes_size + page - 1) / page * page;
        char *map = mmap(NULL, whole, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANON, -1, 0);
        if (map == MAP_FAILED || mprotect(map, page, PROT_NONE) != 0) return -1;
        memset(map + page, 0x5a, whole - page);
        heroes_low = map + page + heroes_under;
        stack_t ss, was;
        memset(&ss, 0, sizeof ss);
        ss.ss_sp = heroes_low;
        ss.ss_size = heroes_size;
        if (sigaltstack(&ss, &was) == 0) return sigaltstack(&was, NULL);
        munmap(map, whole);
        if (errno != ENOMEM) return -1;
    }
    return -1;
}

/* C's alternate stack set on the calling thread, `how` it was asked; a second
 * thread's is memory of its own. */
static inline int64_t heroes_set(int64_t n) {
    static _Atomic int taken = 0;
    stack_t ss, was;
    if (heroes_size == 0) return n;
    memset(&ss, 0, sizeof ss);
    ss.ss_sp = heroes_low;
    if (atomic_fetch_add(&taken, 1) > 0) {
        size_t page = (size_t)sysconf(_SC_PAGESIZE);
        char *map = mmap(NULL, page + heroes_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
        if (map == MAP_FAILED || mprotect(map, page, PROT_NONE) != 0) _exit(96);
        ss.ss_sp = map + page;
    }
    ss.ss_size = heroes_size;
#if defined(SS_AUTODISARM)
    if (heroes_how == 3) ss.ss_flags = (int)SS_AUTODISARM;
#endif
    if (sigaltstack(&ss, &was) != 0) _exit(97);
    if (heroes_how == 4 && sigaltstack(&was, NULL) != 0) _exit(98);
    ss.ss_flags = SS_DISABLE;
    if (heroes_how == 5 && sigaltstack(&ss, NULL) != 0) _exit(99);
    struct rlimit none = {3, 3};
    if (heroes_how == 5) setrlimit(RLIMIT_NOFILE, &none);
    return n;
}

static inline int64_t heroes_child(int64_t from, int64_t bytes, int64_t how) {
    heroes_how = how;
    heroes_size = 0;
    if ((bytes != 0 && heroes_map(bytes) != 0) || pipe(heroes_pipe) != 0) return -1;
    fflush(NULL);
    heroes_pid = fork();
    if (heroes_pid != 0) return heroes_pid < 0 ? -1 : 0;
    dup2(heroes_pipe[1], 2);
    close(heroes_pipe[0]);
    close(heroes_pipe[1]);
    if (from == 0) heroes_set(0);
    return 1;
}

/* What the child said, an address's digits as one mark; under AddressSanitizer
 * the kind of error alone. */
static size_t heroes_read(char *said) {
    static char raw[HEROES_SAID];
    size_t n = 0, k = 0;
    ssize_t got = 0;
    while (n < sizeof raw - 1 && (got = read(heroes_pipe[0], raw + n, sizeof raw - 1 - n)) > 0) n += (size_t)got;
    raw[n] = '\0';
    close(heroes_pipe[0]);
#if defined(HEROES_SANITIZER)
    const char *kind = strstr(raw, HEROES_SANITIZER);
    size_t name = sizeof HEROES_SANITIZER - 1;
    if (kind != NULL) return (size_t)snprintf(said, HEROES_SAID, "%.*s", (int)(strcspn(kind + name, " \n") + name), kind);
#endif
    for (size_t i = 0; i < n;) {
        size_t digits = strncmp(raw + i, "0x", 2) == 0 ? strspn(raw + i + 2, "0123456789abcdef") : 0;
        if (digits > 6) {
            memcpy(said + k, "<address>", 9);
            k += 9;
            i += digits + 2;
        } else {
            said[k++] = raw[i++];
        }
    }
    said[k] = '\0';
    return k;
}

static char heroes_one[HEROES_SAID * 2], heroes_now[HEROES_SAID * 2], heroes_line[512];
static int heroes_one_status;

/* What this child said, in `said`, and how it ended; NULL, or what went wrong. */
static const char *heroes_ended(char *said, int *status) {
    close(heroes_pipe[1]);
    size_t n = heroes_read(said);
    if (waitpid(heroes_pid, status, 0) != heroes_pid) return "NO CHILD ENDED";
    if (n != 0) return NULL;
    snprintf(heroes_line, sizeof heroes_line, "NOTHING SAID, status %d", *status);
    return heroes_line;
}

static inline const char *heroes_first(const char *words) {
    const char *wrong = heroes_ended(heroes_one, &heroes_one_status);
    if (wrong != NULL) return wrong;
#if defined(HEROES_ASAN)
    if (strncmp(heroes_one, HEROES_SANITIZER, sizeof HEROES_SANITIZER - 1) == 0) return "told";
#elif defined(HEROES_MSAN)
    if (strcmp(heroes_one, HEROES_SANITIZER "SEGV") == 0) return "told";
#endif
    size_t n = strcspn(heroes_one, "\n"), head = strcspn(words, "*"), tail = strlen(words + head);
    if (tail > 0) tail -= 1;
    if (n >= head + tail && strncmp(heroes_one, words, head) == 0 &&
        strncmp(heroes_one + n - tail, words + strlen(words) - tail, tail) == 0) {
        return "told";
    }
    snprintf(heroes_line, sizeof heroes_line, "%.*s", (int)n, heroes_one);
    return heroes_line;
}

static inline const char *heroes_again(void) {
    int status = 0;
    const char *wrong = heroes_ended(heroes_now, &status);
    if (wrong != NULL) return wrong;
    if (strcmp(heroes_one, heroes_now) != 0) return "TOLD OTHERWISE";
    return status == heroes_one_status ? "told whole" : "told whole, ENDED OTHERWISE";
}

/* How many bytes of C's own memory under its stack are not as C left them. */
static inline int64_t heroes_written(void) {
    int64_t n = 0;
    for (size_t i = 0; i < heroes_under; i++) n += *(heroes_low - 1 - i) != 0x5a;
    return n;
}

__attribute__((noinline)) static int64_t heroes_null(int64_t at) { return *(volatile int64_t *)(uintptr_t)(at * 8); }
/* Under MemorySanitizer, in place of C's alternate stack one of 256 KiB, where
 * the fault is asked of the sanitizer's handler first. */
static inline void heroes_roomy(void) {
#if defined(HEROES_MSAN)
    stack_t more;
    memset(&more, 0, sizeof more);
    more.ss_size = (size_t)256 << 10;
    more.ss_sp = mmap(NULL, more.ss_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (heroes_size != 0 && sigaltstack(&more, NULL) != 0) _exit(95);
#endif
}
__attribute__((noinline)) static int64_t heroes_refused(int64_t at) {
    char *map = mmap(NULL, 65536, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0);
    heroes_roomy();
    return ((volatile char *)map)[at];
}
__attribute__((noinline)) static int64_t heroes_abort(int64_t n) {
    if (n > 0) abort();
    return n;
}

/* The function C is handed, called back once C's alternate stack is set. */
static inline int64_t heroes_calls(heroes_cb cb, int64_t n) {
    heroes_set(0);
    return cb(n);
}

/* A thread C makes, which sets C's alternate stack and reads through null. */
static void *heroes_body(void *n) {
    heroes_set(0);
    heroes_roomy();
    return (void *)(intptr_t)heroes_null((int64_t)(intptr_t)n);
}
static inline int64_t heroes_thread(int64_t n) {
    pthread_t t;
    if (pthread_create(&t, NULL, heroes_body, (void *)(intptr_t)n) != 0) return -1;
    pthread_join(t, NULL);
    return n;
}
