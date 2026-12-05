/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_activation.h — the platform layer's two protocols a service manager
 * speaks to the program it starts on POSIX systems (M-rebel-library,
 * 2026-11-23; spec § 13): systemd's READINESS notice, a datagram to the
 * socket `$NOTIFY_SOCKET` names, and the SOCKETS A MANAGER HANDS OVER, which
 * systemd passes from descriptor 3 on (`$LISTEN_PID`, `$LISTEN_FDS`) and
 * launchd gives through `launch_activate_socket`. What go-systemd's `daemon`
 * and `activation`, Rust's `sd-notify` and `listenfd` and Python's
 * `systemd.daemon` give a program.
 *
 * A HEADER OF THE PLATFORM LAYER, AND NOT OF THE RUNTIME, as `hero_service.h`
 * is: its functions are defined in `platform/hero_activation.c`, a member of
 * the archive on every program's link line, which the linker takes only into
 * a program that calls one; a group binds them by naming this header,
 * `extern "hero_activation.h"`, with no `link` word and no flag. The member
 * calls `hero_net.h` (every socket handed over becomes a socket of its
 * table), so a program that takes it takes that one.
 *
 * NO CONDITIONAL BUT THE GUARD, AND NO PLATFORM TYPE: a group sees `int64_t`,
 * `uint64_t`, `const char *` and the record below.
 *
 * ONLY POSIX HAS THESE PROTOCOLS, and launchd's only Darwin. Every other
 * call answers `HERO_ACTIVATION_UNSUPPORTED`, so a program learns what its
 * system has from `hero_activation_has`.
 *
 * NO FUNCTION OF THIS MEMBER READS A DESCRIPTOR A CALLER NAMES: the
 * environment says which descriptors were handed over, and the layer reads
 * it itself, so a program cannot make the layer adopt (and close) a
 * descriptor that is not a manager's. Each of those is adopted once in the
 * life of the process, and the sockets go to the program as the numbers of
 * `hero_net.h`'s `hero_net_number`, taken back with `hero_net_of`.
 *
 * EVERY FAILURE IS A VALUE, NEVER A FAULT: a call answers -1 and
 * `hero_activation_last_error()` names the kind, `hero_activation_last_os_error()`
 * the system's number, `hero_activation_last_message` words of the layer's
 * own. All three are the calling thread's. */

#ifndef HERO_ACTIVATION_H
#define HERO_ACTIVATION_H

#include <stdint.h>

#include "hero_ipc.h"
#include "hero_stream.h"

/* The kinds of failure, the same numbers on every platform. */
#define HERO_ACTIVATION_OK 0
/* An argument the layer refuses, or an environment it cannot read: a
 * variable that is no number, a name too long for a socket's address, a
 * descriptor the variables promise that is not open. */
#define HERO_ACTIVATION_INVALID 1
/* This system has no such protocol, or the address names a kind of socket
 * this system has none of (an abstract name off Linux, `vsock:`). */
#define HERO_ACTIVATION_UNSUPPORTED 2
/* Nothing is there: no socket answers at the name, or launchd has no socket
 * of that name, or the program is no launchd job. */
#define HERO_ACTIVATION_NOT_FOUND 3
/* Taken already: the descriptors were adopted once, or launchd handed the
 * name's sockets over, or a socket stands at the path. */
#define HERO_ACTIVATION_EXISTS 4
/* The system has no more of what the call needs: descriptors, memory, room
 * in the receiver's queue, or a message longer than a datagram carries. */
#define HERO_ACTIVATION_LIMIT 5
#define HERO_ACTIVATION_DENIED 6
/* A wait passed its bound. */
#define HERO_ACTIVATION_TIMEOUT 7
#define HERO_ACTIVATION_OTHER 8
/* A socket file stands at the path and nothing receives on it (lane
 * b41-errno-sys, 2026-12-04, which found it told `not_found`, *nothing is
 * there*). */
#define HERO_ACTIVATION_CLOSED 9
/* A folder stands at the path (lane b41-errno-sys, which found it told
 * `not_found`, by Darwin's `ENOTSOCK` and Linux's `ECONNREFUSED`). */
#define HERO_ACTIVATION_IS_A_DIRECTORY 10

/* WHY A CALL FAILED, ONE TABLE (lane b41-errno-sys, 2026-12-04; lane
 * b41-errno-net's shape, `platform/hero_layer_reasons.h`). Every reason a call
 * of this member fails for once it has asked the system, and its own bounds,
 * is a row of one table in `platform/hero_activation.c`: its reason
 * (`HERO_ACTIVATION_WHY_*`, the same number on every platform), the stage it
 * is met at, the system's number, its kind, whether a call can meet it, and
 * its words. The last failure's reason is `hero_activation_last_why`; its kind
 * is `hero_activation_last_error`'s. A refusal of an argument, of a number
 * no value is kept under, of a variable that is no number, or of a protocol
 * this system has not, has none: its kind and `hero_activation_last_message`
 * say all of it. Windows asks the system nothing here, so its table holds no
 * row. */

/* Where a call met its reason. */
/* Every stage: a reason worded the same wherever it is met. */
#define HERO_ACTIVATION_AT_EVERY 0
/* The layer's own bounds and findings, before or without a system's number:
 * a row's number is 0. */
#define HERO_ACTIVATION_AT_LAYER 1
/* The local socket a notice is sent from, or a datagram received on:
 * `socket`, `fcntl`, `setsockopt`. */
#define HERO_ACTIVATION_AT_SOCKET 2
/* The notice sent to the manager's socket: `sendto`. */
#define HERO_ACTIVATION_AT_SEND 3
/* What stands at the notice's path, asked once a send was refused with a
 * number that does not say it (Darwin's `ENOTSOCK`, Linux's
 * `ECONNREFUSED`), and a Linux abstract name nothing is bound at: a row's
 * number is 0, its words carry the send's. */
#define HERO_ACTIVATION_AT_PATH 4
/* The socket a datagram is received on, made at a path: `bind`. */
#define HERO_ACTIVATION_AT_BIND 5
/* The wait for that datagram: `poll`. */
#define HERO_ACTIVATION_AT_WAIT 6
/* The datagram taken: `recvmsg`. */
#define HERO_ACTIVATION_AT_RECEIVE 7
/* The clock a reloading notice is stamped by: `clock_gettime`. */
#define HERO_ACTIVATION_AT_CLOCK 8
/* A descriptor handed over, taken into another member's table:
 * `hero_net_adopt`, `hero_ipc_adopt_listener`, `hero_ipc_adopt_stream`,
 * `hero_stream_adopt`. */
#define HERO_ACTIVATION_AT_ADOPT 9
/* launchd's sockets: `launch_activate_socket`. */
#define HERO_ACTIVATION_AT_LAUNCHD 10

/* The reasons. Each says, in its row's words, the cause; the message Rebel's
 * face begins with names the socket's path, the variables or launchd's
 * name. */
#define HERO_ACTIVATION_WHY_NOTICE_LONG 1
#define HERO_ACTIVATION_WHY_PATH_LONG 2
#define HERO_ACTIVATION_WHY_ABSTRACT_LONG 3
#define HERO_ACTIVATION_WHY_DATAGRAM_CUT 4
#define HERO_ACTIVATION_WHY_FDS_MOST 5
#define HERO_ACTIVATION_WHY_SPENT 6
#define HERO_ACTIVATION_WHY_TABLE_FULL 7
#define HERO_ACTIVATION_WHY_HELD 8
#define HERO_ACTIVATION_WHY_KEPT_FULL 9
#define HERO_ACTIVATION_WHY_UNNUMBERED 10
#define HERO_ACTIVATION_WHY_LAUNCHD_MOST 11
#define HERO_ACTIVATION_WHY_NO_DESCRIPTOR 12
#define HERO_ACTIVATION_WHY_NO_OPEN_FILE 13
#define HERO_ACTIVATION_WHY_NO_MEMORY 14
#define HERO_ACTIVATION_WHY_INTERRUPTED 15
#define HERO_ACTIVATION_WHY_FAULT 16
#define HERO_ACTIVATION_WHY_BAD_DESCRIPTOR 17
#define HERO_ACTIVATION_WHY_BAD_ARGUMENT 18
#define HERO_ACTIVATION_WHY_SOCKET_DENIED 19
#define HERO_ACTIVATION_WHY_SOCKET_BUFFERS 20
#define HERO_ACTIVATION_WHY_SOCKET_KIND 21
#define HERO_ACTIVATION_WHY_SOCKET_REFUSED 22
#define HERO_ACTIVATION_WHY_NOTHING 23
#define HERO_ACTIVATION_WHY_THROUGH_FILE 24
#define HERO_ACTIVATION_WHY_LOOPS 25
#define HERO_ACTIVATION_WHY_NAME_LONG 26
#define HERO_ACTIVATION_WHY_DENIED 27
#define HERO_ACTIVATION_WHY_CLOSED 28
#define HERO_ACTIVATION_WHY_NOT_A_SOCKET 29
#define HERO_ACTIVATION_WHY_STREAM 30
#define HERO_ACTIVATION_WHY_TOO_LONG 31
#define HERO_ACTIVATION_WHY_QUEUE_FULL 32
#define HERO_ACTIVATION_WHY_SEND_BUFFERS 33
#define HERO_ACTIVATION_WHY_UNREAD_PATH 34
#define HERO_ACTIVATION_WHY_FLAGS 35
#define HERO_ACTIVATION_WHY_SEND_REFUSED 36
#define HERO_ACTIVATION_WHY_PATH_FOLDER 37
#define HERO_ACTIVATION_WHY_PATH_NOT_A_SOCKET 38
#define HERO_ACTIVATION_WHY_ABSTRACT_NONE 39
#define HERO_ACTIVATION_WHY_BIND_TAKEN 40
#define HERO_ACTIVATION_WHY_BIND_NO_FOLDER 41
#define HERO_ACTIVATION_WHY_BIND_THROUGH_FILE 42
#define HERO_ACTIVATION_WHY_BIND_LOOPS 43
#define HERO_ACTIVATION_WHY_BIND_NAME_LONG 44
#define HERO_ACTIVATION_WHY_BIND_DENIED 45
#define HERO_ACTIVATION_WHY_BIND_READ_ONLY 46
#define HERO_ACTIVATION_WHY_BIND_UNWRITTEN 47
#define HERO_ACTIVATION_WHY_BIND_REFUSED 48
#define HERO_ACTIVATION_WHY_WAIT_PASSED 49
#define HERO_ACTIVATION_WHY_WAIT_REFUSED 50
#define HERO_ACTIVATION_WHY_RECEIVE_CUT 51
#define HERO_ACTIVATION_WHY_RECEIVE_REFUSED 52
#define HERO_ACTIVATION_WHY_CLOCK_REFUSED 53
#define HERO_ACTIVATION_WHY_ADOPT_NOT_OPEN 54
#define HERO_ACTIVATION_WHY_ADOPT_REFUSED 55
#define HERO_ACTIVATION_WHY_NO_JOB 56
#define HERO_ACTIVATION_WHY_NO_SUCH_SOCKET 57
#define HERO_ACTIVATION_WHY_HANDED_ALREADY 58
#define HERO_ACTIVATION_WHY_LAUNCHD_INVALID 59
#define HERO_ACTIVATION_WHY_LAUNCHD_REFUSED 60

/* What `hero_activation_has` is asked. It answers 1 or 0. */
#define HERO_ACTIVATION_HAS_NOTIFY 0
#define HERO_ACTIVATION_HAS_INHERIT 1
#define HERO_ACTIVATION_HAS_LAUNCHD 2

/* The kinds of an entry. */
#define HERO_ACTIVATION_ENTRY_LISTENER 1
#define HERO_ACTIVATION_ENTRY_CONNECTION 2
#define HERO_ACTIVATION_ENTRY_DATAGRAM 3
/* A descriptor no member of the layer has a value for: a local datagram or
 * sequenced-packet socket, a netlink one, a POSIX message queue, a folder.
 * It is left open and untouched, apart from being marked close-on-exec, and
 * `hero_activation_describe` says what it is. */
#define HERO_ACTIVATION_ENTRY_OTHER 4
/* A local stream socket that listens, a path's or an abstract name's, held
 * by `hero_ipc.h`'s table: `hero_activation_take_listener` hands it over. */
#define HERO_ACTIVATION_ENTRY_LOCAL_LISTENER 5
/* A local stream socket connected, which systemd hands per connection where
 * the unit says `Accept=yes`: `hero_activation_take_stream` hands over the
 * channel's stream. */
#define HERO_ACTIVATION_ENTRY_LOCAL_CONNECTION 6
/* A FIFO (`ListenFIFO=`), as a stream of `hero_stream.h`'s table:
 * `hero_activation_take_stream` hands it over. */
#define HERO_ACTIVATION_ENTRY_FIFO 7
/* A character device or a file (`ListenSpecial=`), as a stream the same way. */
#define HERO_ACTIVATION_ENTRY_SPECIAL 8

/* The most descriptors `$LISTEN_FDS` may say, and the most sockets one name
 * of launchd's may hold. */
#define HERO_ACTIVATION_MOST 4096
#define HERO_ACTIVATION_LAUNCHD_MOST 64

/* The most bytes of one notice. */
#define HERO_ACTIVATION_NOTICE_MOST 4096

/* One descriptor a manager handed over. `number` is a socket's number of
 * `hero_net.h` for the three kinds of `hero_net.h`'s sockets, taken back once
 * with `hero_net_of` (or `hero_net_close` through it); for a local listener,
 * a local connection, a FIFO and a special file, the number this layer kept
 * the value under, taken back once with `hero_activation_take_listener` or
 * `hero_activation_take_stream`; and -1 for `HERO_ACTIVATION_ENTRY_OTHER`.
 * `descriptor` is the descriptor's own number, which only
 * `hero_activation_describe` reads. */
typedef struct hero_activation_entry {
    int64_t kind;
    int64_t number;
    int64_t descriptor;
} hero_activation_entry;

/* 1 where this system has the protocol `what` names, 0 where it has not or
 * `what` names none. Never fails. */
int64_t hero_activation_has(int64_t what);

/* Sends the `count` bytes of `data`, 1 to `HERO_ACTIVATION_NOTICE_MOST`, as
 * one datagram to the local socket `name` names, which is what
 * `$NOTIFY_SOCKET` holds: a path, or `@` and a name on Linux, where the
 * socket has no file. Answers 0, or -1 with `HERO_ACTIVATION_NOT_FOUND`
 * where nothing stands there, `HERO_ACTIVATION_CLOSED` where a socket file
 * stands and nothing receives on it, `HERO_ACTIVATION_IS_A_DIRECTORY` for a
 * folder there, `HERO_ACTIVATION_INVALID` for a file that is no socket, a
 * stream's socket, a path that loops or a name longer than a socket's
 * address holds, `HERO_ACTIVATION_LIMIT` where the receiver's queue is full
 * or the datagram is longer than the system carries,
 * `HERO_ACTIVATION_DENIED` where the system refuses the sender, and
 * `HERO_ACTIVATION_UNSUPPORTED` for an address of the virtual machine family
 * (`vsock:`, `vsock-stream:`, `vsock-dgram:`, `vsock-seqpacket:`) or, off
 * Linux, an abstract one; each with its reason (`hero_activation_last_why`).
 * The call never waits: a full queue is told, never waited for. */
int64_t hero_activation_notify(const char *name, const void *data, uint64_t count);

/* THE RECEIVING HALF, one datagram at a time: makes a datagram socket at the
 * path `path`, waits for one datagram up to `within_ms` (0 or more, 0
 * not waiting at all), writes its bytes into `buffer`, `n` long, and
 * answers how many, removing the socket either way. A datagram longer than
 * `n` is `HERO_ACTIVATION_LIMIT`, its first bytes in `buffer`; a path where
 * something stands is `HERO_ACTIVATION_EXISTS`; a wait that passes
 * `HERO_ACTIVATION_TIMEOUT`. It is how a program plays the supervisor of one
 * notice, and the test of `hero_activation_notify` against a real datagram. */
int64_t hero_activation_receive(const char *path, int64_t within_ms, void *buffer, uint64_t n);

/* How many descriptors the manager handed this process by systemd's
 * protocol: `$LISTEN_PID` names this process and `$LISTEN_FDS` is how many,
 * from descriptor 3 on. 0 where either variable is absent or the pid is
 * another process's, so a program started by hand, or the child of one that
 * was handed sockets, is handed none. -1 with `HERO_ACTIVATION_INVALID` for
 * a variable that is no number, `HERO_ACTIVATION_LIMIT` above
 * `HERO_ACTIVATION_MOST`. */
int64_t hero_activation_count(void);

/* What `hero_activation_count` answers for the two texts a manager wrote
 * (`$LISTEN_PID`, `$LISTEN_FDS`) and the process `pid`, the environment left
 * out: the whole of its reading, so a test needs no environment. A NULL text is
 * an absent variable. */
int64_t hero_activation_count_for(const char *pid_text, const char *count_text, int64_t pid);

/* THE PIDFD CHECK (`sd_listen_fds(3)`, since systemd 259): where the
 * manager also set `$LISTEN_PIDFDID`, the descriptors are this process's only
 * where it is the inode number of this process's pidfd, which tells a
 * process from a later one that reuses its pid. What the check answers for
 * the text the manager wrote and this process's own number: 1 where the
 * descriptors are this process's (no text, or the process has no stable
 * pidfd number to compare, as systemd's own reader passes over then), 0
 * where the numbers differ, -1 with `HERO_ACTIVATION_INVALID` for a text
 * that is no decimal number of 1 to 20 digits within 64 bits. `own_known`
 * is 1 where `own` is the process's number, 0 where it has none. */
int64_t hero_activation_pidfd_check(const char *listed_text, int64_t own_known, uint64_t own);

/* This process's pidfd inode number as decimal digits, written into
 * `buffer`, `n` long, where they fit, and their length; 0 where the system
 * has no stable number: off Linux, on a kernel without the pidfd file system
 * (`PID_FS_MAGIC`, Linux 6.9), or with an inode number of 32 bits, which
 * `sd_pidfd_get_inode_id(3)` says is reused as pids are. */
int64_t hero_activation_own_pidfd_id(void *buffer, uint64_t n);

/* The machine's `CLOCK_MONOTONIC` in whole microseconds, which a notice of
 * `RELOADING=1` is sent with; -1 where this system has none. */
int64_t hero_activation_monotonic_usec(void);

/* Adopts the `hero_activation_count()` descriptors, once in the life of the
 * process, into `entries`, `n` long (at least the count): each a socket of
 * `hero_net.h`'s table where it is a listening or connected stream socket or
 * a datagram socket of IPv4 or IPv6, an `OTHER` entry where it is anything
 * else. Answers the count, or -1: `HERO_ACTIVATION_EXISTS` the second time,
 * `HERO_ACTIVATION_INVALID` where `n` is below the count or a descriptor the
 * variables promise is not open, `HERO_ACTIVATION_LIMIT` where the socket
 * table is full. On a failure the sockets already adopted are closed and
 * the call is spent. */
int64_t hero_activation_inherit(hero_activation_entry *entries, uint64_t n);

/* launchd's `launch_activate_socket(name)`: the sockets the job's property
 * list names `name` under `Sockets`, adopted as `hero_activation_inherit`
 * adopts, into `entries`, `n` long, at least `HERO_ACTIVATION_LAUNCHD_MOST`.
 * Answers how many, or -1: `HERO_ACTIVATION_NOT_FOUND` where the program is
 * no launchd job or the job has no socket of that name,
 * `HERO_ACTIVATION_EXISTS` where the name's sockets were handed over before
 * (launchd hands them over once), `HERO_ACTIVATION_LIMIT` for more sockets
 * than that, which are closed, `HERO_ACTIVATION_UNSUPPORTED` off Darwin. */
int64_t hero_activation_launchd(const char *name, hero_activation_entry *entries, uint64_t n);

/* The local listener kept under `number` by the call that wrote the entry,
 * handed over once, which `hero_ipc_listener_close` gives back; NULL with
 * `HERO_ACTIVATION_NOT_FOUND` where the number names none, or none any more,
 * and `HERO_ACTIVATION_INVALID` where it names a stream. */
hero_ipc_listener *hero_activation_take_listener(int64_t number);

/* The stream (a local connection's, a FIFO's, a special file's) kept under
 * `number`, handed over once, which `hero_stream_close` gives back; NULL as
 * `hero_activation_take_listener` answers, `HERO_ACTIVATION_INVALID` where
 * the number names a listener. */
hero_stream *hero_activation_take_stream(int64_t number);

/* What the descriptor `descriptor` is, in words: written into `buffer`, `n`
 * long, where they fit, and their length; 0 where the descriptor is not open
 * or the layer has no words. */
int64_t hero_activation_describe(int64_t descriptor, void *buffer, uint64_t n);

int64_t hero_activation_last_error(void);
int64_t hero_activation_last_os_error(void);

/* The layer's own words for the last failure, UTF-8, written into `buffer`,
 * `n` long, where they fit; their length, 0 where there are none: a failure
 * with a reason has its row's words instead (`hero_activation_why_words`). */
int64_t hero_activation_last_message(void *buffer, uint64_t n);

/* The reason of the last call's failure on this thread, a
 * `HERO_ACTIVATION_WHY_*` (above); 0 where the last call did not fail, or
 * failed on what no row holds. */
int64_t hero_activation_last_why(void);

/* How many rows the table holds on this platform, each a reason of its own,
 * and the reason at row `row`, from 0; 0 for a row past them. */
int64_t hero_activation_whys(void);
int64_t hero_activation_why_at(int64_t row);

/* The reason this member gives the platform's number `number` at the stage
 * `stage` (`HERO_ACTIVATION_AT_*`): the stage's row of that number, then the
 * row every stage shares, then the stage's last row; 0 where this platform
 * holds no row. */
int64_t hero_activation_why_of(int64_t stage, int64_t number);

/* The kind of the reason `why` on this platform, and its stage, its number
 * (the system's; 0 at `HERO_ACTIVATION_AT_LAYER` and
 * `HERO_ACTIVATION_AT_PATH`; `INT64_MIN` where the row is its stage's last,
 * for every number) and 1 or 0 for whether a call of this member can meet
 * it, each set where its pointer is not NULL; -1 and nothing set where this
 * platform holds no row for it. */
int64_t hero_activation_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises);

/* The words of the reason `why`, the platform's number `number` in them, into
 * `buffer`, with no zero after them: answers their length in bytes, an answer
 * greater than `count` saying the buffer was short, which then holds nothing;
 * -1 where this platform holds no row for `why`. */
int64_t hero_activation_why_words(int64_t why, int64_t number, void *buffer, uint64_t count);

#endif
