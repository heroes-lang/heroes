/* th.h: runs f(n) on a thread this header starts, and waits for it to end. Panel 262's blind `n4` header with a
 * Windows branch added by lane land262 (2026-11-27): the box's clang targets MSVC, which has no pthread.h, so on
 * Windows the thread is the system's own `CreateThread`; elsewhere the header is the registered one, byte for byte. */
#include <stdint.h>
typedef int64_t (*th_fn_t)(int64_t);
static th_fn_t th_f;
static int64_t th_n, th_out = -1;
#if defined(_WIN32)
#include <windows.h>
static DWORD WINAPI th_body(LPVOID arg) {
    (void)arg;
    th_out = th_f(th_n);
    return 0;
}
static inline int64_t th_run(th_fn_t f, int64_t n) {
    th_f = f;
    th_n = n;
    HANDLE t = CreateThread(NULL, 0, th_body, NULL, 0, NULL);
    if (t == NULL) return -1;
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);
    return th_out;
}
#else
#include <pthread.h>
static void *th_body(void *arg) {
    (void)arg;
    th_out = th_f(th_n);
    return NULL;
}
static inline int64_t th_run(th_fn_t f, int64_t n) {
    pthread_t t;
    th_f = f;
    th_n = n;
    if (pthread_create(&t, NULL, th_body, NULL) != 0) return -1;
    pthread_join(t, NULL);
    return th_out;
}
#endif
