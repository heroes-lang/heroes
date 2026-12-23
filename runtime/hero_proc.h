/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_proc.h — the platform layer's child processes: a process a program
 * holds as a handle, started, fed, read, waited for and stopped
 * (M-rebel-library; spec § 13).
 *
 * A HEADER OF THE PLATFORM LAYER, AND NOT OF THE RUNTIME, as `hero_net.h`
 * is: its functions are defined in `platform/hero_proc.c`, a member of the
 * archive on every program's link line, which the linker takes only into a
 * program that calls one; a group binds them by naming this header,
 * `extern "hero_proc.h"`, with no `link` word and no flag. The member calls
 * `hero_stream.h`'s, so a program that takes it takes the streams too.
 *
 * WHAT `hero_os.h` ALREADY HAS, AND WHAT THIS ADDS: `hero_run_go` runs a
 * program to its end and answers its exit code. Here the process is LIVE: the
 * call that starts it returns at once, and the program writes to it, reads
 * from it, asks whether it has ended, waits for it or stops it.
 *
 * WHY C OF THE PROJECT'S OWN, AND NOT A BINDING OF THE PLATFORM'S: POSIX
 * starts a process from an array of words and names it by a `pid_t`, which
 * the system hands to another process once this one is waited for; Windows
 * starts it from ONE line the child's C runtime cuts back into words, and
 * names it by a `HANDLE`. How a process ended is a status word read through
 * macros on one and an exit code on the other. So no platform type reaches
 * this header: a group sees `int64_t`, `uint64_t`, `void *`, `const char *`
 * and the two handles below.
 *
 * NO CONDITIONAL BUT THE GUARD (held by the net's `runtime` suite): every
 * platform's arm of the member is compiled against these prototypes.
 *
 * EVERY FAILURE IS A VALUE, NEVER A FAULT: a function handing out a handle
 * answers NULL, one answering a number -1, and `hero_proc_last_error()` then
 * names the kind. A process is a handle the layer issues and checks, never an
 * address it reads through, so one released already, NULL, or one this layer
 * never issued is `HERO_PROC_NOT_OPEN`, never a read of freed memory, never
 * another process that took its number, and never a signal sent to a process
 * the system gave the same id later. A handle of another member of the
 * layer, a stream's or a socket's, is one this layer never issued,
 * `HERO_PROC_NOT_OPEN` too, and never one of its slots: each table's handles
 * carry a tag of their own since 2026-11-16 (`platform/hero_handle_tag.h`).
 *
 * THE CHILD IS HANDED ITS THREE STREAMS AND NOTHING ELSE OF THE LAYER'S:
 * every descriptor the layer opens is close-on-exec and every `HANDLE` not
 * inheritable (`hero_stream.h`), and the child's three are copied into it by
 * this member's own act. On Windows, on Darwin and on Linux with glibc 2.34
 * or later it inherits nothing else at all; on another C library a
 * descriptor some C library of the program opened without close-on-exec is
 * inherited, as every child there inherits it.
 */

#ifndef HERO_PROC_H
#define HERO_PROC_H

#include <stdint.h>

#include "hero_stream.h"

/* A process this layer started and the program holds: a group declares it as
 * a handle, `record Proc tag hero_proc`, which `hero_proc_release` gives
 * back. */
typedef struct hero_proc hero_proc;

/* The kinds of failure, the same numbers on every platform, and where
 * `hero_stream.h` has the kind, its number; the platform's own number for the
 * last failure is `hero_proc_last_os_error()`. */
#define HERO_PROC_OK 0
/* An argument the layer refuses: no program, a list that does not end with a
 * zero byte, a variable that is not `NAME=value`, text that is not UTF-8
 * (Windows), a kind that is none of those below, or a pipe asked of a stream
 * that is none, or was taken already. Also a program's path the system does
 * not take: longer than it takes, a name in it longer than it takes, or links
 * in it that loop (defect 3090; `HERO_PROC_WHY_PATH_*`). */
#define HERO_PROC_INVALID 1
/* The process is none this layer holds: released already, or never one. Also
 * a stream handed to `hero_proc_start` that is no open stream. */
#define HERO_PROC_NOT_OPEN 2
/* The program is not there: no file of that path, or of that name in any
 * folder the search reads. Told by the call that starts it, on every
 * platform, never by a child that ends quietly. A file that is there and
 * whose interpreter is not is `HERO_PROC_NO_INTERPRETER`. */
#define HERO_PROC_NOT_FOUND 3
/* The system refused: the file is not this user's to run, the interpreter it
 * names may not be run, it stands on a mount that runs nothing, or the process
 * is not this user's to stop. */
#define HERO_PROC_DENIED 5
/* The working folder is none the child can start in: not there, a file, or
 * not this user's to enter. The platform's number says which. */
#define HERO_PROC_NOT_A_DIRECTORY 6
/* The program's path names a folder, which no system runs (defect 3088: it
 * was `HERO_PROC_DENIED`, the system's own answer, EACCES on POSIX and
 * `ERROR_ACCESS_DENIED` on Windows, which the start then asks the folder
 * of). By name, a folder on the PATH is passed over by the search, and
 * nothing of that name there is `HERO_PROC_NOT_FOUND`. */
#define HERO_PROC_IS_A_DIRECTORY 7
/* The process or the machine has no process, descriptor, handle or memory
 * left, a start's lists among them; the layer holds as many processes as it
 * can (4,096); or the arguments and variables are more than the system takes
 * for a start. */
#define HERO_PROC_LIMIT 8
/* The platform, or the stream, has no such thing: a request to end on
 * Windows (`hero_proc_terminate`), or a stream that stands on no descriptor
 * handed to a child. */
#define HERO_PROC_UNSUPPORTED 11
#define HERO_PROC_OTHER 12
/* The process has not ended, where the call answers only once it has
 * (`hero_proc_cpu`). */
#define HERO_PROC_RUNNING 13
/* The file is there and the system does not run it as a program: a script
 * with no `#!` line, another machine's binary; on Windows also a batch file
 * (`.bat`, `.cmd`), which the layer refuses itself, since `cmd.exe` runs it
 * and reads its line by rules no quoting here can meet. */
#define HERO_PROC_NOT_A_PROGRAM 14
/* The process has ended, where the call needs one that has not: a group is
 * named by a process of it that runs or is stopped (`hero_proc_signal`,
 * `hero_proc_give_terminal`, a start joining a group). */
#define HERO_PROC_ENDED 15
/* The file is there, and the interpreter it names is not, or cannot be
 * reached by its path: a script whose `#!` line names a program nothing
 * stands at, or a program whose loader is not (an ELF program's
 * `PT_INTERP`). POSIX's `execve` answers `ENOENT` for it, `ENOTDIR` where the
 * interpreter's path runs through a file, `ELOOP` where its links loop or,
 * on Linux, scripts are nested past the interpreters it follows, and
 * `ENAMETOOLONG` where a name in it is past what the system takes, exactly as
 * for a file whose own path is so; the layer tells them apart by the file its
 * search found, which `stat` finds there after the refusal, and the
 * platform's number is the one `execve` answered (defects 3075 and 3089).
 * `hero_proc_last_found` names the file. Never on Windows, which starts no
 * script by its first line and tells a missing DLL by the child's own exit. */
#define HERO_PROC_NO_INTERPRETER 16

/* WHY A START FAILED, ONE TABLE (lane b41-proctable, 2026-12-04; defects
 * 3090 to 3093). Every reason `hero_proc_start` fails for once it has asked
 * the system or measured what it was handed is a row of one table in
 * `platform/hero_proc.c`: its reason (`HERO_PROC_WHY_*`, the same number on
 * every platform), the stage it is met at, the system's number for it, its
 * kind, whether a start of this layer can meet it, and its words. The last
 * failed start's reason is `hero_proc_last_why`; its kind is
 * `hero_proc_last_error`'s. A refusal of a stream or of a group's leader
 * before the launch has none. The doors below read the table, and none of
 * them changes the last failure.
 *
 * AND EVERY REASON THE SYSTEM REFUSES A CALL THAT IS NO START FOR, with a
 * number of its own (lane b41-errno-sys, 2026-12-05, the draft
 * signal-permission-words, lane proctable's, measured): a signal to the
 * process or to its group, the terminal handed to a group or taken back, a
 * group read; each its stage below, and the same doors. A child that has
 * ended, which the layer refuses itself, has none: its kind says it. A stream
 * that is no terminal and one that is not this process's controlling
 * terminal are the layer's own rows (defect 3112): each was its kind alone,
 * told as a request this platform has not. So is a group that is this
 * process's own (defect 3113), told as a refusal of what the layer was
 * handed. */

/* Where a call met its reason. */
/* The layer's own measure of what it was handed, before the system is asked:
 * a row's number is then the bound it holds, never a system's number. */
#define HERO_PROC_AT_LAYER 1
/* The search for the program: its own path, or its name in PATH (POSIX). */
#define HERO_PROC_AT_SEARCH 2
/* The child's working folder. */
#define HERO_PROC_AT_FOLDER 3
/* The system's start of the file the search found, or on Windows of the
 * program its own search finds. */
#define HERO_PROC_AT_START 4
/* The child's move into the process group it was to join (POSIX). */
#define HERO_PROC_AT_GROUP 5
/* A signal to the process alone: `kill` of its pid (POSIX), sent by
 * `hero_proc_signal` with `group` 0, `hero_proc_terminate` and
 * `hero_proc_kill`; on Windows `hero_proc_kill`'s `TerminateProcess`. */
#define HERO_PROC_AT_SIGNAL 6
/* A signal to every process of the group the process stands in: `kill` of
 * the group's number (POSIX), `hero_proc_signal` with `group` 1. */
#define HERO_PROC_AT_GROUP_SIGNAL 7
/* The group in front at the terminal set or read: `tcsetpgrp`, by
 * `hero_proc_give_terminal` and `hero_proc_take_terminal`, and `tcgetpgrp`,
 * by `hero_proc_holds_terminal` (POSIX). */
#define HERO_PROC_AT_TERMINAL 8
/* The group a process stands in read: `getpgid` (POSIX), by
 * `hero_proc_signal` with `group` 1, `hero_proc_give_terminal` and a start
 * that joins a group. */
#define HERO_PROC_AT_GROUP_READ 9
/* A wait for the process, or a look at whether it has ended: `waitid` and
 * `wait4` (POSIX), `WaitForSingleObject` and `GetExitCodeProcess` (Windows),
 * by `hero_proc_wait`, `hero_proc_state`, `hero_proc_heed` and
 * `hero_proc_cpu` (defect 3115). */
#define HERO_PROC_AT_WAIT 10

/* The reasons. Each says, in its row's words, the file and the cause. */
#define HERO_PROC_WHY_ARGUMENTS 1
#define HERO_PROC_WHY_VARIABLES 2
#define HERO_PROC_WHY_PROCESSES 3
#define HERO_PROC_WHY_FORM 4
#define HERO_PROC_WHY_PATH_ROOM 5
#define HERO_PROC_WHY_WHOLE_ROOM 6
#define HERO_PROC_WHY_HERE_UNREAD 7
#define HERO_PROC_WHY_LINE 8
#define HERO_PROC_WHY_BLOCK 9
#define HERO_PROC_WHY_BATCH 10
#define HERO_PROC_WHY_TEXT 11
#define HERO_PROC_WHY_NO_PROGRAM 12
#define HERO_PROC_WHY_PATH_THROUGH_FILE 13
#define HERO_PROC_WHY_PATH_LOOPS 14
#define HERO_PROC_WHY_PATH_LONG 15
#define HERO_PROC_WHY_PATH_DENIED 16
#define HERO_PROC_WHY_PATH_UNREAD 17
#define HERO_PROC_WHY_SEARCH_REFUSED 18
#define HERO_PROC_WHY_FOLDER_NONE 19
#define HERO_PROC_WHY_FOLDER_FILE 20
#define HERO_PROC_WHY_FOLDER_DENIED 21
#define HERO_PROC_WHY_FOLDER_LOOPS 22
#define HERO_PROC_WHY_FOLDER_LONG 23
#define HERO_PROC_WHY_FOLDER_REFUSED 24
#define HERO_PROC_WHY_NEEDS_NONE 25
#define HERO_PROC_WHY_NEEDS_THROUGH_FILE 26
#define HERO_PROC_WHY_NEEDS_LOOPS 27
#define HERO_PROC_WHY_NEEDS_LONG 28
#define HERO_PROC_WHY_NEEDS_FOLDER 29
#define HERO_PROC_WHY_NEEDS_UNREAD 30
#define HERO_PROC_WHY_IS_FOLDER 31
#define HERO_PROC_WHY_NOT_A_FILE 32
#define HERO_PROC_WHY_NOT_RUNNABLE 33
#define HERO_PROC_WHY_NO_EXEC_MOUNT 34
#define HERO_PROC_WHY_INTERPRETER_FOLDER 35
#define HERO_PROC_WHY_INTERPRETER_NOT_A_FILE 36
#define HERO_PROC_WHY_INTERPRETER_DENIED 37
#define HERO_PROC_WHY_INTERPRETER_NO_EXEC 38
#define HERO_PROC_WHY_DENIED 39
#define HERO_PROC_WHY_NOT_A_PROGRAM 40
#define HERO_PROC_WHY_SCRIPT_UNENDED 41
#define HERO_PROC_WHY_SCRIPT_UNREAD 42
#define HERO_PROC_WHY_SCRIPT_NAMES_NONE 43
#define HERO_PROC_WHY_SCRIPT_NESTED 44
#define HERO_PROC_WHY_SCRIPT_FOREIGN 45
#define HERO_PROC_WHY_SCRIPT_UNOPENED 46
#define HERO_PROC_WHY_OTHER_MACHINE 47
#define HERO_PROC_WHY_DAMAGED 48
#define HERO_PROC_WHY_MALFORMED 49
#define HERO_PROC_WHY_FAULT 50
#define HERO_PROC_WHY_ARGUMENT_BYTES 51
#define HERO_PROC_WHY_NO_MEMORY 52
#define HERO_PROC_WHY_NO_PROCESS 53
#define HERO_PROC_WHY_NO_DESCRIPTOR 54
#define HERO_PROC_WHY_NO_OPEN_FILE 55
#define HERO_PROC_WHY_BUSY 56
#define HERO_PROC_WHY_UNREAD 57
#define HERO_PROC_WHY_POWERS 58
#define HERO_PROC_WHY_GROUP 59
#define HERO_PROC_WHY_JOINING 60
#define HERO_PROC_WHY_START_INVALID 61
#define HERO_PROC_WHY_DESCRIPTOR 62
#define HERO_PROC_WHY_NO_SPAWN 63
#define HERO_PROC_WHY_START_REFUSED 64
#define HERO_PROC_WHY_BAD_NAME 65
#define HERO_PROC_WHY_ELEVATION 66
#define HERO_PROC_WHY_ATTRIBUTES 67
/* The calls that are no start (lane b41-errno-sys, 2026-12-05). */
#define HERO_PROC_WHY_SIGNAL_DENIED 68
#define HERO_PROC_WHY_SIGNAL_INVALID 69
#define HERO_PROC_WHY_SIGNAL_REFUSED 70
#define HERO_PROC_WHY_END_UNDER_WAY 71
#define HERO_PROC_WHY_END_HANDLE 72
#define HERO_PROC_WHY_GROUP_SIGNAL_DENIED 73
#define HERO_PROC_WHY_GROUP_SIGNAL_REFUSED 74
#define HERO_PROC_WHY_TERMINAL_SESSION 75
#define HERO_PROC_WHY_TERMINAL_INVALID 76
#define HERO_PROC_WHY_TERMINAL_DESCRIPTOR 77
#define HERO_PROC_WHY_TERMINAL_REFUSED 78
#define HERO_PROC_WHY_GROUP_READ_REFUSED 79
/* The layer's own refusals of a call that is no start, each a row of its own
 * at `HERO_PROC_AT_LAYER`: a stream that is no terminal, and one that is not
 * this process's controlling terminal (defect 3112). */
#define HERO_PROC_WHY_NO_TERMINAL 80
#define HERO_PROC_WHY_NOT_CONTROLLING 81
/* And a group that is this process's own, named by a child or joined by a
 * start (defect 3113). */
#define HERO_PROC_WHY_OWN_GROUP 82
#define HERO_PROC_WHY_JOIN_OWN_GROUP 83
/* A wait the system refused (defect 3115): the child something else in this
 * program waited for first, which the system no longer knows (POSIX's
 * ECHILD), the wait's options refused, and the stage's last row. Each was
 * `HERO_PROC_OTHER` alone, which the face told as *the system refused*. */
#define HERO_PROC_WHY_LOST 84
#define HERO_PROC_WHY_WAIT_INVALID 85
#define HERO_PROC_WHY_WAIT_REFUSED 86

/* What each of the child's input, output and error is, for
 * `hero_proc_start`. */
/* The parent's own: the child reads what this process reads, or writes where
 * it writes. Where this process was started without that stream, the child
 * has none either. */
#define HERO_PROC_STDIO_PARENT 0
/* Nothing: the null device, which reads as empty and takes what is written. */
#define HERO_PROC_STDIO_NOTHING 1
/* A new pipe, whose other end the program takes as a stream
 * (`hero_proc_pipe`). */
#define HERO_PROC_STDIO_PIPE 2
/* A stream the program holds, handed beside the kind: a file, a pipe's end,
 * one of its own three. The program keeps its stream, and closes it itself. */
#define HERO_PROC_STDIO_STREAM 3

/* What the child's environment is, for `hero_proc_start`. */
/* This process's own, as it stands when the child starts. */
#define HERO_PROC_ENV_PARENT 0
/* Exactly the list handed, and no variable of this process's. */
#define HERO_PROC_ENV_GIVEN 1

/* Which process group the child starts in, for `hero_proc_start` (feature
 * 2670): what a shell's job control stands on. */
/* This process's own, as every child before it: a Ctrl-C at the terminal
 * reaches the child and this process both. */
#define HERO_PROC_GROUP_PARENT 0
/* A group of its own, the child its leader and its number the child's own: a
 * job's first program, which the terminal can be handed to and a signal can
 * reach alone. */
#define HERO_PROC_GROUP_NEW 1
/* The group `leader` stands in, read when the child starts: a job's later
 * programs join its first. `leader` is a process this layer started and the
 * program holds, which has not ended and does not stand in this process's
 * own group. */
#define HERO_PROC_GROUP_JOIN 2

/* Which of the child's three streams, for `hero_proc_pipe`. */
#define HERO_PROC_INPUT 0
#define HERO_PROC_OUTPUT 1
#define HERO_PROC_ERROR 2

/* Starts `program` and answers the handle of the process, which runs beside
 * this one from then on; or NULL, and then no process was started.
 *
 * THE PROGRAM: a path where it holds a separator (`/`, or `\` on Windows),
 * read in this process's folder where it is relative; else a name, looked
 * for in the folders of THIS process's `PATH`, in their order, an empty
 * entry being this process's folder (`/usr/bin:/bin` where `PATH` is unset).
 * On Windows the search is the system's own: this program's folder, this
 * process's folder and the system's folders, then `PATH`, and a name with no
 * extension is tried as `.exe`. One that is not there is
 * `HERO_PROC_NOT_FOUND`, and one that is there and whose interpreter is not,
 * or cannot be reached by its path, `HERO_PROC_NO_INTERPRETER`. The child's
 * first word is `program` as written.
 *
 * THE ARGUMENTS, WHICH NEED NO QUOTING: `arguments` is `arguments_count`
 * bytes holding each argument followed by one zero byte, in order, so an
 * argument is any bytes but a zero, an empty one included, and no shell
 * reads them. A count of 0 is no arguments; any other list must end with a
 * zero byte. On POSIX each reaches the child as its bytes. On Windows a
 * child is handed one line, which the layer writes by the rule
 * `CommandLineToArgvW` and the C runtime undo, so a child that reads its
 * line that way gets each argument back whole; the arguments must be UTF-8.
 * As many as the system takes, the layer counting none itself (defect 3271):
 * on POSIX E2BIG, told with the limit met and the measure the system holds
 * against it, a pointer counted with each argument and variable (defect
 * 3405), and on Windows a line past 32,767 characters, are `HERO_PROC_LIMIT`.
 *
 * THE ENVIRONMENT: `HERO_PROC_ENV_PARENT`, and `environment` is not read; or
 * `HERO_PROC_ENV_GIVEN`, and it is `environment_count` bytes holding each
 * variable as `NAME=value` followed by one zero byte: a `=` after the first
 * byte, the value any bytes but a zero, an empty one included. A count of 0
 * is a child with no variable. The search for the program reads this
 * process's `PATH` either way. As many as the system takes, as the
 * arguments are.
 *
 * THE FOLDER: the child's working folder, or "" for this process's own. This
 * process's folder never changes. One the child cannot start in is
 * `HERO_PROC_NOT_A_DIRECTORY`.
 *
 * THE THREE STREAMS: each kind one of `HERO_PROC_STDIO_*`, and the stream
 * beside it read only for `HERO_PROC_STDIO_STREAM`. A stream that stands on
 * no descriptor (`hero_stream_make`'s) is `HERO_PROC_UNSUPPORTED`.
 *
 * SIGNALS (POSIX): the child starts with the calling thread's signal mask,
 * with every signal this process handles at its default and those it ignores
 * still ignored, but SIGPIPE, which it starts with at its default whatever
 * this process does with it.
 *
 * THE GROUP (POSIX; feature 2670): `group_kind` one of `HERO_PROC_GROUP_*`,
 * and `leader` NULL for all but `HERO_PROC_GROUP_JOIN`, where it names the
 * process whose group the child joins. The group is set in the child before
 * it becomes the program (a spawn's attribute, or `setpgid` after the fork),
 * so it stands when this call returns. With `HERO_PROC_GROUP_PARENT` the child
 * stays in this process's group, so a Ctrl-C at the terminal reaches both.
 * A `leader` that has ended is `HERO_PROC_ENDED`, one in this process's own
 * group or any other mismatch of the two `HERO_PROC_INVALID`, and on Windows,
 * where a console program has no such group, every kind but the parent's is
 * `HERO_PROC_UNSUPPORTED`. The leader's group is read under the table's lock
 * while nothing has taken the leader's status, so its number is its group's
 * (`hero_proc_signal` says why); a leader waited for by another thread while
 * this call runs is the caller's race. */
hero_proc *hero_proc_start(const char *program,
                           const void *arguments, uint64_t arguments_count,
                           int64_t environment_kind,
                           const void *environment, uint64_t environment_count,
                           const char *folder,
                           int64_t input_kind, hero_stream *input,
                           int64_t output_kind, hero_stream *output,
                           int64_t error_kind, hero_stream *error,
                           int64_t group_kind, hero_proc *leader);

/* The program's end of the pipe that is the child's `which`, one of
 * `HERO_PROC_INPUT`, `HERO_PROC_OUTPUT` and `HERO_PROC_ERROR`: a stream to
 * write the child's input to, or to read its output or error from. TAKEN
 * ONCE: from this call the stream is the program's, given back by its own
 * `hero_stream_close`, and closing the one written to is how the child reads
 * the end of its input. NULL with `HERO_PROC_INVALID` where that stream was
 * not started as a pipe, or its end was taken already. An end never taken is
 * closed by `hero_proc_release`. */
hero_stream *hero_proc_pipe(hero_proc *p, int64_t which);

/* Waits for the process to end and says how, in two numbers: `*code` its
 * exit code and `*by_signal` 0 where it ended itself; `*code` -1 and
 * `*by_signal` the signal's number where a signal ended it (POSIX). Answers
 * 0, or -1 with both left at -1 and 0. ASKED AGAIN IT ANSWERS THE SAME, at
 * once: the answer is kept with the handle until it is released.
 *
 * On Windows there are no signals: `*by_signal` is always 0 and `*code` the
 * exit code, 0 to 4,294,967,295, which for a process `hero_proc_kill` ended
 * is 1 and for one that crashed the exception's code, above 3,221,225,471.
 *
 * It fails `HERO_PROC_OTHER` where the system no longer knows the child:
 * something else in the process waited for it first (POSIX's `ECHILD`), its
 * reason `HERO_PROC_WHY_LOST` (defect 3115); and where the system will not
 * say how it ended for another reason, `HERO_PROC_WHY_WAIT_REFUSED`. */
int64_t hero_proc_wait(hero_proc *p, int64_t *code, int64_t *by_signal);

/* 1 where the process has ended, 0 where it still runs, without waiting; or
 * -1. Once it answers 1, `hero_proc_wait` answers at once. A stopped process
 * still runs here. */
int64_t hero_proc_ended(hero_proc *p);

/* WHERE THE PROCESS STANDS, A STOP TOLD (feature 2670): 0 it runs, 1 it has
 * ended (`hero_proc_wait` then answers at once), 2 a signal stopped it,
 * `*stop_signal` that signal's number (0 for the other answers); or -1.
 *
 * `waits` 0 never waits, and sees a stop, a going on and an end: a process seen
 * stopped answers 2 until it is seen to go on or to end. `waits` 1 waits until
 * the process ends or stops, so it never answers 0; a stop it was seen in
 * before this call is none of the two, and the call waits past it for the
 * next, so a caller sends SIGCONT first to wait for a stopped process again.
 * The wait is `waitid` with `WNOWAIT` outside the table's lock, as
 * `hero_proc_wait`'s, and what it saw is taken under it.
 *
 * `HERO_PROC_INVALID` for a `waits` that is neither, and `HERO_PROC_OTHER`
 * where something else in the process waited for it first. On Windows no
 * process of this layer's stops: `waits` 0 answers 0 or 1, and `waits` 1
 * waits for the end. */
int64_t hero_proc_state(hero_proc *p, int64_t waits, int64_t *stop_signal);

/* A WAIT A COUNTED SIGNAL ENDS (feature 2690): `hero_proc_state` with
 * `waits` 1, ended also where a delivery of a signal the runtime's door
 * counts (`hero_os.h`) is not taken, or `limit_ns` passes. Answers 1 it has
 * ended, 2 a signal stopped it in this call, `*stop_signal` that signal; 3 a
 * counted signal came, and at once while one stays untaken, so the caller
 * takes it (`hero_signal_take`) before it waits again; 0 `limit_ns` passed;
 * or -1 as `hero_proc_state` fails, and `HERO_PROC_INVALID` for a `limit_ns`
 * below -1. With 3 and 0 `*stop_signal` is the signal it was last seen
 * stopped by, 0 where it runs. `limit_ns` -1 waits as long as it takes, 0
 * looks once and never waits.
 *
 * A stop the process was seen in before the call is waited past, as
 * `hero_proc_state`'s is; a stop and an end are put before a signal that
 * came with them. POSIX: the wait polls the door's descriptor beside a pipe
 * one helper thread writes when the process ends or stops, so nothing is
 * asked at intervals; where the system gives no pipe or no thread it looks
 * again every 50 ms, and still ends at once on a signal. Windows: no process
 * stops, and the wait is on the process and the door's event together, which
 * the console's handler sets for Ctrl-C and Ctrl-Break, the one signal
 * counted there. */
int64_t hero_proc_heed(hero_proc *p, int64_t limit_ns, int64_t *stop_signal);

/* Asks the process to end: SIGTERM, which a program may catch to finish its
 * work, or ignore. Answers 0 once it is asked, also where the process has
 * ended already, when nothing is sent; or -1.
 *
 * ON WINDOWS THERE IS NO SUCH REQUEST, and the door does not pretend one:
 * it answers -1 with `HERO_PROC_UNSUPPORTED` and the process is not touched
 * (0 where it has ended already). The requests Windows has reach a console's
 * whole group or a window, never one process a program names. A caller that
 * must stop it there calls `hero_proc_kill`. */
int64_t hero_proc_terminate(hero_proc *p);

/* Ends the process at once: SIGKILL, or `TerminateProcess` with the exit
 * code 1, neither of which the process can catch, so it finishes nothing.
 * Answers 0 once the system took it, also where the process has ended
 * already; or -1. The process has ended when `hero_proc_wait` returns, which
 * may be a moment later. Processes it started itself are not ended. */
int64_t hero_proc_kill(hero_proc *p);

/* A SIGNAL TO THE PROCESS, OR TO ITS GROUP (POSIX; feature 2670): `sig`
 * this platform's number for it (`hero_os.h`'s `hero_signal_number`), 1 or
 * above and below the platform's count; `group` 0 sends it to the process
 * alone, 1 to every process of the group it stands in, read from the system
 * at this call. Answers 0 once the system took it; a process seen to have
 * ended is sent nothing, 0 with `group` 0, as `hero_proc_terminate`, and -1
 * with `HERO_PROC_ENDED` with `group` 1, whose group it no longer names.
 *
 * NEVER A GROUP NUMBER THE SYSTEM MAY HAVE GIVEN AWAY: the group is read and
 * signalled under the table's lock, while nothing has taken the process's
 * status, so the process is a member of that group and its number names it
 * (POSIX gives no new process a number while a group of that number lives).
 * A process that moves itself to another group at that very moment is the
 * one case outside it.
 *
 * -1 with `HERO_PROC_INVALID` for a `sig` or a `group` out of range, and for
 * a group that is this process's own, which a signal to it would reach too.
 * On Windows `HERO_PROC_UNSUPPORTED`, the process untouched: a console's
 * events reach its whole group, never one process a program names. */
int64_t hero_proc_signal(hero_proc *p, int64_t sig, int64_t group);

/* THE TERMINAL'S FOREGROUND (POSIX; feature 2670): `terminal` a stream on
 * this process's controlling terminal, a shell's input. The group in front
 * is the one Ctrl-C, Ctrl-Z and the terminal's reads reach.
 *
 * `hero_proc_give_terminal` puts the group `p` stands in in front, read as
 * `hero_proc_signal` reads it; `hero_proc_take_terminal` puts this process's
 * own group in front again. Each holds SIGTTOU on the calling thread across
 * the call, so a process that is not in front sets it rather than being
 * stopped (POSIX's `tcsetpgrp`). `hero_proc_holds_terminal` answers 1 where
 * this process's group is in front, 0 where another is.
 *
 * -1 with `HERO_PROC_UNSUPPORTED` where the stream is no terminal, is not this
 * process's controlling one, or stands on no descriptor; `HERO_PROC_ENDED` and
 * `HERO_PROC_INVALID` as `hero_proc_signal` answers them; the stream's own
 * kind where it is no open stream. On Windows `HERO_PROC_UNSUPPORTED`: a
 * console has no group in front for a program to set. */
int64_t hero_proc_give_terminal(hero_stream *terminal, hero_proc *p);
int64_t hero_proc_take_terminal(hero_stream *terminal);
int64_t hero_proc_holds_terminal(hero_stream *terminal);

/* The system's own number for the process, its pid, or -1. A number to show
 * or to log: the system gives it to another process once this one has ended
 * and been waited for, so the handle, never the number, names the process. */
int64_t hero_proc_id(hero_proc *p);

/* The CPU time the process used, once it has ended: `*user_ns` in its own
 * code and `*system_ns` in the system's on its behalf, in nanoseconds.
 * Answers 0, or -1 with both left at -1: `HERO_PROC_RUNNING` where it has
 * not ended. On POSIX the time of the children it waited for is counted
 * with it; on Windows its own alone. */
int64_t hero_proc_cpu(hero_proc *p, int64_t *user_ns, int64_t *system_ns);

/* Gives the handle back, whatever is answered: 0, or -1 with
 * `HERO_PROC_NOT_OPEN` where it named no process. The ends of its pipes the
 * program never took are closed.
 *
 * A PROCESS THAT STILL RUNS KEEPS RUNNING, AND LEAVES NO ZOMBIE: on POSIX a
 * thread of the layer's own, one per such process, waits for it and takes its
 * status when it ends (where the system gives no thread, the layer looks for
 * it at its next `hero_proc_start` or `hero_proc_release`); on Windows the
 * process's object goes with its last handle. A call another thread is still
 * in on the handle answers `HERO_PROC_NOT_OPEN` when it returns. */
int64_t hero_proc_release(hero_proc *p);

/* The kind of the last call's failure on this thread, `HERO_PROC_OK` after a
 * call that did not fail, and the platform's own number for it (0 where the
 * layer itself refused). */
int64_t hero_proc_last_error(void);
int64_t hero_proc_last_os_error(void);

/* THE FILE A START FOUND AND COULD NOT START (defect 3075): where the last
 * call on this thread failed at the system's start of a file its search found
 * (`HERO_PROC_AT_START`), the path of that file, as the start handed it to
 * the system (whole where the child was given a folder), into `buffer`, with
 * no zero after it: answers its length in bytes, an answer greater than
 * `count` saying the buffer was short, which then holds nothing. 0 after any
 * other answer, and always on Windows. */
int64_t hero_proc_last_found(void *buffer, uint64_t count);

/* The reason of the last call's failure on this thread, a `HERO_PROC_WHY_*`
 * (above); 0 where the last call did not fail, failed on a refusal the
 * layer makes itself, or failed for a reason no row holds. */
int64_t hero_proc_last_why(void);

/* How many rows the table holds on this platform, each a reason of its own,
 * and the reason at row `row`, from 0; 0 for a row past them. */
int64_t hero_proc_whys(void);
int64_t hero_proc_why_at(int64_t row);

/* The reason this layer gives the platform's number `number` at the stage
 * `stage` (`HERO_PROC_AT_*`), as a start tells it where nothing more is asked
 * of the file: a reason two answers share is told apart by the file
 * (`HERO_PROC_WHY_IS_FOLDER` and the rest of `EACCES`'s, `ENOEXEC`'s), and
 * this answers the one a start tells where the file says nothing more. A
 * number the stage holds no row for is the stage's last row. 0 for a stage
 * that is none, or one this platform does not meet. */
int64_t hero_proc_why_of(int64_t stage, int64_t number);

/* The kind of the reason `why` on this platform, and its stage, its number
 * (the system's, or at `HERO_PROC_AT_LAYER` the bound its words name, 0 for
 * none; -1 where the row is its stage's last, for every number) and 1 or 0 for whether a call
 * of this layer can meet it, each set where its pointer is not NULL; -1 and
 * nothing set where this platform holds no row for it. */
int64_t hero_proc_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises);

/* The words of the reason `why`, said of the program `program` as the start
 * was handed it (a call that is no start: the child's program, as its start
 * was handed it), the file `found` its search found ("" for none), the
 * working folder `folder` ("" for none) and the platform's number `number`,
 * into `buffer`, with no zero after them: answers their length in bytes, an
 * answer greater than `count` saying the buffer was short, which then holds
 * nothing; -1 where this platform holds no row for `why`. A NULL text is "".
 * The counts a row tells (the arguments, the variables, their bytes, a `#!`
 * line's) and the interpreter it names are those the last failure on this
 * thread kept, where that failure was `why`; 0 and "" for any other. */
int64_t hero_proc_why_words(int64_t why, int64_t number, const char *program, const char *found,
                            const char *folder, void *buffer, uint64_t count);

#endif
