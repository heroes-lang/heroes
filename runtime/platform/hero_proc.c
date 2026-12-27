/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_proc.c — the platform layer's child processes, one member of
 * the archive the compiler puts on every program's link line (M-rebel-library;
 * `compiler/cli/layer.hero` builds, keys and links it). Its header,
 * `hero_proc.h`, says what each function answers; this file says how each
 * platform gets there.
 *
 * ITS OWN HEADER FIRST (held by the net's `runtime` suite), so an arm that
 * defines another signature than the header's is `conflicting types` where
 * it is compiled.
 *
 * A PROCESS IS A SLOT OF THE TABLE BELOW, NEVER AN ADDRESS THIS FILE READS
 * THROUGH, AND NEVER A BARE PID. The handle a program holds is the slot's
 * index and the life the slot held when it was issued, so a handle released
 * already names a life that ended and is `HERO_PROC_NOT_OPEN`, as are NULL
 * and a value this layer never issued. The table is fixed, 4,096 processes
 * held or still watched.
 *
 * A START'S LISTS ARE AS LONG AS THE START: the pointers to its words and
 * its variables on POSIX, and on Windows its line and its block of
 * variables, are taken from `hero_layer_alloc.h` and given back before the
 * start returns, and a list this process has no memory for is
 * `HERO_PROC_LIMIT`, told as such. Until defect 3271 (2026-12-12) they stood
 * on the calling thread's stack, on the premise that a member of the layer
 * cannot reach the allocator, and a start past 4,096 words or variables, or
 * past 32,768 units of variables on Windows, was refused by bounds of this
 * layer's own; that premise has been dead since the layer's memory had a
 * header (M-rebel-library, 2026-11-16). What bounds a start now is the
 * system: E2BIG on POSIX, told with the limit it met (`hero_layer_launch.h`),
 * and on Windows `CreateProcessW`'s line of 32,767 characters. Windows sets
 * no bound on an environment block since Vista (Microsoft's "Environment
 * Variables", read that day).
 *
 * NO SIGNAL EVER GOES TO A PID THE SYSTEM MAY HAVE GIVEN AWAY (POSIX). A pid
 * is the child's until the child is waited for, and from then the system
 * hands it to any new process. So the one call that takes a child's status,
 * `wait4`, is made UNDER THE TABLE'S LOCK and never blocks there (`WNOHANG`),
 * and `kill` is made under the same lock, only while the slot says nothing
 * has taken the status yet. The call that blocks, in `hero_proc_wait`, is
 * `waitid` with `WNOWAIT`, outside the lock: it returns when the child has
 * ended and leaves it waitable, its pid still its own.
 *
 * A CALL IN FLIGHT KEEPS ITS SLOT. Each call marks its slot busy; a release
 * meanwhile, from another thread, marks it closing, and the last call to
 * leave gives the slot back. On Windows that is when the process's `HANDLE`
 * closes, never under a `WaitForSingleObject` another thread is in.
 *
 * A PROCESS RELEASED WHILE IT RUNS LEAVES NO ZOMBIE (POSIX). Its slot stays
 * the layer's, and one detached thread of the layer's own, on a small stack
 * and with every signal but a fault's held off, blocks in `waitpid` for that
 * one child and gives the slot back when it ends: no handle names the slot
 * any more, so nothing can signal the pid it frees. Where the system gives no
 * thread, the slot is looked at (`WNOHANG`) on every later start and release.
 * Windows has no zombie: the process's object goes with its last handle.
 *
 * THE THREE STREAMS COME FROM `hero_stream.h`, AND THIS FILE OPENS NOTHING.
 * The parent's own is `hero_stream_std`, nothing is the null device opened
 * by `hero_stream_open`, a new pipe is `hero_stream_pipe`, whose other end
 * the program takes, and each is passed to the child through
 * `hero_stream_hold_shared`, which keeps its descriptor open across the
 * launch whatever another thread closes, and on Darwin takes off the mark
 * that stops a write's SIGPIPE, which the child would share: a child
 * writing into a reader that has gone ends by the signal, as one a shell
 * starts does, whether its stream is a pipe made here or one the program
 * holds and writes to as well (defect 2671). Everything that member opens is
 * close-on-exec, or not inheritable, so the child gets a stream only by this
 * file's act: `dup2` onto 0, 1 and 2 (a spawn's file action, or after the
 * fork), or `DuplicateHandle` asking an inheritable copy that is named in the
 * child's handle list and closed after the launch.
 *
 * A DESCRIPTOR BELOW 3 IS COPIED ABOVE THEM FIRST (POSIX), with
 * `F_DUPFD_CLOEXEC`: `dup2` of a descriptor onto itself changes nothing, its
 * close-on-exec mark included, and the three `dup2`s could overwrite a
 * source one of them still needs (the parent's output as the child's error
 * beside its error as the child's output).
 *
 * POSIX STARTS WITH `posix_spawn`, AND FORKS ONLY FOR A FOLDER IT CANNOT SAY.
 * A working folder is the one thing asked that is not portable there: Darwin
 * has `posix_spawn_file_actions_addchdir` from macOS 26 and deprecates the
 * `_np` name it had from 10.15, which this file calls before 26 (this Mac's
 * SDK, read 2026-11-15); glibc has the `_np` name alone, from 2.29, and
 * declares it only under `_GNU_SOURCE` (Debian's 2.41, read the same day),
 * which a member cannot define before its own header, so it is declared
 * below, as is 2.34's `addclosefrom_np`, which leaves a Linux child its three
 * descriptors alone. Elsewhere, and with a folder
 * alone, the child is made by `fork` and calls only what POSIX promises
 * after a fork in a process with threads (`dup2`, `close`, `chdir`,
 * `sigaction`, `sigprocmask`, `execve`, `write`, `_exit`), and tells its
 * parent why it could not start through a close-on-exec pipe: a successful
 * `execve` closes the pipe and the parent reads nothing.
 *
 * THE PROGRAM IS FOUND HERE, BEFORE ANY CHILD EXISTS (POSIX), in this
 * process's `PATH`, so `HERO_PROC_NOT_FOUND` is told by the start on every C
 * library, also one whose `posix_spawn` reports a failed `execve` only as a
 * child that exits 127. With a folder the path found is written whole, since
 * the child reads it after it has entered the folder. And a file found that
 * the system then answers `ENOENT`, `ENOTDIR`, `ELOOP` or `ENAMETOOLONG` for
 * is no missing program but one whose interpreter cannot be reached,
 * `HERO_PROC_NO_INTERPRETER`, the file kept for `hero_proc_last_found`
 * (defects 3075 and 3089, `hero_proc_fail_absent`).
 *
 * EVERY REASON A START FAILS FOR IS A ROW OF ONE TABLE, its kind and its
 * words beside it (`hero_proc_reasons`, lane b41-proctable; defects 3090 to
 * 3093), and a number several reasons share is told by asking the file
 * again: `hero_proc_fail_denied` for `EACCES`, `hero_proc_fail_unread` for
 * `ENOEXEC`.
 *
 * DARWIN HAS NO CALL THAT MAKES A PIPE CLOSE-ON-EXEC IN ONE STEP, so between
 * `pipe` and `fcntl` another thread's child could inherit an end and hold it
 * open. This file's own children cannot: there `POSIX_SPAWN_CLOEXEC_DEFAULT`
 * closes in the child every descriptor no file action names. Windows has the
 * same window between `DuplicateHandle` and the launch, for a child another
 * thread starts with every inheritable handle and no list; this file's
 * children take their list alone.
 *
 * A SHELL'S JOB CONTROL STANDS ON THE SAME LOCK (POSIX; feature 2670). A
 * child may start in a group of its own or join another child's, set before
 * it becomes its program; its group is read with `getpgid` and signalled, or
 * handed the terminal, under the table's lock while nothing has taken its
 * status, so the group's number is the one its member stands in, as `kill`
 * is guarded for a pid. A stop is seen by `wait4` with `WUNTRACED`, and taken
 * there: a stop's report is no end, so the pid stays the child's.
 *
 * WINDOWS: `CreateProcessW` with `STARTUPINFOEXW` and
 * `PROC_THREAD_ATTRIBUTE_HANDLE_LIST`; the line by the rule the C runtime
 * and `CommandLineToArgvW` undo (Microsoft's "Parsing C command-line
 * arguments"); a given environment as a UTF-16 block sorted by name without
 * case (Microsoft's "Changing Environment Variables"). UNRUN AND UNCOMPILED
 * on the day it was written, 2026-11-15: this Mac has no Windows headers.
 */

#include "hero_proc.h"

/* A start's lists (defect 3271), and the limit and the measure E2BIG's words
 * tell (defect 3405). */
#include "hero_layer_alloc.h"
#include "hero_layer_path.h"
#include "hero_layer_launch.h"

/* The tag that keeps this table's handles apart from every other member's
 * (2026-11-16): `HERO_HANDLE_TAG_PROC`. */
#include "hero_handle_tag.h"
#include "hero_layer_signal.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#if defined(_WIN32)
#include <windows.h>
#include <limits.h>
#include <stdlib.h>
#include <wchar.h>
#else
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <spawn.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <sys/param.h>
#include <sys/mount.h>
#elif defined(__linux__)
#include <sys/statvfs.h>
#endif
extern char **environ;
/* Whether a spawn's file actions can name the child's folder, and by which
 * name (the opening comment says who has which). `HERO_PROC_NO_SPAWN_FOLDER`
 * takes it away, so a test can run the fork on a machine that has it. */
#if !defined(HERO_PROC_NO_SPAWN_FOLDER)
#if defined(__APPLE__)
#include <Availability.h>
#define HERO_PROC_SPAWN_FOLDER_DARWIN 1
#elif defined(__GLIBC__) && defined(__GLIBC_PREREQ)
#if __GLIBC_PREREQ(2, 29)
#define HERO_PROC_SPAWN_FOLDER_GLIBC 1
int posix_spawn_file_actions_addchdir_np(posix_spawn_file_actions_t *restrict actions, const char *restrict path);
#endif
#endif
#endif
/* glibc 2.34 closes in a spawned child every descriptor from a number up,
 * so the child keeps its three alone, as Darwin's
 * `POSIX_SPAWN_CLOEXEC_DEFAULT` does; declared, as above, only under
 * `_GNU_SOURCE`. */
#if defined(__GLIBC__) && defined(__GLIBC_PREREQ)
#if __GLIBC_PREREQ(2, 34)
#define HERO_PROC_SPAWN_CLOSEFROM 1
int posix_spawn_file_actions_addclosefrom_np(posix_spawn_file_actions_t *actions, int from);
#endif
#endif
/* Linux makes a pipe close-on-exec in one step; glibc and musl declare the
 * call only under `_GNU_SOURCE`. */
#if defined(__linux__)
int pipe2(int ends[2], int flags);
#endif
#if !defined(NSIG)
#define NSIG 65
#endif
#endif

/* A handle carries this table's tag, a slot and a life in one pointer's 64
 * bits: `HERO_HANDLE_TAG(HERO_HANDLE_TAG_PROC) | (life <<
 * HERO_PROC_INDEX_BITS) | (index + 1)`, the tag in bits 57 to 61
 * (`hero_handle_tag.h`), so no handle is NULL and none is another member's
 * (2026-11-16: a socket and a stream at one slot and life were one value
 * until then, which the runtime's set of ended handles mistook). */
_Static_assert(sizeof(void *) == 8 && sizeof(uintptr_t) == 8, "a process handle carries its slot and its life in 64 bits");
#define HERO_PROC_INDEX_BITS 13
#define HERO_PROC_INDEX_MASK ((UINT64_C(1) << HERO_PROC_INDEX_BITS) - 1)
/* The last life a slot is given, 2^45 - 1 since the tag (2^49 - 1 before
 * it): the life stays below the tag, and a slot at it is never issued
 * again. */
#define HERO_PROC_LIFE_MOST HERO_HANDLE_LIFE_MOST(HERO_PROC_INDEX_BITS)
_Static_assert((HERO_PROC_LIFE_MOST << HERO_PROC_INDEX_BITS) < (UINT64_C(1) << HERO_HANDLE_TAG_SHIFT), "a life stays below the tag");
#define HERO_PROC_SLOTS 4096u
_Static_assert(HERO_PROC_SLOTS <= HERO_PROC_INDEX_MASK, "an index plus one fits below a handle's life");

/* The kinds this member hands on from `hero_stream.h` are that header's
 * numbers, and the three streams are numbered as it numbers them. */
_Static_assert(HERO_PROC_INVALID == HERO_STREAM_INVALID && HERO_PROC_NOT_OPEN == HERO_STREAM_NOT_OPEN &&
                   HERO_PROC_NOT_FOUND == HERO_STREAM_NOT_FOUND && HERO_PROC_DENIED == HERO_STREAM_DENIED &&
                   HERO_PROC_IS_A_DIRECTORY == HERO_STREAM_IS_A_DIRECTORY &&
                   HERO_PROC_LIMIT == HERO_STREAM_LIMIT && HERO_PROC_UNSUPPORTED == HERO_STREAM_UNSUPPORTED &&
                   HERO_PROC_OTHER == HERO_STREAM_OTHER,
               "a kind both headers have is one number");
_Static_assert(HERO_PROC_INPUT == HERO_STREAM_STD_IN && HERO_PROC_OUTPUT == HERO_STREAM_STD_OUT &&
                   HERO_PROC_ERROR == HERO_STREAM_STD_ERR,
               "the child's three streams are numbered as the process's own");

/* What a slot knows of its process. */
#define HERO_PROC_STATE_NONE 0
/* Nothing has taken its status: on POSIX its pid is still its own. */
#define HERO_PROC_STATE_RUNNING 1
/* It ended, and how is kept in the slot. */
#define HERO_PROC_STATE_ENDED 2
/* It is gone and the system would not say how: something else waited for it
 * first. */
#define HERO_PROC_STATE_LOST 3

#if defined(_WIN32)
#define HERO_PROC_NOWHERE "NUL"
/* `CreateProcessW`'s line is at most 32,767 units with its zero; a unit is at
 * most three bytes of UTF-8. */
#define HERO_PROC_LINE_UNITS 32767
#define HERO_PROC_LINE_BYTES (3 * HERO_PROC_LINE_UNITS)
/* Room for an attribute list of one attribute, which takes far less. */
#define HERO_PROC_ATTRIBUTE_BYTES 1024
/* The exit code of a process `hero_proc_kill` ended. */
#define HERO_PROC_KILLED 1
#else
#define HERO_PROC_NOWHERE "/dev/null"
#if defined(PATH_MAX)
#define HERO_PROC_PATH_ROOM PATH_MAX
#else
#define HERO_PROC_PATH_ROOM 4096
#endif
/* Where a child made by `fork` could not go on, told to its parent. */
#define HERO_PROC_STAGE_STREAMS 1
#define HERO_PROC_STAGE_FOLDER 2
#define HERO_PROC_STAGE_PROGRAM 3
#define HERO_PROC_STAGE_GROUP 4
/* The stack of the thread that waits for a released process: address space,
 * a multiple of every page size, and room for a sanitizer's frames. */
#define HERO_PROC_WATCH_STACK 262144
#endif

typedef struct {
#if defined(_WIN32)
    HANDLE process;
#else
    pid_t pid;
#endif
    /* The system's number for it, for `hero_proc_id`. */
    int64_t id;
    /* The life the slot holds or last held, which its handle names. */
    uint64_t life;
    /* Calls in flight on it. */
    uint32_t busy;
    /* The index plus one of the next slot given back, 0 for none. */
    uint32_t next;
    /* The program's ends of its pipes, each until the program takes it. */
    hero_stream *pipes[3];
    /* How it ended, once `state` is `HERO_PROC_STATE_ENDED`. */
    int64_t code;
    int64_t by_signal;
    /* The CPU time it used, or -1 where the system would not say. */
    int64_t user_ns;
    int64_t system_ns;
    /* The platform's number for why it is `HERO_PROC_STATE_LOST`. */
    int64_t lost;
    /* POSIX: the signal it was last seen stopped by, 0 where it was not, or
     * was seen to go on since (`hero_proc_state`). */
    int64_t stopped;
    uint8_t state;
    /* A handle the program has not released names it. */
    bool held;
    /* The program released it while a call was in flight: the last one
     * gives it back. */
    bool closing;
    /* POSIX: released while it ran, and the layer's until it ends. */
    bool orphan;
    /* POSIX: a thread of the layer waits for it. */
    bool watched;
#if !defined(_WIN32)
    /* POSIX: the bell `hero_proc_heed` waits on, a pipe one helper thread
     * writes once when the process ends or stops; `belled` while it is open,
     * `ringing` while the helper holds it, `listeners` the waits polling it.
     * Closed by the last of them, under the lock. */
    int bell[2];
    bool belled;
    bool ringing;
    uint32_t listeners;
#endif
} hero_proc_slot;

/* The table and its free list, one object under one lock. */
typedef struct {
    hero_proc_slot slots[HERO_PROC_SLOTS];
    /* Every slot at or above it has never held a process. */
    uint32_t fresh;
    /* The index plus one of the last slot given back, 0 for none. */
    uint32_t given_back;
    /* POSIX: released processes still running that no thread waits for. */
    uint32_t unwatched;
} hero_proc_slots;

static hero_proc_slots hero_proc_table;

static _Thread_local int64_t hero_proc_kind;
static _Thread_local int64_t hero_proc_os;

/* The reason of the last failure, a row of `hero_proc_reasons` below, 0 for
 * none; and what that failure measured, which its row's words tell
 * (`hero_proc_why_words`): each set by the failure that sets the reason, read
 * only while the reason is still the last. */
static _Thread_local int64_t hero_proc_why;
#define HERO_PROC_FACT_ARGUMENTS 0
#define HERO_PROC_FACT_VARIABLES 1
#define HERO_PROC_FACT_BYTES 2
#define HERO_PROC_FACT_LONGEST 3
#define HERO_PROC_FACT_LINE 4
#define HERO_PROC_FACT_LENGTH 5
/* E2BIG's (defects 3271 and 3405), read as the start failed: the system's
 * limit in all, -1 where it tells none, and the most one word or variable
 * holds, 0 where the system sets no such limit; `HERO_PROC_FACT_BYTES` is
 * then what the system holds against the first, its pointers counted, and
 * `HERO_PROC_FACT_LONGEST` the longest with its zero. */
#define HERO_PROC_FACT_LIMIT 6
#define HERO_PROC_FACT_ALONE 7
#define HERO_PROC_FACTS 8
static _Thread_local int64_t hero_proc_facts[HERO_PROC_FACTS];

/* How much of a script's first line the layer reads to say why the system
 * would not start it by that line: Linux reads 256 bytes of it (execve(2),
 * man-pages 6.9.1) and Darwin 512 by lane b41-last's reading of its source,
 * which this Mac bore out on 2026-12-04 as far as it was asked, a line of 705
 * bytes refused (8) and one of 306 read whole (its interpreter's 63); so a
 * line that does not end in these bytes is past both. */
#define HERO_PROC_LINE_READ 512
/* The interpreter the last failure's `#!` line names, as the line writes
 * it, with a zero after it. */
static _Thread_local char hero_proc_interpreter[HERO_PROC_LINE_READ + 1];

#if !defined(_WIN32)
/* The file the last start found and could not start, where it failed at the
 * system's start of it (`HERO_PROC_AT_START`; defect 3075 for
 * `HERO_PROC_NO_INTERPRETER`, every row of that stage since lane
 * b41-proctable): room for every path the launch hands the system. Every
 * failure sets its length to 0 first, and a start that failed at that stage
 * keeps the file. */
static _Thread_local char hero_proc_found[2 * HERO_PROC_PATH_ROOM];
static _Thread_local size_t hero_proc_found_length;
#endif

#if defined(_WIN32)
static SRWLOCK hero_proc_lock = SRWLOCK_INIT;
#else
static pthread_mutex_t hero_proc_lock = PTHREAD_MUTEX_INITIALIZER;
#endif

static void hero_proc_enter(void) {
#if defined(_WIN32)
    AcquireSRWLockExclusive(&hero_proc_lock);
#else
    (void)pthread_mutex_lock(&hero_proc_lock);
#endif
}

static void hero_proc_leave(void) {
#if defined(_WIN32)
    ReleaseSRWLockExclusive(&hero_proc_lock);
#else
    (void)pthread_mutex_unlock(&hero_proc_lock);
#endif
}

/* -- the last error, per thread ------------------------------------------- */

/* A failure of no reason of the table's: a call that is no start, or a
 * start's refusal of a stream or of a group's leader. */
static void hero_proc_fail(int64_t kind, int64_t os) {
    hero_proc_kind = kind;
    hero_proc_os = os;
    hero_proc_why = 0;
#if !defined(_WIN32)
    hero_proc_found_length = 0;
#endif
}

/* The last failure, whole, for a call that must ask something more before it
 * answers and then answer the failure it had. */
typedef struct {
    int64_t kind;
    int64_t os;
    int64_t why;
} hero_proc_failure;

static hero_proc_failure hero_proc_failure_now(void) {
    hero_proc_failure now = {hero_proc_kind, hero_proc_os, hero_proc_why};
    return now;
}

static void hero_proc_failure_back(hero_proc_failure was) {
    hero_proc_kind = was.kind;
    hero_proc_os = was.os;
    hero_proc_why = was.why;
}

static void hero_proc_clear(void) {
    hero_proc_fail(HERO_PROC_OK, 0);
}

/* -- why a start failed: the one table ------------------------------------ */

/* **EVERY REASON A START CAN FAIL FOR, ITS KIND AND ITS WORDS, IN ONE TABLE**
 * (lane b41-proctable, 2026-12-04; defects 3090 to 3093). Until then each
 * reason was classed where a lane met it: `hero_proc_kind_of` gave a number
 * its kind (taken out on 2026-12-05 by lane b41-errno-sys, once the calls
 * that are no start had rows too and none read it) and Rebel's `codes.last`
 * one sentence per kind, so E2BIG of 4,000
 * arguments read *more than 4,096 arguments were given* (3091), a program's
 * own path holding a name too long *no process or descriptor left* and its
 * own loop *the system refused* (3090), a script whose interpreter may not be
 * run named the script (3092), and a `#!` line the system will not read gave
 * a batch file's advice on POSIX (3093). Here each row is one reason: the
 * stage it is met at, the system's number, its kind, whether a start of this
 * layer can meet it, and its words, true of every way the reason arises
 * there, the file and the cause named. A row the system documents and a start
 * of this layer cannot meet is kept, said so (`arises` false), never left out.
 *
 * THE CALLS THAT ARE NO START, below the start's rows (lane b41-errno-sys,
 * 2026-12-05, the draft signal-permission-words): a signal to the process or
 * to its group, the terminal handed or taken back or read, a group read, each
 * its stage, every number its system gives them a row. And a wait's number
 * since defect 3115 (that lane's draft wait-lost-words): the system no longer
 * knowing the child, `lost`, was `HERO_PROC_OTHER` alone until then.
 *
 * THE SOURCES, READ 2026-12-04: on Darwin the macOS 27.2.1 SDK's execve(2)
 * (dated January 24, 1994), posix_spawn(2) (November 2, 2010), fork(2) (June
 * 4, 1993), setpgid(2), chdir(2) and posix_spawn_file_actions_addclose(3); on
 * Linux man-pages 6.9.1, Debian 13.8's `manpages-dev` in the image
 * `heroes-linux-gtk:arm64` (glibc 2.41): execve(2) and posix_spawn(3) of
 * 2024-06-15, fork(2), setpgid(2), access(2); on Windows `winerror.h` of
 * mingw-w64 as zig 0.15.2 carries it, and the codes `hero_proc_kind_of` read
 * until then, since Microsoft lists no errors for `CreateProcessW`. Measured
 * the same day on this Mac and in that image by a probe of `posix_spawn`
 * (`logs/b41/proctable/probe/`): every POSIX row below whose `arises` is true
 * that either produced is produced by the process package's walk of this
 * table (`process/internal/whys.hero`). Not a row: Linux's ERESTARTNOINTR,
 * which fork(2) says *can be seen only during a trace*, and no `errno.h`
 * names.
 *
 * A REASON TWO ANSWERS SHARE IS TOLD BY THE FILE (`by_file`): `EACCES` after
 * the search found the file runnable is the file a folder, no ordinary file,
 * its mode changed, a mount that runs nothing, or the interpreter its `#!`
 * line names (3092); `ENOEXEC` is a file with no `#!` line, or one whose line
 * the system did not read whole or whose interpreter it would not start
 * through (3093). The start asks the file again (`hero_proc_fail_denied`,
 * `hero_proc_fail_unread`) and names the row; `hero_proc_why_of`, told
 * nothing more, answers the row its number has where the file says nothing
 * more. The search asks a file it refuses the same first questions
 * (`hero_proc_unrunnable`), since Linux's `faccessat` refuses a file on a
 * noexec mount there, before any start: that row is met at the search too.
 *
 * THE WORDS' SLOTS, filled by `hero_proc_said`: `{program}` as the start was
 * handed it; `{at}` `, at "<file>",` where the file the search found is
 * another path; `{nothing}` the words of a program not there, by its name or
 * by its path; `{folder}`; `{interpreter}` as the `#!` line writes it;
 * `{number}` the system's; `{room}` the row's own number, the bound a layer
 * row holds; the counts the failure measured, `{arguments}`,
 * `{variables}`, `{bytes}`, `{longest}`, `{line}`, `{length}`; and `{past}`,
 * which of its limits E2BIG says the start met, the measure told beside it
 * (`hero_proc_put_past`). */
typedef struct {
    int16_t why;
    int8_t stage;
    int8_t kind;
    bool arises;
    bool by_file;
    int64_t number;
    const char *words;
} hero_proc_reason;

/* A row's number where it is its stage's last row, for every number the
 * stage holds no other row for. */
#define HERO_PROC_ANY (-1)

#define HERO_PROC_ROW(why, stage, number, kind, arises, words)                                                    \
    { HERO_PROC_WHY_##why, HERO_PROC_AT_##stage, HERO_PROC_##kind, arises, false, (int64_t)(number), words }
#define HERO_PROC_BY_FILE(why, number, kind, words)                                                               \
    { HERO_PROC_WHY_##why, HERO_PROC_AT_START, HERO_PROC_##kind, true, true, (int64_t)(number), words }

/* The words the interpreter of a file is named by where the file is there and
 * does not start (defects 3075 and 3089), kept to the letter. */
#define HERO_PROC_NEEDS "\"{program}\" is there{at} and does not start: "
#define HERO_PROC_NAMED "the interpreter it names, a script's `#!` program or a program's loader,"
#define HERO_PROC_BANG "\"{program}\"{at} may be run, and the interpreter its `#!` line names, \"{interpreter}\", "

static const hero_proc_reason hero_proc_reasons[] = {
    /* The layer's own refusals, before the system is asked. A start's lists
     * are as long as it needs, so the first two are this process's memory,
     * never a count (defect 3271: until then *{arguments} arguments were
     * given, and a start takes at most 4,096*, and the same of the
     * variables). */
    HERO_PROC_ROW(ARGUMENTS, LAYER, 0, LIMIT, true,
                  "this process had no memory left for the list of the {arguments} arguments given"),
    HERO_PROC_ROW(VARIABLES, LAYER, 0, LIMIT, true,
                  "this process had no memory left for the list of the {variables} variables given"),
    HERO_PROC_ROW(PROCESSES, LAYER, HERO_PROC_SLOTS, LIMIT, true,
                  "this program holds {room} children already, as many as it can: each one started and not "
                  "released, or released while it runs and not yet ended"),
    HERO_PROC_ROW(FORM, LAYER, 0, INVALID, true,
                  "the system's process layer refused what it was handed: no program, a list of arguments or "
                  "variables in no form it reads, or a kind it does not know"),
#if defined(_WIN32)
    HERO_PROC_ROW(LINE, LAYER, HERO_PROC_LINE_UNITS, LIMIT, true,
                  "the program's name and its arguments ({arguments}) make a line longer than the {room} units "
                  "Windows hands a program"),
    /* `MultiByteToWideChar` counts its bytes in an `int`; Windows itself sets
     * no bound on a block (defect 3271: until then 32,768 units, this
     * layer's own). */
    HERO_PROC_ROW(BLOCK, LAYER, INT_MAX, LIMIT, true,
                  "the variables given ({variables}) are {bytes} bytes in all, more than the {room} Windows "
                  "converts to UTF-16 in one call (`MultiByteToWideChar`)"),
    HERO_PROC_ROW(BATCH, LAYER, 0, NOT_A_PROGRAM, true,
                  "\"{program}\" is a batch file, which `cmd.exe` runs and reads by rules no quoting here can "
                  "meet: a batch file runs through `shell`"),
    HERO_PROC_ROW(TEXT, LAYER, 0, INVALID, true,
                  "an argument, a variable or the folder is no UTF-8 text, which Windows needs to hand it on "
                  "(system error {number})"),

    /* The folder: `GetFileAttributesW`'s answer, and `CreateProcessW`'s
     * ERROR_DIRECTORY (below, `hero_proc_also`). */
    HERO_PROC_ROW(FOLDER_NONE, FOLDER, ERROR_FILE_NOT_FOUND, NOT_A_DIRECTORY, true,
                  "the working folder \"{folder}\" names nothing"),
    HERO_PROC_ROW(FOLDER_FILE, FOLDER, ERROR_DIRECTORY, NOT_A_DIRECTORY, true,
                  "\"{folder}\" is no folder a child can work in (system error {number})"),
    HERO_PROC_ROW(FOLDER_DENIED, FOLDER, ERROR_ACCESS_DENIED, NOT_A_DIRECTORY, true,
                  "\"{folder}\" is no folder a child can work in: it is not this user's to enter (system error "
                  "{number})"),
    HERO_PROC_ROW(FOLDER_LONG, FOLDER, ERROR_FILENAME_EXCED_RANGE, NOT_A_DIRECTORY, true,
                  "\"{folder}\" is no folder a child can work in: its whole path is longer than the 258 characters "
                  "Windows takes of the folder a program works in (system error {number})"),
    HERO_PROC_ROW(FOLDER_REFUSED, FOLDER, HERO_PROC_ANY, NOT_A_DIRECTORY, true,
                  "\"{folder}\" is no folder a child can work in (system error {number})"),

    /* `CreateProcessW`'s answer, its own search's included. */
    HERO_PROC_ROW(NO_PROGRAM, START, ERROR_FILE_NOT_FOUND, NOT_FOUND, true, "{nothing}"),
    HERO_PROC_ROW(BAD_NAME, START, ERROR_INVALID_NAME, NOT_FOUND, true,
                  "nothing that runs is at \"{program}\": its path is none Windows takes (system error {number})"),
    HERO_PROC_ROW(PATH_LONG, START, ERROR_FILENAME_EXCED_RANGE, INVALID, true,
                  "the path \"{program}\", or a name in it, is longer than Windows takes (system error {number})"),
    HERO_PROC_ROW(NOT_RUNNABLE, START, ERROR_ACCESS_DENIED, DENIED, true,
                  "\"{program}\" is not this user's to run (system error {number})"),
    /* `ERROR_ACCESS_DENIED` of a path that names a folder, which the start
     * asks the folder of (`hero_proc_names_folder`; defect 3088): the row
     * above until then, *or is a folder*. */
    HERO_PROC_BY_FILE(IS_FOLDER, ERROR_ACCESS_DENIED, IS_A_DIRECTORY,
                      "\"{program}\" is a folder, and Windows runs no folder (system error {number})"),
    HERO_PROC_ROW(ELEVATION, START, ERROR_ELEVATION_REQUIRED, DENIED, true,
                  "\"{program}\" asks to run as an administrator, and this program does not run as one (system "
                  "error {number})"),
    HERO_PROC_ROW(NOT_A_PROGRAM, START, ERROR_BAD_EXE_FORMAT, NOT_A_PROGRAM, true,
                  "\"{program}\" is no program Windows starts (system error {number})"),
    HERO_PROC_ROW(OTHER_MACHINE, START, ERROR_EXE_MACHINE_TYPE_MISMATCH, NOT_A_PROGRAM, true,
                  "\"{program}\" is a program for another kind of machine (system error {number})"),
    HERO_PROC_ROW(NO_MEMORY, START, ERROR_NOT_ENOUGH_MEMORY, LIMIT, true,
                  "the system had no memory for a new process (system error {number})"),
    HERO_PROC_ROW(NO_DESCRIPTOR, START, ERROR_TOO_MANY_OPEN_FILES, LIMIT, true,
                  "this program holds as many handles as it may open, and the start needed one more (system error "
                  "{number})"),
    /* The attribute list's room is 1,024 bytes for one attribute, which
     * takes far less. */
    HERO_PROC_ROW(ATTRIBUTES, START, ERROR_INSUFFICIENT_BUFFER, LIMIT, false,
                  "the room this layer keeps for the child's handle list was short (system error {number})"),
    HERO_PROC_ROW(START_REFUSED, START, HERO_PROC_ANY, OTHER, true,
                  "the system refused to start \"{program}\" (system error {number})"),

    /* `TerminateProcess`, `hero_proc_kill`'s, on the handle `CreateProcessW`
     * gave, which holds every right to the process, `PROCESS_TERMINATE`
     * among them. Microsoft's page (2025-12-30) names one failure: *after a
     * process has terminated*, ERROR_ACCESS_DENIED. One that has exited is
     * no failure here (`hero_proc_end` asks its object first), so the code
     * is met by a process whose end has begun and whose object is not yet
     * set, the page's *cannot exit until all pending I/O has been completed
     * or canceled*: an inference from the page, unrun on the day. Never a
     * refusal of a right, so `failed`, not `permission`. */
    HERO_PROC_ROW(END_UNDER_WAY, SIGNAL, ERROR_ACCESS_DENIED, OTHER, true,
                  "Windows refused to end \"{program}\": its end has begun already, and the process has not yet "
                  "exited (system error {number})"),
    HERO_PROC_ROW(END_HANDLE, SIGNAL, ERROR_INVALID_HANDLE, OTHER, false,
                  "Windows was handed a handle that names no process, which this layer never hands it: the "
                  "process's handle is held until it is released (system error {number})"),
    HERO_PROC_ROW(SIGNAL_REFUSED, SIGNAL, HERO_PROC_ANY, OTHER, true,
                  "Windows refused to end \"{program}\" (system error {number})"),

    /* The wait (defect 3115): `WaitForSingleObject` failing, or
     * `GetExitCodeProcess` on a process it saw end, on the handle
     * `CreateProcessW` gave, held until it is released; Microsoft's pages
     * name no failure of either, so the stage's last row alone, unrun. */
    HERO_PROC_ROW(WAIT_REFUSED, WAIT, HERO_PROC_ANY, OTHER, true,
                  "Windows would not tell how \"{program}\" ended (system error {number})"),
#else
    HERO_PROC_ROW(PATH_ROOM, LAYER, HERO_PROC_PATH_ROOM, INVALID, true,
                  "the path \"{program}\" is {length} bytes, and this system takes a path of fewer than {room} "
                  "(system error {number})"),
    HERO_PROC_ROW(WHOLE_ROOM, LAYER, HERO_PROC_PATH_ROOM, INVALID, true,
                  "\"{program}\" is there, and a child that works in \"{folder}\" must be handed it as a whole "
                  "path, {length} bytes made from this program's own folder, where this system takes a path of "
                  "fewer than {room} (system error {number})"),
    HERO_PROC_ROW(HERE_UNREAD, LAYER, 0, OTHER, true,
                  "\"{program}\" is there, and a child that works in \"{folder}\" must be handed it as a whole "
                  "path, made from this program's own folder, which the system did not hand (system error "
                  "{number})"),

    /* The search: `faccessat` of the program's own path, or its name in
     * PATH. */
    HERO_PROC_ROW(NO_PROGRAM, SEARCH, ENOENT, NOT_FOUND, true, "{nothing}"),
    HERO_PROC_ROW(PATH_THROUGH_FILE, SEARCH, ENOTDIR, NOT_FOUND, true,
                  "nothing that runs is at \"{program}\": its path runs through a file as if it were a folder "
                  "(system error {number})"),
    HERO_PROC_ROW(PATH_LOOPS, SEARCH, ELOOP, INVALID, true,
                  "the path \"{program}\" cannot be followed: it runs through links that loop, or through more "
                  "links than the system follows (system error {number})"),
    HERO_PROC_ROW(PATH_LONG, SEARCH, ENAMETOOLONG, INVALID, true,
                  "the path \"{program}\" holds a name longer than this system takes, or is longer than it takes "
                  "once its links are followed (system error {number})"),
    HERO_PROC_ROW(PATH_DENIED, SEARCH, EACCES, DENIED, true,
                  "\"{program}\" is not this user's to run, or a folder on its path is not this user's to search "
                  "(system error {number})"),
    HERO_PROC_ROW(PATH_UNREAD, SEARCH, EIO, OTHER, true,
                  "the system could not read the path \"{program}\": an input or output error (system error "
                  "{number})"),
    HERO_PROC_ROW(SEARCH_REFUSED, SEARCH, HERO_PROC_ANY, OTHER, true,
                  "the system refused to look for \"{program}\" (system error {number})"),

    /* The folder: `stat` and `faccessat` before the start, and the forked
     * child's `chdir`. */
    HERO_PROC_ROW(FOLDER_NONE, FOLDER, ENOENT, NOT_A_DIRECTORY, true, "the working folder \"{folder}\" names nothing"),
    HERO_PROC_ROW(FOLDER_FILE, FOLDER, ENOTDIR, NOT_A_DIRECTORY, true,
                  "\"{folder}\" is no folder a child can work in: it, or a part of its path, is a file (system "
                  "error {number})"),
    HERO_PROC_ROW(FOLDER_DENIED, FOLDER, EACCES, NOT_A_DIRECTORY, true,
                  "\"{folder}\" is no folder a child can work in: it, or a folder on its path, is not this user's "
                  "to enter (system error {number})"),
    HERO_PROC_ROW(FOLDER_LOOPS, FOLDER, ELOOP, NOT_A_DIRECTORY, true,
                  "\"{folder}\" is no folder a child can work in: its path runs through links that loop, or "
                  "through more links than the system follows (system error {number})"),
    HERO_PROC_ROW(FOLDER_LONG, FOLDER, ENAMETOOLONG, NOT_A_DIRECTORY, true,
                  "\"{folder}\" is no folder a child can work in: it, or a name in it, is longer than this system "
                  "takes (system error {number})"),
    HERO_PROC_ROW(FOLDER_REFUSED, FOLDER, HERO_PROC_ANY, NOT_A_DIRECTORY, true,
                  "\"{folder}\" is no folder a child can work in (system error {number})"),

    /* The system's start of the file the search found. A path it cannot
     * follow, where `stat` finds the file there still (defects 3075, 3089). */
    HERO_PROC_ROW(NEEDS_NONE, START, ENOENT, NO_INTERPRETER, true,
                  HERO_PROC_NEEDS HERO_PROC_NAMED " is not there (system error {number})"),
    HERO_PROC_ROW(NEEDS_THROUGH_FILE, START, ENOTDIR, NO_INTERPRETER, true,
                  HERO_PROC_NEEDS "the path of " HERO_PROC_NAMED
                                  " runs through a file as if it were a folder (system error {number})"),
    HERO_PROC_ROW(NEEDS_LOOPS, START, ELOOP, NO_INTERPRETER, true,
                  HERO_PROC_NEEDS "the path of " HERO_PROC_NAMED
                                  " runs through links that loop, or through more interpreters than the system "
                                  "follows (system error {number})"),
    HERO_PROC_ROW(NEEDS_LONG, START, ENAMETOOLONG, NO_INTERPRETER, true,
                  HERO_PROC_NEEDS "the path of " HERO_PROC_NAMED
                                  " holds a name longer than this system takes (system error {number})"),
#if defined(__linux__)
    /* Linux's alone: an ELF program's loader a folder, or no program. */
    HERO_PROC_ROW(NEEDS_FOLDER, START, EISDIR, NO_INTERPRETER, true,
                  HERO_PROC_NEEDS "the loader it names is a folder (system error {number})"),
    HERO_PROC_ROW(NEEDS_UNREAD, START, ELIBBAD, NO_INTERPRETER, true,
                  HERO_PROC_NEEDS "the loader it names is no program this system reads (system error {number})"),
#endif

    /* `EACCES`, the file runnable by the search's `faccessat`: the plain row,
     * then each the file tells (defect 3092). */
    HERO_PROC_ROW(DENIED, START, EACCES, DENIED, true,
                  "\"{program}\"{at} may be run, and the system will not start it: what it names to start it, a "
                  "script's interpreter or a program's loader, may not be run, or a rule of this system's keeps "
                  "it from running (system error {number})"),
    /* A folder is its own kind, `is_a_directory` to a program (defect 3088:
     * it was `DENIED`, the system's EACCES, which a program matching
     * `permission` reads as rights to ask for); told at the search too, where
     * the folder is not this user's to search (`hero_proc_resolve`). */
    HERO_PROC_BY_FILE(IS_FOLDER, EACCES, IS_A_DIRECTORY,
                      "\"{program}\"{at} is a folder, and the system runs no folder (system error {number})"),
    HERO_PROC_BY_FILE(NOT_A_FILE, EACCES, DENIED,
                      "\"{program}\"{at} is no ordinary file, and the system runs only files (system error "
                      "{number})"),
    HERO_PROC_BY_FILE(NOT_RUNNABLE, EACCES, DENIED,
                      "\"{program}\"{at} is not this user's to run (system error {number})"),
    HERO_PROC_BY_FILE(NO_EXEC_MOUNT, EACCES, DENIED,
                      "\"{program}\"{at} stands on a mount that runs nothing (system error {number})"),
    HERO_PROC_BY_FILE(INTERPRETER_FOLDER, EACCES, DENIED,
                      HERO_PROC_BANG "is a folder, which no script runs through (system error {number})"),
    HERO_PROC_BY_FILE(INTERPRETER_NOT_A_FILE, EACCES, DENIED,
                      HERO_PROC_BANG "is no ordinary file, which no script runs through (system error {number})"),
    HERO_PROC_BY_FILE(INTERPRETER_DENIED, EACCES, DENIED,
                      HERO_PROC_BANG "is not this user's to run (system error {number})"),
    HERO_PROC_BY_FILE(INTERPRETER_NO_EXEC, EACCES, DENIED,
                      HERO_PROC_BANG "stands on a mount that runs nothing (system error {number})"),

    /* `ENOEXEC`: the plain row, then each the file's first bytes tell
     * (defect 3093). */
    HERO_PROC_ROW(NOT_A_PROGRAM, START, ENOEXEC, NOT_A_PROGRAM, true,
                  "\"{program}\"{at} is no program this system starts: not one of this machine's kind, and no "
                  "script, which opens with a `#!` line (system error {number})"),
    HERO_PROC_BY_FILE(SCRIPT_UNENDED, ENOEXEC, NOT_A_PROGRAM,
                      "\"{program}\"{at} is a script whose `#!` line does not end within its first 512 bytes, and "
                      "the system will not start it by that line (system error {number})"),
    HERO_PROC_BY_FILE(SCRIPT_UNREAD, ENOEXEC, NOT_A_PROGRAM,
                      "\"{program}\"{at} is a script whose `#!` line, {line} bytes, is longer than this system "
                      "reads of one (system error {number})"),
    HERO_PROC_BY_FILE(SCRIPT_NAMES_NONE, ENOEXEC, NOT_A_PROGRAM,
                      "\"{program}\"{at} is a script whose `#!` line names no program (system error {number})"),
    HERO_PROC_BY_FILE(SCRIPT_NESTED, ENOEXEC, NOT_A_PROGRAM,
                      "\"{program}\"{at} is a script whose `#!` line names \"{interpreter}\", itself a script, and "
                      "the system did not start the one through the other (system error {number})"),
    HERO_PROC_BY_FILE(SCRIPT_FOREIGN, ENOEXEC, NOT_A_PROGRAM,
                      "\"{program}\"{at} is a script whose `#!` line names \"{interpreter}\", and the system will "
                      "not start it through that file: no program of this machine's kind, or a line longer than "
                      "the system reads (system error {number})"),
    HERO_PROC_BY_FILE(SCRIPT_UNOPENED, ENOEXEC, NOT_A_PROGRAM,
                      "\"{program}\"{at} is no program this system starts, and its first bytes could not be read to "
                      "say why (system error {number})"),
#if defined(EBADARCH)
    HERO_PROC_ROW(OTHER_MACHINE, START, EBADARCH, NOT_A_PROGRAM, true,
                  "\"{program}\"{at} is a program for another kind of machine: it holds no architecture this one "
                  "runs (system error {number})"),
#endif
#if defined(EBADEXEC)
    HERO_PROC_ROW(DAMAGED, START, EBADEXEC, NOT_A_PROGRAM, true,
                  "\"{program}\"{at} is a program the system will not load, read as damaged (system error "
                  "{number})"),
#endif
#if defined(EBADMACHO)
    HERO_PROC_ROW(MALFORMED, START, EBADMACHO, NOT_A_PROGRAM, true,
                  "\"{program}\"{at} is a Mach-O program the system reads as malformed, cut short or damaged "
                  "(system error {number})"),
#endif
#if defined(__APPLE__)
    /* Darwin's execve(2): *the new process file is not as long as indicated
     * by the size values in its header*; its other EFAULT, an address
     * outside the process, this layer never hands. */
    HERO_PROC_ROW(FAULT, START, EFAULT, NOT_A_PROGRAM, true,
                  "\"{program}\"{at} is shorter than its own header says, a program cut short (system error "
                  "{number})"),
#else
    HERO_PROC_ROW(FAULT, START, EFAULT, OTHER, false,
                  "the system was handed an address outside this process, which this layer never hands it "
                  "(system error {number})"),
#endif

    /* What the system has no more of. E2BIG is the bytes: in all, 1,048,576
     * on this Mac and 2,097,152 in the image, or on Linux one argument past
     * 32 pages (execve(2)'s MAX_ARG_STRLEN); measured the same day, 4,000
     * arguments of 300 bytes refused here and started there, one of 200,000
     * bytes started here and refused there. Never the 4,096 the layer counted
     * itself (defect 3091), which it counts no more (defect 3271), and since
     * defect 3405 the limit met and the measure the system holds against it,
     * `{past}`: until then the bytes alone, told under the limit where the
     * pointers of many short arguments were why. */
    HERO_PROC_ROW(ARGUMENT_BYTES, START, E2BIG, LIMIT, true,
                  "the program's name, its arguments ({arguments}) and the variables handed to it ({variables}) "
                  "{past} (system error {number})"),
    HERO_PROC_ROW(NO_MEMORY, START, ENOMEM, LIMIT, true,
                  "the system had no memory for a new process, or \"{program}\"{at} asks more than this user may "
                  "take (system error {number})"),
    HERO_PROC_ROW(NO_PROCESS, START, EAGAIN, LIMIT, true,
                  "the system starts no more processes now: it holds as many as it allows, in all or for this "
                  "user (system error {number})"),
    HERO_PROC_ROW(NO_DESCRIPTOR, START, EMFILE, LIMIT, true,
                  "this program holds as many descriptors as it may open, and the start needed one more (system "
                  "error {number})"),
    HERO_PROC_ROW(NO_OPEN_FILE, START, ENFILE, LIMIT, true,
                  "the system holds as many open files as it allows, and the start needed one more (system error "
                  "{number})"),
    HERO_PROC_ROW(BUSY, START, ETXTBSY, OTHER, true,
                  "\"{program}\"{at} is open for writing, and the system starts no program while it is written "
                  "(system error {number})"),
    HERO_PROC_ROW(UNREAD, START, EIO, OTHER, true,
                  "the system could not read \"{program}\"{at}: an input or output error (system error {number})"),

    /* EPERM: on Darwin a sandbox's rule or setpgid(2)'s; on Linux also
     * execve(2)'s set-user-ID and capability cases. */
#if defined(__linux__)
    HERO_PROC_ROW(POWERS, START, EPERM, DENIED, true,
                  "the system will not start \"{program}\"{at} with the powers it asks: a set-user-ID or "
                  "capability mark this start would not honour, or a rule of this system's keeps it from running "
                  "(system error {number})"),
#else
    HERO_PROC_ROW(POWERS, START, EPERM, DENIED, true,
                  "the system will not start \"{program}\"{at}: a rule of this system's keeps it from running "
                  "(system error {number})"),
#endif
    HERO_PROC_BY_FILE(JOINING, EPERM, DENIED,
                      "the system refused the start: the process group it was to join stands in another session, "
                      "or a rule of this system's keeps \"{program}\"{at} from running (system error {number})"),
    HERO_PROC_ROW(GROUP, GROUP, HERO_PROC_ANY, DENIED, true,
                  "the child could not join the process group asked: its leader stands in another session, or the "
                  "system refused the move (system error {number})"),

    /* EINVAL: on Linux execve(2)'s ELF of two loaders; on Darwin
     * posix_spawn(2)'s attributes, which this layer hands valid. */
#if defined(__linux__)
    HERO_PROC_ROW(START_INVALID, START, EINVAL, NOT_A_PROGRAM, true,
                  "\"{program}\"{at} is a program that names more than one loader, which the system refuses "
                  "(system error {number})"),
    /* posix_spawn(3): *function not supported on this system*, which a Linux
     * that runs this program is not. */
    HERO_PROC_ROW(NO_SPAWN, START, ENOSYS, UNSUPPORTED, false,
                  "this system has no way to start a program (system error {number})"),
#else
    HERO_PROC_ROW(START_INVALID, START, EINVAL, OTHER, false,
                  "the system refused the start's attributes, which this layer hands it valid (system error "
                  "{number})"),
#endif
    /* posix_spawn(2)'s *bad file descriptor for one or more file_actions*:
     * the layer holds each open through the start. */
    HERO_PROC_ROW(DESCRIPTOR, START, EBADF, OTHER, false,
                  "the system refused a descriptor handed to the child, which this layer holds open through the "
                  "start (system error {number})"),
    HERO_PROC_ROW(START_REFUSED, START, HERO_PROC_ANY, OTHER, true,
                  "the system refused to start \"{program}\"{at} (system error {number})"),

    /* THE CALLS THAT ARE NO START (lane b41-errno-sys, 2026-12-05, the draft
     * signal-permission-words, lane proctable's, measured: a child of
     * another user told *the system will not run* it). The pages, read that
     * day: Darwin's kill(2) (April 19, 1994), tcsetpgrp(3) and tcgetpgrp(3)
     * (June 4, 1993) and getpgid(2) (June 4, 1993); Linux's kill(2),
     * tcgetpgrp(3) and setpgid(2) of man-pages 6.9.1 (2024-05-02). The
     * reasons a page names that the layer answers itself are no rows: ESRCH
     * of `kill` and `getpgid`, a process that has ended (`HERO_PROC_ENDED`,
     * or no failure for a signal to the process alone, which is sent
     * nothing); ENOTTY of the terminal's calls, and ENXIO measured beside
     * it, a stream that is not this process's controlling terminal (the
     * layer's row `NOT_CONTROLLING`, of the face's documented kind
     * `HERO_PROC_UNSUPPORTED`, defect 3112). Linux's
     * tcsetpgrp answers ESRCH, not on its page, for a group that no longer
     * stands, which the table's lock keeps from a group read from a child
     * (the stage's last row holds it). */

    /* `kill` of the process: EPERM. Darwin, *its effective user id does not
     * match the effective user-id of the receiving process*; Linux, *does
     * not have permission to send the signal to any of the target
     * processes*, the real or saved user id compared, or a security module's
     * rule. A child running a set-user-ID program that made itself root is
     * one (measured, `logs/b41/errno-sys/linux/run-1.txt`). */
    HERO_PROC_ROW(SIGNAL_DENIED, SIGNAL, EPERM, DENIED, true,
                  "this program may not signal \"{program}\": the child runs as another user now, as a "
                  "set-user-ID program may make itself, or a rule of this system's keeps the signal from it "
                  "(system error {number})"),
    /* EINVAL, a signal the system has not: the layer sends one from 1 to
     * below `NSIG` (`hero_proc_signal`), or SIGTERM and SIGKILL; the group's
     * signal shares the row (`hero_proc_also`). */
    HERO_PROC_ROW(SIGNAL_INVALID, SIGNAL, EINVAL, OTHER, false,
                  "the system refused the signal as none it takes, and this layer sends only a signal the "
                  "system has (system error {number})"),
    HERO_PROC_ROW(SIGNAL_REFUSED, SIGNAL, HERO_PROC_ANY, OTHER, true,
                  "the system refused the signal to \"{program}\" (system error {number})"),

    /* `kill` of the group: EPERM. Linux's page says it of every process of
     * the group, none signalled; Darwin's, *if any members of the group could
     * not be signaled*, which says nothing of the others, so its words say
     * one process. */
#if defined(__linux__)
    HERO_PROC_ROW(GROUP_SIGNAL_DENIED, GROUP_SIGNAL, EPERM, DENIED, true,
                  "this program may signal no process of the group \"{program}\" stands in: each runs as "
                  "another user now, as a set-user-ID program may make itself, or a rule of this system's keeps "
                  "the signal from it (system error {number})"),
#else
    HERO_PROC_ROW(GROUP_SIGNAL_DENIED, GROUP_SIGNAL, EPERM, DENIED, true,
                  "a process of the group \"{program}\" stands in is not this program's to signal: it runs as "
                  "another user now, as a set-user-ID program may make itself, or a rule of this system's keeps "
                  "the signal from it (system error {number})"),
#endif
    HERO_PROC_ROW(GROUP_SIGNAL_REFUSED, GROUP_SIGNAL, HERO_PROC_ANY, OTHER, true,
                  "the system refused the signal to the group \"{program}\" stands in (system error {number})"),

    /* `tcsetpgrp` and `tcgetpgrp`: EPERM, *not the process group ID of a
     * process in the same session as the calling process* (both pages), a
     * child that made a session of its own among them (measured on this Mac
     * and in the image, the draft's runs). The words name no program: taking
     * the terminal back names none. */
    HERO_PROC_ROW(TERMINAL_SESSION, TERMINAL, EPERM, DENIED, true,
                  "the group named stands in another session than this process's, as a child that made a "
                  "session of its own does, and a terminal is handed only to a group of its own session; or a "
                  "rule of this system's keeps this program from it (system error {number})"),
    /* EINVAL, *an invalid value*: Darwin's answer for a group that no
     * longer stands, which the lock keeps from a group read from a child, and
     * this process's own stands while it runs. */
    HERO_PROC_ROW(TERMINAL_INVALID, TERMINAL, EINVAL, OTHER, false,
                  "the system refused the group as none it takes, and this layer hands it only a group that "
                  "stands: this process's own, or one a child stands in while nothing has taken its status "
                  "(system error {number})"),
    /* EBADF: the stream is held (`hero_stream_hold`) through the call. */
    HERO_PROC_ROW(TERMINAL_DESCRIPTOR, TERMINAL, EBADF, OTHER, false,
                  "the system was handed a descriptor that is not open, which this layer never hands it: the "
                  "terminal's stream is held open through the call (system error {number})"),
    HERO_PROC_ROW(TERMINAL_REFUSED, TERMINAL, HERO_PROC_ANY, OTHER, true,
                  "the system refused to set or read the group in front at the terminal (system error {number})"),

    /* `getpgid`: both pages name ESRCH alone, answered by the layer itself;
     * any other number, a security module's rule on Linux, is the stage's
     * last row. It names the child by no program: a start that joins a group
     * names its own program, and reads the group of the child it joins. */
    HERO_PROC_ROW(GROUP_READ_REFUSED, GROUP_READ, HERO_PROC_ANY, OTHER, true,
                  "the system did not tell which process group the child that names the group stands in "
                  "(system error {number})"),

    /* The layer's own refusals of the terminal's calls (defect 3112,
     * measured by lane b41-errno-sys on this Mac): a stream that is no
     * terminal at all (`hero_proc_no_terminal`, asked first, `isatty`'s
     * number), and a terminal that is not this process's controlling one
     * (`tcsetpgrp` or `tcgetpgrp` answering ENOTTY or ENXIO after it). Both
     * were `HERO_PROC_UNSUPPORTED` alone, which the face told as *this
     * platform has no such request*, false of POSIX; the kind stays the
     * face's documented one. */
    HERO_PROC_ROW(NO_TERMINAL, LAYER, 0, UNSUPPORTED, true,
                  "the stream is no terminal, and only a terminal has a group in front (system error {number})"),
    HERO_PROC_ROW(NOT_CONTROLLING, LAYER, 0, UNSUPPORTED, true,
                  "the stream is a terminal, and not this program's controlling terminal, the one whose group in "
                  "front alone this program may set or read (system error {number})"),

    /* A group that is this process's own (defect 3113, measured by lane
     * b41-errno-sys in the Linux image and on this Mac): named by a child
     * for a signal to its group or the terminal (`getpgid` of the child
     * answering `getpgrp`), which would reach this process too; or joined by
     * a start, whose program is then the one started and not the leader.
     * Both were `HERO_PROC_INVALID` alone, which the face told as *the
     * system's process layer refused what it was handed*. */
    HERO_PROC_ROW(OWN_GROUP, LAYER, 0, INVALID, true,
                  "\"{program}\" stands in this program's own process group, so the group it names is this "
                  "program's, which a signal would reach too and which holds its terminal already: a group's "
                  "call names a child started in a group of its own"),
    HERO_PROC_ROW(JOIN_OWN_GROUP, LAYER, 0, INVALID, true,
                  "the child whose group \"{program}\" was to join stands in this program's own process group: "
                  "a start joins only a group a child of this program was started in as its own"),

    /* The wait (defect 3115): `waitid` and `wait4`, read 2026-12-08 in
     * Darwin's wait(2) (the macOS 27.2.1 SDK) and Linux's wait(2) of
     * man-pages. ECHILD, *the process specified by pid does not exist or is
     * not a child of the calling process*: of this layer's child, something
     * else in the program took its status first, a C `waitpid` or SIGCHLD
     * set to SIG_IGN (measured on this Mac that day, a child reaped by
     * `waitpid` behind the layer). EINVAL, the options, which this layer
     * hands valid. EINTR is asked again; EFAULT, an address outside the
     * process, falls to the stage's last row, as a status that is neither
     * an exit nor a signal's end does (its number 0). */
    HERO_PROC_ROW(LOST, WAIT, ECHILD, OTHER, true,
                  "something else in this program waited for \"{program}\" first, so the system no longer knows it "
                  "and cannot tell how it ended: a `waitpid` of its own, or SIGCHLD set to be ignored (system error "
                  "{number})"),
    HERO_PROC_ROW(WAIT_INVALID, WAIT, EINVAL, OTHER, false,
                  "the system refused the wait's options, which this layer hands it valid (system error {number})"),
    HERO_PROC_ROW(WAIT_REFUSED, WAIT, HERO_PROC_ANY, OTHER, true,
                  "the system would not tell how \"{program}\" ended (system error {number})"),
#endif
};

/* A number one row's reason takes beside the row's own. */
typedef struct {
    int8_t stage;
    int64_t number;
    int16_t why;
} hero_proc_also_row;

static const hero_proc_also_row hero_proc_also[] = {
#if defined(_WIN32)
    {HERO_PROC_AT_FOLDER, ERROR_PATH_NOT_FOUND, HERO_PROC_WHY_FOLDER_NONE},
    {HERO_PROC_AT_START, ERROR_PATH_NOT_FOUND, HERO_PROC_WHY_NO_PROGRAM},
    {HERO_PROC_AT_START, ERROR_BAD_PATHNAME, HERO_PROC_WHY_BAD_NAME},
    {HERO_PROC_AT_START, ERROR_INVALID_DRIVE, HERO_PROC_WHY_BAD_NAME},
    {HERO_PROC_AT_START, ERROR_OUTOFMEMORY, HERO_PROC_WHY_NO_MEMORY},
    {HERO_PROC_AT_START, ERROR_DIRECTORY, HERO_PROC_WHY_FOLDER_FILE},
#else
    /* EWOULDBLOCK, where a system gives it a number of its own. */
    {HERO_PROC_AT_START, EWOULDBLOCK, HERO_PROC_WHY_NO_PROCESS},
    /* A signal the system has not, sent to a group. */
    {HERO_PROC_AT_GROUP_SIGNAL, EINVAL, HERO_PROC_WHY_SIGNAL_INVALID},
#endif
};

#define HERO_PROC_REASONS (sizeof hero_proc_reasons / sizeof hero_proc_reasons[0])

/* The row of `why` on this platform; NULL where it holds none. */
static const hero_proc_reason *hero_proc_row(int64_t why) {
    for (size_t at = 0; at < HERO_PROC_REASONS; at += 1) {
        if (hero_proc_reasons[at].why == why) {
            return &hero_proc_reasons[at];
        }
    }
    return NULL;
}

/* The reason `number` is at `stage`, where the file says nothing more: the
 * stage's row of that number, then a number another takes, then the stage's
 * last row; 0 where the stage has none. */
static int64_t hero_proc_reason_of(int64_t stage, int64_t number) {
    int64_t last = 0;

    for (size_t at = 0; at < HERO_PROC_REASONS; at += 1) {
        const hero_proc_reason *row = &hero_proc_reasons[at];

        if (row->stage != stage || row->by_file) {
            continue;
        }
        if (row->number == number && number != HERO_PROC_ANY) {
            return row->why;
        }
        if (row->number == HERO_PROC_ANY) {
            last = row->why;
        }
    }
    for (size_t at = 0; at < sizeof hero_proc_also / sizeof hero_proc_also[0]; at += 1) {
        if (hero_proc_also[at].stage == stage && hero_proc_also[at].number == number) {
            return hero_proc_also[at].why;
        }
    }
    return last;
}

/* The failure of the reason `why`, the platform's number `os`: its row's
 * kind, `HERO_PROC_OTHER` where this platform holds no row for it. */
static void hero_proc_fail_why(int64_t why, int64_t os) {
    const hero_proc_reason *row = hero_proc_row(why);

    hero_proc_fail(row != NULL ? row->kind : HERO_PROC_OTHER, os);
    hero_proc_why = row != NULL ? why : 0;
}

/* The failure the platform's number `number` is at `stage`. */
static void hero_proc_failed_at(int64_t stage, int64_t number) {
    hero_proc_fail_why(hero_proc_reason_of(stage, number), number);
}

/* What a call that is no start answers once it let its process go: the
 * system's refusal, its number `os` met at `stage`, told by its row; else the
 * layer's own refusal `kind`, which has no row; else 0, no failure. */
static int64_t hero_proc_answered(int64_t kind, int64_t stage, int64_t os) {
    if (stage != 0) {
        hero_proc_failed_at(stage, os);
        return -1;
    }
    if (kind != HERO_PROC_OK) {
        hero_proc_fail(kind, os);
        return -1;
    }
    hero_proc_clear();
    return 0;
}

/* -- the words ------------------------------------------------------------- */

/* Where words are written: `out` holds `room` bytes, and `at` counts every
 * byte asked, written or not, so one pass with no `out` measures. */
typedef struct {
    char *out;
    uint64_t room;
    uint64_t at;
} hero_proc_pen;

static void hero_proc_put_bytes(hero_proc_pen *pen, const char *bytes, size_t n) {
    if (pen->out != NULL && pen->at <= pen->room && (uint64_t)n <= pen->room - pen->at) {
        memcpy(pen->out + pen->at, bytes, n);
    }
    pen->at += (uint64_t)n;
}

static void hero_proc_put_text(hero_proc_pen *pen, const char *text) {
    hero_proc_put_bytes(pen, text, strlen(text));
}

/* `value` in digits, a comma before each three from the right where
 * `grouped`: a count as a reader reads one, `1,048,576`. */
static void hero_proc_put_number(hero_proc_pen *pen, int64_t value, bool grouped) {
    char backwards[32];
    size_t n = 0;
    uint64_t left = value < 0 ? (uint64_t)0 - (uint64_t)value : (uint64_t)value;
    size_t digits = 0;

    do {
        if (grouped && digits > 0 && digits % 3 == 0) {
            backwards[n] = ',';
            n += 1;
        }
        backwards[n] = (char)('0' + (int)(left % 10));
        n += 1;
        digits += 1;
        left /= 10;
    } while (left != 0);
    if (value < 0) {
        backwards[n] = '-';
        n += 1;
    }
    while (n > 0) {
        n -= 1;
        hero_proc_put_bytes(pen, &backwards[n], 1);
    }
}

/* What the words of `row` say, the slots filled (the table's comment names
 * them): `facts` the failure's counts and `interpreter` its `#!` line's. */
typedef struct {
    const char *program;
    const char *found;
    const char *folder;
    const char *interpreter;
    int64_t number;
    const int64_t *facts;
} hero_proc_told;

/* E2BIG's `{past}` (defect 3405): what the start holds and the limit that is
 * past, in all or in any one word, both where both are. Neither is where the
 * words the system adds itself took the start past the first, a script's
 * interpreter's, which this layer does not count. No limit told is a system
 * that tells none, or words asked with no failure's counts. Windows' starts
 * meet no such row: its line's is `LINE`. */
static void hero_proc_put_past(hero_proc_pen *pen, const int64_t *facts) {
#if defined(_WIN32)
    (void)pen;
    (void)facts;
#else
    int64_t counted = facts[HERO_PROC_FACT_BYTES];
    int64_t most = facts[HERO_PROC_FACT_LIMIT];
    int64_t alone = facts[HERO_PROC_FACT_ALONE];
    bool past = most > 0 && counted > most;
    bool one = alone > 0 && facts[HERO_PROC_FACT_LONGEST] > alone;

    if (one && !past) {
        hero_proc_put_text(pen, "hold one of ");
        hero_proc_put_number(pen, facts[HERO_PROC_FACT_LONGEST], true);
        hero_proc_put_text(pen, " bytes, the zero that ends it among them: more than the ");
        hero_proc_put_number(pen, alone, true);
        hero_proc_put_text(pen, ", 32 pages, this system takes in any one of them");
        return;
    }
    hero_proc_put_text(pen, "come to ");
    hero_proc_put_number(pen, counted, true);
    hero_proc_put_text(pen, " bytes, counting ");
    hero_proc_put_text(pen, hero_launch_counts());
    if (most <= 0) {
        hero_proc_put_text(pen, ": more than this system takes for a start");
        return;
    }
    hero_proc_put_text(pen, past ? ": more than the " : ": within the ");
    hero_proc_put_number(pen, most, true);
    hero_proc_put_text(pen, " this system takes for a start, ");
    hero_proc_put_text(pen, hero_launch_from(most));
    if (one) {
        hero_proc_put_text(pen, ", and the longest holds ");
        hero_proc_put_number(pen, facts[HERO_PROC_FACT_LONGEST], true);
        hero_proc_put_text(pen, ", more than the ");
        hero_proc_put_number(pen, alone, true);
        hero_proc_put_text(pen, ", 32 pages, it takes in any one of them");
    } else if (!past) {
        hero_proc_put_text(pen, ", until it adds words of its own, a script's interpreter among them");
    }
#endif
}

static void hero_proc_put_slot(hero_proc_pen *pen, const hero_proc_reason *row, const hero_proc_told *told,
                               const char *slot, size_t length) {
    const char *const counts[HERO_PROC_FACTS] = {"arguments", "variables", "bytes", "longest",
                                                 "line",      "length",    "limit", "alone"};

    if (length == 7 && memcmp(slot, "program", 7) == 0) {
        hero_proc_put_text(pen, told->program);
    } else if (length == 2 && memcmp(slot, "at", 2) == 0) {
        if (told->found[0] != '\0' && strcmp(told->found, told->program) != 0) {
            hero_proc_put_text(pen, ", at \"");
            hero_proc_put_text(pen, told->found);
            hero_proc_put_text(pen, "\",");
        }
    } else if (length == 7 && memcmp(slot, "nothing", 7) == 0) {
        bool path = (strchr)(told->program, '/') != NULL || (strchr)(told->program, '\\') != NULL;

        hero_proc_put_text(pen, path ? "nothing that runs is at \"" : "no program \"");
        hero_proc_put_text(pen, told->program);
        hero_proc_put_text(pen, path ? "\"" : "\" in the folders of PATH");
    } else if (length == 6 && memcmp(slot, "folder", 6) == 0) {
        hero_proc_put_text(pen, told->folder);
    } else if (length == 11 && memcmp(slot, "interpreter", 11) == 0) {
        hero_proc_put_text(pen, told->interpreter);
    } else if (length == 6 && memcmp(slot, "number", 6) == 0) {
        hero_proc_put_number(pen, told->number, false);
    } else if (length == 4 && memcmp(slot, "room", 4) == 0) {
        hero_proc_put_number(pen, row->number, true);
    } else if (length == 4 && memcmp(slot, "past", 4) == 0) {
        hero_proc_put_past(pen, told->facts);
    } else {
        for (size_t k = 0; k < HERO_PROC_FACTS; k += 1) {
            if (strlen(counts[k]) == length && memcmp(slot, counts[k], length) == 0) {
                hero_proc_put_number(pen, told->facts[k], true);
                return;
            }
        }
        /* A slot no row should hold, written as it stands so a test sees
         * it. */
        hero_proc_put_text(pen, "{");
        hero_proc_put_bytes(pen, slot, length);
        hero_proc_put_text(pen, "}");
    }
}

static void hero_proc_put_words(hero_proc_pen *pen, const hero_proc_reason *row, const hero_proc_told *told) {
    const char *at = row->words;

    while (*at != '\0') {
        const char *open = (strchr)(at, '{');
        const char *close = open != NULL ? (strchr)(open, '}') : NULL;

        if (open == NULL || close == NULL) {
            hero_proc_put_text(pen, at);
            return;
        }
        hero_proc_put_bytes(pen, at, (size_t)(open - at));
        hero_proc_put_slot(pen, row, told, open + 1, (size_t)(close - open - 1));
        at = close + 1;
    }
}

/* The failure `hero_stream.h`'s last call reported, as this member's: its
 * kind where both headers have it, else `HERO_PROC_OTHER`. */
static void hero_proc_fail_as_stream(void) {
    int64_t kind = hero_stream_last_error();
    int64_t os = hero_stream_last_os_error();

    switch (kind) {
    case HERO_STREAM_INVALID:
    case HERO_STREAM_NOT_OPEN:
    case HERO_STREAM_NOT_FOUND:
    case HERO_STREAM_DENIED:
    case HERO_STREAM_LIMIT:
    case HERO_STREAM_UNSUPPORTED:
        hero_proc_fail(kind, os);
        break;
    default:
        hero_proc_fail(HERO_PROC_OTHER, os);
        break;
    }
}

/* -- the table ------------------------------------------------------------ */

static hero_proc *hero_proc_handle(uint32_t index, uint64_t life) {
    return (hero_proc *)(uintptr_t)(HERO_HANDLE_TAG(HERO_HANDLE_TAG_PROC) | (life << HERO_PROC_INDEX_BITS) | ((uint64_t)index + 1));
}

/* The slot `p` names while it holds the life `p` was issued for and the
 * program has not released it; NULL for any other value. Under the lock. */
static hero_proc_slot *hero_proc_find(hero_proc *p) {
    uint64_t value = (uint64_t)(uintptr_t)p;
    uint64_t low = value & HERO_PROC_INDEX_MASK;

    if ((value & HERO_HANDLE_TAG_MASK) != HERO_HANDLE_TAG(HERO_HANDLE_TAG_PROC) || low == 0 || low > hero_proc_table.fresh) {
        return NULL;
    }
    hero_proc_slot *slot = &hero_proc_table.slots[low - 1];

    if (!slot->held || slot->closing || slot->life != (value & ~HERO_HANDLE_TAG_MASK) >> HERO_PROC_INDEX_BITS) {
        return NULL;
    }
    return slot;
}

/* The slot given back, nothing of its process kept. Under the lock, with no
 * call in flight on it. */
static void hero_proc_free(hero_proc_slot *slot) {
    slot->state = HERO_PROC_STATE_NONE;
    slot->held = false;
    slot->closing = false;
    slot->orphan = false;
    slot->watched = false;
    slot->busy = 0;

    if (slot->life < HERO_PROC_LIFE_MOST) {
        slot->next = hero_proc_table.given_back;
        hero_proc_table.given_back = (uint32_t)(slot - hero_proc_table.slots) + 1;
    }
}

#if defined(_WIN32)

/* A `FILETIME`'s count of 100 ns as nanoseconds, the largest where it does
 * not fit. */
static int64_t hero_proc_time_ns(FILETIME span) {
    uint64_t units = ((uint64_t)span.dwHighDateTime << 32) | (uint64_t)span.dwLowDateTime;

    if (units > (uint64_t)INT64_MAX / 100) {
        return INT64_MAX;
    }
    return (int64_t)(units * 100);
}

/* How a process that has ended did, kept in its slot. Under the lock. */
static void hero_proc_collect(hero_proc_slot *slot) {
    DWORD code = 0;
    FILETIME made;
    FILETIME ended;
    FILETIME in_system;
    FILETIME in_user;

    if (!GetExitCodeProcess(slot->process, &code)) {
        slot->lost = (int64_t)GetLastError();
        slot->state = HERO_PROC_STATE_LOST;
        return;
    }
    slot->code = (int64_t)code;
    slot->by_signal = 0;
    slot->user_ns = -1;
    slot->system_ns = -1;
    if (GetProcessTimes(slot->process, &made, &ended, &in_system, &in_user)) {
        slot->user_ns = hero_proc_time_ns(in_user);
        slot->system_ns = hero_proc_time_ns(in_system);
    }
    slot->state = HERO_PROC_STATE_ENDED;
}

/* Whether the process has ended, asked without waiting, and how where it
 * has. Under the lock. */
static void hero_proc_look(hero_proc_slot *slot) {
    if (WaitForSingleObject(slot->process, 0) == WAIT_OBJECT_0) {
        hero_proc_collect(slot);
    }
}

/* Waits for the process to end and keeps how. Outside the lock: the slot is
 * busy, so its `HANDLE` stays open under the wait. */
static void hero_proc_await(hero_proc_slot *slot) {
    for (;;) {
        hero_proc_enter();
        bool runs = slot->state == HERO_PROC_STATE_RUNNING;
        HANDLE process = slot->process;
        hero_proc_leave();

        if (!runs) {
            return;
        }
        DWORD waited = WaitForSingleObject(process, INFINITE);
        DWORD why = waited == WAIT_OBJECT_0 ? 0 : GetLastError();

        hero_proc_enter();
        if (slot->state == HERO_PROC_STATE_RUNNING) {
            if (waited == WAIT_OBJECT_0) {
                hero_proc_collect(slot);
            } else {
                slot->lost = (int64_t)why;
                slot->state = HERO_PROC_STATE_LOST;
            }
        }
        hero_proc_leave();
    }
}

/* Ends a running process at once, or refuses the request Windows has no
 * word for; a process that ended meanwhile is no failure. The system's
 * refusal is `*os` at `*stage`, `HERO_PROC_AT_SIGNAL`, a row of the table
 * (`hero_proc_stop` tells it). Under the lock. */
static void hero_proc_end(hero_proc_slot *slot, bool at_once, int64_t *kind, int64_t *os, int64_t *stage) {
    if (!at_once) {
        *kind = HERO_PROC_UNSUPPORTED;
        return;
    }
    if (!TerminateProcess(slot->process, HERO_PROC_KILLED)) {
        DWORD why = GetLastError();

        if (WaitForSingleObject(slot->process, 0) != WAIT_OBJECT_0) {
            *stage = HERO_PROC_AT_SIGNAL;
            *os = (int64_t)why;
        }
    }
}

/* Nothing on Windows: no released process is the layer's to wait for. */
static void hero_proc_sweep(void) {
}

/* A released slot's process let go: its `HANDLE` closed, and the process
 * runs on where it runs. Under the lock, no call in flight. */
static void hero_proc_part(hero_proc_slot *slot) {
    (void)CloseHandle(slot->process);
    slot->process = NULL;
    hero_proc_free(slot);
}

#else

/* A `timeval` as nanoseconds, the largest where it does not fit. */
static int64_t hero_proc_time_ns(struct timeval span) {
    int64_t seconds = 0;
    int64_t total = 0;

    if (span.tv_sec < 0 || span.tv_usec < 0 ||
        __builtin_mul_overflow((int64_t)span.tv_sec, INT64_C(1000000000), &seconds) ||
        __builtin_add_overflow(seconds, (int64_t)span.tv_usec * 1000, &total)) {
        return INT64_MAX;
    }
    return total;
}

/* What a look saw: nothing new, the end, a stop, or a going on. */
#define HERO_PROC_SAW_NOTHING 0
#define HERO_PROC_SAW_END 1
#define HERO_PROC_SAW_STOP 2
#define HERO_PROC_SAW_GOING_ON 3

/* Takes the child's status where it has ended, without waiting, and keeps
 * how it ended; nothing where it still runs. The one place a child's status
 * is taken while a handle names it, so from here its pid is no longer its
 * own, and the slot says so in the same step. `also` adds `WUNTRACED` and
 * `WCONTINUED` where the caller asks for a stop and a going on, whose reports
 * are taken here too and leave the pid the child's: a stop keeps its signal
 * in the slot, and a going on clears it. Under the lock. */
static int hero_proc_look_as(hero_proc_slot *slot, int also) {
    int status = 0;
    struct rusage used;
    pid_t got = 0;
    int why = 0;

    memset(&used, 0, sizeof used);
    do {
        got = wait4(slot->pid, &status, WNOHANG | also, &used);
        why = errno;
    } while (got < 0 && why == EINTR);

    if (got == 0) {
        return HERO_PROC_SAW_NOTHING;
    }
    if (got > 0 && WIFSTOPPED(status)) {
        slot->stopped = (int64_t)WSTOPSIG(status);
        return HERO_PROC_SAW_STOP;
    }
    if (got > 0 && WIFCONTINUED(status)) {
        slot->stopped = 0;
        return HERO_PROC_SAW_GOING_ON;
    }
    slot->stopped = 0;
    if (got < 0 || !(WIFEXITED(status) || WIFSIGNALED(status))) {
        slot->lost = got < 0 ? (int64_t)why : 0;
        slot->state = HERO_PROC_STATE_LOST;
        return HERO_PROC_SAW_END;
    }
    slot->code = WIFEXITED(status) ? (int64_t)WEXITSTATUS(status) : -1;
    slot->by_signal = WIFSIGNALED(status) ? (int64_t)WTERMSIG(status) : 0;
    slot->user_ns = hero_proc_time_ns(used.ru_utime);
    slot->system_ns = hero_proc_time_ns(used.ru_stime);
    slot->state = HERO_PROC_STATE_ENDED;
    return HERO_PROC_SAW_END;
}

/* The look every end-only caller makes: no stop, no going on. */
static void hero_proc_look(hero_proc_slot *slot) {
    (void)hero_proc_look_as(slot, 0);
}

/* Waits for the process to end and keeps how. The wait is outside the lock
 * and takes nothing (`WNOWAIT`); the status is taken under it. */
static void hero_proc_await(hero_proc_slot *slot) {
    for (;;) {
        siginfo_t told;

        hero_proc_enter();
        bool runs = slot->state == HERO_PROC_STATE_RUNNING;
        pid_t pid = slot->pid;
        hero_proc_leave();

        if (!runs) {
            return;
        }
        memset(&told, 0, sizeof told);
        int waited = waitid(P_PID, (id_t)pid, &told, WEXITED | WNOWAIT);
        int why = errno;

        if (waited != 0 && why == EINTR) {
            continue;
        }
        hero_proc_enter();
        if (slot->state == HERO_PROC_STATE_RUNNING) {
            if (waited == 0) {
                hero_proc_look(slot);
            } else {
                slot->lost = (int64_t)why;
                slot->state = HERO_PROC_STATE_LOST;
            }
        }
        runs = slot->state == HERO_PROC_STATE_RUNNING;
        hero_proc_leave();

        if (runs) {
            /* The system said it ended and would not hand its status yet:
             * asked again, after a moment and never in a tight loop. */
            struct timespec moment = {0, 1000000};

            (void)nanosleep(&moment, NULL);
        }
    }
}

/* Waits for the process to end or to stop, whichever comes first, and keeps
 * what came, as `hero_proc_await` keeps an end: the wait outside the lock
 * taking nothing (`WNOWAIT`), what it saw taken under it. A stop the child
 * went on from before it was taken is waited past, and so is a stop taken
 * before this call, which `waitid` reports no more. */
static void hero_proc_await_change(hero_proc_slot *slot) {
    for (;;) {
        siginfo_t told;

        hero_proc_enter();
        bool runs = slot->state == HERO_PROC_STATE_RUNNING;
        pid_t pid = slot->pid;
        hero_proc_leave();

        if (!runs) {
            return;
        }
        memset(&told, 0, sizeof told);
        int waited = waitid(P_PID, (id_t)pid, &told, WEXITED | WSTOPPED | WNOWAIT);
        int why = errno;

        if (waited != 0 && why == EINTR) {
            continue;
        }
        int saw = HERO_PROC_SAW_NOTHING;

        hero_proc_enter();
        if (slot->state == HERO_PROC_STATE_RUNNING) {
            if (waited == 0) {
                saw = hero_proc_look_as(slot, WUNTRACED);
            } else {
                slot->lost = (int64_t)why;
                slot->state = HERO_PROC_STATE_LOST;
            }
        }
        runs = slot->state == HERO_PROC_STATE_RUNNING;
        hero_proc_leave();

        if (!runs || saw == HERO_PROC_SAW_STOP) {
            return;
        }
        /* Seen and not yet handed, or gone on before it was taken: asked
         * again after a moment, never in a tight loop. */
        struct timespec moment = {0, 1000000};

        (void)nanosleep(&moment, NULL);
    }
}

/* Sends a running process the request to end, or the signal that ends it at
 * once. Under the lock, where the slot says its pid is still its own; a pid
 * the system no longer knows is a process that ended, and no failure. The
 * system's refusal is `*os` at `*stage`, `HERO_PROC_AT_SIGNAL`, a row of the
 * table (`hero_proc_stop` tells it); `*kind` is left. */
static void hero_proc_end(hero_proc_slot *slot, bool at_once, int64_t *kind, int64_t *os, int64_t *stage) {
    (void)kind;
    if (kill(slot->pid, at_once ? SIGKILL : SIGTERM) != 0 && errno != ESRCH) {
        *os = (int64_t)errno;
        *stage = HERO_PROC_AT_SIGNAL;
    }
}

/* The thread that waits for one process released while it ran, and gives
 * its slot back. No handle names the slot, so this is the one wait on it. */
static void *hero_proc_watching(void *at) {
    hero_proc_slot *slot = at;
    int status = 0;
    pid_t got = 0;

    hero_proc_enter();
    pid_t pid = slot->pid;
    hero_proc_leave();

    do {
        got = waitpid(pid, &status, 0);
    } while (got < 0 && errno == EINTR);

    hero_proc_enter();
    hero_proc_free(slot);
    hero_proc_leave();
    return NULL;
}

/* Starts a thread of the layer's for `slot`: detached, on a small stack, with
 * every signal but a fault's held off, so no handler of the program ever runs
 * on it (a fault's signal goes to the thread that faulted, and holding one
 * turns a fault into a hang on Darwin, as `parts/spawn.c` measured). False
 * where the system gives no thread. Under the lock, which the new thread then
 * waits for. */
static bool hero_proc_thread(void *(*run)(void *), hero_proc_slot *slot) {
    pthread_attr_t how;
    pthread_t thread;
    sigset_t held;
    sigset_t before;
    bool made = false;

    if (pthread_attr_init(&how) != 0) {
        return false;
    }
    (void)pthread_attr_setdetachstate(&how, PTHREAD_CREATE_DETACHED);
    (void)pthread_attr_setstacksize(&how, HERO_PROC_WATCH_STACK);
    (void)sigfillset(&held);
    (void)sigdelset(&held, SIGSEGV);
    (void)sigdelset(&held, SIGBUS);
    (void)sigdelset(&held, SIGILL);
    (void)sigdelset(&held, SIGTRAP);
    (void)sigdelset(&held, SIGFPE);
    (void)sigdelset(&held, SIGSYS);
    if (pthread_sigmask(SIG_BLOCK, &held, &before) == 0) {
        made = pthread_create(&thread, &how, run, slot) == 0;
        (void)pthread_sigmask(SIG_SETMASK, &before, NULL);
    }
    (void)pthread_attr_destroy(&how);
    return made;
}

/* The thread that waits for one process released while it ran. */
static bool hero_proc_watch(hero_proc_slot *slot) {
    return hero_proc_thread(hero_proc_watching, slot);
}

/* Every released process no thread waits for is looked at, and its slot
 * given back where it has ended. Under the lock. */
static void hero_proc_sweep(void) {
    for (uint32_t index = 0; index < hero_proc_table.fresh && hero_proc_table.unwatched > 0; index += 1) {
        hero_proc_slot *slot = &hero_proc_table.slots[index];

        if (slot->orphan && !slot->watched) {
            hero_proc_look(slot);
            if (slot->state != HERO_PROC_STATE_RUNNING) {
                hero_proc_table.unwatched -= 1;
                hero_proc_free(slot);
            }
        }
    }
}

/* A released slot's process let go: its slot given back where it has ended,
 * else kept as the layer's until it does, a thread waiting for it. Under the
 * lock, no call in flight. */
static void hero_proc_part(hero_proc_slot *slot) {
    if (slot->state == HERO_PROC_STATE_RUNNING) {
        hero_proc_look(slot);
    }
    if (slot->state != HERO_PROC_STATE_RUNNING) {
        hero_proc_free(slot);
        return;
    }
    slot->held = false;
    slot->closing = false;
    slot->orphan = true;
    slot->watched = true;
    if (!hero_proc_watch(slot)) {
        slot->watched = false;
        hero_proc_table.unwatched += 1;
    }
}

#endif

/* The program released the slot and no call is in flight on it: the ends of
 * its pipes the program never took are handed to the caller in `left`, to
 * close outside the lock, and its process is let go. Under the lock. */
static void hero_proc_let_go(hero_proc_slot *slot, hero_stream *left[3]) {
    for (int which = 0; which < 3; which += 1) {
        left[which] = slot->pipes[which];
        slot->pipes[which] = NULL;
    }
    hero_proc_part(slot);
}

static void hero_proc_close_all(hero_stream *const left[3]) {
    for (int which = 0; which < 3; which += 1) {
        if (left[which] != NULL) {
            (void)hero_stream_close(left[which]);
        }
    }
}

/* A slot for a process about to be started, with a new life and no handle
 * yet, so nothing finds it; NULL where every slot holds one. */
static hero_proc_slot *hero_proc_reserve(void) {
    hero_proc_slot *slot = NULL;

    hero_proc_enter();
    hero_proc_sweep();
    if (hero_proc_table.given_back != 0) {
        slot = &hero_proc_table.slots[hero_proc_table.given_back - 1];
        hero_proc_table.given_back = slot->next;
    } else if (hero_proc_table.fresh < HERO_PROC_SLOTS) {
        slot = &hero_proc_table.slots[hero_proc_table.fresh];
        hero_proc_table.fresh += 1;
    }
    if (slot != NULL) {
        slot->life += 1;
        slot->id = -1;
        slot->busy = 0;
        slot->next = 0;
        slot->pipes[0] = NULL;
        slot->pipes[1] = NULL;
        slot->pipes[2] = NULL;
        slot->code = -1;
        slot->by_signal = 0;
        slot->user_ns = -1;
        slot->system_ns = -1;
        slot->lost = 0;
        slot->stopped = 0;
        slot->state = HERO_PROC_STATE_NONE;
        slot->held = false;
        slot->closing = false;
        slot->orphan = false;
        slot->watched = false;
#if !defined(_WIN32)
        slot->belled = false;
        slot->ringing = false;
        slot->listeners = 0;
#endif
    }
    hero_proc_leave();
    return slot;
}

/* The slot `p` names, marked busy; NULL with `HERO_PROC_NOT_OPEN` where it
 * names none. */
static hero_proc_slot *hero_proc_take(hero_proc *p) {
    hero_proc_enter();
    hero_proc_slot *slot = hero_proc_find(p);

    if (slot != NULL) {
        slot->busy += 1;
    }
    hero_proc_leave();

    if (slot == NULL) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
    }
    return slot;
}

/* A call done with the slot it took, answering whether the program released
 * it meanwhile; the last call to leave a released slot gives it back. */
static bool hero_proc_done(hero_proc_slot *slot) {
    hero_stream *left[3] = {NULL, NULL, NULL};

    hero_proc_enter();
    bool closed = slot->closing;

    slot->busy -= 1;
    if (closed && slot->busy == 0) {
        hero_proc_let_go(slot, left);
    }
    hero_proc_leave();
    hero_proc_close_all(left);
    return closed;
}

/* -- what a launch is asked ----------------------------------------------- */

/* How many words `count` bytes hold, each followed by a zero byte: -1 where
 * the bytes do not end with one. No count is too many here: a start's lists
 * are as long as it needs, and the system's bound is the system's to tell
 * (defect 3271). */
static int64_t hero_proc_counted(const unsigned char *bytes, uint64_t count) {
    uint64_t words = 0;

    if (count == 0) {
        return 0;
    }
    if (bytes == NULL || bytes[count - 1] != 0) {
        return -1;
    }
    for (uint64_t at = 0; at < count; at += 1) {
        words += bytes[at] == 0 ? 1 : 0;
    }
    return (int64_t)words;
}

/* Whether a launch's arguments are ones the layer takes, the error set
 * where they are not; how many words and variables its lists hold. What
 * the layer does not take is refused `HERO_PROC_WHY_FORM`. */
static bool hero_proc_asked(const char *program, const unsigned char *arguments, uint64_t arguments_count,
                            int64_t environment_kind, const unsigned char *environment, uint64_t environment_count,
                            const char *folder, const int64_t kinds[3], uint64_t *words, uint64_t *variables) {
    int64_t found = 0;

    *words = 0;
    *variables = 0;
    if (program == NULL || program[0] == '\0' || folder == NULL ||
        (environment_kind != HERO_PROC_ENV_PARENT && environment_kind != HERO_PROC_ENV_GIVEN)) {
        hero_proc_fail_why(HERO_PROC_WHY_FORM, 0);
        return false;
    }
    for (int which = 0; which < 3; which += 1) {
        if (kinds[which] < HERO_PROC_STDIO_PARENT || kinds[which] > HERO_PROC_STDIO_STREAM) {
            hero_proc_fail_why(HERO_PROC_WHY_FORM, 0);
            return false;
        }
    }
    found = hero_proc_counted(arguments, arguments_count);
    if (found < 0) {
        hero_proc_fail_why(HERO_PROC_WHY_FORM, 0);
        return false;
    }
    *words = (uint64_t)found;
    if (environment_kind == HERO_PROC_ENV_PARENT) {
        return true;
    }
    found = hero_proc_counted(environment, environment_count);
    if (found < 0) {
        hero_proc_fail_why(HERO_PROC_WHY_FORM, 0);
        return false;
    }
    *variables = (uint64_t)found;

    /* Each is `NAME=value`: a `=` after its first byte, which Windows' own
     * entries for a drive's folder (`=C:=C:\w`) have too. */
    const char *entry = (const char *)environment;

    for (uint64_t at = 0; at < *variables; at += 1) {
        if (entry[0] == '\0' || (strchr)(entry + 1, '=') == NULL) {
            hero_proc_fail_why(HERO_PROC_WHY_FORM, 0);
            return false;
        }
        entry += strlen(entry) + 1;
    }
    return true;
}

/* -- the child's three streams -------------------------------------------- */

/* One of the child's three streams while the launch is made. */
typedef struct {
    /* What the child's stream is a copy of; NULL for none. */
    hero_stream *source;
    /* The program's end of a new pipe; NULL where it is no pipe. */
    hero_stream *kept;
    /* `source`'s descriptor, held open. */
    int64_t descriptor;
    /* `source` is the layer's own, closed once the launch is made: the null
     * device, or the child's end of a pipe. */
    bool owned;
    /* A hold stands on `source`. */
    bool held;
} hero_proc_stdio;

/* The launch is made, or failed: the hold ended, the layer's own source
 * closed, and the program's end of a pipe too where no child holds the
 * other. */
static void hero_proc_stdio_shut(hero_proc_stdio *io, bool started) {
    if (io->held) {
        (void)hero_stream_release(io->source);
    }
    if (io->owned && io->source != NULL) {
        (void)hero_stream_close(io->source);
    }
    if (!started && io->kept != NULL) {
        (void)hero_stream_close(io->kept);
    }
}

/* What the child's stream `which` is to be, readied and held; false with
 * the error set, nothing left open, where it cannot be. */
static bool hero_proc_stdio_open(hero_proc_stdio *io, int which, int64_t kind, hero_stream *given) {
    hero_stream *reader = NULL;
    hero_stream *writer = NULL;

    io->source = NULL;
    io->kept = NULL;
    io->descriptor = -1;
    io->owned = false;
    io->held = false;

    switch (kind) {
    case HERO_PROC_STDIO_PARENT:
        /* A process started without that stream hands on none. */
        io->source = hero_stream_std(which);
        if (io->source == NULL) {
            return true;
        }
        break;
    case HERO_PROC_STDIO_NOTHING:
        io->source = hero_stream_open(HERO_PROC_NOWHERE, HERO_STREAM_ACCESS_READ_WRITE, 0);
        if (io->source == NULL) {
            hero_proc_fail_as_stream();
            return false;
        }
        io->owned = true;
        break;
    case HERO_PROC_STDIO_PIPE:
        if (hero_stream_pipe(&reader, &writer) != 0) {
            hero_proc_fail_as_stream();
            return false;
        }
        io->source = which == HERO_PROC_INPUT ? reader : writer;
        io->kept = which == HERO_PROC_INPUT ? writer : reader;
        io->owned = true;
        break;
    default:
        io->source = given;
        break;
    }
    /* Shared from here with the child, whatever the stream is: on Darwin
     * that takes off the mark that would keep the child's writes into a
     * reader that has gone from raising SIGPIPE (`hero_stream.h`). */
    io->descriptor = hero_stream_hold_shared(io->source);
    if (io->descriptor == -1) {
        hero_proc_fail_as_stream();
        hero_proc_stdio_shut(io, false);
        return false;
    }
    io->held = true;
    return true;
}

/* All three, in order; false with the error set and none left open. */
static bool hero_proc_stdio_open_all(hero_proc_stdio io[3], const int64_t kinds[3], hero_stream *const given[3]) {
    for (int which = 0; which < 3; which += 1) {
        if (!hero_proc_stdio_open(&io[which], which, kinds[which], given[which])) {
            for (int earlier = 0; earlier < which; earlier += 1) {
                hero_proc_stdio_shut(&io[earlier], false);
            }
            return false;
        }
    }
    return true;
}

static void hero_proc_stdio_shut_all(hero_proc_stdio io[3], bool started) {
    for (int which = 0; which < 3; which += 1) {
        hero_proc_stdio_shut(&io[which], started);
    }
}

#if defined(_WIN32)

/* -- the launch, Windows --------------------------------------------------- */

static bool hero_proc_put(char *out, size_t room, size_t *at, char byte) {
    if (*at + 1 >= room) {
        return false;
    }
    out[*at] = byte;
    *at += 1;
    return true;
}

static bool hero_proc_put_slashes(char *out, size_t room, size_t *at, size_t count) {
    for (size_t k = 0; k < count; k += 1) {
        if (!hero_proc_put(out, room, at, '\\')) {
            return false;
        }
    }
    return true;
}

/* One word written so that the C runtime and `CommandLineToArgvW` read it
 * back as it was: bare where it holds no blank and no quote; else inside
 * quotes, a quote written `\"`, and every backslash that stands before a
 * quote, the closing one included, written twice, since those two readers
 * take backslashes as themselves except before a quote, where each pair is
 * one. False where the line has no room. */
static bool hero_proc_quote(const char *word, char *out, size_t room, size_t *at) {
    bool bare = word[0] != '\0';
    size_t slashes = 0;

    for (const char *c = word; *c != '\0' && bare; c += 1) {
        bare = !(*c == ' ' || *c == '\t' || *c == '\n' || *c == '\v' || *c == '"');
    }
    if (bare) {
        for (const char *c = word; *c != '\0'; c += 1) {
            if (!hero_proc_put(out, room, at, *c)) {
                return false;
            }
        }
        return true;
    }
    if (!hero_proc_put(out, room, at, '"')) {
        return false;
    }
    for (const char *c = word; *c != '\0'; c += 1) {
        if (*c == '\\') {
            slashes += 1;
            continue;
        }
        if (*c == '"') {
            if (!hero_proc_put_slashes(out, room, at, slashes * 2 + 1)) {
                return false;
            }
        } else if (!hero_proc_put_slashes(out, room, at, slashes)) {
            return false;
        }
        if (!hero_proc_put(out, room, at, *c)) {
            return false;
        }
        slashes = 0;
    }
    return hero_proc_put_slashes(out, room, at, slashes * 2) && hero_proc_put(out, room, at, '"');
}

/* Whether `program` names a batch file: `.bat` or `.cmd`, in any case, past
 * the dots and blanks Windows drops from a name's end. `cmd.exe` runs one,
 * and reads its line by rules of its own, under which an argument can end
 * the line and begin another command; so the layer starts none. */
static bool hero_proc_is_batch(const char *program) {
    size_t n = strlen(program);

    while (n > 0 && (program[n - 1] == ' ' || program[n - 1] == '.')) {
        n -= 1;
    }
    if (n < 4 || program[n - 4] != '.') {
        return false;
    }
    char a = (char)(program[n - 3] | 0x20);
    char b = (char)(program[n - 2] | 0x20);
    char c = (char)(program[n - 1] | 0x20);

    return (a == 'b' && b == 'a' && c == 't') || (a == 'c' && b == 'm' && c == 'd');
}

/* Text the system would not take as UTF-16: no room for it, the reason
 * `short_why`, or not UTF-8, `HERO_PROC_WHY_TEXT`. */
static void hero_proc_fail_text(int64_t short_why) {
    DWORD why = GetLastError();

    hero_proc_fail_why(why == ERROR_INSUFFICIENT_BUFFER ? short_why : HERO_PROC_WHY_TEXT, (int64_t)why);
}

/* How long a variable's name is: up to the first `=` after its first unit. */
static size_t hero_proc_name_units(const wchar_t *entry) {
    const wchar_t *equals = (wcschr)(entry + 1, L'=');

    return equals != NULL ? (size_t)(equals - entry) : wcslen(entry);
}

/* For `qsort`: by name as Windows compares names, ordinally and without
 * case, the order a block must be in; two of one name by their whole text. */
static int hero_proc_variable_order(const void *x, const void *y) {
    const wchar_t *a = *(const wchar_t *const *)x;
    const wchar_t *b = *(const wchar_t *const *)y;
    int by_name = CompareStringOrdinal(a, (int)hero_proc_name_units(a), b, (int)hero_proc_name_units(b), TRUE) - CSTR_EQUAL;

    return by_name != 0 ? by_name : wcscmp(a, b);
}

/* The given variables as the block `CreateProcessW` takes, into `*made`:
 * UTF-16, sorted, each ended by a zero and the block by one more, as long as
 * the variables need (defect 3271: until then at most 32,768 units and 4,096
 * variables, room on the calling thread's stack, where Windows sets a block
 * no bound since Vista). The caller gives `*made` back with
 * `hero_layer_free`. False with the error set and nothing held. */
static bool hero_proc_block(const unsigned char *environment, uint64_t count, uint64_t variables, wchar_t **made) {
    size_t held = 0;
    size_t put = 0;
    int units = 0;

    *made = NULL;
    if (count > (uint64_t)INT_MAX) {
        hero_proc_facts[HERO_PROC_FACT_BYTES] = (int64_t)count;
        hero_proc_fail_why(HERO_PROC_WHY_BLOCK, 0);
        return false;
    }
    /* Asked for its length first. The count is given, so every zero byte is
     * converted too and the units end with the last entry's zero. */
    if (count > 0) {
        units = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)environment, (int)count, NULL, 0);
        if (units <= 0) {
            hero_proc_fail_text(HERO_PROC_WHY_BLOCK);
            return false;
        }
    }
    /* Each zeroed, so the block's last two units are zeros already: an
     * empty block is those two alone. */
    wchar_t *scratch = hero_layer_alloc_zero((size_t)units + 1, sizeof(wchar_t));
    const wchar_t **entries = hero_layer_alloc_zero((size_t)variables + 1, sizeof(const wchar_t *));
    wchar_t *block = hero_layer_alloc_zero((size_t)units + 2, sizeof(wchar_t));

    if (scratch == NULL || entries == NULL || block == NULL) {
        hero_layer_free(scratch);
        hero_layer_free((void *)entries);
        hero_layer_free(block);
        hero_proc_fail_why(HERO_PROC_WHY_VARIABLES, 0);
        return false;
    }
    if (units > 0 &&
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)environment, (int)count, scratch, units) !=
            units) {
        hero_proc_fail_text(HERO_PROC_WHY_BLOCK);
        hero_layer_free(scratch);
        hero_layer_free((void *)entries);
        hero_layer_free(block);
        return false;
    }
    for (size_t at = 0; at < (size_t)units && held < variables; at += wcslen(scratch + at) + 1) {
        entries[held] = scratch + at;
        held += 1;
    }
    qsort((void *)entries, held, sizeof entries[0], hero_proc_variable_order);
    for (size_t k = 0; k < held; k += 1) {
        size_t length = wcslen(entries[k]) + 1;

        memcpy(block + put, entries[k], length * sizeof block[0]);
        put += length;
    }
    block[put] = 0;
    hero_layer_free(scratch);
    hero_layer_free((void *)entries);
    *made = block;
    return true;
}

/* `path`, UTF-8, wide and otherwise as it is written, in a block the caller
 * gives back; NULL, the last error saying why. */
static wchar_t *hero_proc_path(const char *path) {
    int units = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, NULL, 0);
    wchar_t *out = units <= 0 ? NULL : hero_layer_alloc((size_t)units * sizeof *out);

    if (out == NULL) {
        if (units > 0) {
            SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        }
        return NULL;
    }
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, out, units) != units) {
        hero_layer_free(out);
        return NULL;
    }
    return out;
}

/* What stands at `path`, however deep (`hero_layer_path.h`; defect 3518);
 * INVALID_FILE_ATTRIBUTES, the last error saying why. */
static DWORD hero_proc_attributes(const wchar_t *path) {
    wchar_t *reached = hero_path_reached(path);
    DWORD is = reached == NULL ? INVALID_FILE_ATTRIBUTES : GetFileAttributesW(reached);
    DWORD code = GetLastError();

    hero_layer_free(reached);
    SetLastError(code);
    return is;
}

/* Whether `program` is a path, a `\` or a `/` in it, that names a folder:
 * `CreateProcessW` answers `ERROR_ACCESS_DENIED` for one as for a file this
 * user may not run, so the start asks (defect 3088). A name is searched by
 * the system, which tries `.exe`, and is never asked. The path is read from
 * this process's folder, as `CreateProcessW` reads the program's. */
static bool hero_proc_names_folder(const char *program) {
    if ((strchr)(program, '\\') == NULL && (strchr)(program, '/') == NULL) {
        return false;
    }
    wchar_t *path = hero_proc_path(program);
    DWORD is = path == NULL ? INVALID_FILE_ATTRIBUTES : hero_proc_attributes(path);

    hero_layer_free(path);
    return is != INVALID_FILE_ATTRIBUTES && (is & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

/* The program named beside the line where the line alone would not find it, a
 * path past 259 units (`hero_path_program`); NULL otherwise. The line keeps
 * its first word as it was given. */
static wchar_t *hero_proc_named(const char *program) {
    wchar_t *path = hero_proc_path(program);
    wchar_t *named = path == NULL ? NULL : hero_path_program(path);

    hero_layer_free(path);
    return named;
}

/* What a start holds of the heap while it is made (defect 3271): the line's
 * bytes and its units, as long as Windows' line, the block of variables, the
 * program where it is named beside the line, and the folder,
 * each NULL until taken and given back by `hero_proc_launch` whatever the
 * start answered. Until that day the first two stood on the calling thread's
 * stack, 160 KiB of it. */
typedef struct {
    char *line_bytes;
    wchar_t *line;
    wchar_t *block;
    wchar_t *named;
    wchar_t *folder;
} hero_proc_held;

/* `hero_proc_launch` with the line's room taken. */
static bool hero_proc_launch_held(hero_proc_held *held, hero_proc_slot *slot, const char *program,
                                  const unsigned char *arguments, uint64_t words, bool given_environment,
                                  const unsigned char *environment, uint64_t environment_count, uint64_t variables,
                                  const char *folder, const int64_t kinds[3], hero_stream *const given[3]) {
    char *line_bytes = held->line_bytes;
    wchar_t *line = held->line;
    union {
        void *aligned;
        unsigned char bytes[HERO_PROC_ATTRIBUTE_BYTES];
    } room;
    hero_proc_stdio io[3];
    HANDLE give[3] = {NULL, NULL, NULL};
    HANDLE listed[3] = {NULL, NULL, NULL};
    DWORD count = 0;
    DWORD failed = 0;
    DWORD flags = CREATE_UNICODE_ENVIRONMENT;
    LPPROC_THREAD_ATTRIBUTE_LIST attributes = NULL;
    STARTUPINFOEXW startup;
    PROCESS_INFORMATION made;
    const wchar_t *where = NULL;
    const char *word = (const char *)arguments;
    size_t at = 0;

    if (hero_proc_is_batch(program)) {
        hero_proc_fail_why(HERO_PROC_WHY_BATCH, 0);
        return false;
    }

    /* The line: the program's name first, as every word. No application
     * name is handed beside it, so the system's own search runs and tries
     * `.exe`, but for a path too long for that search (`hero_proc_named`). */
    bool fits = hero_proc_quote(program, line_bytes, HERO_PROC_LINE_BYTES, &at);

    for (uint64_t k = 0; k < words && fits; k += 1) {
        fits = hero_proc_put(line_bytes, HERO_PROC_LINE_BYTES, &at, ' ') &&
               hero_proc_quote(word, line_bytes, HERO_PROC_LINE_BYTES, &at);
        word += strlen(word) + 1;
    }
    if (!fits) {
        hero_proc_fail_why(HERO_PROC_WHY_LINE, 0);
        return false;
    }
    int units = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, line_bytes, (int)at, line, HERO_PROC_LINE_UNITS - 1);

    if (units <= 0) {
        hero_proc_fail_text(HERO_PROC_WHY_LINE);
        return false;
    }
    line[units] = 0;

    /* The folder, asked here whether it is one, so its refusal is never
     * read as a missing program's. */
    if (folder[0] != '\0') {
        held->folder = hero_proc_path(folder);
        if (held->folder == NULL) {
            DWORD code = GetLastError();

            hero_proc_fail_why(code == ERROR_NOT_ENOUGH_MEMORY ? HERO_PROC_WHY_NO_MEMORY : HERO_PROC_WHY_TEXT,
                               (int64_t)code);
            return false;
        }
        DWORD is = hero_proc_attributes(held->folder);

        if (is == INVALID_FILE_ATTRIBUTES) {
            hero_proc_failed_at(HERO_PROC_AT_FOLDER, (int64_t)GetLastError());
            return false;
        }
        if ((is & FILE_ATTRIBUTE_DIRECTORY) == 0) {
            hero_proc_fail_why(HERO_PROC_WHY_FOLDER_FILE, (int64_t)ERROR_DIRECTORY);
            return false;
        }
        /* Asked once it is known to stand: Windows answers `ERROR_DIRECTORY`
         * for one past its limit, which would say it is no folder. */
        if (hero_path_whole(held->folder) > HERO_PATH_FOLDER_MOST) {
            hero_proc_fail_why(HERO_PROC_WHY_FOLDER_LONG, (int64_t)ERROR_FILENAME_EXCED_RANGE);
            return false;
        }
        where = held->folder;
    }
    held->named = hero_proc_named(program);
    if (given_environment && !hero_proc_block(environment, environment_count, variables, &held->block)) {
        return false;
    }
    if (!hero_proc_stdio_open_all(io, kinds, given)) {
        return false;
    }

    /* An inheritable copy of each stream's handle, which the child's list
     * names and this process closes after the launch. */
    for (int which = 0; which < 3 && failed == 0; which += 1) {
        if (!io[which].held) {
            continue;
        }
        if (!DuplicateHandle(GetCurrentProcess(), (HANDLE)(intptr_t)io[which].descriptor, GetCurrentProcess(),
                             &give[which], 0, TRUE, DUPLICATE_SAME_ACCESS)) {
            failed = GetLastError();
            give[which] = NULL;
        } else {
            listed[count] = give[which];
            count += 1;
        }
    }

    memset(&startup, 0, sizeof startup);
    memset(&made, 0, sizeof made);
    startup.StartupInfo.cb = sizeof startup.StartupInfo;
    if (failed == 0 && count > 0) {
        SIZE_T size = 0;

        /* Asked for its size first, which fails by design and sets it. */
        (void)InitializeProcThreadAttributeList(NULL, 1, 0, &size);
        if (size == 0 || size > sizeof room.bytes) {
            failed = ERROR_INSUFFICIENT_BUFFER;
        } else if (!InitializeProcThreadAttributeList((LPPROC_THREAD_ATTRIBUTE_LIST)room.bytes, 1, 0, &size)) {
            failed = GetLastError();
        } else {
            attributes = (LPPROC_THREAD_ATTRIBUTE_LIST)room.bytes;
            if (!UpdateProcThreadAttribute(attributes, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, listed,
                                           count * sizeof listed[0], NULL, NULL)) {
                failed = GetLastError();
            }
        }
        startup.StartupInfo.cb = sizeof startup;
        startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
        startup.StartupInfo.hStdInput = give[0];
        startup.StartupInfo.hStdOutput = give[1];
        startup.StartupInfo.hStdError = give[2];
        startup.lpAttributeList = attributes;
        flags |= EXTENDED_STARTUPINFO_PRESENT;
    }
    /* With no stream to hand on the child inherits no handle at all. Read
     * on the very next line: every call below may reset the last error. */
    if (failed == 0 && !CreateProcessW(held->named, line, NULL, NULL, count > 0 ? TRUE : FALSE, flags,
                                       given_environment ? held->block : NULL, where, &startup.StartupInfo,
                                       &made)) {
        failed = GetLastError();
    }
    if (attributes != NULL) {
        DeleteProcThreadAttributeList(attributes);
    }
    for (int which = 0; which < 3; which += 1) {
        if (give[which] != NULL) {
            (void)CloseHandle(give[which]);
        }
    }
    hero_proc_stdio_shut_all(io, failed == 0);
    if (failed != 0) {
        if (failed == ERROR_ACCESS_DENIED && hero_proc_names_folder(program)) {
            hero_proc_fail_why(HERO_PROC_WHY_IS_FOLDER, (int64_t)failed);
            return false;
        }
        hero_proc_failed_at(HERO_PROC_AT_START, (int64_t)failed);
        return false;
    }
    (void)CloseHandle(made.hThread);
    slot->process = made.hProcess;
    slot->id = (int64_t)made.dwProcessId;
    for (int which = 0; which < 3; which += 1) {
        slot->pipes[which] = io[which].kept;
    }
    return true;
}

/* Starts the program in `slot`'s name: true with the slot's process, id and
 * pipes set, or false with the error set and nothing started or left open.
 * Room for the line this process has no memory for is
 * `HERO_PROC_WHY_ARGUMENTS`, and for the block `HERO_PROC_WHY_VARIABLES`. */
static bool hero_proc_launch(hero_proc_slot *slot, const char *program, const unsigned char *arguments,
                             uint64_t words, bool given_environment, const unsigned char *environment,
                             uint64_t environment_count, uint64_t variables, const char *folder,
                             const int64_t kinds[3], hero_stream *const given[3], int64_t group) {
    /* Always the parent's: the start refused every other kind before. */
    (void)group;
    hero_proc_held held = {NULL, NULL, NULL, NULL, NULL};
    bool started = false;

    /* What a line or a block it cannot hold is told by. */
    hero_proc_facts[HERO_PROC_FACT_ARGUMENTS] = (int64_t)words;
    hero_proc_facts[HERO_PROC_FACT_VARIABLES] = (int64_t)variables;
    held.line_bytes = hero_layer_alloc(HERO_PROC_LINE_BYTES);
    held.line = hero_layer_alloc_zero(HERO_PROC_LINE_UNITS, sizeof(wchar_t));
    if (held.line_bytes == NULL || held.line == NULL) {
        hero_proc_fail_why(HERO_PROC_WHY_ARGUMENTS, 0);
    } else {
        started = hero_proc_launch_held(&held, slot, program, arguments, words, given_environment, environment,
                                        environment_count, variables, folder, kinds, given);
    }
    hero_layer_free(held.line_bytes);
    hero_layer_free(held.line);
    hero_layer_free(held.block);
    hero_layer_free(held.named);
    hero_layer_free(held.folder);
    return started;
}

#else

/* -- the launch, POSIX ----------------------------------------------------- */

/* The start of each word of a list, in order, into `out`. */
static void hero_proc_point(char **out, const unsigned char *bytes, uint64_t words) {
    /* The system's calls take the words as `char *` and write none. */
    char *word = (char *)(uintptr_t)bytes;

    for (uint64_t at = 0; at < words; at += 1) {
        out[at] = word;
        word += strlen(word) + 1;
    }
}

/* Whether the folder is one the child can start in, asked before any child
 * exists, so its refusal is never read as a missing program's. */
static bool hero_proc_folder_ok(const char *folder) {
    struct stat is;

    if (stat(folder, &is) != 0) {
        hero_proc_failed_at(HERO_PROC_AT_FOLDER, (int64_t)errno);
        return false;
    }
    if (!S_ISDIR(is.st_mode)) {
        hero_proc_fail_why(HERO_PROC_WHY_FOLDER_FILE, (int64_t)ENOTDIR);
        return false;
    }
    if (faccessat(AT_FDCWD, folder, X_OK, AT_EACCESS) != 0) {
        hero_proc_failed_at(HERO_PROC_AT_FOLDER, (int64_t)errno);
        return false;
    }
    return true;
}

/* Whether this user may run the file at `path`; `errno` says why not. */
static bool hero_proc_runs(const char *path) {
    return faccessat(AT_FDCWD, path, X_OK, AT_EACCESS) == 0;
}

/* glibc names `statvfs`'s mark of a mount that runs nothing only under
 * `_GNU_SOURCE`, which a member cannot define before its own header; its
 * value there is 8, musl's is 8, and both are the kernel's `MS_NOEXEC`
 * (statvfs(3)). */
#if defined(__linux__) && !defined(ST_NOEXEC)
#define HERO_PROC_ST_NOEXEC 8
#elif defined(__linux__)
#define HERO_PROC_ST_NOEXEC ST_NOEXEC
#endif

/* Whether the file at `path` stands on a mount that runs nothing: Darwin's
 * `statfs` `MNT_NOEXEC`, Linux's `statvfs` `ST_NOEXEC`; false where the
 * system says neither, and on any other. Asked again where a signal
 * interrupts it, which statvfs(3) lists (defect 3116). */
static bool hero_proc_on_noexec(const char *path) {
#if defined(__APPLE__)
    struct statfs on;
    int asked;

    do {
        asked = statfs(path, &on);
    } while (asked != 0 && errno == EINTR);
    return asked == 0 && (on.f_flags & MNT_NOEXEC) != 0;
#elif defined(__linux__)
    struct statvfs on;
    int asked;

    do {
        asked = statvfs(path, &on);
    } while (asked != 0 && errno == EINTR);
    return asked == 0 && (on.f_flag & HERO_PROC_ST_NOEXEC) != 0;
#else
    (void)path;
    return false;
#endif
}

/* **WHY THIS USER MAY NOT RUN THE ORDINARY FILE AT `path`**, whose `stat` is
 * `is`, asked in this order: no mark runs it (`HERO_PROC_WHY_NOT_RUNNABLE`),
 * it stands on a mount that runs nothing (`HERO_PROC_WHY_NO_EXEC_MOUNT`),
 * `faccessat` refuses it all the same (`HERO_PROC_WHY_NOT_RUNNABLE`, an
 * access list's refusal or the marks of another user); 0 where it may. The
 * mount before `faccessat`, since Linux's `faccessat(X_OK)` refuses a file
 * on a noexec mount as it refuses one of no mark: measured in the Linux
 * arm64 image on 2026-12-04, a script of mode 755 on its `/dev/shm`, which
 * the search told *not this user's to run* until the walk of the table
 * found it (lane b41-proctable). */
static int64_t hero_proc_unrunnable(const char *path, const struct stat *is) {
    if ((is->st_mode & (S_IXUSR | S_IXGRP | S_IXOTH)) == 0) {
        return HERO_PROC_WHY_NOT_RUNNABLE;
    }
    if (hero_proc_on_noexec(path)) {
        return HERO_PROC_WHY_NO_EXEC_MOUNT;
    }
    return hero_proc_runs(path) ? 0 : HERO_PROC_WHY_NOT_RUNNABLE;
}

/* The path the child's `execve` is handed, in `out`: `program` itself where
 * it holds a `/`, else the first file of that name a folder of this
 * process's `PATH` holds that this user may run. Written whole where
 * `whole`, since the child then reads it from another folder. False with
 * the reason set: `HERO_PROC_WHY_NO_PROGRAM` where nothing of that name is
 * there, `HERO_PROC_WHY_PATH_DENIED` where one is and may not be run, the
 * search's row of `faccessat`'s number for a path, and a path longer than
 * the system takes, as written or made whole, `HERO_PROC_WHY_PATH_ROOM` and
 * `HERO_PROC_WHY_WHOLE_ROOM`, `HERO_PROC_INVALID` (defect 3090: until then
 * `HERO_PROC_LIMIT`, *no process or descriptor left*; and a whole path past
 * PATH_MAX was handed to the system, whose ENAMETOOLONG then read as no
 * file there). */
static bool hero_proc_resolve(const char *program, bool whole, char *out, size_t room) {
    char found[HERO_PROC_PATH_ROOM];
    char refused_at[HERO_PROC_PATH_ROOM];
    int64_t refused_why = 0;
    size_t name = strlen(program);

    if ((strchr)(program, '/') != NULL) {
        if (name >= sizeof found) {
            hero_proc_fail_why(HERO_PROC_WHY_PATH_ROOM, (int64_t)ENAMETOOLONG);
            hero_proc_facts[HERO_PROC_FACT_LENGTH] = (int64_t)name;
            return false;
        }
        if (!hero_proc_runs(program)) {
            int failed = errno;
            struct stat is;

            /* A file there that this user may not run is told by the file
             * (`hero_proc_unrunnable`): its mount among them, which Linux's
             * `faccessat` answers EACCES for as for a mark. And a folder this
             * user may not search is a folder (defect 3088), as the start
             * tells one it may. */
            if (failed == EACCES && stat(program, &is) == 0 && S_ISDIR(is.st_mode)) {
                hero_proc_fail_why(HERO_PROC_WHY_IS_FOLDER, (int64_t)failed);
                return false;
            }
            if (failed == EACCES && stat(program, &is) == 0 && S_ISREG(is.st_mode) &&
                hero_proc_unrunnable(program, &is) == HERO_PROC_WHY_NO_EXEC_MOUNT) {
                hero_proc_fail_why(HERO_PROC_WHY_NO_EXEC_MOUNT, (int64_t)failed);
                return false;
            }
            hero_proc_failed_at(HERO_PROC_AT_SEARCH, (int64_t)failed);
            return false;
        }
        memcpy(found, program, name + 1);
    } else {
        const char *list = getenv("PATH");
        bool have = false;
        bool refused = false;

        if (list == NULL) {
            list = "/usr/bin:/bin";
        }
        for (const char *entry = list; !have;) {
            const char *end = (strchr)(entry, ':');
            size_t length = end != NULL ? (size_t)(end - entry) : strlen(entry);
            const char *folder = length > 0 ? entry : ".";
            size_t folder_length = length > 0 ? length : 1;

            if (folder_length + 1 + name < sizeof found) {
                struct stat is;

                memcpy(found, folder, folder_length);
                found[folder_length] = '/';
                memcpy(found + folder_length + 1, program, name + 1);
                if (stat(found, &is) == 0 && S_ISREG(is.st_mode)) {
                    /* The marks too: to the superuser `X_OK` may be granted
                     * on a file nobody may run. The first file refused is
                     * kept, and why. */
                    int64_t why = hero_proc_unrunnable(found, &is);

                    if (why == 0) {
                        have = true;
                    } else if (!refused) {
                        refused = true;
                        refused_why = why;
                        memcpy(refused_at, found, strlen(found) + 1);
                    }
                }
            }
            if (end == NULL) {
                break;
            }
            entry = end + 1;
        }
        if (!have && refused && refused_why == HERO_PROC_WHY_NO_EXEC_MOUNT) {
            size_t length = strlen(refused_at);

            hero_proc_fail_why(HERO_PROC_WHY_NO_EXEC_MOUNT, (int64_t)EACCES);
            memcpy(hero_proc_found, refused_at, length);
            hero_proc_found_length = length;
            return false;
        }
        if (!have) {
            hero_proc_fail_why(refused ? HERO_PROC_WHY_PATH_DENIED : HERO_PROC_WHY_NO_PROGRAM,
                               refused ? (int64_t)EACCES : (int64_t)ENOENT);
            return false;
        }
    }

    size_t length = strlen(found);

    if (whole && found[0] != '/') {
        if (getcwd(out, room) == NULL) {
            hero_proc_fail_why(HERO_PROC_WHY_HERE_UNREAD, (int64_t)errno);
            return false;
        }
        size_t here = strlen(out);

        /* The system takes a path of fewer than PATH_MAX bytes with its
         * zero; a longer one it answers ENAMETOOLONG, which the start would
         * read as no file there. */
        if (here + 1 + length >= HERO_PROC_PATH_ROOM) {
            hero_proc_fail_why(HERO_PROC_WHY_WHOLE_ROOM, (int64_t)ENAMETOOLONG);
            hero_proc_facts[HERO_PROC_FACT_LENGTH] = (int64_t)(here + 1 + length);
            return false;
        }
        out[here] = '/';
        memcpy(out + here + 1, found, length + 1);
        return true;
    }
    if (length >= room) {
        hero_proc_fail_why(HERO_PROC_WHY_PATH_ROOM, (int64_t)ENAMETOOLONG);
        hero_proc_facts[HERO_PROC_FACT_LENGTH] = (int64_t)length;
        return false;
    }
    memcpy(out, found, length + 1);
    return true;
}

/* **WHETHER `execve`'S ANSWER CAN BE OF A PATH THE FILE NAMES TO START IT**,
 * a script's `#!` program or a program's loader, as well as of the file's own
 * (defect 3089, 2026-12-04): `ENOENT` and `ENOTDIR` (defect 3075); `ELOOP`,
 * that path's links looping, or on Linux scripts nested past the interpreters
 * it follows (40 for a fifth, measured in the Linux arm64 image); and
 * `ENAMETOOLONG`, a name in that path past what the system takes (63 on this
 * Mac for a `#!` line naming a folder of 300 bytes). The last two were told as
 * the system's own until then, `HERO_PROC_LIMIT`, *no process or descriptor
 * left*, and `HERO_PROC_OTHER`; `E2BIG`, `EMFILE` and the rest of their kind
 * stay `HERO_PROC_LIMIT`. */
static bool hero_proc_unreached(int failed) {
    return failed == ENOENT || failed == ENOTDIR || failed == ELOOP || failed == ENAMETOOLONG;
}

/* **A START THE SYSTEM ANSWERED WITH A PATH IT COULD NOT FOLLOW IS NO MISSING
 * PROGRAM WHERE ITS FILE IS THERE** (defect 3075, 2026-12-04; every reason of
 * `hero_proc_unreached` since defect 3089). POSIX's `execve`
 * answers `ENOENT` for a file whose interpreter is not there, a script's `#!`
 * program or an ELF program's loader, exactly as for no file (Linux's
 * execve(2): "The file pathname or a script or ELF interpreter does not
 * exist"), and `ENOTDIR` where the interpreter's path runs through a file:
 * measured on this Mac, a script of mode 755 opening `#!/nonexistent/...`
 * answers 2 and one opening `#!/etc/hosts/sh` 20. The search found `path` a
 * moment before, and where `stat` finds it there still the start is told
 * the start's row of the number, `HERO_PROC_WHY_NEEDS_*`, kind
 * `HERO_PROC_NO_INTERPRETER`; Rebel's `not_found` said *nothing that runs is
 * at* it until then. A spawn that sets the child's folder answers `ENOENT`
 * for a folder gone since it was asked as well, so the folder is asked again
 * first, its failure the folder's (`hero_proc_folder_ok` sets it); and `stat`
 * follows a link, so a link to nothing is no file. `failed` is the system's
 * answer, kept as its number. A file `stat` no longer finds, gone since the
 * search or its own path past following, is told by the search's row of
 * `stat`'s own answer, as if the search had not found it. */
static void hero_proc_fail_absent(const char *path, const char *where, int failed) {
    struct stat is;

    if (where != NULL && !hero_proc_folder_ok(where)) {
        return;
    }
    if (stat(path, &is) != 0) {
        hero_proc_failed_at(HERO_PROC_AT_SEARCH, (int64_t)errno);
        return;
    }
    hero_proc_failed_at(HERO_PROC_AT_START, (int64_t)failed);
}

/* What a file's first bytes say of it as a script. */
typedef struct {
    /* The first bytes could be read. */
    bool read;
    /* They open with `#!`. */
    bool script;
    /* Its first line ends within the bytes read, or the file ends there. */
    bool ended;
    /* The first line's bytes, its line end not counted. */
    size_t line;
    /* The interpreter the line names, as it writes it, and its length. */
    char interpreter[HERO_PROC_LINE_READ + 1];
    size_t length;
} hero_proc_bang;

/* The first `HERO_PROC_LINE_READ` bytes of the file at `path`, read as
 * `execve` reads a script's first line: `#!`, blanks, the interpreter up to
 * a blank or the line's end. The file is an ordinary one (`stat` said so),
 * opened not to wait and to give no terminal. */
static void hero_proc_bang_of(const char *path, hero_proc_bang *bang) {
    char bytes[HERO_PROC_LINE_READ];
    size_t got = 0;
    int fd = open(path, O_RDONLY | O_CLOEXEC | O_NOCTTY | O_NONBLOCK);

    memset(bang, 0, sizeof *bang);
    if (fd < 0) {
        return;
    }
    while (got < sizeof bytes) {
        ssize_t n = read(fd, bytes + got, sizeof bytes - got);

        if (n > 0) {
            got += (size_t)n;
        } else if (n == 0 || errno != EINTR) {
            break;
        }
    }
    (void)close(fd);
    bang->read = true;
    if (got < 2 || bytes[0] != '#' || bytes[1] != '!') {
        return;
    }
    bang->script = true;
    const char *end = (memchr)(bytes, '\n', got);

    bang->ended = end != NULL || got < sizeof bytes;
    bang->line = end != NULL ? (size_t)(end - bytes) : got;
    size_t at = 2;

    while (at < bang->line && (bytes[at] == ' ' || bytes[at] == '\t')) {
        at += 1;
    }
    while (at < bang->line && bytes[at] != ' ' && bytes[at] != '\t' && bytes[at] != '\0') {
        bang->interpreter[bang->length] = bytes[at];
        bang->length += 1;
        at += 1;
    }
    bang->interpreter[bang->length] = '\0';
}

/* The interpreter `bang` names as the child's `execve` reads it: a relative
 * one in the child's folder `where`, written into `out`; false where it does
 * not fit. */
static bool hero_proc_bang_path(const hero_proc_bang *bang, const char *where, char *out, size_t room) {
    size_t before = where != NULL && bang->interpreter[0] != '/' ? strlen(where) + 1 : 0;

    if (before + bang->length >= room) {
        return false;
    }
    if (before > 0) {
        memcpy(out, where, before - 1);
        out[before - 1] = '/';
    }
    memcpy(out + before, bang->interpreter, bang->length + 1);
    return true;
}

/* The failure of the reason `why`, the system's `failed`, that names the
 * interpreter `bang` writes. */
static void hero_proc_fail_naming(int64_t why, int failed, const hero_proc_bang *bang) {
    hero_proc_fail_why(why, (int64_t)failed);
    memcpy(hero_proc_interpreter, bang->interpreter, bang->length + 1);
    hero_proc_facts[HERO_PROC_FACT_LINE] = (int64_t)bang->line;
}

/* **`EACCES` OF A FILE THE SEARCH FOUND RUNNABLE IS TOLD BY THE FILE**
 * (defect 3092, 2026-12-04): until then *the system will not run* the file,
 * a script of mode 755 whose `#!` line names a file of mode 644 or a folder
 * among them, never the interpreter. The file is asked again: a folder (a
 * path's `faccessat(X_OK)` grants a folder's search), no ordinary file, its
 * mode no longer runnable, a mount that runs nothing; then the interpreter
 * its `#!` line names, by the same questions; and where none answers, the
 * plain row, which says what can be left. Measured on this Mac and in the
 * Linux arm64 image, every shape EACCES: the interpreter of mode 644 or a
 * folder, the program a folder or a fifo, and on Linux a script on, or
 * naming an interpreter on, the noexec `/dev/shm`. The folder is asked again
 * first, as `hero_proc_fail_absent` asks it. */
static void hero_proc_fail_denied(const char *path, const char *where, int failed) {
    struct stat is;
    hero_proc_bang bang;
    char interpreter[2 * HERO_PROC_PATH_ROOM];

    if (where != NULL && !hero_proc_folder_ok(where)) {
        return;
    }
    if (stat(path, &is) != 0) {
        hero_proc_failed_at(HERO_PROC_AT_SEARCH, (int64_t)errno);
        return;
    }
    if (S_ISDIR(is.st_mode)) {
        hero_proc_fail_why(HERO_PROC_WHY_IS_FOLDER, (int64_t)failed);
        return;
    }
    if (!S_ISREG(is.st_mode)) {
        hero_proc_fail_why(HERO_PROC_WHY_NOT_A_FILE, (int64_t)failed);
        return;
    }
    int64_t refused = hero_proc_unrunnable(path, &is);

    if (refused != 0) {
        hero_proc_fail_why(refused, (int64_t)failed);
        return;
    }
    hero_proc_bang_of(path, &bang);
    if (bang.script && bang.ended && bang.length > 0 &&
        hero_proc_bang_path(&bang, where, interpreter, sizeof interpreter) && stat(interpreter, &is) == 0) {
        if (S_ISDIR(is.st_mode)) {
            hero_proc_fail_naming(HERO_PROC_WHY_INTERPRETER_FOLDER, failed, &bang);
            return;
        }
        if (!S_ISREG(is.st_mode)) {
            hero_proc_fail_naming(HERO_PROC_WHY_INTERPRETER_NOT_A_FILE, failed, &bang);
            return;
        }
        int64_t refused = hero_proc_unrunnable(interpreter, &is);

        if (refused != 0) {
            hero_proc_fail_naming(refused == HERO_PROC_WHY_NO_EXEC_MOUNT ? HERO_PROC_WHY_INTERPRETER_NO_EXEC
                                                                         : HERO_PROC_WHY_INTERPRETER_DENIED,
                                  failed, &bang);
            return;
        }
    }
    hero_proc_fail_why(HERO_PROC_WHY_DENIED, (int64_t)failed);
}

/* Whether the file at `path` opens with `#!`. */
static bool hero_proc_is_script(const char *path) {
    hero_proc_bang bang;

    hero_proc_bang_of(path, &bang);
    return bang.script;
}

/* **`ENOEXEC` IS TOLD BY THE FILE'S FIRST LINE** (defect 3093, 2026-12-04):
 * until then *no program this system starts; a batch file runs through
 * `shell`* on every platform, Windows' advice on POSIX. No `#!` line is the
 * plain row; a line that does not end within the bytes read is past what
 * either system reads; an interpreter that cannot be found where the line
 * names it is a line the system did not read whole, since a line read whole
 * names a path the system answers for (2, 20, 62, 63 or 36, `ENAMETOOLONG`
 * on Linux), never 8; an interpreter that is itself a script, Darwin's
 * refusal and the shape Linux nests; else the interpreter is no program the
 * system starts through, or the line was cut where its interpreter's name
 * still stood. Measured on this Mac: a line of 705 bytes, a script naming a
 * script, one naming an ELF file, a text with no `#!` line, `#!` alone, each
 * 8; in the Linux arm64 image a line naming a folder of 260 or 300 bytes 8,
 * a script naming a script started. */
static void hero_proc_fail_unread(const char *path, const char *where, int failed) {
    hero_proc_bang bang;
    char interpreter[2 * HERO_PROC_PATH_ROOM];
    struct stat is;

    hero_proc_bang_of(path, &bang);
    if (!bang.read) {
        hero_proc_fail_why(HERO_PROC_WHY_SCRIPT_UNOPENED, (int64_t)failed);
    } else if (!bang.script) {
        hero_proc_fail_why(HERO_PROC_WHY_NOT_A_PROGRAM, (int64_t)failed);
    } else if (!bang.ended) {
        hero_proc_fail_why(HERO_PROC_WHY_SCRIPT_UNENDED, (int64_t)failed);
    } else if (bang.length == 0) {
        hero_proc_fail_naming(HERO_PROC_WHY_SCRIPT_NAMES_NONE, failed, &bang);
    } else if (!hero_proc_bang_path(&bang, where, interpreter, sizeof interpreter) || stat(interpreter, &is) != 0) {
        hero_proc_fail_naming(HERO_PROC_WHY_SCRIPT_UNREAD, failed, &bang);
    } else if (S_ISREG(is.st_mode) && hero_proc_is_script(interpreter)) {
        hero_proc_fail_naming(HERO_PROC_WHY_SCRIPT_NESTED, failed, &bang);
    } else {
        hero_proc_fail_naming(HERO_PROC_WHY_SCRIPT_FOREIGN, failed, &bang);
    }
}

/* **THE SYSTEM REFUSED TO START THE FILE THE SEARCH FOUND**: the reason by
 * the system's number, the file asked again where one number is several
 * reasons, and the file kept for `hero_proc_last_found` wherever the reason
 * is the start's own. E2BIG keeps what was handed, the program's name and
 * its arguments `words` and the variables `variables` (defect 3091); EPERM
 * where the child was to join a group (`group` above 0) may be that group's
 * refusal. */
static void hero_proc_fail_start(const char *path, const char *where, int failed, char *const words[],
                                 char *const variables[], pid_t group) {
    if (hero_proc_unreached(failed)) {
        hero_proc_fail_absent(path, where, failed);
    } else if (failed == EACCES) {
        hero_proc_fail_denied(path, where, failed);
    } else if (failed == ENOEXEC) {
        hero_proc_fail_unread(path, where, failed);
    } else if (failed == EPERM && group > 0) {
        hero_proc_fail_why(HERO_PROC_WHY_JOINING, (int64_t)failed);
    } else if (failed == E2BIG) {
        hero_launch_line line;

        hero_proc_fail_why(HERO_PROC_WHY_ARGUMENT_BYTES, (int64_t)failed);
        hero_launch_measure(&line, words, variables);
        hero_proc_facts[HERO_PROC_FACT_ARGUMENTS] = line.words > 0 ? line.words - 1 : 0;
        hero_proc_facts[HERO_PROC_FACT_VARIABLES] = line.variables;
        hero_proc_facts[HERO_PROC_FACT_LONGEST] = line.longest;

        /* What the system holds against its limits, and they, read as it
         * refused (defects 3271 and 3405). */
        hero_proc_facts[HERO_PROC_FACT_BYTES] = hero_launch_counted(&line, path);
        hero_proc_facts[HERO_PROC_FACT_LIMIT] = hero_launch_most();
        hero_proc_facts[HERO_PROC_FACT_ALONE] = hero_launch_most_alone();
    } else {
        hero_proc_failed_at(HERO_PROC_AT_START, (int64_t)failed);
    }
    const hero_proc_reason *row = hero_proc_row(hero_proc_why);

    if (row != NULL && row->stage == HERO_PROC_AT_START) {
        size_t length = strlen(path);

        memcpy(hero_proc_found, path, length);
        hero_proc_found_length = length;
    }
}

/* Whether a spawn's file actions can name the child's folder here. */
static bool hero_proc_spawn_enters(void) {
#if defined(HERO_PROC_SPAWN_FOLDER_DARWIN)
    if (__builtin_available(macOS 10.15, *)) {
        return true;
    }
    return false;
#elif defined(HERO_PROC_SPAWN_FOLDER_GLIBC)
    return true;
#else
    return false;
#endif
}

/* The file action that enters `folder`; a number where there is none. */
static int hero_proc_spawn_folder(posix_spawn_file_actions_t *actions, const char *folder) {
#if defined(HERO_PROC_SPAWN_FOLDER_DARWIN)
#if defined(__MAC_OS_X_VERSION_MAX_ALLOWED) && __MAC_OS_X_VERSION_MAX_ALLOWED >= 260000
    if (__builtin_available(macOS 26.0, *)) {
        return posix_spawn_file_actions_addchdir(actions, folder);
    }
#endif
    /* The name it had from 10.15, which macOS 26 deprecates and keeps: the
     * one way a Darwin before 26 spawns in a folder, so Darwin never forks. */
    if (__builtin_available(macOS 10.15, *)) {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
        return posix_spawn_file_actions_addchdir_np(actions, folder);
#pragma clang diagnostic pop
    }
    return ENOTSUP;
#elif defined(HERO_PROC_SPAWN_FOLDER_GLIBC)
    return posix_spawn_file_actions_addchdir_np(actions, folder);
#else
    (void)actions;
    (void)folder;
    return ENOTSUP;
#endif
}

/* The file action for a stream the child has none of: closed, whatever
 * descriptor of that number this process holds. Darwin's spawn closes every
 * descriptor no action names (`POSIX_SPAWN_CLOEXEC_DEFAULT`), and refuses an
 * action that closes one not open. */
static int hero_proc_spawn_without(posix_spawn_file_actions_t *actions, int which) {
#if defined(__APPLE__)
    (void)actions;
    (void)which;
    return 0;
#else
    return posix_spawn_file_actions_addclose(actions, which);
#endif
}

/* The child by `posix_spawn`: 0 and its pid, or the system's number. `group`
 * -1 leaves it in this process's group, 0 makes it a group's leader, and any
 * other number is the group it joins. */
static int hero_proc_spawn(pid_t *pid, const char *path, char *const words[], char *const variables[],
                           const char *folder, const int sources[3], pid_t group) {
    posix_spawn_file_actions_t actions;
    posix_spawnattr_t how;
    sigset_t plain;
    short flags = POSIX_SPAWN_SETSIGDEF;
    int failed = posix_spawn_file_actions_init(&actions);

    if (failed != 0) {
        return failed;
    }
    failed = posix_spawnattr_init(&how);
    if (failed != 0) {
        (void)posix_spawn_file_actions_destroy(&actions);
        return failed;
    }
    for (int which = 0; which < 3 && failed == 0; which += 1) {
        if (sources[which] >= 0) {
            failed = posix_spawn_file_actions_adddup2(&actions, sources[which], which);
        } else {
            failed = hero_proc_spawn_without(&actions, which);
        }
    }
#if defined(HERO_PROC_SPAWN_CLOSEFROM)
    if (failed == 0) {
        failed = posix_spawn_file_actions_addclosefrom_np(&actions, 3);
    }
#endif
    if (failed == 0 && folder != NULL) {
        failed = hero_proc_spawn_folder(&actions, folder);
    }
    /* SIGPIPE at its default in the child, whatever this process does with
     * it: a layer that makes a write to a closed pipe a value may hold it
     * ignored, and a child that inherited that would write on for ever. */
    (void)sigemptyset(&plain);
    (void)sigaddset(&plain, SIGPIPE);
    if (failed == 0) {
        failed = posix_spawnattr_setsigdefault(&how, &plain);
    }
#if defined(__APPLE__)
    flags |= POSIX_SPAWN_CLOEXEC_DEFAULT;
#endif
    if (group >= 0) {
        flags |= POSIX_SPAWN_SETPGROUP;
        if (failed == 0) {
            failed = posix_spawnattr_setpgroup(&how, group);
        }
    }
    if (failed == 0) {
        failed = posix_spawnattr_setflags(&how, flags);
    }
    if (failed == 0) {
        failed = posix_spawn(pid, path, &actions, &how, words, variables);
    }
    (void)posix_spawnattr_destroy(&how);
    (void)posix_spawn_file_actions_destroy(&actions);
    return failed;
}

/* A descriptor at 3 or above, close-on-exec, in place of `fd`, which is
 * closed where it was below; -1 with `errno` set, `fd` closed. */
static int hero_proc_above(int fd) {
    if (fd > 2) {
        return fd;
    }
    int moved = fcntl(fd, F_DUPFD_CLOEXEC, 3);
    int why = errno;

    (void)close(fd);
    errno = why;
    return moved;
}

/* The pipe a forked child tells its parent through: both ends close-on-exec
 * and above the three the child overwrites. 0, or -1 with `errno` set. */
static int hero_proc_report_pipe(int ends[2]) {
#if defined(__linux__)
    if (pipe2(ends, O_CLOEXEC) != 0) {
        return -1;
    }
#else
    if (pipe(ends) != 0) {
        return -1;
    }
    if (fcntl(ends[0], F_SETFD, FD_CLOEXEC) != 0 || fcntl(ends[1], F_SETFD, FD_CLOEXEC) != 0) {
        int why = errno;

        (void)close(ends[0]);
        (void)close(ends[1]);
        errno = why;
        return -1;
    }
#endif
    ends[0] = hero_proc_above(ends[0]);
    if (ends[0] < 0) {
        int why = errno;

        (void)close(ends[1]);
        errno = why;
        return -1;
    }
    ends[1] = hero_proc_above(ends[1]);
    if (ends[1] < 0) {
        int why = errno;

        (void)close(ends[0]);
        errno = why;
        return -1;
    }
    return 0;
}

/* What the forked child does, and it returns only by becoming the program
 * or by ending: every call here is one POSIX promises after a fork in a
 * process with threads. Each signal this process handles goes back to its
 * default before the mask the fork held is given back, so no handler of the
 * parent's runs here; one it ignores stays ignored, but SIGPIPE. */
static void hero_proc_child(int report, const char *path, char *const words[], char *const variables[],
                            const char *folder, const int sources[3], const sigset_t *before, pid_t group) {
    int said[2] = {HERO_PROC_STAGE_STREAMS, 0};
    struct sigaction plain;
    bool ready = true;

    for (int which = 0; which < 3 && ready; which += 1) {
        if (sources[which] >= 0) {
            ready = dup2(sources[which], which) >= 0;
        } else {
            (void)close(which);
        }
    }
    if (ready && folder != NULL) {
        said[0] = HERO_PROC_STAGE_FOLDER;
        ready = chdir(folder) == 0;
    }
    if (ready && group >= 0) {
        said[0] = HERO_PROC_STAGE_GROUP;
        ready = setpgid(0, group) == 0;
    }
    if (ready) {
        said[0] = HERO_PROC_STAGE_PROGRAM;
        plain.sa_handler = SIG_DFL;
        plain.sa_flags = 0;
        (void)sigemptyset(&plain.sa_mask);
        for (int sig = 1; sig < NSIG; sig += 1) {
            struct sigaction now;

            if (sigaction(sig, NULL, &now) == 0 && now.sa_handler != SIG_DFL &&
                (now.sa_handler != SIG_IGN || sig == SIGPIPE)) {
                (void)sigaction(sig, &plain, NULL);
            }
        }
        (void)sigprocmask(SIG_SETMASK, before, NULL);
        (void)execve(path, words, variables);
    }
    said[1] = errno;

    const char *bytes = (const char *)said;
    size_t left = sizeof said;

    while (left > 0) {
        ssize_t wrote = write(report, bytes, left);

        if (wrote > 0) {
            bytes += wrote;
            left -= (size_t)wrote;
        } else if (wrote < 0 && errno != EINTR) {
            break;
        }
    }
    _exit(127);
}

/* The child by `fork` and `execve`, for a folder no spawn here can say: 0
 * and its pid, or the system's number with the stage it stopped at. `group`
 * as `hero_proc_spawn` reads it, set by the child before its `execve`, which
 * this call waits for. */
static int hero_proc_fork(pid_t *pid, const char *path, char *const words[], char *const variables[],
                          const char *folder, const int sources[3], int *stage, pid_t group) {
    int report[2] = {-1, -1};
    int said[2] = {0, 0};
    sigset_t every;
    sigset_t before;
    size_t got = 0;

    if (hero_proc_report_pipe(report) != 0) {
        return errno;
    }
    /* Held off across the fork, so none of this process's handlers runs in
     * the child before it has put them back to their defaults. */
    (void)sigfillset(&every);
    (void)pthread_sigmask(SIG_SETMASK, &every, &before);
    pid_t child = fork();

    if (child == 0) {
        hero_proc_child(report[1], path, words, variables, folder, sources, &before, group);
    }
    int why = errno;

    (void)pthread_sigmask(SIG_SETMASK, &before, NULL);
    (void)close(report[1]);
    if (child < 0) {
        (void)close(report[0]);
        return why;
    }
    /* Nothing to read is a child that became the program: its `execve`
     * closed the pipe. */
    while (got < sizeof said) {
        ssize_t count = read(report[0], (char *)said + got, sizeof said - got);

        if (count > 0) {
            got += (size_t)count;
        } else if (count == 0 || errno != EINTR) {
            break;
        }
    }
    (void)close(report[0]);
    if (got == 0) {
        *pid = child;
        return 0;
    }
    /* It could not start, and ends at once: waited for here, so it leaves
     * no zombie and its pid goes back with nothing naming it. */
    pid_t ended = 0;

    do {
        ended = waitpid(child, NULL, 0);
    } while (ended < 0 && errno == EINTR);
    *stage = got == sizeof said ? said[0] : HERO_PROC_STAGE_PROGRAM;
    return got == sizeof said && said[1] != 0 ? said[1] : EIO;
}

/* `hero_proc_launch` with its two lists made: `word_list` the program's
 * name, then its words, then NULL; `variable_list` the given variables then
 * NULL, or NULL for this process's own. */
static bool hero_proc_launch_listed(hero_proc_slot *slot, const char *program, char **word_list,
                                    char **variable_list, const char *folder, const int64_t kinds[3],
                                    hero_stream *const given[3], int64_t group) {
    char *none[1] = {NULL};
    char path[2 * HERO_PROC_PATH_ROOM];
    hero_proc_stdio io[3];
    int sources[3] = {-1, -1, -1};
    int copies[3] = {-1, -1, -1};
    const char *where = folder[0] != '\0' ? folder : NULL;
    char **child_variables = variable_list != NULL ? variable_list : environ != NULL ? environ : none;
    int stage = HERO_PROC_STAGE_PROGRAM;
    int failed = 0;
    pid_t pid = -1;

    if (where != NULL && !hero_proc_folder_ok(where)) {
        return false;
    }
    if (!hero_proc_resolve(program, where != NULL, path, sizeof path)) {
        return false;
    }
    if (!hero_proc_stdio_open_all(io, kinds, given)) {
        return false;
    }
    for (int which = 0; which < 3 && failed == 0; which += 1) {
        if (!io[which].held) {
            continue;
        }
        sources[which] = (int)io[which].descriptor;
        if (sources[which] <= 2) {
            copies[which] = fcntl(sources[which], F_DUPFD_CLOEXEC, 3);
            if (copies[which] < 0) {
                failed = errno;
            }
            sources[which] = copies[which];
        }
    }
    if (failed == 0) {
        failed = where == NULL || hero_proc_spawn_enters()
                     ? hero_proc_spawn(&pid, path, word_list, child_variables, where, sources, (pid_t)group)
                     : hero_proc_fork(&pid, path, word_list, child_variables, where, sources, &stage, (pid_t)group);
    }
    for (int which = 0; which < 3; which += 1) {
        if (copies[which] >= 0) {
            (void)close(copies[which]);
        }
    }
    hero_proc_stdio_shut_all(io, failed == 0);
    if (failed != 0) {
        if (stage == HERO_PROC_STAGE_FOLDER) {
            hero_proc_failed_at(HERO_PROC_AT_FOLDER, (int64_t)failed);
        } else if (stage == HERO_PROC_STAGE_GROUP) {
            hero_proc_fail_why(HERO_PROC_WHY_GROUP, (int64_t)failed);
        } else {
            hero_proc_fail_start(path, where, failed, word_list, child_variables, (pid_t)group);
        }
        return false;
    }
    slot->pid = pid;
    slot->id = (int64_t)pid;
    for (int which = 0; which < 3; which += 1) {
        slot->pipes[which] = io[which].kept;
    }
    return true;
}

/* Starts the program in `slot`'s name: true with the slot's pid, id and
 * pipes set, or false with the error set and nothing started or left open.
 * Its two lists are the heap's, as long as the start needs, and given back
 * before it returns, a child that was started having its own copy of them
 * from the system (defect 3271: until then arrays of 4,096 on the calling
 * thread's stack, and a start past them refused). A list this process has no
 * memory for is `HERO_PROC_WHY_ARGUMENTS` or `HERO_PROC_WHY_VARIABLES`. */
static bool hero_proc_launch(hero_proc_slot *slot, const char *program, const unsigned char *arguments,
                             uint64_t words, bool given_environment, const unsigned char *environment,
                             uint64_t environment_count, uint64_t variables, const char *folder,
                             const int64_t kinds[3], hero_stream *const given[3], int64_t group) {
    char **word_list = NULL;
    char **variable_list = NULL;

    (void)environment_count;
    hero_proc_facts[HERO_PROC_FACT_ARGUMENTS] = (int64_t)words;
    hero_proc_facts[HERO_PROC_FACT_VARIABLES] = (int64_t)variables;
    if (words < SIZE_MAX / sizeof(char *) - 2) {
        word_list = hero_layer_alloc_zero((size_t)words + 2, sizeof(char *));
    }
    if (word_list == NULL) {
        hero_proc_fail_why(HERO_PROC_WHY_ARGUMENTS, 0);
        return false;
    }
    if (given_environment) {
        if (variables < SIZE_MAX / sizeof(char *) - 1) {
            variable_list = hero_layer_alloc_zero((size_t)variables + 1, sizeof(char *));
        }
        if (variable_list == NULL) {
            hero_layer_free(word_list);
            hero_proc_fail_why(HERO_PROC_WHY_VARIABLES, 0);
            return false;
        }
        hero_proc_point(variable_list, environment, variables);
    }
    /* Zeroed, so each list ends with its NULL already. */
    word_list[0] = (char *)(uintptr_t)program;
    hero_proc_point(word_list + 1, arguments, words);

    bool started = hero_proc_launch_listed(slot, program, word_list, variable_list, folder, kinds, given, group);

    hero_layer_free(word_list);
    hero_layer_free(variable_list);
    return started;
}

#endif

/* -- a process's group (feature 2670) -------------------------------------- */

#if defined(_WIN32)
/* A console program has no such group to name. */
static int64_t hero_proc_group_of(hero_proc_slot *slot) {
    (void)slot;
    hero_proc_fail(HERO_PROC_UNSUPPORTED, 0);
    return -1;
}
#else
/* The system's number `os` for a call on a process or its group: ESRCH, a
 * process that has ended, is the layer's own `HERO_PROC_ENDED` into `*kind`;
 * any other number is met at `at`, a row of the table, into `*stage`. */
static void hero_proc_refused(int64_t os, int64_t at, int64_t *kind, int64_t *stage) {
    if (os == ESRCH) {
        *kind = HERO_PROC_ENDED;
    } else {
        *stage = at;
    }
}

/* The group the slot's process stands in, read under the lock once a look
 * found it has not ended, so its pid, and with it the group it is a member
 * of, are still its own: the number, or -1 with `HERO_PROC_ENDED` where it
 * has ended (Darwin reads no group of a process that has ended and is not
 * yet waited for, `ESRCH`), `HERO_PROC_INVALID` where it is this process's
 * own group, or the system's number told by its row
 * (`HERO_PROC_AT_GROUP_READ`). The caller holds the slot busy. */
static int64_t hero_proc_group_of(hero_proc_slot *slot) {
    int64_t answer = -1;
    int64_t kind = HERO_PROC_OK;
    int64_t os = 0;
    int64_t stage = 0;
    int64_t row = 0;

    hero_proc_enter();
    if (slot->state == HERO_PROC_STATE_RUNNING) {
        hero_proc_look(slot);
    }
    if (slot->state != HERO_PROC_STATE_RUNNING) {
        kind = HERO_PROC_ENDED;
    } else {
        pid_t group = getpgid(slot->pid);

        if (group < 0) {
            os = (int64_t)errno;
            hero_proc_refused(os, HERO_PROC_AT_GROUP_READ, &kind, &stage);
        } else if (group == getpgrp()) {
            row = HERO_PROC_WHY_JOIN_OWN_GROUP;
        } else {
            answer = (int64_t)group;
        }
    }
    hero_proc_leave();

    if (answer < 0 && row != 0) {
        hero_proc_fail_why(row, 0);
    } else if (answer < 0) {
        (void)hero_proc_answered(kind, stage, os);
    }
    return answer;
}
#endif

/* -- the doors ------------------------------------------------------------ */

hero_proc *hero_proc_start(const char *program,
                           const void *arguments, uint64_t arguments_count,
                           int64_t environment_kind,
                           const void *environment, uint64_t environment_count,
                           const char *folder,
                           int64_t input_kind, hero_stream *input,
                           int64_t output_kind, hero_stream *output,
                           int64_t error_kind, hero_stream *error,
                           int64_t group_kind, hero_proc *leader) {
    const int64_t kinds[3] = {input_kind, output_kind, error_kind};
    hero_stream *const given[3] = {input, output, error};
    uint64_t words = 0;
    uint64_t variables = 0;

    if (!hero_proc_asked(program, arguments, arguments_count, environment_kind, environment, environment_count, folder,
                         kinds, &words, &variables)) {
        return NULL;
    }
    if (group_kind < HERO_PROC_GROUP_PARENT || group_kind > HERO_PROC_GROUP_JOIN ||
        (group_kind == HERO_PROC_GROUP_JOIN) != (leader != NULL)) {
        hero_proc_fail_why(HERO_PROC_WHY_FORM, 0);
        return NULL;
    }
#if defined(_WIN32)
    /* A console program has no process group of POSIX's kind to start a
     * child in, and none is pretended. */
    if (group_kind != HERO_PROC_GROUP_PARENT) {
        hero_proc_fail(HERO_PROC_UNSUPPORTED, 0);
        return NULL;
    }
#endif
    int64_t group = -1;
    hero_proc_slot *joined = NULL;

    if (group_kind == HERO_PROC_GROUP_NEW) {
        group = 0;
    } else if (group_kind == HERO_PROC_GROUP_JOIN) {
        joined = hero_proc_take(leader);
        if (joined == NULL) {
            return NULL;
        }
        group = hero_proc_group_of(joined);
        if (group < 0) {
            hero_proc_failure was = hero_proc_failure_now();

            (void)hero_proc_done(joined);
            hero_proc_failure_back(was);
            return NULL;
        }
    }
    hero_proc_slot *slot = hero_proc_reserve();

    if (slot == NULL) {
        if (joined != NULL) {
            (void)hero_proc_done(joined);
        }
        hero_proc_fail_why(HERO_PROC_WHY_PROCESSES, 0);
        return NULL;
    }
    bool started = hero_proc_launch(slot, program, arguments, words, environment_kind == HERO_PROC_ENV_GIVEN,
                                    environment, environment_count, variables, folder, kinds, given, group);

    /* The leader was kept busy so no release gave its slot back while its
     * group was joined; the new child does not depend on it from here. */
    if (joined != NULL) {
        hero_proc_failure was = hero_proc_failure_now();

        (void)hero_proc_done(joined);
        hero_proc_failure_back(was);
    }

    hero_proc_enter();
    hero_proc *handle = NULL;

    if (started) {
        slot->state = HERO_PROC_STATE_RUNNING;
        slot->held = true;
        handle = hero_proc_handle((uint32_t)(slot - hero_proc_table.slots), slot->life);
    } else {
        hero_proc_free(slot);
    }
    hero_proc_leave();

    if (started) {
        hero_proc_clear();
    }
    return handle;
}

hero_stream *hero_proc_pipe(hero_proc *p, int64_t which) {
    hero_stream *end = NULL;

    hero_proc_enter();
    hero_proc_slot *slot = hero_proc_find(p);

    if (slot != NULL && which >= HERO_PROC_INPUT && which <= HERO_PROC_ERROR) {
        end = slot->pipes[which];
        slot->pipes[which] = NULL;
    }
    hero_proc_leave();

    if (slot == NULL) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return NULL;
    }
    if (end == NULL) {
        hero_proc_fail(HERO_PROC_INVALID, 0);
        return NULL;
    }
    hero_proc_clear();
    return end;
}

int64_t hero_proc_wait(hero_proc *p, int64_t *code, int64_t *by_signal) {
    if (code != NULL) {
        *code = -1;
    }
    if (by_signal != NULL) {
        *by_signal = 0;
    }
    hero_proc_slot *slot = hero_proc_take(p);

    if (slot == NULL) {
        return -1;
    }
    hero_proc_await(slot);

    hero_proc_enter();
    uint8_t state = slot->state;
    int64_t ended_code = slot->code;
    int64_t ended_by = slot->by_signal;
    int64_t lost = slot->lost;
    hero_proc_leave();

    if (hero_proc_done(slot)) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return -1;
    }
    if (state != HERO_PROC_STATE_ENDED) {
        hero_proc_failed_at(HERO_PROC_AT_WAIT, lost);
        return -1;
    }
    if (code != NULL) {
        *code = ended_code;
    }
    if (by_signal != NULL) {
        *by_signal = ended_by;
    }
    hero_proc_clear();
    return 0;
}

int64_t hero_proc_ended(hero_proc *p) {
    hero_proc_slot *slot = hero_proc_take(p);

    if (slot == NULL) {
        return -1;
    }
    hero_proc_enter();
    if (slot->state == HERO_PROC_STATE_RUNNING) {
        hero_proc_look(slot);
    }
    uint8_t state = slot->state;
    hero_proc_leave();

    if (hero_proc_done(slot)) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return -1;
    }
    hero_proc_clear();
    return state == HERO_PROC_STATE_RUNNING ? 0 : 1;
}

int64_t hero_proc_state(hero_proc *p, int64_t waits, int64_t *stop_signal) {
    if (stop_signal != NULL) {
        *stop_signal = 0;
    }
    if (waits != 0 && waits != 1) {
        hero_proc_fail(HERO_PROC_INVALID, 0);
        return -1;
    }
    hero_proc_slot *slot = hero_proc_take(p);

    if (slot == NULL) {
        return -1;
    }
#if defined(_WIN32)
    if (waits == 1) {
        hero_proc_await(slot);
    }
    hero_proc_enter();
    if (slot->state == HERO_PROC_STATE_RUNNING) {
        hero_proc_look(slot);
    }
#else
    if (waits == 1) {
        hero_proc_await_change(slot);
    }
    hero_proc_enter();
    if (waits == 0 && slot->state == HERO_PROC_STATE_RUNNING) {
        (void)hero_proc_look_as(slot, WUNTRACED | WCONTINUED);
    }
#endif
    uint8_t state = slot->state;
    int64_t stopped = slot->stopped;
    int64_t lost = slot->lost;
    hero_proc_leave();

    if (hero_proc_done(slot)) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return -1;
    }
    if (state == HERO_PROC_STATE_ENDED) {
        hero_proc_clear();
        return 1;
    }
    if (state != HERO_PROC_STATE_RUNNING) {
        hero_proc_failed_at(HERO_PROC_AT_WAIT, lost);
        return -1;
    }
    hero_proc_clear();
    if (stopped != 0) {
        if (stop_signal != NULL) {
            *stop_signal = stopped;
        }
        return 2;
    }
    return 0;
}

/* -- a wait a counted signal ends (feature 2690) ------------------------- */

/* Polled where no bell can be had: the system gave no pipe or no thread. */
#define HERO_PROC_HEED_SLICE_MS 50
/* One wait in the system lasts at most an hour, then the limit is read
 * again: no system's timeout is asked past what its type holds. */
#define HERO_PROC_HEED_CHUNK_MS (60 * 60 * 1000)

/* The milliseconds of a wait from `left_ns`, rounded up so a wait never ends
 * short of its limit and loops, and at most one chunk; -1 for no limit. */
static int64_t hero_proc_heed_ms(int64_t left_ns) {
    if (left_ns < 0) {
        return -1;
    }
    int64_t ms = left_ns / 1000000 + (left_ns % 1000000 != 0 ? 1 : 0);

    return ms > HERO_PROC_HEED_CHUNK_MS ? HERO_PROC_HEED_CHUNK_MS : ms;
}

#if defined(_WIN32)
/* Nanoseconds on a clock that never goes back. */
static int64_t hero_proc_heed_now(void) {
    return (int64_t)GetTickCount64() * 1000000;
}
#else
static int64_t hero_proc_heed_now(void) {
    struct timespec at;

    (void)clock_gettime(CLOCK_MONOTONIC, &at);
    return (int64_t)at.tv_sec * 1000000000 + (int64_t)at.tv_nsec;
}

/* The slot's bell closed where neither its helper nor a wait holds it. Under
 * the lock. */
static void hero_proc_bell_put(hero_proc_slot *slot) {
    if (slot->belled && !slot->ringing && slot->listeners == 0) {
        (void)close(slot->bell[0]);
        (void)close(slot->bell[1]);
        slot->belled = false;
    }
}

/* The helper: waits, taking nothing (`WNOWAIT`), until the process ends or
 * stops, writes the bell once and leaves the slot as a call in flight leaves
 * it, so a slot released meanwhile is given back, or watched, by it. What it
 * saw is taken by the wait the bell wakes, under the lock. A stop taken
 * before it began `waitid` reports no more, as in `hero_proc_await_change`. */
static void *hero_proc_ringing(void *at) {
    hero_proc_slot *slot = at;
    siginfo_t told;

    hero_proc_enter();
    bool runs = slot->state == HERO_PROC_STATE_RUNNING;
    pid_t pid = slot->pid;
    hero_proc_leave();

    if (runs) {
        int waited = 0;

        do {
            memset(&told, 0, sizeof told);
            waited = waitid(P_PID, (id_t)pid, &told, WEXITED | WSTOPPED | WNOWAIT);
        } while (waited != 0 && errno == EINTR);
    }
    unsigned char rung = 1;

    hero_proc_enter();
    (void)!write(slot->bell[1], &rung, 1);
    slot->ringing = false;
    hero_proc_bell_put(slot);
    hero_proc_leave();
    (void)hero_proc_done(slot);
    return NULL;
}

/* The descriptor of the slot's bell, readable once the process ended or
 * stopped after it was made: the one open, rung or still ringing, or a new
 * one with its helper, which holds the slot busy until it rings. -1 where the
 * system gives no pipe or no thread. Under the lock. */
static int hero_proc_bell(hero_proc_slot *slot) {
    if (slot->belled) {
        return slot->bell[0];
    }
    int ends[2];

    if (hero_proc_report_pipe(ends) != 0) {
        return -1;
    }
    slot->bell[0] = ends[0];
    slot->bell[1] = ends[1];
    slot->belled = true;
    slot->ringing = true;
    slot->busy += 1;
    if (!hero_proc_thread(hero_proc_ringing, slot)) {
        slot->busy -= 1;
        slot->ringing = false;
        hero_proc_bell_put(slot);
        return -1;
    }
    return ends[0];
}
#endif

int64_t hero_proc_heed(hero_proc *p, int64_t limit_ns, int64_t *stop_signal) {
    if (stop_signal != NULL) {
        *stop_signal = 0;
    }
    if (limit_ns < -1) {
        hero_proc_fail(HERO_PROC_INVALID, 0);
        return -1;
    }
    hero_proc_slot *slot = hero_proc_take(p);

    if (slot == NULL) {
        return -1;
    }
    int64_t ends = limit_ns < 0 ? -1 : hero_proc_heed_now() + limit_ns;
    bool heard = false;
    bool stop_seen = false;
#if defined(_WIN32)
    HANDLE door = hero_signal_door_event();

    for (;;) {
        hero_proc_enter();
        if (slot->state == HERO_PROC_STATE_RUNNING) {
            hero_proc_look(slot);
        }
        bool runs = slot->state == HERO_PROC_STATE_RUNNING;
        HANDLE process = slot->process;
        hero_proc_leave();

        if (!runs) {
            break;
        }
        if (hero_signal_any() != 0) {
            heard = true;
            break;
        }
        int64_t now = hero_proc_heed_now();

        if (ends >= 0 && now >= ends) {
            break;
        }
        int64_t ms = hero_proc_heed_ms(ends < 0 ? -1 : ends - now);
        HANDLE both[2] = { process, door };
        DWORD waited = WaitForMultipleObjects(door != NULL ? 2 : 1, both, FALSE, ms < 0 ? INFINITE : (DWORD)ms);

        if (waited == WAIT_FAILED) {
            DWORD why = GetLastError();

            hero_proc_enter();
            if (slot->state == HERO_PROC_STATE_RUNNING) {
                slot->lost = (int64_t)why;
                slot->state = HERO_PROC_STATE_LOST;
            }
            hero_proc_leave();
            break;
        }
    }
#else
    int door = hero_signal_door();
    /* The bell rang and the look after it saw nothing: the system told the
     * change and would not hand it yet, so the next look waits a moment, as
     * `hero_proc_await_change` does, and never in a tight loop. */
    bool rang = false;

    for (;;) {
        int saw = HERO_PROC_SAW_NOTHING;
        int bell = -1;

        hero_proc_enter();
        if (slot->state == HERO_PROC_STATE_RUNNING) {
            saw = hero_proc_look_as(slot, WUNTRACED | WCONTINUED);
        }
        bool settled = slot->state != HERO_PROC_STATE_RUNNING || saw == HERO_PROC_SAW_STOP;
        bool pause = rang && saw == HERO_PROC_SAW_NOTHING;

        if (!settled && !pause) {
            bell = hero_proc_bell(slot);
            if (bell >= 0) {
                slot->listeners += 1;
            }
        }
        hero_proc_leave();

        if (settled) {
            stop_seen = saw == HERO_PROC_SAW_STOP;
            break;
        }
        rang = false;
        if (hero_signal_any() != 0) {
            heard = true;
        } else {
            int64_t now = hero_proc_heed_now();
            int64_t ms = hero_proc_heed_ms(ends < 0 ? -1 : (ends > now ? ends - now : 0));

            if (pause || bell < 0) {
                int64_t most = pause ? 1 : HERO_PROC_HEED_SLICE_MS;

                ms = ms < 0 || ms > most ? most : ms;
            }
            struct pollfd fds[2];

            memset(fds, 0, sizeof fds);
            fds[0].fd = door;
            fds[0].events = POLLIN;
            fds[1].fd = bell;
            fds[1].events = POLLIN;
            int n = poll(fds, 2, (int)ms);

            if (n < 0 && errno != EINTR) {
                struct timespec moment = { 0, 1000000 };

                (void)nanosleep(&moment, NULL);
            }
            rang = n > 0 && bell >= 0 && fds[1].revents != 0;
            heard = n > 0 && door >= 0 && fds[0].revents != 0 && hero_signal_any() != 0;
        }
        if (bell >= 0) {
            hero_proc_enter();
            slot->listeners -= 1;
            hero_proc_bell_put(slot);
            hero_proc_leave();
        }
        if (heard) {
            break;
        }
        if (ends >= 0 && hero_proc_heed_now() >= ends) {
            break;
        }
    }
#endif
    hero_proc_enter();
    uint8_t state = slot->state;
    int64_t stopped = slot->stopped;
    int64_t lost = slot->lost;
    hero_proc_leave();

    if (hero_proc_done(slot)) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return -1;
    }
    if (state == HERO_PROC_STATE_ENDED) {
        hero_proc_clear();
        return 1;
    }
    if (state != HERO_PROC_STATE_RUNNING) {
        hero_proc_failed_at(HERO_PROC_AT_WAIT, lost);
        return -1;
    }
    hero_proc_clear();
    if (stop_signal != NULL) {
        *stop_signal = stopped;
    }
    if (stop_seen) {
        return 2;
    }
    return heard ? 3 : 0;
}

/* Both doors that stop a process: nothing is sent to one that has ended. */
static int64_t hero_proc_stop(hero_proc *p, bool at_once) {
    int64_t kind = HERO_PROC_OK;
    int64_t os = 0;
    int64_t stage = 0;
    hero_proc_slot *slot = hero_proc_take(p);

    if (slot == NULL) {
        return -1;
    }
    hero_proc_enter();
    if (slot->state == HERO_PROC_STATE_RUNNING) {
        hero_proc_look(slot);
    }
    if (slot->state == HERO_PROC_STATE_RUNNING) {
        hero_proc_end(slot, at_once, &kind, &os, &stage);
    }
    hero_proc_leave();

    if (hero_proc_done(slot)) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return -1;
    }
    return hero_proc_answered(kind, stage, os);
}

int64_t hero_proc_terminate(hero_proc *p) {
    return hero_proc_stop(p, false);
}

int64_t hero_proc_kill(hero_proc *p) {
    return hero_proc_stop(p, true);
}

int64_t hero_proc_signal(hero_proc *p, int64_t sig, int64_t group) {
    hero_proc_slot *slot = hero_proc_take(p);

    if (slot == NULL) {
        return -1;
    }
#if defined(_WIN32)
    (void)sig;
    (void)group;
    (void)hero_proc_done(slot);
    hero_proc_fail(HERO_PROC_UNSUPPORTED, 0);
    return -1;
#else
    int64_t kind = HERO_PROC_OK;
    int64_t os = 0;
    int64_t stage = 0;
    int64_t row = 0;

    if (sig < 1 || sig >= NSIG || (group != 0 && group != 1)) {
        kind = HERO_PROC_INVALID;
    } else if (group == 0) {
        hero_proc_enter();
        if (slot->state == HERO_PROC_STATE_RUNNING) {
            hero_proc_look(slot);
        }
        if (slot->state == HERO_PROC_STATE_RUNNING && kill(slot->pid, (int)sig) != 0 && errno != ESRCH) {
            os = (int64_t)errno;
            stage = HERO_PROC_AT_SIGNAL;
        }
        hero_proc_leave();
    } else {
        /* The group read and signalled under one hold of the lock, so no wait
         * of this layer takes the member's status in between. */
        hero_proc_enter();
        if (slot->state == HERO_PROC_STATE_RUNNING) {
            hero_proc_look(slot);
        }
        if (slot->state != HERO_PROC_STATE_RUNNING) {
            kind = HERO_PROC_ENDED;
        } else {
            pid_t named = getpgid(slot->pid);

            if (named < 0) {
                os = (int64_t)errno;
                hero_proc_refused(os, HERO_PROC_AT_GROUP_READ, &kind, &stage);
            } else if (named == getpgrp()) {
                row = HERO_PROC_WHY_OWN_GROUP;
            } else if (kill(-named, (int)sig) != 0) {
                os = (int64_t)errno;
                hero_proc_refused(os, HERO_PROC_AT_GROUP_SIGNAL, &kind, &stage);
            }
        }
        hero_proc_leave();
    }
    if (hero_proc_done(slot)) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return -1;
    }
    if (row != 0) {
        hero_proc_fail_why(row, 0);
        return -1;
    }
    return hero_proc_answered(kind, stage, os);
#endif
}

#if !defined(_WIN32)
/* The terminal's foreground set to `group`, SIGTTOU held on this thread
 * across the call so a process not in front sets it rather than being
 * stopped: 0, or the system's number. */
static int hero_proc_put_in_front(int fd, pid_t group) {
    sigset_t ttou;
    sigset_t before;

    (void)sigemptyset(&ttou);
    (void)sigaddset(&ttou, SIGTTOU);
    (void)pthread_sigmask(SIG_BLOCK, &ttou, &before);
    int set = tcsetpgrp(fd, group);
    int why = errno;

    (void)pthread_sigmask(SIG_SETMASK, &before, NULL);
    return set == 0 ? 0 : why;
}

/* A terminal's refusal `why`, asked of a stream that IS a terminal
 * (`hero_proc_no_terminal` answered first): one that is not this process's
 * controlling terminal is the layer's own row `NOT_CONTROLLING` into `*row`
 * (defect 3112); any other number is met at `HERO_PROC_AT_TERMINAL`, a row of
 * the table, into `*stage`. */
static void hero_proc_terminal_refused(int why, int64_t *row, int64_t *stage) {
    if (why == ENOTTY || why == ENXIO) {
        *row = HERO_PROC_WHY_NOT_CONTROLLING;
    } else {
        *stage = HERO_PROC_AT_TERMINAL;
    }
}

/* Whether `fd` is no terminal, asked of the descriptor itself before any of
 * the terminal's calls, its number then in `why`: what `tcgetpgrp` and
 * `tcsetpgrp` answer for a stream that is none is another number for each
 * kind of stream, on Darwin ENOTTY for a pipe or a file, ENXIO for an
 * internet socket and EOPNOTSUPP for a local one (measured 2026-12-03), so
 * no list of numbers is the question (defect 3030). */
static int hero_proc_no_terminal(int fd, int *why) {
    errno = 0;
    if (isatty(fd) == 1) {
        return 0;
    }
    *why = errno != 0 ? errno : ENOTTY;
    return 1;
}
#endif

int64_t hero_proc_give_terminal(hero_stream *terminal, hero_proc *p) {
    hero_proc_slot *slot = hero_proc_take(p);

    if (slot == NULL) {
        return -1;
    }
#if defined(_WIN32)
    (void)terminal;
    (void)hero_proc_done(slot);
    hero_proc_fail(HERO_PROC_UNSUPPORTED, 0);
    return -1;
#else
    int64_t kind = HERO_PROC_OK;
    int64_t os = 0;
    int64_t stage = 0;
    int64_t row = 0;
    int64_t fd = hero_stream_hold(terminal);

    if (fd < 0) {
        (void)hero_proc_done(slot);
        hero_proc_fail_as_stream();
        return -1;
    }
    hero_proc_enter();
    if (slot->state == HERO_PROC_STATE_RUNNING) {
        hero_proc_look(slot);
    }
    if (slot->state != HERO_PROC_STATE_RUNNING) {
        kind = HERO_PROC_ENDED;
    } else {
        pid_t named = getpgid(slot->pid);

        if (named < 0) {
            os = (int64_t)errno;
            hero_proc_refused(os, HERO_PROC_AT_GROUP_READ, &kind, &stage);
        } else if (named == getpgrp()) {
            row = HERO_PROC_WHY_OWN_GROUP;
        } else {
            int none = 0;

            if (hero_proc_no_terminal((int)fd, &none)) {
                os = (int64_t)none;
                row = HERO_PROC_WHY_NO_TERMINAL;
            } else {
                int why = hero_proc_put_in_front((int)fd, named);

                if (why != 0) {
                    os = (int64_t)why;
                    hero_proc_terminal_refused(why, &row, &stage);
                }
            }
        }
    }
    hero_proc_leave();
    (void)hero_stream_release(terminal);

    if (hero_proc_done(slot)) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return -1;
    }
    if (row != 0) {
        hero_proc_fail_why(row, os);
        return -1;
    }
    return hero_proc_answered(kind, stage, os);
#endif
}

int64_t hero_proc_take_terminal(hero_stream *terminal) {
#if defined(_WIN32)
    (void)terminal;
    hero_proc_fail(HERO_PROC_UNSUPPORTED, 0);
    return -1;
#else
    int64_t fd = hero_stream_hold(terminal);

    if (fd < 0) {
        hero_proc_fail_as_stream();
        return -1;
    }
    int none = 0;

    if (hero_proc_no_terminal((int)fd, &none)) {
        (void)hero_stream_release(terminal);
        hero_proc_fail_why(HERO_PROC_WHY_NO_TERMINAL, (int64_t)none);
        return -1;
    }
    int why = hero_proc_put_in_front((int)fd, getpgrp());
    int64_t row = 0;
    int64_t stage = 0;

    (void)hero_stream_release(terminal);
    if (why != 0) {
        hero_proc_terminal_refused(why, &row, &stage);
    }
    if (row != 0) {
        hero_proc_fail_why(row, (int64_t)why);
        return -1;
    }
    return hero_proc_answered(HERO_PROC_OK, stage, (int64_t)why);
#endif
}

int64_t hero_proc_holds_terminal(hero_stream *terminal) {
#if defined(_WIN32)
    (void)terminal;
    hero_proc_fail(HERO_PROC_UNSUPPORTED, 0);
    return -1;
#else
    int64_t fd = hero_stream_hold(terminal);

    if (fd < 0) {
        hero_proc_fail_as_stream();
        return -1;
    }
    int none = 0;

    if (hero_proc_no_terminal((int)fd, &none)) {
        (void)hero_stream_release(terminal);
        hero_proc_fail_why(HERO_PROC_WHY_NO_TERMINAL, (int64_t)none);
        return -1;
    }
    pid_t front = tcgetpgrp((int)fd);
    int why = errno;
    int64_t row = 0;
    int64_t stage = 0;

    (void)hero_stream_release(terminal);
    if (front < 0) {
        hero_proc_terminal_refused(why, &row, &stage);

        if (row != 0) {
            hero_proc_fail_why(row, (int64_t)why);
            return -1;
        }
        return hero_proc_answered(HERO_PROC_OK, stage, (int64_t)why);
    }
    hero_proc_clear();
    return front == getpgrp() ? 1 : 0;
#endif
}

int64_t hero_proc_id(hero_proc *p) {
    hero_proc_slot *slot = hero_proc_take(p);

    if (slot == NULL) {
        return -1;
    }
    hero_proc_enter();
    int64_t id = slot->id;
    hero_proc_leave();

    if (hero_proc_done(slot)) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return -1;
    }
    hero_proc_clear();
    return id;
}

int64_t hero_proc_cpu(hero_proc *p, int64_t *user_ns, int64_t *system_ns) {
    if (user_ns != NULL) {
        *user_ns = -1;
    }
    if (system_ns != NULL) {
        *system_ns = -1;
    }
    hero_proc_slot *slot = hero_proc_take(p);

    if (slot == NULL) {
        return -1;
    }
    hero_proc_enter();
    if (slot->state == HERO_PROC_STATE_RUNNING) {
        hero_proc_look(slot);
    }
    uint8_t state = slot->state;
    int64_t in_user = slot->user_ns;
    int64_t in_system = slot->system_ns;
    int64_t lost = slot->lost;
    hero_proc_leave();

    if (hero_proc_done(slot)) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return -1;
    }
    if (state == HERO_PROC_STATE_RUNNING) {
        hero_proc_fail(HERO_PROC_RUNNING, 0);
        return -1;
    }
    if (state != HERO_PROC_STATE_ENDED) {
        hero_proc_failed_at(HERO_PROC_AT_WAIT, lost);
        return -1;
    }
    /* Windows' `GetProcessTimes` did not answer for a process seen to end:
     * the end is known, its time is not, and no row says so. */
    if (in_user < 0 || in_system < 0) {
        hero_proc_fail(HERO_PROC_OTHER, 0);
        return -1;
    }
    if (user_ns != NULL) {
        *user_ns = in_user;
    }
    if (system_ns != NULL) {
        *system_ns = in_system;
    }
    hero_proc_clear();
    return 0;
}

int64_t hero_proc_release(hero_proc *p) {
    hero_stream *left[3] = {NULL, NULL, NULL};

    hero_proc_enter();
    hero_proc_sweep();
    hero_proc_slot *slot = hero_proc_find(p);

    if (slot != NULL) {
        slot->closing = true;
        if (slot->busy == 0) {
            hero_proc_let_go(slot, left);
        }
    }
    hero_proc_leave();
    hero_proc_close_all(left);

    if (slot == NULL) {
        hero_proc_fail(HERO_PROC_NOT_OPEN, 0);
        return -1;
    }
    hero_proc_clear();
    return 0;
}

int64_t hero_proc_last_error(void) {
    return hero_proc_kind;
}

int64_t hero_proc_last_os_error(void) {
    return hero_proc_os;
}

int64_t hero_proc_last_found(void *buffer, uint64_t count) {
#if defined(_WIN32)
    (void)buffer;
    (void)count;
    return 0;
#else
    if (buffer != NULL && (uint64_t)hero_proc_found_length <= count) {
        memcpy(buffer, hero_proc_found, hero_proc_found_length);
    }
    return (int64_t)hero_proc_found_length;
#endif
}

/* -- the table's doors (lane b41-proctable) -------------------------------- */

int64_t hero_proc_last_why(void) {
    return hero_proc_why;
}

int64_t hero_proc_whys(void) {
    return (int64_t)HERO_PROC_REASONS;
}

int64_t hero_proc_why_at(int64_t row) {
    return row >= 0 && (uint64_t)row < HERO_PROC_REASONS ? hero_proc_reasons[row].why : 0;
}

int64_t hero_proc_why_of(int64_t stage, int64_t number) {
    return hero_proc_reason_of(stage, number);
}

int64_t hero_proc_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises) {
    const hero_proc_reason *row = hero_proc_row(why);

    if (row == NULL) {
        return -1;
    }
    if (stage != NULL) {
        *stage = row->stage;
    }
    if (number != NULL) {
        *number = row->number;
    }
    if (arises != NULL) {
        *arises = row->arises ? 1 : 0;
    }
    return row->kind;
}

int64_t hero_proc_why_words(int64_t why, int64_t number, const char *program, const char *found,
                            const char *folder, void *buffer, uint64_t count) {
    const hero_proc_reason *row = hero_proc_row(why);
    const int64_t none[HERO_PROC_FACTS] = {0};
    bool last = why == hero_proc_why;
    hero_proc_told told = {
        program != NULL ? program : "",
        found != NULL ? found : "",
        folder != NULL ? folder : "",
        last ? hero_proc_interpreter : "",
        number,
        last ? hero_proc_facts : none,
    };
    hero_proc_pen measure = {NULL, 0, 0};

    if (row == NULL) {
        return -1;
    }
    hero_proc_put_words(&measure, row, &told);
    if (buffer != NULL && measure.at <= count) {
        hero_proc_pen pen = {(char *)buffer, count, 0};

        hero_proc_put_words(&pen, row, &told);
    }
    return (int64_t)measure.at;
}
