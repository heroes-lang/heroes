/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_acl.c — the platform layer's access control lists, one
 * member of the archive the compiler puts on every program's link line
 * (M-rebel-library, gap G06). Its header, `hero_acl.h`, says what a list
 * holds and in which form; this file says how each platform reads and
 * writes one.
 *
 * ITS OWN HEADER FIRST (held by the net's `runtime` suite), so an arm that
 * defines another signature than the header's is `conflicting types` where
 * it is compiled.
 *
 * NOTHING SURVIVES BETWEEN CALLS BUT THE LAST ERROR, which is per thread. What
 * one call needs (the entries parsed, a Linux list's bytes, a Windows ACL)
 * it takes through `parts/alloc.c`, the single allocation point (the net's
 * `runtime` suite, rule 1), and gives back before it returns.
 *
 * A LIST IS JUDGED WHOLE BEFORE ANYTHING IS WRITTEN: every entry is parsed
 * and every entry the system cannot hold refused, by its place, before the
 * system is asked, so a refused list never leaves half of itself behind.
 */

#include "hero_acl.h"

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
#include <aclapi.h>
#include <sddl.h>
#include <wchar.h>
#if defined(_MSC_VER)
#pragma comment(lib, "advapi32.lib")
#endif
#else
#include <errno.h>
#include <limits.h>
#if defined(__APPLE__) || defined(__linux__)
#include <grp.h>
#include <pwd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#endif
#if defined(__APPLE__)
#include <membership.h>
#include <sys/acl.h>
#include <uuid/uuid.h>
#endif
#if defined(__linux__)
#include <sys/xattr.h>
#endif
#endif

static _Thread_local int64_t hero_acl_kind;
static _Thread_local int64_t hero_acl_os;
static _Thread_local int64_t hero_acl_reason;
/* The reason of the last failure, a row of `hero_acl_reasons` below, 0 for
 * none and for an entry a list cannot hold (lane b41-errno-files). */
static _Thread_local int64_t hero_acl_why;

/* -- why a call failed: the one table -------------------------------------- */

/* **EVERY REASON A CALL OF THIS MEMBER FAILS FOR, ITS KIND AND ITS WORDS, IN
 * ONE TABLE** (lane b41-errno-files, 2026-12-04), but an entry a list cannot
 * hold, which keeps its own reason (`hero_acl_cannot`) and its place. Until
 * then a number found its kind in a `switch` and `fs/acl` gave a kind one
 * sentence, so a path too long read *the system takes no such list*, a read
 * refused or a folder on the way that may not be searched *only the owner,
 * or a user the list lets, changes a list*, a read-only volume and an
 * immutable file the same, a loop and an input or output error *the system
 * refused it*, a list changed on eight readings a refusal of the system's, a
 * name asked as the other kind or a directory of users that could not be
 * asked *the system knows no such name*, and Linux's lookup dropped the
 * system's number. Here each row is one reason, the shape and its reading
 * `hero_layer_reasons.h`'s.
 *
 * THE SOURCES, READ 2026-12-04 (`logs/b41/errno-files/research-acl.md`):
 * Darwin's acl_get_file(3), acl_set_file(3), the list's working calls, stat(2)
 * and mbr_uuid_to_id(3) of the macOS 27.2.1 SDK; Linux's getxattr(2),
 * setxattr(2), removexattr(2), stat(2), chmod(2), getpwnam(3) and getgrnam(3)
 * of man-pages 6.9.1 in the image, and libacl's acl_set_file(3) for the
 * kernel's refusals of a list; on Windows the codes the arm classed until then
 * and those Microsoft's pages of its calls name, unrun. */
#define HERO_ACL_ROW(why, call, number, kind, arises, words)                                                          \
    { HERO_ACL_WHY_##why, HERO_ACL_CALL_##call, HERO_ACL_##kind, arises, (int64_t)(number), HERO_REASON_NONE, words }
#define HERO_ACL_EVERY(why, number, kind, arises, words)                                                              \
    { HERO_ACL_WHY_##why, HERO_REASON_EVERY, HERO_ACL_##kind, arises, (int64_t)(number), HERO_REASON_NONE, words }
#define HERO_ACL_TOLD(why, kind, words)                                                                               \
    { HERO_ACL_WHY_##why, HERO_ACL_CALL_LAYER, HERO_ACL_##kind, true, HERO_REASON_NONE, HERO_REASON_NONE, words }
#define HERO_ACL_ALSO(call, number, why) { HERO_ACL_CALL_##call, (int64_t)(number), HERO_ACL_WHY_##why }
#define HERO_ACL_ALSO_EVERY(number, why) { HERO_REASON_EVERY, (int64_t)(number), HERO_ACL_WHY_##why }

/* The bounds the layer's own rows name in their words, which the code reads:
 * the readings of a Linux list that changes under them, the bytes of a
 * Windows list; and the room a name is read into on Linux. */
#define HERO_ACL_TRIES_ROOM 8
#define HERO_ACL_WINDOWS_ROOM 65532u
_Static_assert(HERO_ACL_TRIES_ROOM == 8 && HERO_ACL_WINDOWS_ROOM == 65532u,
               "the rows of a list read too often and of a Windows list too large name 8 readings and 65,532 bytes");
#define HERO_ACL_SCRATCH_ROOM 16384

static const hero_reason hero_acl_reasons[] = {
    /* The layer's own refusals, before or without the system. */
    HERO_ACL_TOLD(FORM, INVALID,
                  "the list handed is not in the form this layer reads: a field with no zero byte after it, a number "
                  "that is not one, or whom an entry names out of range"),
    HERO_ACL_TOLD(EMPTY, INVALID, "the path is empty, and names nothing"),
    HERO_ACL_TOLD(ARGUMENT, INVALID, "the layer refuses the argument: an empty name, or a count with no buffer"),
    HERO_ACL_TOLD(LAYER_MEMORY, LIMIT, "this layer had no memory left for the list"),
    HERO_ACL_TOLD(WRONG_KIND, UNKNOWN,
                  "the system knows the name, as a user where a group was asked, or as a group where a user was"),
#if defined(__APPLE__)
    HERO_ACL_TOLD(BAD_ID, INVALID, "an entry's id is none this system reads as one: Darwin's is a UUID of 36 characters"),
#elif defined(__linux__)
    HERO_ACL_TOLD(BAD_ID, INVALID,
                  "an entry's id is none this system reads as one: Linux's is a number below 4,294,967,295"),
    HERO_ACL_TOLD(NO_OWNER_ENTRY, INVALID,
                  "the list holds no entry at all for the file's owner, its owning group or everyone else, which a "
                  "Linux list must"),
    HERO_ACL_TOLD(RETRIES, OTHER, "the list changed size on each of 8 readings, and was not read whole"),
    HERO_ACL_TOLD(KERNEL_FORM, OTHER,
                  "the list the system answered is not in the form its kernel writes, version 2 and six kinds of entry"),
    /* getpwnam(3): *0 or ENOENT or ESRCH or EBADF or EPERM or ...*, the name
     * not found. */
    HERO_ACL_TOLD(UNKNOWN_NAME, UNKNOWN, "the system knows no such name"),
#endif
#if defined(_WIN32)
    HERO_ACL_TOLD(NOT_TEXT, NOT_TEXT, "the path or the name is no UTF-8 text, which Windows needs to read it"),
    HERO_ACL_TOLD(ACL_ROOM, LIMIT, "the list is larger than the 65,532 bytes a Windows list holds"),
    HERO_ACL_TOLD(SID_TEXT, OTHER, "the text of a SID the system wrote is longer than the 255 bytes this layer answers"),

    /* What Windows answers, unrun. */
    HERO_ACL_EVERY(NOTHING, ERROR_FILE_NOT_FOUND, NOT_FOUND, true, "nothing is there, or a link on the path names nothing"),
    HERO_ACL_EVERY(NOT_A_FOLDER, ERROR_DIRECTORY, NOT_A_DIRECTORY, true,
                   "a part of the path is no folder Windows takes as one (system error {number})"),
    HERO_ACL_EVERY(PATH_LONG, ERROR_FILENAME_EXCED_RANGE, INVALID, true,
                   "the path, or a name in it, is longer than Windows takes (system error {number})"),
    HERO_ACL_EVERY(BAD_NAME, ERROR_INVALID_NAME, INVALID, true,
                   "the path holds a name, or a character, Windows does not take (system error {number})"),
    HERO_ACL_EVERY(DENIED, ERROR_ACCESS_DENIED, DENIED, true,
                   "this user may not do it: the list keeps its reading or its change from this user, or the file is "
                   "being removed (system error {number})"),
    HERO_ACL_EVERY(READ_ONLY, ERROR_WRITE_PROTECT, DENIED, true,
                   "the volume the file stands on is protected from writing (system error {number})"),
    HERO_ACL_EVERY(PRIVILEGE, ERROR_PRIVILEGE_NOT_HELD, DENIED, true, "this user holds no right to do it (system error {number})"),
    HERO_ACL_EVERY(SHARED, ERROR_SHARING_VIOLATION, OTHER, true,
                   "another program holds the file open in a way that keeps this out (system error {number})"),
    HERO_ACL_EVERY(NO_MEMORY, ERROR_NOT_ENOUGH_MEMORY, LIMIT, true, "the system had no memory left for it (system error {number})"),
    HERO_ACL_EVERY(NO_DESCRIPTOR, ERROR_TOO_MANY_OPEN_FILES, LIMIT, true,
                   "this program holds as many handles as it may open, and the call needed one more (system error "
                   "{number})"),
    HERO_ACL_EVERY(NO_SPACE, ERROR_DISK_FULL, LIMIT, true, HERO_REASON_WORDS_NO_SPACE),
    HERO_ACL_EVERY(NO_LISTS, ERROR_NOT_SUPPORTED, UNSUPPORTED, true, "the volume keeps no access list (system error {number})"),
    HERO_ACL_ROW(BAD_ID, BUILD, ERROR_INVALID_SID, INVALID, true,
                 "an entry's id is none this system reads as one, a SID's text (system error {number})"),
    HERO_ACL_ROW(LIST_REFUSED, BUILD, ERROR_INVALID_ACL, INVALID, true,
                 "the system refused the list as this layer built it (system error {number})"),
    HERO_ACL_ROW(UNKNOWN_NAME, ID, ERROR_NONE_MAPPED, UNKNOWN, true, "the system knows no such name"),
    HERO_ACL_EVERY(REFUSED_ARGUMENT, ERROR_INVALID_PARAMETER, INVALID, true,
                   "the system refused an argument handed to it (system error {number})"),
    HERO_ACL_EVERY(REFUSED, HERO_REASON_ANY, OTHER, true, HERO_REASON_WORDS_REFUSED),
#elif defined(__APPLE__) || defined(__linux__)
    /* A path, whichever call met it. */
    HERO_ACL_EVERY(NOTHING, ENOENT, NOT_FOUND, true, "nothing is there, or a link on the path names nothing"),
    HERO_ACL_EVERY(THROUGH_FILE, ENOTDIR, NOT_A_DIRECTORY, true, "a part of the path is not a folder"),
    HERO_ACL_EVERY(PATH_LONG, ENAMETOOLONG, INVALID, true, HERO_REASON_WORDS_PATH_LONG),
    HERO_ACL_EVERY(LOOPS, ELOOP, INVALID, true, HERO_REASON_WORDS_PATH_LOOPS),
    HERO_ACL_EVERY(DENIED, EACCES, DENIED, true,
                   "this user may not do it: a folder on the path's way may not be searched, or the list keeps its "
                   "reading or its change from this user (system error {number})"),
    HERO_ACL_EVERY(READ_ONLY, EROFS, DENIED, true, HERO_REASON_WORDS_READ_ONLY),
    HERO_ACL_EVERY(REFUSED_HERE, EPERM, DENIED, true,
                   "the system refuses it to this program: only the file's owner changes its list, or the file is "
                   "marked immutable or append-only (system error {number})"),
#if defined(__APPLE__)
    /* acl_create_entry(3) past `ACL_MAX_ENTRIES`, 128: which number, unrun. */
    HERO_ACL_EVERY(NO_MEMORY, ENOMEM, LIMIT, true,
                   "the system had no memory left for it, or the list is past the 128 entries Darwin's lists hold "
                   "(system error {number})"),
#else
    HERO_ACL_EVERY(NO_MEMORY, ENOMEM, LIMIT, true, "the system had no memory left for it (system error {number})"),
#endif
    HERO_ACL_EVERY(NO_SPACE, ENOSPC, LIMIT, true, HERO_REASON_WORDS_NO_SPACE),
    HERO_ACL_EVERY(QUOTA, EDQUOT, LIMIT, true, HERO_REASON_WORDS_QUOTA),
    HERO_ACL_EVERY(IO, EIO, OTHER, true,
                   "an input or output error: the volume could not be read or written (system error {number})"),
    HERO_ACL_EVERY(NO_LISTS, ENOTSUP, UNSUPPORTED, true,
                   "the volume keeps no access list, or keeps none on a link itself (system error {number})"),
    /* EINVAL, by the call. */
    HERO_ACL_ROW(NO_TYPE, READ, EINVAL, UNSUPPORTED, true,
                 "the system keeps no list of this kind on this object (system error {number})"),
#if defined(__linux__)
    HERO_ACL_ROW(LIST_REFUSED, WRITE, EINVAL, INVALID, true,
                 "the system refused the list as a whole: one missing its owner, owning group or everyone-else entry, "
                 "naming one twice, or holding more entries than the file keeps (system error {number})"),
    HERO_ACL_ROW(LIST_UNREAD, READ, E2BIG, LIMIT, true,
                 "the list is larger than this system hands back in one call (system error {number})"),
    HERO_ACL_ROW(LIST_TOO_LONG, WRITE, ERANGE, LIMIT, true,
                 "the list is larger than this volume keeps for one file (system error {number})"),
    HERO_ACL_ROW(NAME_ROOM, ID, ERANGE, LIMIT, true,
                 "the user's or the group's entry is longer than the 16,384 bytes this layer reads it into (system "
                 "error {number})"),
#else
    HERO_ACL_ROW(LIST_REFUSED, WRITE, EINVAL, INVALID, true,
                 "the system refused the list as a whole, for this object (system error {number})"),
    /* mbr_uuid_to_id(3): *the mapping can not be performed*. */
    HERO_ACL_ROW(UNKNOWN_NAME, ID, ENOENT, UNKNOWN, true, "the system knows no such name"),
#endif
    HERO_ACL_ROW(ENTRY_REFUSED, BUILD, EINVAL, OTHER, true,
                 "the system refused an entry of the list, as this layer built or read it (system error {number})"),
    /* mbr_uuid_to_id(3) on Darwin, getpwnam(3) on Linux. */
    HERO_ACL_ROW(DIRECTORY, ID, EIO, OTHER, true,
                 "the system's directory of users and groups could not be asked (system error {number})"),
    HERO_ACL_EVERY(INTERRUPTED, EINTR, OTHER, true,
                   "a signal interrupted the call, which the program may ask again (system error {number})"),
    HERO_ACL_EVERY(NO_DESCRIPTOR, EMFILE, LIMIT, true, HERO_REASON_WORDS_NO_DESCRIPTOR),
    HERO_ACL_EVERY(NO_OPEN_FILE, ENFILE, LIMIT, true, HERO_REASON_WORDS_NO_OPEN_FILE),
    HERO_ACL_EVERY(FAULT, EFAULT, OTHER, false, HERO_REASON_WORDS_FAULT),
#if defined(ENOTCAPABLE)
    HERO_ACL_EVERY(NOT_CAPABLE, ENOTCAPABLE, DENIED, false,
                   "the system refused a path reaching outside what this process may reach, a rule this layer never "
                   "asks (system error {number})"),
#endif
    HERO_ACL_EVERY(BAD_DESCRIPTOR, EBADF, OTHER, false,
                   "the system refused a descriptor this layer never hands it (system error {number})"),
    HERO_ACL_EVERY(LARGER, EOVERFLOW, OTHER, false,
                   "a size or a count of the file is larger than this system counts, which a count of 64 bits never "
                   "is (system error {number})"),
    HERO_ACL_EVERY(REFUSED_ARGUMENT, EINVAL, INVALID, false,
                   "the system refused an argument this layer hands it valid (system error {number})"),
    HERO_ACL_EVERY(REFUSED, HERO_REASON_ANY, OTHER, true, HERO_REASON_WORDS_REFUSED),
#else
    HERO_ACL_TOLD(NO_SYSTEM, UNSUPPORTED, "this system keeps no access list this layer reads: Darwin, Linux and Windows do"),
#endif
};

static const hero_reason_also hero_acl_also[] = {
#if defined(_WIN32)
    HERO_ACL_ALSO_EVERY(ERROR_PATH_NOT_FOUND, NOTHING),
    HERO_ACL_ALSO_EVERY(ERROR_BAD_PATHNAME, BAD_NAME),
    HERO_ACL_ALSO_EVERY(ERROR_OUTOFMEMORY, NO_MEMORY),
    HERO_ACL_ALSO_EVERY(ERROR_INVALID_FUNCTION, NO_LISTS),
    HERO_ACL_ALSO(SID, ERROR_INVALID_SID, BAD_ID),
#elif defined(__APPLE__)
    HERO_ACL_ALSO(LIST, EINVAL, ENTRY_REFUSED),
    /* mbr_uuid_to_id(3): *an authentication error* reaching the directory. */
    HERO_ACL_ALSO(ID, EAUTH, DIRECTORY),
#if ENOTSUP != EOPNOTSUPP
    HERO_ACL_ALSO_EVERY(EOPNOTSUPP, NO_LISTS),
#endif
#elif defined(__linux__)
    HERO_ACL_ALSO(LIST, EINVAL, ENTRY_REFUSED),
    HERO_ACL_ALSO(WRITE_DEFAULT, EINVAL, LIST_REFUSED),
    HERO_ACL_ALSO(WRITE_DEFAULT, ERANGE, LIST_TOO_LONG),
#else
    /* No system's number reaches this arm; 0 stands for none. */
    {0, 0, 0},
#endif
};

static const hero_reason_table hero_acl_table = {
    hero_acl_reasons,
    sizeof hero_acl_reasons / sizeof hero_acl_reasons[0],
    hero_acl_also,
    sizeof hero_acl_also / sizeof hero_acl_also[0],
};

/* The failure of the reason `why`, the platform's number `os`: its row's
 * kind, as the -1 a call answers. */
static int64_t hero_acl_failed_why(int64_t why, int64_t os) {
    const hero_reason *row = hero_reason_table_row(&hero_acl_table, why);

    hero_acl_kind = row != NULL ? row->kind : HERO_ACL_OTHER;
    hero_acl_os = os;
    hero_acl_reason = 0;
    hero_acl_why = row != NULL ? why : 0;
    return -1;
}

/* The failure a platform's number is at the call `call`. */
static int64_t hero_acl_failed_at(int64_t call, int64_t code) {
    return hero_acl_failed_why(hero_reason_table_of(&hero_acl_table, call, code), code);
}

/* The failure the layer itself finds, the reason `why`, with no number of
 * the system's. */
static int64_t hero_acl_refused(int64_t why) {
    return hero_acl_failed_why(why, 0);
}

int64_t hero_acl_last_error(void) {
    return hero_acl_kind;
}

int64_t hero_acl_last_os_error(void) {
    return hero_acl_os;
}

int64_t hero_acl_last_reason(void) {
    return hero_acl_reason;
}

/* -- the table's doors (lane b41-errno-files) ------------------------------ */

int64_t hero_acl_last_why(void) {
    return hero_acl_why;
}

int64_t hero_acl_whys(void) {
    return (int64_t)hero_acl_table.count;
}

int64_t hero_acl_why_at(int64_t row) {
    return hero_reason_table_at(&hero_acl_table, row);
}

int64_t hero_acl_why_of(int64_t call, int64_t number) {
    return hero_reason_table_of(&hero_acl_table, call, number);
}

int64_t hero_acl_why_kind(int64_t why, int64_t *call, int64_t *number, int64_t *arises) {
    return hero_reason_kind(hero_reason_table_row(&hero_acl_table, why), call, number, arises);
}

int64_t hero_acl_why_words(int64_t why, int64_t number, void *buffer, uint64_t count) {
    return hero_reason_words(hero_reason_table_row(&hero_acl_table, why), number, buffer, count);
}

/* The helpers below serve the three arms that read and write; a POSIX
 * system with no access lists compiles none of them. */
#if defined(__APPLE__) || defined(__linux__) || defined(_WIN32)

static void hero_acl_fine(void) {
    hero_acl_kind = HERO_ACL_OK;
    hero_acl_os = 0;
    hero_acl_reason = 0;
    hero_acl_why = 0;
}

/* The entry at `place`, from 1, cannot be held, for `reason`. */
static int64_t hero_acl_cannot(int64_t reason, int64_t place) {
    hero_acl_kind = HERO_ACL_CANNOT;
    hero_acl_os = place;
    hero_acl_reason = reason;
    hero_acl_why = 0;
    return -1;
}

/* An answer on its way into the caller's buffer, counted whole. Once one
 * piece did not fit no later piece is written, so nothing lands past it. */
typedef struct {
    unsigned char *room;
    uint64_t count;
    uint64_t used;
} hero_acl_answer;

static void hero_acl_put(hero_acl_answer *a, const void *bytes, size_t n) {
    if (n > 0 && a->used <= a->count && (uint64_t)n <= a->count - a->used) {
        memcpy(a->room + a->used, bytes, n);
    }
    a->used += (uint64_t)n;
}

static void hero_acl_field(hero_acl_answer *a, const char *text, size_t n) {
    hero_acl_put(a, text, n);
    hero_acl_put(a, "", 1);
}

static void hero_acl_text(hero_acl_answer *a, const char *text) {
    hero_acl_field(a, text, strlen(text));
}

static void hero_acl_decimal(hero_acl_answer *a, uint64_t value) {
    char digits[21];
    size_t n = 0;

    do {
        digits[sizeof digits - 1 - n] = (char)('0' + (int)(value % 10u));
        value /= 10u;
        n += 1;
    } while (value > 0);
    hero_acl_field(a, digits + sizeof digits - n, n);
}

/* One entry, as the header's form writes it. */
static void hero_acl_entry_out(hero_acl_answer *a, int64_t who, bool deny, uint64_t rights, uint64_t flags,
                               const char *id, const char *name) {
    hero_acl_decimal(a, (uint64_t)who);
    hero_acl_text(a, deny ? "1" : "0");
    hero_acl_decimal(a, rights);
    hero_acl_decimal(a, flags);
    hero_acl_text(a, id);
    hero_acl_text(a, name);
}

/* One entry of a list handed to `hero_acl_write`. `id` points into the
 * caller's bytes and is `id_length` long, with its zero after it. */
typedef struct {
    int64_t who;
    bool deny;
    uint64_t rights;
    uint64_t flags;
    const char *id;
    size_t id_length;
} hero_acl_entry;

/* A list handed to `hero_acl_write`, parsed. */
typedef struct {
    bool protected_;
    hero_acl_entry *entries;
    size_t count;
} hero_acl_list;

/* The next field of `bytes` from `*at`: where it starts and how long it is;
 * false where no zero byte ends it. */
static bool hero_acl_next(const unsigned char *bytes, uint64_t size, uint64_t *at, const char **field,
                          size_t *length) {
    const unsigned char *end;

    if (*at >= size) {
        return false;
    }
    end = (const unsigned char *)(memchr)(bytes + *at, 0, (size_t)(size - *at));
    if (end == NULL) {
        return false;
    }
    *field = (const char *)(bytes + *at);
    *length = (size_t)(end - (bytes + *at));
    *at += (uint64_t)*length + 1;
    return true;
}

/* A field of decimal digits as a number at most `most`; false for anything
 * else, an empty field among them. */
static bool hero_acl_number(const char *field, size_t length, uint64_t most, uint64_t *out) {
    uint64_t value = 0;
    size_t i;

    if (length == 0 || length > 20) {
        return false;
    }
    for (i = 0; i < length; i += 1) {
        unsigned digit = (unsigned)((unsigned char)field[i] - '0');

        if (digit > 9 || value > (most - digit) / 10u) {
            return false;
        }
        value = value * 10u + digit;
    }
    *out = value;
    return true;
}

/* `bytes` as a list, its entries in a block the caller frees; false with
 * `HERO_ACL_INVALID` set where they are not the header's form. */
static bool hero_acl_parse(const void *list, uint64_t size, hero_acl_list *out) {
    const unsigned char *bytes = (const unsigned char *)list;
    uint64_t at = 0;
    uint64_t zeros = 0;
    uint64_t i;
    const char *field;
    size_t length;
    uint64_t number;

    out->entries = NULL;
    out->count = 0;
    for (i = 0; i < size; i += 1) {
        zeros += bytes[i] == 0 ? 1u : 0u;
    }
    if (zeros == 0 || (zeros - 1) % HERO_ACL_FIELDS != 0 || bytes[size - 1] != 0) {
        (void)hero_acl_refused(HERO_ACL_WHY_FORM);
        return false;
    }
    if (!hero_acl_next(bytes, size, &at, &field, &length) || !hero_acl_number(field, length, 1, &number)) {
        (void)hero_acl_refused(HERO_ACL_WHY_FORM);
        return false;
    }
    out->protected_ = number == 1;
    out->count = (size_t)((zeros - 1) / HERO_ACL_FIELDS);
    if (out->count == 0) {
        return true;
    }
    out->entries = (hero_acl_entry *)hero_layer_alloc_zero(out->count, sizeof(hero_acl_entry));
    if (out->entries == NULL) {
        (void)hero_acl_refused(HERO_ACL_WHY_LAYER_MEMORY);
        return false;
    }
    for (i = 0; i < out->count; i += 1) {
        hero_acl_entry *e = &out->entries[i];
        bool good = hero_acl_next(bytes, size, &at, &field, &length) &&
                    hero_acl_number(field, length, HERO_ACL_MASK, &number) && number >= HERO_ACL_USER;

        e->who = (int64_t)number;
        good = good && hero_acl_next(bytes, size, &at, &field, &length) && hero_acl_number(field, length, 1, &number);
        e->deny = number == 1;
        good = good && hero_acl_next(bytes, size, &at, &field, &length) &&
               hero_acl_number(field, length, UINT64_MAX, &e->rights);
        good = good && hero_acl_next(bytes, size, &at, &field, &length) &&
               hero_acl_number(field, length, UINT64_MAX, &e->flags);
        good = good && hero_acl_next(bytes, size, &at, &e->id, &e->id_length);
        /* The name, which a write never reads. */
        good = good && hero_acl_next(bytes, size, &at, &field, &length);
        if (!good) {
            hero_layer_free(out->entries);
            out->entries = NULL;
            (void)hero_acl_refused(HERO_ACL_WHY_FORM);
            return false;
        }
    }
    return true;
}

#endif

#if defined(__APPLE__) || defined(__linux__)

/* The failure the last system call reported, at the call `call`: the row of
 * its number there (`hero_acl_reasons`). */
static int64_t hero_acl_failed(int64_t call) {
    return hero_acl_failed_at(call, (int64_t)errno);
}

static bool hero_acl_args(const char *path, const void *bytes, uint64_t count) {
    if (path == NULL || path[0] == 0 || (bytes == NULL && count > 0)) {
        (void)hero_acl_refused(path == NULL || path[0] == 0 ? HERO_ACL_WHY_EMPTY : HERO_ACL_WHY_ARGUMENT);
        return false;
    }
    return true;
}

/* The name the system gives user or group `id`, written into `out`, empty
 * where it knows none: a list may name an account since removed. */
static void hero_acl_name_of(bool group, uint64_t id, char *out, size_t room) {
    char scratch[16384];
    int done;

    out[0] = 0;
    if (group) {
        struct group g;
        struct group *found = NULL;

        done = getgrgid_r((gid_t)id, &g, scratch, sizeof scratch, &found);
        if (done == 0 && found != NULL && strlen(found->gr_name) < room) {
            strcpy(out, found->gr_name);
        }
    } else {
        struct passwd p;
        struct passwd *found = NULL;

        done = getpwuid_r((uid_t)id, &p, scratch, sizeof scratch, &found);
        if (done == 0 && found != NULL && strlen(found->pw_name) < room) {
            strcpy(out, found->pw_name);
        }
    }
}

#if defined(__linux__)
/* The answer of `hero_acl_number_of` where the system knows no such name. */
#define HERO_ACL_NOT_KNOWN (-1)

/* The number of the user or group the system knows by `name` into `*out`:
 * 0; `HERO_ACL_NOT_KNOWN` where it knows none, which getpwnam(3) and
 * getgrnam(3) say by *0 or ENOENT or ESRCH or EBADF or EPERM*; or the
 * system's number where the lookup itself failed (lane b41-errno-files:
 * until then every failure read as a name not known, its number dropped). */
static int hero_acl_number_of(const char *name, bool group, uint64_t *out) {
    char scratch[HERO_ACL_SCRATCH_ROOM];
    int done;

    if (group) {
        struct group g;
        struct group *found = NULL;

        done = getgrnam_r(name, &g, scratch, sizeof scratch, &found);
        if (done == 0 && found != NULL) {
            *out = (uint64_t)found->gr_gid;
            return 0;
        }
    } else {
        struct passwd p;
        struct passwd *found = NULL;

        done = getpwnam_r(name, &p, scratch, sizeof scratch, &found);
        if (done == 0 && found != NULL) {
            *out = (uint64_t)found->pw_uid;
            return 0;
        }
    }
    if (done == 0 || done == ENOENT || done == ESRCH || done == EBADF || done == EPERM) {
        return HERO_ACL_NOT_KNOWN;
    }
    return done;
}
#endif

#endif

#if defined(__APPLE__)

/* Darwin's rights and flags, each beside the number Windows and the header
 * give it. Each function that reads one holds its own copy, on its stack:
 * the member keeps nothing between calls but the last error. */
typedef struct {
    acl_perm_t perm;
    uint64_t right;
} hero_acl_right;

typedef struct {
    acl_flag_t flag;
    uint64_t bit;
} hero_acl_flag;

#define HERO_ACL_RIGHTS                                                                                               \
    {                                                                                                                  \
        {ACL_READ_DATA, HERO_ACL_READ_DATA}, {ACL_WRITE_DATA, HERO_ACL_WRITE_DATA},                                    \
            {ACL_APPEND_DATA, HERO_ACL_APPEND_DATA}, {ACL_READ_EXTATTRIBUTES, HERO_ACL_READ_EXTENDED},                 \
            {ACL_WRITE_EXTATTRIBUTES, HERO_ACL_WRITE_EXTENDED}, {ACL_EXECUTE, HERO_ACL_EXECUTE},                       \
            {ACL_DELETE_CHILD, HERO_ACL_DELETE_CHILD}, {ACL_READ_ATTRIBUTES, HERO_ACL_READ_ATTRIBUTES},                \
            {ACL_WRITE_ATTRIBUTES, HERO_ACL_WRITE_ATTRIBUTES}, {ACL_DELETE, HERO_ACL_DELETE},                          \
            {ACL_READ_SECURITY, HERO_ACL_READ_SECURITY}, {ACL_WRITE_SECURITY, HERO_ACL_WRITE_SECURITY},                \
            {ACL_CHANGE_OWNER, HERO_ACL_CHANGE_OWNER}, {ACL_SYNCHRONIZE, HERO_ACL_SYNCHRONIZE},                        \
    }

#define HERO_ACL_FLAGS                                                                                                \
    {                                                                                                                  \
        {ACL_ENTRY_FILE_INHERIT, HERO_ACL_FILE_INHERIT}, {ACL_ENTRY_DIRECTORY_INHERIT, HERO_ACL_FOLDER_INHERIT},       \
            {ACL_ENTRY_LIMIT_INHERIT, HERO_ACL_LIMIT_INHERIT}, {ACL_ENTRY_ONLY_INHERIT, HERO_ACL_ONLY_INHERIT},        \
            {ACL_ENTRY_INHERITED, HERO_ACL_INHERITED},                                                                 \
    }

#define HERO_ACL_COUNT(table) (sizeof(table) / sizeof((table)[0]))

/* Every right Darwin has a place for, and every flag. */
static uint64_t hero_acl_all(bool flags) {
    const hero_acl_right hero_acl_rights[] = HERO_ACL_RIGHTS;
    const hero_acl_flag hero_acl_flags[] = HERO_ACL_FLAGS;
    uint64_t all = 0;
    size_t i;

    if (flags) {
        for (i = 0; i < HERO_ACL_COUNT(hero_acl_flags); i += 1) {
            all |= hero_acl_flags[i].bit;
        }
    } else {
        for (i = 0; i < HERO_ACL_COUNT(hero_acl_rights); i += 1) {
            all |= hero_acl_rights[i].right;
        }
    }
    return all;
}

/* One entry of Darwin's list, as the header's form writes it. */
static bool hero_acl_entry_read(hero_acl_answer *a, acl_entry_t entry) {
    const hero_acl_right hero_acl_rights[] = HERO_ACL_RIGHTS;
    const hero_acl_flag hero_acl_flags[] = HERO_ACL_FLAGS;
    acl_tag_t tag;
    acl_permset_t perms;
    acl_flagset_t flags;
    void *qualifier;
    uint64_t rights = 0;
    uint64_t bits = 0;
    char id[37];
    char name[256];
    id_t number;
    int type = -1;
    size_t i;

    if (acl_get_tag_type(entry, &tag) != 0 || acl_get_permset(entry, &perms) != 0 ||
        acl_get_flagset_np(entry, &flags) != 0) {
        return false;
    }
    qualifier = acl_get_qualifier(entry);
    if (qualifier == NULL) {
        return false;
    }
    uuid_unparse_upper(*(const uuid_t *)qualifier, id);
    name[0] = 0;
    if (mbr_uuid_to_id(*(const uuid_t *)qualifier, &number, &type) == 0) {
        hero_acl_name_of(type == ID_TYPE_GID, (uint64_t)number, name, sizeof name);
    }
    (void)acl_free(qualifier);
    for (i = 0; i < HERO_ACL_COUNT(hero_acl_rights); i += 1) {
        if (acl_get_perm_np(perms, hero_acl_rights[i].perm) == 1) {
            rights |= hero_acl_rights[i].right;
        }
    }
    for (i = 0; i < HERO_ACL_COUNT(hero_acl_flags); i += 1) {
        if (acl_get_flag_np(flags, hero_acl_flags[i].flag) == 1) {
            bits |= hero_acl_flags[i].bit;
        }
    }
    hero_acl_entry_out(a, type == ID_TYPE_GID ? HERO_ACL_GROUP : HERO_ACL_USER, tag == ACL_EXTENDED_DENY, rights,
                       bits, id, name);
    return true;
}

int64_t hero_acl_read(const char *path, int64_t follow, void *buffer, uint64_t count) {
    hero_acl_answer a = {(unsigned char *)buffer, count, 0};
    acl_t acl;
    acl_flagset_t flags;
    acl_entry_t entry;
    int which = ACL_FIRST_ENTRY;

    if (!hero_acl_args(path, buffer, count)) {
        return -1;
    }
    acl = follow != 0 ? acl_get_file(path, ACL_TYPE_EXTENDED) : acl_get_link_np(path, ACL_TYPE_EXTENDED);
    if (acl == NULL) {
        struct stat facts;

        /* A file with no list is `ENOENT`, as a path that names nothing
         * is: the path is asked which it was. */
        if (errno == ENOENT && (follow != 0 ? stat(path, &facts) : lstat(path, &facts)) == 0) {
            hero_acl_text(&a, "0");
            hero_acl_fine();
            return (int64_t)a.used;
        }
        return hero_acl_failed(HERO_ACL_CALL_READ);
    }
    if (acl_get_flagset_np(acl, &flags) != 0) {
        int code = errno;

        (void)acl_free(acl);
        return hero_acl_failed_at(HERO_ACL_CALL_LIST, (int64_t)code);
    }
    hero_acl_text(&a, acl_get_flag_np(flags, ACL_FLAG_NO_INHERIT) == 1 ? "1" : "0");
    while (acl_get_entry(acl, which, &entry) == 0) {
        which = ACL_NEXT_ENTRY;
        if (!hero_acl_entry_read(&a, entry)) {
            int code = errno;

            (void)acl_free(acl);
            return hero_acl_failed_at(HERO_ACL_CALL_LIST, (int64_t)code);
        }
    }
    (void)acl_free(acl);
    hero_acl_fine();
    return (int64_t)a.used;
}

/* Entry `e` of a list handed in, added to Darwin's `acl`; false with the
 * failure set. */
static bool hero_acl_entry_write(acl_t *acl, const hero_acl_entry *e) {
    const hero_acl_right hero_acl_rights[] = HERO_ACL_RIGHTS;
    const hero_acl_flag hero_acl_flags[] = HERO_ACL_FLAGS;
    acl_entry_t entry;
    acl_permset_t perms;
    acl_flagset_t flags;
    char text[37];
    uuid_t id;
    size_t i;

    if (e->id_length != 36) {
        (void)hero_acl_refused(HERO_ACL_WHY_BAD_ID);
        return false;
    }
    memcpy(text, e->id, 36);
    text[36] = 0;
    if (uuid_parse(text, id) != 0) {
        (void)hero_acl_refused(HERO_ACL_WHY_BAD_ID);
        return false;
    }
    if (acl_create_entry(acl, &entry) != 0 ||
        acl_set_tag_type(entry, e->deny ? ACL_EXTENDED_DENY : ACL_EXTENDED_ALLOW) != 0 ||
        acl_set_qualifier(entry, id) != 0 || acl_get_permset(entry, &perms) != 0 || acl_clear_perms(perms) != 0 ||
        acl_get_flagset_np(entry, &flags) != 0 || acl_clear_flags_np(flags) != 0) {
        hero_acl_failed(HERO_ACL_CALL_BUILD);
        return false;
    }
    for (i = 0; i < HERO_ACL_COUNT(hero_acl_rights); i += 1) {
        if ((e->rights & hero_acl_rights[i].right) != 0 && acl_add_perm(perms, hero_acl_rights[i].perm) != 0) {
            hero_acl_failed(HERO_ACL_CALL_BUILD);
            return false;
        }
    }
    for (i = 0; i < HERO_ACL_COUNT(hero_acl_flags); i += 1) {
        if ((e->flags & hero_acl_flags[i].bit) != 0 && acl_add_flag_np(flags, hero_acl_flags[i].flag) != 0) {
            hero_acl_failed(HERO_ACL_CALL_BUILD);
            return false;
        }
    }
    if (acl_set_permset(entry, perms) != 0 || acl_set_flagset_np(entry, flags) != 0) {
        hero_acl_failed(HERO_ACL_CALL_BUILD);
        return false;
    }
    return true;
}

int64_t hero_acl_write(const char *path, int64_t follow, const void *list, uint64_t size) {
    hero_acl_list parsed;
    acl_t acl;
    acl_flagset_t flags;
    uint64_t rights = hero_acl_all(false);
    uint64_t bits = hero_acl_all(true);
    size_t i;
    int done;

    if (!hero_acl_args(path, list, size) || !hero_acl_parse(list, size, &parsed)) {
        return -1;
    }
    for (i = 0; i < parsed.count; i += 1) {
        const hero_acl_entry *e = &parsed.entries[i];
        int64_t reason = e->who != HERO_ACL_USER && e->who != HERO_ACL_GROUP ? HERO_ACL_CANNOT_WHO
                         : (e->rights & ~rights) != 0                         ? HERO_ACL_CANNOT_RIGHT
                         : (e->flags & ~bits) != 0                            ? HERO_ACL_CANNOT_FLAG
                                                                              : 0;

        if (reason != 0) {
            hero_layer_free(parsed.entries);
            return hero_acl_cannot(reason, (int64_t)i + 1);
        }
    }
    acl = acl_init((int)(parsed.count < 128 ? parsed.count : 128));
    if (acl == NULL) {
        hero_layer_free(parsed.entries);
        return hero_acl_failed(HERO_ACL_CALL_BUILD);
    }
    if (acl_get_flagset_np(acl, &flags) != 0 || acl_clear_flags_np(flags) != 0 ||
        (parsed.protected_ && acl_add_flag_np(flags, ACL_FLAG_NO_INHERIT) != 0) ||
        acl_set_flagset_np(acl, flags) != 0) {
        hero_layer_free(parsed.entries);
        (void)acl_free(acl);
        return hero_acl_failed(HERO_ACL_CALL_BUILD);
    }
    for (i = 0; i < parsed.count; i += 1) {
        if (!hero_acl_entry_write(&acl, &parsed.entries[i])) {
            hero_layer_free(parsed.entries);
            (void)acl_free(acl);
            return -1;
        }
    }
    hero_layer_free(parsed.entries);
    done = follow != 0 ? acl_set_file(path, ACL_TYPE_EXTENDED, acl) : acl_set_link_np(path, ACL_TYPE_EXTENDED, acl);
    if (done != 0) {
        int64_t failed = hero_acl_failed(HERO_ACL_CALL_WRITE);

        (void)acl_free(acl);
        return failed;
    }
    (void)acl_free(acl);
    hero_acl_fine();
    return 0;
}

int64_t hero_acl_id_of(const char *name, int64_t group, void *buffer, uint64_t count) {
    hero_acl_answer a = {(unsigned char *)buffer, count, 0};
    uuid_t id;
    char text[37];
    id_t number;
    int type = -1;
    int done;

    if (name == NULL || name[0] == 0 || (buffer == NULL && count > 0)) {
        return hero_acl_refused(HERO_ACL_WHY_ARGUMENT);
    }
    done = mbr_identifier_to_uuid(group != 0 ? ID_TYPE_GROUPNAME : ID_TYPE_USERNAME, name, strlen(name), id);
    if (done != 0) {
        return hero_acl_failed_at(HERO_ACL_CALL_ID, (int64_t)done);
    }
    /* The id is the kind asked: a user's name asked as a group's is none. */
    done = mbr_uuid_to_id(id, &number, &type);
    if (done != 0) {
        return hero_acl_failed_at(HERO_ACL_CALL_ID, (int64_t)done);
    }
    if (type != (group != 0 ? ID_TYPE_GID : ID_TYPE_UID)) {
        return hero_acl_refused(HERO_ACL_WHY_WRONG_KIND);
    }
    uuid_unparse_upper(id, text);
    hero_acl_put(&a, text, 36);
    hero_acl_fine();
    return (int64_t)a.used;
}

#elif defined(__linux__)

/* The kernel's form of a list (`linux/posix_acl_xattr.h`,
 * `linux/posix_acl.h`): a little-endian version, 2, then eight bytes an
 * entry, its tag and its rights in two bytes each and its id in four. */
#define HERO_ACL_VERSION 2u
#define HERO_ACL_TAG_USER_OBJ 0x01u
#define HERO_ACL_TAG_USER 0x02u
#define HERO_ACL_TAG_GROUP_OBJ 0x04u
#define HERO_ACL_TAG_GROUP 0x08u
#define HERO_ACL_TAG_MASK 0x10u
#define HERO_ACL_TAG_OTHER 0x20u
#define HERO_ACL_UNDEFINED_ID 0xFFFFFFFFu
#define HERO_ACL_ACCESS "system.posix_acl_access"
#define HERO_ACL_DEFAULT "system.posix_acl_default"
#define HERO_ACL_POSIX_RIGHTS (HERO_ACL_READ_DATA | HERO_ACL_WRITE_DATA | HERO_ACL_EXECUTE)

/* The kernel's tag for whom the header names, 0 for no such. */
static unsigned hero_acl_tag_of(int64_t who) {
    switch (who) {
    case HERO_ACL_USER:
        return HERO_ACL_TAG_USER;
    case HERO_ACL_GROUP:
        return HERO_ACL_TAG_GROUP;
    case HERO_ACL_OWNER:
        return HERO_ACL_TAG_USER_OBJ;
    case HERO_ACL_OWNING_GROUP:
        return HERO_ACL_TAG_GROUP_OBJ;
    case HERO_ACL_OTHERS:
        return HERO_ACL_TAG_OTHER;
    case HERO_ACL_MASK:
        return HERO_ACL_TAG_MASK;
    default:
        return 0;
    }
}

/* Whom the header names for the kernel's tag, 0 for a tag it has no name
 * for. */
static int64_t hero_acl_who_of(unsigned tag) {
    int64_t who;

    for (who = HERO_ACL_USER; who <= HERO_ACL_MASK; who += 1) {
        if (hero_acl_tag_of(who) == tag) {
            return who;
        }
    }
    return 0;
}

static uint64_t hero_acl_rights_of(unsigned perm) {
    return ((perm & 4u) != 0 ? HERO_ACL_READ_DATA : 0) | ((perm & 2u) != 0 ? HERO_ACL_WRITE_DATA : 0) |
           ((perm & 1u) != 0 ? HERO_ACL_EXECUTE : 0);
}

static unsigned hero_acl_perm_of(uint64_t rights) {
    return ((rights & HERO_ACL_READ_DATA) != 0 ? 4u : 0u) | ((rights & HERO_ACL_WRITE_DATA) != 0 ? 2u : 0u) |
           ((rights & HERO_ACL_EXECUTE) != 0 ? 1u : 0u);
}

static unsigned hero_acl_le(const unsigned char *at, int bytes) {
    unsigned value = 0;
    int i;

    for (i = bytes - 1; i >= 0; i -= 1) {
        value = (value << 8) | at[i];
    }
    return value;
}

/* The kernel's list `name` of `path`, in a block the caller frees: 1 where
 * it has one, 0 where it has none or the volume keeps none, -1 with the
 * failure set. */
static int hero_acl_get(const char *path, const char *name, bool follow, unsigned char **out, size_t *size) {
    int tries;

    *out = NULL;
    *size = 0;
    for (tries = 0; tries < HERO_ACL_TRIES_ROOM; tries += 1) {
        ssize_t need = follow ? getxattr(path, name, NULL, 0) : lgetxattr(path, name, NULL, 0);
        ssize_t got;

        if (need < 0) {
            if (errno == ENODATA || errno == ENOTSUP || errno == EOPNOTSUPP) {
                return 0;
            }
            hero_acl_failed(HERO_ACL_CALL_READ);
            return -1;
        }
        *out = (unsigned char *)hero_layer_alloc(need > 0 ? (size_t)need : 1);
        if (*out == NULL) {
            (void)hero_acl_refused(HERO_ACL_WHY_LAYER_MEMORY);
            return -1;
        }
        got = follow ? getxattr(path, name, *out, (size_t)need) : lgetxattr(path, name, *out, (size_t)need);
        if (got >= 0) {
            *size = (size_t)got;
            return 1;
        }
        hero_layer_free(*out);
        *out = NULL;
        if (errno != ERANGE) {
            hero_acl_failed(HERO_ACL_CALL_READ);
            return -1;
        }
    }
    (void)hero_acl_failed_why(HERO_ACL_WHY_RETRIES, (int64_t)ERANGE);
    return -1;
}

/* The kernel's list in `bytes` as entries of the header's form, each with
 * `flags`; false where the bytes are not the kernel's form. */
static bool hero_acl_entries_out(hero_acl_answer *a, const unsigned char *bytes, size_t size, uint64_t flags) {
    size_t at;

    if (size < 4 || (size - 4) % 8 != 0 || hero_acl_le(bytes, 4) != HERO_ACL_VERSION) {
        return false;
    }
    for (at = 4; at < size; at += 8) {
        int64_t who = hero_acl_who_of(hero_acl_le(bytes + at, 2));
        uint64_t rights = hero_acl_rights_of(hero_acl_le(bytes + at + 2, 2));
        unsigned id = hero_acl_le(bytes + at + 4, 4);
        char number[21] = "";
        char name[256] = "";

        if (who == 0) {
            return false;
        }
        if (who == HERO_ACL_USER || who == HERO_ACL_GROUP) {
            hero_acl_answer digits = {(unsigned char *)number, sizeof number - 1, 0};

            hero_acl_decimal(&digits, id);
            number[digits.used - 1] = 0;
            hero_acl_name_of(who == HERO_ACL_GROUP, id, name, sizeof name);
        }
        hero_acl_entry_out(a, who, false, rights, flags, number, name);
    }
    return true;
}

int64_t hero_acl_read(const char *path, int64_t follow, void *buffer, uint64_t count) {
    hero_acl_answer a = {(unsigned char *)buffer, count, 0};
    struct stat facts;
    unsigned char *bytes;
    size_t size;
    int has;

    if (!hero_acl_args(path, buffer, count)) {
        return -1;
    }
    if ((follow != 0 ? stat(path, &facts) : lstat(path, &facts)) != 0) {
        return hero_acl_failed(HERO_ACL_CALL_LOOK);
    }
    hero_acl_text(&a, "0");
    has = hero_acl_get(path, HERO_ACL_ACCESS, follow != 0, &bytes, &size);
    if (has < 0) {
        return -1;
    }
    if (has == 0) {
        /* No list: the three entries the permission bits are. */
        hero_acl_entry_out(&a, HERO_ACL_OWNER, false, hero_acl_rights_of((facts.st_mode >> 6) & 7u), 0, "", "");
        hero_acl_entry_out(&a, HERO_ACL_OWNING_GROUP, false, hero_acl_rights_of((facts.st_mode >> 3) & 7u), 0, "",
                           "");
        hero_acl_entry_out(&a, HERO_ACL_OTHERS, false, hero_acl_rights_of(facts.st_mode & 7u), 0, "", "");
    } else {
        bool good = hero_acl_entries_out(&a, bytes, size, 0);

        hero_layer_free(bytes);
        if (!good) {
            return hero_acl_refused(HERO_ACL_WHY_KERNEL_FORM);
        }
    }
    if (S_ISDIR(facts.st_mode)) {
        has = hero_acl_get(path, HERO_ACL_DEFAULT, follow != 0, &bytes, &size);
        if (has < 0) {
            return -1;
        }
        if (has > 0) {
            bool good = hero_acl_entries_out(&a, bytes, size, HERO_ACL_LINUX_DEFAULT);

            hero_layer_free(bytes);
            if (!good) {
                return hero_acl_refused(HERO_ACL_WHY_KERNEL_FORM);
            }
        }
    }
    hero_acl_fine();
    return (int64_t)a.used;
}

/* One entry on its way into the kernel's form. */
typedef struct {
    unsigned tag;
    unsigned perm;
    unsigned id;
} hero_acl_kernel;

/* The kernel's form of the entries of `parsed` whose flags are `flags`, put
 * in the kernel's order, a mask made where one is needed and none given;
 * `*bytes` NULL where there are none. False with the failure set. */
static bool hero_acl_encode(const hero_acl_list *parsed, uint64_t flags, unsigned char **bytes, size_t *size) {
    hero_acl_kernel *kept;
    size_t n = 0;
    size_t i;
    bool named = false;
    bool masked = false;
    unsigned mask = 0;

    *bytes = NULL;
    *size = 0;
    kept = (hero_acl_kernel *)hero_layer_alloc_zero(parsed->count + 1, sizeof(hero_acl_kernel));
    if (kept == NULL) {
        (void)hero_acl_refused(HERO_ACL_WHY_LAYER_MEMORY);
        return false;
    }
    for (i = 0; i < parsed->count; i += 1) {
        const hero_acl_entry *e = &parsed->entries[i];
        hero_acl_kernel k;
        uint64_t id = HERO_ACL_UNDEFINED_ID;
        size_t j;

        if (e->flags != flags) {
            continue;
        }
        if (e->who == HERO_ACL_USER || e->who == HERO_ACL_GROUP) {
            if (!hero_acl_number(e->id, e->id_length, HERO_ACL_UNDEFINED_ID - 1u, &id)) {
                hero_layer_free(kept);
                (void)hero_acl_refused(HERO_ACL_WHY_BAD_ID);
                return false;
            }
            named = true;
        }
        k.tag = hero_acl_tag_of(e->who);
        k.perm = hero_acl_perm_of(e->rights);
        k.id = (unsigned)id;
        masked = masked || e->who == HERO_ACL_MASK;
        if (e->who == HERO_ACL_USER || e->who == HERO_ACL_GROUP || e->who == HERO_ACL_OWNING_GROUP) {
            mask |= k.perm;
        }
        /* Into its place: by tag, then by id. */
        j = n;
        while (j > 0 && (kept[j - 1].tag > k.tag || (kept[j - 1].tag == k.tag && kept[j - 1].id > k.id))) {
            kept[j] = kept[j - 1];
            j -= 1;
        }
        kept[j] = k;
        n += 1;
    }
    if (n == 0) {
        hero_layer_free(kept);
        return true;
    }
    if (named && !masked) {
        hero_acl_kernel k = {HERO_ACL_TAG_MASK, mask, HERO_ACL_UNDEFINED_ID};
        size_t j = n;

        while (j > 0 && kept[j - 1].tag > k.tag) {
            kept[j] = kept[j - 1];
            j -= 1;
        }
        kept[j] = k;
        n += 1;
    }
    *size = 4 + 8 * n;
    *bytes = (unsigned char *)hero_layer_alloc(*size);
    if (*bytes == NULL) {
        hero_layer_free(kept);
        (void)hero_acl_refused(HERO_ACL_WHY_LAYER_MEMORY);
        return false;
    }
    (*bytes)[0] = (unsigned char)HERO_ACL_VERSION;
    (*bytes)[1] = (*bytes)[2] = (*bytes)[3] = 0;
    for (i = 0; i < n; i += 1) {
        unsigned char *at = *bytes + 4 + 8 * i;

        at[0] = (unsigned char)(kept[i].tag & 0xFFu);
        at[1] = (unsigned char)(kept[i].tag >> 8);
        at[2] = (unsigned char)(kept[i].perm & 0xFFu);
        at[3] = (unsigned char)(kept[i].perm >> 8);
        at[4] = (unsigned char)(kept[i].id & 0xFFu);
        at[5] = (unsigned char)((kept[i].id >> 8) & 0xFFu);
        at[6] = (unsigned char)((kept[i].id >> 16) & 0xFFu);
        at[7] = (unsigned char)(kept[i].id >> 24);
    }
    hero_layer_free(kept);
    return true;
}

/* Whether the kernel's list in `bytes` is the three entries the permission
 * bits are, and the bits it gives where it is. */
static bool hero_acl_bits_only(const unsigned char *bytes, size_t size, unsigned *bits) {
    size_t at;

    *bits = 0;
    if (size != 4 + 3 * 8) {
        return false;
    }
    for (at = 4; at < size; at += 8) {
        unsigned tag = hero_acl_le(bytes + at, 2);
        unsigned perm = hero_acl_le(bytes + at + 2, 2);

        *bits |= tag == HERO_ACL_TAG_USER_OBJ ? perm << 6 : tag == HERO_ACL_TAG_GROUP_OBJ ? perm << 3 : perm;
    }
    return true;
}

int64_t hero_acl_write(const char *path, int64_t follow, const void *list, uint64_t size) {
    hero_acl_list parsed;
    struct stat facts;
    unsigned char *access = NULL;
    unsigned char *defaults = NULL;
    size_t access_size = 0;
    size_t defaults_size = 0;
    unsigned bits;
    size_t i;
    int done;

    if (!hero_acl_args(path, list, size) || !hero_acl_parse(list, size, &parsed)) {
        return -1;
    }
    if ((follow != 0 ? stat(path, &facts) : lstat(path, &facts)) != 0) {
        hero_layer_free(parsed.entries);
        return hero_acl_failed(HERO_ACL_CALL_LOOK);
    }
    if (parsed.protected_) {
        hero_layer_free(parsed.entries);
        return hero_acl_cannot(HERO_ACL_CANNOT_PROTECT, 0);
    }
    for (i = 0; i < parsed.count; i += 1) {
        const hero_acl_entry *e = &parsed.entries[i];
        int64_t reason = e->deny                                                         ? HERO_ACL_CANNOT_DENY
                         : (e->rights & ~(uint64_t)HERO_ACL_POSIX_RIGHTS) != 0           ? HERO_ACL_CANNOT_RIGHT
                         : e->flags != 0 && e->flags != (uint64_t)HERO_ACL_LINUX_DEFAULT ? HERO_ACL_CANNOT_FLAG
                         : e->flags != 0 && !S_ISDIR(facts.st_mode)                      ? HERO_ACL_CANNOT_DEFAULT
                                                                                          : 0;

        if (reason != 0) {
            hero_layer_free(parsed.entries);
            return hero_acl_cannot(reason, (int64_t)i + 1);
        }
    }
    if (!hero_acl_encode(&parsed, 0, &access, &access_size) ||
        !hero_acl_encode(&parsed, HERO_ACL_LINUX_DEFAULT, &defaults, &defaults_size)) {
        hero_layer_free(parsed.entries);
        hero_layer_free(access);
        return -1;
    }
    hero_layer_free(parsed.entries);
    if (access == NULL) {
        /* No access entry: the kernel's own refusal of a list missing its
         * owner, owning group and everyone else. */
        hero_layer_free(defaults);
        return hero_acl_refused(HERO_ACL_WHY_NO_OWNER_ENTRY);
    }
    done = follow != 0 ? setxattr(path, HERO_ACL_ACCESS, access, access_size, 0)
                       : lsetxattr(path, HERO_ACL_ACCESS, access, access_size, 0);
    if (done != 0 && (errno == ENOTSUP || errno == EOPNOTSUPP) && defaults == NULL && follow != 0 &&
        hero_acl_bits_only(access, access_size, &bits)) {
        /* A volume without access lists takes a list that is its
         * permission bits as those bits, its set-id and sticky bits kept. */
        done = chmod(path, (mode_t)((facts.st_mode & 07000u) | bits));
    }
    hero_layer_free(access);
    if (done != 0) {
        hero_layer_free(defaults);
        return hero_acl_failed(HERO_ACL_CALL_WRITE);
    }
    if (S_ISDIR(facts.st_mode)) {
        if (defaults != NULL) {
            done = follow != 0 ? setxattr(path, HERO_ACL_DEFAULT, defaults, defaults_size, 0)
                               : lsetxattr(path, HERO_ACL_DEFAULT, defaults, defaults_size, 0);
        } else {
            done = follow != 0 ? removexattr(path, HERO_ACL_DEFAULT) : lremovexattr(path, HERO_ACL_DEFAULT);
            if (done != 0 && (errno == ENODATA || errno == ENOTSUP || errno == EOPNOTSUPP)) {
                done = 0;
            }
        }
        if (done != 0) {
            hero_layer_free(defaults);
            return hero_acl_failed(HERO_ACL_CALL_WRITE_DEFAULT);
        }
    }
    hero_layer_free(defaults);
    hero_acl_fine();
    return 0;
}

int64_t hero_acl_id_of(const char *name, int64_t group, void *buffer, uint64_t count) {
    hero_acl_answer a = {(unsigned char *)buffer, count, 0};
    char digits[21];
    hero_acl_answer d = {(unsigned char *)digits, sizeof digits, 0};
    uint64_t id;
    int found;

    if (name == NULL || name[0] == 0 || (buffer == NULL && count > 0)) {
        return hero_acl_refused(HERO_ACL_WHY_ARGUMENT);
    }
    found = hero_acl_number_of(name, group != 0, &id);
    if (found == HERO_ACL_NOT_KNOWN) {
        return hero_acl_refused(HERO_ACL_WHY_UNKNOWN_NAME);
    }
    if (found != 0) {
        return hero_acl_failed_at(HERO_ACL_CALL_ID, (int64_t)found);
    }
    hero_acl_decimal(&d, id);
    hero_acl_put(&a, digits, (size_t)d.used - 1);
    hero_acl_fine();
    return (int64_t)a.used;
}

#elif defined(_WIN32)

/* The failure a Windows code is at the call `call`: the row of its number
 * there (`hero_acl_reasons`). */
static int64_t hero_acl_failed_with(int64_t call, DWORD code) {
    return hero_acl_failed_at(call, (int64_t)code);
}

/* `text`, UTF-8, as UTF-16 in a block the caller frees; NULL with the
 * failure set where it is not text. A surrogate standing alone may be
 * spelled as the three bytes its value would take, as a name the system
 * lists comes out of the layer; a pair spelled so is refused. */
static wchar_t *hero_acl_wide(const char *text) {
    const unsigned char *s = (const unsigned char *)text;
    wchar_t *out = (wchar_t *)hero_layer_alloc_zero(strlen(text) + 1, sizeof(wchar_t));
    size_t at = 0;
    size_t put = 0;
    bool after_high = false;

    if (out == NULL) {
        (void)hero_acl_refused(HERO_ACL_WHY_LAYER_MEMORY);
        return NULL;
    }
    while (s[at] != 0) {
        uint32_t c = s[at];
        uint32_t least = 0;
        int length = 0;
        int k;
        bool good = true;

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
                good = false;
            }
        }
        for (k = 1; good && k <= length; k += 1) {
            unsigned char next = s[at + (size_t)k];

            good = (next & 0xC0u) == 0x80u;
            c = (c << 6) | (next & 0x3Fu);
        }
        if (!good || c < least || c > 0x10FFFFu || (after_high && c >= 0xDC00u && c <= 0xDFFFu)) {
            hero_layer_free(out);
            (void)hero_acl_refused(HERO_ACL_WHY_NOT_TEXT);
            return NULL;
        }
        at += 1 + (size_t)length;
        after_high = c >= 0xD800u && c <= 0xDBFFu;
        if (c >= 0x10000u) {
            out[put++] = (wchar_t)(0xD800u + ((c - 0x10000u) >> 10));
            out[put++] = (wchar_t)(0xDC00u + ((c - 0x10000u) & 0x3FFu));
        } else {
            out[put++] = (wchar_t)c;
        }
    }
    out[put] = 0;
    return out;
}

/* The path `path` as Windows opens it at any depth (`hero_layer_path.h`;
 * defect 3518), in a block the caller gives back; NULL with the failure set,
 * met at `call`. */
static wchar_t *hero_acl_path(const char *path, int64_t call) {
    wchar_t *wide = hero_acl_wide(path);
    wchar_t *out;
    DWORD code;

    if (wide == NULL) {
        return NULL;
    }
    out = hero_path_reached(wide);
    code = GetLastError();
    hero_layer_free(wide);
    if (out == NULL) {
        (void)hero_acl_failed_with(call, code);
    }
    return out;
}

/* A wide text as bytes into `out`, UTF-8 and a lone surrogate as the three
 * bytes its value would take, zero-terminated; false where `room` is short. */
static bool hero_acl_narrow(const wchar_t *wide, char *out, size_t room) {
    size_t at = 0;
    size_t i;

    for (i = 0; wide[i] != 0; i += 1) {
        uint32_t c = (uint32_t)wide[i];

        if (c >= 0xD800u && c <= 0xDBFFu && (uint32_t)wide[i + 1] >= 0xDC00u && (uint32_t)wide[i + 1] <= 0xDFFFu) {
            c = 0x10000u + ((c - 0xD800u) << 10) + ((uint32_t)wide[i + 1] - 0xDC00u);
            i += 1;
        }
        if (room - at < 5) {
            return false;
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
    out[at] = 0;
    return true;
}

/* The flags Windows' entries carry that the header names; the rest of an
 * entry's flags are an audit's. */
#define HERO_ACL_WINDOWS_FLAGS                                                                                        \
    (HERO_ACL_FILE_INHERIT | HERO_ACL_FOLDER_INHERIT | HERO_ACL_LIMIT_INHERIT | HERO_ACL_ONLY_INHERIT |               \
     HERO_ACL_INHERITED)

/* A SID's text and the name the system gives it, `who` set to a user or a
 * group by what the system says it is: a SID it does not know is a user's,
 * nameless, as an account since removed is. */
static bool hero_acl_sid_out(hero_acl_answer *a, PSID sid, bool deny, uint64_t rights, uint64_t flags) {
    wchar_t *text = NULL;
    wchar_t name[256];
    wchar_t domain[256];
    wchar_t whole[520];
    DWORD name_length = 256;
    DWORD domain_length = 256;
    SID_NAME_USE use = SidTypeUnknown;
    char id[256];
    char named[1040];
    int64_t who = HERO_ACL_USER;

    if (!ConvertSidToStringSidW(sid, &text)) {
        return false;
    }
    if (!hero_acl_narrow(text, id, sizeof id)) {
        (void)LocalFree(text);
        return false;
    }
    (void)LocalFree(text);
    named[0] = 0;
    if (LookupAccountSidW(NULL, sid, name, &name_length, domain, &domain_length, &use)) {
        if (domain[0] != 0) {
            (void)_snwprintf(whole, 519, L"%ls\\%ls", domain, name);
        } else {
            (void)_snwprintf(whole, 519, L"%ls", name);
        }
        whole[519] = 0;
        if (!hero_acl_narrow(whole, named, sizeof named)) {
            named[0] = 0;
        }
        who = use == SidTypeUser || use == SidTypeComputer ? HERO_ACL_USER : HERO_ACL_GROUP;
    }
    hero_acl_entry_out(a, who, deny, rights, flags, id, named);
    return true;
}

/* The DACL of the file `wide` names, and its descriptor, which the caller
 * frees with `LocalFree`: through a handle where the link itself is asked. */
static DWORD hero_acl_dacl(const wchar_t *wide, bool follow, PACL *dacl, PSECURITY_DESCRIPTOR *descriptor) {
    HANDLE h;
    DWORD code;

    if (follow) {
        return GetNamedSecurityInfoW(wide, SE_FILE_OBJECT, DACL_SECURITY_INFORMATION, NULL, NULL, dacl, NULL,
                                     descriptor);
    }
    h = CreateFileW(wide, READ_CONTROL, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                    FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        return GetLastError();
    }
    code = GetSecurityInfo(h, SE_FILE_OBJECT, DACL_SECURITY_INFORMATION, NULL, NULL, dacl, NULL, descriptor);
    (void)CloseHandle(h);
    return code;
}

int64_t hero_acl_read(const char *path, int64_t follow, void *buffer, uint64_t count) {
    hero_acl_answer a = {(unsigned char *)buffer, count, 0};
    wchar_t *wide;
    PACL dacl = NULL;
    PSECURITY_DESCRIPTOR descriptor = NULL;
    SECURITY_DESCRIPTOR_CONTROL control = 0;
    DWORD revision = 0;
    ACL_SIZE_INFORMATION sizes;
    DWORD code;
    DWORD i;

    if (path == NULL || path[0] == 0 || (buffer == NULL && count > 0)) {
        return hero_acl_refused(path == NULL || path[0] == 0 ? HERO_ACL_WHY_EMPTY : HERO_ACL_WHY_ARGUMENT);
    }
    wide = hero_acl_path(path, HERO_ACL_CALL_READ);
    if (wide == NULL) {
        return -1;
    }
    code = hero_acl_dacl(wide, follow != 0, &dacl, &descriptor);
    hero_layer_free(wide);
    if (code != ERROR_SUCCESS) {
        return hero_acl_failed_with(HERO_ACL_CALL_READ, code);
    }
    if (dacl == NULL) {
        (void)LocalFree(descriptor);
        return hero_acl_cannot(HERO_ACL_CANNOT_READ, 0);
    }
    if (!GetSecurityDescriptorControl(descriptor, &control, &revision) ||
        !GetAclInformation(dacl, &sizes, sizeof sizes, AclSizeInformation)) {
        code = GetLastError();
        (void)LocalFree(descriptor);
        return hero_acl_failed_with(HERO_ACL_CALL_LIST, code);
    }
    hero_acl_text(&a, (control & SE_DACL_PROTECTED) != 0 ? "1" : "0");
    for (i = 0; i < sizes.AceCount; i += 1) {
        ACE_HEADER *header = NULL;
        bool deny;

        if (!GetAce(dacl, i, (LPVOID *)&header)) {
            code = GetLastError();
            (void)LocalFree(descriptor);
            return hero_acl_failed_with(HERO_ACL_CALL_LIST, code);
        }
        if (header->AceType != ACCESS_ALLOWED_ACE_TYPE && header->AceType != ACCESS_DENIED_ACE_TYPE) {
            (void)LocalFree(descriptor);
            return hero_acl_cannot(HERO_ACL_CANNOT_READ, (int64_t)i + 1);
        }
        deny = header->AceType == ACCESS_DENIED_ACE_TYPE;
        {
            ACCESS_ALLOWED_ACE *ace = (ACCESS_ALLOWED_ACE *)header;

            if (!hero_acl_sid_out(&a, (PSID)&ace->SidStart, deny, (uint64_t)ace->Mask,
                                  (uint64_t)(header->AceFlags & HERO_ACL_WINDOWS_FLAGS))) {
                code = GetLastError();
                (void)LocalFree(descriptor);
                return hero_acl_failed_with(HERO_ACL_CALL_SID, code);
            }
        }
    }
    (void)LocalFree(descriptor);
    hero_acl_fine();
    return (int64_t)a.used;
}

int64_t hero_acl_write(const char *path, int64_t follow, const void *list, uint64_t size) {
    hero_acl_list parsed;
    PSID *sids;
    wchar_t *wide;
    PACL acl;
    DWORD room = sizeof(ACL);
    DWORD code = ERROR_SUCCESS;
    /* The call a code was met at: the list made, then set (lane b41-errno-files). */
    int64_t call = HERO_ACL_CALL_BUILD;
    SECURITY_INFORMATION what;
    size_t i;

    if (path == NULL || path[0] == 0 || (list == NULL && size > 0)) {
        return hero_acl_refused(path == NULL || path[0] == 0 ? HERO_ACL_WHY_EMPTY : HERO_ACL_WHY_ARGUMENT);
    }
    if (!hero_acl_parse(list, size, &parsed)) {
        return -1;
    }
    for (i = 0; i < parsed.count; i += 1) {
        const hero_acl_entry *e = &parsed.entries[i];
        int64_t reason = e->who != HERO_ACL_USER && e->who != HERO_ACL_GROUP ? HERO_ACL_CANNOT_WHO
                         : e->rights > 0xFFFFFFFFu                            ? HERO_ACL_CANNOT_RIGHT
                         : (e->flags & ~(uint64_t)HERO_ACL_WINDOWS_FLAGS) != 0 ? HERO_ACL_CANNOT_FLAG
                                                                               : 0;

        if (reason != 0) {
            hero_layer_free(parsed.entries);
            return hero_acl_cannot(reason, (int64_t)i + 1);
        }
    }
    sids = (PSID *)hero_layer_alloc_zero(parsed.count + 1, sizeof(PSID));
    if (sids == NULL) {
        hero_layer_free(parsed.entries);
        return hero_acl_refused(HERO_ACL_WHY_LAYER_MEMORY);
    }
    for (i = 0; i < parsed.count && code == ERROR_SUCCESS; i += 1) {
        const hero_acl_entry *e = &parsed.entries[i];
        char text[256];
        wchar_t *id;

        /* An entry the parent hands down is the system's to write again,
         * unless the list is protected and holds it as its own. */
        if (!parsed.protected_ && (e->flags & HERO_ACL_INHERITED) != 0) {
            continue;
        }
        if (e->id_length == 0 || e->id_length >= sizeof text) {
            code = ERROR_INVALID_SID;
            break;
        }
        memcpy(text, e->id, e->id_length);
        text[e->id_length] = 0;
        id = hero_acl_wide(text);
        if (id == NULL) {
            code = ERROR_INVALID_SID;
            break;
        }
        if (!ConvertStringSidToSidW(id, &sids[i])) {
            code = GetLastError();
        } else {
            room += (DWORD)(offsetof(ACCESS_ALLOWED_ACE, SidStart) + GetLengthSid(sids[i]));
        }
        hero_layer_free(id);
    }
    room = (room + 3u) & ~3u;
    /* A list's size is sixteen bits (`ACL.AclSize`): a longer one is past
     * what Windows keeps, not a list of the wrong form. */
    if (code == ERROR_SUCCESS && room > HERO_ACL_WINDOWS_ROOM) {
        for (i = 0; i < parsed.count; i += 1) {
            if (sids[i] != NULL) {
                (void)LocalFree(sids[i]);
            }
        }
        hero_layer_free(sids);
        hero_layer_free(parsed.entries);
        return hero_acl_refused(HERO_ACL_WHY_ACL_ROOM);
    }
    acl = code == ERROR_SUCCESS ? (PACL)hero_layer_alloc_zero(1, room) : NULL;
    if (code == ERROR_SUCCESS && acl == NULL) {
        code = ERROR_NOT_ENOUGH_MEMORY;
    }
    if (code == ERROR_SUCCESS && !InitializeAcl(acl, room, ACL_REVISION)) {
        code = GetLastError();
    }
    for (i = 0; i < parsed.count && code == ERROR_SUCCESS; i += 1) {
        const hero_acl_entry *e = &parsed.entries[i];
        BOOL added;

        if (sids[i] == NULL) {
            continue;
        }
        added = e->deny ? AddAccessDeniedAceEx(acl, ACL_REVISION, (DWORD)e->flags, (DWORD)e->rights, sids[i])
                        : AddAccessAllowedAceEx(acl, ACL_REVISION, (DWORD)e->flags, (DWORD)e->rights, sids[i]);
        if (!added) {
            code = GetLastError();
        }
    }
    for (i = 0; i < parsed.count; i += 1) {
        if (sids[i] != NULL) {
            (void)LocalFree(sids[i]);
        }
    }
    hero_layer_free(sids);
    what = DACL_SECURITY_INFORMATION |
           (parsed.protected_ ? PROTECTED_DACL_SECURITY_INFORMATION : UNPROTECTED_DACL_SECURITY_INFORMATION);
    hero_layer_free(parsed.entries);
    wide = code == ERROR_SUCCESS ? hero_acl_path(path, HERO_ACL_CALL_WRITE) : NULL;
    if (code == ERROR_SUCCESS && wide == NULL) {
        hero_layer_free(acl);
        return -1;
    }
    /* From here a code is the setting's, no longer the list's making. */
    if (code == ERROR_SUCCESS) {
        call = HERO_ACL_CALL_WRITE;
    }
    if (code == ERROR_SUCCESS && follow != 0) {
        code = SetNamedSecurityInfoW(wide, SE_FILE_OBJECT, what, NULL, NULL, acl, NULL);
    } else if (code == ERROR_SUCCESS) {
        HANDLE h = CreateFileW(wide, READ_CONTROL | WRITE_DAC, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                               NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, NULL);

        if (h == INVALID_HANDLE_VALUE) {
            code = GetLastError();
        } else {
            code = SetSecurityInfo(h, SE_FILE_OBJECT, what, NULL, NULL, acl, NULL);
            (void)CloseHandle(h);
        }
    }
    hero_layer_free(wide);
    hero_layer_free(acl);
    if (code != ERROR_SUCCESS) {
        return hero_acl_failed_with(call, code);
    }
    hero_acl_fine();
    return 0;
}

int64_t hero_acl_id_of(const char *name, int64_t group, void *buffer, uint64_t count) {
    hero_acl_answer a = {(unsigned char *)buffer, count, 0};
    wchar_t *wide;
    BYTE sid[SECURITY_MAX_SID_SIZE];
    DWORD sid_length = sizeof sid;
    wchar_t domain[256];
    DWORD domain_length = 256;
    SID_NAME_USE use = SidTypeUnknown;
    wchar_t *text = NULL;
    char id[256];
    bool user;

    if (name == NULL || name[0] == 0 || (buffer == NULL && count > 0)) {
        return hero_acl_refused(HERO_ACL_WHY_ARGUMENT);
    }
    wide = hero_acl_wide(name);
    if (wide == NULL) {
        return -1;
    }
    if (!LookupAccountNameW(NULL, wide, (PSID)sid, &sid_length, domain, &domain_length, &use)) {
        DWORD code = GetLastError();

        hero_layer_free(wide);
        return hero_acl_failed_with(HERO_ACL_CALL_ID, code);
    }
    hero_layer_free(wide);
    user = use == SidTypeUser || use == SidTypeComputer;
    if (user == (group != 0)) {
        return hero_acl_refused(HERO_ACL_WHY_WRONG_KIND);
    }
    if (!ConvertSidToStringSidW((PSID)sid, &text)) {
        return hero_acl_failed_with(HERO_ACL_CALL_SID, GetLastError());
    }
    if (!hero_acl_narrow(text, id, sizeof id)) {
        (void)LocalFree(text);
        return hero_acl_refused(HERO_ACL_WHY_SID_TEXT);
    }
    (void)LocalFree(text);
    hero_acl_put(&a, id, strlen(id));
    hero_acl_fine();
    return (int64_t)a.used;
}

#else

/* A POSIX system that is neither Darwin nor Linux: its lists, where it has
 * them (the BSDs' NFSv4 and POSIX.1e lists), are not read here. */

int64_t hero_acl_read(const char *path, int64_t follow, void *buffer, uint64_t count) {
    (void)follow;
    if (path == NULL || path[0] == 0 || (buffer == NULL && count > 0)) {
        return hero_acl_refused(path == NULL || path[0] == 0 ? HERO_ACL_WHY_EMPTY : HERO_ACL_WHY_ARGUMENT);
    }
    return hero_acl_refused(HERO_ACL_WHY_NO_SYSTEM);
}

int64_t hero_acl_write(const char *path, int64_t follow, const void *list, uint64_t size) {
    (void)follow;
    if (path == NULL || path[0] == 0 || (list == NULL && size > 0)) {
        return hero_acl_refused(path == NULL || path[0] == 0 ? HERO_ACL_WHY_EMPTY : HERO_ACL_WHY_ARGUMENT);
    }
    return hero_acl_refused(HERO_ACL_WHY_NO_SYSTEM);
}

int64_t hero_acl_id_of(const char *name, int64_t group, void *buffer, uint64_t count) {
    (void)group;
    if (name == NULL || name[0] == 0 || (buffer == NULL && count > 0)) {
        return hero_acl_refused(HERO_ACL_WHY_ARGUMENT);
    }
    return hero_acl_refused(HERO_ACL_WHY_NO_SYSTEM);
}

#endif
