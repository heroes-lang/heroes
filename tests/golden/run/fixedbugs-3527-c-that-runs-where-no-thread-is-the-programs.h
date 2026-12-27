/* fixedbugs-3527-c-that-runs-where-no-thread-is-the-programs.h: C at work where the runtime has claimed no thread yet,
 * or where the one it claimed is another process's: before the program's first line, a handler, a switch of contexts and
 * a jump; and in a child forked from a thread the program started, which is called back there, as the thread ends too
 * (defect 3527). */
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#define _GNU_SOURCE 1
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <ucontext.h>
#include <unistd.h>

static ucontext_t f3527_first_task, f3527_first_back;
static char f3527_first_stack[128 * 1024];
static volatile int64_t f3527_first_steps = 0;
static sigjmp_buf f3527_first_jump;

static void f3527_first_taken(int sig) {
    f3527_first_steps += 1;
    if (sig == SIGUSR2) siglongjmp(f3527_first_jump, 1);
}
static void f3527_first_runs(void) {
    raise(SIGUSR1);
    f3527_first_steps += 10;
    swapcontext(&f3527_first_task, &f3527_first_back);
}
__attribute__((constructor)) static void f3527_first(void) {
    struct sigaction action, was[2];
    memset(&action, 0, sizeof action);
    action.sa_handler = f3527_first_taken;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGUSR1, &action, &was[0]) != 0 || sigaction(SIGUSR2, &action, &was[1]) != 0) abort();
    if (getcontext(&f3527_first_task) != 0) abort();
    f3527_first_task.uc_stack.ss_sp = f3527_first_stack;
    f3527_first_task.uc_stack.ss_size = sizeof f3527_first_stack;
    f3527_first_task.uc_link = NULL;
    makecontext(&f3527_first_task, f3527_first_runs, 0);
    swapcontext(&f3527_first_back, &f3527_first_task);
    if (sigsetjmp(f3527_first_jump, 1) == 0) raise(SIGUSR2);
    f3527_first_steps += 100;
    if (sigaction(SIGUSR1, &was[0], NULL) != 0 || sigaction(SIGUSR2, &was[1], NULL) != 0) abort();
}
static int64_t f3527_before_main(void) { return f3527_first_steps; }

typedef int64_t (*f3527_child_cb)(int64_t);
static f3527_child_cb f3527_child_call;
static int f3527_child_says;
static void f3527_child_ends(void *p) {
    (void)p;
    int64_t answer = f3527_child_call(5);
    unsigned char says = (unsigned char)answer;
    if (write(f3527_child_says, &says, 1) != 1) _exit(2);
}
static int64_t f3527_child_once(int64_t n) { return f3527_child_call(n); }
/* The child's last thread gone, C calls `exit` for it, and what stands to run there was the parent's: LeakSanitizer's
 * search for one, which on musl writes that a thread the child never had was not suspended. A child of a process with
 * threads ends by `_exit`, the one of the two POSIX lets it call; asked last, this runs first. */
static void f3527_child_gone(void) { _exit(0); }
/* What the function answers in a child of the thread that calls, once as called and once as the child's thread ends. */
static int64_t f3527_in_a_child(f3527_child_cb cb, int64_t n) {
    int ends[2];
    if (pipe(ends) != 0) abort();
    f3527_child_call = cb;
    pid_t child = fork();
    if (child < 0) abort();
    if (child == 0) {
        close(ends[0]);
        f3527_child_says = ends[1];
        unsigned char says = (unsigned char)f3527_child_once(n);
        if (write(ends[1], &says, 1) != 1) _exit(2);
        pthread_key_t key;
        if (pthread_key_create(&key, f3527_child_ends) != 0 || pthread_setspecific(key, &f3527_child_says) != 0) _exit(3);
        if (atexit(f3527_child_gone) != 0) _exit(4);
        pthread_exit(NULL);
    }
    close(ends[1]);
    int64_t sum = 0;
    unsigned char says;
    while (read(ends[0], &says, 1) == 1) sum = sum * 1000 + says;
    close(ends[0]);
    int status = 0;
    if (waitpid(child, &status, 0) != child) abort();
    return WIFSIGNALED(status) ? -(int64_t)WTERMSIG(status) : sum;
}
