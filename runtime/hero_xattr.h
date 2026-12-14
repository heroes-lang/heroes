/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_xattr.h — the platform layer's extended attributes (M-rebel-library,
 * gap G07; spec § 13): the named values a file or a folder carries beside its
 * bytes, listed, read, written and removed, so a backup keeps a macOS file's
 * tags and quarantine, a Linux file's SELinux label, and what a program
 * stored beside a file of its own.
 *
 * On Darwin and Linux an attribute is the system's own (`getxattr`,
 * `setxattr`, `listxattr`, `removexattr`); a Linux name carries its
 * namespace, `user.`, `security.`, `trusted.` or `system.`, and Darwin's has
 * none (`com.apple.quarantine`). On Windows an attribute is a named data
 * stream of NTFS, the file's own `file:name` (`FindFirstStreamW`'s kind):
 * its name is the stream's, compared without regard to case, and its value
 * the stream's bytes; `Zone.Identifier` is Windows' quarantine.
 *
 * A HEADER OF THE PLATFORM LAYER, AND NOT OF THE RUNTIME, as `hero_procs.h`
 * is: its functions are defined in `platform/hero_xattr.c`, a member of the
 * archive on every program's link line, which the linker takes only into a
 * program that calls one; a group binds them by naming this header,
 * `extern "hero_xattr.h"`, with no `link` word and no flag.
 *
 * NO CONDITIONAL BUT THE GUARD (held by the net's `runtime` suite): every
 * platform's arm of the member is compiled against these prototypes.
 *
 * EVERY FAILURE IS A VALUE, NEVER A FAULT: a function answers -1 and
 * `hero_xattr_last_error()` then names the kind.
 *
 * NOTHING IS KEPT BETWEEN CALLS but the last error, which is per thread. A
 * path and a name are UTF-8 on Windows, any bytes but zero on POSIX.
 */

#ifndef HERO_XATTR_H
#define HERO_XATTR_H

#include <stdint.h>

/* The kinds of failure, the same numbers on every platform, and the numbers
 * `hero_disk.h` gives the kinds of the same names. */
#define HERO_XATTR_OK 0
/* A name the system takes no such: empty, too long, or on Windows holding
 * `:`, `\` or `/`; or a count with no buffer behind it. */
#define HERO_XATTR_INVALID 1
/* The path names nothing. */
#define HERO_XATTR_NOT_FOUND 3
/* The attribute is there, and the write was asked only of one that is not. */
#define HERO_XATTR_EXISTS 4
/* The system refuses this to the program: the file's permission, a
 * namespace this user may not write (Linux's `trusted.`, `user.` on a link),
 * a name Darwin keeps for itself. */
#define HERO_XATTR_DENIED 5
/* A part of the path on its way is not a folder. */
#define HERO_XATTR_NOT_A_DIRECTORY 6
/* The system has no room for it: no memory, no space on the volume, or the
 * user's quota spent. */
#define HERO_XATTR_LIMIT 10
/* The volume keeps no such attribute (a file system with none, a Linux
 * namespace it does not keep, a Windows volume with no named streams), or
 * the system has none: a POSIX system neither Darwin nor Linux. */
#define HERO_XATTR_UNSUPPORTED 11
#define HERO_XATTR_OTHER 12
/* On Windows, a path or a name that is not UTF-8. */
#define HERO_XATTR_NOT_TEXT 13
/* The path is there and holds no attribute of that name. */
#define HERO_XATTR_ABSENT 16
/* The value is larger than the system or the volume keeps for one
 * attribute (Linux takes 65,536 bytes at most, on every volume). */
#define HERO_XATTR_TOO_LARGE 17

/* What `hero_xattr_write` does where the attribute is there, or not. */
#define HERO_XATTR_EITHER 0
/* Only where it is not there yet; `HERO_XATTR_EXISTS` where it is. */
#define HERO_XATTR_ONLY_NEW 1
/* Only where it is there already; `HERO_XATTR_ABSENT` where it is not. */
#define HERO_XATTR_ONLY_EXISTING 2

/* Every function that names a path follows a link at its end where `follow`
 * is not 0, and works on the link itself where it is 0 (Darwin's
 * `XATTR_NOFOLLOW`, Linux's `l` calls, Windows' `FILE_FLAG_OPEN_REPARSE_POINT`).
 * Linux keeps no `user.` attribute on a link, so writing one there is
 * `HERO_XATTR_DENIED`, and reading or removing one `HERO_XATTR_ABSENT`, as on
 * a pipe, a socket or a device, which keep none either.
 *
 * THE FILL FORM, as `hero_sys.h` says it, for the two that answer bytes: up
 * to `count` bytes are written into `buffer`, and the answer is how many
 * bytes the WHOLE answer has; where that is above `count` the buffer was too
 * short, what it holds is not the answer, and the caller asks again with at
 * least that many (a count of 0 only measures, and `buffer` may then be
 * NULL). One call is one reading: an attribute may change between two. */

/* The names of `path`'s attributes, each followed by one zero byte, in the
 * order the system lists them. A Linux name this user may not read (a
 * `trusted.` one, for a user who is not root) is not listed; on Windows the
 * file's unnamed stream, its bytes, is not an attribute and is not listed. */
int64_t hero_xattr_names(const char *path, int64_t follow, void *buffer, uint64_t count);

/* The value of `path`'s attribute `name`, its bytes, which may be none. */
int64_t hero_xattr_read(const char *path, const char *name, int64_t follow, void *buffer, uint64_t count);

/* `size` bytes of `value` as `path`'s attribute `name`, whole: on Darwin and
 * Linux the system writes it at once or not at all; on Windows the stream is
 * written and then cut to `size`, so a failure part way may leave it short.
 * The file's write time stays as it was on every platform, as Darwin's and
 * Linux's attributes leave it (defect 3304). `mode` is `HERO_XATTR_EITHER`,
 * `HERO_XATTR_ONLY_NEW` or `HERO_XATTR_ONLY_EXISTING`. 0, or -1. */
int64_t hero_xattr_write(const char *path, const char *name, const void *value, uint64_t size, int64_t follow,
                         int64_t mode);

/* `path`'s attribute `name` removed; `HERO_XATTR_ABSENT` where it has none of
 * that name. 0, or -1. */
int64_t hero_xattr_remove(const char *path, const char *name, int64_t follow);

/* The kind of the last call's failure on this thread, `HERO_XATTR_OK` after a
 * call that did not fail, and the platform's own number for it (0 where the
 * layer itself refused): `errno` on POSIX, `GetLastError` on Windows. */
int64_t hero_xattr_last_error(void);
int64_t hero_xattr_last_os_error(void);

/* WHY A CALL FAILED, ONE TABLE (lane b41-errno-files, 2026-12-04). Every
 * reason a call of this member fails for, the system's and the layer's own,
 * is a row of one table in `platform/hero_xattr.c`: its reason (`HERO_XATTR_WHY_*`,
 * the same number on every platform), the call it is met at
 * (`HERO_XATTR_CALL_*`, 0 for a row every call shares), the system's number,
 * its kind, whether a call can meet it, and its words, which name the cause
 * where the package's own words name what was asked. Until then a number's
 * kind was a `switch` and a kind's words one sentence of `fs/xattr`, so a path
 * whose links loop read *the system refused it, its number 62*, a name or a
 * path too long alike, and an attribute Darwin keeps off a device a refusal of
 * *the file's permission*. The shape and
 * its reading are `platform/hero_layer_reasons.h`'s, `hero_stream.h`'s doors'
 * twins. */

/* The calls a row is met at. */
#define HERO_XATTR_CALL_LAYER 1
#define HERO_XATTR_CALL_NAMES 2
#define HERO_XATTR_CALL_READ 3
#define HERO_XATTR_CALL_WRITE 4
#define HERO_XATTR_CALL_REMOVE 5
#define HERO_XATTR_CALL_OPEN 6
#define HERO_XATTR_CALL_VOLUME 7
#define HERO_XATTR_CALL_STREAM 8

/* The reasons. Each says, in its row's words, the cause. */
#define HERO_XATTR_WHY_ARGUMENT 1
#define HERO_XATTR_WHY_EMPTY 2
#define HERO_XATTR_WHY_RETRIES 3
#define HERO_XATTR_WHY_VALUE_ROOM 4
#define HERO_XATTR_WHY_NAME_ROOM 5
#define HERO_XATTR_WHY_NONE_KEPT 6
#define HERO_XATTR_WHY_BAD_STREAM_NAME 7
#define HERO_XATTR_WHY_LAYER_MEMORY 8
#define HERO_XATTR_WHY_NOT_TEXT 9
#define HERO_XATTR_WHY_NO_STREAMS 10
#define HERO_XATTR_WHY_LISTING_ROOM 11
#define HERO_XATTR_WHY_NO_SYSTEM 12
#define HERO_XATTR_WHY_NOTHING 13
#define HERO_XATTR_WHY_THROUGH_FILE 14
#define HERO_XATTR_WHY_NAME_LONG 15
#define HERO_XATTR_WHY_LOOPS 16
#define HERO_XATTR_WHY_DENIED 17
#define HERO_XATTR_WHY_REFUSED_HERE 18
#define HERO_XATTR_WHY_READ_ONLY 19
#define HERO_XATTR_WHY_NO_SPACE 20
#define HERO_XATTR_WHY_QUOTA 21
#define HERO_XATTR_WHY_NO_MEMORY 22
#define HERO_XATTR_WHY_NO_DESCRIPTOR 23
#define HERO_XATTR_WHY_IO 24
#define HERO_XATTR_WHY_NO_ATTRIBUTES 25
#define HERO_XATTR_WHY_BAD_NAMESPACE 26
#define HERO_XATTR_WHY_ABSENT 27
#define HERO_XATTR_WHY_EXISTS 28
#define HERO_XATTR_WHY_SIZE_REFUSED 29
#define HERO_XATTR_WHY_TOO_LARGE 30
#define HERO_XATTR_WHY_NAME_PAST 31
#define HERO_XATTR_WHY_VALUE_UNREAD 32
#define HERO_XATTR_WHY_LIST_TOO_LONG 33
#define HERO_XATTR_WHY_FILES_ONLY 34
#define HERO_XATTR_WHY_NOT_UTF8 35
#define HERO_XATTR_WHY_REFUSED_ARGUMENT 36
#define HERO_XATTR_WHY_FAULT 37
#define HERO_XATTR_WHY_NOT_CAPABLE 38
#define HERO_XATTR_WHY_BAD_DESCRIPTOR 39
#define HERO_XATTR_WHY_LARGER 40
#define HERO_XATTR_WHY_BAD_NAME 41
#define HERO_XATTR_WHY_NOT_A_FOLDER 42
#define HERO_XATTR_WHY_SHARED 43
#define HERO_XATTR_WHY_LOCKED 44
#define HERO_XATTR_WHY_PRIVILEGE 45
#define HERO_XATTR_WHY_PAGE_QUOTA 46
#define HERO_XATTR_WHY_ABORTED 47
#define HERO_XATTR_WHY_REFUSED 48
#define HERO_XATTR_WHY_ROOM_SHORT 49
/* Linux's alone (defect 3126): a write's value past the kernel's 65,536
 * bytes, or past the room a volume has left for a file's attributes. */
#define HERO_XATTR_WHY_VALUE_PAST 50
#define HERO_XATTR_WHY_ATTRIBUTES_FULL 51

/* The reason of the last call's failure on this thread, a `HERO_XATTR_WHY_*`;
 * 0 after a call that did not fail. */
int64_t hero_xattr_last_why(void);

/* How many rows the table holds on this platform, each a reason of its own,
 * and the reason at row `row`, from 0; 0 for a row past them. */
int64_t hero_xattr_whys(void);
int64_t hero_xattr_why_at(int64_t row);

/* The reason this member gives the platform's number `number` at the call
 * `call` (`HERO_XATTR_CALL_*`, or 0 for every call), where nothing more is
 * asked: a reason the member finds itself is never this answer. The call's
 * last row, or every call's, for a number no row holds; 0 for none. */
int64_t hero_xattr_why_of(int64_t call, int64_t number);

/* The kind of the reason `why` on this platform, and its call, its number
 * (the system's; `INT64_MIN` where the row is a call's last, for every
 * number, and `INT64_MIN + 1`, which no number is, where the member names the
 * reason itself, its own refusal or one it tells by asking again;
 * `hero_layer_reasons.h`) and 1 or 0 for whether a call can meet it, each
 * set where its pointer is not NULL; -1 and nothing set where this platform
 * holds no row for it. */
int64_t hero_xattr_why_kind(int64_t why, int64_t *call, int64_t *number, int64_t *arises);

/* The words of the reason `why`, the platform's number `number` in them,
 * into `buffer`, with no zero after them: their length in bytes, an answer
 * greater than `count` saying the buffer was short, which then holds nothing;
 * -1 where this platform holds no row for `why`. */
int64_t hero_xattr_why_words(int64_t why, int64_t number, void *buffer, uint64_t count);

#endif
