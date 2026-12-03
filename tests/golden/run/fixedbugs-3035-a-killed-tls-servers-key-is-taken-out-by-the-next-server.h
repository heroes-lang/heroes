/* Defect 3035's fixture. `serve_and_kill` runs this program again with the
 * argument `serve`, its stdout a pipe, waits for the line the child writes
 * once it listens (`say_ready`), then kills it as a crash would, with no
 * chance to run its drop (`TerminateProcess`; POSIX's `SIGKILL`), waits for
 * it to end and answers its process id, or -1 where it could not be started.
 * `keys_of` answers how many keys of the current user's key store, the
 * Microsoft Software Key Storage Provider, bear a name beginning
 * `heroes-tls-<pid>-`, the names `runtime/platform/hero_tls.c` gives a
 * server's key, or -1 where the store could not be read; elsewhere 0, since
 * POSIX's TLS reads a key from memory and keeps none. `wait_forever` never
 * returns. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#if defined(_WIN32)
#include <windows.h>
#include <ncrypt.h>
#include <wchar.h>
#pragma comment(lib, "ncrypt.lib")

static inline int64_t on_windows(void) {
    return 1;
}

static inline void say_ready(void) {
    DWORD wrote = 0;
    (void)WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), "ready\n", 6, &wrote, NULL);
}

static inline void wait_forever(void) {
    for (;;) {
        Sleep(INFINITE);
    }
}

static inline int64_t serve_and_kill(void) {
    static wchar_t self[32768];
    static wchar_t line[32768 + 16];
    SECURITY_ATTRIBUTES inherit = {sizeof inherit, NULL, TRUE};
    HANDLE reader = NULL;
    HANDLE writer = NULL;
    DWORD n = GetModuleFileNameW(NULL, self, 32768);
    if (n == 0 || n >= 32768) return -1;
    wcscpy(line, L"\"");
    wcscat(line, self);
    wcscat(line, L"\" serve");
    if (!CreatePipe(&reader, &writer, &inherit, 0)) return -1;
    (void)SetHandleInformation(reader, HANDLE_FLAG_INHERIT, 0);
    HANDLE err = GetStdHandle(STD_ERROR_HANDLE);
    (void)SetHandleInformation(err, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
    STARTUPINFOW start;
    ZeroMemory(&start, sizeof start);
    start.cb = sizeof start;
    start.dwFlags = STARTF_USESTDHANDLES;
    start.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    start.hStdOutput = writer;
    start.hStdError = err;
    PROCESS_INFORMATION child;
    fflush(stdout);
    BOOL made = CreateProcessW(self, line, NULL, NULL, TRUE, 0, NULL, NULL, &start, &child);
    CloseHandle(writer);
    if (!made) {
        CloseHandle(reader);
        return -1;
    }
    char said = 0;
    DWORD got = 0;
    while (ReadFile(reader, &said, 1, &got, NULL) && got == 1 && said != '\n') {
    }
    (void)TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, INFINITE);
    DWORD pid = child.dwProcessId;
    CloseHandle(child.hThread);
    CloseHandle(child.hProcess);
    CloseHandle(reader);
    return (int64_t)pid;
}

static inline int64_t keys_of(int64_t pid) {
    NCRYPT_PROV_HANDLE provider = 0;
    NCryptKeyName *name = NULL;
    PVOID state = NULL;
    wchar_t prefix[64];
    int64_t count = 0;
    (void)swprintf(prefix, 64, L"heroes-tls-%lld-", (long long)pid);
    size_t length = wcslen(prefix);
    if (NCryptOpenStorageProvider(&provider, MS_KEY_STORAGE_PROVIDER, 0) != ERROR_SUCCESS) return -1;
    while (NCryptEnumKeys(provider, NULL, &name, &state, NCRYPT_SILENT_FLAG) == ERROR_SUCCESS) {
        if (name->pszName != NULL && wcsncmp(name->pszName, prefix, length) == 0) count += 1;
        (void)NCryptFreeBuffer(name);
        name = NULL;
    }
    if (state != NULL) (void)NCryptFreeBuffer(state);
    (void)NCryptFreeObject(provider);
    return count;
}
#else
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

static inline int64_t on_windows(void) {
    return 0;
}

static inline void say_ready(void) {
    (void)write(1, "ready\n", 6);
}

static inline void wait_forever(void) {
    for (;;) {
        pause();
    }
}

static inline int64_t serve_and_kill(void) {
    static char self[4096];
    int ends[2];
#if defined(__APPLE__)
    uint32_t size = sizeof self;
    if (_NSGetExecutablePath(self, &size) != 0) return -1;
#else
    ssize_t n = readlink("/proc/self/exe", self, sizeof self - 1);
    if (n < 0) return -1;
    self[n] = '\0';
#endif
    static char word[] = "serve";
    char *argv[] = {self, word, NULL};
    if (pipe(ends) != 0) return -1;
    fflush(stdout);
    pid_t pid = fork();
    if (pid < 0) {
        close(ends[0]);
        close(ends[1]);
        return -1;
    }
    if (pid == 0) {
        dup2(ends[1], 1);
        close(ends[0]);
        close(ends[1]);
        execv(self, argv);
        _exit(127);
    }
    close(ends[1]);
    char said = 0;
    while (read(ends[0], &said, 1) == 1 && said != '\n') {
    }
    (void)kill(pid, SIGKILL);
    int status = 0;
    (void)waitpid(pid, &status, 0);
    close(ends[0]);
    return (int64_t)pid;
}

static inline int64_t keys_of(int64_t pid) {
    (void)pid;
    return 0;
}
#endif
