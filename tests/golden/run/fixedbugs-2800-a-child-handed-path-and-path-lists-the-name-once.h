/* Defect 2800's fixture. `run_child` runs this program again with the
 * argument `child`, its environment this process's own with the entry of
 * `PATH`'s name replaced by two, `PATH` holding this process's value and
 * `Path` the same with one folder more: one name twice on Windows, which
 * compares names without case, as only a parent building the block itself
 * hands it on; two names on POSIX, which compares them by their bytes. Both
 * hold this process's folders, so the child finds what its loader looks for
 * whichever it reads. The child's stdout and stderr are this process's own,
 * flushed first so the lines keep their order. Returns the child's exit
 * status, or -1 where it could not be started. `same_name` answers 1 where
 * the two names are one as the system compares names, else 0. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(_WIN32)
#include <windows.h>
#include <wchar.h>

/* The units of an entry's name, to its first `=` after its first unit. */
static inline size_t fixedbugs_2800_name_units(const wchar_t *entry) {
    const wchar_t *eq = entry[0] != 0 ? wcschr(entry + 1, L'=') : NULL;
    return eq != NULL ? (size_t)(eq - entry) : wcslen(entry);
}

static inline int64_t run_child(void) {
    static wchar_t self[32768];
    static wchar_t line[32768 + 16];
    static wchar_t path[32768];
    DWORD n = GetModuleFileNameW(NULL, self, 32768);
    if (n == 0 || n >= 32768) return -1;
    wcscpy(line, L"\"");
    wcscat(line, self);
    wcscat(line, L"\" child");
    DWORD got = GetEnvironmentVariableW(L"PATH", path, 32768);
    if (got == 0 || got >= 32768) return -1;
    wchar_t *mine = GetEnvironmentStringsW();
    if (mine == NULL) return -1;
    size_t units = 1;
    for (const wchar_t *e = mine; *e != 0; e += wcslen(e) + 1) units += wcslen(e) + 1;
    units += 2 * ((size_t)got + 32);
    wchar_t *block = (wchar_t *)HeapAlloc(GetProcessHeap(), 0, units * sizeof(wchar_t));
    if (block == NULL) {
        FreeEnvironmentStringsW(mine);
        return -1;
    }
    /* The two entries stand where `PATH`'s stood, the block staying sorted
     * as Windows sorts it; `PATH` first, then `Path`. */
    size_t at = 0;
    int placed = 0;
    for (const wchar_t *e = mine; *e != 0; e += wcslen(e) + 1) {
        size_t name = fixedbugs_2800_name_units(e);
        if (e[0] != L'=' && CompareStringOrdinal(e, (int)name, L"PATH", 4, TRUE) == CSTR_EQUAL) {
            if (!placed) {
                at += (size_t)swprintf(block + at, units - at, L"PATH=%ls", path) + 1;
                at += (size_t)swprintf(block + at, units - at, L"Path=%ls;C:\\heroes-case-2800", path) + 1;
                placed = 1;
            }
            continue;
        }
        wcscpy(block + at, e);
        at += wcslen(e) + 1;
    }
    if (!placed) {
        at += (size_t)swprintf(block + at, units - at, L"PATH=%ls", path) + 1;
        at += (size_t)swprintf(block + at, units - at, L"Path=%ls;C:\\heroes-case-2800", path) + 1;
    }
    block[at] = 0;
    FreeEnvironmentStringsW(mine);
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE err = GetStdHandle(STD_ERROR_HANDLE);
    SetHandleInformation(out, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
    SetHandleInformation(err, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
    STARTUPINFOW start;
    ZeroMemory(&start, sizeof start);
    start.cb = sizeof start;
    start.dwFlags = STARTF_USESTDHANDLES;
    start.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    start.hStdOutput = out;
    start.hStdError = err;
    PROCESS_INFORMATION child;
    fflush(stdout);
    BOOL made = CreateProcessW(self, line, NULL, NULL, TRUE, CREATE_UNICODE_ENVIRONMENT, block, NULL, &start, &child);
    HeapFree(GetProcessHeap(), 0, block);
    if (!made) return -1;
    WaitForSingleObject(child.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(child.hProcess, &code);
    CloseHandle(child.hThread);
    CloseHandle(child.hProcess);
    return (int64_t)code;
}

static inline int64_t same_name(const char *a, const char *b) {
    static wchar_t wa[32768];
    static wchar_t wb[32768];
    int na = MultiByteToWideChar(CP_UTF8, 0, a, -1, wa, 32768);
    int nb = MultiByteToWideChar(CP_UTF8, 0, b, -1, wb, 32768);
    if (na <= 0 || nb <= 0) return 0;
    return CompareStringOrdinal(wa, na - 1, wb, nb - 1, TRUE) == CSTR_EQUAL ? 1 : 0;
}
#else
#include <sys/wait.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <crt_externs.h>
#include <mach-o/dyld.h>
#endif

static inline int64_t run_child(void) {
    static char self[4096];
#if defined(__APPLE__)
    uint32_t size = sizeof self;
    if (_NSGetExecutablePath(self, &size) != 0) return -1;
    char **mine = *_NSGetEnviron();
#else
    extern char **environ;
    ssize_t n = readlink("/proc/self/exe", self, sizeof self - 1);
    if (n < 0) return -1;
    self[n] = '\0';
    char **mine = environ;
#endif
    const char *path = getenv("PATH");
    if (path == NULL) path = "/usr/bin:/bin";
    size_t count = 0;
    while (mine[count] != NULL) count += 1;
    char **given = (char **)malloc((count + 3) * sizeof *given);
    size_t length = strlen(path);
    char *upper = (char *)malloc(length + 6);
    char *mixed = (char *)malloc(length + 26);
    if (given == NULL || upper == NULL || mixed == NULL) return -1;
    snprintf(upper, length + 6, "PATH=%s", path);
    snprintf(mixed, length + 26, "Path=%s:/heroes-case-2800", path);
    size_t at = 0;
    for (size_t i = 0; i < count; i += 1) {
        if (strncmp(mine[i], "PATH=", 5) != 0 && strncmp(mine[i], "Path=", 5) != 0) given[at++] = mine[i];
    }
    given[at++] = upper;
    given[at++] = mixed;
    given[at] = NULL;
    static char word[] = "child";
    char *argv[] = {self, word, NULL};
    fflush(stdout);
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        execve(self, argv, given);
        _exit(127);
    }
    free(given);
    free(upper);
    free(mixed);
    int status = 0;
    if (waitpid(pid, &status, 0) < 0) return -1;
    return WIFEXITED(status) ? (int64_t)WEXITSTATUS(status) : (int64_t)(128 + WTERMSIG(status));
}

static inline int64_t same_name(const char *a, const char *b) {
    return strcmp(a, b) == 0 ? 1 : 0;
}
#endif
