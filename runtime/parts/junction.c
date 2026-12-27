/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * parts/junction.c — a short name for a deep folder, which a program that
 * opens no long path is given in its place (defect 3518, 2026-12-27; declared
 * in `hero_compiler.h`, asked by `compiler/cli/link_deep.hero`).
 *
 * WHO NEEDS ONE, measured 2026-12-27 on Windows Server 2025, `LongPathsEnabled` 0:
 * MSVC's `link.exe` 14.44 opens no file whose whole path passes 259 units,
 * `\\?\` before it or not, and no process of any kind starts in a folder past
 * 258. Through a junction in a short folder to the deep one, both do, at every
 * depth tried, to 1,067.
 *
 * WHAT IT IS: an empty folder of the system's temporary one, holding a mount
 * point to the folder asked for, which any user may make, where a symbolic
 * link asks a privilege. The caller hands a folder of its own and no other:
 * whoever cleans the temporary folder and walks through a junction finds there
 * only what that caller put.
 *
 * ITS NAME: `heroes-link-<process>-<32 hexadecimal digits>`, the digits drawn
 * from the system, since the temporary folder may be one every account of the
 * machine writes to (a service's, `C:\Windows\Temp`): nobody can stand a
 * folder or a link of their own at it beforehand, and `CreateDirectoryW`
 * refuses a name where anything stands.
 *
 * ITS END: `RemoveDirectoryW` on its own name, which takes the junction off
 * and never opens what it leads to, and only where the name still is one. No
 * walk of this runtime goes through one either: `hero_dir_remove_tree` removes
 * a link as the link (defect 345). A process killed before its end leaves the
 * junction, and `hero_junction_swept` below takes it off at a later one. */

#if defined(_WIN32)
#define HERO_JUNCTION_OPENING L"heroes-link-"
/* The most units a junction's whole path may take, so that the longest name a
 * folder holds, 255, is not all that is lost to it: a folder's own most. */
#define HERO_JUNCTION_MOST ((size_t)MAX_PATH - 13)
/* A dead process's junction whose folder still stands is left a day, in the
 * 100 nanoseconds a file's time counts: a process number is one container's,
 * and two may share a temporary folder. */
#define HERO_JUNCTION_DAY ((ULONGLONG)864000000000)

/* The system's own random bytes, `RtlGenRandom`, exported under this name by
 * `advapi32.dll` (parts/replace.c links it) and declared here as Microsoft's
 * page says to. */
BOOLEAN NTAPI SystemFunction036(PVOID bytes, ULONG count);

/* The temporary folder whole, its last separator kept, and its units; 0 and
 * the last error where there is none, or it is too deep to be a short name's. */
static size_t hero_junction_folder(wchar_t folder[MAX_PATH + 1]) {
    wchar_t held[MAX_PATH + 1];
    DWORD got = GetTempPathW(MAX_PATH + 1, held);
    if (got == 0) return 0;
    DWORD units = got > MAX_PATH ? 0 : GetFullPathNameW(held, MAX_PATH + 1, folder, NULL);
    if (got > MAX_PATH || units >= MAX_PATH) {
        SetLastError(ERROR_FILENAME_EXCED_RANGE);
        return 0;
    }
    if (units != 0 && folder[units - 1] != L'\\') {
        folder[units++] = L'\\';
        folder[units] = 0;
    }
    return (size_t)units;
}

/* Whether `path` is a junction itself, no link followed. */
static int hero_junction_is(const wchar_t *path) {
    WIN32_FIND_DATAW found;
    HANDLE h = FindFirstFileW(path, &found);
    if (h == INVALID_HANDLE_VALUE) return 0;
    FindClose(h);
    return (found.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0 &&
           found.dwReserved0 == IO_REPARSE_TAG_MOUNT_POINT;
}

/* The folder `path` names opened for no access, every link followed. */
static HANDLE hero_junction_followed(const wchar_t *path) {
    return CreateFileW(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                       FILE_FLAG_BACKUP_SEMANTICS, NULL);
}

/* Whether the process whose number opens `digits` runs no more. One this
 * account may not ask about runs. */
static int hero_junction_ended(const wchar_t *digits) {
    DWORD process = (DWORD)wcstoul(digits, NULL, 10);
    HANDLE h = OpenProcess(SYNCHRONIZE, FALSE, process);
    if (h == NULL) return GetLastError() == ERROR_INVALID_PARAMETER;
    int ended = WaitForSingleObject(h, 0) == WAIT_OBJECT_0;
    CloseHandle(h);
    return ended;
}

/* The junctions a killed run left, taken off: each whose folder is gone, and
 * each whose process has ended and that is a day old. One this account may not
 * remove stays, and nothing here is told: it is another run's leaving. */
static void hero_junction_swept(const wchar_t *folder, size_t units) {
    wchar_t path[2 * MAX_PATH + 2];
    size_t opening = wcslen(HERO_JUNCTION_OPENING);
    if (units + opening + 2 > MAX_PATH) return;
    memcpy(path, folder, units * sizeof *path);
    memcpy(path + units, HERO_JUNCTION_OPENING L"*", (opening + 2) * sizeof *path);
    WIN32_FIND_DATAW found;
    HANDLE h = FindFirstFileW(path, &found);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0 ||
            found.dwReserved0 != IO_REPARSE_TAG_MOUNT_POINT) {
            continue;
        }
        memcpy(path + units, found.cFileName, (wcslen(found.cFileName) + 1) * sizeof *path);
        HANDLE target = hero_junction_followed(path);
        if (target == INVALID_HANDLE_VALUE) {
            DWORD why = GetLastError();
            if (why == ERROR_FILE_NOT_FOUND || why == ERROR_PATH_NOT_FOUND) RemoveDirectoryW(path);
            continue;
        }
        CloseHandle(target);
        FILETIME now;
        GetSystemTimeAsFileTime(&now);
        ULONGLONG made = ((ULONGLONG)found.ftCreationTime.dwHighDateTime << 32) | found.ftCreationTime.dwLowDateTime;
        ULONGLONG at = ((ULONGLONG)now.dwHighDateTime << 32) | now.dwLowDateTime;
        if (at > made && at - made > HERO_JUNCTION_DAY && hero_junction_ended(found.cFileName + opening)) {
            RemoveDirectoryW(path);
        }
    } while (FindNextFileW(h, &found));
    FindClose(h);
}

/* The empty folder `path` made a junction to `target`, a whole path with no
 * prefix: 0, or the system's reason. */
static DWORD hero_junction_set(const wchar_t *path, const wchar_t *target) {
    static const wchar_t kernel[] = L"\\??\\";
    size_t lead = (sizeof kernel - sizeof kernel[0]) / sizeof kernel[0];
    size_t units = wcslen(target);
    size_t substitute = (lead + units) * sizeof(wchar_t);
    /* The name a listing shows, left out where both would not fit. */
    size_t print = units * sizeof(wchar_t);
    size_t zeros = 2 * sizeof(wchar_t);
    HeroReparseHead head = {0};
    if (sizeof head + substitute + print + zeros > MAXIMUM_REPARSE_DATA_BUFFER_SIZE) print = 0;
    size_t size = sizeof head + substitute + print + zeros;
    if (size > MAXIMUM_REPARSE_DATA_BUFFER_SIZE) return ERROR_FILENAME_EXCED_RANGE;
    BYTE *data = hero_alloc(size);
    memset(data, 0, size);
    head.tag = IO_REPARSE_TAG_MOUNT_POINT;
    head.data_length = (WORD)(size - 8);
    head.substitute_length = (WORD)substitute;
    head.print_offset = (WORD)(substitute + sizeof(wchar_t));
    head.print_length = (WORD)print;
    memcpy(data, &head, sizeof head);
    memcpy(data + sizeof head, kernel, lead * sizeof(wchar_t));
    memcpy(data + sizeof head + lead * sizeof(wchar_t), target, units * sizeof(wchar_t));
    memcpy(data + sizeof head + head.print_offset, target, print);
    HANDLE h = CreateFileW(path, GENERIC_WRITE, 0, NULL, OPEN_EXISTING,
                           FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_BACKUP_SEMANTICS, NULL);
    DWORD why = h == INVALID_HANDLE_VALUE ? GetLastError() : 0;
    if (h != INVALID_HANDLE_VALUE) {
        DWORD got = 0;
        if (!DeviceIoControl(h, FSCTL_SET_REPARSE_POINT, data, (DWORD)size, NULL, 0, &got, NULL)) why = GetLastError();
        CloseHandle(h);
    }
    hero_release(data);
    return why;
}

/* Whether `whole`, a path made whole, stands on a share: by its own spelling,
 * or by the letter of a drive that is one. A mount point is made to such a
 * folder as to any other, and leads nowhere. */
static int hero_junction_shared(const wchar_t *whole) {
    if (whole[0] == L'\\') return 1;
    wchar_t top[4] = {whole[0], L':', L'\\', 0};
    return whole[1] == L':' && GetDriveTypeW(top) == DRIVE_REMOTE;
}

/* Whether `path` leads to the folder `target` names. */
static int hero_junction_leads(const wchar_t *path, const wchar_t *target) {
    BY_HANDLE_FILE_INFORMATION one;
    BY_HANDLE_FILE_INFORMATION two;
    HANDLE a = hero_junction_followed(path);
    HANDLE b = hero_junction_followed(target);
    int same = a != INVALID_HANDLE_VALUE && b != INVALID_HANDLE_VALUE && GetFileInformationByHandle(a, &one) &&
               GetFileInformationByHandle(b, &two) && one.dwVolumeSerialNumber == two.dwVolumeSerialNumber &&
               one.nFileIndexHigh == two.nFileIndexHigh && one.nFileIndexLow == two.nFileIndexLow;
    if (a != INVALID_HANDLE_VALUE) CloseHandle(a);
    if (b != INVALID_HANDLE_VALUE) CloseHandle(b);
    return same;
}

/* A junction to the folder `target` made in the temporary one, its path in
 * `path`: 0, or the system's reason, nothing left behind. `*shared` is 1 where
 * the reason is none of the system's: `target` stands on a share. */
static DWORD hero_junction_new(const wchar_t *target, wchar_t path[MAX_PATH + 1], int *shared) {
    size_t units = hero_junction_folder(path);
    if (units == 0) {
        DWORD none = GetLastError();
        return none != 0 ? none : ERROR_PATH_NOT_FOUND;
    }
    hero_junction_swept(path, units);
    BYTE drawn[16];
    if (!SystemFunction036(drawn, sizeof drawn)) return ERROR_GEN_FAILURE;
    wchar_t name[64];
    int length = swprintf(name, 64, HERO_JUNCTION_OPENING L"%lu-", (unsigned long)GetCurrentProcessId());
    if (length < 0) return ERROR_GEN_FAILURE;
    for (size_t k = 0; k < sizeof drawn; k += 1) {
        name[length++] = L"0123456789abcdef"[drawn[k] >> 4];
        name[length++] = L"0123456789abcdef"[drawn[k] & 15];
    }
    name[length] = 0;
    if (units + (size_t)length > HERO_JUNCTION_MOST) return ERROR_FILENAME_EXCED_RANGE;
    memcpy(path + units, name, ((size_t)length + 1) * sizeof *name);
    if (!CreateDirectoryW(path, NULL)) return GetLastError();
    /* The target as the kernel reads it, whole and with no prefix of Win32's. */
    size_t room = hero_path_reach_units(target) + 8;
    wchar_t *whole = hero_alloc(room * sizeof *whole);
    DWORD got = GetFullPathNameW(target, (DWORD)room, whole, NULL);
    DWORD why = got == 0 ? GetLastError() : got >= room ? (DWORD)ERROR_FILENAME_EXCED_RANGE : 0;
    /* One written with the prefix keeps it when it is made whole. */
    const wchar_t *plain = whole;
    if (why == 0 && wcsncmp(whole, L"\\\\?\\", 4) == 0 && whole[4] != 0 && whole[5] == L':') plain += 4;
    *shared = why == 0 && hero_junction_shared(plain);
    if (*shared) why = ERROR_NOT_SUPPORTED;
    if (why == 0) why = hero_junction_set(path, plain);
    hero_release(whole);
    if (why == 0) {
        wchar_t *reached = hero_path_reached(target);
        if (reached == NULL || !hero_junction_leads(path, reached)) why = ERROR_NOT_SUPPORTED;
        if (reached != NULL) hero_layer_free(reached);
    }
    if (why != 0) RemoveDirectoryW(path);
    return why;
}
#endif

HeroStr hero_junction_made(const char *folder, int64_t *status) {
    hero_fs_why_code = 0;
    *status = HERO_OS_UNSUPPORTED;
#if defined(_WIN32)
    *status = HERO_OS_FAILED;
    wchar_t *target = hero_win_wide(folder, NULL);
    if (target == NULL) {
        hero_fs_why_code = -(int64_t)ERROR_NO_UNICODE_TRANSLATION;
        return hero_str_from_bytes("", 0);
    }
    wchar_t path[MAX_PATH + 1];
    int shared = 0;
    DWORD why = hero_junction_new(target, path, &shared);
    hero_release(target);
    if (shared) {
        *status = HERO_OS_UNSUPPORTED;
        return hero_str_from_bytes("", 0);
    }
    if (why != 0) {
        hero_fs_why_code = (int64_t)why;
        return hero_str_from_bytes("", 0);
    }
    int64_t length = 0;
    char *bytes = hero_win_bytes(path, &length);
    HeroStr made;
    if (hero_utf8_valid(bytes, length)) {
        made = hero_str_from_bytes(bytes, length);
        *status = HERO_OS_OK;
    } else {
        /* A name this compiler cannot hold it cannot remove either. */
        RemoveDirectoryW(path);
        hero_fs_why_code = -(int64_t)HERO_WHY_NOT_TEXT;
        made = hero_str_from_bytes("", 0);
    }
    hero_release(bytes);
    return made;
#else
    (void)folder;
    return hero_str_from_bytes("", 0);
#endif
}

int64_t hero_junction_removed(const char *junction) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    wchar_t *path = hero_win_wide(junction, NULL);
    if (path == NULL) {
        hero_fs_why_code = -(int64_t)ERROR_NO_UNICODE_TRANSLATION;
        return HERO_OS_FAILED;
    }
    if (!hero_junction_is(path)) {
        hero_fs_why_code = (int64_t)ERROR_NOT_A_REPARSE_POINT;
    } else if (!RemoveDirectoryW(path)) {
        hero_fs_why_code = (int64_t)GetLastError();
    }
    hero_release(path);
    return hero_fs_why_code == 0 ? HERO_OS_OK : HERO_OS_FAILED;
#else
    (void)junction;
    return HERO_OS_UNSUPPORTED;
#endif
}
