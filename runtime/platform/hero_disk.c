/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_disk.c — the platform layer's doors on the file system that
 * are reached by path, one member of the archive the compiler puts on every
 * program's link line (M-rebel-library; `compiler/cli/layer.hero` builds,
 * keys and links it). Its header, `hero_disk.h`, says what each function
 * answers; this file says how each platform gets there.
 *
 * ITS OWN HEADER FIRST (held by the net's `runtime` suite), so an arm that
 * defines another signature than the header's is `conflicting types` where
 * it is compiled.
 *
 * NOTHING IS KEPT BETWEEN CALLS BUT THE LAST FAILURE, WHICH IS EACH
 * THREAD'S OWN. There is no handle here, so no table and no lock: a scan
 * opens its directory, fills the caller's buffer and closes it before it
 * answers, and a link's target is read into the caller's buffer. What the
 * process shares is the system's, and said where it is met: the working
 * folder `hero_disk_enter` changes, and the environment `TMPDIR` is read
 * from, which C lets no thread read while another writes it.
 *
 * NO ALLOCATION (the runtime allocates in `parts/alloc.c` alone, the same
 * suite's rule 1): every buffer is on the caller's stack and of a fixed
 * size, which is why a path has a longest length, `HERO_DISK_PATH_MOST`,
 * the same on every platform, refused before any system call. The most a
 * door holds is two paths as Windows takes them, the two a link's target is
 * looked for through and one it is widened in, under 60 KB.
 *
 * WHAT A FAILURE IS: the system's number, read at once after the call that
 * failed, and the reason it is at the call that met it, a row of one table
 * with an arm per platform (`hero_disk_reasons`, lane b41-errno-files), its
 * kind and its words beside it. Where two platforms' numbers would name one event two
 * ways, the door looks instead of trusting the number, as `hero_os.h`'s
 * comment says of `mkdir`: `hero_disk_remove` asks what is there before it
 * chooses `unlink` or `rmdir`, since `unlink` on a directory is `EPERM` on
 * Darwin, `EISDIR` on Linux and, for the super-user on some systems, a
 * directory unlinked; `hero_disk_rename` asks what both names are, since
 * POSIX replaces an empty directory and Windows none; `hero_disk_scan` on
 * Windows asks whether the path is a directory where the search would not
 * start, since a file and a missing folder fail it alike.
 *
 * WINDOWS' PATHS ARE UTF-16, AND A NAME IS CARRIED BOTH WAYS WHOLE. In:
 * UTF-8 by this file's own reader, strict (no overlong form, nothing past
 * U+10FFFF), with one widening, the runtime's own carriage of a listing's
 * name (`parts/codepage.c`): a surrogate standing alone as the three bytes
 * its value would take, which is how such a name comes OUT of
 * `hero_disk_scan`, so a file the system can list is a file the layer can
 * be handed back; a pair spelled as two such halves is refused, being no
 * listing's. Anything else is `HERO_DISK_NOT_TEXT`. `MultiByteToWideChar`
 * is not asked: with its strict flag it refuses those three bytes, and
 * without it, it replaces what it cannot read. Every call is the wide one,
 * `...W`, handed the path in the form Windows opens at any depth
 * (`hero_layer_path.h`; defect 3518): until 2026-12-27 it was handed over as
 * written, and a file past 259 units was told *not found*. Two stand apart:
 * the folder `hero_disk_enter` moves to, which Windows holds to 258 in every
 * form, and the text of a link, which is the caller's.
 *
 * WHAT IS UNRUN: the `_WIN32` arm was compiled on no Windows machine by its
 * writer (2026-11-15); its calls are `CreateFileW`,
 * `GetFileInformationByHandle`, `GetFileInformationByHandleEx`,
 * `GetFileType`, `GetFileAttributesW`, `CreateDirectoryW`, `DeleteFileW`,
 * `RemoveDirectoryW`, `MoveFileExW`, `FindFirstFileW`, `FindNextFileW`,
 * `FindClose`, `DeviceIoControl` with `FSCTL_GET_REPARSE_POINT`,
 * `SetFileTime`, `SetFilePointerEx`, `SetEndOfFile`, `SetCurrentDirectoryW`,
 * `GetTempPathW`, `GetVolumePathNameW`, `GetDiskFreeSpaceExW`,
 * `CloseHandle` and `GetLastError`. (It ran on the box on 2026-11-15,
 * Windows 10.0.26100 and clang 23.1.1 for the MSVC target: it compiles under
 * `-std=c11 -Wall -Wextra -Wpedantic` with no warning, and
 * `reach_hero_disk`'s 14 tests passed plain, under `--sanitize` and at
 * `-O2`.)
 *
 * ROUND 3 (2026-11-16) adds, on Windows, `GetFileType` after
 * `SetLastError`, `GetFileInformationByHandle`'s creation time,
 * `CreateHardLinkW`, `CreateSymbolicLinkW`, `GetFileInformationByHandleEx`
 * and `SetFileInformationByHandle` with `FileBasicInfo`, `SetFileTime` on a
 * link opened itself, and `LockFileEx` and `UnlockFileEx` on a stream's
 * `HANDLE` held through `hero_stream_hold`; its arm ran on the box the same
 * day: it compiles under `-Wpedantic -Werror`, and `reach_hero_disk`'s 42
 * tests and `reach_fs`'s 748 passed, plain and under `--sanitize`, once
 * `fs`'s test of a link's size expected Windows' 0, which `hero_disk.h`
 * documents. No `_WIN32` arm of the round needed a repair.
 */

#include "hero_disk.h"

/* Round 4's maps are the one handle this member issues, and carry its tag. */
#include "hero_handle_tag.h"
#include "hero_layer_path.h"

/* The shape of the table of why a call failed, and its reading (lane
 * b41-errno-files). */
#include "hero_layer_reasons.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#if defined(_WIN32)
#include <windows.h>
#include <winioctl.h>
#include <wchar.h>
#else
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#if defined(__APPLE__)
/* Darwin's `statvfs` counts a volume's blocks in 32 bits; its `statfs`
 * counts them in 64. */
#include <sys/mount.h>
#include <sys/param.h>
#else
#include <sys/statvfs.h>
#endif
#if defined(__linux__)
/* `statx`, for the time a file was made (round 3): asked by its number, the
 * C library declaring its wrapper only under `_GNU_SOURCE`, which a member
 * cannot define above its own header; the record and its mask are the
 * kernel's own header's. */
#include <linux/stat.h>
#include <sys/syscall.h>
#endif
#endif

static _Thread_local int64_t hero_disk_kind;
static _Thread_local int64_t hero_disk_os;
/* The reason of the last failure, a row of `hero_disk_reasons` below, 0 for
 * none (lane b41-errno-files). */
static _Thread_local int64_t hero_disk_why;

static void hero_disk_fail(int64_t kind, int64_t os) {
    hero_disk_kind = kind;
    hero_disk_os = os;
    hero_disk_why = 0;
}

static void hero_disk_clear(void) {
    hero_disk_fail(HERO_DISK_OK, 0);
}

/* -- why a call failed: the one table -------------------------------------- */

/* **EVERY REASON A DOOR OF THIS MEMBER FAILS FOR, ITS KIND AND ITS WORDS, IN
 * ONE TABLE** (lane b41-errno-files, 2026-12-04). Until then a platform's
 * number found its kind in a `switch` and `fs` gave a kind one sentence, so
 * `stat` of a link whose target is gone read *nothing is there*, a sync of a
 * file and a scan of one *a part of the path is not a folder*, a loop *the
 * system refused it, its number 62*, `EFBIG` of a length past the largest
 * file *the system has no more of what it needs*, `EROFS` *the system
 * refuses it to this program*, Darwin's `mkdir("/")` a folder where the
 * header promised something there already, and every refusal of the layer's
 * own, a table of maps full or a link's target past 4,095 bytes, a sentence
 * of the system's. Here each row is one reason, the shape and its reading
 * `hero_layer_reasons.h`'s: the call it is met at, the system's number, its
 * kind, whether a door can meet it, and words true of every way the reason
 * arises there. A row the manual names and no door can meet is kept, said so
 * (`arises` false).
 *
 * THE SOURCES, READ 2026-12-04 (`logs/b41/errno-files/research-disk.md`,
 * each call's errors with the manual's words): on Darwin the macOS 27.2.1
 * SDK's pages of every call below; on Linux man-pages 6.9.1 of the image
 * `heroes-linux-gtk:arm64`; on Windows the codes the `_WIN32` arm classed
 * until then, the codes Microsoft's pages of its calls name, and mingw-w64's
 * `winerror.h` as zig 0.15.2 carries it, unrun. A call's errors that only
 * its `at` or descriptor twin meets (`unlinkat`, `fchown`) are not this
 * member's. */
#define HERO_DISK_ROW(why, call, number, kind, arises, words)                                                         \
    { HERO_DISK_WHY_##why, HERO_DISK_CALL_##call, HERO_DISK_##kind, arises, (int64_t)(number), HERO_REASON_NONE, words }
#define HERO_DISK_EVERY(why, number, kind, arises, words)                                                             \
    { HERO_DISK_WHY_##why, HERO_REASON_EVERY, HERO_DISK_##kind, arises, (int64_t)(number), HERO_REASON_NONE, words }
#define HERO_DISK_TOLD(why, kind, words)                                                                              \
    { HERO_DISK_WHY_##why, HERO_DISK_CALL_LAYER, HERO_DISK_##kind, true, HERO_REASON_NONE, HERO_REASON_NONE, words }
#define HERO_DISK_ALSO(call, number, why) { HERO_DISK_CALL_##call, (int64_t)(number), HERO_DISK_WHY_##why }
#define HERO_DISK_ALSO_EVERY(number, why) { HERO_REASON_EVERY, (int64_t)(number), HERO_DISK_WHY_##why }

/* The bounds the layer's own rows name in their words, each held there to
 * the constant the code reads: the longest path, `HERO_DISK_PATH_MOST`, here,
 * and the table of maps, `HERO_DISK_MAP_SLOTS`, where it is defined. */
_Static_assert(HERO_DISK_PATH_MOST == 4095, "the rows of a path and of a link too long name 4,095 bytes");

static const hero_reason hero_disk_reasons[] = {
    /* The layer's own refusals, before or without the system. */
    HERO_DISK_TOLD(ARGUMENT, INVALID, "the layer refuses the argument: a value outside what it takes"),
    HERO_DISK_TOLD(EMPTY_PATH, NOT_FOUND, "the path is empty, and names nothing"),
    HERO_DISK_TOLD(PATH_ROOM, INVALID, "the path is longer than the 4,095 bytes this layer takes"),
    HERO_DISK_TOLD(LOCK_CLOSED, NOT_OPEN, "the stream is closed"),
    HERO_DISK_TOLD(LOCK_NO_FILE, UNSUPPORTED, "the stream stands on no descriptor, which nothing locks"),
    HERO_DISK_TOLD(MAPS_FULL, LIMIT, "this layer holds 4,096 maps already, as many as it can"),
    HERO_DISK_TOLD(MAP_CLOSED, NOT_OPEN, "the map is closed"),
    HERO_DISK_TOLD(MAP_RANGE, INVALID, "the bytes asked lie outside the map"),
    HERO_DISK_TOLD(SHRUNK, SHRUNK, "another program cut the file shorter than its map"),
    HERO_DISK_TOLD(MAP_READ_ONLY, INVALID, "the map was opened to read, and not to write"),
    HERO_DISK_TOLD(MAP_NOT_FILE, INVALID, "the path names no file to map: a device, a pipe or a socket"),
    HERO_DISK_TOLD(LINK_ROOM, LIMIT, "the link's target is longer than the 4,095 bytes this layer answers"),
    HERO_DISK_TOLD(SPACE_COUNT, OTHER, "the volume counts more bytes than 64 bits hold"),
    HERO_DISK_TOLD(NO_BIRTH, UNSUPPORTED, "the volume, or this system, keeps no time the file was made"),
#if defined(_WIN32)
    HERO_DISK_TOLD(NOT_TEXT, NOT_TEXT, "the path's bytes are no UTF-8 text, nor a name this layer gave"),
    HERO_DISK_TOLD(NO_OWNERS, UNSUPPORTED, "this layer reads and sets no owner on Windows"),
    HERO_DISK_TOLD(NO_FOLDER_SYNC, UNSUPPORTED, "Windows puts no folder on the storage through this layer"),
    HERO_DISK_TOLD(REPARSE_MALFORMED, OTHER, "the link's data the system answered is cut short or malformed"),
    HERO_DISK_TOLD(TEMP_ROOM, LIMIT, "the temporary folder's path is longer than this layer holds"),
    HERO_DISK_TOLD(NAME_ROOM, LIMIT, "a name in the folder is longer than this layer holds"),
    HERO_DISK_TOLD(ENTER_ROOM, INVALID,
                   "the folder's whole path is longer than the 258 characters Windows takes of the folder a program "
                   "works in, though the folder is there"),
    /* Windows refuses a folder handed to a file's call as access denied,
     * or not at all where the call would replace it, so this arm asks the
     * path what it is and names the reason itself, with no number of the
     * system's (defect 3131: until then the arm named it and the table held
     * no row of it here, so the refusal read no row and was told `failed`,
     * eleven of Rebel's tests on the Windows box, 2026-12-05). */
    HERO_DISK_TOLD(IS_FOLDER, IS_A_DIRECTORY, "it is a folder"),

    /* What Windows answers, unrun. */
    HERO_DISK_EVERY(NOTHING, ERROR_FILE_NOT_FOUND, NOT_FOUND, true, "nothing is there, or a link on the path names nothing"),
    HERO_DISK_ROW(NO_PARENT, MAKE_FOLDER, ERROR_PATH_NOT_FOUND, NOT_FOUND, true,
                  "the folder the new path would stand in is not there (system error {number})"),
    HERO_DISK_EVERY(NETWORK_PATH, ERROR_BAD_NETPATH, NOT_FOUND, true,
                    "the network path names no share this machine reaches, or a share's root, which Windows does not "
                    "answer for (system error {number})"),
    HERO_DISK_EVERY(NOT_A_FOLDER, ERROR_DIRECTORY, NOT_A_DIRECTORY, true,
                    "the path, or a part of it, is no folder Windows takes as one (system error {number})"),
    HERO_DISK_EVERY(PATH_LONG, ERROR_FILENAME_EXCED_RANGE, INVALID, true,
                    "the path, or a name in it, is longer than Windows takes (system error {number})"),
    HERO_DISK_EVERY(BAD_NAME, ERROR_INVALID_NAME, INVALID, true,
                    "the path holds a name, or a character, Windows does not take (system error {number})"),
    HERO_DISK_EVERY(DENIED, ERROR_ACCESS_DENIED, DENIED, true,
                    "this user may not do it, the file is marked read-only, or it is being removed (system error "
                    "{number})"),
    HERO_DISK_EVERY(READ_ONLY, ERROR_WRITE_PROTECT, DENIED, true,
                    "the volume the path stands on is protected from writing (system error {number})"),
    HERO_DISK_EVERY(PRIVILEGE, ERROR_PRIVILEGE_NOT_HELD, DENIED, true,
                    "this user holds no right to do it, as a symbolic link needs without Developer Mode (system error "
                    "{number})"),
    HERO_DISK_EVERY(EXISTS, ERROR_FILE_EXISTS, EXISTS, true, "something is there already"),
    HERO_DISK_EVERY(NOT_EMPTY, ERROR_DIR_NOT_EMPTY, NOT_EMPTY, true, "the folder holds something"),
    HERO_DISK_EVERY(NO_SPACE, ERROR_DISK_FULL, LIMIT, true, "the volume the path stands on has no room left for it (system error {number})"),
    HERO_DISK_EVERY(QUOTA, ERROR_DISK_QUOTA_EXCEEDED, LIMIT, true,
                    "this user's quota of room or of files on the volume the path stands on is spent (system error "
                    "{number})"),
    HERO_DISK_EVERY(NO_MEMORY, ERROR_NOT_ENOUGH_MEMORY, LIMIT, true, "the system had no memory left for it (system error {number})"),
    HERO_DISK_EVERY(NO_DESCRIPTOR, ERROR_TOO_MANY_OPEN_FILES, LIMIT, true,
                    "this program holds as many handles as it may open, and the call needed one more (system error "
                    "{number})"),
    HERO_DISK_EVERY(LINKS_FULL, ERROR_TOO_MANY_LINKS, LIMIT, true,
                    "the file holds as many links as its volume allows (system error {number})"),
    HERO_DISK_ROW(LENGTH_PAST, LENGTH, ERROR_FILE_TOO_LARGE, INVALID, true,
                  "the length asked is past the largest file the volume takes (system error {number})"),
    HERO_DISK_EVERY(CROSS_DEVICE, ERROR_NOT_SAME_DEVICE, CROSS_DEVICE, true,
                    "the two paths stand on different volumes, or on two mounts of one"),
    HERO_DISK_EVERY(SHARED, ERROR_SHARING_VIOLATION, BUSY, true,
                    "another program holds it open in a way that keeps this out (system error {number})"),
    HERO_DISK_EVERY(HELD, ERROR_LOCK_VIOLATION, BUSY, true,
                    "another program holds a lock on the file that keeps this one out (system error {number})"),
    HERO_DISK_EVERY(BUSY, ERROR_BUSY, BUSY, true, "the system or another program is using it (system error {number})"),
    HERO_DISK_EVERY(MAPPED, ERROR_USER_MAPPED_FILE, BUSY, true,
                    "the file is mapped into memory by a program, and its length does not change meanwhile (system "
                    "error {number})"),
    HERO_DISK_EVERY(NOT_A_LINK, ERROR_NOT_A_REPARSE_POINT, INVALID, true, "it is no link (system error {number})"),
    HERO_DISK_EVERY(REFUSED_VALUE, ERROR_INVALID_PARAMETER, INVALID, true,
                    "the system refused a value handed to it (system error {number})"),
    HERO_DISK_EVERY(UNSUPPORTED, ERROR_NOT_SUPPORTED, UNSUPPORTED, true,
                    "the volume has no such operation (system error {number})"),
    HERO_DISK_EVERY(REFUSED, HERO_REASON_ANY, OTHER, true, HERO_REASON_WORDS_REFUSED),
#else
    /* A path, whichever door is handed it. */
    HERO_DISK_EVERY(NOTHING, ENOENT, NOT_FOUND, true, "nothing is there, or a link on the path names nothing"),
    /* Where the new path's folder is asked (`from`, `existing` looked at
     * before the call). */
    HERO_DISK_ROW(NO_PARENT, MAKE_FOLDER, ENOENT, NOT_FOUND, true,
                  "the folder the new path would stand in is not there (system error {number})"),
    HERO_DISK_EVERY(THROUGH_FILE, ENOTDIR, NOT_A_DIRECTORY, true, "a part of the path is not a folder"),
    /* Where the path itself must be a folder. */
    HERO_DISK_ROW(NOT_A_FOLDER, SCAN, ENOTDIR, NOT_A_DIRECTORY, true,
                  "the path, or a part of it, is not a folder (system error {number})"),
    HERO_DISK_EVERY(PATH_LONG, ENAMETOOLONG, INVALID, true, HERO_REASON_WORDS_PATH_LONG),
    /* Linux's symlink(2): *target or linkpath was too long*. */
    HERO_DISK_ROW(TARGET_LONG, SYMLINK, ENAMETOOLONG, INVALID, true,
                  "the path, or the target the link would hold, is longer than this system takes, or holds a name "
                  "longer (system error {number})"),
    HERO_DISK_EVERY(PATH_LOOPS, ELOOP, INVALID, true, HERO_REASON_WORDS_PATH_LOOPS),
    HERO_DISK_EVERY(DENIED, EACCES, DENIED, true,
                    "the permissions of the file, or of a folder on its way or holding it, refuse this to this user "
                    "(system error {number})"),
    /* Darwin's rename(2) adds a folder whose contents are open. */
    HERO_DISK_ROW(RENAME_DENIED, RENAME, EACCES, DENIED, true,
                  "the permissions of a file or a folder on either path's way refuse this to this user, or the folder "
                  "moved holds files open, which its volume does not move (system error {number})"),
    HERO_DISK_EVERY(READ_ONLY, EROFS, DENIED, true,
                    "the path stands on a volume mounted read-only, and this asks to change it (system error {number})"),
    HERO_DISK_EVERY(REFUSED_HERE, EPERM, DENIED, true,
                    "the system refuses it to this program: it is not this user's to change, the folder holding it "
                    "keeps others' entries from this user, it is marked immutable or append-only or is sealed, or its "
                    "volume does not do this (system error {number})"),

    /* What the system, the volume or the process has no more of. */
    HERO_DISK_EVERY(NO_MEMORY, ENOMEM, LIMIT, true,
                    "the system had no memory left for it, in all or for this user (system error {number})"),
    HERO_DISK_EVERY(NO_DESCRIPTOR, EMFILE, LIMIT, true, HERO_REASON_WORDS_NO_DESCRIPTOR),
    HERO_DISK_EVERY(NO_OPEN_FILE, ENFILE, LIMIT, true, HERO_REASON_WORDS_NO_OPEN_FILE),
    HERO_DISK_EVERY(NO_SPACE, ENOSPC, LIMIT, true,
                    "the volume the path stands on has no room left for it (system error {number})"),
    HERO_DISK_EVERY(QUOTA, EDQUOT, LIMIT, true,
                    "this user's quota of room or of files on the volume the path stands on is spent (system error "
                    "{number})"),
    HERO_DISK_EVERY(LINKS_FULL, EMLINK, LIMIT, true,
                    "the file, or the folder it would stand in, holds as many links as its volume allows (system "
                    "error {number})"),
    /* truncate(2): the length past the largest file; Linux also says it
     * `EINVAL`, the negative length refused before. */
    HERO_DISK_ROW(LENGTH_PAST, LENGTH, EFBIG, INVALID, true,
                  "the length asked is past the largest file the volume, or this process's own limit, takes (system "
                  "error {number})"),

    /* What is there, or is not, where the door asks. */
    HERO_DISK_EVERY(EXISTS, EEXIST, EXISTS, true, "something is there already"),
#if defined(__APPLE__)
    /* Darwin's mkdir(2): *the named file is the root directory*; measured on
     * this Mac the same day, `mkdir("/")` answered `EEXIST` instead. */
    HERO_DISK_ROW(ROOT, MAKE_FOLDER, EISDIR, EXISTS, true,
                  "the path is the root folder, which is there already (system error {number})"),
#endif
    HERO_DISK_EVERY(IS_FOLDER, EISDIR, IS_A_DIRECTORY, true, "it is a folder"),
#if defined(__linux__)
    /* Linux's rmdir(2): *pathname has .. as its final component*. */
    HERO_DISK_EVERY(NOT_EMPTY, ENOTEMPTY, NOT_EMPTY, true, "the folder holds something, or the path ends with `..`"),
#else
    HERO_DISK_EVERY(NOT_EMPTY, ENOTEMPTY, NOT_EMPTY, true, "the folder holds something"),
#endif
    HERO_DISK_EVERY(CROSS_DEVICE, EXDEV, CROSS_DEVICE, true,
                    "the two paths stand on different volumes, or on two mounts of one"),
    HERO_DISK_EVERY(BUSY, EBUSY, BUSY, true,
                    "the path is a mount point, or the system or another program is using it (system error {number})"),
    HERO_DISK_EVERY(RUNNING, ETXTBSY, BUSY, true,
                    "the file is a program running now, or one the system itself is using, which nobody may change "
                    "meanwhile (system error {number})"),
    HERO_DISK_ROW(HELD, LOCK, EWOULDBLOCK, BUSY, true,
                  "another program holds a lock on the file that keeps this one out (system error {number})"),
#if defined(__linux__)
    HERO_DISK_ROW(NO_LOCKS, LOCK, ENOLCK, LIMIT, true, "the system has no room left for another lock (system error {number})"),
#endif

    /* What a call's own number means there. */
#if defined(__linux__)
    /* mkdir(2) and open(2): *the final component is invalid*, a character
     * the volume does not store. */
    HERO_DISK_ROW(BAD_NAME, MAKE_FOLDER, EINVAL, INVALID, true,
                  "the path holds a name its volume does not store, a character that volume refuses (system error "
                  "{number})"),
    HERO_DISK_ROW(BAD_TIME, CHANGE, EINVAL, INVALID, true,
                  "the system refused a time asked, one this volume does not keep (system error {number})"),
    HERO_DISK_ROW(NO_LINK_MODE, CHANGE, EOPNOTSUPP, UNSUPPORTED, true,
                  "this system sets no permission on a link itself (system error {number})"),
    HERO_DISK_ROW(LEASED, MAP_OPEN, EWOULDBLOCK, BUSY, true,
                  "another program holds a lease on the file, and the system does not wait for it (system error "
                  "{number})"),
    HERO_DISK_ROW(MAP_LOCKED, MAP_VIEW, EAGAIN, OTHER, true,
                  "the file is locked, or this process has locked as much memory as it may (system error {number})"),
    HERO_DISK_ROW(MAP_DEVICE, MAP_OPEN, ENXIO, INVALID, true,
                  "the path names a device that is not there, or a socket, which is no file to map (system error "
                  "{number})"),
#else
    HERO_DISK_ROW(MAP_DEVICE, MAP_OPEN, ENXIO, INVALID, true,
                  "the path names a device that is not there, which is no file to map (system error {number})"),
    HERO_DISK_ROW(MAP_SOCKET, MAP_OPEN, EOPNOTSUPP, INVALID, true,
                  "the path names a socket, which is no file to map (system error {number})"),
    HERO_DISK_ROW(MAP_TERMINAL, MAP_OPEN, EAGAIN, INVALID, true,
                  "the path names the far side of a terminal, which is no file to map (system error {number})"),
    HERO_DISK_ROW(MAP_OUTSIDE, MAP_VIEW, ENXIO, OTHER, true,
                  "the file's bytes lie outside what the system maps of it (system error {number})"),
    /* Darwin's linkat(2): *flag was not set to AT_SYMLINK_FOLLOW (some file
     * systems only)*, and *the underlying file system does not support this
     * call*. */
    HERO_DISK_ROW(NO_HARD_LINKS, LINK, ENOTSUP, UNSUPPORTED, true,
                  "this volume makes no link to a file by another name (system error {number})"),
    /* Darwin's flock(2): *an object other than a file*, *not of the correct
     * type*. */
    HERO_DISK_ROW(NOT_LOCKABLE, LOCK, EINVAL, UNSUPPORTED, true,
                  "the stream stands on nothing this system locks, a pipe, a socket or a terminal (system error "
                  "{number})"),
    HERO_DISK_EVERY(DATALESS, EDEADLK, OTHER, true,
                    "the file, or a folder on its way, is kept in the cloud and not on this machine, and this process "
                    "may not bring it down (system error {number})"),
    HERO_DISK_EVERY(NAME_BYTES, EILSEQ, NOT_TEXT, true,
                    "the path holds a name whose bytes this volume does not take as text (system error {number})"),
#endif
    /* Linux's rmdir(2): *pathname has . as last component*; measured on this
     * Mac, `d/.` and `d/..` are both `EINVAL` (`ENOTEMPTY` for `..` on
     * Linux, the row above). */
    HERO_DISK_ROW(DOT_NAME, REMOVE, EINVAL, INVALID, true,
                  "the path ends with `.` or `..`, which names no folder to remove (system error {number})"),
    HERO_DISK_ROW(INTO_ITSELF, RENAME, EINVAL, INVALID, true,
                  "a folder is not moved into itself, and `.` and `..` are not renamed (system error {number})"),
    HERO_DISK_ROW(NOT_A_LINK, LINK_TARGET, EINVAL, INVALID, true, "it is no link (system error {number})"),
    HERO_DISK_ROW(MAP_TOO_LARGE, MAP_VIEW, EINVAL, INVALID, true,
                  "the system will not map the file so: it is too large to map into this process (system error "
                  "{number})"),
    HERO_DISK_ROW(NO_MAPPING, MAP_VIEW, ENODEV, UNSUPPORTED, true,
                  "the volume, or the device, maps no file (system error {number})"),
    /* fsync(2): *a file type that does not support this operation*; a folder
     * is not named, so unrun. */
    HERO_DISK_ROW(NO_SYNC_HERE, SYNC_FOLDER, EINVAL, UNSUPPORTED, true,
                  "the volume puts nothing of a folder on the storage (system error {number})"),
    HERO_DISK_EVERY(IO, EIO, OTHER, true,
                    "an input or output error: the volume could not be read or written (system error {number})"),
    /* Every call the pages say a signal interrupts is asked again, `truncate`,
     * `chmod`, `chown` and `statvfs` since defect 3116; the row stands for a
     * call no page names that answers it all the same, a volume over the
     * network among them. */
    HERO_DISK_EVERY(INTERRUPTED, EINTR, OTHER, true,
                    "a signal interrupted the call, which the program may ask again (system error {number})"),
    HERO_DISK_EVERY(NO_CALL, ENOSYS, UNSUPPORTED, true,
                    "this system has no such call, or the volume does not answer it (system error {number})"),
    HERO_DISK_EVERY(UNSUPPORTED, EOPNOTSUPP, UNSUPPORTED, true, "the volume has no such operation (system error {number})"),
    HERO_DISK_EVERY(REFUSED_VALUE, EINVAL, INVALID, true, "the system takes no such path or value (system error {number})"),
    /* Sizes and counts of 64 bits, and the layer's own addresses and
     * descriptors. */
    HERO_DISK_EVERY(LARGER, EOVERFLOW, OTHER, false,
                    "a size or a count of the file is larger than this system counts, which a count of 64 bits never "
                    "is (system error {number})"),
    HERO_DISK_EVERY(FAULT, EFAULT, OTHER, false, HERO_REASON_WORDS_FAULT),
#if defined(ENOTCAPABLE)
    HERO_DISK_EVERY(NOT_CAPABLE, ENOTCAPABLE, DENIED, false,
                    "the system refused a path reaching outside what this process may reach, a rule this layer never "
                    "asks (system error {number})"),
#endif
    HERO_DISK_EVERY(BAD_DESCRIPTOR, EBADF, OTHER, false,
                    "the system refused a descriptor this layer holds open (system error {number})"),
    HERO_DISK_EVERY(REFUSED, HERO_REASON_ANY, OTHER, true, HERO_REASON_WORDS_REFUSED),
#endif
};

static const hero_reason_also hero_disk_also[] = {
#if defined(_WIN32)
    HERO_DISK_ALSO_EVERY(ERROR_PATH_NOT_FOUND, NOTHING),
    HERO_DISK_ALSO_EVERY(ERROR_INVALID_DRIVE, NOTHING),
    HERO_DISK_ALSO_EVERY(ERROR_BAD_NET_NAME, NOTHING),
    HERO_DISK_ALSO(SCAN, ERROR_PATH_NOT_FOUND, NOTHING),
    HERO_DISK_ALSO_EVERY(ERROR_BAD_PATHNAME, BAD_NAME),
    HERO_DISK_ALSO_EVERY(ERROR_ALREADY_EXISTS, EXISTS),
    HERO_DISK_ALSO_EVERY(ERROR_HANDLE_DISK_FULL, NO_SPACE),
    HERO_DISK_ALSO_EVERY(ERROR_OUTOFMEMORY, NO_MEMORY),
    HERO_DISK_ALSO_EVERY(ERROR_CALL_NOT_IMPLEMENTED, UNSUPPORTED),
    HERO_DISK_ALSO_EVERY(ERROR_INVALID_FUNCTION, UNSUPPORTED),
#else
    HERO_DISK_ALSO(RENAME, ENOENT, NO_PARENT),
    HERO_DISK_ALSO(LINK, ENOENT, NO_PARENT),
    HERO_DISK_ALSO(SYMLINK, ENOENT, NO_PARENT),
    HERO_DISK_ALSO(ENTER, ENOTDIR, NOT_A_FOLDER),
    HERO_DISK_ALSO(SYNC_FOLDER, ENOTDIR, NOT_A_FOLDER),
    /* rmdir(2): POSIX lets a folder that holds something be either number. */
    HERO_DISK_ALSO(REMOVE, EEXIST, NOT_EMPTY),
#if defined(__linux__)
    HERO_DISK_ALSO(LENGTH, EINVAL, LENGTH_PAST),
    HERO_DISK_ALSO(MAP_OPEN, EINVAL, BAD_NAME),
    HERO_DISK_ALSO(MAP_OPEN, ENODEV, MAP_DEVICE),
    /* utimensat(2): *search permission is denied for one of the prefix
     * components*. */
    HERO_DISK_ALSO(CHANGE, ESRCH, DENIED),
    HERO_DISK_ALSO(SYNC_FOLDER, EROFS, NO_SYNC_HERE),
#else
    HERO_DISK_ALSO(LOCK, ENOTSUP, NOT_LOCKABLE),
#endif
#if ENOTSUP != EOPNOTSUPP
    HERO_DISK_ALSO_EVERY(ENOTSUP, UNSUPPORTED),
#endif
#endif
};

static const hero_reason_table hero_disk_table = {
    hero_disk_reasons,
    sizeof hero_disk_reasons / sizeof hero_disk_reasons[0],
    hero_disk_also,
    sizeof hero_disk_also / sizeof hero_disk_also[0],
};

/* The failure of the reason `why`, the platform's number `os`: its row's
 * kind, as the -1 its door answers. */
static int64_t hero_disk_failed_why(int64_t why, int64_t os) {
    const hero_reason *row = hero_reason_table_row(&hero_disk_table, why);

    hero_disk_kind = row != NULL ? row->kind : HERO_DISK_OTHER;
    hero_disk_os = os;
    hero_disk_why = row != NULL ? why : 0;
    return -1;
}

/* The failure a platform's number is at the call `call`. */
static int64_t hero_disk_failed_with(int64_t call, int64_t code) {
    return hero_disk_failed_why(hero_reason_table_of(&hero_disk_table, call, code), code);
}

/* The failure the last system call reported, at the call `call`. */
static int64_t hero_disk_failed(int64_t call) {
#if defined(_WIN32)
    return hero_disk_failed_with(call, (int64_t)GetLastError());
#else
    return hero_disk_failed_with(call, (int64_t)errno);
#endif
}

/* The failure the layer itself finds, the reason `why`, with no number of
 * the system's. */
static int64_t hero_disk_refused(int64_t why) {
    return hero_disk_failed_why(why, 0);
}

/* Whether `path` is one a door takes: there, not empty, and at most
 * `HERO_DISK_PATH_MOST` bytes, read no further than that. */
static bool hero_disk_path_ok(const char *path) {
    size_t length = 0;

    if (path == NULL) {
        (void)hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
        return false;
    }
    while (length <= HERO_DISK_PATH_MOST && path[length] != '\0') {
        length += 1;
    }
    if (length == 0) {
        (void)hero_disk_refused(HERO_DISK_WHY_EMPTY_PATH);
        return false;
    }
    if (length > HERO_DISK_PATH_MOST) {
        (void)hero_disk_refused(HERO_DISK_WHY_PATH_ROOM);
        return false;
    }
    return true;
}

/* Whether a count has a buffer behind it. */
static bool hero_disk_room_ok(const void *buffer, uint64_t count) {
    if (buffer == NULL && count > 0) {
        (void)hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
        return false;
    }
    return true;
}

/* The first `count` facts to the caller, and how many there are. */
static int64_t hero_disk_give(const int64_t *all, int64_t *facts, uint64_t count) {
    uint64_t at;

    for (at = 0; at < count && at < HERO_DISK_FACTS; at += 1) {
        facts[at] = all[at];
    }
    return HERO_DISK_FACTS;
}

/* A whole answer of `length` bytes into the caller's buffer where it fits,
 * and its length either way. */
static int64_t hero_disk_fill(void *buffer, uint64_t count, const char *bytes, size_t length) {
    if (length > 0 && (uint64_t)length <= count) {
        memcpy(buffer, bytes, length);
    }
    return (int64_t)length;
}

/* One entry into a listing that needs `needed` bytes so far: its kind, its
 * name's bytes and a zero, where the whole of it still fits, and the bytes
 * the listing needs with it either way. Once an entry did not fit, none
 * after it is written, so the buffer holds whole entries alone. */
static uint64_t hero_disk_put(void *buffer, uint64_t count, uint64_t needed, int64_t kind, const char *name,
                              size_t length) {
    unsigned char *out = buffer;
    uint64_t entry = (uint64_t)length + 2;

    if (needed <= count && entry <= count - needed) {
        out[needed] = (unsigned char)kind;
        memcpy(out + needed + 1, name, length);
        out[needed + 1 + length] = 0;
    }
    return needed + entry;
}

#if defined(_WIN32)

/* A path as it is written, with a listing's `\*` and its zero. */
#define HERO_DISK_WRITTEN (HERO_DISK_PATH_MOST + 4)
/* The same as the wide API takes it (`hero_path_reach`): whole, behind this
 * process's folder, at most 258 units and a separator, and the opening of the
 * form with no limit, 8. */
#define HERO_DISK_WIDE (HERO_DISK_WRITTEN + 268)
/* A name is asked about while others read, write, rename or remove it. */
#define HERO_DISK_SHARE (FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE)
/* 1970-01-01 in Windows' count of 100 ns since 1601-01-01. */
#define HERO_DISK_EPOCH INT64_C(116444736000000000)

/* The character that begins at `s[*at]`, `*at` moved past it, or -1 where
 * no well-formed UTF-8 sequence begins there: a continuation alone, an
 * overlong form, a value past U+10FFFF, a sequence cut short. A surrogate's
 * three bytes are read as its value, for `hero_disk_wide` to judge. The
 * path's own zero is no continuation, so no read passes it. */
static int32_t hero_disk_char_at(const unsigned char *s, size_t *at) {
    unsigned char lead = s[*at];
    uint32_t c;
    uint32_t least;
    int length;
    int k;

    if (lead < 0x80) {
        *at += 1;
        return (int32_t)lead;
    }
    if (lead >= 0xC2 && lead <= 0xDF) {
        length = 2;
        c = lead & 0x1Fu;
        least = 0x80u;
    } else if (lead >= 0xE0 && lead <= 0xEF) {
        length = 3;
        c = lead & 0x0Fu;
        least = 0x800u;
    } else if (lead >= 0xF0 && lead <= 0xF4) {
        length = 4;
        c = lead & 0x07u;
        least = 0x10000u;
    } else {
        return -1;
    }
    for (k = 1; k < length; k += 1) {
        unsigned char next = s[*at + (size_t)k];

        if ((next & 0xC0u) != 0x80u) {
            return -1;
        }
        c = (c << 6) | (next & 0x3Fu);
    }
    if (c < least || c > 0x10FFFFu) {
        return -1;
    }
    *at += (size_t)length;
    return (int32_t)c;
}

/* `path` into `out`, `HERO_DISK_WRITTEN` units, wide and otherwise as it is
 * written, with `suffix` after it; false with the failure set where it is no
 * path or its bytes are no text (the opening comment says which bytes are). A
 * path of n bytes is at most n units, so it fits with a suffix of two. */
static bool hero_disk_written(const char *path, const wchar_t *suffix, wchar_t *out) {
    const unsigned char *s = (const unsigned char *)path;
    size_t at = 0;
    size_t put = 0;
    bool after_high = false;

    if (!hero_disk_path_ok(path)) {
        return false;
    }
    while (s[at] != 0) {
        int32_t c = hero_disk_char_at(s, &at);

        if (c < 0 || (after_high && c >= 0xDC00 && c <= 0xDFFF)) {
            (void)hero_disk_refused(HERO_DISK_WHY_NOT_TEXT);
            return false;
        }
        after_high = c >= 0xD800 && c <= 0xDBFF;
        if (c >= 0x10000) {
            out[put++] = (wchar_t)(0xD800 + ((c - 0x10000) >> 10));
            out[put++] = (wchar_t)(0xDC00 + ((c - 0x10000) & 0x3FF));
        } else {
            out[put++] = (wchar_t)c;
        }
    }
    while (suffix != NULL && *suffix != 0) {
        out[put++] = *suffix++;
    }
    out[put] = 0;
    return true;
}

/* `path` and `suffix` into `out`, `HERO_DISK_WIDE` units, as the wide API
 * opens them at any depth; false with the failure set. */
static bool hero_disk_wide(const char *path, const wchar_t *suffix, wchar_t *out) {
    wchar_t written[HERO_DISK_WRITTEN];

    if (!hero_disk_written(path, suffix, written)) {
        return false;
    }
    if (!hero_path_reach(written, out, HERO_DISK_WIDE)) {
        (void)hero_disk_failed(HERO_DISK_CALL_LOOK);
        return false;
    }
    return true;
}

/* `units` of a wide name as bytes into `out`: UTF-8, and a surrogate
 * standing alone as the three bytes its value would take, which are not
 * UTF-8 and so are told by the caller's check of text. How many bytes, or
 * -1 where `room` is short. */
static int64_t hero_disk_narrow(const wchar_t *wide, size_t units, char *out, size_t room) {
    size_t at = 0;
    size_t i;

    for (i = 0; i < units; i += 1) {
        uint32_t c = (uint32_t)wide[i];

        if (c >= 0xD800u && c <= 0xDBFFu && i + 1 < units && (uint32_t)wide[i + 1] >= 0xDC00u &&
            (uint32_t)wide[i + 1] <= 0xDFFFu) {
            c = 0x10000u + ((c - 0xD800u) << 10) + ((uint32_t)wide[i + 1] - 0xDC00u);
            i += 1;
        }
        if (room - at < 4) {
            return -1;
        }
        if (c < 0x80u) {
            out[at++] = (char)c;
        } else if (c < 0x800u) {
            out[at++] = (char)(0xC0u | (c >> 6));
            out[at++] = (char)(0x80u | (c & 0x3Fu));
        } else if (c < 0x10000u) {
            out[at++] = (char)(0xE0u | (c >> 12));
            out[at++] = (char)(0x80u | ((c >> 6) & 0x3Fu));
            out[at++] = (char)(0x80u | (c & 0x3Fu));
        } else {
            out[at++] = (char)(0xF0u | (c >> 18));
            out[at++] = (char)(0x80u | ((c >> 12) & 0x3Fu));
            out[at++] = (char)(0x80u | ((c >> 6) & 0x3Fu));
            out[at++] = (char)(0x80u | (c & 0x3Fu));
        }
    }
    return (int64_t)at;
}

/* Whether a reparse point of this tag is a link: a symbolic link or a
 * junction. Any other, a cloud file's placeholder among them, IS the file. */
static bool hero_disk_link_tag(DWORD tag) {
    return tag == IO_REPARSE_TAG_SYMLINK || tag == IO_REPARSE_TAG_MOUNT_POINT;
}

/* What `wide` names, opened to be asked about and never read: a directory
 * too (`FILE_FLAG_BACKUP_SEMANTICS`), and the link itself, not what it
 * names, unless `follow` (`FILE_FLAG_OPEN_REPARSE_POINT`). */
static HANDLE hero_disk_open(const wchar_t *wide, DWORD access, bool follow) {
    DWORD flags = FILE_FLAG_BACKUP_SEMANTICS;

    if (!follow) {
        flags |= FILE_FLAG_OPEN_REPARSE_POINT;
    }
    return CreateFileW(wide, access, HERO_DISK_SHARE, NULL, OPEN_EXISTING, flags, NULL);
}

/* The failure the last system call reported, its handle closed after the
 * number is read. */
static int64_t hero_disk_failed_closing(int64_t call, HANDLE h) {
    DWORD code = GetLastError();

    (void)CloseHandle(h);
    return hero_disk_failed_with(call, (int64_t)code);
}

/* A time of the system's as nanoseconds since 1970, or the nearest that 64
 * bits of them hold. */
static int64_t hero_disk_ns_of(FILETIME t) {
    uint64_t ticks = ((uint64_t)t.dwHighDateTime << 32) | (uint64_t)t.dwLowDateTime;
    int64_t ns = 0;

    if (ticks > (uint64_t)INT64_MAX) {
        return INT64_MAX;
    }
    if (__builtin_mul_overflow((int64_t)ticks - HERO_DISK_EPOCH, INT64_C(100), &ns)) {
        return (int64_t)ticks < HERO_DISK_EPOCH ? INT64_MIN : INT64_MAX;
    }
    return ns;
}

/* Nanoseconds since 1970 as a time of the system's, rounded down to its
 * 100 ns; false at or before 1601-01-01, where the system keeps none (0
 * there asks `SetFileTime` to leave the time as it is). */
static bool hero_disk_filetime(int64_t ns, FILETIME *out) {
    int64_t ticks = ns / 100;

    if (ns % 100 < 0) {
        ticks -= 1;
    }
    ticks += HERO_DISK_EPOCH;
    if (ticks <= 0) {
        return false;
    }
    out->dwLowDateTime = (DWORD)((uint64_t)ticks & 0xFFFFFFFFu);
    out->dwHighDateTime = (DWORD)((uint64_t)ticks >> 32);
    return true;
}

/* The permission bits Windows' attributes `attributes` read as: 0444 or 0666
 * by the read-only mark, and a folder's search bits, 0111, beside them. */
static int64_t hero_disk_bits_of(DWORD attributes) {
    int64_t bits = (attributes & FILE_ATTRIBUTE_READONLY) != 0 ? 0444 : 0666;

    if ((attributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        bits |= 0111;
    }
    return bits;
}

static int64_t hero_disk_facts_of(const char *path, bool follow, int64_t *facts, uint64_t count) {
    wchar_t wide[HERO_DISK_WIDE];
    BY_HANDLE_FILE_INFORMATION info;
    FILE_ATTRIBUTE_TAG_INFO tag;
    int64_t all[HERO_DISK_FACTS];
    uint64_t size;
    bool link = false;
    HANDLE h;

    hero_disk_clear();
    if (!hero_disk_room_ok(facts, count) || !hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    h = hero_disk_open(wide, FILE_READ_ATTRIBUTES, follow);
    if (h == INVALID_HANDLE_VALUE) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    if (!GetFileInformationByHandle(h, &info)) {
        return hero_disk_failed_closing(HERO_DISK_CALL_LOOK, h);
    }
    if (!follow && (info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) {
        if (!GetFileInformationByHandleEx(h, FileAttributeTagInfo, &tag, sizeof tag)) {
            return hero_disk_failed_closing(HERO_DISK_CALL_LOOK, h);
        }
        link = hero_disk_link_tag(tag.ReparseTag);
    }
    if (link) {
        all[HERO_DISK_FACT_KIND] = HERO_DISK_KIND_LINK;
    } else if ((info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        all[HERO_DISK_FACT_KIND] = HERO_DISK_KIND_DIRECTORY;
    } else if (GetFileType(h) == FILE_TYPE_DISK) {
        all[HERO_DISK_FACT_KIND] = HERO_DISK_KIND_FILE;
    } else {
        all[HERO_DISK_FACT_KIND] = HERO_DISK_KIND_OTHER;
    }
    (void)CloseHandle(h);
    size = ((uint64_t)info.nFileSizeHigh << 32) | (uint64_t)info.nFileSizeLow;
    all[HERO_DISK_FACT_SIZE] = size > (uint64_t)INT64_MAX ? INT64_MAX : (int64_t)size;
    /* Windows keeps one bit, read-only, and no search bit: a folder is always
     * searched there, so it reads 0777, or 0555 marked read-only, the bits a
     * POSIX folder that may be walked holds, and a file 0666 or 0444. A folder
     * read 0666 told a program reading POSIX's bits that it could not be
     * walked, and gave one folder other bits on Windows than any system could
     * give it elsewhere (the draft d-lane-ci-windows-5). */
    all[HERO_DISK_FACT_PERMISSION] = hero_disk_bits_of(info.dwFileAttributes);
    all[HERO_DISK_FACT_WRITTEN] = hero_disk_ns_of(info.ftLastWriteTime);
    all[HERO_DISK_FACT_READ] = hero_disk_ns_of(info.ftLastAccessTime);
    all[HERO_DISK_FACT_LINKS] = (int64_t)info.nNumberOfLinks;
    return hero_disk_give(all, facts, count);
}

/* 1 where the two name one file, 0 where two, -1 with the failure set: one
 * volume's serial number and one file index, each asked while both are
 * held open, since an index names its file only while something holds it. */
static int64_t hero_disk_same_wide(const wchar_t *first, const wchar_t *second, bool follow) {
    BY_HANDLE_FILE_INFORMATION a;
    BY_HANDLE_FILE_INFORMATION b;
    HANDLE ha;
    HANDLE hb;
    BOOL asked;
    DWORD code;

    ha = hero_disk_open(first, FILE_READ_ATTRIBUTES, follow);
    if (ha == INVALID_HANDLE_VALUE) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    hb = hero_disk_open(second, FILE_READ_ATTRIBUTES, follow);
    if (hb == INVALID_HANDLE_VALUE) {
        return hero_disk_failed_closing(HERO_DISK_CALL_LOOK, ha);
    }
    asked = GetFileInformationByHandle(ha, &a) && GetFileInformationByHandle(hb, &b);
    code = GetLastError();
    (void)CloseHandle(ha);
    (void)CloseHandle(hb);
    if (!asked) {
        return hero_disk_failed_with(HERO_DISK_CALL_LOOK, (int64_t)code);
    }
    return a.dwVolumeSerialNumber == b.dwVolumeSerialNumber && a.nFileIndexHigh == b.nFileIndexHigh &&
                   a.nFileIndexLow == b.nFileIndexLow
               ? 1
               : 0;
}

int64_t hero_disk_same(const char *first, const char *second) {
    wchar_t one[HERO_DISK_WIDE];
    wchar_t other[HERO_DISK_WIDE];

    hero_disk_clear();
    if (!hero_disk_wide(first, NULL, one) || !hero_disk_wide(second, NULL, other)) {
        return -1;
    }
    return hero_disk_same_wide(one, other, true);
}

int64_t hero_disk_make_folder(const char *path, int64_t permission) {
    wchar_t wide[HERO_DISK_WIDE];

    hero_disk_clear();
    if (permission < 0 || permission > 07777) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    if (!CreateDirectoryW(wide, NULL)) {
        return hero_disk_failed(HERO_DISK_CALL_MAKE_FOLDER);
    }
    return 0;
}

int64_t hero_disk_remove(const char *path) {
    wchar_t wide[HERO_DISK_WIDE];
    DWORD attributes;
    BOOL removed;

    hero_disk_clear();
    if (!hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    /* The name's own attributes, a link's and not its target's: a link made
     * to a directory is removed as a directory is, and its target stays. */
    attributes = GetFileAttributesW(wide);
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    removed = (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 ? RemoveDirectoryW(wide) : DeleteFileW(wide);
    if (!removed) {
        return hero_disk_failed(HERO_DISK_CALL_REMOVE);
    }
    return 0;
}

int64_t hero_disk_rename(const char *from, const char *to) {
    wchar_t source[HERO_DISK_WIDE];
    wchar_t target[HERO_DISK_WIDE];
    DWORD was;
    DWORD there;
    bool directory;

    hero_disk_clear();
    if (!hero_disk_wide(from, NULL, source) || !hero_disk_wide(to, NULL, target)) {
        return -1;
    }
    was = GetFileAttributesW(source);
    if (was == INVALID_FILE_ATTRIBUTES) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    /* The same spelling twice is the rename POSIX defines as done with
     * nothing moved; no page says what `MoveFileExW` answers for it, so it
     * is not asked. */
    if (wcscmp(source, target) == 0) {
        return 0;
    }
    directory = (was & FILE_ATTRIBUTE_DIRECTORY) != 0;
    there = GetFileAttributesW(target);
    if (there != INVALID_FILE_ATTRIBUTES) {
        if (directory) {
            /* Anything there but the directory itself under another case of
             * its letters. */
            if (hero_disk_same_wide(source, target, false) != 1) {
                return hero_disk_refused(HERO_DISK_WHY_EXISTS);
            }
        } else if ((there & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            return hero_disk_refused(HERO_DISK_WHY_IS_FOLDER);
        }
    }
    /* No `MOVEFILE_COPY_ALLOWED`: a move between volumes fails and moves
     * nothing. A directory is moved without the replacing flag, which its
     * page refuses for one. */
    if (!MoveFileExW(source, target, directory ? 0 : MOVEFILE_REPLACE_EXISTING)) {
        return hero_disk_failed(HERO_DISK_CALL_RENAME);
    }
    return 0;
}

int64_t hero_disk_scan(const char *path, void *buffer, uint64_t count) {
    wchar_t pattern[HERO_DISK_WIDE];
    wchar_t bare[HERO_DISK_WIDE];
    char name[3 * MAX_PATH + 4];
    WIN32_FIND_DATAW found;
    HANDLE search;
    DWORD code;
    DWORD attributes;
    uint64_t needed = 0;
    int64_t kind;
    int64_t length;
    char last;

    hero_disk_clear();
    if (!hero_disk_room_ok(buffer, count) || !hero_disk_path_ok(path)) {
        return -1;
    }
    /* Every entry of the folder: `\*` after its name, or `*` alone where
     * the name ends in a separator or names a drive (`C:`). */
    last = path[strlen(path) - 1];
    if (!hero_disk_wide(path, last == '\\' || last == '/' || last == ':' ? L"*" : L"\\*", pattern)) {
        return -1;
    }
    search = FindFirstFileW(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) {
        /* The search's number does not say what stands at the path, so the
         * path is asked: nothing, something that is no directory, or a
         * directory, which with `ERROR_FILE_NOT_FOUND` is a root holding
         * nothing (any other holds `.` and `..`). */
        code = GetLastError();
        if (!hero_disk_wide(path, NULL, bare)) {
            return -1;
        }
        attributes = GetFileAttributesW(bare);
        if (attributes == INVALID_FILE_ATTRIBUTES) {
            return hero_disk_failed(HERO_DISK_CALL_SCAN);
        }
        if ((attributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
            (void)hero_disk_failed_why(HERO_DISK_WHY_NOT_A_FOLDER, (int64_t)code);
            return -1;
        }
        if (code == ERROR_FILE_NOT_FOUND) {
            return 0;
        }
        return hero_disk_failed_with(HERO_DISK_CALL_SCAN, (int64_t)code);
    }
    do {
        const wchar_t *w = found.cFileName;

        if (w[0] == L'.' && (w[1] == 0 || (w[1] == L'.' && w[2] == 0))) {
            continue;
        }
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0 && hero_disk_link_tag(found.dwReserved0)) {
            kind = HERO_DISK_KIND_LINK;
        } else if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            kind = HERO_DISK_KIND_DIRECTORY;
        } else {
            kind = HERO_DISK_KIND_FILE;
        }
        length = hero_disk_narrow(w, wcslen(w), name, sizeof name);
        if (length < 0) {
            (void)FindClose(search);
            return hero_disk_refused(HERO_DISK_WHY_NAME_ROOM);
        }
        needed = hero_disk_put(buffer, count, needed, kind, name, (size_t)length);
    } while (FindNextFileW(search, &found));
    code = GetLastError();
    (void)FindClose(search);
    if (code != ERROR_NO_MORE_FILES) {
        return hero_disk_failed_with(HERO_DISK_CALL_SCAN, (int64_t)code);
    }
    return (int64_t)needed;
}

/* A link's target as the caller wrote it: `hero_disk_symlink` hands Windows
 * one past what it takes in a link behind `\\?\`, which is the form's and no
 * part of the target. Any other link's is told as it stands. `*text` moved to
 * where the target begins, how many units it holds answered; one unit past
 * them is ours to end it with. */
static size_t hero_disk_target_told(WCHAR **text, size_t units) {
    static const WCHAR unc[] = L"\\\\?\\UNC\\";
    size_t lead = sizeof unc / sizeof unc[0] - 1;
    WCHAR *whole = *text;
    bool share = units > lead && wcsncmp(whole, unc, lead) == 0;
    /* A share's `\\host` takes its first `\` where the `C` of `UNC` stands. */
    WCHAR *plain = whole + (share ? lead - 2 : 4);

    if (!share && (units < 7 || wcsncmp(whole, unc, 4) != 0 || whole[5] != L':' || whole[6] != L'\\')) {
        return units;
    }
    whole[units] = 0;
    if (share) {
        plain[0] = L'\\';
    }
    if (!hero_path_deep(plain)) {
        if (share) {
            plain[0] = L'C';
        }
        return units;
    }
    *text = plain;
    return units - (size_t)(plain - whole);
}

int64_t hero_disk_link_target(const char *path, void *buffer, uint64_t count) {
    wchar_t wide[HERO_DISK_WIDE];
    /* The reparse data, in units so that the names inside it, which stand
     * at even offsets, are read where they lie. Its layout is the one
     * Microsoft's page of the reparse data buffer gives: a tag of four
     * bytes, a length and a reserved field of two each, then for a symbolic
     * link and a junction alike the substitute name's offset and length and
     * the print name's, two bytes each, a symbolic link's flags of four,
     * and the names. */
    WCHAR data[MAXIMUM_REPARSE_DATA_BUFFER_SIZE / sizeof(WCHAR) + 1];
    char target[HERO_DISK_PATH_MOST + 1];
    const unsigned char *raw = (const unsigned char *)data;
    WCHAR *text;
    DWORD got = 0;
    DWORD tag = 0;
    USHORT offset = 0;
    USHORT bytes = 0;
    USHORT print_offset = 0;
    USHORT print_bytes = 0;
    size_t names;
    size_t units;
    int64_t length;
    HANDLE h;

    hero_disk_clear();
    if (!hero_disk_room_ok(buffer, count) || !hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    h = hero_disk_open(wide, FILE_READ_ATTRIBUTES, false);
    if (h == INVALID_HANDLE_VALUE) {
        return hero_disk_failed(HERO_DISK_CALL_LINK_TARGET);
    }
    if (!DeviceIoControl(h, FSCTL_GET_REPARSE_POINT, NULL, 0, data, MAXIMUM_REPARSE_DATA_BUFFER_SIZE, &got, NULL)) {
        return hero_disk_failed_closing(HERO_DISK_CALL_LINK_TARGET, h);
    }
    (void)CloseHandle(h);
    if (got < 16) {
        return hero_disk_refused(HERO_DISK_WHY_REPARSE_MALFORMED);
    }
    memcpy(&tag, raw, sizeof tag);
    if (tag == IO_REPARSE_TAG_SYMLINK) {
        names = 20;
    } else if (tag == IO_REPARSE_TAG_MOUNT_POINT) {
        names = 16;
    } else {
        return hero_disk_refused(HERO_DISK_WHY_NOT_A_LINK);
    }
    memcpy(&offset, raw + 8, sizeof offset);
    memcpy(&bytes, raw + 10, sizeof bytes);
    memcpy(&print_offset, raw + 12, sizeof print_offset);
    memcpy(&print_bytes, raw + 14, sizeof print_bytes);
    if (print_bytes != 0) {
        offset = print_offset;
        bytes = print_bytes;
    }
    if (offset % 2 != 0 || bytes % 2 != 0 || names + (size_t)offset + (size_t)bytes > (size_t)got) {
        return hero_disk_refused(HERO_DISK_WHY_REPARSE_MALFORMED);
    }
    text = data + (names + (size_t)offset) / 2;
    units = (size_t)bytes / 2;
    /* A substitute name is the system's own spelling, `\??\C:\folder`; the
     * prefix is the system's and no part of the target. */
    if (print_bytes == 0 && units >= 4 && text[0] == L'\\' && text[1] == L'?' && text[2] == L'?' && text[3] == L'\\') {
        text += 4;
        units -= 4;
    }
    units = hero_disk_target_told(&text, units);
    length = hero_disk_narrow(text, units, target, sizeof target);
    if (length < 0) {
        return hero_disk_refused(HERO_DISK_WHY_LINK_ROOM);
    }
    return hero_disk_fill(buffer, count, target, (size_t)length);
}

int64_t hero_disk_set_times(const char *path, int64_t written, int64_t read) {
    wchar_t wide[HERO_DISK_WIDE];
    FILETIME written_at;
    FILETIME read_at;
    HANDLE h;

    hero_disk_clear();
    if (!hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    if (!hero_disk_filetime(written, &written_at) || !hero_disk_filetime(read, &read_at)) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    h = hero_disk_open(wide, FILE_WRITE_ATTRIBUTES, true);
    if (h == INVALID_HANDLE_VALUE) {
        return hero_disk_failed(HERO_DISK_CALL_CHANGE);
    }
    if (!SetFileTime(h, NULL, &read_at, &written_at)) {
        return hero_disk_failed_closing(HERO_DISK_CALL_CHANGE, h);
    }
    (void)CloseHandle(h);
    return 0;
}

int64_t hero_disk_set_length(const char *path, int64_t length) {
    wchar_t wide[HERO_DISK_WIDE];
    LARGE_INTEGER end;
    DWORD attributes;
    HANDLE h;

    hero_disk_clear();
    if (length < 0) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    /* A directory opened to be written is `ERROR_ACCESS_DENIED`, which
     * would read as this user refused: it is asked first. */
    attributes = GetFileAttributesW(wide);
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    if ((attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 && (attributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0) {
        return hero_disk_refused(HERO_DISK_WHY_IS_FOLDER);
    }
    h = CreateFileW(wide, GENERIC_WRITE, HERO_DISK_SHARE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        return hero_disk_failed(HERO_DISK_CALL_LENGTH);
    }
    end.QuadPart = length;
    if (!SetFilePointerEx(h, end, NULL, FILE_BEGIN) || !SetEndOfFile(h)) {
        return hero_disk_failed_closing(HERO_DISK_CALL_LENGTH, h);
    }
    (void)CloseHandle(h);
    return 0;
}

int64_t hero_disk_enter(const char *path) {
    wchar_t written[HERO_DISK_WRITTEN];
    wchar_t wide[HERO_DISK_WIDE];

    hero_disk_clear();
    if (!hero_disk_written(path, NULL, written) || !hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    /* As written, since Windows holds a process's folder to 258 units, the
     * separator it adds after it counted apart, and to four fewer behind
     * `\\?\` (measured 2026-12-27, defect 3518). */
    if (!SetCurrentDirectoryW(written)) {
        /* What stands at the path says whether it was no directory, rather
         * than the number, as in `hero_disk_scan`. */
        DWORD code = GetLastError();
        DWORD attributes = GetFileAttributesW(wide);

        if (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
            (void)hero_disk_failed_why(HERO_DISK_WHY_NOT_A_FOLDER, (int64_t)code);
            return -1;
        }
        if (code == ERROR_FILENAME_EXCED_RANGE && attributes != INVALID_FILE_ATTRIBUTES) {
            return hero_disk_refused(HERO_DISK_WHY_ENTER_ROOM);
        }
        return hero_disk_failed_with(HERO_DISK_CALL_ENTER, (int64_t)code);
    }
    return 0;
}

int64_t hero_disk_temp_folder(void *buffer, uint64_t count) {
    WCHAR wide[MAX_PATH + 2];
    char folder[3 * (MAX_PATH + 2) + 4];
    DWORD room = (DWORD)(sizeof wide / sizeof wide[0]);
    DWORD units;
    int64_t length;

    hero_disk_clear();
    if (!hero_disk_room_ok(buffer, count)) {
        return -1;
    }
    units = GetTempPathW(room, wide);
    if (units == 0) {
        return hero_disk_failed(HERO_DISK_CALL_TEMP);
    }
    if (units >= room) {
        return hero_disk_refused(HERO_DISK_WHY_TEMP_ROOM);
    }
    /* The system's answer ends in a separator: it goes, unless what is left
     * would be a drive alone (`C:`), which names another folder. */
    while (units > 1 && (wide[units - 1] == L'\\' || wide[units - 1] == L'/') && wide[units - 2] != L':') {
        units -= 1;
    }
    length = hero_disk_narrow(wide, (size_t)units, folder, sizeof folder);
    if (length < 0) {
        return hero_disk_refused(HERO_DISK_WHY_TEMP_ROOM);
    }
    return hero_disk_fill(buffer, count, folder, (size_t)length);
}

int64_t hero_disk_space(const char *path, int64_t *available_bytes, int64_t *free_bytes, int64_t *total_bytes) {
    wchar_t wide[HERO_DISK_WIDE];
    wchar_t root[HERO_DISK_WIDE];
    ULARGE_INTEGER available;
    ULARGE_INTEGER whole;
    ULARGE_INTEGER unreserved;

    hero_disk_clear();
    if (available_bytes == NULL || free_bytes == NULL || total_bytes == NULL) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    /* `GetDiskFreeSpaceExW` takes a directory, and a path may name a file:
     * the path is asked to be there, then its volume's own folder is the
     * one asked about. */
    if (GetFileAttributesW(wide) == INVALID_FILE_ATTRIBUTES) {
        return hero_disk_failed(HERO_DISK_CALL_SPACE);
    }
    if (!GetVolumePathNameW(wide, root, (DWORD)HERO_DISK_WIDE)) {
        return hero_disk_failed(HERO_DISK_CALL_SPACE);
    }
    if (!GetDiskFreeSpaceExW(root, &available, &whole, &unreserved)) {
        return hero_disk_failed(HERO_DISK_CALL_SPACE);
    }
    if (available.QuadPart > (ULONGLONG)INT64_MAX || whole.QuadPart > (ULONGLONG)INT64_MAX ||
        unreserved.QuadPart > (ULONGLONG)INT64_MAX) {
        return hero_disk_refused(HERO_DISK_WHY_SPACE_COUNT);
    }
    *available_bytes = (int64_t)available.QuadPart;
    *free_bytes = (int64_t)unreserved.QuadPart;
    *total_bytes = (int64_t)whole.QuadPart;
    return 0;
}

/* Windows names an owner by a security identifier, never by two numbers:
 * the door has nothing to hand them to, and says so. */
int64_t hero_disk_set_owner(const char *path, int64_t user, int64_t group) {
    (void)path;
    (void)user;
    (void)group;
    return hero_disk_refused(HERO_DISK_WHY_NO_OWNERS);
}

int64_t hero_disk_set_link_owner(const char *path, int64_t user, int64_t group) {
    (void)path;
    (void)user;
    (void)group;
    return hero_disk_refused(HERO_DISK_WHY_NO_OWNERS);
}

#else

/* The times of a file, which POSIX names `st_mtim` and `st_atim` and Darwin
 * `st_mtimespec` and `st_atimespec`. */
#if defined(__APPLE__)
#define HERO_DISK_WRITTEN_AT(info) ((info).st_mtimespec)
#define HERO_DISK_READ_AT(info) ((info).st_atimespec)
#else
#define HERO_DISK_WRITTEN_AT(info) ((info).st_mtim)
#define HERO_DISK_READ_AT(info) ((info).st_atim)
#endif

#define HERO_DISK_NS_PER_S INT64_C(1000000000)

/* An owner's number is unsigned on Darwin and on Linux, which
 * `hero_disk_id_ok` rests on: where it is not, this refuses to compile. */
_Static_assert((uid_t)-1 > 0 && (gid_t)-1 > 0, "an owner's number is unsigned, so -1 is its last value");

/* Seconds and the part of one as nanoseconds since 1970, or the nearest
 * that 64 bits of them hold. The part is never negative, before 1970 too. */
static int64_t hero_disk_ns(int64_t seconds, int64_t part) {
    int64_t whole = 0;
    int64_t ns = 0;

    if (__builtin_mul_overflow(seconds, HERO_DISK_NS_PER_S, &whole) || __builtin_add_overflow(whole, part, &ns)) {
        return seconds < 0 ? INT64_MIN : INT64_MAX;
    }
    return ns;
}

/* Nanoseconds since 1970 as seconds and the part of one, the part never
 * negative. */
static struct timespec hero_disk_spec(int64_t ns) {
    struct timespec out;
    int64_t seconds = ns / HERO_DISK_NS_PER_S;
    int64_t part = ns % HERO_DISK_NS_PER_S;

    if (part < 0) {
        part += HERO_DISK_NS_PER_S;
        seconds -= 1;
    }
    out.tv_sec = (time_t)seconds;
    out.tv_nsec = (long)part;
    return out;
}

static int64_t hero_disk_kind_of_mode(mode_t mode) {
    if (S_ISREG(mode)) {
        return HERO_DISK_KIND_FILE;
    }
    if (S_ISDIR(mode)) {
        return HERO_DISK_KIND_DIRECTORY;
    }
    if (S_ISLNK(mode)) {
        return HERO_DISK_KIND_LINK;
    }
    return HERO_DISK_KIND_OTHER;
}

static int64_t hero_disk_facts_of(const char *path, bool follow, int64_t *facts, uint64_t count) {
    struct stat info;
    int64_t all[HERO_DISK_FACTS];

    hero_disk_clear();
    if (!hero_disk_room_ok(facts, count) || !hero_disk_path_ok(path)) {
        return -1;
    }
    if ((follow ? stat(path, &info) : lstat(path, &info)) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    all[HERO_DISK_FACT_KIND] = hero_disk_kind_of_mode(info.st_mode);
    all[HERO_DISK_FACT_SIZE] = (int64_t)info.st_size;
    all[HERO_DISK_FACT_PERMISSION] = (int64_t)(info.st_mode & 07777);
    all[HERO_DISK_FACT_WRITTEN] =
        hero_disk_ns((int64_t)HERO_DISK_WRITTEN_AT(info).tv_sec, (int64_t)HERO_DISK_WRITTEN_AT(info).tv_nsec);
    all[HERO_DISK_FACT_READ] =
        hero_disk_ns((int64_t)HERO_DISK_READ_AT(info).tv_sec, (int64_t)HERO_DISK_READ_AT(info).tv_nsec);
    all[HERO_DISK_FACT_LINKS] = (int64_t)info.st_nlink;
    return hero_disk_give(all, facts, count);
}

int64_t hero_disk_same(const char *first, const char *second) {
    struct stat a;
    struct stat b;

    hero_disk_clear();
    if (!hero_disk_path_ok(first) || !hero_disk_path_ok(second)) {
        return -1;
    }
    if (stat(first, &a) != 0 || stat(second, &b) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    return a.st_dev == b.st_dev && a.st_ino == b.st_ino ? 1 : 0;
}

int64_t hero_disk_make_folder(const char *path, int64_t permission) {
    hero_disk_clear();
    if (permission < 0 || permission > 07777) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
    if (mkdir(path, (mode_t)permission) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_MAKE_FOLDER);
    }
    return 0;
}

int64_t hero_disk_remove(const char *path) {
    struct stat info;
    int code;

    hero_disk_clear();
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
    /* What the name itself is decides the call, so `unlink` is never handed
     * a directory (the opening comment says what it would do with one) and
     * a link is removed, never what it names. */
    if (lstat(path, &info) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    if (!S_ISDIR(info.st_mode)) {
        if (unlink(path) != 0) {
            return hero_disk_failed(HERO_DISK_CALL_REMOVE);
        }
        return 0;
    }
    if (rmdir(path) != 0) {
        /* POSIX lets a directory that holds something be either number: the
         * table's `also` row. */
        code = errno;
        return hero_disk_failed_with(HERO_DISK_CALL_REMOVE, (int64_t)code);
    }
    return 0;
}

int64_t hero_disk_rename(const char *from, const char *to) {
    struct stat source;
    struct stat target;

    hero_disk_clear();
    if (!hero_disk_path_ok(from) || !hero_disk_path_ok(to)) {
        return -1;
    }
    if (lstat(from, &source) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    /* A directory takes the place of nothing, where `rename` alone would
     * replace an empty one: anything at `to` but the directory itself,
     * under another case of its letters, refuses it. */
    if (S_ISDIR(source.st_mode) && lstat(to, &target) == 0 &&
        !(target.st_dev == source.st_dev && target.st_ino == source.st_ino)) {
        return hero_disk_refused(HERO_DISK_WHY_EXISTS);
    }
    if (rename(from, to) != 0) {
        int code = errno;

        /* Anything but a directory never takes a directory's place, and
         * what `to` IS says so, asked once the rename has failed: the
         * number does not. Measured on 2026-11-20 by a C probe of each
         * shape, a file renamed onto the directory that holds it, or onto
         * one above that, is `EISDIR` on Darwin and `ENOTEMPTY` on Linux
         * (its check that the target is no ancestor of the source comes
         * first), onto `.` or `<dir>/.` `EINVAL` on Darwin and `EBUSY` on
         * Linux, and onto any other directory `EISDIR` on both (defect
         * 2608). `lstat`, because a link at `to` is replaced and never
         * what it names; a `to` that cannot be asked keeps the number. */
        if (!S_ISDIR(source.st_mode) && lstat(to, &target) == 0 && S_ISDIR(target.st_mode)) {
            (void)hero_disk_failed_why(HERO_DISK_WHY_IS_FOLDER, (int64_t)code);
            return -1;
        }
        return hero_disk_failed_with(HERO_DISK_CALL_RENAME, (int64_t)code);
    }
    return 0;
}

/* The kind of one entry of an open directory, 0 where it is gone already.
 * The system's own word for it where the entry carries one (`d_type`, on
 * Darwin, Linux and the BSDs; a volume may still answer that it does not
 * know), else the entry is asked by name inside its directory, no link
 * followed; one that cannot be asked is `HERO_DISK_KIND_UNKNOWN`. */
static int64_t hero_disk_entry_kind(DIR *folder, const struct dirent *entry) {
    struct stat info;

#if defined(DT_UNKNOWN)
    switch (entry->d_type) {
    case DT_REG:
        return HERO_DISK_KIND_FILE;
    case DT_DIR:
        return HERO_DISK_KIND_DIRECTORY;
    case DT_LNK:
        return HERO_DISK_KIND_LINK;
    case DT_UNKNOWN:
        break;
    default:
        return HERO_DISK_KIND_OTHER;
    }
#endif
    if (fstatat(dirfd(folder), entry->d_name, &info, AT_SYMLINK_NOFOLLOW) != 0) {
        return errno == ENOENT ? 0 : HERO_DISK_KIND_UNKNOWN;
    }
    return hero_disk_kind_of_mode(info.st_mode);
}

int64_t hero_disk_scan(const char *path, void *buffer, uint64_t count) {
    DIR *folder;
    struct dirent *entry;
    uint64_t needed = 0;
    int64_t kind;
    int code;

    hero_disk_clear();
    if (!hero_disk_room_ok(buffer, count) || !hero_disk_path_ok(path)) {
        return -1;
    }
    folder = opendir(path);
    if (folder == NULL) {
        return hero_disk_failed(HERO_DISK_CALL_SCAN);
    }
    /* `readdir` on a stream of this call's own: no other thread holds it,
     * which is all the thread safety POSIX asks of the call. Its NULL is
     * the end or a failure, told apart by an `errno` cleared before it. */
    for (;;) {
        const char *name;

        errno = 0;
        entry = readdir(folder);
        if (entry == NULL) {
            code = errno;
            break;
        }
        name = entry->d_name;
        if (name[0] == '.' && (name[1] == '\0' || (name[1] == '.' && name[2] == '\0'))) {
            continue;
        }
        kind = hero_disk_entry_kind(folder, entry);
        if (kind == 0) {
            continue;
        }
        needed = hero_disk_put(buffer, count, needed, kind, name, strlen(name));
    }
    (void)closedir(folder);
    if (code != 0) {
        return hero_disk_failed_with(HERO_DISK_CALL_SCAN, (int64_t)code);
    }
    return (int64_t)needed;
}

int64_t hero_disk_link_target(const char *path, void *buffer, uint64_t count) {
    /* One byte more than the longest target the layer answers: `readlink`
     * cuts in silence at its buffer's size, so a buffer it fills whole is a
     * target that may be longer, and is refused. */
    char target[HERO_DISK_PATH_MOST + 1];
    ssize_t got;

    hero_disk_clear();
    if (!hero_disk_room_ok(buffer, count) || !hero_disk_path_ok(path)) {
        return -1;
    }
    got = readlink(path, target, sizeof target);
    if (got < 0) {
        return hero_disk_failed(HERO_DISK_CALL_LINK_TARGET);
    }
    if ((size_t)got >= sizeof target) {
        return hero_disk_refused(HERO_DISK_WHY_LINK_ROOM);
    }
    return hero_disk_fill(buffer, count, target, (size_t)got);
}

int64_t hero_disk_set_times(const char *path, int64_t written, int64_t read) {
    struct timespec times[2];

    hero_disk_clear();
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
    /* The last read first, then the last write, as `utimensat` takes them. */
    times[0] = hero_disk_spec(read);
    times[1] = hero_disk_spec(written);
    if (utimensat(AT_FDCWD, path, times, 0) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_CHANGE);
    }
    return 0;
}

int64_t hero_disk_set_length(const char *path, int64_t length) {
    hero_disk_clear();
    if (length < 0) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
    /* Asked again where a signal interrupts it (defect 3116), as every call
     * below whose page lists EINTR: Darwin's truncate(2), chmod(2) and
     * chown(2), Linux's truncate(2) and statvfs(3). */
    int done;

    do {
        done = truncate(path, (off_t)length);
    } while (done != 0 && errno == EINTR);
    if (done != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LENGTH);
    }
    return 0;
}

int64_t hero_disk_enter(const char *path) {
    hero_disk_clear();
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
    if (chdir(path) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_ENTER);
    }
    return 0;
}

int64_t hero_disk_temp_folder(void *buffer, uint64_t count) {
    const char *folder;
    size_t length;

    hero_disk_clear();
    if (!hero_disk_room_ok(buffer, count)) {
        return -1;
    }
    /* POSIX's own variable for it, then the system's own folder. */
    folder = getenv("TMPDIR");
    if (folder == NULL || folder[0] == '\0') {
        folder = "/tmp";
    }
    length = strlen(folder);
    while (length > 1 && folder[length - 1] == '/') {
        length -= 1;
    }
    return hero_disk_fill(buffer, count, folder, length);
}

int64_t hero_disk_space(const char *path, int64_t *available_bytes, int64_t *free_bytes, int64_t *total_bytes) {
    int64_t available = 0;
    int64_t unreserved = 0;
    int64_t whole = 0;
#if defined(__APPLE__)
    struct statfs info;
#else
    struct statvfs info;
    uint64_t unit;
#endif

    hero_disk_clear();
    if (available_bytes == NULL || free_bytes == NULL || total_bytes == NULL) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
#if defined(__APPLE__)
    int done;

    do {
        done = statfs(path, &info);
    } while (done != 0 && errno == EINTR);
    if (done != 0) {
        return hero_disk_failed(HERO_DISK_CALL_SPACE);
    }
    if (__builtin_mul_overflow((uint64_t)info.f_bavail, (uint64_t)info.f_bsize, &available) ||
        __builtin_mul_overflow((uint64_t)info.f_bfree, (uint64_t)info.f_bsize, &unreserved) ||
        __builtin_mul_overflow((uint64_t)info.f_blocks, (uint64_t)info.f_bsize, &whole)) {
        return hero_disk_refused(HERO_DISK_WHY_SPACE_COUNT);
    }
#else
    int done;

    do {
        done = statvfs(path, &info);
    } while (done != 0 && errno == EINTR);
    if (done != 0) {
        return hero_disk_failed(HERO_DISK_CALL_SPACE);
    }
    /* Blocks are counted in the fragment size, the block size where a
     * volume reports no fragment. */
    unit = info.f_frsize != 0 ? (uint64_t)info.f_frsize : (uint64_t)info.f_bsize;
    if (__builtin_mul_overflow((uint64_t)info.f_bavail, unit, &available) ||
        __builtin_mul_overflow((uint64_t)info.f_bfree, unit, &unreserved) ||
        __builtin_mul_overflow((uint64_t)info.f_blocks, unit, &whole)) {
        return hero_disk_refused(HERO_DISK_WHY_SPACE_COUNT);
    }
#endif
    *available_bytes = available;
    *free_bytes = unreserved;
    *total_bytes = whole;
    return 0;
}

/* Whether `number` is one an owner's type of `width` bytes can say: -1,
 * which leaves the owner as it is, or a number of its range but the last,
 * which the system reads as -1. */
static bool hero_disk_id_ok(int64_t number, size_t width) {
    uint64_t last = width >= 8 ? UINT64_MAX : (UINT64_C(1) << (width * 8)) - 1;

    return number == -1 || (number >= 0 && (uint64_t)number < last);
}

static int64_t hero_disk_own(const char *path, int64_t user, int64_t group, bool follow) {
    uid_t owner = user == -1 ? (uid_t)-1 : (uid_t)user;
    gid_t owners = group == -1 ? (gid_t)-1 : (gid_t)group;

    hero_disk_clear();
    if (!hero_disk_id_ok(user, sizeof(uid_t)) || !hero_disk_id_ok(group, sizeof(gid_t))) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
    int done;

    do {
        done = follow ? chown(path, owner, owners) : lchown(path, owner, owners);
    } while (done != 0 && errno == EINTR);
    if (done != 0) {
        return hero_disk_failed(HERO_DISK_CALL_CHANGE);
    }
    return 0;
}

int64_t hero_disk_set_owner(const char *path, int64_t user, int64_t group) {
    return hero_disk_own(path, user, group, true);
}

int64_t hero_disk_set_link_owner(const char *path, int64_t user, int64_t group) {
    return hero_disk_own(path, user, group, false);
}

#endif

int64_t hero_disk_facts(const char *path, int64_t *facts, uint64_t count) {
    return hero_disk_facts_of(path, false, facts, count);
}

int64_t hero_disk_facts_through(const char *path, int64_t *facts, uint64_t count) {
    return hero_disk_facts_of(path, true, facts, count);
}

int64_t hero_disk_last_error(void) {
    return hero_disk_kind;
}

int64_t hero_disk_last_os_error(void) {
    return hero_disk_os;
}

/* -- the table's doors (lane b41-errno-files) ------------------------------ */

int64_t hero_disk_last_why(void) {
    return hero_disk_why;
}

int64_t hero_disk_whys(void) {
    return (int64_t)hero_disk_table.count;
}

int64_t hero_disk_why_at(int64_t row) {
    return hero_reason_table_at(&hero_disk_table, row);
}

int64_t hero_disk_why_of(int64_t call, int64_t number) {
    return hero_reason_table_of(&hero_disk_table, call, number);
}

int64_t hero_disk_why_kind(int64_t why, int64_t *call, int64_t *number, int64_t *arises) {
    return hero_reason_kind(hero_reason_table_row(&hero_disk_table, why), call, number, arises);
}

int64_t hero_disk_why_words(int64_t why, int64_t number, void *buffer, uint64_t count) {
    return hero_reason_words(hero_reason_table_row(&hero_disk_table, why), number, buffer, count);
}

/* -- round 3 (M-rebel-library, 2026-11-16) -------------------------------
 *
 * Links made, permission set, the facts `hero_disk_facts` does not give, and
 * a file locked through a stream. Each arm below uses the helpers of its
 * arm above; what is common stands first. The lock is the one door here
 * that takes a handle, and it holds the stream's descriptor through
 * `hero_stream_hold` for as long as it uses it, so a close on another thread
 * never hands the number to another file meanwhile. */

/* Whether `through` is one a door takes, 0 or 1; false with the failure
 * set. */
static bool hero_disk_through_ok(int64_t through) {
    if (through != 0 && through != 1) {
        (void)hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
        return false;
    }
    return true;
}

/* Whether a symbolic link's target is one the door takes: there, 1 to
 * `HERO_DISK_PATH_MOST` bytes; false with `HERO_DISK_INVALID`, the empty
 * target included, which `hero_disk_path_ok` would call not found. */
static bool hero_disk_target_ok(const char *target) {
    if (target == NULL || target[0] == '\0') {
        (void)hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
        return false;
    }
    return hero_disk_path_ok(target);
}

/* The descriptor of the stream `s`, held until `hero_stream_release`, as
 * the stream's number; -1 with this layer's kind where none is held. */
static int64_t hero_disk_held(hero_stream *s) {
    int64_t number = hero_stream_hold(s);

    if (number < 0) {
        int64_t kind = hero_stream_last_error();

        if (kind == HERO_STREAM_NOT_OPEN) {
            return hero_disk_refused(HERO_DISK_WHY_LOCK_CLOSED);
        }
        if (kind == HERO_STREAM_UNSUPPORTED) {
            return hero_disk_refused(HERO_DISK_WHY_LOCK_NO_FILE);
        }
        /* A hold refuses with those two kinds alone (`hero_stream.c`); any
         * other is the stream's, kept with its number and no reason here. */
        hero_disk_fail(HERO_DISK_OTHER, hero_stream_last_os_error());
        return -1;
    }
    return number;
}

#if defined(_WIN32)

#if !defined(SYMBOLIC_LINK_FLAG_DIRECTORY)
#define SYMBOLIC_LINK_FLAG_DIRECTORY 0x1
#endif
#if !defined(SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE)
#define SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE 0x2
#endif

int64_t hero_disk_other_kind(const char *path, int64_t through) {
    wchar_t wide[HERO_DISK_WIDE];
    HANDLE h;
    DWORD type;
    DWORD code;

    hero_disk_clear();
    if (!hero_disk_through_ok(through) || !hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    h = hero_disk_open(wide, FILE_READ_ATTRIBUTES, through == 1);
    if (h == INVALID_HANDLE_VALUE) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    /* `FILE_TYPE_UNKNOWN` is a failure only where the system then names
     * one: the number is cleared first, so a stale one is not read. */
    SetLastError(NO_ERROR);
    type = GetFileType(h);
    code = GetLastError();
    (void)CloseHandle(h);
    if (type == FILE_TYPE_UNKNOWN && code != NO_ERROR) {
        return hero_disk_failed_with(HERO_DISK_CALL_LOOK, (int64_t)code);
    }
    if (type == FILE_TYPE_DISK) {
        return HERO_DISK_OTHER_NONE;
    }
    if (type == FILE_TYPE_PIPE) {
        return HERO_DISK_OTHER_PIPE;
    }
    if (type == FILE_TYPE_CHAR) {
        return HERO_DISK_OTHER_CHARACTER_DEVICE;
    }
    return HERO_DISK_OTHER_UNKNOWN;
}

int64_t hero_disk_made(const char *path, int64_t through, int64_t *made) {
    wchar_t wide[HERO_DISK_WIDE];
    BY_HANDLE_FILE_INFORMATION info;
    HANDLE h;

    hero_disk_clear();
    if (made == NULL) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_through_ok(through) || !hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    h = hero_disk_open(wide, FILE_READ_ATTRIBUTES, through == 1);
    if (h == INVALID_HANDLE_VALUE) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    if (!GetFileInformationByHandle(h, &info)) {
        return hero_disk_failed_closing(HERO_DISK_CALL_LOOK, h);
    }
    (void)CloseHandle(h);
    /* 1601-01-01 exactly is the system's "no time": a volume that keeps
     * none. */
    if (info.ftCreationTime.dwLowDateTime == 0 && info.ftCreationTime.dwHighDateTime == 0) {
        return hero_disk_refused(HERO_DISK_WHY_NO_BIRTH);
    }
    *made = hero_disk_ns_of(info.ftCreationTime);
    return 0;
}

/* Windows names an owner by a security identifier, never by two numbers. */
int64_t hero_disk_owner(const char *path, int64_t through, int64_t *user, int64_t *group) {
    (void)path;
    (void)through;
    hero_disk_clear();
    if (user == NULL || group == NULL) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    return hero_disk_refused(HERO_DISK_WHY_NO_OWNERS);
}

int64_t hero_disk_link(const char *existing, const char *name) {
    wchar_t from[HERO_DISK_WIDE];
    wchar_t to[HERO_DISK_WIDE];
    DWORD attributes;

    hero_disk_clear();
    if (!hero_disk_wide(existing, NULL, from) || !hero_disk_wide(name, NULL, to)) {
        return -1;
    }
    /* The attributes of the name itself, a link's own where it is one. */
    attributes = GetFileAttributesW(from);
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    if ((attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 && (attributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0) {
        return hero_disk_refused(HERO_DISK_WHY_IS_FOLDER);
    }
    if (!CreateHardLinkW(to, from, NULL)) {
        return hero_disk_failed(HERO_DISK_CALL_LINK);
    }
    return 0;
}

/* Whether `target`, as a link at `name` will read it, names a directory
 * now, every link on the way followed: a relative target is read from the
 * folder holding `name`, that folder being `name`'s part up to its last
 * separator, or its drive's `X:` where it names a drive and no folder. Both
 * as they are written: a target's `..` is read behind `name`'s folder, and
 * the form with no limit reads none. */
static bool hero_disk_names_directory(const wchar_t *target, const wchar_t *name) {
    wchar_t probe[2 * HERO_DISK_WRITTEN];
    wchar_t wide[2 * HERO_DISK_WRITTEN + 268];
    BY_HANDLE_FILE_INFORMATION info;
    size_t folder = 0;
    size_t length = wcslen(target);
    bool absolute = target[0] == L'\\' || (target[0] != 0 && target[1] == L':');
    HANDLE h;
    BOOL asked;

    if (!absolute) {
        for (size_t i = 0; name[i] != 0; i += 1) {
            if (name[i] == L'\\' || name[i] == L'/') {
                folder = i + 1;
            }
        }
        if (folder == 0 && name[0] != 0 && name[1] == L':') {
            folder = 2;
        }
    }
    if (folder + length + 1 > sizeof probe / sizeof probe[0]) {
        return false;
    }
    memcpy(probe, name, folder * sizeof(wchar_t));
    memcpy(probe + folder, target, (length + 1) * sizeof(wchar_t));
    if (!hero_path_reach(probe, wide, sizeof wide / sizeof wide[0])) {
        return false;
    }
    h = hero_disk_open(wide, FILE_READ_ATTRIBUTES, true);
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }
    asked = GetFileInformationByHandle(h, &info);
    (void)CloseHandle(h);
    return asked && (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

/* The link itself. Its text is the caller's: a relative target of any length
 * is stored as it is, and so is a whole one Windows takes; a whole one past
 * that was refused 87 as written and is taken behind `\\?\` (measured
 * 2026-12-27, defect 3518), which `hero_disk_link_target` leaves out again. */
static int64_t hero_disk_symlink_made(const wchar_t *text, const char *name, DWORD flags) {
    wchar_t to[HERO_DISK_WIDE];
    wchar_t whole[HERO_DISK_WIDE];
    bool rooted = (text[0] == L'\\' && text[1] == L'\\') || (text[0] != 0 && text[1] == L':' && text[2] == L'\\');

    if (!hero_disk_wide(name, NULL, to)) {
        return -1;
    }
    if (rooted) {
        if (!hero_path_reach(text, whole, HERO_DISK_WIDE)) {
            return hero_disk_failed(HERO_DISK_CALL_SYMLINK);
        }
        text = whole;
    }
    if (!CreateSymbolicLinkW(to, text, flags)) {
        return hero_disk_failed(HERO_DISK_CALL_SYMLINK);
    }
    return 0;
}

int64_t hero_disk_symlink(const char *target, const char *name) {
    wchar_t text[HERO_DISK_WRITTEN];
    wchar_t to[HERO_DISK_WRITTEN];
    DWORD flags = SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE;

    hero_disk_clear();
    if (!hero_disk_target_ok(target) || !hero_disk_written(target, NULL, text) || !hero_disk_written(name, NULL, to)) {
        return -1;
    }
    for (size_t i = 0; text[i] != 0; i += 1) {
        if (text[i] == L'/') {
            text[i] = L'\\';
        }
    }
    if (hero_disk_names_directory(text, to)) {
        flags |= SYMBOLIC_LINK_FLAG_DIRECTORY;
    }
    return hero_disk_symlink_made(text, name, flags);
}

/* The read-only mark of what `path` names, or of the link itself unless
 * `follow`, set from `permission` as `hero_disk_set_permission` says: the
 * attributes read and written through one handle, every time left as it
 * is (a time of 0 in `FILE_BASIC_INFO`). */
static int64_t hero_disk_mark(const char *path, int64_t permission, bool follow) {
    wchar_t wide[HERO_DISK_WIDE];
    FILE_BASIC_INFO basic;
    DWORD wanted;
    HANDLE h;

    hero_disk_clear();
    if (permission < 0 || permission > 07777) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    h = hero_disk_open(wide, FILE_READ_ATTRIBUTES | FILE_WRITE_ATTRIBUTES, follow);
    if (h == INVALID_HANDLE_VALUE) {
        return hero_disk_failed(HERO_DISK_CALL_CHANGE);
    }
    if (!GetFileInformationByHandleEx(h, FileBasicInfo, &basic, sizeof basic)) {
        return hero_disk_failed_closing(HERO_DISK_CALL_CHANGE, h);
    }
    wanted = (permission & 0222) == 0 ? (basic.FileAttributes | FILE_ATTRIBUTE_READONLY)
                                      : (basic.FileAttributes & ~(DWORD)FILE_ATTRIBUTE_READONLY);
    basic.FileAttributes = wanted == 0 ? FILE_ATTRIBUTE_NORMAL : wanted;
    basic.CreationTime.QuadPart = 0;
    basic.LastAccessTime.QuadPart = 0;
    basic.LastWriteTime.QuadPart = 0;
    basic.ChangeTime.QuadPart = 0;
    if (!SetFileInformationByHandle(h, FileBasicInfo, &basic, sizeof basic)) {
        return hero_disk_failed_closing(HERO_DISK_CALL_CHANGE, h);
    }
    (void)CloseHandle(h);
    return 0;
}

int64_t hero_disk_set_permission(const char *path, int64_t permission) {
    return hero_disk_mark(path, permission, true);
}

int64_t hero_disk_set_link_permission(const char *path, int64_t permission) {
    return hero_disk_mark(path, permission, false);
}

int64_t hero_disk_set_link_times(const char *path, int64_t written, int64_t read) {
    wchar_t wide[HERO_DISK_WIDE];
    FILETIME written_at;
    FILETIME read_at;
    HANDLE h;

    hero_disk_clear();
    if (!hero_disk_wide(path, NULL, wide)) {
        return -1;
    }
    if (!hero_disk_filetime(written, &written_at) || !hero_disk_filetime(read, &read_at)) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    h = hero_disk_open(wide, FILE_WRITE_ATTRIBUTES, false);
    if (h == INVALID_HANDLE_VALUE) {
        return hero_disk_failed(HERO_DISK_CALL_CHANGE);
    }
    if (!SetFileTime(h, NULL, &read_at, &written_at)) {
        return hero_disk_failed_closing(HERO_DISK_CALL_CHANGE, h);
    }
    (void)CloseHandle(h);
    return 0;
}

int64_t hero_disk_lock(hero_stream *s, int64_t how, int64_t wait) {
    OVERLAPPED whole;
    DWORD flags = 0;
    DWORD code = 0;
    BOOL locked;
    int64_t number;
    HANDLE h;

    hero_disk_clear();
    if ((how != HERO_DISK_LOCK_SHARED && how != HERO_DISK_LOCK_EXCLUSIVE) || (wait != 0 && wait != 1)) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    number = hero_disk_held(s);
    if (number < 0) {
        return -1;
    }
    h = (HANDLE)(intptr_t)number;
    /* A lock the stream holds is let go first, as POSIX's `flock` does
     * before it gives another kind: a handle's second lock would otherwise
     * stand beside its first, or wait on it for ever. None held is
     * `ERROR_NOT_LOCKED`, which is no failure here. */
    memset(&whole, 0, sizeof whole);
    (void)UnlockFileEx(h, 0, MAXDWORD, MAXDWORD, &whole);
    if (how == HERO_DISK_LOCK_EXCLUSIVE) {
        flags |= LOCKFILE_EXCLUSIVE_LOCK;
    }
    if (wait == 0) {
        flags |= LOCKFILE_FAIL_IMMEDIATELY;
    }
    memset(&whole, 0, sizeof whole);
    locked = LockFileEx(h, flags, 0, MAXDWORD, MAXDWORD, &whole);
    code = locked ? 0 : GetLastError();
    (void)hero_stream_release(s);
    if (!locked) {
        return hero_disk_failed_with(HERO_DISK_CALL_LOCK, (int64_t)code);
    }
    return 0;
}

int64_t hero_disk_unlock(hero_stream *s) {
    OVERLAPPED whole;
    DWORD code = 0;
    BOOL unlocked;
    int64_t number;

    hero_disk_clear();
    number = hero_disk_held(s);
    if (number < 0) {
        return -1;
    }
    memset(&whole, 0, sizeof whole);
    unlocked = UnlockFileEx((HANDLE)(intptr_t)number, 0, MAXDWORD, MAXDWORD, &whole);
    code = unlocked ? 0 : GetLastError();
    (void)hero_stream_release(s);
    if (!unlocked && code != ERROR_NOT_LOCKED) {
        return hero_disk_failed_with(HERO_DISK_CALL_LOCK, (int64_t)code);
    }
    return 0;
}

#else

/* The facts of what `path` names, the link itself unless `through`. */
static int hero_disk_stat_of(const char *path, int64_t through, struct stat *info) {
    return through == 1 ? stat(path, info) : lstat(path, info);
}

int64_t hero_disk_other_kind(const char *path, int64_t through) {
    struct stat info;

    hero_disk_clear();
    if (!hero_disk_through_ok(through) || !hero_disk_path_ok(path)) {
        return -1;
    }
    if (hero_disk_stat_of(path, through, &info) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    if (S_ISREG(info.st_mode) || S_ISDIR(info.st_mode) || S_ISLNK(info.st_mode)) {
        return HERO_DISK_OTHER_NONE;
    }
    if (S_ISFIFO(info.st_mode)) {
        return HERO_DISK_OTHER_PIPE;
    }
    if (S_ISSOCK(info.st_mode)) {
        return HERO_DISK_OTHER_SOCKET;
    }
    if (S_ISCHR(info.st_mode)) {
        return HERO_DISK_OTHER_CHARACTER_DEVICE;
    }
    if (S_ISBLK(info.st_mode)) {
        return HERO_DISK_OTHER_BLOCK_DEVICE;
    }
    return HERO_DISK_OTHER_UNKNOWN;
}

int64_t hero_disk_made(const char *path, int64_t through, int64_t *made) {
    hero_disk_clear();
    if (made == NULL) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_through_ok(through) || !hero_disk_path_ok(path)) {
        return -1;
    }
#if defined(__APPLE__)
    struct stat info;

    if (hero_disk_stat_of(path, through, &info) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    *made = hero_disk_ns((int64_t)info.st_birthtimespec.tv_sec, (int64_t)info.st_birthtimespec.tv_nsec);
    return 0;
#elif defined(__linux__) && defined(SYS_statx) && defined(STATX_BTIME)
    struct statx info;

    memset(&info, 0, sizeof info);
    if (syscall(SYS_statx, AT_FDCWD, path, through == 1 ? 0 : AT_SYMLINK_NOFOLLOW, STATX_BTIME, &info) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    if ((info.stx_mask & STATX_BTIME) == 0) {
        return hero_disk_refused(HERO_DISK_WHY_NO_BIRTH);
    }
    *made = hero_disk_ns((int64_t)info.stx_btime.tv_sec, (int64_t)info.stx_btime.tv_nsec);
    return 0;
#else
    return hero_disk_refused(HERO_DISK_WHY_NO_BIRTH);
#endif
}

int64_t hero_disk_owner(const char *path, int64_t through, int64_t *user, int64_t *group) {
    struct stat info;

    hero_disk_clear();
    if (user == NULL || group == NULL) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_through_ok(through) || !hero_disk_path_ok(path)) {
        return -1;
    }
    if (hero_disk_stat_of(path, through, &info) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    *user = (int64_t)info.st_uid;
    *group = (int64_t)info.st_gid;
    return 0;
}

int64_t hero_disk_link(const char *existing, const char *name) {
    struct stat info;

    hero_disk_clear();
    if (!hero_disk_path_ok(existing) || !hero_disk_path_ok(name)) {
        return -1;
    }
    if (lstat(existing, &info) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    if (S_ISDIR(info.st_mode)) {
        return hero_disk_refused(HERO_DISK_WHY_IS_FOLDER);
    }
    if (linkat(AT_FDCWD, existing, AT_FDCWD, name, 0) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LINK);
    }
    return 0;
}

int64_t hero_disk_symlink(const char *target, const char *name) {
    hero_disk_clear();
    if (!hero_disk_target_ok(target) || !hero_disk_path_ok(name)) {
        return -1;
    }
    if (symlink(target, name) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_SYMLINK);
    }
    return 0;
}

int64_t hero_disk_set_permission(const char *path, int64_t permission) {
    hero_disk_clear();
    if (permission < 0 || permission > 07777) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
    int done;

    do {
        done = chmod(path, (mode_t)permission);
    } while (done != 0 && errno == EINTR);
    if (done != 0) {
        return hero_disk_failed(HERO_DISK_CALL_CHANGE);
    }
    return 0;
}

int64_t hero_disk_set_link_permission(const char *path, int64_t permission) {
    hero_disk_clear();
    if (permission < 0 || permission > 07777) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
    int done;

    do {
        done = fchmodat(AT_FDCWD, path, (mode_t)permission, AT_SYMLINK_NOFOLLOW);
    } while (done != 0 && errno == EINTR);
    if (done != 0) {
        int code = errno;

        /* Linux keeps no bits of a link's own, and says so with
         * `EOPNOTSUPP`, which Darwin numbers apart from `ENOTSUP`: the
         * table's rows. */
        return hero_disk_failed_with(HERO_DISK_CALL_CHANGE, (int64_t)code);
    }
    return 0;
}

int64_t hero_disk_set_link_times(const char *path, int64_t written, int64_t read) {
    struct timespec times[2];

    hero_disk_clear();
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
    times[0] = hero_disk_spec(read);
    times[1] = hero_disk_spec(written);
    if (utimensat(AT_FDCWD, path, times, AT_SYMLINK_NOFOLLOW) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_CHANGE);
    }
    return 0;
}

/* `flock` with `operation`, a signal waited through. 0, or the system's
 * number. */
static int hero_disk_flock(int64_t number, int operation) {
    for (;;) {
        if (flock((int)number, operation) == 0) {
            return 0;
        }
        if (errno != EINTR) {
            return errno;
        }
    }
}

int64_t hero_disk_lock(hero_stream *s, int64_t how, int64_t wait) {
    int operation;
    int64_t number;
    int code;

    hero_disk_clear();
    if ((how != HERO_DISK_LOCK_SHARED && how != HERO_DISK_LOCK_EXCLUSIVE) || (wait != 0 && wait != 1)) {
        return hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
    }
    number = hero_disk_held(s);
    if (number < 0) {
        return -1;
    }
    operation = (how == HERO_DISK_LOCK_EXCLUSIVE ? LOCK_EX : LOCK_SH) | (wait == 0 ? LOCK_NB : 0);
    code = hero_disk_flock(number, operation);
    (void)hero_stream_release(s);
    /* `EWOULDBLOCK`, a lock another program holds, is the table's `HELD`. */
    if (code != 0) {
        return hero_disk_failed_with(HERO_DISK_CALL_LOCK, (int64_t)code);
    }
    return 0;
}

int64_t hero_disk_unlock(hero_stream *s) {
    int64_t number;
    int code;

    hero_disk_clear();
    number = hero_disk_held(s);
    if (number < 0) {
        return -1;
    }
    code = hero_disk_flock(number, LOCK_UN);
    (void)hero_stream_release(s);
    if (code != 0) {
        return hero_disk_failed_with(HERO_DISK_CALL_LOCK, (int64_t)code);
    }
    return 0;
}

#endif

/* -- round 4 (M-rebel-library, the small additions, 2026-11-17) ----------
 *
 * A file put in place for good, `hero_disk_replace` and
 * `hero_disk_sync_folder`, and a file mapped in memory, read and written by
 * copy. The maps are the one handle this member issues, so this round brings
 * what the opening comment says the member had no need of: a table of slots,
 * issued and checked as `hero_net.c`'s sockets are (a slot and a life in one
 * pointer's bits, under this table's own tag, `hero_handle_tag.h`), and a
 * lock over it on both platforms. Still no allocation: the table is static,
 * and a map's memory is the system's own, made by `mmap` or `MapViewOfFile`
 * and given back by `munmap` or `UnmapViewOfFile`.
 *
 * A COPY NEVER HOLDS THE LOCK: a read, a write or a flush marks its slot
 * busy under the lock, copies outside it, and lets the slot go under it
 * again; a close meanwhile marks the slot closing, which no handle then
 * finds, and the last call to let it go unmaps it, so no copy ever reaches
 * memory that is no longer mapped.
 *
 * WINDOWS, UNRUN ON THE MACHINE THIS WAS WRITTEN ON: `MoveFileExW` with
 * `MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH`,
 * `GetFileAttributesW`, `CreateFileW`, `GetFileType`, `GetFileSizeEx`,
 * `CreateFileMappingW`, `MapViewOfFile`, `FlushViewOfFile`,
 * `FlushFileBuffers`, `UnmapViewOfFile`, `CloseHandle`, `GetLastError`,
 * and an SRW lock. */

/* A map's handle: this table's tag, a life and a slot, `HERO_HANDLE_TAG(
 * HERO_HANDLE_TAG_DISK_MAP) | (life << HERO_DISK_MAP_INDEX_BITS) | (index +
 * 1)`, so no handle is NULL and none is another member's. */
_Static_assert(sizeof(void *) == 8 && sizeof(uintptr_t) == 8, "a map's handle carries its slot and its life in 64 bits");
#define HERO_DISK_MAP_INDEX_BITS 13
#define HERO_DISK_MAP_INDEX_MASK ((UINT64_C(1) << HERO_DISK_MAP_INDEX_BITS) - 1)
/* The last life a slot is given, 2^45 - 1: a slot at it is never issued
 * again, which costs a slot and never a wrong handle. */
#define HERO_DISK_MAP_LIFE_MOST HERO_HANDLE_LIFE_MOST(HERO_DISK_MAP_INDEX_BITS)
/* The most maps open at once, which the header names: a process meets the
 * system's own bound on open files sooner on most machines (256 descriptors
 * by default on Darwin), since each map keeps its file open. */
#define HERO_DISK_MAP_SLOTS 4096u
_Static_assert(HERO_DISK_MAP_SLOTS == 4096u, "the row of a full table of maps names 4,096 maps");
_Static_assert(HERO_DISK_MAP_SLOTS <= HERO_DISK_MAP_INDEX_MASK, "an index plus one fits below a handle's life");
_Static_assert((HERO_DISK_MAP_LIFE_MOST << HERO_DISK_MAP_INDEX_BITS) < (UINT64_C(1) << HERO_HANDLE_TAG_SHIFT),
               "a life stays below the tag");

/* The file a map keeps open: for a flush, and on POSIX for the size each
 * copy asks first. */
#if defined(_WIN32)
typedef HANDLE hero_disk_file;
#else
typedef int hero_disk_file;
#endif

typedef struct {
    /* The first mapped byte, NULL for an empty file, which nothing maps. */
    unsigned char *base;
    /* How many bytes are mapped, the file's size when it was opened. */
    uint64_t size;
    /* The life the slot holds or last held, which its handle names. */
    uint64_t life;
    hero_disk_file file;
    /* One of `HERO_DISK_MAP_READ` to `HERO_DISK_MAP_COPY`. */
    int64_t how;
    /* Calls copying through it now. */
    uint32_t busy;
    /* The index plus one of the next slot given back, 0 for none. */
    uint32_t next;
    /* It holds a map the program has not closed. */
    bool held;
    /* The program closed it while a call was copying: the last one unmaps. */
    bool closing;
} hero_disk_map_slot;

static hero_disk_map_slot hero_disk_maps[HERO_DISK_MAP_SLOTS];
/* Every slot at or above it has never held a map. */
static uint32_t hero_disk_maps_fresh;
/* The index plus one of the last slot given back, 0 for none. */
static uint32_t hero_disk_maps_given_back;

#if defined(_WIN32)
static SRWLOCK hero_disk_maps_lock = SRWLOCK_INIT;
#else
static pthread_mutex_t hero_disk_maps_lock = PTHREAD_MUTEX_INITIALIZER;
#endif

static void hero_disk_maps_enter(void) {
#if defined(_WIN32)
    AcquireSRWLockExclusive(&hero_disk_maps_lock);
#else
    (void)pthread_mutex_lock(&hero_disk_maps_lock);
#endif
}

static void hero_disk_maps_leave(void) {
#if defined(_WIN32)
    ReleaseSRWLockExclusive(&hero_disk_maps_lock);
#else
    (void)pthread_mutex_unlock(&hero_disk_maps_lock);
#endif
}

/* What a call copying through a map holds of it, read under the lock. */
typedef struct {
    hero_disk_map_slot *slot;
    unsigned char *base;
    uint64_t size;
    hero_disk_file file;
    int64_t how;
} hero_disk_map_use;

static hero_disk_map *hero_disk_map_handle(uint32_t index, uint64_t life) {
    return (hero_disk_map *)(uintptr_t)(HERO_HANDLE_TAG(HERO_HANDLE_TAG_DISK_MAP) |
                                        (life << HERO_DISK_MAP_INDEX_BITS) | ((uint64_t)index + 1));
}

/* The slot `m` names while it holds the life `m` was issued for and is not
 * closed; NULL for any other value, one of another table's tag before any
 * slot is looked at. Under the lock. */
static hero_disk_map_slot *hero_disk_map_slot_of(hero_disk_map *m) {
    uint64_t value = (uint64_t)(uintptr_t)m;
    uint64_t low = value & HERO_DISK_MAP_INDEX_MASK;
    hero_disk_map_slot *slot;

    if ((value & HERO_HANDLE_TAG_MASK) != HERO_HANDLE_TAG(HERO_HANDLE_TAG_DISK_MAP) || low == 0 ||
        low > hero_disk_maps_fresh) {
        return NULL;
    }
    slot = &hero_disk_maps[low - 1];
    if (!slot->held || slot->closing || slot->life != (value & ~HERO_HANDLE_TAG_MASK) >> HERO_DISK_MAP_INDEX_BITS) {
        return NULL;
    }
    return slot;
}

/* The slot given back, what it held forgotten. Under the lock, with no call
 * copying through it. */
static void hero_disk_map_release(hero_disk_map_slot *slot) {
    slot->held = false;
    slot->closing = false;
    slot->base = NULL;
    slot->size = 0;
    if (slot->life < HERO_DISK_MAP_LIFE_MOST) {
        slot->next = hero_disk_maps_given_back;
        hero_disk_maps_given_back = (uint32_t)(slot - hero_disk_maps) + 1;
    }
}

/* Unmaps `base`, `size` bytes, and closes `file`: 0, or the system's number
 * of the first failure, both done either way. Outside the lock. */
static int64_t hero_disk_map_end(unsigned char *base, uint64_t size, hero_disk_file file);

/* A map just made, given a slot and a new life; unmapped and closed, and
 * NULL with `HERO_DISK_LIMIT`, where every slot holds one. */
static hero_disk_map *hero_disk_map_keep(unsigned char *base, uint64_t size, hero_disk_file file, int64_t how) {
    hero_disk_map *handle = NULL;
    uint32_t index = 0;
    bool room = true;

    hero_disk_maps_enter();
    if (hero_disk_maps_given_back != 0) {
        index = hero_disk_maps_given_back - 1;
        hero_disk_maps_given_back = hero_disk_maps[index].next;
    } else if (hero_disk_maps_fresh < HERO_DISK_MAP_SLOTS) {
        index = hero_disk_maps_fresh;
        hero_disk_maps_fresh += 1;
    } else {
        room = false;
    }
    if (room) {
        hero_disk_map_slot *slot = &hero_disk_maps[index];

        slot->life += 1;
        slot->base = base;
        slot->size = size;
        slot->file = file;
        slot->how = how;
        slot->busy = 0;
        slot->next = 0;
        slot->held = true;
        slot->closing = false;
        handle = hero_disk_map_handle(index, slot->life);
    }
    hero_disk_maps_leave();

    if (!room) {
        (void)hero_disk_map_end(base, size, file);
        (void)hero_disk_refused(HERO_DISK_WHY_MAPS_FULL);
        return NULL;
    }
    hero_disk_clear();
    return handle;
}

/* The slot `m` names, marked busy, what it holds in `use`; false with
 * `HERO_DISK_NOT_OPEN` where it names none. */
static bool hero_disk_map_take(hero_disk_map *m, hero_disk_map_use *use) {
    hero_disk_map_slot *slot;

    hero_disk_maps_enter();
    slot = hero_disk_map_slot_of(m);
    if (slot != NULL) {
        slot->busy += 1;
        use->slot = slot;
        use->base = slot->base;
        use->size = slot->size;
        use->file = slot->file;
        use->how = slot->how;
    }
    hero_disk_maps_leave();

    if (slot == NULL) {
        (void)hero_disk_refused(HERO_DISK_WHY_MAP_CLOSED);
        return false;
    }
    return true;
}

/* A call done with the slot it took; the last call of a slot closed
 * meanwhile unmaps it, its failure no call's to tell. The last failure of
 * the thread is left as the call set it. */
static void hero_disk_map_done(hero_disk_map_use *use) {
    hero_disk_map_slot *slot = use->slot;
    bool last = false;

    hero_disk_maps_enter();
    slot->busy -= 1;
    if (slot->closing && slot->busy == 0) {
        last = true;
        hero_disk_map_release(slot);
    }
    hero_disk_maps_leave();

    if (last) {
        (void)hero_disk_map_end(use->base, use->size, use->file);
    }
}

/* Whether the file under a map is now shorter than `end` bytes, where
 * another program cut it: false where it is not, or where the size could not
 * be asked, which the copy then meets as it would have. */
static bool hero_disk_map_shrunk(hero_disk_file file, uint64_t end);

/* Whether `offset` and `count`, and a buffer behind the count, are a range
 * of the map `use` holds that the file still holds: false with the kind
 * set where not. */
static bool hero_disk_map_range_ok(const hero_disk_map_use *use, int64_t offset, const void *buffer, uint64_t count) {
    if (offset < 0 || (uint64_t)offset > use->size || count > use->size - (uint64_t)offset ||
        (buffer == NULL && count > 0)) {
        (void)hero_disk_refused(HERO_DISK_WHY_MAP_RANGE);
        return false;
    }
    if (count > 0 && hero_disk_map_shrunk(use->file, (uint64_t)offset + count)) {
        (void)hero_disk_refused(HERO_DISK_WHY_SHRUNK);
        return false;
    }
    return true;
}

#if defined(_WIN32)

int64_t hero_disk_replace(const char *from, const char *to) {
    wchar_t source[HERO_DISK_WIDE];
    wchar_t target[HERO_DISK_WIDE];
    DWORD was;
    DWORD there;

    hero_disk_clear();
    if (!hero_disk_wide(from, NULL, source) || !hero_disk_wide(to, NULL, target)) {
        return -1;
    }
    was = GetFileAttributesW(source);
    if (was == INVALID_FILE_ATTRIBUTES) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    if ((was & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        return hero_disk_refused(HERO_DISK_WHY_IS_FOLDER);
    }
    if (wcscmp(source, target) == 0) {
        return 0;
    }
    there = GetFileAttributesW(target);
    if (there != INVALID_FILE_ATTRIBUTES && (there & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        return hero_disk_refused(HERO_DISK_WHY_IS_FOLDER);
    }
    /* No `MOVEFILE_COPY_ALLOWED`: a move between volumes fails and moves
     * nothing, so the step stays one step. */
    if (!MoveFileExW(source, target, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        return hero_disk_failed(HERO_DISK_CALL_RENAME);
    }
    return 0;
}

int64_t hero_disk_sync_folder(const char *path) {
    (void)path;
    hero_disk_clear();
    return hero_disk_refused(HERO_DISK_WHY_NO_FOLDER_SYNC);
}

static int64_t hero_disk_map_end(unsigned char *base, uint64_t size, hero_disk_file file) {
    int64_t code = 0;

    (void)size;
    if (base != NULL && !UnmapViewOfFile(base)) {
        code = (int64_t)GetLastError();
    }
    if (!CloseHandle(file) && code == 0) {
        code = (int64_t)GetLastError();
    }
    return code;
}

/* Windows refuses to cut a file a view maps, so it is never shorter. */
static bool hero_disk_map_shrunk(hero_disk_file file, uint64_t end) {
    (void)file;
    (void)end;
    return false;
}

hero_disk_map *hero_disk_map_open(const char *path, int64_t how) {
    wchar_t wide[HERO_DISK_WIDE];
    LARGE_INTEGER length;
    DWORD attributes;
    DWORD code;
    HANDLE file;
    HANDLE mapping;
    unsigned char *base = NULL;
    uint64_t size;

    hero_disk_clear();
    if (how < HERO_DISK_MAP_READ || how > HERO_DISK_MAP_COPY) {
        (void)hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
        return NULL;
    }
    if (!hero_disk_wide(path, NULL, wide)) {
        return NULL;
    }
    /* `CreateFileW` opens no directory without the backup flag, and refuses
     * one with a number it gives other refusals too, so it is asked first. */
    attributes = GetFileAttributesW(wide);
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        (void)hero_disk_failed(HERO_DISK_CALL_MAP_OPEN);
        return NULL;
    }
    if ((attributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        (void)hero_disk_refused(HERO_DISK_WHY_IS_FOLDER);
        return NULL;
    }
    file = CreateFileW(wide, GENERIC_READ | (how == HERO_DISK_MAP_READ_WRITE ? GENERIC_WRITE : 0), HERO_DISK_SHARE,
                       NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) {
        (void)hero_disk_failed(HERO_DISK_CALL_MAP_OPEN);
        return NULL;
    }
    if (GetFileType(file) != FILE_TYPE_DISK) {
        (void)CloseHandle(file);
        (void)hero_disk_refused(HERO_DISK_WHY_MAP_NOT_FILE);
        return NULL;
    }
    if (!GetFileSizeEx(file, &length) || length.QuadPart < 0) {
        (void)hero_disk_failed_closing(HERO_DISK_CALL_MAP_OPEN, file);
        return NULL;
    }
    size = (uint64_t)length.QuadPart;
    if (size > 0) {
        DWORD protect = how == HERO_DISK_MAP_READ         ? PAGE_READONLY
                        : how == HERO_DISK_MAP_READ_WRITE ? PAGE_READWRITE
                                                          : PAGE_WRITECOPY;
        DWORD view = how == HERO_DISK_MAP_READ         ? FILE_MAP_READ
                     : how == HERO_DISK_MAP_READ_WRITE ? FILE_MAP_WRITE
                                                       : FILE_MAP_COPY;

        mapping = CreateFileMappingW(file, NULL, protect, 0, 0, NULL);
        if (mapping == NULL) {
            (void)hero_disk_failed_closing(HERO_DISK_CALL_MAP_VIEW, file);
            return NULL;
        }
        /* The view keeps the mapping alive, so its handle is closed at once. */
        base = MapViewOfFile(mapping, view, 0, 0, 0);
        code = base == NULL ? GetLastError() : 0;
        (void)CloseHandle(mapping);
        if (base == NULL) {
            (void)CloseHandle(file);
            (void)hero_disk_failed_with(HERO_DISK_CALL_MAP_VIEW, (int64_t)code);
            return NULL;
        }
    }
    return hero_disk_map_keep(base, size, file, how);
}

/* The flush of a READ_WRITE map's `size` bytes from `base`: 0 or the
 * system's number. */
static int64_t hero_disk_map_put(unsigned char *base, uint64_t size, hero_disk_file file) {
    (void)size;
    if (!FlushViewOfFile(base, 0) || !FlushFileBuffers(file)) {
        return (int64_t)GetLastError();
    }
    return 0;
}

#else

int64_t hero_disk_replace(const char *from, const char *to) {
    struct stat source;
    struct stat target;

    hero_disk_clear();
    if (!hero_disk_path_ok(from) || !hero_disk_path_ok(to)) {
        return -1;
    }
    if (lstat(from, &source) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_LOOK);
    }
    if (S_ISDIR(source.st_mode)) {
        return hero_disk_refused(HERO_DISK_WHY_IS_FOLDER);
    }
    /* A link at `to` is replaced itself, whatever it names. */
    if (lstat(to, &target) == 0 && S_ISDIR(target.st_mode)) {
        return hero_disk_refused(HERO_DISK_WHY_IS_FOLDER);
    }
    if (rename(from, to) != 0) {
        return hero_disk_failed(HERO_DISK_CALL_RENAME);
    }
    return 0;
}

/* `F_FULLFSYNC` where the system has it and the volume takes it, else
 * `fsync`, a signal waited through: 0, or the system's number. */
static int hero_disk_full_sync(int fd) {
    int done = -1;

#if defined(F_FULLFSYNC)
    do {
        done = fcntl(fd, F_FULLFSYNC);
    } while (done < 0 && errno == EINTR);
#endif
    if (done < 0) {
        do {
            done = fsync(fd);
        } while (done < 0 && errno == EINTR);
    }
    return done < 0 ? errno : 0;
}

int64_t hero_disk_sync_folder(const char *path) {
    int fd;
    int code;

    hero_disk_clear();
    if (!hero_disk_path_ok(path)) {
        return -1;
    }
    do {
        fd = open(path, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    } while (fd < 0 && errno == EINTR);
    if (fd < 0) {
        return hero_disk_failed(HERO_DISK_CALL_SYNC_FOLDER);
    }
    code = hero_disk_full_sync(fd);
    (void)close(fd);
    if (code != 0) {
        return hero_disk_failed_with(HERO_DISK_CALL_SYNC_FOLDER, (int64_t)code);
    }
    return 0;
}

static int64_t hero_disk_map_end(unsigned char *base, uint64_t size, hero_disk_file file) {
    int64_t code = 0;

    if (base != NULL && munmap(base, (size_t)size) != 0) {
        code = (int64_t)errno;
    }
    /* A close interrupted has closed the descriptor all the same on Darwin
     * and Linux, so it is never asked twice. */
    if (close(file) != 0 && code == 0 && errno != EINTR) {
        code = (int64_t)errno;
    }
    return code;
}

static bool hero_disk_map_shrunk(hero_disk_file file, uint64_t end) {
    struct stat info;

    if (fstat(file, &info) != 0 || info.st_size < 0) {
        return false;
    }
    return (uint64_t)info.st_size < end;
}

hero_disk_map *hero_disk_map_open(const char *path, int64_t how) {
    struct stat info;
    unsigned char *base = NULL;
    uint64_t size;
    int code;
    int fd;

    hero_disk_clear();
    if (how < HERO_DISK_MAP_READ || how > HERO_DISK_MAP_COPY) {
        (void)hero_disk_refused(HERO_DISK_WHY_ARGUMENT);
        return NULL;
    }
    if (!hero_disk_path_ok(path)) {
        return NULL;
    }
    /* `O_NONBLOCK`, so a named pipe at the path is opened at once and then
     * refused, never waited on for a writer; a file it changes nothing of. */
    do {
        fd = open(path, (how == HERO_DISK_MAP_READ_WRITE ? O_RDWR : O_RDONLY) | O_CLOEXEC | O_NOCTTY | O_NONBLOCK);
    } while (fd < 0 && errno == EINTR);
    if (fd < 0) {
        (void)hero_disk_failed(HERO_DISK_CALL_MAP_OPEN);
        return NULL;
    }
    if (fstat(fd, &info) != 0) {
        code = errno;
        (void)close(fd);
        (void)hero_disk_failed_with(HERO_DISK_CALL_MAP_OPEN, (int64_t)code);
        return NULL;
    }
    if (!S_ISREG(info.st_mode) || info.st_size < 0) {
        (void)close(fd);
        (void)hero_disk_refused(S_ISDIR(info.st_mode) ? HERO_DISK_WHY_IS_FOLDER : HERO_DISK_WHY_MAP_NOT_FILE);
        return NULL;
    }
    size = (uint64_t)info.st_size;
    if (size > 0) {
        void *made = mmap(NULL, (size_t)size, PROT_READ | (how == HERO_DISK_MAP_READ ? 0 : PROT_WRITE),
                          how == HERO_DISK_MAP_COPY ? MAP_PRIVATE : MAP_SHARED, fd, 0);

        if (made == MAP_FAILED) {
            code = errno;
            (void)close(fd);
            /* A volume that maps no file says so with `ENODEV`, the
             * table's `NO_MAPPING`. */
            (void)hero_disk_failed_with(HERO_DISK_CALL_MAP_VIEW, (int64_t)code);
            return NULL;
        }
        base = made;
    }
    return hero_disk_map_keep(base, size, fd, how);
}

static int64_t hero_disk_map_put(unsigned char *base, uint64_t size, hero_disk_file file) {
    int code;

    if (msync(base, (size_t)size, MS_SYNC) != 0) {
        return (int64_t)errno;
    }
    code = hero_disk_full_sync(file);
    return (int64_t)code;
}

#endif

int64_t hero_disk_map_size(hero_disk_map *m) {
    hero_disk_map_slot *slot;
    int64_t size = -1;

    hero_disk_maps_enter();
    slot = hero_disk_map_slot_of(m);
    if (slot != NULL) {
        size = (int64_t)slot->size;
    }
    hero_disk_maps_leave();

    if (slot == NULL) {
        (void)hero_disk_refused(HERO_DISK_WHY_MAP_CLOSED);
        return -1;
    }
    hero_disk_clear();
    return size;
}

int64_t hero_disk_map_read(hero_disk_map *m, int64_t offset, void *buffer, uint64_t count) {
    hero_disk_map_use use;

    hero_disk_clear();
    if (!hero_disk_map_take(m, &use)) {
        return -1;
    }
    if (!hero_disk_map_range_ok(&use, offset, buffer, count)) {
        hero_disk_map_done(&use);
        return -1;
    }
    if (count > 0) {
        memcpy(buffer, use.base + offset, (size_t)count);
    }
    hero_disk_map_done(&use);
    return (int64_t)count;
}

int64_t hero_disk_map_write(hero_disk_map *m, int64_t offset, const void *data, uint64_t count) {
    hero_disk_map_use use;

    hero_disk_clear();
    if (!hero_disk_map_take(m, &use)) {
        return -1;
    }
    if (use.how == HERO_DISK_MAP_READ) {
        hero_disk_map_done(&use);
        (void)hero_disk_refused(HERO_DISK_WHY_MAP_READ_ONLY);
        return -1;
    }
    if (!hero_disk_map_range_ok(&use, offset, data, count)) {
        hero_disk_map_done(&use);
        return -1;
    }
    if (count > 0) {
        memcpy(use.base + offset, data, (size_t)count);
    }
    hero_disk_map_done(&use);
    return (int64_t)count;
}

int64_t hero_disk_map_flush(hero_disk_map *m) {
    hero_disk_map_use use;
    int64_t code = 0;

    hero_disk_clear();
    if (!hero_disk_map_take(m, &use)) {
        return -1;
    }
    if (use.how == HERO_DISK_MAP_READ_WRITE && use.size > 0) {
        code = hero_disk_map_put(use.base, use.size, use.file);
    }
    hero_disk_map_done(&use);
    if (code != 0) {
        return hero_disk_failed_with(HERO_DISK_CALL_MAP_FLUSH, code);
    }
    return 0;
}

int64_t hero_disk_map_close(hero_disk_map *m) {
    hero_disk_map_slot *slot;
    unsigned char *base = NULL;
    uint64_t size = 0;
    hero_disk_file file;
    bool last = false;
    int64_t code = 0;

    memset(&file, 0, sizeof file);
    hero_disk_maps_enter();
    slot = hero_disk_map_slot_of(m);
    if (slot != NULL) {
        slot->closing = true;
        if (slot->busy == 0) {
            last = true;
            base = slot->base;
            size = slot->size;
            file = slot->file;
            hero_disk_map_release(slot);
        }
    }
    hero_disk_maps_leave();

    if (slot == NULL) {
        (void)hero_disk_refused(HERO_DISK_WHY_MAP_CLOSED);
        return -1;
    }
    hero_disk_clear();
    if (last) {
        code = hero_disk_map_end(base, size, file);
    }
    if (code != 0) {
        return hero_disk_failed_with(HERO_DISK_CALL_MAP_CLOSE, code);
    }
    return 0;
}
