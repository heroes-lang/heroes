/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/flush.c: a file another process made for this one, clang's object or
 * the linker's binary under a private name of this compiler's, put on the
 * device before it takes its name (defect 357's object row), in a folder whose
 * rule lets a file be made and nobody open it again to write (defect 3472;
 * `hero_compiler.h` declares it and `compiler/cli/files.hero` binds it). After
 * `replace.c`, whose `hero_fs_flush` it asks first.
 *
 * WINDOWS FLUSHES THROUGH A HANDLE THAT MAY WRITE, and asks the file's access
 * list for one: `icacls <folder> /deny "*S-1-1-0:(OI)(IO)(WD)"` gives every
 * new file a list that denies it to everybody, its maker included, so a build
 * there ended at exit 2 on a program the linker had written whole. The handle
 * that MAKES a file is asked nothing of that list, which is how the linker
 * wrote it and how `--emit-c`'s C is flushed there. So where the list refuses
 * one, this process makes a file of its own with the same bytes, flushes it by
 * the handle that made it, and moves it over the first: the same folder gave
 * both the same list. It costs one copy, there alone. POSIX flushes through a
 * handle that reads, and never comes here. */

#if defined(_WIN32)
#define HERO_FLUSH_CHUNK 65536

/* The bytes of `in` put into `out` and on the device: 0, or the system's
 * reason. */
static DWORD hero_flush_copied(HANDLE in, HANDLE out) {
    char *chunk = hero_alloc(HERO_FLUSH_CHUNK);
    DWORD why = 0;
    for (;;) {
        DWORD got = 0;
        DWORD put = 0;
        if (!ReadFile(in, chunk, HERO_FLUSH_CHUNK, &got, NULL)) why = GetLastError();
        if (why != 0 || got == 0) break;
        if (!WriteFile(out, chunk, got, &put, NULL)) why = GetLastError();
        else if (put != got) why = ERROR_WRITE_FAULT;
        if (why != 0) break;
    }
    hero_release(chunk);
    if (why == 0 && !FlushFileBuffers(out)) why = GetLastError();
    return why;
}

/* `path`'s bytes in a new file of this process's, flushed, and moved over it:
 * 0, or the reason of the step that could not. The new file's name is `path`
 * with its last character another, so it is no longer and stands in the same
 * folder; one that is taken is refused and never opened. */
static DWORD hero_flush_remade(const char *path) {
    char copy[HERO_FS_PATH_MAX];
    size_t length = strlen(path);
    if (length == 0 || length >= sizeof copy || (unsigned char)path[length - 1] >= 0x80) return ERROR_ACCESS_DENIED;
    memcpy(copy, path, length + 1);
    copy[length - 1] = path[length - 1] == '~' ? '_' : '~';

    HANDLE in = hero_named_opened(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                                  OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL);
    if (in == INVALID_HANDLE_VALUE) return GetLastError();
    HANDLE out = hero_named_opened(copy, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL);
    if (out == INVALID_HANDLE_VALUE) {
        DWORD refused = GetLastError();
        CloseHandle(in);
        return refused;
    }
    DWORD why = hero_flush_copied(in, out);
    CloseHandle(in);
    if (!CloseHandle(out) && why == 0) why = GetLastError();
    if (why == 0 && !hero_named_moved(copy, path, MOVEFILE_REPLACE_EXISTING)) why = GetLastError();
    if (why != 0) hero_named_deleted(copy);
    return why;
}
#endif

int64_t hero_fs_flush_made(const char *path) {
    int64_t flushed = hero_fs_flush(path);
#if defined(_WIN32)
    if (flushed != HERO_OS_OK && hero_fs_why_code == ERROR_ACCESS_DENIED) {
        hero_fs_why_code = (int64_t)hero_flush_remade(path);
        return hero_fs_why_code == 0 ? HERO_OS_OK : HERO_OS_FAILED;
    }
#endif
    return flushed;
}
