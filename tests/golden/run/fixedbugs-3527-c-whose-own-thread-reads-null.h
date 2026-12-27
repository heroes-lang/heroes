/* fixedbugs-3527-c-whose-own-thread-reads-null.h: a C library whose own thread reads through a null pointer, with no
 * handler of its own for it. */
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
static int *volatile f3527_nothing = NULL;
static void *f3527_reads(void *p) {
    *(int64_t *)p = *f3527_nothing;
    return p;
}
static int64_t f3527_own_thread_reads(int64_t n) {
    pthread_t t;
    if (pthread_create(&t, NULL, f3527_reads, &n) != 0 || pthread_join(t, NULL) != 0) abort();
    return n;
}
