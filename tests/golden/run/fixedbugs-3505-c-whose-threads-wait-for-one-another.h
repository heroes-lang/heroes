/* fixedbugs-3505-c-whose-threads-wait-for-one-another.h: C that keeps threads alive together, each waiting until all
 * have come, and that lets at most 100 of them call back at once (defect 3505), so the program never asks the room for
 * more stacks than it holds, whatever the system does with the threads. */
#include <stdint.h>
#if defined(_WIN32)
#include <windows.h>
static SRWLOCK f3505_lock = SRWLOCK_INIT;
static CONDITION_VARIABLE f3505_all = CONDITION_VARIABLE_INIT, f3505_free = CONDITION_VARIABLE_INIT;
#define F3505_TAKE() AcquireSRWLockExclusive(&f3505_lock)
#define F3505_DROP() ReleaseSRWLockExclusive(&f3505_lock)
#define F3505_WAIT(c) SleepConditionVariableSRW(&(c), &f3505_lock, INFINITE, 0)
#define F3505_WAKE_ALL(c) WakeAllConditionVariable(&(c))
#else
#include <pthread.h>
static pthread_mutex_t f3505_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t f3505_all = PTHREAD_COND_INITIALIZER, f3505_free = PTHREAD_COND_INITIALIZER;
#define F3505_TAKE() pthread_mutex_lock(&f3505_lock)
#define F3505_DROP() pthread_mutex_unlock(&f3505_lock)
#define F3505_WAIT(c) pthread_cond_wait(&(c), &f3505_lock)
#define F3505_WAKE_ALL(c) pthread_cond_broadcast(&(c))
#endif
static int64_t f3505_here, f3505_round, f3505_inside;

/* Returns once `n` threads have called it, and is then ready for the next `n`. */
static __attribute__((noinline)) void f3505_meet(int64_t n) {
    F3505_TAKE();
    int64_t round = f3505_round;
    f3505_here += 1;
    if (f3505_here == n) {
        f3505_here = 0;
        f3505_round += 1;
        F3505_WAKE_ALL(f3505_all);
    }
    while (round == f3505_round) F3505_WAIT(f3505_all);
    F3505_DROP();
}

/* Around a call that calls back: a hundred threads between the two, the others wait. */
static __attribute__((noinline)) void f3505_enter(void) {
    F3505_TAKE();
    while (f3505_inside == 100) F3505_WAIT(f3505_free);
    f3505_inside += 1;
    F3505_DROP();
}
static __attribute__((noinline)) void f3505_leave(void) {
    F3505_TAKE();
    f3505_inside -= 1;
    F3505_WAKE_ALL(f3505_free);
    F3505_DROP();
}
