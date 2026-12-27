/* fixedbugs-3527-c-that-calls-back-from-a-trap-as-a-thread-ends.h: a C library that stops itself with a trap as a
 * thread ends, and calls the program's function from the trap's handler. The one signal macOS still gives a thread
 * there is one its own instruction raises. POSIX's `sigaction`. */
#define _GNU_SOURCE 1
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
typedef int64_t (*f3527_trap_cb)(int64_t);
static f3527_trap_cb f3527_trap_call;
static _Atomic int64_t f3527_trap_answer = 0;
static pthread_key_t f3527_trap_key;
static pthread_once_t f3527_trap_once = PTHREAD_ONCE_INIT;
static void f3527_trap_handler(int s) {
    f3527_trap_answer = f3527_trap_call(s);
    _exit(3); /* past the trap: the program was not told */
}
static void f3527_trap_gone(void *p) {
    (void)p;
    __builtin_debugtrap();
}
static void f3527_trap_make(void) {
    struct sigaction a = {0};
    a.sa_handler = f3527_trap_handler;
    sigemptyset(&a.sa_mask);
    if (sigaction(SIGTRAP, &a, NULL) != 0 || pthread_key_create(&f3527_trap_key, f3527_trap_gone) != 0) abort();
}
static int64_t f3527_trap_at_end(f3527_trap_cb cb, int64_t n) {
    pthread_once(&f3527_trap_once, f3527_trap_make);
    f3527_trap_call = cb;
    if (pthread_setspecific(f3527_trap_key, &f3527_trap_key) != 0) abort();
    return n;
}
