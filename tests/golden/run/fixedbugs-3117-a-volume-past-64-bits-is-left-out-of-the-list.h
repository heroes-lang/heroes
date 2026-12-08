/* Defect 3117 (lane b-platform, round 268): the list of volumes leaves out
 * a volume whose size, free or available bytes pass what 64 bits hold, as
 * it leaves out a volume whose size the system will not tell, and lists
 * every other. Until the repair one such volume failed the whole list, -1
 * with `HERO_VOLUMES_WHY_FIGURE_PAST`, *a volume counts more bytes than 64
 * bits hold*, so Rebel's `fs.volumes` failed `limit` on a machine with one
 * file system in user space that reports figures past them.
 *
 * No case can mount a volume of 2^63 bytes, so this header is the floor
 * itself, `platform/hero_volumes.c` compiled into the program under names
 * of its own (its nine doors renamed, so the runtime's stand beside them, as
 * `the-platform-layer-connect-order.h` does since defect 3200) with the
 * system's answer about each mount wrapped: on Darwin `getfsstat`, on Linux
 * `statvfs`. The wrapper alters three mounts of the system's own answer:
 * the first gets a size of 2^63 bytes, one past the largest `int64_t`; the
 * second free bytes whose product passes 64 bits; the third a size of
 * exactly the largest `int64_t`, 9,223,372,036,854,775,807 bytes, which is
 * a figure and stays. It keeps, in the system's order, the mount folders
 * the list owes: every mount it told, but the two past.
 *
 * `vol_past_left_out` answers 1 where the list answered, its entries are
 * those mounts, in that order, and the third's size reads the largest
 * figure in decimal digits; else the negative number of the step that did
 * not hold: -1 the list failed, -2 its entries are not the mounts owed, -3
 * the largest figure is not the third's size, -4 the system told fewer
 * than four mounts, so nothing could be altered and kept beside, -5 the
 * case's own room was short. Measured before the repair on this Mac: -1,
 * the reason `HERO_VOLUMES_WHY_FIGURE_PAST`.
 *
 * WINDOWS (the box, 2026-12-08): its arm asks `GetDiskFreeSpaceExW` of each
 * root, wrapped here to tell the first root that answers a size of 2^63
 * bytes, and walks the folders volumes are mounted on with
 * `FindFirstVolumeW` and `FindNextVolumeW`, a walk the system may break
 * off: `vol_walk_broken_keeps_letters` makes `FindFirstVolumeW` fail
 * `ERROR_ACCESS_DENIED`. Each listing is held to one made with nothing
 * altered: the root made past is the one entry missing, and a broken walk
 * keeps every drive letter, in order. Until the repair each failed the
 * whole list (`HERO_VOLUMES_WHY_FIGURE_PAST`, and the walk's call). The
 * walk is Windows' alone, so on Darwin and Linux that function answers 1
 * and asks nothing. */
#include <stdint.h>

#if !(defined(_WIN32) || defined(__APPLE__) || defined(__linux__))

static inline int64_t vol_past_left_out(void) {
    return 1;
}

static inline int64_t vol_walk_broken_keeps_letters(void) {
    return 1;
}

#elif defined(_WIN32)

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>

/* What the two wrappers do on the listing under way: tell the first root
 * that answers a size past 64 bits, and break the walk at its first call. */
static bool vol_win_alter;
static bool vol_win_break;
static int vol_win_asked;
static char vol_win_first[MAX_PATH + 1];

static BOOL vol_GetDiskFreeSpaceExW(LPCWSTR root, PULARGE_INTEGER available, PULARGE_INTEGER total,
                                    PULARGE_INTEGER free) {
    BOOL said = GetDiskFreeSpaceExW(root, available, total, free);

    if (said && vol_win_alter && vol_win_asked == 0) {
        size_t i = 0;

        total->QuadPart = (ULONGLONG)1 << 63;
        /* A drive's root is ASCII: `C:\`. */
        for (; root[i] != L'\0' && i < MAX_PATH; i += 1) {
            vol_win_first[i] = (char)root[i];
        }
        vol_win_first[i] = '\0';
    }
    if (said) {
        vol_win_asked += 1;
    }
    return said;
}

static HANDLE vol_FindFirstVolumeW(LPWSTR name, DWORD room) {
    if (vol_win_break) {
        SetLastError(ERROR_ACCESS_DENIED);
        return INVALID_HANDLE_VALUE;
    }
    return FindFirstVolumeW(name, room);
}

#define GetDiskFreeSpaceExW(root, available, total, free) vol_GetDiskFreeSpaceExW(root, available, total, free)
#define FindFirstVolumeW(name, room) vol_FindFirstVolumeW(name, room)

/* The floor's doors under names of the case's own, as on POSIX below. */
#define hero_volumes_last_error vol_hero_volumes_last_error
#define hero_volumes_list vol_hero_volumes_list
#define hero_volumes_last_os_error vol_hero_volumes_last_os_error
#define hero_volumes_last_why vol_hero_volumes_last_why
#define hero_volumes_whys vol_hero_volumes_whys
#define hero_volumes_why_at vol_hero_volumes_why_at
#define hero_volumes_why_of vol_hero_volumes_why_of
#define hero_volumes_why_kind vol_hero_volumes_why_kind
#define hero_volumes_why_words vol_hero_volumes_why_words
#include "platform/hero_volumes.c"
#undef GetDiskFreeSpaceExW
#undef FindFirstVolumeW

#define VOL_WIN_MOST 64

/* The mount folders of one listing, in its order, into `mounts`: their
 * count, or -1 where the list failed, -5 where the case's room was short. */
static int vol_win_list(char mounts[VOL_WIN_MOST][MAX_PATH + 1], bool alter, bool broken) {
    static char answer[1 << 20];
    int64_t got;
    size_t at = 0;
    int count = 0;

    vol_win_alter = alter;
    vol_win_break = broken;
    vol_win_asked = 0;
    vol_win_first[0] = '\0';
    got = hero_volumes_list(answer, sizeof answer);
    vol_win_alter = false;
    vol_win_break = false;
    if (got < 0) {
        return -1;
    }
    if ((uint64_t)got > sizeof answer) {
        return -5;
    }
    while (at < (size_t)got) {
        const char *mount = answer + at;

        for (int field = 0; field < HERO_VOLUMES_FIELDS; field += 1) {
            const char *end = memchr(answer + at, '\0', (size_t)got - at);

            if (end == NULL) {
                return -5;
            }
            at = (size_t)(end - answer) + 1;
        }
        if (count >= VOL_WIN_MOST || strlen(mount) > MAX_PATH) {
            return -5;
        }
        (void)snprintf(mounts[count], MAX_PATH + 1, "%s", mount);
        count += 1;
    }
    return count;
}

static inline int64_t vol_past_left_out(void) {
    static char plain[VOL_WIN_MOST][MAX_PATH + 1];
    static char altered[VOL_WIN_MOST][MAX_PATH + 1];
    int n = vol_win_list(plain, false, false);
    int m = vol_win_list(altered, true, false);
    int kept = 0;

    if (n < 0 || m < 0) {
        return n == -5 || m == -5 ? -5 : -1;
    }
    if (vol_win_first[0] == '\0') {
        return -4;
    }
    for (int i = 0; i < n; i += 1) {
        if (strcmp(plain[i], vol_win_first) == 0) {
            continue;
        }
        if (kept >= m || strcmp(plain[i], altered[kept]) != 0) {
            return -2;
        }
        kept += 1;
    }
    return kept == m && m == n - 1 ? 1 : -2;
}

static inline int64_t vol_walk_broken_keeps_letters(void) {
    static char plain[VOL_WIN_MOST][MAX_PATH + 1];
    static char broken[VOL_WIN_MOST][MAX_PATH + 1];
    int n = vol_win_list(plain, false, false);
    int m = vol_win_list(broken, false, true);
    int kept = 0;

    if (n < 0 || m < 0) {
        return n == -5 || m == -5 ? -5 : -1;
    }
    for (int i = 0; i < n; i += 1) {
        bool letter = strlen(plain[i]) == 3 && plain[i][1] == ':' && plain[i][2] == '\\';

        if (!letter) {
            continue;
        }
        if (kept >= m || strcmp(plain[i], broken[kept]) != 0) {
            return -2;
        }
        kept += 1;
    }
    return kept == m && m > 0 ? 1 : -2;
}

#else

/* Every header the floor includes, first, so the wrappers rename the
 * floor's calls and never the system's declarations of them. */
#include <errno.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <sys/attr.h>
#include <sys/mount.h>
#include <sys/param.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/sysmacros.h>
#include <sys/types.h>
#endif

/* The mounts the case alters and the mount folders the list owes. */
#define VOL_ROOM 4096
#define VOL_OWED 512
#define VOL_FOLDER 1024

static char vol_owed[VOL_OWED][VOL_FOLDER];
static int vol_owed_count;
static int vol_altered;
static char vol_largest[VOL_FOLDER];

/* The figure the third altered mount's size is made: the largest `int64_t`,
 * in blocks of one byte. */
#define VOL_LARGEST UINT64_C(9223372036854775807)

static void vol_owe(const char *folder) {
    if (vol_owed_count < VOL_OWED) {
        (void)snprintf(vol_owed[vol_owed_count], VOL_FOLDER, "%s", folder);
    }
    vol_owed_count += 1;
}

#if defined(__APPLE__)

/* The system's mounts, three altered once the table is the full reading:
 * the first's size 2^51 blocks of 4,096 bytes, 2^63 bytes; the second's
 * available blocks all of 64 bits' ones; the third's size the largest
 * `int64_t` in blocks of one byte, its free and available none. */
static int vol_getfsstat(struct statfs *table, int bytes, int mode) {
    int got = getfsstat(table, bytes, mode);

    if (table == NULL || got < 4) {
        return got;
    }
    vol_owed_count = 0;
    vol_altered = 0;
    for (int i = 0; i < got; i += 1) {
        struct statfs *s = &table[i];

        if (i == 0) {
            s->f_bsize = 4096;
            s->f_blocks = UINT64_C(1) << 51;
            vol_altered += 1;
            continue;
        }
        if (i == 1) {
            s->f_bavail = UINT64_MAX;
            vol_altered += 1;
            continue;
        }
        if (i == 2) {
            s->f_bsize = 1;
            s->f_blocks = VOL_LARGEST;
            s->f_bfree = 0;
            s->f_bavail = 0;
            vol_altered += 1;
            (void)snprintf(vol_largest, sizeof vol_largest, "%s", s->f_mntonname);
        }
        vol_owe(s->f_mntonname);
    }
    return got;
}

#define getfsstat(table, bytes, mode) vol_getfsstat(table, bytes, mode)

#else

/* The mounts `statvfs` answers, in the order the floor asks them, three
 * altered: the first told 2^51 blocks of 4,096 bytes, 2^63 bytes; the
 * second all of 64 bits' free blocks; the third the largest `int64_t` in
 * blocks of one byte, its free and available none. */
static int vol_asked;

static int vol_statvfs(const char *path, struct statvfs *room) {
    int said = statvfs(path, room);

    if (said != 0) {
        return said;
    }
    if (vol_asked == 0) {
        room->f_frsize = 4096;
        room->f_bsize = 4096;
        room->f_blocks = (fsblkcnt_t)(UINT64_C(1) << 51);
        vol_altered += 1;
    } else if (vol_asked == 1) {
        room->f_bfree = (fsblkcnt_t)UINT64_MAX;
        vol_altered += 1;
    } else {
        if (vol_asked == 2) {
            room->f_frsize = 1;
            room->f_bsize = 1;
            room->f_blocks = (fsblkcnt_t)VOL_LARGEST;
            room->f_bfree = 0;
            room->f_bavail = 0;
            vol_altered += 1;
            (void)snprintf(vol_largest, sizeof vol_largest, "%s", path);
        }
        vol_owe(path);
    }
    vol_asked += 1;
    return said;
}

#define statvfs(path, room) vol_statvfs(path, room)

#endif

/* The floor's doors under names of the case's own, every function
 * `hero_volumes.h` declares (the member's whole set of external definitions
 * on Darwin and Linux, `nm` of it on 2026-12-08), so the copy compiled here
 * replaces none of the runtime's (`ffi_defined_twice`, defect 3178). */
#define hero_volumes_last_error vol_hero_volumes_last_error
#define hero_volumes_list vol_hero_volumes_list
#define hero_volumes_last_os_error vol_hero_volumes_last_os_error
#define hero_volumes_last_why vol_hero_volumes_last_why
#define hero_volumes_whys vol_hero_volumes_whys
#define hero_volumes_why_at vol_hero_volumes_why_at
#define hero_volumes_why_of vol_hero_volumes_why_of
#define hero_volumes_why_kind vol_hero_volumes_why_kind
#define hero_volumes_why_words vol_hero_volumes_why_words
#include "platform/hero_volumes.c"
#if defined(__APPLE__)
#undef getfsstat
#else
#undef statvfs
#endif

/* The `field`th field of the entry that begins at `at` in the answer's
 * `n` bytes, and where the next entry begins, into `next`: NULL where the
 * answer ends inside the entry. */
static const char *vol_field(const char *answer, size_t n, size_t at, int field, size_t *next) {
    const char *found = NULL;

    for (int i = 0; i < HERO_VOLUMES_FIELDS; i += 1) {
        const char *end = at < n ? memchr(answer + at, '\0', n - at) : NULL;

        if (end == NULL) {
            return NULL;
        }
        if (i == field) {
            found = answer + at;
        }
        at = (size_t)(end - answer) + 1;
    }
    *next = at;
    return found;
}

static inline int64_t vol_past_left_out(void) {
    static char answer[1 << 20];
    int64_t need;
    int64_t got;
    size_t at = 0;
    int seen = 0;
    bool largest = false;

#if defined(__linux__)
    vol_asked = 0;
    vol_owed_count = 0;
    vol_altered = 0;
#endif
    need = hero_volumes_list(NULL, 0);
    if (need < 0) {
        return -1;
    }
    if ((uint64_t)need > sizeof answer) {
        return -5;
    }
#if defined(__linux__)
    vol_asked = 0;
    vol_owed_count = 0;
    vol_altered = 0;
#endif
    got = hero_volumes_list(answer, sizeof answer);
    if (got < 0) {
        return -1;
    }
    if (vol_altered < 3 || vol_owed_count < 1) {
        return -4;
    }
    if (vol_owed_count > VOL_OWED || (uint64_t)got > sizeof answer) {
        return -5;
    }
    while (at < (size_t)got) {
        size_t next = 0;
        const char *folder = vol_field(answer, (size_t)got, at, 0, &next);
        const char *total = vol_field(answer, (size_t)got, at, 4, &next);

        if (folder == NULL || total == NULL || seen >= vol_owed_count || strcmp(folder, vol_owed[seen]) != 0) {
            return -2;
        }
        if (strcmp(folder, vol_largest) == 0 && strcmp(total, "9223372036854775807") == 0) {
            largest = true;
        }
        seen += 1;
        at = next;
    }
    if (seen != vol_owed_count) {
        return -2;
    }
    return largest ? 1 : -3;
}

/* The walk of the folders volumes are mounted on is Windows' alone. */
static inline int64_t vol_walk_broken_keeps_letters(void) {
    return 1;
}

#endif
