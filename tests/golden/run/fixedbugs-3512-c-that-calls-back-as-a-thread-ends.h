/* fixedbugs-3512-c-that-calls-back-as-a-thread-ends.h: C that keeps a function of the program's and calls it as the
 * thread that gave it ends, as a library does that lets a thread register its cleanup (defect 3512). Four places to keep
 * it: a thread key made as the program runs, after the runtime's own; one made before `main`, before the runtime's; the
 * destructor of a C++ `thread_local`, as the C library runs one; and, on Windows, whose word for all of them is `FlsAlloc`,
 * a fibre-local index in place of each. A key's destructor may set its key again and is then called in the next round,
 * `f3512_rounds` of them. */
#ifndef F3512_CALLS_BACK_AS_A_THREAD_ENDS
#define F3512_CALLS_BACK_AS_A_THREAD_ENDS
#include <setjmp.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#if defined(_WIN32)
#include <windows.h>
#else
#include <limits.h>
#include <pthread.h>
#include <signal.h>
#endif

typedef int64_t (*f3512_cb)(int64_t);
typedef struct F3512Kept {
    f3512_cb call;
    int64_t n;
    int64_t rounds; /* calls still to come */
    int64_t how;    /* one of F3512_* */
    int64_t round;  /* of its key's destructor, begun */
} F3512Kept;
enum { F3512_CALLED = 0, F3512_JUMPED = 1 };

static _Atomic int64_t f3512_sum = 0;
static _Atomic int64_t f3512_count = 0;
static _Thread_local jmp_buf f3512_env;

/* Calls `cb(n)` with values of its own standing across the call. */
static __attribute__((noinline)) int64_t f3512_through(f3512_cb cb, int64_t n) {
    volatile int64_t kept[4] = {n, n ^ 1, n ^ 2, n ^ 3}; /* of any `n`, the largest too */
    int64_t answer = cb(n);
    if (kept[0] != n || kept[1] != (n ^ 1) || kept[2] != (n ^ 2) || kept[3] != (n ^ 3)) abort();
    return answer;
}

/* The same while the program lends C `md`: all but 3.6 MiB of what its large values, the buffers it lends and the stacks
 * of its callbacks share, 1 GiB, so no such stack fits in what is left. */
static __attribute__((noinline)) int64_t f3512_through_beside(unsigned char *md, f3512_cb cb, int64_t n) {
    md[0] = 1;
    return f3512_through(cb, n);
}

/* C's own jump out of the callback that calls this, to the place its thread's end called it from. */
static __attribute__((noinline)) void f3512_throw(void) { longjmp(f3512_env, 1); }

static __attribute__((noinline)) int64_t f3512_try(f3512_cb cb, int64_t n) {
    if (setjmp(f3512_env) == 0) return f3512_through(cb, n);
    return 1000;
}

/* The end of the thread: the call, and whether there is another to come. */
static __attribute__((noinline)) int f3512_again(F3512Kept *k) {
    f3512_sum += k->how == F3512_JUMPED ? f3512_try(k->call, k->n) : f3512_through(k->call, k->n);
    f3512_count += 1;
    k->rounds -= 1;
    if (k->rounds > 0) return 1;
    free(k);
    return 0;
}

static F3512Kept *f3512_keep(f3512_cb cb, int64_t n, int64_t rounds, int64_t how) {
    F3512Kept *k = (F3512Kept *)malloc(sizeof *k);
    if (k == NULL) abort();
    k->call = cb;
    k->n = n;
    k->rounds = rounds;
    k->how = how;
    k->round = 0;
    return k;
}

#if defined(_WIN32)
static DWORD f3512_first_key, f3512_later_key, f3512_local_key;
static INIT_ONCE f3512_once = INIT_ONCE_STATIC_INIT;
/* Windows calls an index's callback once as the thread ends. */
static int64_t f3512_rounds(void) { return 1; }
static VOID WINAPI f3512_gone(PVOID k) {
    if (k != NULL) (void)f3512_again((F3512Kept *)k);
}
__attribute__((constructor)) static void f3512_before_main(void) { f3512_first_key = FlsAlloc(f3512_gone); }
static BOOL CALLBACK f3512_make(PINIT_ONCE once, PVOID a, PVOID *b) {
    (void)once;
    (void)a;
    (void)b;
    f3512_later_key = FlsAlloc(f3512_gone);
    f3512_local_key = FlsAlloc(f3512_gone);
    return TRUE;
}
static int64_t f3512_kept_in(DWORD key, F3512Kept *k) {
    if (!FlsSetValue(key, k)) abort();
    return k->n;
}
static void f3512_keys(void) { InitOnceExecuteOnce(&f3512_once, f3512_make, NULL, NULL); }
static int64_t f3512_kept_local(F3512Kept *k) {
    f3512_keys();
    return f3512_kept_in(f3512_local_key, k);
}
static int64_t f3512_held(void) { return 0; }
static __attribute__((noinline)) int64_t f3512_exit(int64_t n) {
    ExitThread((DWORD)n);
    return n;
}
static DWORD WINAPI f3512_c_body(LPVOID p) {
    F3512Kept *k = (F3512Kept *)p;
    f3512_keys();
    (void)f3512_kept_in(f3512_later_key, k);
    return 0;
}
static int64_t f3512_on_a_thread_of_c(f3512_cb cb, int64_t n) {
    HANDLE t = CreateThread(NULL, 0, f3512_c_body, f3512_keep(cb, n, 1, F3512_CALLED), 0, NULL);
    if (t == NULL) abort();
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);
    return f3512_sum;
}
#else
static pthread_key_t f3512_first_key, f3512_later_key, f3512_local_key;
static pthread_once_t f3512_once = PTHREAD_ONCE_INIT;
#if defined(PTHREAD_DESTRUCTOR_ITERATIONS)
static int64_t f3512_rounds(void) { return PTHREAD_DESTRUCTOR_ITERATIONS; }
#else
static int64_t f3512_rounds(void) { return _POSIX_THREAD_DESTRUCTOR_ITERATIONS; }
#endif
/* AddressSanitizer leaves a thread in the last round of its destructors, and on Linux holds every signal off itself from
 * there on: a thread of C alone reads 21 of the first 31 held then, and none before (run, 2026-12-27). */
#if defined(__linux__) && defined(__has_feature)
#if __has_feature(address_sanitizer)
#define F3512_ROUND_KEPT 1
#endif
#endif
#if defined(F3512_ROUND_KEPT)
static _Thread_local int64_t f3512_round = 0;
static void f3512_round_begins(F3512Kept *k) { f3512_round = k->round += 1; }
static int f3512_sanitizer_holds(void) { return f3512_round >= f3512_rounds(); }
#else
static void f3512_round_begins(F3512Kept *k) { k->round += 1; }
static int f3512_sanitizer_holds(void) { return 0; }
#endif
static void f3512_first_gone(void *k) {
    f3512_round_begins((F3512Kept *)k);
    if (f3512_again((F3512Kept *)k)) pthread_setspecific(f3512_first_key, k);
}
static void f3512_later_gone(void *k) {
    f3512_round_begins((F3512Kept *)k);
    if (f3512_again((F3512Kept *)k)) pthread_setspecific(f3512_later_key, k);
}
__attribute__((constructor)) static void f3512_before_main(void) {
    if (pthread_key_create(&f3512_first_key, f3512_first_gone) != 0) abort();
}
static void f3512_local_gone(void *k) {
    while (f3512_again((F3512Kept *)k)) {
    }
}
static void f3512_make(void) {
    if (pthread_key_create(&f3512_later_key, f3512_later_gone) != 0) abort();
    if (pthread_key_create(&f3512_local_key, f3512_local_gone) != 0) abort();
}
static int64_t f3512_kept_in(pthread_key_t key, F3512Kept *k) {
    if (pthread_setspecific(key, k) != 0) abort();
    return k->n;
}
static void f3512_keys(void) { pthread_once(&f3512_once, f3512_make); }
/* What a C++ compiler writes for a `thread_local` with a destructor. */
#if defined(__APPLE__)
extern void _tlv_atexit(void (*)(void *), void *);
static int64_t f3512_kept_local(F3512Kept *k) {
    int64_t n = k->n;
    _tlv_atexit(f3512_local_gone, k);
    return n;
}
#else
extern int __cxa_thread_atexit_impl(void (*)(void *), void *, void *) __attribute__((weak));
extern void *__dso_handle;
static int64_t f3512_kept_local(F3512Kept *k) {
    int64_t n = k->n;
    if (__cxa_thread_atexit_impl != NULL) {
        __cxa_thread_atexit_impl(f3512_local_gone, k, &__dso_handle);
        return n;
    }
    f3512_keys(); /* a C library that has none: musl's C++ library keeps them in a key of its own */
    return f3512_kept_in(f3512_local_key, k);
}
#endif
/* How many of the signals a program handles this thread holds off where C stands, none where the sanitizer does. */
static int64_t f3512_held(void) {
    static const int of[] = {SIGHUP, SIGINT, SIGTERM, SIGUSR1, SIGUSR2, SIGALRM, SIGCHLD, SIGPIPE};
    sigset_t now;
    int64_t held = 0;
    if (f3512_sanitizer_holds()) return 0;
    if (pthread_sigmask(SIG_BLOCK, NULL, &now) != 0) abort();
    for (unsigned i = 0; i < sizeof of / sizeof of[0]; i++) held += sigismember(&now, of[i]) == 1;
    return held;
}
static __attribute__((noinline)) int64_t f3512_exit(int64_t n) {
    pthread_exit(NULL);
    return n;
}
static void *f3512_c_body(void *p) {
    f3512_keys();
    (void)f3512_kept_in(f3512_later_key, (F3512Kept *)p);
    return NULL;
}
static int64_t f3512_on_a_thread_of_c(f3512_cb cb, int64_t n) {
    pthread_t t;
    if (pthread_create(&t, NULL, f3512_c_body, f3512_keep(cb, n, 1, F3512_CALLED)) != 0) abort();
    pthread_join(t, NULL);
    return f3512_sum;
}
#endif

/* The four places. Each answers `n`. */
static int64_t f3512_at_end(f3512_cb cb, int64_t n, int64_t rounds) {
    f3512_keys();
    return f3512_kept_in(f3512_later_key, f3512_keep(cb, n, rounds, F3512_CALLED));
}
static int64_t f3512_at_end_first(f3512_cb cb, int64_t n, int64_t rounds) {
    return f3512_kept_in(f3512_first_key, f3512_keep(cb, n, rounds, F3512_CALLED));
}
static int64_t f3512_at_end_jumping(f3512_cb cb, int64_t n, int64_t rounds) {
    f3512_keys();
    return f3512_kept_in(f3512_later_key, f3512_keep(cb, n, rounds, F3512_JUMPED));
}
static int64_t f3512_at_end_local(f3512_cb cb, int64_t n, int64_t rounds) {
    return f3512_kept_local(f3512_keep(cb, n, rounds, F3512_CALLED));
}

/* What the calls made as threads ended answered in all, and how many there were, since last asked. */
static int64_t f3512_answered(void) { return atomic_exchange_explicit(&f3512_sum, 0, memory_order_seq_cst); }
static int64_t f3512_called(void) { return atomic_exchange_explicit(&f3512_count, 0, memory_order_seq_cst); }
#endif
