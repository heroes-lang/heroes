/* Defect 2863: the program's own C for defect 2552's cases, which order a
 * thread against `main`'s return by what each side waits on, never by how
 * long each sleeps. Until 2026-12-03 a case's thread slept 1 to 2 s and its
 * `main` 200 to 500 ms, so the count `main`'s end tells, `N of them still
 * running`, was a race a loaded leg could lose (the CI's Windows leg lost one
 * at `-O2`, step 183b).
 *
 * - `worker_reached` is called by the thread where the case needs it to stand
 *   when `main` returns: its `str` built, its lease taken, its work done.
 * - `wait_reached` waits until it has.
 * - `wait_ended` waits until it has and its thread has ENDED, the system's
 *   join of it, which comes after the runtime marked it finished
 *   (`runtime/parts/spawn.c`, `hero_spawn_leave`, which runs before the
 *   thread's start function returns): the one end a program can wait on
 *   without the `wait` these cases leave out. The runtime never joins a
 *   thread nobody waited for, so this join is the thread's only one.
 * - `hold` keeps the calling thread for as long as the process lives, on a
 *   condition nothing signals, so it is still running when `main` returns,
 *   at every level and on every leg.
 *
 * One worker a program; nothing here allocates or prints. The same bytes
 * stand in `tests/golden/run/` and in the two `.case/` folders of defect 2552
 * that bind it, since a case's headers are read from its own folder. */
#include <pthread.h>
#include <stdint.h>

static pthread_mutex_t ordered_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t ordered_moved = PTHREAD_COND_INITIALIZER;
static pthread_cond_t ordered_never = PTHREAD_COND_INITIALIZER;
static int ordered_reached = 0;
static pthread_t ordered_worker;

/* 0, once `main` has been told the worker stands where the case needs it. */
static inline int64_t worker_reached(void) {
    pthread_mutex_lock(&ordered_lock);
    ordered_worker = pthread_self();
    ordered_reached = 1;
    pthread_cond_broadcast(&ordered_moved);
    pthread_mutex_unlock(&ordered_lock);
    return 0;
}

/* 0, once the worker has called `worker_reached`. */
static inline int64_t wait_reached(void) {
    pthread_mutex_lock(&ordered_lock);
    while (!ordered_reached) pthread_cond_wait(&ordered_moved, &ordered_lock);
    pthread_mutex_unlock(&ordered_lock);
    return 0;
}

/* 0, once the worker has called `worker_reached` and its thread has ended;
 * the system's own number where it refused the join. */
static inline int64_t wait_ended(void) {
    (void)wait_reached();
    return (int64_t)pthread_join(ordered_worker, NULL);
}

/* Never returns: the calling thread waits on a condition nothing signals. */
static inline int64_t hold(void) {
    pthread_mutex_lock(&ordered_lock);
    for (;;) pthread_cond_wait(&ordered_never, &ordered_lock);
}
