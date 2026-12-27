/* parts/grown.c — how many bytes the files under a folder hold, read from
 * outside while a child writes them.
 *
 * WHAT IT IS FOR. A program this process starts may write what another
 * machine sends it: `git fetch` keeps a pack as it receives it, and a server
 * that never ends its answer fills the disk (defect 3487). No system this
 * runs on bounds what a process and its children write together:
 * RLIMIT_FSIZE is each file's, on POSIX alone, and Windows has none. So the
 * folder is watched from here, on every system the same, and `parts/run.c`
 * ends the child whose folder has grown past its bound
 * (`hero_run_limit_folder`).
 *
 * WHAT IS COUNTED: the length of every regular file under the folder, at any
 * depth but past HERO_GROWN_DEPTH, no link followed and none counted. A file
 * that goes while it is read counts nothing, which a program that renames
 * its temporary file into place meets once in a while and the next reading
 * mends. The depth is a premise, said so it can fail: the folders watched
 * are a repository git makes for one fetch, whose deepest file stands three
 * folders down (`objects/pack/`), and each folder entered holds a
 * descriptor open.
 *
 * A FILE'S OWN LENGTH AND NEVER ITS FOLDER'S RECORD OF IT, on Windows: *"In
 * rare cases or on a heavily loaded system, file attribute information on
 * NTFS file systems may not be current at the time this function is called"*
 * (Microsoft's page on `FindFirstFileW`, read 2026-12-24), and a pack still
 * being written is that case. So each file is opened there for
 * `FILE_READ_ATTRIBUTES` alone, the one right `GetFileSizeEx` asks (its page,
 * read the same day), shared with everybody who holds it, and its length
 * asked of the handle. */

#if defined(_WIN32)
#include <windows.h>
#else
#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

#define HERO_GROWN_DEPTH 16

/* `more` added to `*sum`, which stops at the most it can hold. */
static void hero_grown_add(int64_t *sum, int64_t more) {
    if (more > 0 && __builtin_add_overflow(*sum, more, sum)) *sum = INT64_MAX;
}

#if defined(_WIN32)
/* The length of the file at `path`, 0 where it cannot be asked. */
static int64_t hero_grown_length(const wchar_t *path) {
    HANDLE h = CreateFileW(path, FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    LARGE_INTEGER size;
    int64_t length = GetFileSizeEx(h, &size) ? (int64_t)size.QuadPart : 0;
    CloseHandle(h);
    return length;
}

/* `folder`, a `\` and `name`, whole (+1). */
static wchar_t *hero_grown_below(const wchar_t *folder, const wchar_t *name) {
    size_t f = wcslen(folder);
    size_t n = wcslen(name);
    wchar_t *whole = hero_alloc((f + n + 2) * sizeof *whole);
    memcpy(whole, folder, f * sizeof *whole);
    whole[f] = L'\\';
    memcpy(whole + f + 1, name, (n + 1) * sizeof *whole);
    return whole;
}

static void hero_grown_walk(const wchar_t *folder, int depth, int64_t *sum) {
    wchar_t *pattern = hero_grown_below(folder, L"*");
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW(pattern, &found);
    hero_release(pattern);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        if (wcscmp(found.cFileName, L".") == 0 || wcscmp(found.cFileName, L"..") == 0) continue;
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) continue;
        wchar_t *below = hero_grown_below(folder, found.cFileName);
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) hero_grown_add(sum, hero_grown_length(below));
        else if (depth > 0) hero_grown_walk(below, depth - 1, sum);
        hero_release(below);
    } while (FindNextFileW(search, &found));
    FindClose(search);
}

static int64_t hero_grown_bytes(const char *folder) {
    int64_t sum = 0;
    wchar_t *wide = hero_win_wide(folder, NULL);
    if (wide == NULL) return 0;
    /* Behind `\\?\`, since the child may write deeper than a path is read
     * without it, and a file whose length is not read is one no bound holds
     * (defect 3519). */
    wide = hero_win_reached(wide, true);
    if (wide == NULL) return 0;
    hero_grown_walk(wide, HERO_GROWN_DEPTH, &sum);
    hero_release(wide);
    return sum;
}
#else
/* The folder open at `fd`, which this call closes. */
static void hero_grown_walk(int fd, int depth, int64_t *sum) {
    DIR *open_dir = fdopendir(fd);
    if (open_dir == NULL) {
        close(fd);
        return;
    }
    struct dirent *entry;
    while ((entry = readdir(open_dir)) != NULL) {
        const char *name = entry->d_name;
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) continue;
        struct stat info;
        if (fstatat(dirfd(open_dir), name, &info, AT_SYMLINK_NOFOLLOW) != 0) continue;
        if (S_ISREG(info.st_mode)) hero_grown_add(sum, (int64_t)info.st_size);
        if (!S_ISDIR(info.st_mode) || depth <= 0) continue;
        int below = openat(dirfd(open_dir), name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        if (below >= 0) hero_grown_walk(below, depth - 1, sum);
    }
    closedir(open_dir);
}

static int64_t hero_grown_bytes(const char *folder) {
    int64_t sum = 0;
    int fd = open(folder, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (fd >= 0) hero_grown_walk(fd, HERO_GROWN_DEPTH, &sum);
    return sum;
}
#endif
