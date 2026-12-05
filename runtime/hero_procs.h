/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_procs.h — the platform layer's list of the machine's processes
 * (M-rebel-library, gap G20; spec § 13): every process the system shows this
 * program, with its id, its parent's id, its start time, its owner, its name
 * and what it holds and has spent, so a monitor's table needs no `ps`.
 *
 * A HEADER OF THE PLATFORM LAYER, AND NOT OF THE RUNTIME, as `hero_sys.h` is:
 * its function is defined in `platform/hero_procs.c`, a member of the archive
 * on every program's link line, which the linker takes only into a program
 * that calls it; a group binds it by naming this header,
 * `extern "hero_procs.h"`, with no `link` word and no flag. On Windows the
 * member, and only a program that takes it, links `advapi32` (a process's
 * token and the account that owns it) and `kernel32` (the snapshot).
 *
 * NO CONDITIONAL BUT THE GUARD (held by the net's `runtime` suite): every
 * platform's arm of the member is compiled against these prototypes.
 *
 * EVERY FAILURE IS A VALUE, NEVER A FAULT: the function answers -1 and
 * `hero_procs_last_error()` then names the kind.
 *
 * NOTHING IS KEPT BETWEEN CALLS but the last error, which is per thread: the
 * member holds no table and no lock, so the function may be called from any
 * thread at once.
 */

#ifndef HERO_PROCS_H
#define HERO_PROCS_H

#include <stdint.h>

/* The kinds of failure, the same numbers on every platform, and the numbers
 * `hero_sys.h` and `hero_stream.h` give the kinds of the same names. */
#define HERO_PROCS_OK 0
/* An argument the layer refuses: a count with no buffer behind it. */
#define HERO_PROCS_INVALID 1
/* The platform keeps no list the caller may read. */
#define HERO_PROCS_DENIED 5
/* The process or the machine has no memory, descriptor or handle left,
 * Linux's `/proc/stat` is longer than the layer reads of it, or the answer is
 * larger than 64 bits can count. */
#define HERO_PROCS_LIMIT 8
/* The platform has no such list: a POSIX system that is neither Darwin nor
 * Linux, or a Linux whose process file system is not mounted at `/proc`. */
#define HERO_PROCS_UNSUPPORTED 11
#define HERO_PROCS_OTHER 12

/* WHY THE LIST FAILED, ONE TABLE (lane b41-errno-sys, 2026-12-05; lane
 * b41-errno-net's shape, `platform/hero_layer_reasons.h`). Every reason the
 * list fails for once it has asked the system, and its own bounds, is a row
 * of one table in `platform/hero_procs.c`: its reason (`HERO_PROCS_WHY_*`,
 * the same number on every platform), the stage it is met at, the system's
 * number, its kind, whether a call can meet it, and its words. The last
 * failure's reason is `hero_procs_last_why`; its kind is
 * `hero_procs_last_error`'s. A count with no buffer, and a POSIX system
 * neither Darwin nor Linux, have none: the kind says all of it. */

/* Where the list met its reason. */
/* Every stage: a reason worded the same wherever it is met. */
#define HERO_PROCS_AT_EVERY 0
/* The layer's own bounds and readings, the system asked nothing more: a
 * row's number is 0. */
#define HERO_PROCS_AT_LAYER 1
/* Darwin's kernel list of processes: `sysctl`'s `KERN_PROC_ALL`. */
#define HERO_PROCS_AT_KERNEL 2
/* Darwin's processor clock's rate: `mach_timebase_info`, whose number is a
 * `kern_return_t`. */
#define HERO_PROCS_AT_CLOCK 3
/* Linux's `/proc/stat`, the time the machine started: `open` and `read`. */
#define HERO_PROCS_AT_BOOT 4
/* Linux's folder `/proc`, one folder a process: `opendir` and `readdir`. */
#define HERO_PROCS_AT_FOLDER 5
/* Linux's files of one process in `/proc`: `open` and `read` of its `stat`,
 * `smaps_rollup`, `statm`, `cmdline` and `status`. */
#define HERO_PROCS_AT_FILE 6
/* Windows' snapshot of its processes: `CreateToolhelp32Snapshot`. */
#define HERO_PROCS_AT_SNAPSHOT 7
/* Windows' snapshot read, a process at a time: `Process32FirstW` and
 * `Process32NextW`. */
#define HERO_PROCS_AT_ENTRY 8

/* The reasons. Each says, in its row's words, the cause; the message Rebel's
 * face begins with says the list was asked. */
#define HERO_PROCS_WHY_COUNT_OVER 1
#define HERO_PROCS_WHY_NO_MEMORY 2
#define HERO_PROCS_WHY_NO_DESCRIPTOR 3
#define HERO_PROCS_WHY_NO_OPEN_FILE 4
#define HERO_PROCS_WHY_NO_HANDLE 5
#define HERO_PROCS_WHY_INTERRUPTED 6
#define HERO_PROCS_WHY_FAULT 7
#define HERO_PROCS_WHY_UNREAD 8
#define HERO_PROCS_WHY_NO_PROC 9
#define HERO_PROCS_WHY_KERNEL_DENIED 10
#define HERO_PROCS_WHY_KERNEL_GREW 11
#define HERO_PROCS_WHY_KERNEL_FAULT 12
#define HERO_PROCS_WHY_KERNEL_NAME 13
#define HERO_PROCS_WHY_KERNEL_FORM 14
#define HERO_PROCS_WHY_KERNEL_REFUSED 15
#define HERO_PROCS_WHY_CLOCK_UNTOLD 16
#define HERO_PROCS_WHY_TICKS_UNTOLD 17
#define HERO_PROCS_WHY_STAT_LONG 18
#define HERO_PROCS_WHY_BOOT_UNTOLD 19
#define HERO_PROCS_WHY_BOOT_DENIED 20
#define HERO_PROCS_WHY_BOOT_REFUSED 21
#define HERO_PROCS_WHY_FOLDER_DENIED 22
#define HERO_PROCS_WHY_FOLDER_NOT_FOLDER 23
#define HERO_PROCS_WHY_FOLDER_STREAM 24
#define HERO_PROCS_WHY_FOLDER_REFUSED 25
#define HERO_PROCS_WHY_FILE_REFUSED 26
#define HERO_PROCS_WHY_SNAPSHOT_DENIED 27
#define HERO_PROCS_WHY_SNAPSHOT_CHANGED 28
#define HERO_PROCS_WHY_SNAPSHOT_REFUSED 29
#define HERO_PROCS_WHY_ENTRY_REFUSED 30

/* The fields of one entry of `hero_procs_list`'s answer, each written and
 * followed by one zero byte, in this order. A field the platform did not
 * tell this caller is written empty, its zero byte alone:
 *
 *   0 the process's id, in decimal digits;
 *   1 its parent's id, in decimal digits: on POSIX the process that has the
 *     process now (1, or a reaper, where its parent ended), on Windows the id
 *     recorded when the process was made, which may by now name another
 *     process or none;
 *   2 its start time, in decimal digits: milliseconds since 1970-01-01
 *     00:00:00 UTC, which does not change while the process lives, so an id
 *     and a start time together name one process for as long as the system
 *     lives (on Linux the boot's time is known in seconds, so the figure is
 *     within a second of the true one and equal in every reading while the
 *     clock is not set);
 *   3 the id of its owner, as the system writes it: on POSIX the effective
 *     user's number in decimal digits, on Windows the SID of the token's user
 *     as `S-1-5-...`; empty where the system does not let this caller read
 *     it (a Windows process of another user);
 *   4 the owner's name, without a domain, UTF-8; empty where the system
 *     names none for that id, or field 3 is empty;
 *   5 its resident memory in bytes, in decimal digits;
 *   6 its virtual memory in bytes, in decimal digits;
 *   7 the processor time it has spent in its own code, in nanoseconds;
 *   8 the processor time the system has spent on its behalf, in nanoseconds:
 *     fields 5 to 8 are empty together, where the system does not let this
 *     caller read that process's usage (on Darwin a process of another user,
 *     or one that has ended and is not yet waited for), and mean what
 *     `hero_sys_process_usage` answers for the same process;
 *   9 the program's name: the name of its executable file, UTF-8 on Windows,
 *     the bytes the system holds on POSIX, which need not be valid UTF-8, and
 *     never empty text but where a process set its own name to nothing. */
#define HERO_PROCS_FIELDS 10

/* Every process of the machine this program may read, by the fill form, in
 * ascending order of id, `HERO_PROCS_FIELDS` zero-terminated fields each (the
 * list above). THE FILL FORM, as `hero_sys.h` says it: up to `count` bytes
 * are written into `buffer`, and the answer is how many bytes the WHOLE
 * answer has; where that is above `count` the buffer was too short, what it
 * holds is not the answer, and the caller asks again with at least that many
 * (a count of 0 only measures, and `buffer` may then be NULL). One call is
 * one reading, and two calls are two: processes begin and end between them.
 *
 * A process the system hides from this caller is not in the answer, and so is
 * none whose start time cannot be read, the start time being what tells one
 * process from the next that is given its id: a process that ended while the
 * list was read, a Linux process of another user where `/proc` is mounted
 * with `hidepid`, and on Windows the idle process (id 0) and a process the
 * caller may not open. Never an entry is made up for one. On Darwin the list
 * is the kernel's, `sysctl`'s `KERN_PROC_ALL`, and each process's usage is
 * read with `proc_pidinfo`; on
 * Linux it is `/proc`, read as `ps` reads it but for the resident memory,
 * which is read as `hero_sys_process_usage` reads it, a name cut at fifteen bytes
 * given back whole from the executable's own name where that begins with it;
 * on Windows `CreateToolhelp32Snapshot`, a process opened for
 * `PROCESS_QUERY_LIMITED_INFORMATION`, its times and memory counted as
 * `hero_sys_process_usage` counts them. On a POSIX system neither Darwin nor
 * Linux, -1 with `HERO_PROCS_UNSUPPORTED`; each failure with its reason
 * (`hero_procs_last_why`). */
int64_t hero_procs_list(void *buffer, uint64_t count);

/* The kind of the last call's failure on this thread, `HERO_PROCS_OK` after a
 * call that did not fail, and the platform's own number for it (0 where the
 * layer itself refused): `errno` on POSIX, `GetLastError` on Windows. */
int64_t hero_procs_last_error(void);
int64_t hero_procs_last_os_error(void);

/* The reason of the last call's failure on this thread, a `HERO_PROCS_WHY_*`
 * (above); 0 where the last call did not fail, or failed on a count with no
 * buffer or a system with no list, which no row holds. */
int64_t hero_procs_last_why(void);

/* How many rows the table holds on this platform, each a reason of its own,
 * and the reason at row `row`, from 0; 0 for a row past them. */
int64_t hero_procs_whys(void);
int64_t hero_procs_why_at(int64_t row);

/* The reason this member gives the platform's number `number` at the stage
 * `stage` (`HERO_PROCS_AT_*`): the stage's row of that number, then the row
 * every stage shares, then the stage's last row. */
int64_t hero_procs_why_of(int64_t stage, int64_t number);

/* The kind of the reason `why` on this platform, and its stage, its number
 * (the system's; 0 at `HERO_PROCS_AT_LAYER`; `INT64_MIN` where the row is its
 * stage's last, for every number) and 1 or 0 for whether a call of this
 * member can meet it, each set where its pointer is not NULL; -1 and nothing
 * set where this platform holds no row for it. */
int64_t hero_procs_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises);

/* The words of the reason `why`, the platform's number `number` in them, into
 * `buffer`, with no zero after them: answers their length in bytes, an answer
 * greater than `count` saying the buffer was short, which then holds nothing;
 * -1 where this platform holds no row for `why`. */
int64_t hero_procs_why_words(int64_t why, int64_t number, void *buffer, uint64_t count);
#endif
