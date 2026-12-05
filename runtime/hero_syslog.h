/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_syslog.h — the platform layer's way into the system's own log
 * (M-rebel-library, 2026-11-24; spec § 13): the three logs a daemon's lines
 * belong in, each reached the way its system documents.
 *
 * LINUX: the journal's native protocol, one datagram of fields to
 * `/run/systemd/journal/socket` (systemd's `systemd-journald.service(8)` and
 * the protocol page `JOURNAL_NATIVE_PROTOCOL`), and the classic syslog socket
 * `/dev/log` where no journal runs. The bytes are the package's to write;
 * this layer sends them, and passes a journal datagram too long for one
 * through a sealed memory file, as the protocol asks. Every POSIX system has
 * the datagram half, so a test sends to a socket of its own on any of them.
 *
 * MACOS: the unified log, `os_log_create` and `os_log_with_type` with the
 * text public, since a program's line is not a secret the system should
 * redact.
 *
 * WINDOWS: the Event Log, `RegisterEventSourceW` and `ReportEventW` with the
 * line as the event's one string, and the source registered under the
 * Application log with `EventCreate.exe` as its message file, as Go's
 * `eventlog.InstallAsEventCreate` does, so the line shows whole.
 *
 * EVERY FAILURE IS A VALUE, NEVER A FAULT: a call answers -1 and
 * `hero_syslog_last_error` names the kind, `hero_syslog_last_os_error` the
 * system's number and `hero_syslog_last_message` the layer's own words.
 * Nothing here is held between calls: no handle, no open log, so no value of
 * the program can outlive what it names.
 */

#ifndef HERO_SYSLOG_H
#define HERO_SYSLOG_H

#include <stdint.h>

/* The kinds of failure, the same numbers on every platform. */
#define HERO_SYSLOG_OK 0
/* An argument the layer refuses: an empty name, a byte that may not stand
 * in it, a level out of range. */
#define HERO_SYSLOG_INVALID 1
/* This system has no such log. */
#define HERO_SYSLOG_UNSUPPORTED 2
/* Nothing answers at the socket, or no source of that name is registered. */
#define HERO_SYSLOG_NOT_FOUND 3
/* The system refuses the caller: a socket's permission, the registry's. */
#define HERO_SYSLOG_DENIED 4
/* The log's queue is full, or the line is longer than it takes. */
#define HERO_SYSLOG_LIMIT 5
/* A source of that name is registered already. */
#define HERO_SYSLOG_EXISTS 6
/* A wait for a datagram passed. */
#define HERO_SYSLOG_TIMEOUT 7
#define HERO_SYSLOG_OTHER 8
/* A socket file stands at the socket's path and nothing receives on it
 * (lane b41-errno-sys, 2026-12-04, which found it told `not_found`). */
#define HERO_SYSLOG_CLOSED 9
/* A folder stands at the socket's path (lane b41-errno-sys, which found it
 * told `not_found`, by Darwin's `ENOTSOCK` and Linux's `ECONNREFUSED`). */
#define HERO_SYSLOG_IS_A_DIRECTORY 10

/* WHY A CALL FAILED, ONE TABLE (lane b41-errno-sys, 2026-12-04; lane
 * b41-errno-net's shape, `platform/hero_layer_reasons.h`). Every reason a call
 * of this member fails for once it has asked the system, and its own bounds,
 * is a row of one table in `platform/hero_syslog.c`: its reason
 * (`HERO_SYSLOG_WHY_*`, the same number on every platform), the stage it is
 * met at, the system's number, its kind, whether a call can meet it, and its
 * words. The last failure's reason is `hero_syslog_last_why`; its kind is
 * `hero_syslog_last_error`'s. A refusal of an argument, or a log this system
 * has not, has none: its kind and `hero_syslog_last_message` say all of it. */

/* Where a call met its reason. */
/* Every stage: a reason worded the same wherever it is met. */
#define HERO_SYSLOG_AT_EVERY 0
/* The layer's own bounds, before the system is asked: a row's number is 0. */
#define HERO_SYSLOG_AT_LAYER 1
/* The local socket a datagram is sent from: `socket` and `fcntl`. */
#define HERO_SYSLOG_AT_SOCKET 2
/* The datagram sent to the socket's path: `sendto`, and on Linux the
 * `sendmsg` that hands the journal a sealed memory file. */
#define HERO_SYSLOG_AT_SEND 3
/* What stands at the socket's path, asked once a send was refused with a
 * number that does not say it (Darwin's `ENOTSOCK`, Linux's
 * `ECONNREFUSED`): a row's number is 0, its words carry the send's. */
#define HERO_SYSLOG_AT_PATH 4
/* Linux's sealed memory file of a journal entry too long for a datagram:
 * `memfd_create`, `write`, `fcntl`'s `F_ADD_SEALS`. */
#define HERO_SYSLOG_AT_MEMORY 5
/* macOS's unified log: `os_log_create`. */
#define HERO_SYSLOG_AT_UNIFIED 6
/* Windows' Event Log: `RegisterEventSourceW` and `ReportEventW`. */
#define HERO_SYSLOG_AT_EVENT 7
/* A source registered: `RegCreateKeyExW` and `RegSetValueExW`. */
#define HERO_SYSLOG_AT_INSTALL 8
/* A source removed: `RegDeleteKeyW`. */
#define HERO_SYSLOG_AT_REMOVE 9

/* The reasons. Each says, in its row's words, the cause; the message Rebel's
 * face begins with names the log, its socket's path or the source. */
#define HERO_SYSLOG_WHY_PATH_LONG 1
#define HERO_SYSLOG_WHY_LINE_LONG 2
#define HERO_SYSLOG_WHY_LINE_MEMORY 3
#define HERO_SYSLOG_WHY_DATAGRAM_CUT 4
#define HERO_SYSLOG_WHY_NO_DESCRIPTOR 5
#define HERO_SYSLOG_WHY_NO_OPEN_FILE 6
#define HERO_SYSLOG_WHY_NO_MEMORY 7
#define HERO_SYSLOG_WHY_INTERRUPTED 8
#define HERO_SYSLOG_WHY_FAULT 9
#define HERO_SYSLOG_WHY_BAD_DESCRIPTOR 10
#define HERO_SYSLOG_WHY_BAD_ARGUMENT 11
#define HERO_SYSLOG_WHY_SOCKET_DENIED 12
#define HERO_SYSLOG_WHY_SOCKET_BUFFERS 13
#define HERO_SYSLOG_WHY_SOCKET_KIND 14
#define HERO_SYSLOG_WHY_SOCKET_REFUSED 15
#define HERO_SYSLOG_WHY_NOTHING 16
#define HERO_SYSLOG_WHY_THROUGH_FILE 17
#define HERO_SYSLOG_WHY_LOOPS 18
#define HERO_SYSLOG_WHY_NAME_LONG 19
#define HERO_SYSLOG_WHY_DENIED 20
#define HERO_SYSLOG_WHY_CLOSED 21
#define HERO_SYSLOG_WHY_NOT_A_SOCKET 22
#define HERO_SYSLOG_WHY_STREAM 23
#define HERO_SYSLOG_WHY_TOO_LONG 24
#define HERO_SYSLOG_WHY_QUEUE_FULL 25
#define HERO_SYSLOG_WHY_SEND_BUFFERS 26
#define HERO_SYSLOG_WHY_UNREAD_PATH 27
#define HERO_SYSLOG_WHY_IN_FLIGHT 28
#define HERO_SYSLOG_WHY_FLAGS 29
#define HERO_SYSLOG_WHY_SEND_REFUSED 30
#define HERO_SYSLOG_WHY_PATH_FOLDER 31
#define HERO_SYSLOG_WHY_PATH_NOT_A_SOCKET 32
#define HERO_SYSLOG_WHY_FILE_TOO_BIG 33
#define HERO_SYSLOG_WHY_FILE_NO_ROOM 34
#define HERO_SYSLOG_WHY_MEMORY_SEALS 35
#define HERO_SYSLOG_WHY_MEMORY_UNWRITTEN 36
#define HERO_SYSLOG_WHY_MEMORY_REFUSED 37
#define HERO_SYSLOG_WHY_UNIFIED_NONE 38
#define HERO_SYSLOG_WHY_EVENT_DENIED 39
#define HERO_SYSLOG_WHY_EVENT_PARAMETER 40
#define HERO_SYSLOG_WHY_EVENT_TOO_LARGE 41
#define HERO_SYSLOG_WHY_EVENT_REFUSED 42
#define HERO_SYSLOG_WHY_INSTALL_DENIED 43
#define HERO_SYSLOG_WHY_SOURCE_TAKEN 44
#define HERO_SYSLOG_WHY_INSTALL_REFUSED 45
#define HERO_SYSLOG_WHY_NO_SOURCE 46
#define HERO_SYSLOG_WHY_REMOVE_DENIED 47
#define HERO_SYSLOG_WHY_REMOVE_REFUSED 48

/* What `hero_syslog_has` is asked. */
#define HERO_SYSLOG_HAS_DATAGRAM 0
#define HERO_SYSLOG_HAS_UNIFIED 1
#define HERO_SYSLOG_HAS_EVENT_LOG 2

/* The levels, RFC 5424's severities: 0 emergency to 7 debug. */
#define HERO_SYSLOG_LEVEL_MOST 7

/* The most bytes of one line the unified log and the Event Log are given:
 * `ReportEventW` takes a string of at most 31,839 characters. */
#define HERO_SYSLOG_LINE_MOST 31839

/* 1 where this system has `what`, 0 where it has not. Never fails. */
int64_t hero_syslog_has(int64_t what);

/* Sends the `count` bytes of `data`, 1 or more, as one datagram to the local
 * datagram socket at `path`, never waiting: 0, or -1 with
 * `HERO_SYSLOG_NOT_FOUND` where nothing stands there, `HERO_SYSLOG_CLOSED`
 * where a socket file stands and nothing receives on it,
 * `HERO_SYSLOG_IS_A_DIRECTORY` for a folder there, `HERO_SYSLOG_INVALID` for
 * a file that is no socket, a stream's socket, a path that loops or longer
 * than an address holds, `HERO_SYSLOG_DENIED` where the system refuses the
 * sender, `HERO_SYSLOG_LIMIT` where the receiver's queue is full or,
 * `sealed` being 0, the datagram is longer than the system carries;
 * `HERO_SYSLOG_UNSUPPORTED` on Windows; each with its reason
 * (`hero_syslog_last_why`). Where `sealed` is 1 and the datagram is too long,
 * Linux sends it as the journal's protocol asks, an empty datagram carrying a
 * sealed memory file of the bytes; off Linux that is `HERO_SYSLOG_LIMIT` as
 * well. */
int64_t hero_syslog_send(const char *path, const void *data, uint64_t count, int64_t sealed);

/* One line into the unified log under `subsystem` and `category`, at the
 * level `level` (0 to 7, mapped to the log's five types: 0 to 2 a fault, 3
 * an error, 4 and 5 the default, 6 info, 7 debug): 0, or -1 with
 * `HERO_SYSLOG_UNSUPPORTED` off macOS, asked first, `HERO_SYSLOG_INVALID` for
 * an empty subsystem, a level out of range or a line longer than
 * `HERO_SYSLOG_LINE_MOST`. The log keeps no answer to give: a line it drops
 * is not told. */
int64_t hero_syslog_unified(const char *subsystem, const char *category, int64_t level, const char *line);

/* One event into the Event Log from the source `source`, of the type the
 * level gives (0 to 3 an error, 4 a warning, 5 to 7 information) and the
 * event id `id` (1 to 1000, the ids `EventCreate.exe`'s messages show
 * whole), the line its one string: 0, or -1 with `HERO_SYSLOG_INVALID`,
 * `HERO_SYSLOG_DENIED`, `HERO_SYSLOG_UNSUPPORTED` off Windows. */
int64_t hero_syslog_event(const char *source, int64_t level, int64_t id, const char *line);

/* Registers `source` under the Application log with `EventCreate.exe` as its
 * message file and the three types it writes: 0, or -1 with
 * `HERO_SYSLOG_EXISTS` where it is registered, `HERO_SYSLOG_DENIED` without
 * the administrator's rights, `HERO_SYSLOG_UNSUPPORTED` off Windows. */
int64_t hero_syslog_event_install(const char *source);

/* Removes what `hero_syslog_event_install` registered: 0, or -1 with
 * `HERO_SYSLOG_NOT_FOUND` where nothing is, `HERO_SYSLOG_DENIED`. */
int64_t hero_syslog_event_remove(const char *source);

int64_t hero_syslog_last_error(void);
int64_t hero_syslog_last_os_error(void);

/* The layer's own words for the last failure, UTF-8, written into `buffer`,
 * `n` long, where they fit; their length, 0 where there are none: a failure
 * with a reason has its row's words instead (`hero_syslog_why_words`). */
int64_t hero_syslog_last_message(void *buffer, uint64_t n);

/* The reason of the last call's failure on this thread, a
 * `HERO_SYSLOG_WHY_*` (above); 0 where the last call did not fail, or failed
 * on an argument or a log this system has not, which no row holds. */
int64_t hero_syslog_last_why(void);

/* How many rows the table holds on this platform, each a reason of its own,
 * and the reason at row `row`, from 0; 0 for a row past them. */
int64_t hero_syslog_whys(void);
int64_t hero_syslog_why_at(int64_t row);

/* The reason this member gives the platform's number `number` at the stage
 * `stage` (`HERO_SYSLOG_AT_*`): the stage's row of that number, then the row
 * every stage shares, then the stage's last row. */
int64_t hero_syslog_why_of(int64_t stage, int64_t number);

/* The kind of the reason `why` on this platform, and its stage, its number
 * (the system's; 0 at `HERO_SYSLOG_AT_LAYER` and `HERO_SYSLOG_AT_PATH`;
 * `INT64_MIN` where the row is its stage's last, for every number) and 1 or
 * 0 for whether a call of this member can meet it, each set where its
 * pointer is not NULL; -1 and nothing set where this platform holds no row
 * for it. */
int64_t hero_syslog_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises);

/* The words of the reason `why`, the platform's number `number` in them, into
 * `buffer`, with no zero after them: answers their length in bytes, an answer
 * greater than `count` saying the buffer was short, which then holds nothing;
 * -1 where this platform holds no row for `why`. */
int64_t hero_syslog_why_words(int64_t why, int64_t number, void *buffer, uint64_t count);

#endif
