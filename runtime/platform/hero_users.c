/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_users.c — the platform layer's users and groups, one member of
 * the archive the compiler puts on every program's link line (M-rebel-library,
 * gap G12). Its header, `hero_users.h`, says what each function answers; this
 * file says how each platform gets there.
 *
 * ITS OWN HEADER FIRST (held by the net's `runtime` suite), so an arm that
 * defines another signature than the header's is `conflicting types` where
 * it is compiled.
 *
 * NOTHING SURVIVES BETWEEN CALLS BUT THE LAST ERROR, which is per thread: no
 * table and no lock. What one call needs (the room a system's record of a user
 * is read into, which a directory service may make large) it takes through
 * `parts/alloc.c`, the single allocation point (the net's `runtime` suite,
 * rule 1), and gives back before it returns. An answer is built whole in the
 * fill form before it is reported, so a failure leaves no half of one.
 */

#include "hero_users.h"

#include "hero_layer_alloc.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#include <windows.h>
#include <lm.h>
#include <sddl.h>
#include <wchar.h>
/* The libraries the member needs, named by the member, as `hero_sys.c` names
 * its own: `advapi32` holds the account lookups, the profile list's registry
 * key and the SID text, `netapi32` a user's primary group and local groups.
 * MSVC's word, a MinGW target links by `-l`. */
#if defined(_MSC_VER)
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "netapi32.lib")
#endif
#else
#include <errno.h>
#include <grp.h>
#include <pwd.h>
#include <sys/types.h>
#include <unistd.h>
#endif

/* The layer's one shape of a table of reasons, after the member's own
 * header. */
#include "hero_layer_reasons.h"

static _Thread_local int64_t hero_users_kind;
static _Thread_local int64_t hero_users_os;
/* The reason of the last failure, a row of `hero_users_reasons` below, 0 for
 * a refusal no row holds. */
static _Thread_local int64_t hero_users_why;

static void hero_users_fine(void) {
    hero_users_kind = HERO_USERS_OK;
    hero_users_os = 0;
    hero_users_why = 0;
}

/* A refusal of the layer's own that no row holds: an empty name, a count with
 * no buffer, a process not run by root asking for another user, Windows'
 * change of user. */
static int64_t hero_users_fail(int64_t kind, int64_t os) {
    hero_users_kind = kind;
    hero_users_os = os;
    hero_users_why = 0;
    return -1;
}

int64_t hero_users_last_error(void) {
    return hero_users_kind;
}

int64_t hero_users_last_os_error(void) {
    return hero_users_os;
}

/* **EVERY REASON A CALL FAILS FOR, ITS KIND AND ITS WORDS, IN ONE TABLE**
 * (lane b41-errno-sys, 2026-12-05; lane b41-errno-net's shape). Until then
 * `hero_users_kind_of` gave a system's number its kind and Rebel's
 * `accounts.failed` one sentence a kind, the cause a bare number or none:
 * *the groups of the user "x" is none the system has* for a user that is
 * none; *"4294967296" is not the user's name or id as this system writes one
 * (its number 0)* for an id past 32 bits; *this process is not root* for root
 * refused `setgid` by a container; a record still too long at 16 MiB told
 * ENOMEM, which the system never said; a lookup a signal interrupted told
 * the system refused it; and on Darwin a lookup answering ENOENT, EBADF,
 * ESRCH or EPERM, which its page calls errors of the directory, told the user
 * is none.
 *
 * THE SOURCES, READ 2026-12-05. Darwin, this Mac's macOS 27.2.1: getpwent(3)
 * and getgrent(3) (October 26, 2011: *it is not an error if a matching entry
 * is not found*, the errors those of open(2), dbopen(3), socket(2) and
 * connect(2), and ERANGE), initgroups(3) (June 4, 1993), setuid(2) (June 4,
 * 1993); measured that day (`logs/b41/errno-sys/users/probe/`): a user or a
 * group no record holds answers 0 with no result, and a buffer too short
 * answers ERANGE for a group as for a user, which getgrent(3) does not say.
 * Linux, man-pages 6.9.1 in the image `heroes-linux-gtk:arm64`: getpwnam(3)
 * (2024-06-15) and getgrnam(3) (2024-05-02), which count *0 or ENOENT or
 * ESRCH or EBADF or EPERM or ...* as no record found, initgroups(3), setgid(2)
 * and setuid(2) (2024-05-02), getgrouplist(3) (2024-06-15). Windows,
 * Microsoft's pages of LookupAccountNameW (2018-12-05), ConvertStringSidToSidW
 * (2018-12-05) and NetUserGetLocalGroups (2018-12-05), and mingw-w64's
 * `winerror.h` and `lmerr.h` as zig 0.15.2 carries them.
 *
 * THE REASONS THE LAYER ANSWERS ITSELF, NO ROW: ERANGE, the room doubled and
 * the record read again up to 16 MiB; EINTR, the lookup asked again; the
 * numbers each system counts as no record found (above), told `NO_USER` or
 * `NO_GROUP`; `getgrouplist`'s -1, the room grown; Windows' ERROR_NONE_MAPPED
 * of a name or an id no account has, and ERROR_INSUFFICIENT_BUFFER of the
 * call that measures. The reasons of open(2), socket(2) and connect(2) Darwin's
 * pages inherit are the stage's last row but for the few each lookup could
 * be told by: the library opens its own files and sockets, which name none of
 * the program's. */
static const hero_reason hero_users_reasons[] = {
    {HERO_USERS_WHY_COUNT_OVER, HERO_USERS_AT_LAYER, HERO_USERS_LIMIT, false, 0, HERO_REASON_NONE,
     "the answer is larger than this layer can count, past 64 bits, which no account's record is"},
    {HERO_USERS_WHY_NO_USER, HERO_USERS_AT_ANSWER, HERO_USERS_NOT_FOUND, true, 0, HERO_REASON_NONE,
     "the system holds no user of that name or id"},
    {HERO_USERS_WHY_NO_GROUP, HERO_USERS_AT_ANSWER, HERO_USERS_NOT_FOUND, true, 0, HERO_REASON_NONE,
     "the system holds no group of that name or id"},
#if defined(_WIN32)
    {HERO_USERS_WHY_NOT_A_USER, HERO_USERS_AT_ANSWER, HERO_USERS_NOT_FOUND, true, 0, HERO_REASON_NONE,
     "Windows holds an account of that name or id, and it is no user: a group, an alias, a domain or a "
     "computer"},
    {HERO_USERS_WHY_NOT_A_GROUP, HERO_USERS_AT_ANSWER, HERO_USERS_NOT_FOUND, true, 0, HERO_REASON_NONE,
     "Windows holds an account of that name or id, and it is no group: a user, a domain or a computer"},

    {HERO_USERS_WHY_NO_MEMORY, HERO_USERS_AT_EVERY, HERO_USERS_LIMIT, true, ERROR_NOT_ENOUGH_MEMORY,
     ERROR_OUTOFMEMORY, "Windows had no memory left for the call (system error {number})"},
    /* `CopySid` into room `GetLengthSid` measured, and an account's name into
     * 1,024 units, where Windows keeps a name of at most 256. */
    {HERO_USERS_WHY_SHORT_ROOM, HERO_USERS_AT_EVERY, HERO_USERS_OTHER, false, ERROR_INSUFFICIENT_BUFFER,
     HERO_REASON_NONE,
     "the room this layer gave Windows for an answer was short, which it sizes as Windows asks (system error "
     "{number})"},

    /* `MultiByteToWideChar` of text Rebel holds as UTF-8 always. */
    {HERO_USERS_WHY_TEXT_INVALID, HERO_USERS_AT_TEXT, HERO_USERS_INVALID, false, ERROR_NO_UNICODE_TRANSLATION,
     HERO_REASON_NONE, "Windows read no UTF-8 in the name or the id, which every text here is (system error {number})"},
    {HERO_USERS_WHY_TEXT_REFUSED, HERO_USERS_AT_TEXT, HERO_USERS_OTHER, false, HERO_REASON_ANY, HERO_REASON_NONE,
     "Windows refused to turn the name or the id into its own text, which it does of any UTF-8 (system error "
     "{number})"},

    /* `LookupAccountNameW` and `LookupAccountSidW`: their pages name no
     * error; ERROR_NONE_MAPPED of the security identifier of an account its
     * name was just found for. */
    {HERO_USERS_WHY_ACCOUNT_DENIED, HERO_USERS_AT_ACCOUNT, HERO_USERS_DENIED, true, ERROR_ACCESS_DENIED,
     HERO_REASON_NONE, "Windows does not let this program look up the account (system error {number})"},
    {HERO_USERS_WHY_ACCOUNT_UNNAMED, HERO_USERS_AT_ACCOUNT, HERO_USERS_NOT_FOUND, true, ERROR_NONE_MAPPED,
     HERO_REASON_NONE,
     "Windows found the account and holds no name for its security identifier (system error {number})"},
    {HERO_USERS_WHY_ACCOUNT_REFUSED, HERO_USERS_AT_ACCOUNT, HERO_USERS_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "Windows refused the lookup of the account (system error {number})"},

    /* `ConvertStringSidToSidW`, its page's two codes, and `CopySid`. */
    {HERO_USERS_WHY_NOT_A_SID, HERO_USERS_AT_SID, HERO_USERS_INVALID, true, ERROR_INVALID_SID,
     ERROR_INVALID_PARAMETER,
     "Windows reads no security identifier in it: an id here is `S-1-` and the numbers after it (system error "
     "{number})"},
    {HERO_USERS_WHY_SID_REFUSED, HERO_USERS_AT_SID, HERO_USERS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "Windows refused the security identifier written (system error {number})"},

    /* `NetUserGetLocalGroups`, its page's codes: of the local machine
     * (`servername` NULL), level 0 and `LG_INCLUDE_INDIRECT`, every group
     * asked for (`MAX_PREFERRED_LENGTH`). */
    {HERO_USERS_WHY_LOCAL_NO_USER, HERO_USERS_AT_LOCAL_GROUPS, HERO_USERS_NOT_FOUND, true, NERR_UserNotFound,
     HERO_REASON_NONE,
     "Windows' list of the machine's groups holds no user of that name, though its account lookup found one "
     "(system error {number})"},
    {HERO_USERS_WHY_LOCAL_DENIED, HERO_USERS_AT_LOCAL_GROUPS, HERO_USERS_DENIED, true, ERROR_ACCESS_DENIED,
     HERO_REASON_NONE, "Windows does not let this program read the user's groups (system error {number})"},
    {HERO_USERS_WHY_LOCAL_NO_CONTROLLER, HERO_USERS_AT_LOCAL_GROUPS, HERO_USERS_OTHER, true, NERR_DCNotFound,
     HERO_REASON_NONE,
     "the domain controller that holds the user's groups could not be found (system error {number})"},
    {HERO_USERS_WHY_LOCAL_FORM, HERO_USERS_AT_LOCAL_GROUPS, HERO_USERS_OTHER, false, ERROR_INVALID_LEVEL,
     ERROR_INVALID_PARAMETER,
     "Windows refused the form of the request, which this layer writes as its page asks (system error "
     "{number})"},
    {HERO_USERS_WHY_LOCAL_MORE, HERO_USERS_AT_LOCAL_GROUPS, HERO_USERS_OTHER, false, ERROR_MORE_DATA,
     HERO_REASON_NONE,
     "Windows held more groups than it handed, which it never does when every group is asked for (system "
     "error {number})"},
    {HERO_USERS_WHY_LOCAL_SERVER, HERO_USERS_AT_LOCAL_GROUPS, HERO_USERS_OTHER, false, RPC_S_SERVER_UNAVAILABLE,
     HERO_REASON_NONE,
     "Windows found no server to ask, where this layer asks the machine it runs on (system error {number})"},
    {HERO_USERS_WHY_LOCAL_REFUSED, HERO_USERS_AT_LOCAL_GROUPS, HERO_USERS_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "Windows refused the user's groups (system error {number})"},
#else
    /* The layer's own bounds and checks. */
    {HERO_USERS_WHY_RECORD_LONG, HERO_USERS_AT_LAYER, HERO_USERS_LIMIT, true, 0, HERO_REASON_NONE,
     "the system's record is longer than the 16 MiB this layer reads one into (system error {number})"},
    {HERO_USERS_WHY_GROUPS_MANY, HERO_USERS_AT_LAYER, HERO_USERS_LIMIT, false, 0, HERO_REASON_NONE,
     "the user is in more groups than the 1,048,576 this layer reads, more than any system lets a user be in"},
    {HERO_USERS_WHY_NOT_AN_ID, HERO_USERS_AT_LAYER, HERO_USERS_INVALID, true, 0, HERO_REASON_NONE,
     "an id here is a number from 0 to 4,294,967,295, written in digits alone"},
    {HERO_USERS_WHY_CHANGE_UNHELD, HERO_USERS_AT_LAYER, HERO_USERS_OTHER, true, 0, HERO_REASON_NONE,
     "the system answered every change, and a real or effective id of this process is still not the user's: "
     "the process may be changed in part, and must end"},
    {HERO_USERS_WHY_CHANGE_UNDONE, HERO_USERS_AT_LAYER, HERO_USERS_OTHER, true, 0, HERO_REASON_NONE,
     "this process could take root back after the change, its saved id still root's: the change did not hold, "
     "and the process must end"},

    /* What every lookup and change may meet: getpwnam(3)'s and getgrnam(3)'s
     * on Linux; on Darwin open(2)'s, socket(2)'s and connect(2)'s, which its
     * pages inherit. */
    {HERO_USERS_WHY_NO_MEMORY, HERO_USERS_AT_EVERY, HERO_USERS_LIMIT, true, ENOMEM, HERO_REASON_NONE,
     "the system had no memory left for the call (system error {number})"},
    {HERO_USERS_WHY_NO_DESCRIPTOR, HERO_USERS_AT_EVERY, HERO_USERS_LIMIT, true, EMFILE, HERO_REASON_NONE,
     "this program holds as many descriptors as it may open, and the system's record needed one more to be "
     "read (system error {number})"},
    {HERO_USERS_WHY_NO_OPEN_FILE, HERO_USERS_AT_EVERY, HERO_USERS_LIMIT, true, ENFILE, HERO_REASON_NONE,
     "the system holds as many open files as it allows, and its record needed one more to be read (system "
     "error {number})"},
    {HERO_USERS_WHY_INTERRUPTED, HERO_USERS_AT_EVERY, HERO_USERS_OTHER, false, EINTR, HERO_REASON_NONE,
     "a signal came while the system was asked, and the layer asks again: never a failure (system error "
     "{number})"},
    {HERO_USERS_WHY_UNREAD, HERO_USERS_AT_EVERY, HERO_USERS_OTHER, true, EIO, HERO_REASON_NONE,
     "the system could not read its record of users or groups: an input or output error (system error "
     "{number})"},
#if defined(__linux__)
    /* EPERM is one of the numbers Linux's pages count as no record found. */
    {HERO_USERS_WHY_RECORDS_DENIED, HERO_USERS_AT_EVERY, HERO_USERS_DENIED, true, EACCES, HERO_REASON_NONE,
     "the system does not let this program read its record of users or groups (system error {number})"},
#else
    {HERO_USERS_WHY_RECORDS_DENIED, HERO_USERS_AT_EVERY, HERO_USERS_DENIED, true, EACCES, EPERM,
     "the system does not let this program read its record of users or groups (system error {number})"},
    {HERO_USERS_WHY_NO_BUFFERS, HERO_USERS_AT_EVERY, HERO_USERS_LIMIT, true, ENOBUFS, HERO_REASON_NONE,
     "the system had no buffer space left to reach the directory its records are kept in (system error "
     "{number})"},
#endif
    {HERO_USERS_WHY_USER_REFUSED, HERO_USERS_AT_USER, HERO_USERS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system's record of users refused the lookup (system error {number})"},
    {HERO_USERS_WHY_GROUP_REFUSED, HERO_USERS_AT_GROUP, HERO_USERS_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the system's record of groups refused the lookup (system error {number})"},

    /* The change, run as root alone. `initgroups`: Linux's EPERM, *the
     * calling process has insufficient privilege*, root without the right to
     * set groups as a container may withhold it; Darwin's, *the caller's
     * effective UID is not zero*, never met here. Nothing of the process is
     * changed yet. */
#if defined(__linux__)
    {HERO_USERS_WHY_GROUPS_DENIED, HERO_USERS_AT_SET_GROUPS, HERO_USERS_DENIED, true, EPERM, HERO_REASON_NONE,
     "the system does not let this process set its groups: it runs as root without the right to, as in a "
     "container that withholds it, or a rule of this system's keeps it; nothing of the process was changed "
     "(system error {number})"},
#else
    {HERO_USERS_WHY_GROUPS_DENIED, HERO_USERS_AT_SET_GROUPS, HERO_USERS_DENIED, false, EPERM, HERO_REASON_NONE,
     "the system does not let this process set its groups: it runs as root without the right to, as in a "
     "container that withholds it, or a rule of this system's keeps it; nothing of the process was changed "
     "(system error {number})"},
#endif
    {HERO_USERS_WHY_GROUPS_REFUSED, HERO_USERS_AT_SET_GROUPS, HERO_USERS_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE,
     "the system refused to set this process's groups to the user's; nothing of the process was changed "
     "(system error {number})"},

    /* `setgid`, its groups the user's already: EPERM, root without
     * CAP_SETGID on Linux, never met on Darwin as root; EINVAL, an id the
     * system does not take (Linux: not valid in this user namespace). */
    {HERO_USERS_WHY_GROUP_SET_DENIED, HERO_USERS_AT_SET_GROUP, HERO_USERS_DENIED,
#if defined(__linux__)
     true,
#else
     false,
#endif
     EPERM, HERO_REASON_NONE,
     "the system does not let this process take the user's group: it runs as root without the right to, as in "
     "a container that withholds it, or a rule of this system's keeps it; its groups are the user's already, "
     "so the process is changed in part and must end (system error {number})"},
    {HERO_USERS_WHY_GROUP_SET_INVALID, HERO_USERS_AT_SET_GROUP, HERO_USERS_OTHER, true, EINVAL, HERO_REASON_NONE,
     "the user's group id is none this system takes for a process, as in a user namespace that maps no such "
     "id; its groups are the user's already, so the process is changed in part and must end (system error "
     "{number})"},
    {HERO_USERS_WHY_GROUP_SET_REFUSED, HERO_USERS_AT_SET_GROUP, HERO_USERS_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE,
     "the system refused this process the user's group; its groups are the user's already, so the process is "
     "changed in part and must end (system error {number})"},

    /* `setuid`, its groups and group the user's already: EPERM and EINVAL
     * as `setgid`'s; Linux's EAGAIN, *a temporary failure allocating the
     * necessary kernel data structures*. */
    {HERO_USERS_WHY_USER_SET_DENIED, HERO_USERS_AT_SET_USER, HERO_USERS_DENIED,
#if defined(__linux__)
     true,
#else
     false,
#endif
     EPERM, HERO_REASON_NONE,
     "the system does not let this process take the user's id: it runs as root without the right to, as in a "
     "container that withholds it, or a rule of this system's keeps it; its groups and its group are the "
     "user's already, so the process is changed in part and must end (system error {number})"},
    {HERO_USERS_WHY_USER_SET_INVALID, HERO_USERS_AT_SET_USER, HERO_USERS_OTHER, true, EINVAL, HERO_REASON_NONE,
     "the user's id is none this system takes for a process, as in a user namespace that maps no such id; its "
     "groups and its group are the user's already, so the process is changed in part and must end (system "
     "error {number})"},
#if defined(__linux__)
    {HERO_USERS_WHY_USER_SET_AGAIN, HERO_USERS_AT_SET_USER, HERO_USERS_LIMIT, true, EAGAIN, HERO_REASON_NONE,
     "the system had no room just then for this process to become the user; its groups and its group are the "
     "user's already, so the process is changed in part and must end (system error {number})"},
#endif
    {HERO_USERS_WHY_USER_SET_REFUSED, HERO_USERS_AT_SET_USER, HERO_USERS_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE,
     "the system refused this process the user's id; its groups and its group are the user's already, so the "
     "process is changed in part and must end (system error {number})"},
#endif
};

#define HERO_USERS_REASONS (sizeof hero_users_reasons / sizeof hero_users_reasons[0])

/* The failure of the reason `why`, the platform's number `os`: its row's
 * kind, `HERO_USERS_OTHER` where this platform holds no row for it. */
static int64_t hero_users_fail_why(int64_t why, int64_t os) {
    const hero_reason *row = hero_reason_row(hero_users_reasons, HERO_USERS_REASONS, why);

    hero_users_kind = row != NULL ? row->kind : HERO_USERS_OTHER;
    hero_users_os = os;
    hero_users_why = row != NULL ? why : 0;
    return -1;
}

/* The reason the platform's number `code` is at `stage`. */
static int64_t hero_users_reason(int64_t stage, int64_t code) {
    return hero_reason_of(hero_users_reasons, HERO_USERS_REASONS, stage, code);
}

/* The failure the platform's number `code` is at `stage`. */
static int64_t hero_users_failed_at(int64_t stage, int64_t code) {
    return hero_users_fail_why(hero_users_reason(stage, code), code);
}

int64_t hero_users_last_why(void) {
    return hero_users_why;
}

int64_t hero_users_whys(void) {
    return (int64_t)HERO_USERS_REASONS;
}

int64_t hero_users_why_at(int64_t row) {
    return row >= 0 && (uint64_t)row < HERO_USERS_REASONS ? hero_users_reasons[row].why : 0;
}

int64_t hero_users_why_of(int64_t stage, int64_t number) {
    return hero_users_reason(stage, number);
}

int64_t hero_users_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises) {
    return hero_reason_kind(hero_reason_row(hero_users_reasons, HERO_USERS_REASONS, why), stage, number, arises);
}

int64_t hero_users_why_words(int64_t why, int64_t number, void *buffer, uint64_t count) {
    return hero_reason_words(hero_reason_row(hero_users_reasons, HERO_USERS_REASONS, why), number, buffer, count);
}

/* An answer on its way into the caller's buffer: the buffer and its bytes,
 * and how many bytes the answer has so far, written or not. */
typedef struct {
    unsigned char *room;
    uint64_t count;
    uint64_t used;
    /* The answer's count no longer fits 64 bits. */
    bool over;
} hero_users_fill;

static hero_users_fill hero_users_into(void *buffer, uint64_t count) {
    hero_users_fill f;

    f.room = buffer;
    f.count = count;
    f.used = 0;
    f.over = false;
    return f;
}

/* `n` more bytes of the answer: written where all of them fit behind the ones
 * before, counted either way, so nothing lands past the buffer. */
static void hero_users_put(hero_users_fill *f, const void *bytes, size_t n) {
    if (n > 0 && f->used <= f->count && (uint64_t)n <= f->count - f->used) {
        memcpy(f->room + f->used, bytes, n);
    }
    if (__builtin_add_overflow(f->used, (uint64_t)n, &f->used)) {
        f->over = true;
    }
}

/* What a fill form answers: the bytes of the whole answer. */
static int64_t hero_users_filled(const hero_users_fill *f) {
    if (f->over || f->used > (uint64_t)INT64_MAX) {
        return hero_users_fail_why(HERO_USERS_WHY_COUNT_OVER, 0);
    }
    hero_users_fine();
    return (int64_t)f->used;
}

/* One field: `n` bytes and the zero byte that ends them; an empty field is
 * `n` of 0, the zero byte alone. */
static void hero_users_field(hero_users_fill *f, const char *bytes, size_t n) {
    hero_users_put(f, bytes, n);
    hero_users_put(f, "", 1);
}

/* What a call needs of its arguments before it asks the system anything. */
static bool hero_users_room(const char *key, const void *buffer, uint64_t count) {
    return key != NULL && key[0] != '\0' && (buffer != NULL || count == 0);
}

#if !defined(_WIN32)

static void hero_users_decimal(hero_users_fill *f, uint64_t value) {
    char digits[21];
    size_t n = 0;

    do {
        digits[sizeof digits - 2 - n] = (char)('0' + (int)(value % 10u));
        value /= 10u;
        n += 1;
    } while (value > 0);
    digits[sizeof digits - 1] = '\0';
    hero_users_put(f, digits + sizeof digits - 1 - n, n + 1);
}

/* The most room a record of a user or a group is read into: the system tells
 * `ERANGE` while the room is short, and a group with every user of a large
 * directory in it is some megabytes. */
#define HERO_USERS_RECORD_MOST ((size_t)16 << 20)

typedef struct {
    char *room;
    size_t size;
} hero_users_scratch;

/* The room doubled (4096 bytes the first time), the old bytes not kept: the
 * record is read again. 0, or -1 with the reason set: the record still too
 * long at the most, the system's ERANGE told (`HERO_USERS_WHY_RECORD_LONG`),
 * or no memory left for the room. Until 2026-12-05 both were one failure,
 * told ENOMEM, which the system never said of the first. */
static int64_t hero_users_widen(hero_users_scratch *s) {
    size_t size = s->size == 0 ? 4096 : s->size * 2;

    if (size > HERO_USERS_RECORD_MOST) {
        return hero_users_fail_why(HERO_USERS_WHY_RECORD_LONG, ERANGE);
    }
    if (s->room != NULL) {
        hero_layer_free(s->room);
        s->room = NULL;
        s->size = 0;
    }
    s->room = hero_layer_alloc(size);
    if (s->room == NULL) {
        return hero_users_failed_at(HERO_USERS_AT_EVERY, ENOMEM);
    }
    s->size = size;
    return 0;
}

static void hero_users_scratch_free(hero_users_scratch *s) {
    if (s->room != NULL) {
        hero_layer_free(s->room);
    }
    s->room = NULL;
    s->size = 0;
}

/* The id `text` writes, digits alone, as the 32-bit number POSIX ids are:
 * false for anything else. */
static bool hero_users_number(const char *text, uint64_t *out) {
    uint64_t value = 0;
    size_t n = 0;

    for (; text[n] >= '0' && text[n] <= '9'; n += 1) {
        value = value * 10u + (uint64_t)(text[n] - '0');
        if (n >= 10) {
            return false;
        }
    }
    if (n == 0 || text[n] != '\0' || value > (uint64_t)UINT32_MAX) {
        return false;
    }
    *out = value;
    return true;
}

/* Whether the number a lookup answered says that the record is not there.
 * Linux's getpwnam(3) and getgrnam(3) count *0 or ENOENT or ESRCH or EBADF or
 * EPERM or ...* so; Darwin's pages say only 0 with no result is no entry,
 * and every other number an error of the directory (open(2)'s, connect(2)'s),
 * and this Mac answered 0 for a user and a group no record holds (measured
 * 2026-12-05, `logs/b41/errno-sys/users/probe/`). Until then Darwin read
 * those errors as no user. Another POSIX system is read as Linux is. */
static bool hero_users_absent(int code) {
#if defined(__APPLE__)
    return code == 0;
#else
    return code == 0 || code == ENOENT || code == ESRCH || code == EBADF || code == EPERM;
#endif
}

/* The record of the user a lookup names, found and copied: its name, home and
 * ids. Answers 1 where found, 0 where there is none, -1 with the kind set. The
 * name and the home are copied into `name` and `home`, `size` bytes each, and
 * cut at that. */
typedef struct {
    uint32_t uid;
    uint32_t gid;
    char name[1024];
    char home[4096];
} hero_users_user;

static int hero_users_find_user(const char *key, bool by_id, hero_users_user *out) {
    uint64_t number = 0;
    hero_users_scratch s = {NULL, 0};

    if (by_id && !hero_users_number(key, &number)) {
        return (int)hero_users_fail_why(HERO_USERS_WHY_NOT_AN_ID, 0);
    }
    if (hero_users_widen(&s) != 0) {
        return -1;
    }
    for (;;) {
        struct passwd record;
        struct passwd *result = NULL;
        int code = 0;

        memset(&record, 0, sizeof record);
        code = by_id ? getpwuid_r((uid_t)number, &record, s.room, s.size, &result) : getpwnam_r(key, &record, s.room, s.size, &result);
        /* A signal is no refusal: the lookup is asked again (until
         * 2026-12-05 it failed, the system's number told bare). */
        if (code == EINTR) {
            continue;
        }
        if (code == ERANGE) {
            if (hero_users_widen(&s) != 0) {
                hero_users_scratch_free(&s);
                return -1;
            }
            continue;
        }
        if (code != 0 && !hero_users_absent(code)) {
            hero_users_scratch_free(&s);
            return (int)hero_users_failed_at(HERO_USERS_AT_USER, code);
        }
        if (result == NULL) {
            hero_users_scratch_free(&s);
            return 0;
        }
        out->uid = (uint32_t)record.pw_uid;
        out->gid = (uint32_t)record.pw_gid;
        out->name[0] = '\0';
        out->home[0] = '\0';
        if (record.pw_name != NULL) {
            strncat(out->name, record.pw_name, sizeof out->name - 1);
        }
        if (record.pw_dir != NULL) {
            strncat(out->home, record.pw_dir, sizeof out->home - 1);
        }
        hero_users_scratch_free(&s);
        return 1;
    }
}

typedef struct {
    uint32_t gid;
    char name[1024];
} hero_users_group;

/* The record of the group a lookup names, as above. */
static int hero_users_find_group(const char *key, bool by_id, hero_users_group *out) {
    uint64_t number = 0;
    hero_users_scratch s = {NULL, 0};

    if (by_id && !hero_users_number(key, &number)) {
        return (int)hero_users_fail_why(HERO_USERS_WHY_NOT_AN_ID, 0);
    }
    if (hero_users_widen(&s) != 0) {
        return -1;
    }
    for (;;) {
        struct group record;
        struct group *result = NULL;
        int code = 0;

        memset(&record, 0, sizeof record);
        code = by_id ? getgrgid_r((gid_t)number, &record, s.room, s.size, &result) : getgrnam_r(key, &record, s.room, s.size, &result);
        /* A signal is no refusal: the lookup is asked again (until
         * 2026-12-05 it failed, the system's number told bare). */
        if (code == EINTR) {
            continue;
        }
        if (code == ERANGE) {
            if (hero_users_widen(&s) != 0) {
                hero_users_scratch_free(&s);
                return -1;
            }
            continue;
        }
        if (code != 0 && !hero_users_absent(code)) {
            hero_users_scratch_free(&s);
            return (int)hero_users_failed_at(HERO_USERS_AT_GROUP, code);
        }
        if (result == NULL) {
            hero_users_scratch_free(&s);
            return 0;
        }
        out->gid = (uint32_t)record.gr_gid;
        out->name[0] = '\0';
        if (record.gr_name != NULL) {
            strncat(out->name, record.gr_name, sizeof out->name - 1);
        }
        hero_users_scratch_free(&s);
        return 1;
    }
}

static int64_t hero_users_user_of(const char *key, bool by_id, void *buffer, uint64_t count) {
    hero_users_fill f = hero_users_into(buffer, count);
    hero_users_user found;
    int read = 0;

    if (!hero_users_room(key, buffer, count)) {
        return hero_users_fail(HERO_USERS_INVALID, 0);
    }
    read = hero_users_find_user(key, by_id, &found);
    if (read < 0) {
        return -1;
    }
    if (read == 0) {
        return hero_users_fail_why(HERO_USERS_WHY_NO_USER, 0);
    }
    hero_users_decimal(&f, found.uid);
    hero_users_field(&f, found.name, strlen(found.name));
    hero_users_decimal(&f, found.gid);
    hero_users_field(&f, found.home, strlen(found.home));
    return hero_users_filled(&f);
}

static int64_t hero_users_group_of(const char *key, bool by_id, void *buffer, uint64_t count) {
    hero_users_fill f = hero_users_into(buffer, count);
    hero_users_group found;
    int read = 0;

    if (!hero_users_room(key, buffer, count)) {
        return hero_users_fail(HERO_USERS_INVALID, 0);
    }
    read = hero_users_find_group(key, by_id, &found);
    if (read < 0) {
        return -1;
    }
    if (read == 0) {
        return hero_users_fail_why(HERO_USERS_WHY_NO_GROUP, 0);
    }
    hero_users_decimal(&f, found.gid);
    hero_users_field(&f, found.name, strlen(found.name));
    return hero_users_filled(&f);
}

int64_t hero_users_user_named(const char *name, void *buffer, uint64_t count) {
    return hero_users_user_of(name, false, buffer, count);
}

int64_t hero_users_user_identified(const char *id, void *buffer, uint64_t count) {
    return hero_users_user_of(id, true, buffer, count);
}

int64_t hero_users_group_named(const char *name, void *buffer, uint64_t count) {
    return hero_users_group_of(name, false, buffer, count);
}

int64_t hero_users_group_identified(const char *id, void *buffer, uint64_t count) {
    return hero_users_group_of(id, true, buffer, count);
}

/* The system's own slot for a group id in `getgrouplist`: Darwin's is an
 * `int`, every other system's a `gid_t`. */
#if defined(__APPLE__)
typedef int hero_users_slot;
#else
typedef gid_t hero_users_slot;
#endif

/* The most groups one user is read with. Linux allows 65,536 a process. */
#define HERO_USERS_GROUPS_MOST ((size_t)1 << 20)

typedef struct {
    uint32_t gid;
    size_t at;
} hero_users_ranked;

static int hero_users_ranked_order(const void *left, const void *right) {
    const hero_users_ranked *a = left;
    const hero_users_ranked *b = right;

    if (a->gid != b->gid) {
        return a->gid < b->gid ? -1 : 1;
    }
    return (a->at > b->at) - (a->at < b->at);
}

/* The ids of the groups of the user named `name` whose primary group is
 * `base`, in the system's order and each once: `getgrouplist` into room that
 * is doubled until it holds them all. The ids are in `*ids`, counted in `*n`,
 * the caller's to give back with `hero_layer_free`. */
static int64_t hero_users_group_ids(const char *name, uint32_t base, uint32_t **ids, size_t *n) {
    size_t room = 64;
    hero_users_slot *slots = NULL;
    uint32_t *kept = NULL;
    hero_users_ranked *ranked = NULL;
    unsigned char *skip = NULL;
    size_t total = 0;
    size_t used = 0;
    int64_t answer = 0;

    for (;;) {
        int count = (int)room;
        int got = 0;

        if (room > HERO_USERS_GROUPS_MOST || room > (size_t)INT32_MAX || room > SIZE_MAX / sizeof *slots) {
            return hero_users_fail_why(HERO_USERS_WHY_GROUPS_MANY, 0);
        }
        slots = hero_layer_alloc(room * sizeof *slots);
        if (slots == NULL) {
            return hero_users_failed_at(HERO_USERS_AT_EVERY, ENOMEM);
        }
        got = getgrouplist(name, (hero_users_slot)base, slots, &count);
        if (got >= 0 && count >= 0 && (size_t)count <= room) {
            total = (size_t)count;
            break;
        }
        hero_layer_free(slots);
        slots = NULL;
        room = (count > 0 && (size_t)count > room) ? (size_t)count : room * 2;
    }
    kept = hero_layer_alloc((total == 0 ? 1 : total) * sizeof *kept);
    ranked = hero_layer_alloc((total == 0 ? 1 : total) * sizeof *ranked);
    skip = hero_layer_alloc_zero(total == 0 ? 1 : total, 1);
    if (kept == NULL || ranked == NULL || skip == NULL) {
        answer = hero_users_failed_at(HERO_USERS_AT_EVERY, ENOMEM);
    } else {
        for (size_t i = 0; i < total; i += 1) {
            ranked[i].gid = (uint32_t)slots[i];
            ranked[i].at = i;
        }
        qsort(ranked, total, sizeof *ranked, hero_users_ranked_order);
        /* Of the entries of one id, the first in the system's order is kept. */
        for (size_t i = 1; i < total; i += 1) {
            if (ranked[i].gid == ranked[i - 1].gid) {
                skip[ranked[i].at] = 1;
            }
        }
        for (size_t i = 0; i < total; i += 1) {
            if (skip[i] == 0) {
                kept[used] = (uint32_t)slots[i];
                used += 1;
            }
        }
    }
    if (slots != NULL) {
        hero_layer_free(slots);
    }
    if (ranked != NULL) {
        hero_layer_free(ranked);
    }
    if (skip != NULL) {
        hero_layer_free(skip);
    }
    if (answer != 0) {
        if (kept != NULL) {
            hero_layer_free(kept);
        }
        return -1;
    }
    *ids = kept;
    *n = used;
    return 0;
}

/* `value` as decimal digits in `out`, 11 bytes at least, a C string. */
static void hero_users_gid_text(uint32_t value, char *out) {
    char reversed[11];
    size_t r = 0;
    size_t at = 0;

    do {
        reversed[r++] = (char)('0' + (int)(value % 10u));
        value /= 10u;
    } while (value > 0);
    while (r > 0) {
        out[at++] = reversed[--r];
    }
    out[at] = '\0';
}

int64_t hero_users_groups_of(const char *name, void *buffer, uint64_t count) {
    hero_users_fill f = hero_users_into(buffer, count);
    hero_users_user user;
    uint32_t *ids = NULL;
    size_t n = 0;
    int read = 0;

    if (!hero_users_room(name, buffer, count)) {
        return hero_users_fail(HERO_USERS_INVALID, 0);
    }
    read = hero_users_find_user(name, false, &user);
    if (read < 0) {
        return -1;
    }
    if (read == 0) {
        return hero_users_fail_why(HERO_USERS_WHY_NO_USER, 0);
    }
    if (hero_users_group_ids(name, user.gid, &ids, &n) != 0) {
        return -1;
    }
    for (size_t i = 0; i < n; i += 1) {
        hero_users_group group;
        char text[16];
        int found = 0;

        hero_users_gid_text(ids[i], text);
        found = hero_users_find_group(text, true, &group);
        if (found < 0) {
            hero_layer_free(ids);
            return -1;
        }
        hero_users_decimal(&f, ids[i]);
        hero_users_field(&f, found > 0 ? group.name : "", found > 0 ? strlen(group.name) : 0);
    }
    hero_layer_free(ids);
    return hero_users_filled(&f);
}

int64_t hero_users_change(const char *name) {
    hero_users_user user;
    int read = 0;

    if (!hero_users_room(name, NULL, 0)) {
        return hero_users_fail(HERO_USERS_INVALID, 0);
    }
    read = hero_users_find_user(name, false, &user);
    if (read < 0) {
        return -1;
    }
    if (read == 0) {
        return hero_users_fail_why(HERO_USERS_WHY_NO_USER, 0);
    }
    if (geteuid() != 0) {
        /* Nothing to give up and nothing the system lets this process take. */
        if ((uint32_t)getuid() == user.uid && (uint32_t)geteuid() == user.uid && (uint32_t)getgid() == user.gid && (uint32_t)getegid() == user.gid) {
            hero_users_fine();
            return 0;
        }
        return hero_users_fail(HERO_USERS_DENIED, EPERM);
    }
    /* Groups first and the user last: a process that has given up root cannot
     * set its groups. */
    /* Each call's refusal is told by its stage's row, which says what of the
     * process is changed already: nothing after `initgroups`, its groups
     * after `setgid`, its groups and group after `setuid`. */
    if (initgroups(name, (hero_users_slot)user.gid) != 0) {
        int code = errno;

        return hero_users_failed_at(HERO_USERS_AT_SET_GROUPS, code);
    }
    if (setgid((gid_t)user.gid) != 0) {
        int code = errno;

        return hero_users_failed_at(HERO_USERS_AT_SET_GROUP, code);
    }
    if (setuid((uid_t)user.uid) != 0) {
        int code = errno;

        return hero_users_failed_at(HERO_USERS_AT_SET_USER, code);
    }
    if ((uint32_t)getuid() != user.uid || (uint32_t)geteuid() != user.uid || (uint32_t)getgid() != user.gid || (uint32_t)getegid() != user.gid) {
        return hero_users_fail_why(HERO_USERS_WHY_CHANGE_UNHELD, 0);
    }
    /* A process whose saved id is still root could take it back: where the
     * user is not root, asking for root must be refused, or the drop did not
     * hold. */
    if (user.uid != 0 && (setuid(0) == 0 || seteuid(0) == 0)) {
        return hero_users_fail_why(HERO_USERS_WHY_CHANGE_UNDONE, 0);
    }
    hero_users_fine();
    return 0;
}

#else

/* The units `text` holds as a C string of UTF-16, strictly: false, with the
 * kind set, for bytes that are not UTF-8. The memory is the caller's to give
 * back with `hero_layer_free`. */
static WCHAR *hero_users_utf16(const char *text) {
    int units = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, NULL, 0);
    WCHAR *wide = NULL;

    if (units <= 0) {
        hero_users_failed_at(HERO_USERS_AT_TEXT, (int64_t)GetLastError());
        return NULL;
    }
    wide = hero_layer_alloc((size_t)units * sizeof *wide);
    if (wide == NULL) {
        hero_users_failed_at(HERO_USERS_AT_EVERY, ERROR_NOT_ENOUGH_MEMORY);
        return NULL;
    }
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, wide, units) != units) {
        DWORD code = GetLastError();

        hero_layer_free(wide);
        hero_users_failed_at(HERO_USERS_AT_TEXT, (int64_t)code);
        return NULL;
    }
    return wide;
}

/* `units` UTF-16 units written as one field: a pair as its one character, and
 * a unit that is half of no pair as the three bytes its own number takes, so
 * nothing is replaced (as `hero_sys.c` writes its own). */
static void hero_users_wide(hero_users_fill *f, const WCHAR *wide, size_t units) {
    for (size_t i = 0; i < units; i += 1) {
        uint32_t c = (uint32_t)wide[i];
        unsigned char b[4];
        size_t n = 0;

        if (c >= 0xD800u && c <= 0xDBFFu && i + 1 < units) {
            uint32_t low = (uint32_t)wide[i + 1];

            if (low >= 0xDC00u && low <= 0xDFFFu) {
                c = 0x10000u + ((c - 0xD800u) << 10) + (low - 0xDC00u);
                i += 1;
            }
        }
        if (c < 0x80u) {
            b[n++] = (unsigned char)c;
        } else if (c < 0x800u) {
            b[n++] = (unsigned char)(0xC0u | (c >> 6));
            b[n++] = (unsigned char)(0x80u | (c & 0x3Fu));
        } else if (c < 0x10000u) {
            b[n++] = (unsigned char)(0xE0u | (c >> 12));
            b[n++] = (unsigned char)(0x80u | ((c >> 6) & 0x3Fu));
            b[n++] = (unsigned char)(0x80u | (c & 0x3Fu));
        } else {
            b[n++] = (unsigned char)(0xF0u | (c >> 18));
            b[n++] = (unsigned char)(0x80u | ((c >> 12) & 0x3Fu));
            b[n++] = (unsigned char)(0x80u | ((c >> 6) & 0x3Fu));
            b[n++] = (unsigned char)(0x80u | (c & 0x3Fu));
        }
        hero_users_put(f, b, n);
    }
    hero_users_put(f, "", 1);
}

/* An account: its SID, in memory the caller gives back, what the system says
 * it is, and its name without a domain. */
typedef struct {
    PSID sid;
    SID_NAME_USE use;
    WCHAR name[1024];
    size_t name_units;
} hero_users_account;

static void hero_users_account_free(hero_users_account *a) {
    if (a->sid != NULL) {
        hero_layer_free(a->sid);
    }
    a->sid = NULL;
}

/* The name of the account `a.sid` is, read into `a`, and what kind of account
 * it is; false with the kind set where the system gives none. */
static bool hero_users_account_named(hero_users_account *a) {
    WCHAR domain[1024];
    DWORD name_units = (DWORD)(sizeof a->name / sizeof a->name[0]);
    DWORD domain_units = (DWORD)(sizeof domain / sizeof domain[0]);

    if (!LookupAccountSidW(NULL, a->sid, a->name, &name_units, domain, &domain_units, &a->use)) {
        DWORD code = GetLastError();

        hero_users_failed_at(HERO_USERS_AT_ACCOUNT, (int64_t)code);
        return false;
    }
    a->name_units = (size_t)name_units;
    return true;
}

/* The account `wname` names (`user`, `DOMAIN\user`, `user@domain`): 1 where
 * found and read into `a`, 0 where none has the name, -1 with the kind set. */
static int hero_users_find_by_name(const WCHAR *wname, hero_users_account *a) {
    DWORD sid_bytes = 0;
    DWORD domain_units = 0;
    WCHAR *domain = NULL;
    BOOL got = FALSE;
    DWORD code = 0;

    memset(a, 0, sizeof *a);
    (void)LookupAccountNameW(NULL, wname, NULL, &sid_bytes, NULL, &domain_units, &a->use);
    code = GetLastError();
    if (code == ERROR_NONE_MAPPED) {
        return 0;
    }
    if (code != ERROR_INSUFFICIENT_BUFFER || sid_bytes == 0) {
        return (int)hero_users_failed_at(HERO_USERS_AT_ACCOUNT, (int64_t)code);
    }
    a->sid = hero_layer_alloc(sid_bytes);
    domain = hero_layer_alloc(((size_t)domain_units + 1) * sizeof *domain);
    if (a->sid == NULL || domain == NULL) {
        hero_users_account_free(a);
        if (domain != NULL) {
            hero_layer_free(domain);
        }
        return (int)hero_users_failed_at(HERO_USERS_AT_EVERY, ERROR_NOT_ENOUGH_MEMORY);
    }
    got = LookupAccountNameW(NULL, wname, a->sid, &sid_bytes, domain, &domain_units, &a->use);
    code = GetLastError();
    hero_layer_free(domain);
    if (!got) {
        hero_users_account_free(a);
        return code == ERROR_NONE_MAPPED ? 0 : (int)hero_users_failed_at(HERO_USERS_AT_ACCOUNT, (int64_t)code);
    }
    if (!hero_users_account_named(a)) {
        hero_users_account_free(a);
        return -1;
    }
    return 1;
}

/* The account whose security identifier `text` writes: 1, 0 or -1 as above;
 * `HERO_USERS_INVALID` for text that is no SID. */
static int hero_users_find_by_id(const char *text, hero_users_account *a) {
    WCHAR *wide = hero_users_utf16(text);
    PSID given = NULL;
    DWORD bytes = 0;

    memset(a, 0, sizeof *a);
    if (wide == NULL) {
        return -1;
    }
    if (!ConvertStringSidToSidW(wide, &given)) {
        DWORD code = GetLastError();

        hero_layer_free(wide);
        return (int)hero_users_failed_at(HERO_USERS_AT_SID, (int64_t)code);
    }
    hero_layer_free(wide);
    bytes = GetLengthSid(given);
    a->sid = hero_layer_alloc(bytes);
    if (a->sid == NULL) {
        (void)LocalFree(given);
        return (int)hero_users_failed_at(HERO_USERS_AT_EVERY, ERROR_NOT_ENOUGH_MEMORY);
    }
    /* Until 2026-12-05 a refusal of `CopySid` was told as no memory. */
    if (!CopySid(bytes, a->sid, given)) {
        DWORD code = GetLastError();

        hero_users_account_free(a);
        (void)LocalFree(given);
        return (int)hero_users_failed_at(HERO_USERS_AT_SID, (int64_t)code);
    }
    (void)LocalFree(given);
    if (!hero_users_account_named(a)) {
        DWORD code = (DWORD)hero_users_os;
        int none = code == ERROR_NONE_MAPPED;

        hero_users_account_free(a);
        return none ? 0 : -1;
    }
    return 1;
}

/* Whether `a` is a user: an account of kind user, or one of the service
 * accounts (`S-1-5-18`, `-19`, `-20`) the system counts as well-known groups
 * and that own processes. */
static bool hero_users_is_user(const hero_users_account *a) {
    SID_IDENTIFIER_AUTHORITY nt = SECURITY_NT_AUTHORITY;

    if (a->use == SidTypeUser) {
        return true;
    }
    if (a->use == SidTypeWellKnownGroup && memcmp(GetSidIdentifierAuthority(a->sid), &nt, sizeof nt) == 0 && *GetSidSubAuthorityCount(a->sid) == 1) {
        DWORD rid = *GetSidSubAuthority(a->sid, 0);

        return rid == 18 || rid == 19 || rid == 20;
    }
    return false;
}

static bool hero_users_is_group(const hero_users_account *a) {
    return a->use == SidTypeGroup || a->use == SidTypeAlias || a->use == SidTypeWellKnownGroup;
}

/* The text of `sid` as one field: `S-1-5-...`. */
static void hero_users_sid_field(hero_users_fill *f, PSID sid) {
    WCHAR *text = NULL;

    if (!ConvertSidToStringSidW(sid, &text)) {
        hero_users_field(f, "", 0);
        return;
    }
    hero_users_wide(f, text, wcslen(text));
    (void)LocalFree(text);
}

/* The primary group of the user `a` as one field, empty where the machine's own
 * accounts do not hold it: the group's relative id, which `NetUserGetInfo` tells,
 * in the place of the user's own in the user's SID. */
static void hero_users_group_field(hero_users_fill *f, const hero_users_account *a) {
    USER_INFO_4 *info = NULL;
    PSID group = NULL;
    DWORD bytes = 0;
    UCHAR parts = 0;

    if (a->use != SidTypeUser || NetUserGetInfo(NULL, a->name, 4, (LPBYTE *)&info) != NERR_Success || info == NULL) {
        hero_users_field(f, "", 0);
        return;
    }
    bytes = GetLengthSid(a->sid);
    parts = *GetSidSubAuthorityCount(a->sid);
    group = hero_layer_alloc(bytes);
    if (group == NULL || parts == 0 || !CopySid(bytes, group, a->sid)) {
        if (group != NULL) {
            hero_layer_free(group);
        }
        (void)NetApiBufferFree(info);
        hero_users_field(f, "", 0);
        return;
    }
    *GetSidSubAuthority(group, (DWORD)parts - 1) = info->usri4_primary_group_id;
    (void)NetApiBufferFree(info);
    hero_users_sid_field(f, group);
    hero_layer_free(group);
}

/* The user's home as one field: the folder of the profile the machine keeps
 * for the SID, empty where it keeps none (the user has never logged on). */
static void hero_users_home_field(hero_users_fill *f, PSID sid) {
    static const WCHAR base[] = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\ProfileList\\";
    WCHAR key[512];
    WCHAR home[4096];
    DWORD bytes = (DWORD)sizeof home;
    WCHAR *text = NULL;

    if (!ConvertSidToStringSidW(sid, &text)) {
        hero_users_field(f, "", 0);
        return;
    }
    if (wcslen(text) + sizeof base / sizeof base[0] >= sizeof key / sizeof key[0]) {
        (void)LocalFree(text);
        hero_users_field(f, "", 0);
        return;
    }
    wcscpy(key, base);
    wcscat(key, text);
    (void)LocalFree(text);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, key, L"ProfileImagePath", RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, NULL, home, &bytes) != ERROR_SUCCESS || bytes < sizeof(WCHAR)) {
        hero_users_field(f, "", 0);
        return;
    }
    hero_users_wide(f, home, wcsnlen(home, sizeof home / sizeof home[0]));
}

static int hero_users_find(const char *key, bool by_id, hero_users_account *a) {
    WCHAR *wide = NULL;
    int found = 0;

    if (by_id) {
        return hero_users_find_by_id(key, a);
    }
    wide = hero_users_utf16(key);
    if (wide == NULL) {
        return -1;
    }
    found = hero_users_find_by_name(wide, a);
    hero_layer_free(wide);
    return found;
}

static int64_t hero_users_user_of(const char *key, bool by_id, void *buffer, uint64_t count) {
    hero_users_fill f = hero_users_into(buffer, count);
    hero_users_account a;
    int found = 0;

    if (!hero_users_room(key, buffer, count)) {
        return hero_users_fail(HERO_USERS_INVALID, 0);
    }
    found = hero_users_find(key, by_id, &a);
    if (found < 0) {
        return -1;
    }
    if (found == 0) {
        return hero_users_fail_why(HERO_USERS_WHY_NO_USER, 0);
    }
    if (!hero_users_is_user(&a)) {
        hero_users_account_free(&a);
        return hero_users_fail_why(HERO_USERS_WHY_NOT_A_USER, 0);
    }
    hero_users_sid_field(&f, a.sid);
    hero_users_wide(&f, a.name, a.name_units);
    hero_users_group_field(&f, &a);
    hero_users_home_field(&f, a.sid);
    hero_users_account_free(&a);
    return hero_users_filled(&f);
}

static int64_t hero_users_group_of(const char *key, bool by_id, void *buffer, uint64_t count) {
    hero_users_fill f = hero_users_into(buffer, count);
    hero_users_account a;
    int found = 0;

    if (!hero_users_room(key, buffer, count)) {
        return hero_users_fail(HERO_USERS_INVALID, 0);
    }
    found = hero_users_find(key, by_id, &a);
    if (found < 0) {
        return -1;
    }
    if (found == 0) {
        return hero_users_fail_why(HERO_USERS_WHY_NO_GROUP, 0);
    }
    if (!hero_users_is_group(&a)) {
        hero_users_account_free(&a);
        return hero_users_fail_why(HERO_USERS_WHY_NOT_A_GROUP, 0);
    }
    hero_users_sid_field(&f, a.sid);
    hero_users_wide(&f, a.name, a.name_units);
    hero_users_account_free(&a);
    return hero_users_filled(&f);
}

int64_t hero_users_user_named(const char *name, void *buffer, uint64_t count) {
    return hero_users_user_of(name, false, buffer, count);
}

int64_t hero_users_user_identified(const char *id, void *buffer, uint64_t count) {
    return hero_users_user_of(id, true, buffer, count);
}

int64_t hero_users_group_named(const char *name, void *buffer, uint64_t count) {
    return hero_users_group_of(name, false, buffer, count);
}

int64_t hero_users_group_identified(const char *id, void *buffer, uint64_t count) {
    return hero_users_group_of(id, true, buffer, count);
}

/* `NetUserGetLocalGroups` names the machine's groups the user belongs to,
 * through a group of a domain as well (`LG_INCLUDE_INDIRECT`); each name is
 * turned into its SID by the account lookup. A group that goes between the two
 * calls is left out. */
int64_t hero_users_groups_of(const char *name, void *buffer, uint64_t count) {
    hero_users_fill f = hero_users_into(buffer, count);
    hero_users_account user;
    LOCALGROUP_USERS_INFO_0 *groups = NULL;
    DWORD read = 0;
    DWORD total = 0;
    NET_API_STATUS status = 0;
    WCHAR *wide = NULL;
    int found = 0;

    if (!hero_users_room(name, buffer, count)) {
        return hero_users_fail(HERO_USERS_INVALID, 0);
    }
    wide = hero_users_utf16(name);
    if (wide == NULL) {
        return -1;
    }
    found = hero_users_find_by_name(wide, &user);
    if (found < 0) {
        hero_layer_free(wide);
        return -1;
    }
    if (found == 0 || !hero_users_is_user(&user)) {
        if (found > 0) {
            hero_users_account_free(&user);
        }
        hero_layer_free(wide);
        return hero_users_fail_why(found == 0 ? HERO_USERS_WHY_NO_USER : HERO_USERS_WHY_NOT_A_USER, 0);
    }
    hero_users_account_free(&user);
    status = NetUserGetLocalGroups(NULL, wide, 0, LG_INCLUDE_INDIRECT, (LPBYTE *)&groups, MAX_PREFERRED_LENGTH, &read, &total);
    hero_layer_free(wide);
    if (status != NERR_Success) {
        return hero_users_failed_at(HERO_USERS_AT_LOCAL_GROUPS, (int64_t)status);
    }
    for (DWORD i = 0; i < read; i += 1) {
        hero_users_account group;
        int member = hero_users_find_by_name(groups[i].lgrui0_name, &group);

        if (member < 0) {
            (void)NetApiBufferFree(groups);
            return -1;
        }
        if (member == 0) {
            continue;
        }
        hero_users_sid_field(&f, group.sid);
        hero_users_wide(&f, group.name, group.name_units);
        hero_users_account_free(&group);
    }
    (void)NetApiBufferFree(groups);
    return hero_users_filled(&f);
}

/* A Windows process keeps the user it started as: a thread takes another
 * user's rights only with that user's password, which no call here is given.
 * The name is judged first, as every other call of this file judges it, so
 * that only a request that could have been honoured elsewhere is `unsupported`:
 * an empty name is `invalid` and a name that is no user's is `not_found`, the
 * kinds the other platforms answer. */
int64_t hero_users_change(const char *name) {
    hero_users_account user;
    WCHAR *wide = NULL;
    int found = 0;

    if (!hero_users_room(name, NULL, 0)) {
        return hero_users_fail(HERO_USERS_INVALID, 0);
    }
    wide = hero_users_utf16(name);
    if (wide == NULL) {
        return -1;
    }
    found = hero_users_find_by_name(wide, &user);
    hero_layer_free(wide);
    if (found < 0) {
        return -1;
    }
    if (found == 0) {
        return hero_users_fail_why(HERO_USERS_WHY_NO_USER, 0);
    }
    if (!hero_users_is_user(&user)) {
        hero_users_account_free(&user);
        return hero_users_fail_why(HERO_USERS_WHY_NOT_A_USER, 0);
    }
    hero_users_account_free(&user);
    return hero_users_fail(HERO_USERS_UNSUPPORTED, 0);
}

#endif
