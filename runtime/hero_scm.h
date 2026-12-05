/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_scm.h — the platform layer's half of a service installed: a service of
 * the Windows Service Control Manager created, started, stopped, asked and
 * deleted by another program (M-rebel-library, 2026-11-24; spec § 13). What
 * Go's `golang.org/x/sys/windows/svc/mgr` and Rust's `windows-service`
 * `ServiceManager` give a program; `hero_service.h` is the other half, the
 * program that is the service.
 *
 * A HEADER OF THE PLATFORM LAYER, AND NOT OF THE RUNTIME, as `hero_service.h`
 * is: its functions are defined in `platform/hero_scm.c`, a member of the
 * archive on every program's link line, which the linker takes only into a
 * program that calls one; a group binds them by naming this header,
 * `extern "hero_scm.h"`, with no `link` word and no flag. On Windows the
 * member links `advapi32`.
 *
 * NO CONDITIONAL BUT THE GUARD, AND NO PLATFORM TYPE: a group sees `int64_t`,
 * `uint64_t` and `const char *`, every text UTF-8, which the member turns into
 * the system's UTF-16 and back.
 *
 * ONLY WINDOWS HAS THE SERVICE CONTROL MANAGER. Every other system answers
 * `HERO_SCM_UNSUPPORTED` to everything but `hero_scm_supported` (0): systemd
 * and launchd are reached through their own programs, `systemctl` and
 * `launchctl`, by the package above this layer.
 *
 * WHAT A CALL WAITS FOR: nothing but the system's answer. A start or a stop
 * asks and returns; the package above asks `hero_scm_query` again until the
 * state it waits for comes or its limit passes, so no wait here is unbounded.
 *
 * EVERY FAILURE IS A VALUE, NEVER A FAULT: a call answers -1 and
 * `hero_scm_last_error()` names the kind, `hero_scm_last_why()` the reason,
 * a row of one table with its words (WHY A CALL FAILED, below),
 * `hero_scm_last_os_error()` the system's number, `hero_scm_last_message` the
 * system's own words, all of the calling thread. */

#ifndef HERO_SCM_H
#define HERO_SCM_H

#include <stdint.h>

/* The kinds of failure `hero_scm_last_error` answers. */
#define HERO_SCM_OK 0
/* An argument the layer refuses: a text that is not UTF-8, empty where a text
 * is owed or longer than the layer takes, a number out of its range, or a
 * name the system refuses as a service's. */
#define HERO_SCM_INVALID 1
/* This system has no Service Control Manager: it is not Windows. */
#define HERO_SCM_UNSUPPORTED 2
/* A service of that name is installed already (`ERROR_SERVICE_EXISTS`;
 * `ERROR_DUPLICATE_SERVICE_NAME` where another's display name is the name;
 * `ERROR_SERVICE_MARKED_FOR_DELETE` at an install, where it stands deleted
 * until its last handle is closed). */
#define HERO_SCM_EXISTS 3
/* No service of that name is installed (`ERROR_SERVICE_DOES_NOT_EXIST`). */
#define HERO_SCM_NOT_FOUND 4
/* The system refuses the program this (`ERROR_ACCESS_DENIED`): creating a
 * service, and by default starting, stopping or deleting one, asks an
 * administrator's rights; connecting and asking a service's state are every
 * signed-in user's by default. */
#define HERO_SCM_DENIED 5
/* The service is deleted already and goes once its last handle is closed
 * (`ERROR_SERVICE_MARKED_FOR_DELETE` at a start): it starts no more. */
#define HERO_SCM_MARKED 6
/* The service is between two states and takes no control now
 * (`ERROR_SERVICE_CANNOT_ACCEPT_CTRL`): asked again, it may. */
#define HERO_SCM_BUSY 7
/* The service, or another the manager waited on, did not answer in the time
 * the system allows (`ERROR_SERVICE_REQUEST_TIMEOUT`), at a start or a stop. */
#define HERO_SCM_TIMEOUT 8
/* No memory was left, the system's or the layer's own. */
#define HERO_SCM_LIMIT 9
/* The system refused for another reason: `hero_scm_last_os_error` holds its
 * number and `hero_scm_last_message` its words. */
#define HERO_SCM_OTHER 10
/* The program the service runs names nothing (`ERROR_PATH_NOT_FOUND` at a
 * start; lane b41-errno-sys, which found it told `HERO_SCM_OTHER`). */
#define HERO_SCM_NO_PROGRAM 11

/* WHY A CALL FAILED, ONE TABLE (lane b41-errno-sys, 2026-12-04; the shape of
 * `platform/hero_layer_reasons.h`). Every reason a call of this member fails
 * for once it has asked the system, and its own bounds, is a row of one table
 * in `platform/hero_scm.c`: its reason (`HERO_SCM_WHY_*`, the same number on
 * every platform), the stage it is met at, the system's number, its kind,
 * whether a call can meet it, and its words. The last failure's reason is
 * `hero_scm_last_why`; its kind is `hero_scm_last_error`'s. A refusal of an
 * argument (an empty name or command line, a number out of its range) has
 * none, and its kind says all of it. */

/* Where a call met its reason. */
/* Every stage: a reason worded the same wherever it is met. */
#define HERO_SCM_AT_EVERY 0
/* The layer's own bounds, before the system is asked: a row's number is 0. */
#define HERO_SCM_AT_LAYER 1
/* A text turned into the system's UTF-16 (`MultiByteToWideChar`). */
#define HERO_SCM_AT_TEXT 2
/* The manager opened to connect (`OpenSCManagerW`): a start, a stop, a
 * question, a removal. */
#define HERO_SCM_AT_CONNECT 3
/* The manager opened to create, and the service created (`OpenSCManagerW`,
 * `CreateServiceW`). */
#define HERO_SCM_AT_CREATE 4
/* The new service's description, its restarts on failure, and the flag that
 * counts an exit with a code other than 0 as a failure
 * (`ChangeServiceConfig2W`), each refused and the entry deleted again. */
#define HERO_SCM_AT_DESCRIBE 5
#define HERO_SCM_AT_RESTARTS 6
#define HERO_SCM_AT_COUNTED 7
/* The new entry deleted again after its configuration was refused, which the
 * system refused too (`DeleteService`). */
#define HERO_SCM_AT_UNDO 8
/* The service opened to start and started (`OpenServiceW`, `StartServiceW`). */
#define HERO_SCM_AT_START 9
/* The service opened to stop and asked to (`OpenServiceW`, `ControlService`). */
#define HERO_SCM_AT_STOP 10
/* The service opened to be asked and asked (`OpenServiceW`,
 * `QueryServiceStatusEx`, `QueryServiceConfigW`). */
#define HERO_SCM_AT_QUERY 11
/* The service opened to be deleted and deleted (`OpenServiceW`,
 * `DeleteService`). */
#define HERO_SCM_AT_DELETE 12

/* The reasons. Each says, in its row's words, the cause; the message Rebel's
 * face begins with names the service and the call. */
#define HERO_SCM_WHY_NO_MANAGER 1
#define HERO_SCM_WHY_NAME_LONG 2
#define HERO_SCM_WHY_DESCRIPTION_LONG 3
#define HERO_SCM_WHY_LINE_LONG 4
#define HERO_SCM_WHY_NO_ROOM 5
#define HERO_SCM_WHY_NO_SIZE 6
#define HERO_SCM_WHY_NO_MEMORY 7
#define HERO_SCM_WHY_BAD_HANDLE 8
#define HERO_SCM_WHY_BAD_NAME 9
#define HERO_SCM_WHY_NOT_INSTALLED 10
#define HERO_SCM_WHY_SHUTTING_DOWN 11
#define HERO_SCM_WHY_NO_DATABASE 12
#define HERO_SCM_WHY_NOT_UTF8 13
#define HERO_SCM_WHY_TEXT_ROOM 14
#define HERO_SCM_WHY_TEXT_FLAGS 15
#define HERO_SCM_WHY_TEXT_ARGUMENT 16
#define HERO_SCM_WHY_TEXT_REFUSED 17
#define HERO_SCM_WHY_CONNECT_DENIED 18
#define HERO_SCM_WHY_CONNECT_REFUSED 19
#define HERO_SCM_WHY_CREATE_DENIED 20
#define HERO_SCM_WHY_CIRCULAR 21
#define HERO_SCM_WHY_DUPLICATE_NAME 22
#define HERO_SCM_WHY_CREATE_ARGUMENT 23
#define HERO_SCM_WHY_BAD_ACCOUNT 24
#define HERO_SCM_WHY_EXISTS 25
#define HERO_SCM_WHY_CREATE_MARKED 26
#define HERO_SCM_WHY_CREATE_REFUSED 27
#define HERO_SCM_WHY_DESCRIBE_REFUSED 28
#define HERO_SCM_WHY_RESTARTS_REFUSED 29
#define HERO_SCM_WHY_COUNTED_REFUSED 30
#define HERO_SCM_WHY_UNDO_REFUSED 31
#define HERO_SCM_WHY_START_DENIED 32
#define HERO_SCM_WHY_NO_PROGRAM 33
#define HERO_SCM_WHY_RUNNING 34
#define HERO_SCM_WHY_LOCKED 35
#define HERO_SCM_WHY_DEPENDENCY_DELETED 36
#define HERO_SCM_WHY_DEPENDENCY_FAILED 37
#define HERO_SCM_WHY_DISABLED 38
#define HERO_SCM_WHY_LOGON 39
#define HERO_SCM_WHY_START_MARKED 40
#define HERO_SCM_WHY_NO_THREAD 41
#define HERO_SCM_WHY_START_TIMEOUT 42
#define HERO_SCM_WHY_START_REFUSED 43
#define HERO_SCM_WHY_STOP_DENIED 44
#define HERO_SCM_WHY_DEPENDENTS 45
#define HERO_SCM_WHY_CONTROL_ARGUMENT 46
#define HERO_SCM_WHY_NO_STOP 47
#define HERO_SCM_WHY_BETWEEN 48
#define HERO_SCM_WHY_NOT_ACTIVE 49
#define HERO_SCM_WHY_STOP_TIMEOUT 50
#define HERO_SCM_WHY_STOP_REFUSED 51
#define HERO_SCM_WHY_QUERY_DENIED 52
#define HERO_SCM_WHY_GREW 53
#define HERO_SCM_WHY_QUERY_ARGUMENT 54
#define HERO_SCM_WHY_QUERY_LEVEL 55
#define HERO_SCM_WHY_QUERY_REFUSED 56
#define HERO_SCM_WHY_DELETE_DENIED 57
#define HERO_SCM_WHY_DELETE_MARKED 58
#define HERO_SCM_WHY_DELETE_REFUSED 59

/* The states `hero_scm_query` answers, the system's own numbers
 * (`SERVICE_STOPPED` to `SERVICE_PAUSED`), which the member checks against
 * `winsvc.h` where it is compiled for Windows. */
#define HERO_SCM_STATE_STOPPED 1
#define HERO_SCM_STATE_START_PENDING 2
#define HERO_SCM_STATE_STOP_PENDING 3
#define HERO_SCM_STATE_RUNNING 4
#define HERO_SCM_STATE_CONTINUE_PENDING 5
#define HERO_SCM_STATE_PAUSE_PENDING 6
#define HERO_SCM_STATE_PAUSED 7

/* The longest name and description the member takes, in bytes of UTF-8: the
 * system's service name is at most 256 characters, and a description is held
 * to the same bound of the layer's so that no text is sized by its caller. */
#define HERO_SCM_NAME_MOST 256
#define HERO_SCM_TEXT_MOST 32768

/* 1 where this system has the Service Control Manager, else 0. */
int64_t hero_scm_supported(void);

/* Creates the service `name`, of its own process, run as the machine's own
 * account (LocalSystem), started by the system at boot where `at_boot` is 1
 * and only when asked where it is 0, its display name `name`, its description
 * `description` ("" for none), the command line `command_line` (the program's
 * path quoted where it holds a blank, then its arguments, as the C runtime
 * reads them back). Where `restart_delay_ms` is 0 or more the system restarts
 * the service that fails, after that many milliseconds, and counts as a
 * failure a stop the service reports with an exit code other than 0; where
 * it is -1 it restarts nothing. Answers 0, or -1 with nothing left behind: a
 * service made and then not configured is deleted again. */
int64_t hero_scm_install(const char *name, const char *description, const char *command_line, int64_t at_boot, int64_t restart_delay_ms);

/* Asks the system to start the service `name`. Answers 0 where the start was
 * asked, 1 where the service ran already, -1 on failure. */
int64_t hero_scm_start(const char *name);

/* Asks the service `name` to stop. Answers 0 where the stop was asked, 1
 * where it was stopped already, -1 on failure (`HERO_SCM_BUSY` while it is
 * stopping, and starting where the system answers so; `ControlService`'s
 * table of states says a service starting that accepts no stop yet answers
 * `ERROR_INVALID_SERVICE_CONTROL`, `HERO_SCM_OTHER`, its reason
 * `HERO_SCM_WHY_NO_STOP`). */
int64_t hero_scm_stop(const char *name);

/* What the service `name` is in: `*state` one of `HERO_SCM_STATE_*`, `*pid`
 * its process's id or 0, `*at_boot` 1 where the system starts it at boot,
 * `*exit_code` the code it last stopped with (its own code where it reported
 * one of its own, else the system's error number; 0 for none). Answers 0 or
 * -1; on -1 the four are left as they were. */
int64_t hero_scm_query(const char *name, int64_t *state, int64_t *pid, int64_t *at_boot, int64_t *exit_code);

/* Deletes the service `name`: the system removes it once no program holds a
 * handle of it and it has stopped. Answers 0, also where it was deleted
 * already and waits for its last handle, or -1. */
int64_t hero_scm_remove(const char *name);

/* The kind of the calling thread's last failure, one of `HERO_SCM_*`. */
int64_t hero_scm_last_error(void);

/* The system's number for the calling thread's last failure, 0 where the
 * layer refused it itself. */
int64_t hero_scm_last_os_error(void);

/* The system's words for that number, UTF-8 with no line end, written into
 * `buffer` where `n` holds them all; answers how many bytes they take, 0
 * where there are none. */
int64_t hero_scm_last_message(void *buffer, uint64_t n);

/* The reason of the last call's failure on this thread, a `HERO_SCM_WHY_*`
 * (above); 0 where the last call did not fail, or failed on an argument,
 * which no row holds. */
int64_t hero_scm_last_why(void);

/* How many rows the table holds on this platform, each a reason of its own,
 * and the reason at row `row`, from 0; 0 for a row past them. */
int64_t hero_scm_whys(void);
int64_t hero_scm_why_at(int64_t row);

/* The reason this member gives the platform's number `number` at the stage
 * `stage` (`HERO_SCM_AT_*`): the stage's row of that number, then the row
 * every stage shares, then the stage's last row. 0 for a stage this platform
 * does not meet. */
int64_t hero_scm_why_of(int64_t stage, int64_t number);

/* The kind of the reason `why` on this platform, and its stage, its number
 * (the system's; 0 at `HERO_SCM_AT_LAYER`; `INT64_MIN` where the row is its
 * stage's last, for every number) and 1 or 0 for whether a call of this
 * member can meet it, each set where its pointer is not NULL; -1 and nothing
 * set where this platform holds no row for it. */
int64_t hero_scm_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises);

/* The words of the reason `why`, the platform's number `number` in them, into
 * `buffer`, with no zero after them: answers their length in bytes, an answer
 * greater than `count` saying the buffer was short, which then holds nothing;
 * -1 where this platform holds no row for `why`. */
int64_t hero_scm_why_words(int64_t why, int64_t number, void *buffer, uint64_t count);

#endif
