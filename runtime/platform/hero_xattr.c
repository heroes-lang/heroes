/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_xattr.c — the platform layer's extended attributes, one
 * member of the archive the compiler puts on every program's link line
 * (M-rebel-library, gap G07). Its header, `hero_xattr.h`, says what each
 * function answers; this file says how each platform gets there.
 *
 * ITS OWN HEADER FIRST (held by the net's `runtime` suite), so an arm that
 * defines another signature than the header's is `conflicting types` where
 * it is compiled.
 *
 * NOTHING SURVIVES BETWEEN CALLS BUT THE LAST ERROR, which is per thread. What
 * one call needs on Windows (a wide path, a stream listing) it takes through
 * `parts/alloc.c`, the single allocation point (the net's `runtime` suite,
 * rule 1), and gives back before it returns.
 *
 * A READING THAT CHANGES UNDER IT IS READ AGAIN: on POSIX a list or a value
 * is measured, then read into the caller's room, and a value that grew in
 * between (`ERANGE`) is measured again, at most `HERO_XATTR_TRIES` times.
 *
 * ON WINDOWS THE FILE IS HELD WHILE ITS STREAM IS ASKED: the path is opened
 * first, with no `FILE_SHARE_DELETE`, so a stream is never written on a file
 * made in its place, since opening `file:name` to write makes `file` where
 * nothing is there.
 */

#include "hero_xattr.h"

#include "hero_layer_alloc.h"
#include "hero_layer_path.h"

/* The shape of the table of why a call failed, and its reading (lane
 * b41-errno-files). */
#include "hero_layer_reasons.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#if defined(_WIN32)
#include <windows.h>
#include <wchar.h>
#else
#include <errno.h>
#include <limits.h>
#if defined(__APPLE__) || defined(__linux__)
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/xattr.h>
#endif
#if defined(__linux__)
#include <linux/limits.h>
#endif
#endif

static _Thread_local int64_t hero_xattr_kind;
static _Thread_local int64_t hero_xattr_os;

/* The reason of the last failure, a row of `hero_xattr_reasons` below, 0
 * for none (lane b41-errno-files). */
static _Thread_local int64_t hero_xattr_why;


/* -- why a call failed: the one table -------------------------------------- */

/* **EVERY REASON A CALL OF THIS MEMBER FAILS FOR, ITS KIND AND ITS WORDS, IN
 * ONE TABLE** (lane b41-errno-files, 2026-12-04). Until then a number found
 * its kind in a `switch` and `fs/xattr` gave a kind one sentence, so a path
 * whose links loop read *the system refused it, its number 62*, a path or a
 * name too long alike as *the system takes no such name or value*, Darwin's
 * `EPERM` for an object that keeps no attribute *the file's permission*, a
 * read-only volume a refusal of this program's, a list that changed size on
 * eight readings a refusal of the system's, and Linux's `ENODATA` of an
 * attribute this process may not see an absence. Here each row is one
 * reason, the shape and its reading `hero_layer_reasons.h`'s: the call it is
 * met at, the system's number, its kind, whether a call can meet it, and
 * words true of every way the reason arises there.
 *
 * THE SOURCES, READ 2026-12-04 (`logs/b41/errno-files/research-xattr.md`):
 * Darwin's getxattr(2), listxattr(2), setxattr(2) and removexattr(2) of the
 * macOS 27.2.1 SDK; Linux's of man-pages 6.9.1 in the image, with stat(2),
 * which every one names; on Windows the codes the arm classed until then and
 * those Microsoft's pages of its calls name, unrun. Measured on this Mac the
 * same day (`logs/b41/errno-files/cprobe/mac-xattr.txt` and the research's
 * probes): ENOENT, which Darwin's pages do not list, for a path that names
 * nothing; ENAMETOOLONG for a name of 128 bytes and for a path too long;
 * EPERM for a resource fork, for `/dev/null` and for `/`, the sealed system
 * volume, where its page names EROFS; ERANGE for `com.apple.FinderInfo` of 3
 * bytes; a value of 300,000 bytes kept.
 *
 * **WHAT A LINUX WRITE MEETS, MEASURED 2026-12-05** (defect 3126, lane
 * b41-xattr, `logs/b41/xattr/linux/probe-run.txt` and `probe-run-2.txt`: the
 * Linux arm64 image, kernel 7.0.14, overlayfs, tmpfs, and ext2, ext4, ext4
 * with `ea_inode`, xfs, btrfs and f2fs on a loop, as root and as nobody;
 * xattr(7) and the kernel's `fs/xattr.c` read beside setxattr(2)). Until
 * then the table held what setxattr(2) names, which is not all a write meets:
 * a value past 65,536 bytes is `E2BIG` on every volume, the kernel's own
 * bound, which no page of the call names, and f2fs answers `E2BIG` too where
 * the room it keeps for a file's attributes is short; ext4, btrfs and the
 * Docker image's overlay answer `ENOSPC` for a value past that room while the
 * volume has gigabytes free; a name that is a namespace alone (`user.`) is
 * `EINVAL` at every call, and so is a value its name does not take
 * (`system.posix_acl_access`, `security.capability`); `EACCES` is also the
 * file's own permission, at a reading, a write and a removal; `EPERM` also a
 * sticky folder this user does not own. ERANGE of a write, the row below,
 * was met on none of those volumes for a value: the kernel's own `ERANGE` is
 * a name empty or past 255 bytes, which this layer refuses first, and this
 * kernel serves an ext2 volume through ext4, whose answer is `ENOSPC`; it
 * stays the row setxattr(2) names, a volume's own limit, which ext2's own
 * driver gives a value past one block (`fs/ext2/xattr.c`, read). */
#define HERO_XATTR_ROW(why, call, number, kind, arises, words)                                                        \
    { HERO_XATTR_WHY_##why, HERO_XATTR_CALL_##call, HERO_XATTR_##kind, arises,                                         \
      (int64_t)(number), HERO_REASON_NONE, words }
#define HERO_XATTR_EVERY(why, number, kind, arises, words)                                                            \
    { HERO_XATTR_WHY_##why, HERO_REASON_EVERY, HERO_XATTR_##kind, arises, (int64_t)(number), HERO_REASON_NONE, words }
#define HERO_XATTR_TOLD(why, kind, words)                                                                             \
    { HERO_XATTR_WHY_##why, HERO_XATTR_CALL_LAYER, HERO_XATTR_##kind, true, HERO_REASON_NONE, HERO_REASON_NONE, words }
#define HERO_XATTR_ALSO(call, number, why) { HERO_XATTR_CALL_##call, (int64_t)(number), HERO_XATTR_WHY_##why }
#define HERO_XATTR_ALSO_EVERY(number, why) { HERO_REASON_EVERY, (int64_t)(number), HERO_XATTR_WHY_##why }

/* The bounds the layer's own rows name in their words, the readings of a
 * list or a value that changes under them, `HERO_XATTR_TRIES`, and Windows'
 * longest listing, `HERO_XATTR_LISTING_MOST`, are held there to the constant
 * where it is defined; the 255 bytes of a Linux name, where it is checked;
 * the 65,536 bytes of a Linux value, which the system's row names, here. */
#if defined(__linux__)
_Static_assert(XATTR_SIZE_MAX == 65536, "the row of a value past Linux's bound names 65,536 bytes");
#endif

static const hero_reason hero_xattr_reasons[] = {
    /* The layer's own refusals, before or without the system. */
    HERO_XATTR_TOLD(ARGUMENT, INVALID,
                    "the layer refuses the argument: a count with no buffer, or a way of writing it does not know"),
    HERO_XATTR_TOLD(EMPTY, INVALID, "the path or the attribute's name is empty, and names nothing"),
    HERO_XATTR_TOLD(VALUE_ROOM, TOO_LARGE, "the value is larger than the system takes in one call"),
#if defined(__APPLE__) || defined(__linux__)
    HERO_XATTR_TOLD(RETRIES, OTHER,
                    "the list or the value changed size on each of 8 readings, and was not read whole"),
#if defined(__linux__)
    HERO_XATTR_TOLD(NAME_ROOM, INVALID, "the attribute's name is longer than the 255 bytes this system keeps for one"),
    /* `EPERM` of a `user.` name on what is no file and no folder, asked of
     * the object (`hero_xattr_none_kept`). */
    HERO_XATTR_TOLD(NONE_KEPT, ABSENT,
                    "it has no attribute of that name: Linux keeps `user.` attributes on files and folders alone "
                    "(system error {number})"),
#endif

    /* What the system answers, whichever call met it. */
    HERO_XATTR_EVERY(NOTHING, ENOENT, NOT_FOUND, true, "nothing is there, or a link on the path names nothing"),
    HERO_XATTR_EVERY(THROUGH_FILE, ENOTDIR, NOT_A_DIRECTORY, true, "a part of the path is not a folder"),
#if defined(__APPLE__)
    HERO_XATTR_EVERY(NAME_LONG, ENAMETOOLONG, INVALID, true,
                     "the attribute's name is longer than the 127 bytes Darwin keeps for one, or the path holds a name "
                     "longer than this system takes, or is longer than it takes once its links are followed (system "
                     "error {number})"),
#else
    HERO_XATTR_EVERY(NAME_LONG, ENAMETOOLONG, INVALID, true, HERO_REASON_WORDS_PATH_LONG),
#endif
    HERO_XATTR_EVERY(LOOPS, ELOOP, INVALID, true, HERO_REASON_WORDS_PATH_LOOPS),
#if defined(__APPLE__)
    HERO_XATTR_EVERY(DENIED, EACCES, DENIED, true,
                     "a folder on the path's way may not be searched by this user, or an access list keeps the file's "
                     "attributes from this user (system error {number})"),
    HERO_XATTR_EVERY(REFUSED_HERE, EPERM, DENIED, true,
                     "the system keeps attributes off this object: it is no kind that holds them, a device or a "
                     "resource fork, or the system protects it (system error {number})"),
    HERO_XATTR_EVERY(ABSENT, ENOATTR, ABSENT, true, "it has no attribute of that name"),
    HERO_XATTR_ROW(FILES_ONLY, READ, EISDIR, UNSUPPORTED, true,
                   "the attribute is one only files keep, and the path names a folder or another object (system error "
                   "{number})"),
    HERO_XATTR_EVERY(NOT_UTF8, EINVAL, INVALID, true,
                     "the attribute's name is no UTF-8 text, which Darwin takes alone (system error {number})"),
    HERO_XATTR_ROW(SIZE_REFUSED, WRITE, ERANGE, INVALID, true,
                   "the value's size is one the attribute's name does not take, as `com.apple.FinderInfo` takes 32 "
                   "bytes alone (system error {number})"),
    HERO_XATTR_ROW(TOO_LARGE, WRITE, E2BIG, TOO_LARGE, true,
                   "the value is larger than this volume keeps for one attribute (system error {number})"),
    /* A list or a value is measured with no room first, and a reading too
     * short for it is asked again (`hero_xattr_fill`). */
    HERO_XATTR_EVERY(ROOM_SHORT, ERANGE, OTHER, false,
                     "the room for the answer was short, which this layer measures first and asks again (system error "
                     "{number})"),
#else
    /* A `user.` attribute is read, written and removed as the file's own
     * permission lets this user read or write the file (xattr(7); measured as
     * nobody, a reading of a file of mode 0600 and a write and a removal of
     * one of 0644 that root owns, and a write of one's own of 0444). */
    HERO_XATTR_EVERY(DENIED, EACCES, DENIED, true,
                     "a folder on the path's way may not be searched by this user, or the file's permission keeps its "
                     "`user.` attributes from this user (system error {number})"),
    /* The kernel's own refusals of a change (`fs/xattr.c`, read): a file
     * marked immutable or append-only, an owner the mount does not map, a
     * namespace this user may not change (`trusted.`, `security.`), a
     * `user.` name on what is no file and no folder, and a sticky folder
     * this user does not own; measured but the owner the mount does not
     * map. */
    HERO_XATTR_EVERY(REFUSED_HERE, EPERM, DENIED, true,
                     "the file is marked immutable or append-only, its owner is one this mount does not map, the "
                     "attribute's namespace is one this user may not change, the object holds no `user.` attribute, a "
                     "link, a pipe or a device, or it is a sticky folder this user does not own (system error "
                     "{number})"),
    HERO_XATTR_EVERY(ABSENT, ENODATA, ABSENT, true, "it has no attribute of that name, or this process may not see that one"),
    /* setxattr(2)'s *a filesystem-specific limit*: met on none of the
     * volumes measured (the member's comment above). */
    HERO_XATTR_ROW(TOO_LARGE, WRITE, ERANGE, TOO_LARGE, true,
                   "the attribute's name or value is larger than this volume keeps for one (system error {number})"),
    /* Linux's `XATTR_SIZE_MAX`, held to the 65,536 bytes below, which the
     * kernel asks of a value before any volume is; and f2fs's own room for a
     * file's attributes (defect 3126). */
    HERO_XATTR_ROW(VALUE_PAST, WRITE, E2BIG, TOO_LARGE, true,
                   "the value is larger than the 65,536 bytes Linux takes for one attribute, or than the room the "
                   "volume has left for the file's attributes (system error {number})"),
    /* A volume keeps a file's attributes in a room of their own and answers
     * `ENOSPC` where a value does not fit there, whatever room it has left
     * besides: one block on ext4 without `ea_inode`, one item of its tree on
     * btrfs, measured with the image's overlay; the room tmpfs keeps for
     * every file's together, read in the kernel's `mm/shmem.c` (defect
     * 3126). */
    HERO_XATTR_ROW(ATTRIBUTES_FULL, WRITE, ENOSPC, LIMIT, true,
                   "the volume has no room left for this value among the file's attributes, or no room left at all "
                   "(system error {number})"),
    /* The member's own comment: Linux tells a name past `XATTR_NAME_MAX`
     * `ERANGE`, which a reading or a removal hands the system unchecked. */
    HERO_XATTR_EVERY(NAME_PAST, ERANGE, INVALID, true,
                     "the attribute's name is longer than the 255 bytes this system keeps for one (system error "
                     "{number})"),
    HERO_XATTR_ROW(VALUE_UNREAD, READ, E2BIG, TOO_LARGE, true,
                   "the value is larger than this system hands back in one call, though the volume keeps it (system "
                   "error {number})"),
    HERO_XATTR_ROW(LIST_TOO_LONG, NAMES, E2BIG, TOO_LARGE, true,
                   "the list of the attributes' names is longer than this system hands back in one call (system error "
                   "{number})"),
    /* f2fs keeps no `security.` attribute where Linux knows the namespace
     * (measured, defect 3126). */
    HERO_XATTR_ROW(BAD_NAMESPACE, WRITE, EOPNOTSUPP, UNSUPPORTED, true,
                   "the attribute's name opens with no namespace this system knows, `user.` among those it does, or "
                   "with one the volume does not keep, or the volume keeps no extended attributes, or has them turned "
                   "off (system error {number})"),
    /* The kernel resolves a name to its namespace's handler at every call,
     * and refuses one that is the namespace alone; a write's value is then
     * read as its namespace reads it (`fs/xattr.c`, read; measured, defect
     * 3126: `user.` and `trusted.` alone written, read and removed, and
     * `system.posix_acl_access` and `security.capability` of 3 bytes
     * written, on every volume, as root and as nobody). Until then this row
     * said no call meets it. */
    HERO_XATTR_EVERY(REFUSED_ARGUMENT, EINVAL, INVALID, true,
                     "the attribute's name is a namespace alone, as `user.` with nothing after it, or the value written "
                     "is none the name takes, as `system.posix_acl_access` takes an access list alone (system error "
                     "{number})"),
    HERO_XATTR_EVERY(BAD_DESCRIPTOR, EBADF, OTHER, false,
                     "the system refused a descriptor this layer never hands it (system error {number})"),
    HERO_XATTR_EVERY(LARGER, EOVERFLOW, OTHER, false,
                     "a size or a count of the file is larger than this system counts, which a count of 64 bits never "
                     "is (system error {number})"),
#endif
    HERO_XATTR_EVERY(EXISTS, EEXIST, EXISTS, true, "it has an attribute of that name already"),
    HERO_XATTR_EVERY(READ_ONLY, EROFS, DENIED, true, HERO_REASON_WORDS_READ_ONLY),
    HERO_XATTR_EVERY(NO_SPACE, ENOSPC, LIMIT, true, HERO_REASON_WORDS_NO_SPACE),
    HERO_XATTR_EVERY(QUOTA, EDQUOT, LIMIT, true, HERO_REASON_WORDS_QUOTA),
    HERO_XATTR_EVERY(NO_MEMORY, ENOMEM, LIMIT, true, "the system had no memory left for it (system error {number})"),
    HERO_XATTR_EVERY(IO, EIO, OTHER, true,
                     "an input or output error: the volume could not be read or written (system error {number})"),
    HERO_XATTR_EVERY(NO_ATTRIBUTES, ENOTSUP, UNSUPPORTED, true,
                     "the volume the file stands on keeps no extended attributes, or has them turned off (system error "
                     "{number})"),
    HERO_XATTR_EVERY(FAULT, EFAULT, OTHER, false, HERO_REASON_WORDS_FAULT),
#if defined(ENOTCAPABLE)
    HERO_XATTR_EVERY(NOT_CAPABLE, ENOTCAPABLE, DENIED, false,
                     "the system refused a path reaching outside what this process may reach, a rule this layer never "
                     "asks (system error {number})"),
#endif
    HERO_XATTR_EVERY(REFUSED, HERO_REASON_ANY, OTHER, true, HERO_REASON_WORDS_REFUSED),
#elif defined(_WIN32)
    HERO_XATTR_TOLD(BAD_STREAM_NAME, INVALID,
                    "the attribute's name holds `:`, `\\` or `/`, which no name of a stream on Windows holds"),
    HERO_XATTR_TOLD(LAYER_MEMORY, LIMIT, "this layer had no memory left for the call"),
    HERO_XATTR_TOLD(NOT_TEXT, NOT_TEXT, "the path or the attribute's name is no UTF-8 text, which Windows needs to read it"),
    HERO_XATTR_TOLD(NO_STREAMS, UNSUPPORTED, "the volume the file stands on keeps no named streams, where Windows keeps attributes"),
    HERO_XATTR_TOLD(LISTING_ROOM, LIMIT,
                    "the list of the attributes' names is longer than the 67,108,864 bytes this layer reads"),

    /* What Windows answers, unrun. */
    HERO_XATTR_EVERY(NOTHING, ERROR_FILE_NOT_FOUND, NOT_FOUND, true, "nothing is there, or a link on the path names nothing"),
    /* The stream is the attribute; the file was held first. */
    HERO_XATTR_ROW(ABSENT, STREAM, ERROR_FILE_NOT_FOUND, ABSENT, true, "it has no attribute of that name"),
    HERO_XATTR_EVERY(NOT_A_FOLDER, ERROR_DIRECTORY, NOT_A_DIRECTORY, true,
                     "a part of the path is no folder Windows takes as one (system error {number})"),
    HERO_XATTR_EVERY(NAME_LONG, ERROR_FILENAME_EXCED_RANGE, INVALID, true,
                     "the path, or the path with the attribute's name, is longer than Windows takes (system error "
                     "{number})"),
    HERO_XATTR_EVERY(BAD_NAME, ERROR_INVALID_NAME, INVALID, true,
                     "the path, or the attribute's name, holds a character Windows does not take (system error "
                     "{number})"),
    HERO_XATTR_EVERY(DENIED, ERROR_ACCESS_DENIED, DENIED, true,
                     "this user may not do it, the file is marked read-only, or it is being removed (system error "
                     "{number})"),
    HERO_XATTR_EVERY(READ_ONLY, ERROR_WRITE_PROTECT, DENIED, true,
                     "the volume the file stands on is protected from writing (system error {number})"),
    HERO_XATTR_EVERY(PRIVILEGE, ERROR_PRIVILEGE_NOT_HELD, DENIED, true, "this user holds no right to do it (system error {number})"),
    HERO_XATTR_EVERY(EXISTS, ERROR_FILE_EXISTS, EXISTS, true, "it has an attribute of that name already"),
    HERO_XATTR_EVERY(SHARED, ERROR_SHARING_VIOLATION, OTHER, true,
                     "another program holds the file open in a way that keeps this out (system error {number})"),
    HERO_XATTR_EVERY(LOCKED, ERROR_LOCK_VIOLATION, OTHER, true,
                     "another program holds a lock on the part of the stream asked (system error {number})"),
    HERO_XATTR_EVERY(NO_SPACE, ERROR_DISK_FULL, LIMIT, true, HERO_REASON_WORDS_NO_SPACE),
    HERO_XATTR_EVERY(QUOTA, ERROR_DISK_QUOTA_EXCEEDED, LIMIT, true, HERO_REASON_WORDS_QUOTA),
    HERO_XATTR_EVERY(NO_MEMORY, ERROR_NOT_ENOUGH_MEMORY, LIMIT, true, "the system had no memory left for it (system error {number})"),
    HERO_XATTR_EVERY(NO_DESCRIPTOR, ERROR_TOO_MANY_OPEN_FILES, LIMIT, true,
                     "this program holds as many handles as it may open, and the call needed one more (system error "
                     "{number})"),
    HERO_XATTR_EVERY(PAGE_QUOTA, ERROR_NOT_ENOUGH_QUOTA, LIMIT, true,
                     "this process may lock no more memory for the read or the write (system error {number})"),
    HERO_XATTR_EVERY(ABORTED, ERROR_OPERATION_ABORTED, OTHER, true,
                     "another thread of this program cancelled the call (system error {number})"),
    HERO_XATTR_EVERY(NO_ATTRIBUTES, ERROR_NOT_SUPPORTED, UNSUPPORTED, true,
                     "the volume has no such operation (system error {number})"),
    HERO_XATTR_EVERY(REFUSED, HERO_REASON_ANY, OTHER, true, HERO_REASON_WORDS_REFUSED),
#else
    HERO_XATTR_TOLD(NO_SYSTEM, UNSUPPORTED, "this system keeps no extended attribute this layer reads: Darwin, Linux and Windows do"),
#endif
};

static const hero_reason_also hero_xattr_also[] = {
#if defined(__APPLE__)
#if ENOTSUP != EOPNOTSUPP
    HERO_XATTR_ALSO_EVERY(EOPNOTSUPP, NO_ATTRIBUTES),
#endif
#elif defined(__linux__)
    /* Linux's `ENOTSUP` and `EOPNOTSUPP` are one number, its rows above: no
     * second number; 0, which no system's failure is, stands for none. */
    {0, 0, 0},
#elif defined(_WIN32)
    HERO_XATTR_ALSO_EVERY(ERROR_PATH_NOT_FOUND, NOTHING),
    HERO_XATTR_ALSO_EVERY(ERROR_INVALID_DRIVE, NOTHING),
    HERO_XATTR_ALSO_EVERY(ERROR_BAD_NETPATH, NOTHING),
    HERO_XATTR_ALSO_EVERY(ERROR_BAD_NET_NAME, NOTHING),
    HERO_XATTR_ALSO_EVERY(ERROR_BAD_PATHNAME, BAD_NAME),
    HERO_XATTR_ALSO_EVERY(ERROR_ALREADY_EXISTS, EXISTS),
    HERO_XATTR_ALSO_EVERY(ERROR_HANDLE_DISK_FULL, NO_SPACE),
    HERO_XATTR_ALSO_EVERY(ERROR_OUTOFMEMORY, NO_MEMORY),
    HERO_XATTR_ALSO_EVERY(ERROR_INVALID_FUNCTION, NO_ATTRIBUTES),
#else
    /* No system's number reaches this arm; 0 stands for none. */
    {0, 0, 0},
#endif
};

static const hero_reason_table hero_xattr_table = {
    hero_xattr_reasons,
    sizeof hero_xattr_reasons / sizeof hero_xattr_reasons[0],
    hero_xattr_also,
    sizeof hero_xattr_also / sizeof hero_xattr_also[0],
};

/* The failure of the reason `why`, the platform's number `os`: its row's
 * kind, as the -1 a call answers. */
static int64_t hero_xattr_failed_why(int64_t why, int64_t os) {
    const hero_reason *row = hero_reason_table_row(&hero_xattr_table, why);

    hero_xattr_kind = row != NULL ? row->kind : HERO_XATTR_OTHER;
    hero_xattr_os = os;
    hero_xattr_why = row != NULL ? why : 0;
    return -1;
}

/* The failure the layer itself finds, the reason `why`, with no number of
 * the system's. */
static int64_t hero_xattr_refused(int64_t why) {
    return hero_xattr_failed_why(why, 0);
}

#if defined(__APPLE__) || defined(__linux__) || defined(_WIN32)
static void hero_xattr_fine(void) {
    hero_xattr_kind = HERO_XATTR_OK;
    hero_xattr_os = 0;
    hero_xattr_why = 0;
}
#endif

int64_t hero_xattr_last_error(void) {
    return hero_xattr_kind;
}

int64_t hero_xattr_last_os_error(void) {
    return hero_xattr_os;
}

/* -- the table's doors (lane b41-errno-files) ------------------------------ */

int64_t hero_xattr_last_why(void) {
    return hero_xattr_why;
}

int64_t hero_xattr_whys(void) {
    return (int64_t)hero_xattr_table.count;
}

int64_t hero_xattr_why_at(int64_t row) {
    return hero_reason_table_at(&hero_xattr_table, row);
}

int64_t hero_xattr_why_of(int64_t call, int64_t number) {
    return hero_reason_table_of(&hero_xattr_table, call, number);
}

int64_t hero_xattr_why_kind(int64_t why, int64_t *call, int64_t *number, int64_t *arises) {
    return hero_reason_kind(hero_reason_table_row(&hero_xattr_table, why), call, number, arises);
}

int64_t hero_xattr_why_words(int64_t why, int64_t number, void *buffer, uint64_t count) {
    return hero_reason_words(hero_reason_table_row(&hero_xattr_table, why), number, buffer, count);
}

/* What every platform refuses before asking the system: a path or a name
 * that is not there or is empty, room counted and not given, a value
 * counted and not given, a mode the header does not name. */
static bool hero_xattr_args(const char *path, const char *name, bool named, const void *bytes, uint64_t count) {
    if (path == NULL || path[0] == 0 || (named && (name == NULL || name[0] == 0))) {
        (void)hero_xattr_refused(HERO_XATTR_WHY_EMPTY);
        return false;
    }
    if (bytes == NULL && count > 0) {
        (void)hero_xattr_refused(HERO_XATTR_WHY_ARGUMENT);
        return false;
    }
    return true;
}

#if defined(__APPLE__) || defined(__linux__)

/* How many times a list or a value that changes between its measure and its
 * reading is measured again before the call fails. */
#define HERO_XATTR_TRIES 8
_Static_assert(HERO_XATTR_TRIES == 8, "the row of a list read too often names 8 readings");

/* The failure the last system call reported, at the call `call`: the row of
 * its number there. Darwin tells a missing attribute `ENOATTR` and Linux
 * `ENODATA`; Darwin's `ENOTSUP` and `EOPNOTSUPP` are two numbers and Linux's
 * one: the table's rows. */
static int64_t hero_xattr_failed(int64_t call) {
    int code = errno;

    return hero_xattr_failed_why(hero_reason_table_of(&hero_xattr_table, call, code), (int64_t)code);
}

/* The room a call may write, at most what `size_t` and `ssize_t` count. */
static size_t hero_xattr_room(uint64_t count) {
    uint64_t most = (uint64_t)SSIZE_MAX;

    return (size_t)(count < most ? count : most);
}

static ssize_t hero_xattr_list_call(const char *path, char *buffer, size_t size, bool follow) {
#if defined(__APPLE__)
    return listxattr(path, buffer, size, follow ? 0 : XATTR_NOFOLLOW);
#else
    return follow ? listxattr(path, buffer, size) : llistxattr(path, buffer, size);
#endif
}

static ssize_t hero_xattr_get_call(const char *path, const char *name, void *buffer, size_t size, bool follow) {
#if defined(__APPLE__)
    return getxattr(path, name, buffer, size, 0, follow ? 0 : XATTR_NOFOLLOW);
#else
    return follow ? getxattr(path, name, buffer, size) : lgetxattr(path, name, buffer, size);
#endif
}

/* The fill form over a call that measures with no room and fails `ERANGE`
 * where the room it is given is short: measured, read where it fits, and
 * measured again where it grew in between. `name` is NULL for the list. */
static int64_t hero_xattr_fill(const char *path, const char *name, bool follow, void *buffer, uint64_t count) {
    size_t room = hero_xattr_room(count);
    int tries;

    for (tries = 0; tries < HERO_XATTR_TRIES; tries += 1) {
        ssize_t need = name == NULL ? hero_xattr_list_call(path, NULL, 0, follow)
                                    : hero_xattr_get_call(path, name, NULL, 0, follow);
        ssize_t got;

        if (need < 0) {
            return hero_xattr_failed(name == NULL ? HERO_XATTR_CALL_NAMES : HERO_XATTR_CALL_READ);
        }
        if ((uint64_t)need > (uint64_t)room || need == 0) {
            hero_xattr_fine();
            return (int64_t)need;
        }
        got = name == NULL ? hero_xattr_list_call(path, (char *)buffer, room, follow)
                           : hero_xattr_get_call(path, name, buffer, room, follow);
        if (got >= 0) {
            hero_xattr_fine();
            return (int64_t)got;
        }
        if (errno != ERANGE) {
            return hero_xattr_failed(name == NULL ? HERO_XATTR_CALL_NAMES : HERO_XATTR_CALL_READ);
        }
    }
    return hero_xattr_failed_why(HERO_XATTR_WHY_RETRIES, (int64_t)ERANGE);
}

int64_t hero_xattr_names(const char *path, int64_t follow, void *buffer, uint64_t count) {
    if (!hero_xattr_args(path, NULL, false, buffer, count)) {
        return -1;
    }
    return hero_xattr_fill(path, NULL, follow != 0, buffer, count);
}

int64_t hero_xattr_read(const char *path, const char *name, int64_t follow, void *buffer, uint64_t count) {
    if (!hero_xattr_args(path, name, true, buffer, count)) {
        return -1;
    }
    return hero_xattr_fill(path, name, follow != 0, buffer, count);
}

int64_t hero_xattr_write(const char *path, const char *name, const void *value, uint64_t size, int64_t follow,
                         int64_t mode) {
    int flags;
    int done;

    if (!hero_xattr_args(path, name, true, value, size)) {
        return -1;
    }
    if (mode == HERO_XATTR_EITHER) {
        flags = 0;
    } else if (mode == HERO_XATTR_ONLY_NEW) {
        flags = XATTR_CREATE;
    } else if (mode == HERO_XATTR_ONLY_EXISTING) {
        flags = XATTR_REPLACE;
    } else {
        return hero_xattr_refused(HERO_XATTR_WHY_ARGUMENT);
    }
    if (size > (uint64_t)SSIZE_MAX) {
        return hero_xattr_refused(HERO_XATTR_WHY_VALUE_ROOM);
    }
#if defined(__linux__)
    /* Linux's `XATTR_NAME_MAX`: a longer name is `ERANGE`, which a write
     * otherwise reads as a value past the volume's limit. */
    if (strlen(name) > 255) {
        return hero_xattr_refused(HERO_XATTR_WHY_NAME_ROOM);
    }
#endif
#if defined(__APPLE__)
    done = setxattr(path, name, value, (size_t)size, 0, flags | (follow != 0 ? 0 : XATTR_NOFOLLOW));
#else
    done = follow != 0 ? setxattr(path, name, value, (size_t)size, flags)
                       : lsetxattr(path, name, value, (size_t)size, flags);
#endif
    if (done != 0) {
        /* A write's own rows of the table. On Darwin `ERANGE` is a size a name
         * keeps for itself refusing the value (`com.apple.FinderInfo` is 32
         * bytes). On Linux a value past 65,536 bytes is `E2BIG` on every
         * volume, and past the room a volume keeps for the file's attributes
         * `ENOSPC`, or `E2BIG` on f2fs; `ERANGE` is a volume's own limit,
         * which none measured gives (defect 3126, the table's comment). */
        return hero_xattr_failed(HERO_XATTR_CALL_WRITE);
    }
    hero_xattr_fine();
    return 0;
}

#if defined(__linux__)
/* Whether Linux refused the removal of `name` from `path` only because the
 * object there can hold no `user.` attribute: Linux keeps `user.` names on
 * regular files and folders alone, and answers a write or a removal of one on
 * anything else with `EPERM` where a reading of the same name answers
 * `ENODATA` (measured in the Linux arm64 image, kernel 7.0.14, on overlayfs
 * and tmpfs, as root and as a user, 2026-11-27: `lremovexattr` and
 * `lsetxattr` of a link, `removexattr` of a pipe and of `/dev/null`), so such
 * an object never holds one. Asked of the object the call named, the link
 * itself where `follow` is 0; any other `EPERM` (another namespace, a sticky
 * folder of another user's, an immutable file) stays a refusal. */
static bool hero_xattr_none_kept(const char *path, const char *name, int64_t follow, int code) {
    struct stat seen;

    if (code != EPERM || strncmp(name, "user.", 5) != 0) {
        return false;
    }
    if ((follow != 0 ? stat(path, &seen) : lstat(path, &seen)) != 0) {
        return false;
    }
    return !S_ISREG(seen.st_mode) && !S_ISDIR(seen.st_mode);
}
#endif

int64_t hero_xattr_remove(const char *path, const char *name, int64_t follow) {
    int done;

    if (!hero_xattr_args(path, name, true, NULL, 0)) {
        return -1;
    }
#if defined(__APPLE__)
    done = removexattr(path, name, follow != 0 ? 0 : XATTR_NOFOLLOW);
#else
    done = follow != 0 ? removexattr(path, name) : lremovexattr(path, name);
#endif
    if (done != 0) {
#if defined(__linux__)
        int code = errno;

        if (hero_xattr_none_kept(path, name, follow, code)) {
            return hero_xattr_failed_why(HERO_XATTR_WHY_NONE_KEPT, (int64_t)code);
        }
        errno = code;
#endif
        return hero_xattr_failed(HERO_XATTR_CALL_REMOVE);
    }
    hero_xattr_fine();
    return 0;
}

#elif defined(_WIN32)

/* Every share but deletion: the file a stream belongs to cannot be removed
 * or renamed away while the call holds it. */
#define HERO_XATTR_HOLD (FILE_SHARE_READ | FILE_SHARE_WRITE)
#define HERO_XATTR_SHARE (FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE)

/* The largest listing of streams read, past which the call fails `LIMIT`. */
#define HERO_XATTR_LISTING_MOST (64u * 1024u * 1024u)
_Static_assert(HERO_XATTR_LISTING_MOST == 67108864u, "the row of a listing too long names 67,108,864 bytes");

/* The failure a Windows code is at the call `call`: the row of its number
 * there. */
static int64_t hero_xattr_failed_with(int64_t call, DWORD code) {
    return hero_xattr_failed_why(hero_reason_table_of(&hero_xattr_table, call, (int64_t)code), (int64_t)code);
}

/* The failure the last system call reported, `h` closed after the number is
 * read. */
static int64_t hero_xattr_failed_closing(int64_t call, HANDLE h) {
    DWORD code = GetLastError();

    (void)CloseHandle(h);
    return hero_xattr_failed_with(call, code);
}

/* `text`, UTF-8, appended to `out` from `*put` as UTF-16; false where it is
 * not text. A surrogate standing alone may be spelled as the three bytes its
 * value would take, as a name the system lists comes out of
 * `hero_xattr_names`; a pair spelled so is refused. Every byte is at most
 * one unit, so `out` holds a text of n bytes in n units. */
static bool hero_xattr_widen(const char *text, wchar_t *out, size_t *put) {
    const unsigned char *s = (const unsigned char *)text;
    size_t at = 0;
    bool after_high = false;

    while (s[at] != 0) {
        uint32_t c = s[at];
        uint32_t least = 0;
        int length = 0;
        int k;

        if (c >= 0x80u) {
            if ((c & 0xE0u) == 0xC0u) {
                c &= 0x1Fu;
                length = 1;
                least = 0x80u;
            } else if ((c & 0xF0u) == 0xE0u) {
                c &= 0x0Fu;
                length = 2;
                least = 0x800u;
            } else if ((c & 0xF8u) == 0xF0u) {
                c &= 0x07u;
                length = 3;
                least = 0x10000u;
            } else {
                return false;
            }
        }
        for (k = 1; k <= length; k += 1) {
            unsigned char next = s[at + (size_t)k];

            if ((next & 0xC0u) != 0x80u) {
                return false;
            }
            c = (c << 6) | (next & 0x3Fu);
        }
        if (c < least || c > 0x10FFFFu || (after_high && c >= 0xDC00u && c <= 0xDFFFu)) {
            return false;
        }
        at += 1 + (size_t)length;
        after_high = c >= 0xD800u && c <= 0xDBFFu;
        if (c >= 0x10000u) {
            out[(*put)++] = (wchar_t)(0xD800u + ((c - 0x10000u) >> 10));
            out[(*put)++] = (wchar_t)(0xDC00u + ((c - 0x10000u) & 0x3FFu));
        } else {
            out[(*put)++] = (wchar_t)c;
        }
    }
    return true;
}

/* `written`, a path, and `*stream` where it is not NULL, a path and its
 * stream's name, each as Windows opens it at any depth (`hero_layer_path.h`;
 * defect 3518) in one block, `*stream` moved into it. `written` is given back
 * whatever is answered; NULL with the failure set. */
static wchar_t *hero_xattr_reached(wchar_t *written, wchar_t **stream) {
    size_t first = hero_path_reach_units(written);
    size_t second = *stream == NULL ? 0 : hero_path_reach_units(*stream);
    wchar_t *out = (wchar_t *)hero_layer_alloc_zero(first + second, sizeof(wchar_t));

    if (out == NULL) {
        hero_layer_free(written);
        (void)hero_xattr_refused(HERO_XATTR_WHY_LAYER_MEMORY);
        return NULL;
    }
    if (!hero_path_reach(written, out, first) || (second > 0 && !hero_path_reach(*stream, out + first, second))) {
        DWORD code = GetLastError();

        hero_layer_free(written);
        hero_layer_free(out);
        (void)hero_xattr_failed_with(HERO_XATTR_CALL_OPEN, code);
        return NULL;
    }
    hero_layer_free(written);
    if (second > 0) {
        *stream = out + first;
    }
    return out;
}

/* `path` as the wide API takes it, and `path:name` where `name` is given, in
 * one block the caller frees; NULL with the failure set. A name holding `:`,
 * `\` or `/` names no stream, so it is refused before the system reads it as
 * a stream's type or a path. */
static wchar_t *hero_xattr_wide(const char *path, const char *name, wchar_t **stream) {
    /* The path and its zero, then the path again, `:`, the name and its
     * zero: a byte is at most one unit. */
    size_t length = strlen(path) + 1 + (name == NULL ? 0 : strlen(path) + 1 + strlen(name) + 1);
    wchar_t *out;
    size_t put = 0;

    if (name != NULL && (strpbrk)(name, ":\\/") != NULL) {
        (void)hero_xattr_refused(HERO_XATTR_WHY_BAD_STREAM_NAME);
        return NULL;
    }
    out = (wchar_t *)hero_layer_alloc_zero(length + 1, sizeof(wchar_t));
    if (out == NULL) {
        (void)hero_xattr_refused(HERO_XATTR_WHY_LAYER_MEMORY);
        return NULL;
    }
    if (!hero_xattr_widen(path, out, &put)) {
        hero_layer_free(out);
        (void)hero_xattr_refused(HERO_XATTR_WHY_NOT_TEXT);
        return NULL;
    }
    out[put++] = 0;
    *stream = NULL;
    if (name != NULL) {
        size_t from = put;

        (void)wmemcpy(out + put, out, from - 1);
        put += from - 1;
        out[put++] = L':';
        if (!hero_xattr_widen(name, out, &put)) {
            hero_layer_free(out);
            (void)hero_xattr_refused(HERO_XATTR_WHY_NOT_TEXT);
            return NULL;
        }
        out[put] = 0;
        *stream = out + from;
    }
    return hero_xattr_reached(out, stream);
}

static DWORD hero_xattr_flags(bool follow) {
    return FILE_FLAG_BACKUP_SEMANTICS | (follow ? 0 : FILE_FLAG_OPEN_REPARSE_POINT);
}

/* The file `wide` names, held so it cannot be removed while the call works
 * on its streams, after its volume is asked whether it keeps named streams.
 * `INVALID_HANDLE_VALUE` with the failure set. */
static HANDLE hero_xattr_hold(const wchar_t *wide, bool follow) {
    HANDLE h = CreateFileW(wide, FILE_READ_ATTRIBUTES, HERO_XATTR_HOLD, NULL, OPEN_EXISTING, hero_xattr_flags(follow),
                           NULL);
    DWORD flags = 0;

    if (h == INVALID_HANDLE_VALUE) {
        hero_xattr_failed_with(HERO_XATTR_CALL_OPEN, GetLastError());
        return INVALID_HANDLE_VALUE;
    }
    if (!GetVolumeInformationByHandleW(h, NULL, 0, NULL, NULL, &flags, NULL, 0)) {
        hero_xattr_failed_closing(HERO_XATTR_CALL_VOLUME, h);
        return INVALID_HANDLE_VALUE;
    }
    if ((flags & FILE_NAMED_STREAMS) == 0) {
        (void)CloseHandle(h);
        (void)hero_xattr_refused(HERO_XATTR_WHY_NO_STREAMS);
        return INVALID_HANDLE_VALUE;
    }
    return h;
}

/* The stream `stream` of a file held, opened for `access` as `disposition`
 * says; a stream that is not there is `HERO_XATTR_ABSENT`, the file being. */
static HANDLE hero_xattr_stream(const wchar_t *stream, DWORD access, DWORD disposition, bool follow) {
    HANDLE h = CreateFileW(stream, access, HERO_XATTR_SHARE, NULL, disposition, hero_xattr_flags(follow), NULL);

    if (h == INVALID_HANDLE_VALUE) {
        DWORD code = GetLastError();

        /* `ERROR_FILE_NOT_FOUND` of the stream is the attribute absent, the
         * file being held: the table's `ABSENT`. */
        hero_xattr_failed_with(HERO_XATTR_CALL_STREAM, code);
    }
    return h;
}

/* An answer on its way into the caller's room, counted whole. */
typedef struct {
    unsigned char *room;
    uint64_t count;
    uint64_t used;
} hero_xattr_answer;

static void hero_xattr_put(hero_xattr_answer *a, const unsigned char *bytes, size_t n) {
    if (a->used <= a->count && (uint64_t)n <= a->count - a->used) {
        memcpy(a->room + a->used, bytes, n);
    }
    a->used += (uint64_t)n;
}

/* `units` of a stream's name, UTF-8 and a lone surrogate as the three bytes
 * its value would take, then a zero byte. */
static void hero_xattr_narrow(hero_xattr_answer *a, const wchar_t *wide, size_t units) {
    size_t i;

    for (i = 0; i < units; i += 1) {
        uint32_t c = (uint32_t)wide[i];
        unsigned char bytes[4];
        size_t n;

        if (c >= 0xD800u && c <= 0xDBFFu && i + 1 < units && (uint32_t)wide[i + 1] >= 0xDC00u &&
            (uint32_t)wide[i + 1] <= 0xDFFFu) {
            c = 0x10000u + ((c - 0xD800u) << 10) + ((uint32_t)wide[i + 1] - 0xDC00u);
            i += 1;
        }
        if (c < 0x80u) {
            bytes[0] = (unsigned char)c;
            n = 1;
        } else if (c < 0x800u) {
            bytes[0] = (unsigned char)(0xC0u | (c >> 6));
            bytes[1] = (unsigned char)(0x80u | (c & 0x3Fu));
            n = 2;
        } else if (c < 0x10000u) {
            bytes[0] = (unsigned char)(0xE0u | (c >> 12));
            bytes[1] = (unsigned char)(0x80u | ((c >> 6) & 0x3Fu));
            bytes[2] = (unsigned char)(0x80u | (c & 0x3Fu));
            n = 3;
        } else {
            bytes[0] = (unsigned char)(0xF0u | (c >> 18));
            bytes[1] = (unsigned char)(0x80u | ((c >> 12) & 0x3Fu));
            bytes[2] = (unsigned char)(0x80u | ((c >> 6) & 0x3Fu));
            bytes[3] = (unsigned char)(0x80u | (c & 0x3Fu));
            n = 4;
        }
        hero_xattr_put(a, bytes, n);
    }
    hero_xattr_put(a, (const unsigned char *)"", 1);
}

/* Each named data stream of one entry of the listing, `:name:$DATA`, its
 * name written; the unnamed one, `::$DATA`, and a stream of another type are
 * not attributes. */
static void hero_xattr_entry(hero_xattr_answer *a, const wchar_t *name, size_t units) {
    static const wchar_t type[] = L":$DATA";
    size_t type_units = (sizeof type / sizeof type[0]) - 1;

    if (units <= 1 + type_units || name[0] != L':' ||
        wmemcmp(name + units - type_units, type, type_units) != 0) {
        return;
    }
    hero_xattr_narrow(a, name + 1, units - 1 - type_units);
}

int64_t hero_xattr_names(const char *path, int64_t follow, void *buffer, uint64_t count) {
    wchar_t *stream = NULL;
    wchar_t *wide;
    HANDLE h;
    DWORD size = 4096;
    unsigned char *listing = NULL;
    hero_xattr_answer a = {(unsigned char *)buffer, count, 0};
    size_t at = 0;

    if (!hero_xattr_args(path, NULL, false, buffer, count)) {
        return -1;
    }
    wide = hero_xattr_wide(path, NULL, &stream);
    if (wide == NULL) {
        return -1;
    }
    h = hero_xattr_hold(wide, follow != 0);
    hero_layer_free(wide);
    if (h == INVALID_HANDLE_VALUE) {
        return -1;
    }
    for (;;) {
        listing = (unsigned char *)hero_layer_alloc(size);
        if (listing == NULL) {
            (void)CloseHandle(h);
            return hero_xattr_refused(HERO_XATTR_WHY_LAYER_MEMORY);
        }
        if (GetFileInformationByHandleEx(h, FileStreamInfo, listing, size)) {
            break;
        }
        {
            DWORD code = GetLastError();

            hero_layer_free(listing);
            listing = NULL;
            if (code == ERROR_HANDLE_EOF) {
                /* No stream at all: a folder with no named stream. */
                (void)CloseHandle(h);
                hero_xattr_fine();
                return 0;
            }
            if (code != ERROR_MORE_DATA || size >= HERO_XATTR_LISTING_MOST) {
                (void)CloseHandle(h);
                return code == ERROR_MORE_DATA ? hero_xattr_failed_why(HERO_XATTR_WHY_LISTING_ROOM, (int64_t)code)
                                               : hero_xattr_failed_with(HERO_XATTR_CALL_NAMES, code);
            }
            size *= 2;
        }
    }
    (void)CloseHandle(h);
    for (;;) {
        const FILE_STREAM_INFO *info = (const FILE_STREAM_INFO *)(const void *)(listing + at);
        size_t fixed = offsetof(FILE_STREAM_INFO, StreamName);

        /* The system's own listing, its lengths checked against the block
         * all the same: an entry past it ends the reading. */
        if (size - at < fixed || info->StreamNameLength > size - at - fixed) {
            break;
        }
        hero_xattr_entry(&a, info->StreamName, info->StreamNameLength / sizeof(wchar_t));
        if (info->NextEntryOffset == 0 || info->NextEntryOffset > size - at) {
            break;
        }
        at += info->NextEntryOffset;
    }
    hero_layer_free(listing);
    hero_xattr_fine();
    return (int64_t)a.used;
}

int64_t hero_xattr_read(const char *path, const char *name, int64_t follow, void *buffer, uint64_t count) {
    wchar_t *stream = NULL;
    wchar_t *wide;
    HANDLE file;
    HANDLE h;
    LARGE_INTEGER length;
    uint64_t got = 0;
    unsigned char more;
    DWORD one = 0;

    if (!hero_xattr_args(path, name, true, buffer, count)) {
        return -1;
    }
    wide = hero_xattr_wide(path, name, &stream);
    if (wide == NULL) {
        return -1;
    }
    file = hero_xattr_hold(wide, follow != 0);
    if (file == INVALID_HANDLE_VALUE) {
        hero_layer_free(wide);
        return -1;
    }
    h = hero_xattr_stream(stream, GENERIC_READ, OPEN_EXISTING, follow != 0);
    hero_layer_free(wide);
    (void)CloseHandle(file);
    if (h == INVALID_HANDLE_VALUE) {
        return -1;
    }
    if (!GetFileSizeEx(h, &length)) {
        return hero_xattr_failed_closing(HERO_XATTR_CALL_READ, h);
    }
    if ((uint64_t)length.QuadPart > count) {
        (void)CloseHandle(h);
        hero_xattr_fine();
        return (int64_t)length.QuadPart;
    }
    while (got < count) {
        uint64_t left = count - got;
        DWORD ask = left > (uint64_t)(1u << 30) ? (DWORD)(1u << 30) : (DWORD)left;
        DWORD read = 0;

        if (!ReadFile(h, (unsigned char *)buffer + got, ask, &read, NULL)) {
            return hero_xattr_failed_closing(HERO_XATTR_CALL_READ, h);
        }
        if (read == 0) {
            break;
        }
        got += read;
    }
    /* A stream that grew past the room since its length was read: the
     * caller asks again with more. */
    if (got == count && ReadFile(h, &more, 1, &one, NULL) && one == 1) {
        (void)CloseHandle(h);
        hero_xattr_fine();
        return (int64_t)count + 1;
    }
    (void)CloseHandle(h);
    hero_xattr_fine();
    return (int64_t)got;
}

int64_t hero_xattr_write(const char *path, const char *name, const void *value, uint64_t size, int64_t follow,
                         int64_t mode) {
    wchar_t *stream = NULL;
    wchar_t *wide;
    HANDLE file;
    HANDLE h;
    DWORD disposition;
    FILETIME kept = {0xFFFFFFFFu, 0xFFFFFFFFu};
    uint64_t put = 0;

    if (!hero_xattr_args(path, name, true, value, size)) {
        return -1;
    }
    if (mode == HERO_XATTR_EITHER) {
        disposition = OPEN_ALWAYS;
    } else if (mode == HERO_XATTR_ONLY_NEW) {
        disposition = CREATE_NEW;
    } else if (mode == HERO_XATTR_ONLY_EXISTING) {
        disposition = OPEN_EXISTING;
    } else {
        return hero_xattr_refused(HERO_XATTR_WHY_ARGUMENT);
    }
    if (size > (uint64_t)INT64_MAX) {
        return hero_xattr_refused(HERO_XATTR_WHY_VALUE_ROOM);
    }
    wide = hero_xattr_wide(path, name, &stream);
    if (wide == NULL) {
        return -1;
    }
    file = hero_xattr_hold(wide, follow != 0);
    if (file == INVALID_HANDLE_VALUE) {
        hero_layer_free(wide);
        return -1;
    }
    h = hero_xattr_stream(stream, GENERIC_WRITE, disposition, follow != 0);
    hero_layer_free(wide);
    if (h == INVALID_HANDLE_VALUE) {
        (void)CloseHandle(file);
        return -1;
    }
    /* THE FILE'S WRITE TIME STAYS AS IT WAS, as on Darwin and Linux, where an
     * attribute written moves the change time alone (defect 3304): NTFS
     * moves the time a file was written at when any stream of it is, so a
     * backup read the file as changed, and a restore that put back the time
     * and then the attribute read another time. `SetFileTime` with
     * 0xFFFFFFFF on the stream's handle holds it for what that handle does.
     * Measured on the box, Windows 10.0.26100, 2026-12-14: a stream written
     * plainly moved it by the second slept before it, one written after
     * this call moved it by 0, and so did a stream removed by its
     * disposition and a DACL set, so `hero_xattr_remove` and `hero_acl.c`
     * hold nothing. Refused, the write is refused before a byte. */
    if (!SetFileTime(h, NULL, NULL, &kept)) {
        DWORD code = GetLastError();

        (void)CloseHandle(h);
        (void)CloseHandle(file);
        return hero_xattr_failed_with(HERO_XATTR_CALL_WRITE, code);
    }
    while (put < size) {
        uint64_t left = size - put;
        DWORD ask = left > (uint64_t)(1u << 30) ? (DWORD)(1u << 30) : (DWORD)left;
        DWORD wrote = 0;

        if (!WriteFile(h, (const unsigned char *)value + put, ask, &wrote, NULL) || wrote == 0) {
            DWORD code = GetLastError();

            (void)CloseHandle(h);
            (void)CloseHandle(file);
            return hero_xattr_failed_with(HERO_XATTR_CALL_WRITE, code);
        }
        put += wrote;
    }
    if (!SetEndOfFile(h)) {
        DWORD code = GetLastError();

        (void)CloseHandle(h);
        (void)CloseHandle(file);
        return hero_xattr_failed_with(HERO_XATTR_CALL_WRITE, code);
    }
    (void)CloseHandle(h);
    (void)CloseHandle(file);
    hero_xattr_fine();
    return 0;
}

int64_t hero_xattr_remove(const char *path, const char *name, int64_t follow) {
    wchar_t *stream = NULL;
    wchar_t *wide;
    HANDLE file;
    HANDLE h;
    FILE_DISPOSITION_INFO gone;

    if (!hero_xattr_args(path, name, true, NULL, 0)) {
        return -1;
    }
    wide = hero_xattr_wide(path, name, &stream);
    if (wide == NULL) {
        return -1;
    }
    file = hero_xattr_hold(wide, follow != 0);
    if (file == INVALID_HANDLE_VALUE) {
        hero_layer_free(wide);
        return -1;
    }
    h = hero_xattr_stream(stream, DELETE, OPEN_EXISTING, follow != 0);
    hero_layer_free(wide);
    (void)CloseHandle(file);
    if (h == INVALID_HANDLE_VALUE) {
        return -1;
    }
    gone.DeleteFile = TRUE;
    if (!SetFileInformationByHandle(h, FileDispositionInfo, &gone, sizeof gone)) {
        return hero_xattr_failed_closing(HERO_XATTR_CALL_REMOVE, h);
    }
    (void)CloseHandle(h);
    hero_xattr_fine();
    return 0;
}

#else

/* A POSIX system that is neither Darwin nor Linux: its attributes, where it
 * has them (the BSDs' `extattr_*`), are not read here. */

int64_t hero_xattr_names(const char *path, int64_t follow, void *buffer, uint64_t count) {
    (void)follow;
    if (!hero_xattr_args(path, NULL, false, buffer, count)) {
        return -1;
    }
    return hero_xattr_refused(HERO_XATTR_WHY_NO_SYSTEM);
}

int64_t hero_xattr_read(const char *path, const char *name, int64_t follow, void *buffer, uint64_t count) {
    (void)follow;
    if (!hero_xattr_args(path, name, true, buffer, count)) {
        return -1;
    }
    return hero_xattr_refused(HERO_XATTR_WHY_NO_SYSTEM);
}

int64_t hero_xattr_write(const char *path, const char *name, const void *value, uint64_t size, int64_t follow,
                         int64_t mode) {
    (void)follow;
    (void)mode;
    if (!hero_xattr_args(path, name, true, value, size)) {
        return -1;
    }
    return hero_xattr_refused(HERO_XATTR_WHY_NO_SYSTEM);
}

int64_t hero_xattr_remove(const char *path, const char *name, int64_t follow) {
    (void)follow;
    if (!hero_xattr_args(path, name, true, NULL, 0)) {
        return -1;
    }
    return hero_xattr_refused(HERO_XATTR_WHY_NO_SYSTEM);
}

#endif
