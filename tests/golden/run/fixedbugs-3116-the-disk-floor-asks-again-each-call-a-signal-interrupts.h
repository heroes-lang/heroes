/* Defect 3116 (lane b-platform, round 268): the disk floor asks the system
 * again for each call a signal interrupts, `truncate`, `chmod` and its
 * `fchmodat` twin, `chown`, `lchown` and the space of a volume (`statfs` on
 * Darwin, `statvfs` on Linux), as it asks `open`, `fsync` and `flock`
 * again. Until the repair each answered -1 with EINTR, which Darwin's
 * truncate(2), chmod(2) and chown(2) and Linux's truncate(2) and statvfs(3)
 * list, and Rebel's `fs.truncate`, `fs.set_permission`,
 * `fs.set_link_permission`, `fs.set_owner`, `fs.set_link_owner` and
 * `fs.space` failed `failed` for a reason no program caused.
 *
 * A signal lands inside one of those calls only where the call waits on
 * something that can be interrupted, a network volume or a file system in
 * user space, which no case can hold still on every platform. So this
 * header is the floor itself, `platform/hero_disk.c` compiled into the
 * program under names of its own with those calls wrapped (the
 * connect-order header's way, `the-platform-layer-connect-order.h`, its
 * doors renamed so the runtime's own stand beside them): each wrapped call
 * answers -1 with EINTR
 * for as many times as the case arms it, counting every time it is asked,
 * and then asks the system. Each function below arms three interruptions,
 * asks one door of a file or a folder of its own under the system's
 * temporary folder, and answers 1 where the door answered 0, its call was
 * asked four times, and what the door changes, or reads, holds; else the
 * negative number of the step that did not hold: -1 the file or the folder
 * not made, -2 the door failed, -3 the call asked other than four times,
 * -4 what it changes not changed, or what it reads not read. Measured
 * before the repair on this Mac: every line -2, the door's kind
 * `HERO_DISK_OTHER` and its system number EINTR.
 *
 * Windows has no EINTR, and its arm of the floor asks other calls: each
 * function answers 1 there and asks nothing. */
#if defined(_WIN32)

#include <stdint.h>

static inline int64_t eintr_length(void) {
    return 1;
}

static inline int64_t eintr_permission(void) {
    return 1;
}

static inline int64_t eintr_link_permission(void) {
    return 1;
}

static inline int64_t eintr_owner(void) {
    return 1;
}

static inline int64_t eintr_link_owner(void) {
    return 1;
}

static inline int64_t eintr_space(void) {
    return 1;
}

#else

/* Every header the floor includes, first, so the wrappers below rename the
 * floor's calls and never the system's declarations of them. */
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <sys/mount.h>
#include <sys/param.h>
#else
#include <sys/statvfs.h>
#endif
#if defined(__linux__)
#include <linux/stat.h>
#include <sys/syscall.h>
#endif

/* How many more times a wrapped call answers EINTR before it asks the
 * system, and how many times a wrapped call was asked. One door runs at a
 * time, on the thread that runs `main`. */
static int eintr_left;
static int eintr_asked;

/* Whether the wrapped call answers EINTR this time: true while the case's
 * interruptions last, each counted. */
static int eintr_interrupted(void) {
    eintr_asked += 1;
    if (eintr_left > 0) {
        eintr_left -= 1;
        errno = EINTR;
        return 1;
    }
    return 0;
}

static int eintr_truncate(const char *path, off_t length) {
    return eintr_interrupted() ? -1 : truncate(path, length);
}

static int eintr_chmod(const char *path, mode_t mode) {
    return eintr_interrupted() ? -1 : chmod(path, mode);
}

static int eintr_fchmodat(int at, const char *path, mode_t mode, int flags) {
    return eintr_interrupted() ? -1 : fchmodat(at, path, mode, flags);
}

static int eintr_chown(const char *path, uid_t owner, gid_t group) {
    return eintr_interrupted() ? -1 : chown(path, owner, group);
}

static int eintr_lchown(const char *path, uid_t owner, gid_t group) {
    return eintr_interrupted() ? -1 : lchown(path, owner, group);
}

#if defined(__APPLE__)
static int eintr_statfs(const char *path, struct statfs *info) {
    return eintr_interrupted() ? -1 : statfs(path, info);
}
#else
static int eintr_statvfs(const char *path, struct statvfs *info) {
    return eintr_interrupted() ? -1 : statvfs(path, info);
}
#endif

/* Function-like, so `struct statfs` and `struct statvfs` keep their names. */
#define truncate(path, length) eintr_truncate(path, length)
#define chmod(path, mode) eintr_chmod(path, mode)
#define fchmodat(at, path, mode, flags) eintr_fchmodat(at, path, mode, flags)
#define chown(path, owner, group) eintr_chown(path, owner, group)
#define lchown(path, owner, group) eintr_lchown(path, owner, group)
#if defined(__APPLE__)
#define statfs(path, info) eintr_statfs(path, info)
#else
#define statvfs(path, info) eintr_statvfs(path, info)
#endif
/* The floor's doors under names of the case's own, every function
 * `hero_disk.h` declares, so the copy compiled here replaces none of the
 * runtime's: a header that defines a name the runtime defines is refused
 * (`ffi_defined_twice`, defect 3178), and a door added to the header and not
 * to this list is refused so, loudly. The names stay renamed below, where
 * the case calls the copy. */
#define hero_disk_last_error eintr_hero_disk_last_error
#define hero_disk_last_os_error eintr_hero_disk_last_os_error
#define hero_disk_facts eintr_hero_disk_facts
#define hero_disk_facts_through eintr_hero_disk_facts_through
#define hero_disk_same eintr_hero_disk_same
#define hero_disk_make_folder eintr_hero_disk_make_folder
#define hero_disk_remove eintr_hero_disk_remove
#define hero_disk_rename eintr_hero_disk_rename
#define hero_disk_scan eintr_hero_disk_scan
#define hero_disk_link_target eintr_hero_disk_link_target
#define hero_disk_set_times eintr_hero_disk_set_times
#define hero_disk_set_length eintr_hero_disk_set_length
#define hero_disk_enter eintr_hero_disk_enter
#define hero_disk_temp_folder eintr_hero_disk_temp_folder
#define hero_disk_space eintr_hero_disk_space
#define hero_disk_set_owner eintr_hero_disk_set_owner
#define hero_disk_set_link_owner eintr_hero_disk_set_link_owner
#define hero_disk_last_why eintr_hero_disk_last_why
#define hero_disk_whys eintr_hero_disk_whys
#define hero_disk_why_at eintr_hero_disk_why_at
#define hero_disk_why_of eintr_hero_disk_why_of
#define hero_disk_why_kind eintr_hero_disk_why_kind
#define hero_disk_why_words eintr_hero_disk_why_words
#define hero_disk_other_kind eintr_hero_disk_other_kind
#define hero_disk_made eintr_hero_disk_made
#define hero_disk_owner eintr_hero_disk_owner
#define hero_disk_link eintr_hero_disk_link
#define hero_disk_symlink eintr_hero_disk_symlink
#define hero_disk_set_permission eintr_hero_disk_set_permission
#define hero_disk_set_link_permission eintr_hero_disk_set_link_permission
#define hero_disk_set_link_times eintr_hero_disk_set_link_times
#define hero_disk_lock eintr_hero_disk_lock
#define hero_disk_unlock eintr_hero_disk_unlock
#define hero_disk_replace eintr_hero_disk_replace
#define hero_disk_sync_folder eintr_hero_disk_sync_folder
#define hero_disk_map_open eintr_hero_disk_map_open
#define hero_disk_map_size eintr_hero_disk_map_size
#define hero_disk_map_read eintr_hero_disk_map_read
#define hero_disk_map_write eintr_hero_disk_map_write
#define hero_disk_map_flush eintr_hero_disk_map_flush
#define hero_disk_map_close eintr_hero_disk_map_close
#include "platform/hero_disk.c"
#undef truncate
#undef chmod
#undef fchmodat
#undef chown
#undef lchown
#if defined(__APPLE__)
#undef statfs
#else
#undef statvfs
#endif

/* The interruptions each door meets, and the times its call is then asked. */
#define EINTR_ARMED 3

/* The case's folder under the system's temporary folder, and a file of ten
 * bytes in it, the paths into `folder` and `file`: 0, or -1. */
static int eintr_made(char *folder, size_t folder_room, char *file, size_t file_room) {
    const char *under = getenv("TMPDIR");
    FILE *out;

    if (under == NULL || under[0] == '\0') {
        under = "/tmp";
    }
    if (snprintf(folder, folder_room, "%s/heroes-3116-XXXXXX", under) >= (int)folder_room ||
        mkdtemp(folder) == NULL) {
        return -1;
    }
    if (snprintf(file, file_room, "%s/file", folder) >= (int)file_room) {
        (void)rmdir(folder);
        return -1;
    }
    out = fopen(file, "wb");
    if (out == NULL) {
        (void)rmdir(folder);
        return -1;
    }
    if (fwrite("0123456789", 1, 10, out) != 10) {
        (void)fclose(out);
        (void)unlink(file);
        (void)rmdir(folder);
        return -1;
    }
    if (fclose(out) != 0) {
        (void)unlink(file);
        (void)rmdir(folder);
        return -1;
    }
    return 0;
}

static void eintr_gone(const char *folder, const char *file) {
    (void)unlink(file);
    (void)rmdir(folder);
}

static void eintr_arm(void) {
    eintr_left = EINTR_ARMED;
    eintr_asked = 0;
}

/* The answer of a door that answered `door`: 1, -2 or -3; `held` is whether
 * what it changes holds, read after it. */
static int64_t eintr_judged(int64_t door, int held) {
    if (door != 0) {
        return -2;
    }
    if (eintr_asked != EINTR_ARMED + 1) {
        return -3;
    }
    return held ? 1 : -4;
}

/* `fs.truncate`'s door: ten bytes made three. */
static inline int64_t eintr_length(void) {
    char folder[1024];
    char file[1100];
    struct stat is;
    int64_t door;

    if (eintr_made(folder, sizeof folder, file, sizeof file) != 0) {
        return -1;
    }
    eintr_arm();
    door = hero_disk_set_length(file, 3);
    eintr_left = 0;
    int held = stat(file, &is) == 0 && is.st_size == 3;
    eintr_gone(folder, file);
    return eintr_judged(door, held);
}

/* `fs.set_permission`'s door: the file's mode made 0600. */
static inline int64_t eintr_permission(void) {
    char folder[1024];
    char file[1100];
    struct stat is;
    int64_t door;

    if (eintr_made(folder, sizeof folder, file, sizeof file) != 0) {
        return -1;
    }
    eintr_arm();
    door = hero_disk_set_permission(file, 0600);
    eintr_left = 0;
    int held = stat(file, &is) == 0 && (is.st_mode & 07777) == 0600;
    eintr_gone(folder, file);
    return eintr_judged(door, held);
}

/* `fs.set_link_permission`'s door, of a file that is no link, whose own
 * mode it changes: made 0640. */
static inline int64_t eintr_link_permission(void) {
    char folder[1024];
    char file[1100];
    struct stat is;
    int64_t door;

    if (eintr_made(folder, sizeof folder, file, sizeof file) != 0) {
        return -1;
    }
    eintr_arm();
    door = hero_disk_set_link_permission(file, 0640);
    eintr_left = 0;
    int held = lstat(file, &is) == 0 && (is.st_mode & 07777) == 0640;
    eintr_gone(folder, file);
    return eintr_judged(door, held);
}

/* `fs.set_owner`'s door, the owner and the group each -1, which leaves
 * them as they are: a change any user may ask of a file of their own. */
static inline int64_t eintr_owner(void) {
    char folder[1024];
    char file[1100];
    struct stat before;
    struct stat after;
    int64_t door;

    if (eintr_made(folder, sizeof folder, file, sizeof file) != 0) {
        return -1;
    }
    if (stat(file, &before) != 0) {
        eintr_gone(folder, file);
        return -1;
    }
    eintr_arm();
    door = hero_disk_set_owner(file, -1, -1);
    eintr_left = 0;
    int held = stat(file, &after) == 0 && after.st_uid == before.st_uid && after.st_gid == before.st_gid;
    eintr_gone(folder, file);
    return eintr_judged(door, held);
}

/* `fs.set_link_owner`'s door, the same change of a file that is no link. */
static inline int64_t eintr_link_owner(void) {
    char folder[1024];
    char file[1100];
    struct stat before;
    struct stat after;
    int64_t door;

    if (eintr_made(folder, sizeof folder, file, sizeof file) != 0) {
        return -1;
    }
    if (lstat(file, &before) != 0) {
        eintr_gone(folder, file);
        return -1;
    }
    eintr_arm();
    door = hero_disk_set_link_owner(file, -1, -1);
    eintr_left = 0;
    int held = lstat(file, &after) == 0 && after.st_uid == before.st_uid && after.st_gid == before.st_gid;
    eintr_gone(folder, file);
    return eintr_judged(door, held);
}

/* `fs.space`'s door, of the case's folder: a volume of some size, its
 * figures in order. */
static inline int64_t eintr_space(void) {
    char folder[1024];
    char file[1100];
    int64_t available = -1;
    int64_t unreserved = -1;
    int64_t whole = -1;
    int64_t door;

    if (eintr_made(folder, sizeof folder, file, sizeof file) != 0) {
        return -1;
    }
    eintr_arm();
    door = hero_disk_space(folder, &available, &unreserved, &whole);
    eintr_left = 0;
    int held = whole > 0 && unreserved >= 0 && unreserved <= whole && available >= 0 && available <= whole;
    eintr_gone(folder, file);
    return eintr_judged(door, held);
}

#endif
