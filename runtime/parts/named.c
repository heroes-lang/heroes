/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * parts/named.c — the runtime's own calls that take a path, each asking it in
 * the form Windows opens at any depth (defect 3518, 2026-12-27).
 *
 * WHY THEY STAND TOGETHER. Until that day each door of the runtime called the
 * narrow function it needed, `fopen`, `CreateFileA`, `GetFileAttributesA`,
 * `MoveFileExA`, and each of those reads a path as it is written, to 259 units:
 * a build in a folder of 185 characters was refused by the first name under
 * it that passed that, a move, with a number for a reason. So a path goes to
 * the system through `hero_win_wide_deep` (parts/codepage.c), which asks the
 * one form (parts/reach.c), and through nothing else: a door that calls a
 * narrow function by itself is one that stops at 259, and the harness's
 * `runtime` suite refuses it by name.
 *
 * WHAT A CALLER READS AFTER ONE THAT FAILS is what it read before: the last
 * error, and `errno` after a stream, the call's own and never the release's.
 * A name no form can be made of fails as the call does, ERROR_FILENAME_EXCED_RANGE
 * past what the system takes and ERROR_NO_UNICODE_TRANSLATION where its bytes
 * name nothing, and never as a file that is not there. */

#if defined(_WIN32)
/* `wide` released, the last error kept. */
static void hero_named_done(wchar_t *wide) {
    DWORD kept = GetLastError();
    if (wide != NULL) hero_release(wide);
    SetLastError(kept);
}

static HANDLE hero_named_opened(const char *path, DWORD access, DWORD share, SECURITY_ATTRIBUTES *rule, DWORD how,
                                DWORD flags) {
    wchar_t *wide = hero_win_wide_deep(path, NULL);
    HANDLE h = wide == NULL ? INVALID_HANDLE_VALUE : CreateFileW(wide, access, share, rule, how, flags, NULL);
    hero_named_done(wide);
    return h;
}

/* The file or folder `path` names, every link followed, opened for no access,
 * which asks nothing of its own permissions. */
static HANDLE hero_named_asked(const char *path) {
    return hero_named_opened(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                             FILE_FLAG_BACKUP_SEMANTICS);
}

static DWORD hero_named_attributes(const char *path) {
    wchar_t *wide = hero_win_wide_deep(path, NULL);
    DWORD attributes = wide == NULL ? INVALID_FILE_ATTRIBUTES : GetFileAttributesW(wide);
    hero_named_done(wide);
    return attributes;
}

static BOOL hero_named_times(const char *path, WIN32_FILE_ATTRIBUTE_DATA *out) {
    wchar_t *wide = hero_win_wide_deep(path, NULL);
    BOOL asked = wide != NULL && GetFileAttributesExW(wide, GetFileExInfoStandard, out);
    hero_named_done(wide);
    return asked;
}

static BOOL hero_named_attributes_set(const char *path, DWORD attributes) {
    wchar_t *wide = hero_win_wide_deep(path, NULL);
    BOOL set = wide != NULL && SetFileAttributesW(wide, attributes);
    hero_named_done(wide);
    return set;
}

static BOOL hero_named_deleted(const char *path) {
    wchar_t *wide = hero_win_wide_deep(path, NULL);
    BOOL deleted = wide != NULL && DeleteFileW(wide);
    hero_named_done(wide);
    return deleted;
}

static BOOL hero_named_folder_made(const char *path) {
    wchar_t *wide = hero_win_wide_deep(path, NULL);
    BOOL made = wide != NULL && CreateDirectoryW(wide, NULL);
    hero_named_done(wide);
    return made;
}

static BOOL hero_named_moved(const char *from, const char *to, DWORD flags) {
    wchar_t *one = hero_win_wide_deep(from, NULL);
    wchar_t *two = one == NULL ? NULL : hero_win_wide_deep(to, NULL);
    BOOL moved = two != NULL && MoveFileExW(one, two, flags);
    hero_named_done(two);
    hero_named_done(one);
    return moved;
}

/* A second name, `name`, for the file at `existing`. */
static BOOL hero_named_twice(const char *existing, const char *name) {
    wchar_t *one = hero_win_wide_deep(existing, NULL);
    wchar_t *two = one == NULL ? NULL : hero_win_wide_deep(name, NULL);
    BOOL made = two != NULL && CreateHardLinkW(two, one, NULL);
    hero_named_done(two);
    hero_named_done(one);
    return made;
}

/* A symbolic link at `name` reading `text`, which goes in as it is given: a
 * form made for the system would be what a reader of the link finds in it. */
static BOOL hero_named_linked(const char *name, const char *text, DWORD flags) {
    wchar_t *at = hero_win_wide_deep(name, NULL);
    wchar_t *held = at == NULL ? NULL : hero_win_wide(text, NULL);
    BOOL made = held != NULL && CreateSymbolicLinkW(at, held, flags);
    hero_named_done(held);
    hero_named_done(at);
    return made;
}
#endif

/* The file at `path` as a stream of C's, `mode` one of its modes: `fopen`. */
static FILE *hero_named_stream(const char *path, const char *mode) {
#if defined(_WIN32)
    wchar_t spelled[8];
    size_t units = 0;
    for (; mode[units] != 0 && units < 7; units += 1) spelled[units] = (wchar_t)(unsigned char)mode[units];
    spelled[units] = 0;
    wchar_t *wide = hero_win_wide_deep(path, NULL);
    if (wide == NULL) {
        _set_doserrno(GetLastError());
        errno = EINVAL;
        return NULL;
    }
    FILE *file = _wfopen(wide, spelled);
    int kept = errno;
    unsigned long own = 0;
    (void)_get_doserrno(&own);
    hero_named_done(wide);
    _set_doserrno(own);
    errno = kept;
    return file;
#else
    return fopen(path, mode);
#endif
}
