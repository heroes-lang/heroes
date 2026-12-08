/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_sys.h — the platform layer's questions about the machine and about the
 * process itself (M-rebel-library; spec § 13): the host's name, who runs the
 * program, how large a page is and how many processors it may use, where the
 * user's folders are, what the environment holds, random bytes, how large
 * the terminal is, which system and processor it runs on, the system's
 * version, the user's name, the processor time spent, the load and the
 * machine's memory; and what a monitor of the machine reads (round 5): the
 * processors' time, a process's memory and time by its id and the counters of
 * the network interfaces. A volume's space is `hero_disk.h`'s
 * (`hero_disk_space`).
 *
 * A HEADER OF THE PLATFORM LAYER, AND NOT OF THE RUNTIME, as `hero_net.h` is:
 * its functions are defined in `platform/hero_sys.c`, a member of the archive
 * on every program's link line, which the linker takes only into a program
 * that calls one; a group binds them by naming this header,
 * `extern "hero_sys.h"`, with no `link` word and no flag. On Windows the
 * member, and only a program that takes it, links `bcrypt`, `shell32`,
 * `ole32`, `uuid`, `advapi32` and `iphlpapi`.
 *
 * WHAT IS NOT HERE IS IN `hero_os.h` ALREADY: the process's own id
 * (`hero_os_pid`), the path of its executable and the reading of one
 * variable of the environment.
 *
 * WHY C OF THE PROJECT'S OWN, AND NOT A BINDING OF THE PLATFORM'S: a user id
 * is a `uid_t` on POSIX and nothing on Windows, the environment is a global
 * of the C library on Linux, a function's answer on Darwin and a block of
 * UTF-16 on Windows, and each platform keeps a program's folders by a
 * convention of its own. So no platform type reaches this header: a group
 * sees `int64_t`, `uint64_t` and `void *`.
 *
 * NO CONDITIONAL BUT THE GUARD (held by the net's `runtime` suite): every
 * platform's arm of the member is compiled against these prototypes.
 *
 * EVERY FAILURE IS A VALUE, NEVER A FAULT: a function answers -1 and
 * `hero_sys_last_error()` then names the kind, `hero_sys_last_why()` the
 * reason, a row of the member's one table (WHY A CALL FAILED, below). Where a
 * platform has no such thing, a user id on Windows, the answer is -1 with
 * `HERO_SYS_UNSUPPORTED` and that thing's reason, never an invented number.
 *
 * THE FILL FORM. A function that answers bytes takes the caller's `buffer`
 * and its `count` of bytes, writes nothing past them, and answers how many
 * bytes the WHOLE answer has. Where that is above `count` the buffer was too
 * short: what it holds is not the answer, and the caller asks again with at
 * least that many. A `count` of 0 only measures, and `buffer` may then be
 * NULL. No zero byte ends the answer and none is counted. Text is UTF-8: on
 * POSIX the bytes the system holds, as they are, which need not be valid
 * UTF-8; on Windows converted from UTF-16, where a unit that is half of no
 * pair, which Windows allows in a name, crosses as the three bytes UTF-8's
 * rule would give that number. Those are not valid UTF-8, so a caller that
 * validates refuses that one text, as it refuses a POSIX name that is not
 * UTF-8, and nothing is replaced or dropped.
 *
 * NO DOOR WRITES THE ENVIRONMENT (the author's ruling, M-rebel-library): in C
 * a write of it beside another thread's read is undefined, so this layer
 * only reads. A C library the program binds that writes it (`setenv`,
 * `putenv`) beside a call of this header is that undefined behaviour, which
 * no lock here could close, since the library takes none.
 *
 * NOTHING IS KEPT BETWEEN CALLS but the last error, which is per thread: the
 * member holds no table and no lock, so every function may be called from any
 * thread at once.
 */

#ifndef HERO_SYS_H
#define HERO_SYS_H

#include <stdint.h>

/* The kinds of failure, the same numbers on every platform, and the numbers
 * `hero_stream.h` gives the kinds of the same names; the platform's own
 * number for the last failure is `hero_sys_last_os_error()`. */
#define HERO_SYS_OK 0
/* An argument the layer refuses, a count with no buffer behind it, or one
 * the system cannot hold: a process id past its ids, a path past its
 * length, a path that loops. */
#define HERO_SYS_INVALID 1
/* The machine names no such thing: no home folder for the user, no process
 * of the id, no launcher on the machine. */
#define HERO_SYS_NOT_FOUND 3
#define HERO_SYS_DENIED 5
/* The process or the machine has no memory, descriptor or process left, or
 * the answer is larger than the room the layer reads it into. */
#define HERO_SYS_LIMIT 8
/* The platform has no such thing, or the thing asked about is not one: a
 * user id on Windows, the size of an output that is not a terminal. */
#define HERO_SYS_UNSUPPORTED 11
#define HERO_SYS_OTHER 12
/* A path handed to be opened or shown names nothing, found by the launcher
 * or the shell rather than by a check before it (lane b41-errno-sys,
 * 2026-12-05, which found it told `HERO_SYS_NOT_FOUND`, a name's code). */
#define HERO_SYS_FILE_NOT_FOUND 13
/* The system answered a number past the 63 bits the layer answers it in (the
 * same lane, which found a time past them told `HERO_SYS_LIMIT`). */
#define HERO_SYS_DOES_NOT_FIT 14

/* WHY A CALL FAILED, ONE TABLE (lane b41-errno-sys, 2026-12-05; lane
 * b41-errno-net's shape, `platform/hero_layer_reasons.h`). Every reason a
 * call of this member fails for once it has asked the system, and its own
 * bounds, is a row of one table in `platform/hero_sys.c`: its reason
 * (`HERO_SYS_WHY_*`, the same number on every platform), the stage it is met
 * at, the system's number, its kind, whether a call can meet it, and its
 * words. The last failure's reason is `hero_sys_last_why`; its kind is
 * `hero_sys_last_error`'s. A refusal of an argument, a NULL buffer with a
 * count or a NULL pointer, has none: no row holds it, and its kind says all
 * of it. */

/* Where a call met its reason. */
/* Every stage: a reason worded the same wherever it is met. */
#define HERO_SYS_AT_EVERY 0
/* The layer's own bounds and findings, and what a platform has not: a row's
 * number is 0, and a call that met it on its way may carry the system's in
 * its words. */
#define HERO_SYS_AT_LAYER 1
/* The host's name: `gethostname`; Windows' `GetComputerNameExW`. */
#define HERO_SYS_AT_HOST 2
/* Windows' list of the running processes, which names the parent:
 * `CreateToolhelp32Snapshot`, `Process32FirstW`. */
#define HERO_SYS_AT_PARENT 3
/* The process's groups: `getgroups`. */
#define HERO_SYS_AT_GROUPS 4
/* The machine's numbers: `sysconf`; Windows' `GetActiveProcessorCount`. */
#define HERO_SYS_AT_NUMBERS 5
/* The home folder and the folders named from it: `getpwuid_r` where `HOME`
 * names none; Windows' `SHGetKnownFolderPath`. */
#define HERO_SYS_AT_HOME 6
/* The user's name: `getpwuid_r` where `USER` names none; Windows'
 * `GetUserNameW`. */
#define HERO_SYS_AT_NAME 7
/* Darwin's user's temporary folder: `confstr`. */
#define HERO_SYS_AT_RUNTIME 8
/* The launcher started: `posix_spawn` and the calls that make its
 * attributes. */
#define HERO_SYS_AT_SPAWN 9
/* The launcher waited for: `waitpid`. */
#define HERO_SYS_AT_WAIT 10
/* The launcher's exit status, a row's number: no system's error, so a number
 * this stage holds no row for is its last row's. */
#define HERO_SYS_AT_LAUNCHER 11
/* The signal that ended the launcher, a row's number, as the stage above. */
#define HERO_SYS_AT_SIGNALLED 12
/* The real path of the folder an item is shown in: `realpath`; Windows'
 * `GetFullPathNameW`. */
#define HERO_SYS_AT_FOLDER 13
/* Windows' copy of a target in UTF-16: `MultiByteToWideChar`. */
#define HERO_SYS_AT_TEXT 14
/* Windows' `ShellExecuteW`, its own answers at or below 32 a row's number,
 * as the launcher's stage. */
#define HERO_SYS_AT_SHELL 15
/* Windows' shell item of a path: `SHParseDisplayName`. */
#define HERO_SYS_AT_ITEM 16
/* Windows' Explorer asked to show it: `SHOpenFolderAndSelectItems`. */
#define HERO_SYS_AT_SHOW 17
/* Windows' copy of the environment: `GetEnvironmentStringsW`. */
#define HERO_SYS_AT_ENVIRONMENT 18
/* The generator for keys: `getentropy`; Windows' `BCryptGenRandom`. */
#define HERO_SYS_AT_RANDOM 19
/* The terminal's size: `ioctl`'s `TIOCGWINSZ`; Windows' `GetStdHandle` and
 * `GetConsoleScreenBufferInfo`. */
#define HERO_SYS_AT_TERMINAL 20
/* The system's version: `uname`; Windows' `ntdll` and `RtlGetVersion`. */
#define HERO_SYS_AT_VERSION 21
/* The process's own processor time: `getrusage`; Windows'
 * `GetProcessTimes`. */
#define HERO_SYS_AT_TIMES 22
/* The load averages: `getloadavg`. */
#define HERO_SYS_AT_LOAD 23
/* The machine's memory: Linux's `sysinfo`; Windows' `GlobalMemoryStatusEx`. */
#define HERO_SYS_AT_MEMORY 24
/* Darwin's `sysctl`: the memory's size, the clock, an interface's counters. */
#define HERO_SYS_AT_SYSCTL 25
/* Darwin's Mach calls, whose `kern_return_t` is a row's number, as the
 * launcher's stage: the pages counted, the processors' ticks, the clock's
 * units. */
#define HERO_SYS_AT_MACH 26
/* Windows' processors' time: `GetSystemTimes`. */
#define HERO_SYS_AT_PROCESSORS 27
/* Another process read by its id: Darwin's `proc_pidinfo`; Linux's
 * `/proc/<pid>/` files; Windows' `OpenProcess` and what reads its handle. */
#define HERO_SYS_AT_PROCESS 28
/* Linux's files of the machine in `/proc`: `stat` and `net/dev`. */
#define HERO_SYS_AT_PROC 29
/* The network interfaces' list: Darwin's `if_nameindex`; Windows'
 * `GetIfTable2`. */
#define HERO_SYS_AT_NET 30

/* The reasons. Each says, in its row's words, the cause; the message Rebel's
 * face begins with names what was asked: the folder, the target, the
 * process's id. */
#define HERO_SYS_WHY_ANSWER_LONG 1
#define HERO_SYS_WHY_TOO_LARGE 2
#define HERO_SYS_WHY_NO_ROOM 3
#define HERO_SYS_WHY_NO_USER_IDS 4
#define HERO_SYS_WHY_PARENT_UNLISTED 5
#define HERO_SYS_WHY_HOME_NO_RECORD 6
#define HERO_SYS_WHY_HOME_NO_FOLDER 7
#define HERO_SYS_WHY_NAME_NO_RECORD 8
#define HERO_SYS_WHY_RUNTIME_UNSET 9
#define HERO_SYS_WHY_RUNTIME_NONE 10
#define HERO_SYS_WHY_RUNTIME_LONG 11
#define HERO_SYS_WHY_PATH_LONG 12
#define HERO_SYS_WHY_PROC_LONG 13
#define HERO_SYS_WHY_PROCESS_HIDDEN 14
#define HERO_SYS_WHY_PROCESS_ID_LARGE 15
#define HERO_SYS_WHY_TERMINAL_SIZELESS 16
#define HERO_SYS_WHY_TERMINAL_NO_OUTPUT 17
#define HERO_SYS_WHY_LOAD_WINDOWS 18
#define HERO_SYS_WHY_UNREADABLE 19
#define HERO_SYS_WHY_SYSTEM_UNREAD 20
#define HERO_SYS_WHY_NO_MEMORY 21
#define HERO_SYS_WHY_NO_DESCRIPTOR 22
#define HERO_SYS_WHY_NO_OPEN_FILE 23
#define HERO_SYS_WHY_INTERRUPTED 24
#define HERO_SYS_WHY_FAULT 25
#define HERO_SYS_WHY_BAD_DESCRIPTOR 26
#define HERO_SYS_WHY_BAD_ARGUMENT 27
#define HERO_SYS_WHY_HOST_LONG 28
#define HERO_SYS_WHY_HOST_REFUSED 29
#define HERO_SYS_WHY_PARENT_EMPTY 30
#define HERO_SYS_WHY_PARENT_REFUSED 31
#define HERO_SYS_WHY_GROUPS_GREW 32
#define HERO_SYS_WHY_GROUPS_REFUSED 33
#define HERO_SYS_WHY_NUMBERS_NONE 34
#define HERO_SYS_WHY_NUMBERS_REFUSED 35
#define HERO_SYS_WHY_HOME_LONG 36
#define HERO_SYS_WHY_HOME_UNREAD 37
#define HERO_SYS_WHY_KNOWN_MISSING 38
#define HERO_SYS_WHY_KNOWN_DENIED 39
#define HERO_SYS_WHY_KNOWN_NONE 40
#define HERO_SYS_WHY_KNOWN_VIRTUAL 41
#define HERO_SYS_WHY_HOME_REFUSED 42
#define HERO_SYS_WHY_NAME_LONG 43
#define HERO_SYS_WHY_NAME_UNREAD 44
#define HERO_SYS_WHY_NAME_REFUSED 45
#define HERO_SYS_WHY_RUNTIME_UNDEFINED 46
#define HERO_SYS_WHY_RUNTIME_HELPER 47
#define HERO_SYS_WHY_RUNTIME_REFUSED 48
#define HERO_SYS_WHY_LAUNCH_ARGUMENTS 49
#define HERO_SYS_WHY_LAUNCH_PROCESSES 50
#define HERO_SYS_WHY_LAUNCH_MEMORY 51
#define HERO_SYS_WHY_LAUNCH_MISSING 52
#define HERO_SYS_WHY_LAUNCH_DENIED 53
#define HERO_SYS_WHY_LAUNCH_RULE 54
#define HERO_SYS_WHY_LAUNCH_NOT_PROGRAM 55
#define HERO_SYS_WHY_LAUNCH_ARCH 56
#define HERO_SYS_WHY_LAUNCH_LOOPS 57
#define HERO_SYS_WHY_LAUNCH_NAME_LONG 58
#define HERO_SYS_WHY_LAUNCH_THROUGH_FILE 59
#define HERO_SYS_WHY_LAUNCH_BUSY 60
#define HERO_SYS_WHY_LAUNCH_UNREAD 61
#define HERO_SYS_WHY_LAUNCH_LOADER 62
#define HERO_SYS_WHY_LAUNCH_NO_SPAWN 63
#define HERO_SYS_WHY_LAUNCH_REFUSED 64
#define HERO_SYS_WHY_WAIT_TAKEN 65
#define HERO_SYS_WHY_WAIT_REFUSED 66
#define HERO_SYS_WHY_LAUNCHER_REFUSED 67
#define HERO_SYS_WHY_LAUNCHER_SYNTAX 68
#define HERO_SYS_WHY_LAUNCHER_NO_FILE 69
#define HERO_SYS_WHY_LAUNCHER_NO_TOOL 70
#define HERO_SYS_WHY_LAUNCHER_ACTION 71
#define HERO_SYS_WHY_LAUNCHER_UNRUN 72
#define HERO_SYS_WHY_LAUNCHER_STATUS 73
#define HERO_SYS_WHY_LAUNCHER_SIGNAL 74
#define HERO_SYS_WHY_FOLDER_NONE 75
#define HERO_SYS_WHY_FOLDER_THROUGH_FILE 76
#define HERO_SYS_WHY_FOLDER_DENIED 77
#define HERO_SYS_WHY_FOLDER_LOOPS 78
#define HERO_SYS_WHY_FOLDER_NAME_LONG 79
#define HERO_SYS_WHY_FOLDER_UNREAD 80
#define HERO_SYS_WHY_FOLDER_BAD_NAME 81
#define HERO_SYS_WHY_FOLDER_REFUSED 82
#define HERO_SYS_WHY_TEXT_NOT_UTF8 83
#define HERO_SYS_WHY_TEXT_REFUSED 84
#define HERO_SYS_WHY_SHELL_NO_FILE 85
#define HERO_SYS_WHY_SHELL_DENIED 86
#define HERO_SYS_WHY_SHELL_NO_MEMORY 87
#define HERO_SYS_WHY_SHELL_NOT_PROGRAM 88
#define HERO_SYS_WHY_SHELL_SHARED 89
#define HERO_SYS_WHY_SHELL_NO_APPLICATION 90
#define HERO_SYS_WHY_SHELL_DDE_TIMEOUT 91
#define HERO_SYS_WHY_SHELL_DDE_FAILED 92
#define HERO_SYS_WHY_SHELL_NO_LIBRARY 93
#define HERO_SYS_WHY_SHELL_REFUSED 94
#define HERO_SYS_WHY_ITEM_NONE 95
#define HERO_SYS_WHY_ITEM_DENIED 96
#define HERO_SYS_WHY_ITEM_REFUSED 97
#define HERO_SYS_WHY_SHOW_DENIED 98
#define HERO_SYS_WHY_SHOW_REFUSED 99
#define HERO_SYS_WHY_ENVIRONMENT_NONE 100
#define HERO_SYS_WHY_ENVIRONMENT_REFUSED 101
#define HERO_SYS_WHY_RANDOM_FAILED 102
#define HERO_SYS_WHY_RANDOM_NONE 103
#define HERO_SYS_WHY_RANDOM_ARGUMENT 104
#define HERO_SYS_WHY_RANDOM_REFUSED 105
#define HERO_SYS_WHY_TERMINAL_NOT_ONE 106
#define HERO_SYS_WHY_TERMINAL_CLOSED 107
#define HERO_SYS_WHY_TERMINAL_WRITE_ONLY 108
#define HERO_SYS_WHY_TERMINAL_REFUSED 109
#define HERO_SYS_WHY_VERSION_NO_NTDLL 110
#define HERO_SYS_WHY_VERSION_NO_CALL 111
#define HERO_SYS_WHY_VERSION_REFUSED 112
#define HERO_SYS_WHY_TIMES_REFUSED 113
#define HERO_SYS_WHY_LOAD_UNREAD 114
#define HERO_SYS_WHY_LOAD_UNTOLD 115
#define HERO_SYS_WHY_LOAD_REFUSED 116
#define HERO_SYS_WHY_MEMORY_REFUSED 117
#define HERO_SYS_WHY_SYSCTL_SHORT 118
#define HERO_SYS_WHY_SYSCTL_UNKNOWN 119
#define HERO_SYS_WHY_SYSCTL_REFUSED 120
#define HERO_SYS_WHY_MACH_REFUSED 121
#define HERO_SYS_WHY_PROCESSORS_REFUSED 122
#define HERO_SYS_WHY_PROCESS_NONE 123
#define HERO_SYS_WHY_PROCESS_DENIED 124
#define HERO_SYS_WHY_PROCESS_UNTOLD 125
#define HERO_SYS_WHY_PROCESS_REFUSED 126
#define HERO_SYS_WHY_PROC_UNMOUNTED 127
#define HERO_SYS_WHY_PROC_DENIED 128
#define HERO_SYS_WHY_PROC_REFUSED 129
#define HERO_SYS_WHY_TEXT_ARGUMENT 130
#define HERO_SYS_WHY_NET_REFUSED 131

/* The machine's host name, by the fill form. On POSIX what `gethostname`
 * answers, the name the kernel holds, qualified or not as the machine was
 * set up; on Windows the DNS host name of the local computer
 * (`ComputerNameDnsHostname`), which is not qualified. */
int64_t hero_sys_host_name(void *buffer, uint64_t count);

/* The id of the process that started this one. On POSIX, once that process
 * has ended, the id of the one the system gave this one to (1, or a reaper).
 * On Windows the id recorded when this process was made: the parent may have
 * ended since, and the number may by now name another process. */
int64_t hero_sys_parent_pid(void);

/* The user and the group the process runs as, real and effective: POSIX's
 * `getuid`, `geteuid`, `getgid` and `getegid`, which cannot fail. On Windows
 * -1 with `HERO_SYS_UNSUPPORTED`: it names its users otherwise. */
int64_t hero_sys_user_id(void);
int64_t hero_sys_effective_user_id(void);
int64_t hero_sys_group_id(void);
int64_t hero_sys_effective_group_id(void);

/* The groups the process belongs to beside its own, POSIX's `getgroups`, by
 * the fill form with ids in place of bytes: up to `count` ids are written
 * into `ids`, and the answer is how many there are. Whether the effective
 * group is among them is the system's choice, and Darwin tells at most
 * sixteen. On Windows -1 with `HERO_SYS_UNSUPPORTED`. */
int64_t hero_sys_groups(int64_t *ids, uint64_t count);

/* The bytes of one page of memory: on Windows the page, not the 64 KiB grain
 * it reserves addresses by. */
int64_t hero_sys_page_size(void);

/* How many processors the program may run on at once, at least 1. On Linux
 * the ones the calling thread is allowed (`sched_getaffinity`, so `taskset`
 * and a container's set of processors are heeded; a container's quota of
 * time is not read), on Darwin, which has no such set, the ones online
 * (`sysconf`, and Mach's `host_info` where a sandbox refuses `sysctl` reads,
 * defect 3114), and on Windows the ones in the process's affinity mask, or
 * every active one where the process spans more than one group of
 * processors. */
int64_t hero_sys_processor_count(void);

/* The user's home folder, by the fill form. On POSIX `$HOME`, or where that
 * is unset or empty the folder the system's record of the user names
 * (`getpwuid_r`); on Windows the known folder `FOLDERID_Profile`
 * (`C:\Users\<name>`). `HERO_SYS_NOT_FOUND` where neither names one. The
 * path alone, here and in the two below: the layer neither makes the folder
 * nor asks whether it is there. */
int64_t hero_sys_home_folder(void *buffer, uint64_t count);

/* The folder a program keeps what it can make again in, by the fill form.
 * On Darwin `Library/Caches` under the home folder; on Linux and every other
 * POSIX `$XDG_CACHE_HOME` where it is set to an absolute path, else `.cache`
 * under the home folder; on Windows `FOLDERID_LocalAppData`
 * (`...\AppData\Local`). The folder is every program's: a program keeps its
 * own under a name of its own there. */
int64_t hero_sys_cache_folder(void *buffer, uint64_t count);

/* The folder a program keeps its settings in, by the fill form. On Darwin
 * `Library/Application Support` under the home folder; on Linux and every
 * other POSIX `$XDG_CONFIG_HOME` where it is set to an absolute path, else
 * `.config` under the home folder; on Windows `FOLDERID_RoamingAppData`
 * (`...\AppData\Roaming`). Every program's, as the one above. */
int64_t hero_sys_settings_folder(void *buffer, uint64_t count);

/* The folder a program keeps the data it makes and reads again in, by the
 * fill form (round 6). On Darwin `Library/Application Support` under the home
 * folder; on Linux and every other POSIX `$XDG_DATA_HOME` where it is set to
 * an absolute path, else `.local/share` under the home folder; on Windows
 * `FOLDERID_RoamingAppData`. Every program's, as the ones above. */
int64_t hero_sys_data_folder(void *buffer, uint64_t count);

/* The folder a program keeps in what outlasts a restart but is not worth
 * carrying to another machine (a history, a log, where a window stood), by
 * the fill form. On Darwin `Library/Application Support` under the home
 * folder, where Apple keeps an application's state too; on Linux and every
 * other POSIX `$XDG_STATE_HOME` where it is set to an absolute path, else
 * `.local/state` under the home folder; on Windows `FOLDERID_LocalAppData`,
 * which stays on the machine. Every program's. */
int64_t hero_sys_state_folder(void *buffer, uint64_t count);

/* The folder of the user's own sockets, pipes and locks, private to the user
 * and gone with the session, by the fill form. On Darwin the user's own
 * temporary folder, `confstr(_CS_DARWIN_USER_TEMP_DIR)`, its last slash left
 * out; on Linux and every other POSIX `$XDG_RUNTIME_DIR` where it is set to
 * an absolute path, and -1 with `HERO_SYS_NOT_FOUND` where it is not, which
 * the XDG specification leaves to the program; on Windows -1 with
 * `HERO_SYS_UNSUPPORTED`: it keeps no such folder. */
int64_t hero_sys_runtime_folder(void *buffer, uint64_t count);

/* Opens `target`, a URL or a path, in the application the user's system
 * keeps for it, and answers 0 once the system has taken it (round 6). On
 * Darwin `/usr/bin/open`, on Linux and every other POSIX `xdg-open` found by
 * `PATH`: started by `posix_spawn` with `target` as its one argument, no
 * shell between, the signals at their defaults and none blocked, and waited
 * for, its exit 0 the answer 0. On Windows `ShellExecuteW` with the verb
 * `open`, COM begun on the calling thread where it was not. THE CALLER
 * CHECKS WHAT IT HANDS: both programs read a target that begins with `-` as
 * an option. A NULL or empty target is `HERO_SYS_INVALID`; a launcher not
 * started is its spawn's reason (`HERO_SYS_AT_SPAWN`: not there
 * `HERO_SYS_NOT_FOUND`, a target that with the environment is more bytes
 * than the system hands a program, or no process left, `HERO_SYS_LIMIT`);
 * one that ended otherwise its exit status's reason, the status in
 * `hero_sys_last_os_error()` (`HERO_SYS_AT_LAUNCHER`: Darwin's `open` ends 1
 * for every refusal, a path gone and no application for its kind alike,
 * `HERO_SYS_OTHER`; xdg-open's 2, a file that is not there,
 * `HERO_SYS_FILE_NOT_FOUND`, its 3, no tool to open with,
 * `HERO_SYS_UNSUPPORTED`), and a signal that ended it its own reason, the
 * signal's number in `hero_sys_last_os_error()` (`HERO_SYS_AT_SIGNALLED`).
 * On Windows ShellExecute's own number (`HERO_SYS_AT_SHELL`): a file or a
 * folder not found `HERO_SYS_FILE_NOT_FOUND`, refused `HERO_SYS_DENIED`, no
 * application for its kind `HERO_SYS_UNSUPPORTED`. */
int64_t hero_sys_open(const char *target);

/* Shows the file or folder `path` names selected in the system's file
 * manager, and answers 0 once the system has taken it. On Darwin
 * `/usr/bin/open -R`, started and waited for as `hero_sys_open` starts its
 * launcher, Finder selecting the item in a window of its folder. On Linux and
 * every other POSIX the freedesktop.org file manager interface,
 * `org.freedesktop.FileManager1.ShowItems` on the session's D-Bus by
 * `dbus-send` found by `PATH`, the item named by a `file:` URI of its folder's
 * real path and its own name; where no file manager answers it, the folder
 * holding the item is opened by `xdg-open`, shown with nothing selected. On
 * Windows `SHOpenFolderAndSelectItems` on the item made by
 * `SHParseDisplayName` from its full path. THE CALLER CHECKS WHAT IT HANDS,
 * as for `hero_sys_open`: Darwin's `open` reads a path that begins with `-`
 * as an option. A NULL or empty path is `HERO_SYS_INVALID`; a path longer
 * than the system takes `HERO_SYS_INVALID` on Linux; a folder that is not
 * there `HERO_SYS_FILE_NOT_FOUND` on Linux (`HERO_SYS_AT_FOLDER`), and a path
 * the shell finds no item for on Windows (`HERO_SYS_AT_ITEM`); the rest as
 * `hero_sys_open` answers them. On Windows an `HRESULT` that carries a
 * Windows error is that error in `hero_sys_last_os_error()`, any other the
 * `HRESULT` itself. */
int64_t hero_sys_reveal(const char *path);

/* Every variable of the environment, by the fill form: each as its name, `=`
 * and its value, as the system holds it, followed by one zero byte, in the
 * system's order. An entry the system holds with no `=` is handed as it
 * stands, an empty one is left out, and so are Windows' own entries whose
 * name is empty (`=C:=C:\...`, the folder it remembers for each drive). One
 * call is one reading: on Windows a copy the system makes, on POSIX the C
 * library's own list, read as it stands (see NO DOOR WRITES THE ENVIRONMENT
 * above). On Windows a name is handed once, compared as Windows compares
 * names, without case: where the block this process was handed holds it
 * twice (`PATH` and `Path`, which only a parent building the block itself
 * gives), the first entry's spelling is kept and its value is the one
 * `GetEnvironmentVariableW` answers for the name, so it is the value a read
 * of that one variable answers (defect 2800). On POSIX a name is compared by
 * its bytes and every entry is handed, one name twice included. */
int64_t hero_sys_environment(void *buffer, uint64_t count);

/* `count` random bytes written into `buffer`, from the system's generator
 * for keys (`getentropy`; Windows' `BCryptGenRandom`), so fit for a unique
 * name or a key. Answers `count`, every byte written, or -1, and what the
 * buffer then holds is not to be used. On Linux it may wait, early in the
 * machine's start, until the system has gathered what it needs. */
int64_t hero_sys_random(void *buffer, uint64_t count);

/* The size of the terminal the process's standard output is, in characters:
 * its columns into `*columns` and its rows into `*rows`, both above 0, in
 * one reading. Answers 0, or -1 with `HERO_SYS_UNSUPPORTED` where the output
 * is not a terminal (a file, a pipe, none at all) or is one that tells no
 * size, the two then left as they were. */
int64_t hero_sys_terminal_size(int64_t *columns, int64_t *rows);

/* The systems `hero_sys_system` tells apart, the same numbers on every
 * platform. */
#define HERO_SYS_SYSTEM_OTHER 0
#define HERO_SYS_SYSTEM_DARWIN 1
#define HERO_SYS_SYSTEM_LINUX 2
#define HERO_SYS_SYSTEM_WINDOWS 3

/* Which system the program was built for and so runs on: Darwin, Linux,
 * Windows, or `HERO_SYS_SYSTEM_OTHER` for a POSIX system none of those. The
 * member's arm knows it when it is compiled; no call is made, and none
 * fails. */
int64_t hero_sys_system(void);

/* The processor architectures `hero_sys_architecture` tells apart, the same
 * numbers on every platform. */
#define HERO_SYS_ARCH_OTHER 0
#define HERO_SYS_ARCH_X86_64 1
#define HERO_SYS_ARCH_ARM64 2

/* The processor architecture the program was built for: x86-64, arm64, or
 * `HERO_SYS_ARCH_OTHER`. Known when the member is compiled, as the system
 * is; none fails. A program built for x86-64 and run by a translator on an
 * arm64 machine answers x86-64. */
int64_t hero_sys_architecture(void);

/* The system's version, by the fill form, as the system writes it. On POSIX
 * the release `uname` answers, the kernel's, which `uname -r` prints: on
 * Darwin the kernel's number, not macOS's own, though the two may agree. On
 * Windows `major.minor.build` from
 * `RtlGetVersion`, which no manifest changes, as `GetVersionExW` is changed;
 * it is found in `ntdll` when the call is made, so a
 * program links no library for it, and where it is not there the answer is
 * -1 with `HERO_SYS_UNSUPPORTED`. */
int64_t hero_sys_system_version(void *buffer, uint64_t count);

/* The name of the user the process runs as, by the fill form. On POSIX the
 * name the system's record of the effective user holds (`getpwuid_r`), or
 * where no record names one, `$USER` where it is set and not empty;
 * `HERO_SYS_NOT_FOUND` where neither names one. On Windows the name
 * `GetUserNameW` answers, of the thread's user, without its domain. */
int64_t hero_sys_user_name(void *buffer, uint64_t count);

/* The processor time the process has spent, every thread of it, in
 * nanoseconds: in its own code into `*user_ns`, in the system's on its
 * behalf into `*system_ns`, in one reading. Answers 0, or -1 with the two
 * left as they were. On POSIX `getrusage` of the process itself, counted
 * in microseconds; on Windows `GetProcessTimes`, in units of 100
 * nanoseconds. */
int64_t hero_sys_process_times(int64_t *user_ns, int64_t *system_ns);

/* The system's load averages over the last one, five and fifteen minutes,
 * each multiplied by 1000 and rounded, so 1.5 processes waiting is 1500:
 * POSIX's `getloadavg`, in one reading. Answers 0, or -1 with the three
 * left as they were; on Windows, which keeps no such average, -1 with
 * `HERO_SYS_UNSUPPORTED`. */
int64_t hero_sys_load_average(int64_t *one, int64_t *five, int64_t *fifteen);

/* The machine's memory, in bytes, in one reading: all of it the system
 * manages into `*total`, and what it could give programs now without
 * writing anything out to disk into `*available`, never above `*total`.
 * Answers 0, or -1 with the two left as they were.
 * On Darwin the total is `sysctl`'s `hw.memsize`, or Mach's `host_info`
 * where a sandbox refuses `sysctl` reads (defect 3114), and the available the
 * free and inactive pages `host_statistics64` counts, times the kernel's
 * page; the pages the compressor holds are not counted as available. On
 * Linux both are `/proc/meminfo`'s, `MemTotal` and `MemAvailable` (the
 * kernel's own estimate, since 3.14), and where that file cannot be read or
 * names no `MemAvailable`, `sysinfo`'s total and its free and buffer
 * memory, which is less than the kernel could give; a container's limit is
 * not read on either path. On Windows `GlobalMemoryStatusEx`'s
 * `ullTotalPhys` and `ullAvailPhys`. On a POSIX system neither Darwin nor
 * Linux, -1 with `HERO_SYS_UNSUPPORTED`. */
int64_t hero_sys_memory(int64_t *total, int64_t *available);

/* The time the machine's processors have spent since it started, summed over
 * every processor, in MICROSECONDS (nanoseconds summed over 256 processors
 * pass what 64 bits hold within a year and a half), in one reading: running
 * programs' own code, niced ones included, into `*user_us`; the system's own
 * code, interrupts included, into `*system_us`; idle into `*idle_us`; idle
 * while a read or a write the system waits for is pending into
 * `*waiting_us`; taken by a hypervisor for another machine into
 * `*stolen_us`. Answers 0, or -1 with the five left as they were.
 * On Darwin the ticks `host_processor_info` counts for each processor, a tick
 * being `kern.clockrate`'s, summed in 64 bits, waiting and stolen 0, which
 * it does not tell apart; on Linux the first line of `/proc/stat`, in the
 * ticks of `sysconf(_SC_CLK_TCK)`, interrupts and soft interrupts in the
 * system's, guests' time left in the user's where the kernel counts it; on
 * Windows `GetSystemTimes`, whose kernel time holds the idle time, taken out
 * of the system's here, waiting and stolen 0. On a POSIX system neither
 * Darwin nor Linux, -1 with `HERO_SYS_UNSUPPORTED`. Darwin counts each
 * processor's ticks in 32 bits, so one of them starts again from 0 after
 * about 497 days of its time: a later reading then has less, and a caller
 * comparing two readings says so rather than reading a negative span. */
int64_t hero_sys_cpu_times(int64_t *user_us, int64_t *system_us, int64_t *idle_us, int64_t *waiting_us, int64_t *stolen_us);

/* What the process `pid` holds and has spent, in one reading: its resident
 * memory in bytes into `*resident`, its virtual memory in bytes into
 * `*virtual_bytes`, and the processor time it has spent, every thread of it,
 * in its own code into `*user_ns` and in the system's on its behalf into
 * `*system_ns`, in nanoseconds. Answers 0, or -1 with the four left as they
 * were: `HERO_SYS_INVALID` for an id below 1 or above what the platform's
 * ids hold, `HERO_SYS_NOT_FOUND` where no process has that id (on Darwin one
 * that has ended and is not yet waited for among them),
 * `HERO_SYS_DENIED` where the system does not let this process read that one
 * (on Darwin a process of another user; on Linux one `/proc`'s `hidepid`
 * hides, asked of the process by `kill` with no signal where its files are
 * not there), `HERO_SYS_UNSUPPORTED` on a Linux whose `/proc` is not
 * mounted, and `HERO_SYS_DOES_NOT_FIT` where a time passes 63 bits of
 * nanoseconds. On Darwin `proc_pidinfo`'s
 * `PROC_PIDTASKINFO`, its times converted by `mach_timebase_info` and the
 * virtual memory the size of the address space; on Linux `/proc/<pid>/stat`
 * for the times, in the ticks of `sysconf(_SC_CLK_TCK)`, and the virtual
 * memory, and the resident memory from the `Rss:` of `/proc/<pid>/smaps_rollup`,
 * the kernel's count of the pages the process holds, or where this process
 * may not read that file from `/proc/<pid>/statm`, never from `stat`, whose
 * count the kernel keeps in parts for each processor and reads 0 for a child
 * just started; on Windows `GetProcessTimes` and `K32GetProcessMemoryInfo` of a
 * handle `OpenProcess` gives for `PROCESS_QUERY_LIMITED_INFORMATION`, the
 * resident memory the working set and the virtual memory the bytes committed
 * for the process alone (`PagefileUsage`), not its address space. A process
 * that has ended and is not yet waited for answers what the system still
 * keeps of it, on Linux a resident memory of 0, or `HERO_SYS_NOT_FOUND`. On
 * a POSIX system neither Darwin nor Linux, -1 with `HERO_SYS_UNSUPPORTED`. */
int64_t hero_sys_process_usage(int64_t pid, int64_t *resident, int64_t *virtual_bytes, int64_t *user_ns, int64_t *system_ns);

/* The counters of every network interface of the machine since it started,
 * by the fill form, in the system's order (on Darwin each interface is
 * asked in turn, so two of them are not read at one moment): for each
 * interface its name's bytes and one zero byte, then eight counters, each
 * written in decimal digits and followed by one zero byte: the bytes
 * received, the bytes sent, the packets received, the packets sent, the
 * errors receiving, the errors sending, the packets dropped received and the
 * packets dropped sent. No interface is left out but Windows' filter
 * interfaces, which count again what an interface below them counts. On
 * Darwin the interfaces `if_nameindex` lists, each one's exact counters asked
 * of the interface MIB (`IFMIB_IFDATA`), the dropped sent its send queue's
 * drops, counted in 32 bits (the list `NET_RT_IFLIST2` gives an ordinary
 * process cuts its bytes to 32 bits and rounds them to KiB); on Linux
 * `/proc/net/dev`, read whole, its dropped packets the `drop` columns; on
 * Windows `GetIfTable2`, each row's `Alias` the name, its unicast and other
 * packets added, its discards the dropped. On a POSIX system neither Darwin
 * nor Linux, -1 with `HERO_SYS_UNSUPPORTED`. */
int64_t hero_sys_network_counters(void *buffer, uint64_t count);

/* The kind of the last call's failure on this thread, `HERO_SYS_OK` after a
 * call that did not fail, and the platform's own number for it (0 where the
 * layer itself refused): `errno` on POSIX, a launcher's exit status or the
 * signal that ended it, a Mach call's `kern_return_t` on Darwin; on Windows
 * `GetLastError`, ShellExecute's own answer, the Windows error an `HRESULT`
 * carries or the `HRESULT` itself where it carries none, or the `NTSTATUS`
 * of the random generator or of `RtlGetVersion`. */
int64_t hero_sys_last_error(void);
int64_t hero_sys_last_os_error(void);

/* The reason of the last call's failure on this thread, a `HERO_SYS_WHY_*`
 * (above); 0 where the last call did not fail, or failed on an argument,
 * which no row holds. */
int64_t hero_sys_last_why(void);

/* How many rows the table holds on this platform, each a reason of its own,
 * and the reason at row `row`, from 0; 0 for a row past them. */
int64_t hero_sys_whys(void);
int64_t hero_sys_why_at(int64_t row);

/* The reason this member gives the platform's number `number` at the stage
 * `stage` (`HERO_SYS_AT_*`): the stage's row of that number, then the row
 * every stage shares, then the stage's last row. At a stage whose numbers
 * are no system's errors, the launcher's exit status, the signal that ended
 * it, a Mach call's answer, ShellExecute's, the rows every stage shares are
 * passed over: a status of 12 is no `ENOMEM`. */
int64_t hero_sys_why_of(int64_t stage, int64_t number);

/* The kind of the reason `why` on this platform, and its stage, its number
 * (the system's; 0 at `HERO_SYS_AT_LAYER`; `INT64_MIN` where the row is its
 * stage's last, for every number) and 1 or 0 for whether a call of this
 * member can meet it, each set where its pointer is not NULL; -1 and nothing
 * set where this platform holds no row for it. */
int64_t hero_sys_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises);

/* The words of the reason `why`, the platform's number `number` in them, into
 * `buffer`, with no zero after them: answers their length in bytes, an answer
 * greater than `count` saying the buffer was short, which then holds nothing;
 * -1 where this platform holds no row for `why`. */
int64_t hero_sys_why_words(int64_t why, int64_t number, void *buffer, uint64_t count);

#endif
