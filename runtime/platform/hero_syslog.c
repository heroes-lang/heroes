/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_syslog.c — the system's own log behind `hero_syslog.h`
 * (M-rebel-library, 2026-11-24; spec § 13). Each call opens what it needs and
 * gives it back before it answers, so nothing outlives the call: a datagram
 * socket made for one send, an `os_log_t` made for one line, an event source
 * registered for one event.
 *
 * THE DATAGRAM never waits: a log whose queue is full is told, since a
 * program that blocks on its log is a program that has stopped serving. A
 * journal entry too long for one datagram goes, as the journal's native
 * protocol asks, as an empty datagram carrying one sealed memory file. Why a
 * call failed is one table's row (below, `hero_syslog_reasons`).
 */

#include "hero_syslog.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#if defined(_WIN32)
#include <windows.h>
/* The event log's and the registry's functions are advapi32's, named here as
 * every member names its own libraries (2026-11-25: until then this member
 * linked only through the runtime object's own directive, `parts/replace.c`). */
#if defined(_MSC_VER)
#pragma comment(lib, "advapi32.lib")
#endif
#else
#include <errno.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <os/log.h>
#endif
#if defined(__linux__)
/* `memfd_create` and the seals are declared by glibc under `_GNU_SOURCE`
 * alone, which a member that includes its own header first cannot define:
 * the call is asked by its number, its flags are the kernel's own header's,
 * and the seals the kernel's numbers as glibc's `bits/fcntl-linux.h` and the
 * kernel's `linux/fcntl.h` write them (read from the Linux arm64 image on
 * 2026-11-24). */
#include <linux/memfd.h>
#include <sys/syscall.h>
#if !defined(F_ADD_SEALS)
#define F_ADD_SEALS 1033
#define F_SEAL_SEAL 0x0001
#define F_SEAL_SHRINK 0x0002
#define F_SEAL_GROW 0x0004
#define F_SEAL_WRITE 0x0008
#endif
#endif
#endif

/* The layer's one shape of a table of reasons, after the member's own
 * header. */
#include "hero_layer_reasons.h"

static _Thread_local int64_t hero_syslog_kind;
static _Thread_local int64_t hero_syslog_os;
static _Thread_local char hero_syslog_words[192];
/* The reason of the last failure, a row of `hero_syslog_reasons` below, 0
 * for a refusal of an argument or of a log this system has not. */
static _Thread_local int64_t hero_syslog_why;

/* A refusal of the layer's own that no row holds: an argument, a log this
 * system has not; its words are the whole of it. */
static int64_t hero_syslog_fail(int64_t kind, int64_t os, const char *words) {
    hero_syslog_kind = kind;
    hero_syslog_os = os;
    hero_syslog_why = 0;
    hero_syslog_words[0] = '\0';
    if (words != NULL) {
        (void)snprintf(hero_syslog_words, sizeof hero_syslog_words, "%s", words);
    }
    return -1;
}

static int64_t hero_syslog_done(void) {
    hero_syslog_kind = HERO_SYSLOG_OK;
    hero_syslog_os = 0;
    hero_syslog_why = 0;
    hero_syslog_words[0] = '\0';
    return 0;
}

/* -- why a call failed: the one table ------------------------------------- */

/* **EVERY REASON A CALL OF THIS MEMBER FAILS FOR, ITS KIND AND ITS WORDS, IN
 * ONE TABLE** (lane b41-errno-sys, 2026-12-04; lane b41-errno-net's shape,
 * `platform/hero_layer_reasons.h`). Until then `hero_syslog_kind_of` gave a
 * number its kind and Rebel's face one sentence for all of them, *the system
 * refused: error number N*, under a message that named the log's name and
 * never its socket's path: a socket file nothing received on, a regular file,
 * a folder and a stream's socket at the path were all `not_found`, a path
 * through a file and a path that loops `failed`, Darwin's full queue and a
 * line longer than its 2,048-byte datagram `limit` with no word of either, a
 * path too long *empty or longer than an address holds*, a line too long *an
 * empty subsystem, a level outside 0 to 7, or a line too long*, and on Linux
 * a full descriptor table at the journal's memory file `failed`. Each row here
 * is one reason, its stage, its number, its kind, whether a call can meet it,
 * and its words.
 *
 * THE SOURCES, READ 2026-12-04: on Darwin the macOS 27.2.1 SDK's socket(2)
 * (March 18, 2015), fcntl(2) (August 12, 2021), send(2) (February 21, 1994)
 * and connect(2) (March 18, 2015), whose UNIX-domain reasons an unconnected
 * datagram's `sendto` meets as it names its peer, and os_log_create(3) (June
 * 2, 2016: *a valid, non-NULL object is always returned*); on Linux
 * man-pages 6.9.1, Debian 13.8's `manpages-dev` in the image
 * `heroes-linux-gtk:arm64`: socket(2), send(2) (`sendto` and `sendmsg`),
 * unix(7), memfd_create(2), write(2) and fcntl(2), and systemd 257.13's
 * systemd-journald.service(8); on Windows Microsoft's pages of
 * `RegisterEventSourceW`, `ReportEventW`, `RegCreateKeyExW` and
 * `RegDeleteKeyW` (updated 2025-07-01), the numbers mingw-w64's `winerror.h`
 * as zig 0.15.2 carries it. The pages of the registry list no number; the
 * rows of its stages are the numbers this member read until then.
 *
 * MEASURED THE SAME DAY by a C probe of each shape of path, on this Mac and
 * in that image as root and as `nobody` (`logs/b41/errno-sys/syslog/probe/`):
 * nothing there, or a dangling link, `ENOENT`; a regular file, a folder, a
 * FIFO and `/dev/null` Darwin's `ENOTSOCK` and Linux's `ECONNREFUSED`, its
 * number for a socket file nothing receives on as well, so a send refused
 * either way asks the path (`hero_syslog_refused`, `HERO_SYSLOG_AT_PATH`), as
 * `hero_ipc.c`'s connect does (defect 2609); a stream's socket `EPROTOTYPE`;
 * a path through a file `ENOTDIR`; links that loop `ELOOP`; a folder on the
 * path not searchable, or the socket not writable, `EACCES` (not as root); a
 * datagram of 2,049 bytes or more Darwin's `EMSGSIZE`, before the path is
 * looked at, and Linux's above 212,960 bytes (`net.core.wmem_default`
 * 212,992 less 32); a receiver's full queue Darwin's `ENOBUFS` and Linux's
 * `EAGAIN`.
 *
 * NOT ROWS, told by their stage's last row with their number: the reasons of
 * send(2) and connect(2) a local datagram socket made for one send cannot
 * meet, a network's (`EHOSTUNREACH`, `ENETDOWN`, `ENETUNREACH`,
 * `EADDRNOTAVAIL`, `EAFNOSUPPORT`), a connection's (`EISCONN`, `ENOTCONN`,
 * `EDESTADDRREQ`, `EPIPE`, `ECONNRESET`, `EALREADY`, `EINPROGRESS`,
 * `ETIMEDOUT`, `EADDRINUSE`), and Linux's credentials (`EPERM` of a `struct
 * ucred`, `ESRCH`) no send of this member carries. */
#if defined(__APPLE__)
#define HERO_SYSLOG_PATH_ROOM "103 bytes"
_Static_assert(sizeof(((struct sockaddr_un *)0)->sun_path) == 104, "the words of HERO_SYSLOG_WHY_PATH_LONG");
#elif defined(__linux__)
#define HERO_SYSLOG_PATH_ROOM "107 bytes"
_Static_assert(sizeof(((struct sockaddr_un *)0)->sun_path) == 108, "the words of HERO_SYSLOG_WHY_PATH_LONG");
#endif

static const hero_reason hero_syslog_reasons[] = {
#if defined(_WIN32)
    /* The layer's own bounds. */
    {HERO_SYSLOG_WHY_LINE_LONG, HERO_SYSLOG_AT_LAYER, HERO_SYSLOG_INVALID, true, 0, HERO_REASON_NONE,
     "the line is longer than the 31,839 bytes this layer hands the Event Log, the most `ReportEventW` takes of "
     "one string"},
    {HERO_SYSLOG_WHY_LINE_MEMORY, HERO_SYSLOG_AT_LAYER, HERO_SYSLOG_LIMIT, true, 0, HERO_REASON_NONE,
     "the system had no memory left for the line's copy in UTF-16"},
    /* Every stage. */
    {HERO_SYSLOG_WHY_NO_MEMORY, HERO_SYSLOG_AT_EVERY, HERO_SYSLOG_LIMIT, true, ERROR_NOT_ENOUGH_MEMORY,
     ERROR_OUTOFMEMORY, "the system had no memory left for the event or the registry (system error {number})"},
    /* The event: `RegisterEventSourceW`, `ReportEventW`. The first does not
     * fail for a source nobody registered: its page says the Application
     * log is used, the event shown without its description. */
    {HERO_SYSLOG_WHY_EVENT_DENIED, HERO_SYSLOG_AT_EVENT, HERO_SYSLOG_DENIED, true, ERROR_ACCESS_DENIED,
     HERO_REASON_NONE,
     "the Event Log refuses this program the source: Windows keeps the Security log, and its sources, for itself "
     "(system error {number})"},
    {HERO_SYSLOG_WHY_EVENT_PARAMETER, HERO_SYSLOG_AT_EVENT, HERO_SYSLOG_OTHER, true, ERROR_INVALID_PARAMETER,
     HERO_REASON_NONE,
     "the Event Log refused a part of the event as not valid, or the event as too large (system error {number})"},
    {HERO_SYSLOG_WHY_EVENT_TOO_LARGE, HERO_SYSLOG_AT_EVENT, HERO_SYSLOG_OTHER, false, RPC_S_INVALID_BOUND,
     RPC_X_BAD_STUB_DATA,
     "the Event Log refused the event's raw data as larger than it takes, and this layer hands it none (system "
     "error {number})"},
    {HERO_SYSLOG_WHY_EVENT_REFUSED, HERO_SYSLOG_AT_EVENT, HERO_SYSLOG_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the Event Log refused the event (system error {number})"},
    /* A source registered, under HKEY_LOCAL_MACHINE. The disposition of a
     * key that stood is no error: its row's number is 0. */
    {HERO_SYSLOG_WHY_INSTALL_DENIED, HERO_SYSLOG_AT_INSTALL, HERO_SYSLOG_DENIED, true, ERROR_ACCESS_DENIED,
     HERO_REASON_NONE,
     "this program may not write the source's key under HKEY_LOCAL_MACHINE: registering a source needs the "
     "administrator's rights, which it does not run with (system error {number})"},
    {HERO_SYSLOG_WHY_SOURCE_TAKEN, HERO_SYSLOG_AT_INSTALL, HERO_SYSLOG_EXISTS, true, 0, HERO_REASON_NONE,
     "a source of that name is registered under the Application log already"},
    {HERO_SYSLOG_WHY_INSTALL_REFUSED, HERO_SYSLOG_AT_INSTALL, HERO_SYSLOG_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the registry refused the source's key or its values (system error {number})"},
    /* A source removed. */
    {HERO_SYSLOG_WHY_NO_SOURCE, HERO_SYSLOG_AT_REMOVE, HERO_SYSLOG_NOT_FOUND, true, ERROR_FILE_NOT_FOUND,
     HERO_REASON_NONE, "no source of that name is registered under the Application log (system error {number})"},
    {HERO_SYSLOG_WHY_REMOVE_DENIED, HERO_SYSLOG_AT_REMOVE, HERO_SYSLOG_DENIED, true, ERROR_ACCESS_DENIED,
     HERO_REASON_NONE,
     "this program may not delete the source's key under HKEY_LOCAL_MACHINE: removing a source needs the "
     "administrator's rights, which it does not run with (system error {number})"},
    {HERO_SYSLOG_WHY_REMOVE_REFUSED, HERO_SYSLOG_AT_REMOVE, HERO_SYSLOG_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the registry refused to delete the source's key (system error {number})"},
#else
    /* The layer's own bounds. */
#if defined(HERO_SYSLOG_PATH_ROOM)
    {HERO_SYSLOG_WHY_PATH_LONG, HERO_SYSLOG_AT_LAYER, HERO_SYSLOG_INVALID, true, 0, HERO_REASON_NONE,
     "the socket's path is longer than the " HERO_SYSLOG_PATH_ROOM " a local socket's address holds on this "
     "system"},
#else
    {HERO_SYSLOG_WHY_PATH_LONG, HERO_SYSLOG_AT_LAYER, HERO_SYSLOG_INVALID, true, 0, HERO_REASON_NONE,
     "the socket's path is longer than a local socket's address holds on this system"},
#endif
#if defined(__APPLE__)
    {HERO_SYSLOG_WHY_LINE_LONG, HERO_SYSLOG_AT_LAYER, HERO_SYSLOG_INVALID, true, 0, HERO_REASON_NONE,
     "the line is longer than the 31,839 bytes this layer hands the unified log in one entry"},
#endif
    {HERO_SYSLOG_WHY_DATAGRAM_CUT, HERO_SYSLOG_AT_LAYER, HERO_SYSLOG_OTHER, false, 0, HERO_REASON_NONE,
     "the system sent part of the datagram, which it never does of a local one: it goes whole or not at all"},

    /* Every stage. */
#if defined(__linux__)
    {HERO_SYSLOG_WHY_NO_DESCRIPTOR, HERO_SYSLOG_AT_EVERY, HERO_SYSLOG_LIMIT, true, EMFILE, HERO_REASON_NONE,
     "this program holds as many descriptors as it may open, and the write needed one more, for its socket or "
     "the journal's memory file (system error {number})"},
#else
    {HERO_SYSLOG_WHY_NO_DESCRIPTOR, HERO_SYSLOG_AT_EVERY, HERO_SYSLOG_LIMIT, true, EMFILE, HERO_REASON_NONE,
     "this program holds as many descriptors as it may open, and the write needed one more, for its socket "
     "(system error {number})"},
#endif
    {HERO_SYSLOG_WHY_NO_OPEN_FILE, HERO_SYSLOG_AT_EVERY, HERO_SYSLOG_LIMIT, true, ENFILE, HERO_REASON_NONE,
     "the system holds as many open files as it allows, and the write needed one more (system error {number})"},
    {HERO_SYSLOG_WHY_NO_MEMORY, HERO_SYSLOG_AT_EVERY, HERO_SYSLOG_LIMIT, true, ENOMEM, HERO_REASON_NONE,
     "the system had no memory left for the write (system error {number})"},
    {HERO_SYSLOG_WHY_INTERRUPTED, HERO_SYSLOG_AT_EVERY, HERO_SYSLOG_OTHER, false, EINTR, HERO_REASON_NONE,
     "a signal came while the system was asked, and the layer asks again: never a failure (system error "
     "{number})"},
    {HERO_SYSLOG_WHY_FAULT, HERO_SYSLOG_AT_EVERY, HERO_SYSLOG_OTHER, false, EFAULT, HERO_REASON_NONE,
     "the system was handed an address outside this process, which this layer never hands it (system error "
     "{number})"},
    {HERO_SYSLOG_WHY_BAD_DESCRIPTOR, HERO_SYSLOG_AT_EVERY, HERO_SYSLOG_OTHER, false, EBADF, HERO_REASON_NONE,
     "the system was handed a descriptor that is not open, which this layer never hands it: what a write opens "
     "is its own until it answers (system error {number})"},
    {HERO_SYSLOG_WHY_BAD_ARGUMENT, HERO_SYSLOG_AT_EVERY, HERO_SYSLOG_OTHER, false, EINVAL, HERO_REASON_NONE,
     "the system refused an argument this layer hands it valid: a local datagram socket, flags it knows, and a "
     "path within an address (system error {number})"},

    /* The socket a datagram is sent from: socket(2), and fcntl(2)'s
     * F_GETFD, F_SETFD, F_GETFL and F_SETFL on it, which answer `EBADF`
     * alone of what this layer asks. */
    {HERO_SYSLOG_WHY_SOCKET_DENIED, HERO_SYSLOG_AT_SOCKET, HERO_SYSLOG_DENIED, true, EACCES, EPERM,
     "the system refuses this program a local socket, a rule of its own keeping it from one (system error "
     "{number})"},
    {HERO_SYSLOG_WHY_SOCKET_BUFFERS, HERO_SYSLOG_AT_SOCKET, HERO_SYSLOG_LIMIT, true, ENOBUFS, HERO_REASON_NONE,
     "the system had no buffer space left for a new socket (system error {number})"},
    {HERO_SYSLOG_WHY_SOCKET_KIND, HERO_SYSLOG_AT_SOCKET, HERO_SYSLOG_OTHER, false, EAFNOSUPPORT, EPROTONOSUPPORT,
     "the system has no local datagram socket, which every system this layer sends from has (system error "
     "{number})"},
    {HERO_SYSLOG_WHY_SOCKET_REFUSED, HERO_SYSLOG_AT_SOCKET, HERO_SYSLOG_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the system refused the local socket a write is sent from (system error {number})"},

    /* The datagram sent to the path: `sendto`, Linux's `sendmsg`. */
    {HERO_SYSLOG_WHY_NOTHING, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_NOT_FOUND, true, ENOENT, HERO_REASON_NONE,
     "nothing is at the path, or a folder on it is missing: no log's socket stands there (system error "
     "{number})"},
    {HERO_SYSLOG_WHY_THROUGH_FILE, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_NOT_FOUND, true, ENOTDIR, HERO_REASON_NONE,
     "the path runs through a file as if it were a folder, so no log's socket stands there (system error "
     "{number})"},
    {HERO_SYSLOG_WHY_LOOPS, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_INVALID, true, ELOOP, HERO_REASON_NONE,
     "the path cannot be followed: it runs through links that loop, or through more links than the system "
     "follows (system error {number})"},
    {HERO_SYSLOG_WHY_NAME_LONG, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_INVALID, true, ENAMETOOLONG, HERO_REASON_NONE,
     "the path, once its links are followed, holds a name longer than this system takes, or is longer than it "
     "takes (system error {number})"},
    {HERO_SYSLOG_WHY_DENIED, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_DENIED, true, EACCES, EPERM,
     "this program may not write to the socket: it is not this user's to write, a folder on its path is not "
     "this user's to search, or a rule of the system's keeps the program from it (system error {number})"},
    {HERO_SYSLOG_WHY_CLOSED, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_CLOSED, true, ECONNREFUSED, HERO_REASON_NONE,
     "a socket file stands at the path and nothing receives on it: the program that made it has stopped, and "
     "the file stays (system error {number})"},
#if defined(__APPLE__)
    {HERO_SYSLOG_WHY_NOT_A_SOCKET, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_INVALID, true, ENOTSOCK, HERO_REASON_NONE,
     "what stands at the path is no socket, so no log receives there (system error {number})"},
#else
    {HERO_SYSLOG_WHY_NOT_A_SOCKET, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_OTHER, false, ENOTSOCK, HERO_REASON_NONE,
     "the system was handed a descriptor that is no socket, which this layer never hands it (system error "
     "{number})"},
#endif
    {HERO_SYSLOG_WHY_STREAM, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_INVALID, true, EPROTOTYPE, HERO_REASON_NONE,
     "the socket at the path is a stream's, which takes connections, and a log's socket takes datagrams (system "
     "error {number})"},
#if defined(__APPLE__)
    {HERO_SYSLOG_WHY_TOO_LONG, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_LIMIT, true, EMSGSIZE, HERO_REASON_NONE,
     "the line in its log's form is longer than this system carries in one local datagram, 2,048 bytes as "
     "Darwin's `net.local.dgram.maxdgram` stands unless it was changed (system error {number})"},
    {HERO_SYSLOG_WHY_QUEUE_FULL, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_LIMIT, true, ENOBUFS, EAGAIN,
     "the socket's queue is full, whatever receives on it not having taken what was sent before, or the system "
     "had no buffer left for the datagram; a write never waits (system error {number})"},
#elif defined(__linux__)
    {HERO_SYSLOG_WHY_TOO_LONG, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_LIMIT, true, EMSGSIZE, HERO_REASON_NONE,
     "the line in its log's form is longer than this system carries in one local datagram, its socket's send "
     "buffer less 32 bytes: 212,960 bytes as Linux's `net.core.wmem_default` stands unless it was changed "
     "(system error {number})"},
    {HERO_SYSLOG_WHY_QUEUE_FULL, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_LIMIT, true, EAGAIN, HERO_REASON_NONE,
     "the socket's queue is full, whatever receives on it not having taken what was sent before; a write never "
     "waits (system error {number})"},
    {HERO_SYSLOG_WHY_SEND_BUFFERS, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_LIMIT, true, ENOBUFS, HERO_REASON_NONE,
     "the system had no buffer space left for the datagram (system error {number})"},
    /* unix(7): *the number of "in-flight" file descriptors exceeds the
     * RLIMIT_NOFILE resource limit*, the memory file handed over one. */
    {HERO_SYSLOG_WHY_IN_FLIGHT, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_LIMIT, true, ETOOMANYREFS, HERO_REASON_NONE,
     "this user has as many descriptors in flight through local sockets as its open-files limit allows, and the "
     "journal's memory file would be one more (system error {number})"},
#else
    {HERO_SYSLOG_WHY_TOO_LONG, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_LIMIT, true, EMSGSIZE, HERO_REASON_NONE,
     "the line in its log's form is longer than this system carries in one local datagram (system error "
     "{number})"},
    {HERO_SYSLOG_WHY_QUEUE_FULL, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_LIMIT, true, EAGAIN, ENOBUFS,
     "the socket's queue is full, whatever receives on it not having taken what was sent before, or the system "
     "had no buffer left for the datagram; a write never waits (system error {number})"},
#endif
    {HERO_SYSLOG_WHY_UNREAD_PATH, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_OTHER, true, EIO, HERO_REASON_NONE,
     "the system could not read the path: an input or output error (system error {number})"},
    {HERO_SYSLOG_WHY_FLAGS, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_OTHER, false, EOPNOTSUPP, HERO_REASON_NONE,
     "the system refused the send's flags, which this layer passes only where the system has them (system error "
     "{number})"},
    {HERO_SYSLOG_WHY_SEND_REFUSED, HERO_SYSLOG_AT_SEND, HERO_SYSLOG_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to send the datagram to the socket (system error {number})"},

    /* What stands at the path, asked once the send was refused: the words
     * carry the send's number. */
    {HERO_SYSLOG_WHY_PATH_FOLDER, HERO_SYSLOG_AT_PATH, HERO_SYSLOG_IS_A_DIRECTORY, true, 0, HERO_REASON_NONE,
     "a folder stands at the path, where a log's socket would be (system error {number})"},
    {HERO_SYSLOG_WHY_PATH_NOT_A_SOCKET, HERO_SYSLOG_AT_PATH, HERO_SYSLOG_INVALID, true, 0, HERO_REASON_NONE,
     "what stands at the path is no socket, a file, a FIFO or a device, and no log receives on it (system "
     "error {number})"},

#if defined(__linux__)
    /* The journal's sealed memory file: memfd_create(2), write(2), fcntl(2)'s
     * F_ADD_SEALS. write(2)'s `EDQUOT` and `EIO` are a disk's, and the file
     * is in memory; its `EAGAIN` a descriptor that does not block's. */
    {HERO_SYSLOG_WHY_FILE_TOO_BIG, HERO_SYSLOG_AT_MEMORY, HERO_SYSLOG_LIMIT, true, EFBIG, HERO_REASON_NONE,
     "the journal entry is longer than this process may write to a file, its limit of a file's size (system "
     "error {number})"},
    {HERO_SYSLOG_WHY_FILE_NO_ROOM, HERO_SYSLOG_AT_MEMORY, HERO_SYSLOG_LIMIT, true, ENOSPC, HERO_REASON_NONE,
     "the system had no room left for the journal's memory file (system error {number})"},
    {HERO_SYSLOG_WHY_MEMORY_SEALS, HERO_SYSLOG_AT_MEMORY, HERO_SYSLOG_OTHER, false, EPERM, EBUSY,
     "the system refused the memory file's seals, which this layer asks of a file it made sealable, holds open "
     "for writing and maps nowhere (system error {number})"},
    {HERO_SYSLOG_WHY_MEMORY_UNWRITTEN, HERO_SYSLOG_AT_MEMORY, HERO_SYSLOG_OTHER, false, 0, HERO_REASON_NONE,
     "the system wrote none of the journal entry into its memory file, which it never answers of a file in "
     "memory"},
    {HERO_SYSLOG_WHY_MEMORY_REFUSED, HERO_SYSLOG_AT_MEMORY, HERO_SYSLOG_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE,
     "the system refused the memory file a journal entry too long for one datagram is sent in (system error "
     "{number})"},
#endif
#if defined(__APPLE__)
    {HERO_SYSLOG_WHY_UNIFIED_NONE, HERO_SYSLOG_AT_UNIFIED, HERO_SYSLOG_OTHER, false, 0, HERO_REASON_NONE,
     "the unified log made no log object, which its page says it never fails to make"},
#endif
#endif
};

#define HERO_SYSLOG_REASONS (sizeof hero_syslog_reasons / sizeof hero_syslog_reasons[0])

/* The failure of the reason `why`, the platform's number `os`: its row's
 * kind, `HERO_SYSLOG_OTHER` where this platform holds no row for it. */
static int64_t hero_syslog_fail_why(int64_t why, int64_t os) {
    const hero_reason *row = hero_reason_row(hero_syslog_reasons, HERO_SYSLOG_REASONS, why);

    hero_syslog_kind = row != NULL ? row->kind : HERO_SYSLOG_OTHER;
    hero_syslog_os = os;
    hero_syslog_why = row != NULL ? why : 0;
    hero_syslog_words[0] = '\0';
    return -1;
}

/* The reason the platform's number `code` is at `stage`. */
static int64_t hero_syslog_reason(int64_t stage, int64_t code) {
    return hero_reason_of(hero_syslog_reasons, HERO_SYSLOG_REASONS, stage, code);
}

/* The failure the platform's number `code` is at `stage`. */
static int64_t hero_syslog_failed_at(int64_t stage, int64_t code) {
    return hero_syslog_fail_why(hero_syslog_reason(stage, code), code);
}

int64_t hero_syslog_last_error(void) {
    return hero_syslog_kind;
}

int64_t hero_syslog_last_os_error(void) {
    return hero_syslog_os;
}

int64_t hero_syslog_last_message(void *buffer, uint64_t n) {
    uint64_t length = (uint64_t)strlen(hero_syslog_words);

    if (buffer != NULL && n >= length) {
        memcpy(buffer, hero_syslog_words, (size_t)length);
    }
    return (int64_t)length;
}

int64_t hero_syslog_last_why(void) {
    return hero_syslog_why;
}

int64_t hero_syslog_whys(void) {
    return (int64_t)HERO_SYSLOG_REASONS;
}

int64_t hero_syslog_why_at(int64_t row) {
    return row >= 0 && (uint64_t)row < HERO_SYSLOG_REASONS ? hero_syslog_reasons[row].why : 0;
}

int64_t hero_syslog_why_of(int64_t stage, int64_t number) {
    return hero_syslog_reason(stage, number);
}

int64_t hero_syslog_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises) {
    return hero_reason_kind(hero_reason_row(hero_syslog_reasons, HERO_SYSLOG_REASONS, why), stage, number, arises);
}

int64_t hero_syslog_why_words(int64_t why, int64_t number, void *buffer, uint64_t count) {
    return hero_reason_words(hero_reason_row(hero_syslog_reasons, HERO_SYSLOG_REASONS, why), number, buffer, count);
}

int64_t hero_syslog_has(int64_t what) {
#if defined(_WIN32)
    return what == HERO_SYSLOG_HAS_EVENT_LOG ? 1 : 0;
#elif defined(__APPLE__)
    return what == HERO_SYSLOG_HAS_DATAGRAM || what == HERO_SYSLOG_HAS_UNIFIED ? 1 : 0;
#else
    return what == HERO_SYSLOG_HAS_DATAGRAM ? 1 : 0;
#endif
}

/* -- the datagram ------------------------------------------------------------ */

#if defined(_WIN32)

int64_t hero_syslog_send(const char *path, const void *data, uint64_t count, int64_t sealed) {
    (void)path;
    (void)data;
    (void)count;
    (void)sealed;
    return hero_syslog_fail(HERO_SYSLOG_UNSUPPORTED, 0, "Windows has no syslog socket and no journal");
}

#else

/* A send to `path` refused with `code`: told by what stands at the path where
 * the number does not say it, Darwin's `ENOTSOCK` for anything that is no
 * socket and Linux's `ECONNREFUSED` for that and for a socket file nothing
 * receives on alike (measured 2026-12-04, above). `stat`, since the send
 * follows a link as it does: a folder, anything else that is no socket; a
 * socket file, and a path that cannot be asked, keep the number's own row. */
static int64_t hero_syslog_refused(const char *path, int code) {
    struct stat info;

    if ((code == ENOTSOCK || code == ECONNREFUSED) && stat(path, &info) == 0 && !S_ISSOCK(info.st_mode)) {
        return hero_syslog_fail_why(S_ISDIR(info.st_mode) ? HERO_SYSLOG_WHY_PATH_FOLDER : HERO_SYSLOG_WHY_PATH_NOT_A_SOCKET,
                                    (int64_t)code);
    }
    return hero_syslog_failed_at(HERO_SYSLOG_AT_SEND, (int64_t)code);
}

/* A local datagram socket, close-on-exec and never blocking; -1 with the
 * failure named. */
static int hero_syslog_socket(void) {
    int fd = socket(AF_UNIX, SOCK_DGRAM, 0);

    if (fd < 0) {
        (void)hero_syslog_failed_at(HERO_SYSLOG_AT_SOCKET, (int64_t)errno);
        return -1;
    }
    int flags = fcntl(fd, F_GETFD);
    int status = fcntl(fd, F_GETFL);

    if (flags < 0 || status < 0 || fcntl(fd, F_SETFD, flags | FD_CLOEXEC) != 0 || fcntl(fd, F_SETFL, status | O_NONBLOCK) != 0) {
        int code = errno;

        (void)close(fd);
        (void)hero_syslog_failed_at(HERO_SYSLOG_AT_SOCKET, (int64_t)code);
        return -1;
    }
#if defined(SO_NOSIGPIPE)
    int one = 1;

    (void)setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, (socklen_t)sizeof one);
#endif
    return fd;
}

#if defined(__linux__)
/* The journal's way for an entry too long for a datagram: the bytes in a
 * memory file, sealed against every change, sent as the one descriptor of an
 * empty datagram. 0, or -1 with the failure named. */
static int64_t hero_syslog_send_sealed(int fd, const struct sockaddr_un *address, socklen_t size, const void *data, uint64_t count) {
    int memory = (int)syscall(SYS_memfd_create, "hero-journal", (unsigned int)(MFD_CLOEXEC | MFD_ALLOW_SEALING));

    if (memory < 0) {
        return hero_syslog_failed_at(HERO_SYSLOG_AT_MEMORY, (int64_t)errno);
    }
    const unsigned char *at = (const unsigned char *)data;
    uint64_t left = count;

    while (left > 0) {
        ssize_t wrote = write(memory, at, left);

        if (wrote < 0 && errno == EINTR) {
            continue;
        }
        if (wrote <= 0) {
            /* A write that answers 0 sets no number: the row of none. */
            int code = wrote < 0 ? errno : 0;

            (void)close(memory);
            return code != 0 ? hero_syslog_failed_at(HERO_SYSLOG_AT_MEMORY, (int64_t)code)
                             : hero_syslog_fail_why(HERO_SYSLOG_WHY_MEMORY_UNWRITTEN, 0);
        }
        at += wrote;
        left -= (uint64_t)wrote;
    }
    if (fcntl(memory, F_ADD_SEALS, F_SEAL_SEAL | F_SEAL_SHRINK | F_SEAL_GROW | F_SEAL_WRITE) != 0) {
        int code = errno;

        (void)close(memory);
        return hero_syslog_failed_at(HERO_SYSLOG_AT_MEMORY, (int64_t)code);
    }
    union {
        struct cmsghdr align;
        char room[CMSG_SPACE(sizeof(int))];
    } control;
    struct msghdr message;

    memset(&control, 0, sizeof control);
    memset(&message, 0, sizeof message);
    message.msg_name = (void *)address;
    message.msg_namelen = size;
    message.msg_control = control.room;
    message.msg_controllen = sizeof control.room;
    struct cmsghdr *header = CMSG_FIRSTHDR(&message);

    header->cmsg_level = SOL_SOCKET;
    header->cmsg_type = SCM_RIGHTS;
    header->cmsg_len = CMSG_LEN(sizeof(int));
    memcpy(CMSG_DATA(header), &memory, sizeof(int));
    ssize_t sent = 0;

    do {
        sent = sendmsg(fd, &message, MSG_NOSIGNAL);
    } while (sent < 0 && errno == EINTR);
    int code = errno;

    (void)close(memory);
    if (sent < 0) {
        return hero_syslog_refused(address->sun_path, code);
    }
    return hero_syslog_done();
}
#endif

int64_t hero_syslog_send(const char *path, const void *data, uint64_t count, int64_t sealed) {
    struct sockaddr_un address;

    if (path == NULL || data == NULL || count == 0 || (sealed != 0 && sealed != 1)) {
        return hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "no path, no bytes, or a sealed flag that is neither 0 nor 1");
    }
    size_t length = strlen(path);

    memset(&address, 0, sizeof address);
    if (length == 0) {
        return hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "the socket's path is empty");
    }
    if (length >= sizeof address.sun_path) {
        return hero_syslog_fail_why(HERO_SYSLOG_WHY_PATH_LONG, 0);
    }
    address.sun_family = AF_UNIX;
    memcpy(address.sun_path, path, length + 1);
    socklen_t size = (socklen_t)(offsetof(struct sockaddr_un, sun_path) + length + 1);
#if defined(__APPLE__)
    address.sun_len = (unsigned char)size;
#endif
    int fd = hero_syslog_socket();

    if (fd < 0) {
        return -1;
    }
    ssize_t sent = 0;

    do {
#if defined(MSG_NOSIGNAL)
        sent = sendto(fd, data, (size_t)count, MSG_NOSIGNAL, (const struct sockaddr *)&address, size);
#else
        sent = sendto(fd, data, (size_t)count, 0, (const struct sockaddr *)&address, size);
#endif
    } while (sent < 0 && errno == EINTR);
    int code = errno;

    if (sent < 0 && code == EMSGSIZE && sealed == 1) {
#if defined(__linux__)
        int64_t said = hero_syslog_send_sealed(fd, &address, size, data, count);

        (void)close(fd);
        return said;
#endif
    }
    (void)close(fd);
    if (sent < 0) {
        return hero_syslog_refused(path, code);
    }
    if ((uint64_t)sent != count) {
        return hero_syslog_fail_why(HERO_SYSLOG_WHY_DATAGRAM_CUT, 0);
    }
    return hero_syslog_done();
}

#endif

/* -- the unified log --------------------------------------------------------- */

int64_t hero_syslog_unified(const char *subsystem, const char *category, int64_t level, const char *line) {
#if defined(__APPLE__)
    if (subsystem == NULL || subsystem[0] == '\0') {
        return hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "the subsystem is empty");
    }
    if (category == NULL) {
        return hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "no category");
    }
    if (level < 0 || level > HERO_SYSLOG_LEVEL_MOST) {
        return hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "a level outside 0 to 7");
    }
    if (line == NULL) {
        return hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "no line");
    }
    if (strlen(line) > HERO_SYSLOG_LINE_MOST) {
        return hero_syslog_fail_why(HERO_SYSLOG_WHY_LINE_LONG, 0);
    }
    os_log_t log = os_log_create(subsystem, category);

    if (log == NULL) {
        return hero_syslog_fail_why(HERO_SYSLOG_WHY_UNIFIED_NONE, 0);
    }
    os_log_type_t type = level <= 2 ? OS_LOG_TYPE_FAULT : level == 3 ? OS_LOG_TYPE_ERROR : level <= 5 ? OS_LOG_TYPE_DEFAULT : level == 6 ? OS_LOG_TYPE_INFO : OS_LOG_TYPE_DEBUG;

    /* The SDK's macro writes an attribute, `stack_protector_ignore`, that a
     * clang older than the SDK does not know and warns of, in words no
     * program's author can act on (defect 3403). Not knowing it, that clang
     * guards the call's buffer like any other. */
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunknown-attributes"
    os_log_with_type(log, type, "%{public}s", line);
#pragma clang diagnostic pop
    os_release(log);
    return hero_syslog_done();
#else
    /* The system is asked first: a line too long for a log this system has
     * not is told that it has none. */
    (void)subsystem;
    (void)category;
    (void)level;
    (void)line;
    return hero_syslog_fail(HERO_SYSLOG_UNSUPPORTED, 0, "the unified log is Apple's: this system has none");
#endif
}

/* -- the Event Log ------------------------------------------------------------ */

#if defined(_WIN32)

/* `source` as UTF-16 into `name`, which holds 256 characters and its zero:
 * the one bound of a source here, the event's and the key's alike (until
 * 2026-12-04 the key's room was 344 characters and its words said 256);
 * false with the failure named. */
static bool hero_syslog_source(const char *source, wchar_t name[257]) {
    if (source == NULL || source[0] == '\0') {
        (void)hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "the source is empty");
        return false;
    }
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, source, -1, name, 257) == 0) {
        (void)hero_syslog_fail(HERO_SYSLOG_INVALID, (int64_t)GetLastError(), "a source is UTF-8 of at most 256 characters");
        return false;
    }
    return true;
}

/* The registry key of `source` under the Application log, as UTF-16 into
 * `key`; false with the failure named. */
static bool hero_syslog_key(const char *source, wchar_t key[400]) {
    static const wchar_t prefix[] = L"SYSTEM\\CurrentControlSet\\Services\\EventLog\\Application\\";
    size_t used = sizeof prefix / sizeof prefix[0] - 1;
    wchar_t name[257];

    if (source != NULL && (strchr)(source, '\\') != NULL) {
        (void)hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "a source is a name with no backslash");
        return false;
    }
    if (!hero_syslog_source(source, name)) {
        return false;
    }
    memcpy(key, prefix, sizeof prefix);
    memcpy(key + used, name, (wcslen(name) + 1) * sizeof(wchar_t));
    return true;
}

int64_t hero_syslog_event(const char *source, int64_t level, int64_t id, const char *line) {
    wchar_t name[257];
    wchar_t *text = NULL;

    if (level < 0 || level > HERO_SYSLOG_LEVEL_MOST) {
        return hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "a level outside 0 to 7");
    }
    if (id < 1 || id > 1000) {
        return hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "an event id outside 1 to 1000");
    }
    if (line == NULL) {
        return hero_syslog_fail(HERO_SYSLOG_INVALID, 0, "no line");
    }
    if (strlen(line) > HERO_SYSLOG_LINE_MOST) {
        return hero_syslog_fail_why(HERO_SYSLOG_WHY_LINE_LONG, 0);
    }
    if (!hero_syslog_source(source, name)) {
        return -1;
    }
    int units = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, line, -1, NULL, 0);

    if (units <= 0) {
        return hero_syslog_fail(HERO_SYSLOG_INVALID, (int64_t)GetLastError(), "the line is no UTF-8");
    }
    text = (wchar_t *)HeapAlloc(GetProcessHeap(), 0, (SIZE_T)units * sizeof(wchar_t));
    if (text == NULL) {
        return hero_syslog_fail_why(HERO_SYSLOG_WHY_LINE_MEMORY, 0);
    }
    (void)MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, line, -1, text, units);
    HANDLE log = RegisterEventSourceW(NULL, name);

    if (log == NULL) {
        DWORD code = GetLastError();

        (void)HeapFree(GetProcessHeap(), 0, text);
        return hero_syslog_failed_at(HERO_SYSLOG_AT_EVENT, (int64_t)code);
    }
    WORD type = level <= 3 ? EVENTLOG_ERROR_TYPE : level == 4 ? EVENTLOG_WARNING_TYPE : EVENTLOG_INFORMATION_TYPE;
    LPCWSTR strings[1] = {text};
    BOOL reported = ReportEventW(log, type, 0, (DWORD)id, NULL, 1, 0, strings, NULL);
    DWORD code = reported ? 0 : GetLastError();

    (void)DeregisterEventSource(log);
    (void)HeapFree(GetProcessHeap(), 0, text);
    if (!reported) {
        return hero_syslog_failed_at(HERO_SYSLOG_AT_EVENT, (int64_t)code);
    }
    return hero_syslog_done();
}

int64_t hero_syslog_event_install(const char *source) {
    static const wchar_t file[] = L"%SystemRoot%\\System32\\EventCreate.exe";
    wchar_t key[400];
    HKEY made = NULL;
    DWORD disposition = 0;
    DWORD types = EVENTLOG_ERROR_TYPE | EVENTLOG_WARNING_TYPE | EVENTLOG_INFORMATION_TYPE;

    if (!hero_syslog_key(source, key)) {
        return -1;
    }
    LSTATUS said = RegCreateKeyExW(HKEY_LOCAL_MACHINE, key, 0, NULL, REG_OPTION_NON_VOLATILE, KEY_SET_VALUE, NULL, &made, &disposition);

    if (said != ERROR_SUCCESS) {
        return hero_syslog_failed_at(HERO_SYSLOG_AT_INSTALL, (int64_t)said);
    }
    if (disposition == REG_OPENED_EXISTING_KEY) {
        (void)RegCloseKey(made);
        return hero_syslog_fail_why(HERO_SYSLOG_WHY_SOURCE_TAKEN, 0);
    }
    said = RegSetValueExW(made, L"EventMessageFile", 0, REG_EXPAND_SZ, (const BYTE *)file, (DWORD)sizeof file);
    if (said == ERROR_SUCCESS) {
        said = RegSetValueExW(made, L"TypesSupported", 0, REG_DWORD, (const BYTE *)&types, (DWORD)sizeof types);
    }
    (void)RegCloseKey(made);
    if (said != ERROR_SUCCESS) {
        (void)RegDeleteKeyW(HKEY_LOCAL_MACHINE, key);
        return hero_syslog_failed_at(HERO_SYSLOG_AT_INSTALL, (int64_t)said);
    }
    return hero_syslog_done();
}

int64_t hero_syslog_event_remove(const char *source) {
    wchar_t key[400];

    if (!hero_syslog_key(source, key)) {
        return -1;
    }
    LSTATUS said = RegDeleteKeyW(HKEY_LOCAL_MACHINE, key);

    if (said != ERROR_SUCCESS) {
        return hero_syslog_failed_at(HERO_SYSLOG_AT_REMOVE, (int64_t)said);
    }
    return hero_syslog_done();
}

#else

int64_t hero_syslog_event(const char *source, int64_t level, int64_t id, const char *line) {
    (void)source;
    (void)level;
    (void)id;
    (void)line;
    return hero_syslog_fail(HERO_SYSLOG_UNSUPPORTED, 0, "the Event Log is Windows': this system has none");
}

int64_t hero_syslog_event_install(const char *source) {
    (void)source;
    return hero_syslog_fail(HERO_SYSLOG_UNSUPPORTED, 0, "the Event Log is Windows': this system has none");
}

int64_t hero_syslog_event_remove(const char *source) {
    (void)source;
    return hero_syslog_fail(HERO_SYSLOG_UNSUPPORTED, 0, "the Event Log is Windows': this system has none");
}

#endif
