/* fixedbugs-3527-c-that-detaches-the-thread-it-is-called-on.h: a C library that thinks the thread it is called on its
 * own, and detaches it; as the thread ends it calls the program back, once the program has waited for the thread, or,
 * as here, never, the program having been stopped at that wait. POSIX's `pthread_detach`. */
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
typedef int64_t (*f3527_detach_cb)(int64_t);
static pthread_key_t f3527_detach_key;
static pthread_once_t f3527_detach_once = PTHREAD_ONCE_INIT;
static f3527_detach_cb f3527_detach_call;
static _Atomic int f3527_ending = 0, f3527_waited = 0;
static _Atomic int64_t f3527_detach_answer = 0;
static void f3527_detach_gone(void *p) {
    (void)p;
    f3527_ending = 1;
    while (!f3527_waited) usleep(1000);
    f3527_detach_answer = f3527_detach_call(41);
}
static void f3527_detach_make(void) {
    if (pthread_key_create(&f3527_detach_key, f3527_detach_gone) != 0) abort();
}
static int64_t f3527_detaches(f3527_detach_cb cb, int64_t n) {
    pthread_once(&f3527_detach_once, f3527_detach_make);
    f3527_detach_call = cb;
    if (pthread_setspecific(f3527_detach_key, &f3527_detach_key) != 0 || pthread_detach(pthread_self()) != 0) abort();
    return n;
}
/* Returns once the thread detached is at its end, inside C. */
static int64_t f3527_until_it_ends(void) {
    while (!f3527_ending) usleep(1000);
    return 0;
}
static int64_t f3527_let_it_end(void) {
    f3527_waited = 1;
    while (f3527_detach_answer == 0) usleep(1000);
    return f3527_detach_answer;
}
