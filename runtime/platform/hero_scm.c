/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_scm.c — a service of the Windows Service Control Manager
 * created, started, stopped, asked and deleted, behind `hero_scm.h`
 * (M-rebel-library, 2026-11-24; spec § 13).
 *
 * THE PROTOCOL, from `winsvc.h` as the toolchain's Windows headers declare it
 * and Microsoft's reference pages of the same calls: `OpenSCManagerW` opens
 * the manager with the rights a call needs and no more (connecting for every
 * call but the install, which creates); `CreateServiceW` writes the entry,
 * `ChangeServiceConfig2W` its description and its failure actions;
 * `StartServiceW` and `ControlService` ask and return, the state coming later;
 * `QueryServiceStatusEx` and `QueryServiceConfigW` read the state, the process
 * and the start type; `DeleteService` marks the entry deleted, which the
 * system removes once its last handle is closed.
 *
 * EACH CALL OPENS WHAT IT NEEDS AND CLOSES IT before it answers, so no handle
 * outlives a call and a program that holds none never keeps a deleted service
 * standing.
 *
 * AN INSTALL IS ONE STEP OR NOTHING: an entry created whose description or
 * failure actions the system then refuses is deleted again before the call
 * answers, so a failed install leaves no half-configured service behind.
 *
 * GetLastError IS READ AT ONCE after the call that failed, before any handle
 * is closed, since closing one may write it.
 *
 * EVERYTHING BUT WINDOWS answers `HERO_SCM_UNSUPPORTED`.
 *
 * EVERY FAILURE IS TOLD BY ITS REASON, a row of one table below
 * (`hero_scm_reasons`, lane b41-errno-sys, 2026-12-04): the stage it is met
 * at, the system's number, its kind and its words, the shape every member of
 * the layer shares (`platform/hero_layer_reasons.h`).
 */

#include "hero_scm.h"

#include "hero_layer_alloc.h"
#include "hero_layer_reasons.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsvc.h>
#if defined(_MSC_VER)
#pragma comment(lib, "advapi32.lib")
#endif
#endif

static _Thread_local int64_t hero_scm_kind;
static _Thread_local int64_t hero_scm_os;
/* The reason of the last failure, a row of `hero_scm_reasons` below, 0 for a
 * refusal of an argument. */
static _Thread_local int64_t hero_scm_why;

#if defined(_WIN32)
/* A refusal of an argument, which no row holds, or no failure at all; off
 * Windows every call fails for the one row there is. */
static void hero_scm_fail(int64_t kind, int64_t os) {
    hero_scm_kind = kind;
    hero_scm_os = os;
    hero_scm_why = 0;
}
#endif

/* -- why a call failed: the one table --------------------------------------- */

/* **EVERY REASON A CALL OF THIS MEMBER FAILS FOR, ITS KIND AND ITS WORDS, IN
 * ONE TABLE** (lane b41-errno-sys, 2026-12-04; the shape of
 * `platform/hero_layer_reasons.h`). Until then `hero_scm_kind_of` gave a
 * number its kind and Rebel's face one sentence per kind, so a stop that the
 * manager timed out read *the service did not answer its start*, a refused
 * question *which needs an administrator's rights* where every signed-in user
 * may ask by default, a service whose program is gone the bare *the system's
 * error 3*, a command line past the layer's bound *a text that is empty, too
 * long or not UTF-8*, the layer's own allocation *the system's error 0*, and
 * a refused description no step and no word of the entry deleted again. Each
 * row here is one reason, its stage, its number, its kind, whether a call can
 * meet it, and its words.
 *
 * THE SOURCES, READ 2026-12-04: Microsoft's pages of `OpenSCManagerW`
 * (updated 2024-11-20), `OpenServiceW` (2024-11-20), `CreateServiceW`
 * (2025-07-01), `ChangeServiceConfig2W` (2025-07-01, which names no code),
 * `StartServiceW` (2025-07-01), `ControlService` (2025-07-01, its table of
 * states and its 30 seconds), `QueryServiceStatusEx` (2025-07-01),
 * `QueryServiceConfigW` (2024-11-20), `DeleteService` (2025-07-01),
 * `MultiByteToWideChar` (2025-08-15) and Service Security and Access Rights
 * (2025-03-11, who may connect, create, start, stop, ask and delete by
 * default); the numbers mingw-w64's `winerror.h` as zig 0.15.2 carries it
 * (`logs/b41/errno-sys/inventory-scm-printing.md`, `logs/b41/errno-sys/scm/`).
 * Darwin and Linux have no Service Control Manager: their one row is the
 * layer's. `malloc` failing is the layer's own row, its `ENOMEM` never read.
 * Three codes the pages name are answers and never failures, kept as rows
 * that never arise: a start of a service that runs (1056), a stop of one that
 * is not running (1062), a deletion of one deleted already (1072). */
static const hero_reason hero_scm_reasons[] = {
#if defined(_WIN32)
    /* The layer's own bounds and refusals of the system's answers. */
    {HERO_SCM_WHY_NAME_LONG, HERO_SCM_AT_LAYER, HERO_SCM_INVALID, true, 0, HERO_REASON_NONE,
     "the name is longer than the 256 bytes of UTF-8 the layer takes for a service's name, which the system holds "
     "to 256 characters"},
    {HERO_SCM_WHY_DESCRIPTION_LONG, HERO_SCM_AT_LAYER, HERO_SCM_INVALID, true, 0, HERO_REASON_NONE,
     "the description is longer than the 32,768 bytes of UTF-8 the layer takes for one"},
    {HERO_SCM_WHY_LINE_LONG, HERO_SCM_AT_LAYER, HERO_SCM_INVALID, true, 0, HERO_REASON_NONE,
     "the command line, the program's path and its arguments quoted, is longer than the 32,768 bytes of UTF-8 the "
     "layer takes for one"},
    {HERO_SCM_WHY_NO_ROOM, HERO_SCM_AT_LAYER, HERO_SCM_LIMIT, true, 0, HERO_REASON_NONE,
     "the layer had no memory left for its copy of a text or of the service's configuration"},
    {HERO_SCM_WHY_NO_SIZE, HERO_SCM_AT_LAYER, HERO_SCM_OTHER, false, 0, HERO_REASON_NONE,
     "the system gave no size for the service's configuration when asked it with no room, which its page says it "
     "always gives"},
    /* Every stage. */
    {HERO_SCM_WHY_NO_MEMORY, HERO_SCM_AT_EVERY, HERO_SCM_LIMIT, true, ERROR_NOT_ENOUGH_MEMORY, ERROR_OUTOFMEMORY,
     "the system had no memory left to answer the call (system error {number})"},
    {HERO_SCM_WHY_BAD_HANDLE, HERO_SCM_AT_EVERY, HERO_SCM_OTHER, false, ERROR_INVALID_HANDLE, HERO_REASON_NONE,
     "the system was handed a handle that is not open, which this layer never hands it: each call opens the "
     "manager and the service it needs and closes them before it answers (system error {number})"},
    {HERO_SCM_WHY_BAD_NAME, HERO_SCM_AT_EVERY, HERO_SCM_INVALID, true, ERROR_INVALID_NAME, HERO_REASON_NONE,
     "the system refuses the name as a service's, which holds no slash of either kind and is at most 256 "
     "characters long (system error {number})"},
    {HERO_SCM_WHY_NOT_INSTALLED, HERO_SCM_AT_EVERY, HERO_SCM_NOT_FOUND, true, ERROR_SERVICE_DOES_NOT_EXIST,
     HERO_REASON_NONE, "no service of that name is installed (system error {number})"},
    {HERO_SCM_WHY_SHUTTING_DOWN, HERO_SCM_AT_EVERY, HERO_SCM_OTHER, true, ERROR_SHUTDOWN_IN_PROGRESS,
     HERO_REASON_NONE, "the system is shutting down (system error {number})"},
    {HERO_SCM_WHY_NO_DATABASE, HERO_SCM_AT_EVERY, HERO_SCM_OTHER, false, ERROR_DATABASE_DOES_NOT_EXIST,
     HERO_REASON_NONE,
     "the system has no service database of the name asked, which this layer never names: it opens the active one "
     "(system error {number})"},
    /* A text turned into UTF-16. */
    {HERO_SCM_WHY_NOT_UTF8, HERO_SCM_AT_TEXT, HERO_SCM_INVALID, true, ERROR_NO_UNICODE_TRANSLATION, HERO_REASON_NONE,
     "a text the layer was handed, the name, the description or the command line, is not UTF-8 (system error "
     "{number})"},
    {HERO_SCM_WHY_TEXT_ROOM, HERO_SCM_AT_TEXT, HERO_SCM_OTHER, false, ERROR_INSUFFICIENT_BUFFER, HERO_REASON_NONE,
     "the system was handed too little room for a text in UTF-16, which this layer sizes by asking the system "
     "first (system error {number})"},
    {HERO_SCM_WHY_TEXT_FLAGS, HERO_SCM_AT_TEXT, HERO_SCM_OTHER, false, ERROR_INVALID_FLAGS, HERO_REASON_NONE,
     "the system refused the flags of a text's conversion to UTF-16, which are the ones its page allows for UTF-8 "
     "(system error {number})"},
    {HERO_SCM_WHY_TEXT_ARGUMENT, HERO_SCM_AT_TEXT, HERO_SCM_OTHER, false, ERROR_INVALID_PARAMETER, HERO_REASON_NONE,
     "the system refused the arguments of a text's conversion to UTF-16, which this layer hands it valid (system "
     "error {number})"},
    {HERO_SCM_WHY_TEXT_REFUSED, HERO_SCM_AT_TEXT, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system could not turn a text into UTF-16 (system error {number})"},
    /* The manager opened to connect. */
    {HERO_SCM_WHY_CONNECT_DENIED, HERO_SCM_AT_CONNECT, HERO_SCM_DENIED, true, ERROR_ACCESS_DENIED, HERO_REASON_NONE,
     "the system refuses this program a connection to the Service Control Manager, which by default it grants "
     "every user signed in on this machine (system error {number})"},
    {HERO_SCM_WHY_CONNECT_REFUSED, HERO_SCM_AT_CONNECT, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused a connection to the Service Control Manager (system error {number})"},
    /* The manager opened to create, and the service created. */
    {HERO_SCM_WHY_CREATE_DENIED, HERO_SCM_AT_CREATE, HERO_SCM_DENIED, true, ERROR_ACCESS_DENIED, HERO_REASON_NONE,
     "the Service Control Manager lets administrators alone create a service, and this program does not run with "
     "an administrator's rights (system error {number})"},
    {HERO_SCM_WHY_CIRCULAR, HERO_SCM_AT_CREATE, HERO_SCM_OTHER, false, ERROR_CIRCULAR_DEPENDENCY, HERO_REASON_NONE,
     "the service would depend on itself through the services it depends on, and this layer names none (system "
     "error {number})"},
    {HERO_SCM_WHY_DUPLICATE_NAME, HERO_SCM_AT_CREATE, HERO_SCM_EXISTS, true, ERROR_DUPLICATE_SERVICE_NAME,
     HERO_REASON_NONE,
     "another service's name or display name is that name, and a display name is one service's alone (system "
     "error {number})"},
    /* The page names no parameter; which of this layer's would be refused
     * is a question, unrun. */
    {HERO_SCM_WHY_CREATE_ARGUMENT, HERO_SCM_AT_CREATE, HERO_SCM_OTHER, true, ERROR_INVALID_PARAMETER,
     HERO_REASON_NONE, "the system refused one of the new service's settings as invalid (system error {number})"},
    {HERO_SCM_WHY_BAD_ACCOUNT, HERO_SCM_AT_CREATE, HERO_SCM_OTHER, false, ERROR_INVALID_SERVICE_ACCOUNT,
     HERO_REASON_NONE,
     "the account the service would run as does not exist, and this layer names none: it runs the service as "
     "LocalSystem (system error {number})"},
    {HERO_SCM_WHY_EXISTS, HERO_SCM_AT_CREATE, HERO_SCM_EXISTS, true, ERROR_SERVICE_EXISTS, HERO_REASON_NONE,
     "a service of that name is installed already (system error {number})"},
    {HERO_SCM_WHY_CREATE_MARKED, HERO_SCM_AT_CREATE, HERO_SCM_EXISTS, true, ERROR_SERVICE_MARKED_FOR_DELETE,
     HERO_REASON_NONE,
     "a service of that name is installed already and marked for deletion: the system removes it once every "
     "program holding it lets it go, the Services console among them, and one of that name can be made then "
     "(system error {number})"},
    {HERO_SCM_WHY_CREATE_REFUSED, HERO_SCM_AT_CREATE, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to create the service (system error {number})"},
    /* The new service configured, each step refused and the entry deleted
     * again; the page names no code. */
    {HERO_SCM_WHY_DESCRIBE_REFUSED, HERO_SCM_AT_DESCRIBE, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused the service's description, and the entry it had just made was deleted again (system "
     "error {number})"},
    {HERO_SCM_WHY_RESTARTS_REFUSED, HERO_SCM_AT_RESTARTS, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused the service's restarts on failure, and the entry it had just made was deleted again "
     "(system error {number})"},
    {HERO_SCM_WHY_COUNTED_REFUSED, HERO_SCM_AT_COUNTED, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to count an exit with a code other than 0 as a failure, and the entry it had just made "
     "was deleted again (system error {number})"},
    {HERO_SCM_WHY_UNDO_REFUSED, HERO_SCM_AT_UNDO, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused part of the new service's configuration, then refused to delete the entry it had just "
     "made, which stands until it is removed; the deletion's error follows (system error {number})"},
    /* The service opened to start and started. */
    {HERO_SCM_WHY_START_DENIED, HERO_SCM_AT_START, HERO_SCM_DENIED, true, ERROR_ACCESS_DENIED, HERO_REASON_NONE,
     "the service's security does not let this program start it: by default it lets administrators and the "
     "system's own account alone (system error {number})"},
    /* The page names 3; whether the manager gives 2 for a program that is
     * gone, its folder standing, is a question, unrun: both are this row. */
    {HERO_SCM_WHY_NO_PROGRAM, HERO_SCM_AT_START, HERO_SCM_NO_PROGRAM, true, ERROR_PATH_NOT_FOUND,
     ERROR_FILE_NOT_FOUND,
     "the program the service runs, the path its command line begins with, names nothing on this machine (system "
     "error {number})"},
    {HERO_SCM_WHY_RUNNING, HERO_SCM_AT_START, HERO_SCM_OTHER, false, ERROR_SERVICE_ALREADY_RUNNING, HERO_REASON_NONE,
     "the service runs already, which this layer answers as a start made, never a failure (system error {number})"},
    {HERO_SCM_WHY_LOCKED, HERO_SCM_AT_START, HERO_SCM_OTHER, true, ERROR_SERVICE_DATABASE_LOCKED, HERO_REASON_NONE,
     "the Service Control Manager's database is locked while another program changes it (system error {number})"},
    {HERO_SCM_WHY_DEPENDENCY_DELETED, HERO_SCM_AT_START, HERO_SCM_OTHER, true, ERROR_SERVICE_DEPENDENCY_DELETED,
     HERO_REASON_NONE,
     "a service it depends on does not exist or is marked for deletion (system error {number})"},
    {HERO_SCM_WHY_DEPENDENCY_FAILED, HERO_SCM_AT_START, HERO_SCM_OTHER, true, ERROR_SERVICE_DEPENDENCY_FAIL,
     HERO_REASON_NONE, "a service it depends on failed to start (system error {number})"},
    {HERO_SCM_WHY_DISABLED, HERO_SCM_AT_START, HERO_SCM_OTHER, true, ERROR_SERVICE_DISABLED, HERO_REASON_NONE,
     "the service is disabled, and starts only once its start type is changed (system error {number})"},
    {HERO_SCM_WHY_LOGON, HERO_SCM_AT_START, HERO_SCM_OTHER, true, ERROR_SERVICE_LOGON_FAILED, HERO_REASON_NONE,
     "the account the service runs as could not log on, such as one without the right to log on as a service "
     "(system error {number})"},
    {HERO_SCM_WHY_START_MARKED, HERO_SCM_AT_START, HERO_SCM_MARKED, true, ERROR_SERVICE_MARKED_FOR_DELETE,
     HERO_REASON_NONE,
     "the service is marked for deletion and starts no more: the system removes it once every program holding it "
     "lets it go (system error {number})"},
    {HERO_SCM_WHY_NO_THREAD, HERO_SCM_AT_START, HERO_SCM_OTHER, true, ERROR_SERVICE_NO_THREAD, HERO_REASON_NONE,
     "the system could not make a thread for the service (system error {number})"},
    {HERO_SCM_WHY_START_TIMEOUT, HERO_SCM_AT_START, HERO_SCM_TIMEOUT, true, ERROR_SERVICE_REQUEST_TIMEOUT,
     HERO_REASON_NONE,
     "the service's program did not answer the system as a service does in the time it allows, or another service "
     "kept the Service Control Manager busy for 30 seconds (system error {number})"},
    {HERO_SCM_WHY_START_REFUSED, HERO_SCM_AT_START, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to start the service (system error {number})"},
    /* The service opened to stop and asked to. */
    {HERO_SCM_WHY_STOP_DENIED, HERO_SCM_AT_STOP, HERO_SCM_DENIED, true, ERROR_ACCESS_DENIED, HERO_REASON_NONE,
     "the service's security does not let this program stop it: by default it lets administrators and the "
     "system's own account alone (system error {number})"},
    {HERO_SCM_WHY_DEPENDENTS, HERO_SCM_AT_STOP, HERO_SCM_OTHER, true, ERROR_DEPENDENT_SERVICES_RUNNING,
     HERO_REASON_NONE,
     "other services that depend on it are running, and it stops only after them (system error {number})"},
    {HERO_SCM_WHY_CONTROL_ARGUMENT, HERO_SCM_AT_STOP, HERO_SCM_OTHER, false, ERROR_INVALID_PARAMETER,
     HERO_REASON_NONE,
     "the system refused the control as undefined, and this layer sends the stop it defines (system error "
     "{number})"},
    /* ControlService's table of states: a stop to a service that is
     * starting is sent where it accepts one, else refused with 1052. */
    {HERO_SCM_WHY_NO_STOP, HERO_SCM_AT_STOP, HERO_SCM_OTHER, true, ERROR_INVALID_SERVICE_CONTROL, HERO_REASON_NONE,
     "the service takes no stop now: it has not told the system it accepts one, as a service still starting may "
     "not have yet (system error {number})"},
    {HERO_SCM_WHY_BETWEEN, HERO_SCM_AT_STOP, HERO_SCM_BUSY, true, ERROR_SERVICE_CANNOT_ACCEPT_CTRL, HERO_REASON_NONE,
     "the service is between two states, starting or stopping, and takes no control until it reaches one (system "
     "error {number})"},
    {HERO_SCM_WHY_NOT_ACTIVE, HERO_SCM_AT_STOP, HERO_SCM_OTHER, false, ERROR_SERVICE_NOT_ACTIVE, HERO_REASON_NONE,
     "the service is not running, which this layer answers as a stop already made, never a failure (system error "
     "{number})"},
    {HERO_SCM_WHY_STOP_TIMEOUT, HERO_SCM_AT_STOP, HERO_SCM_TIMEOUT, true, ERROR_SERVICE_REQUEST_TIMEOUT,
     HERO_REASON_NONE,
     "the service, or another the Service Control Manager was waiting on, did not answer a control in the 30 "
     "seconds the manager waits (system error {number})"},
    {HERO_SCM_WHY_STOP_REFUSED, HERO_SCM_AT_STOP, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to ask the service to stop (system error {number})"},
    /* The service opened to be asked and asked. */
    {HERO_SCM_WHY_QUERY_DENIED, HERO_SCM_AT_QUERY, HERO_SCM_DENIED, true, ERROR_ACCESS_DENIED, HERO_REASON_NONE,
     "the service's security does not let this program read its state and configuration, which by default it lets "
     "every user signed in on this machine read (system error {number})"},
    {HERO_SCM_WHY_GREW, HERO_SCM_AT_QUERY, HERO_SCM_OTHER, true, ERROR_INSUFFICIENT_BUFFER, HERO_REASON_NONE,
     "the service's configuration grew each of the 4 times the layer asked its size and read it, another program "
     "changing it meanwhile (system error {number})"},
    {HERO_SCM_WHY_QUERY_ARGUMENT, HERO_SCM_AT_QUERY, HERO_SCM_OTHER, false, ERROR_INVALID_PARAMETER,
     HERO_REASON_NONE,
     "the system refused the room or the kind of answer asked, which this layer asks valid (system error "
     "{number})"},
    {HERO_SCM_WHY_QUERY_LEVEL, HERO_SCM_AT_QUERY, HERO_SCM_OTHER, false, ERROR_INVALID_LEVEL, HERO_REASON_NONE,
     "the system refused the kind of status asked, which this layer asks as its page defines (system error "
     "{number})"},
    {HERO_SCM_WHY_QUERY_REFUSED, HERO_SCM_AT_QUERY, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell the service's state or configuration (system error {number})"},
    /* The service opened to be deleted and deleted. */
    {HERO_SCM_WHY_DELETE_DENIED, HERO_SCM_AT_DELETE, HERO_SCM_DENIED, true, ERROR_ACCESS_DENIED, HERO_REASON_NONE,
     "the service's security does not let this program delete it: by default it lets administrators alone "
     "(system error {number})"},
    {HERO_SCM_WHY_DELETE_MARKED, HERO_SCM_AT_DELETE, HERO_SCM_MARKED, false, ERROR_SERVICE_MARKED_FOR_DELETE,
     HERO_REASON_NONE,
     "the service is marked for deletion already, which this layer answers as a deletion made, never a failure "
     "(system error {number})"},
    {HERO_SCM_WHY_DELETE_REFUSED, HERO_SCM_AT_DELETE, HERO_SCM_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to delete the service (system error {number})"},
#else
    /* No call is made: every door answers this before asking anything. */
    {HERO_SCM_WHY_NO_MANAGER, HERO_SCM_AT_LAYER, HERO_SCM_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "only Windows has the Service Control Manager"},
#endif
};

#define HERO_SCM_REASONS (sizeof hero_scm_reasons / sizeof hero_scm_reasons[0])

/* The failure of the reason `why`, the platform's number `os`: its row's
 * kind, `HERO_SCM_OTHER` where this platform holds no row for it. */
static void hero_scm_fail_why(int64_t why, int64_t os) {
    const hero_reason *row = hero_reason_row(hero_scm_reasons, HERO_SCM_REASONS, why);

    hero_scm_kind = row != NULL ? row->kind : HERO_SCM_OTHER;
    hero_scm_os = os;
    hero_scm_why = row != NULL ? why : 0;
}

/* The reason the platform's number `code` is at `stage`. */
static int64_t hero_scm_reason(int64_t stage, int64_t code) {
    return hero_reason_of(hero_scm_reasons, HERO_SCM_REASONS, stage, code);
}

int64_t hero_scm_last_error(void) {
    return hero_scm_kind;
}

int64_t hero_scm_last_os_error(void) {
    return hero_scm_os;
}

int64_t hero_scm_last_why(void) {
    return hero_scm_why;
}

int64_t hero_scm_whys(void) {
    return (int64_t)HERO_SCM_REASONS;
}

int64_t hero_scm_why_at(int64_t row) {
    return row >= 0 && (uint64_t)row < HERO_SCM_REASONS ? hero_scm_reasons[row].why : 0;
}

int64_t hero_scm_why_of(int64_t stage, int64_t number) {
    return hero_scm_reason(stage, number);
}

int64_t hero_scm_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises) {
    return hero_reason_kind(hero_reason_row(hero_scm_reasons, HERO_SCM_REASONS, why), stage, number, arises);
}

int64_t hero_scm_why_words(int64_t why, int64_t number, void *buffer, uint64_t count) {
    return hero_reason_words(hero_reason_row(hero_scm_reasons, HERO_SCM_REASONS, why), number, buffer, count);
}

#if !defined(_WIN32)

/* -- a system with no Service Control Manager -------------------------------- */

int64_t hero_scm_supported(void) {
    return 0;
}

int64_t hero_scm_install(const char *name, const char *description, const char *command_line, int64_t at_boot, int64_t restart_delay_ms) {
    (void)name;
    (void)description;
    (void)command_line;
    (void)at_boot;
    (void)restart_delay_ms;
    hero_scm_fail_why(HERO_SCM_WHY_NO_MANAGER, 0);
    return -1;
}

int64_t hero_scm_start(const char *name) {
    (void)name;
    hero_scm_fail_why(HERO_SCM_WHY_NO_MANAGER, 0);
    return -1;
}

int64_t hero_scm_stop(const char *name) {
    (void)name;
    hero_scm_fail_why(HERO_SCM_WHY_NO_MANAGER, 0);
    return -1;
}

int64_t hero_scm_query(const char *name, int64_t *state, int64_t *pid, int64_t *at_boot, int64_t *exit_code) {
    (void)name;
    (void)state;
    (void)pid;
    (void)at_boot;
    (void)exit_code;
    hero_scm_fail_why(HERO_SCM_WHY_NO_MANAGER, 0);
    return -1;
}

int64_t hero_scm_remove(const char *name) {
    (void)name;
    hero_scm_fail_why(HERO_SCM_WHY_NO_MANAGER, 0);
    return -1;
}

int64_t hero_scm_last_message(void *buffer, uint64_t n) {
    (void)buffer;
    (void)n;
    return 0;
}

#else

_Static_assert(HERO_SCM_STATE_STOPPED == SERVICE_STOPPED, "the state numbers are the system's");
_Static_assert(HERO_SCM_STATE_START_PENDING == SERVICE_START_PENDING, "the state numbers are the system's");
_Static_assert(HERO_SCM_STATE_STOP_PENDING == SERVICE_STOP_PENDING, "the state numbers are the system's");
_Static_assert(HERO_SCM_STATE_RUNNING == SERVICE_RUNNING, "the state numbers are the system's");
_Static_assert(HERO_SCM_STATE_CONTINUE_PENDING == SERVICE_CONTINUE_PENDING, "the state numbers are the system's");
_Static_assert(HERO_SCM_STATE_PAUSE_PENDING == SERVICE_PAUSE_PENDING, "the state numbers are the system's");
_Static_assert(HERO_SCM_STATE_PAUSED == SERVICE_PAUSED, "the state numbers are the system's");

/* The failure actions an install with a restart writes: a restart at each of
 * the first three failures, the count of failures set back to none after a
 * day without one, as `sc failure` is commonly given. What the system does at
 * a fourth failure inside that day is its own rule, unrun here. */
#define HERO_SCM_RESTARTS 3
#define HERO_SCM_RESET_SECONDS 86400

/* How many times the configuration of a service is asked its size and read
 * before a growth each time is told: another program changing it between the
 * two calls is a race the layer outlasts, never a failure at once. */
#define HERO_SCM_ASKS 4

/* Records the system's error `e`, met at `stage`, as the thread's failure: its
 * reason, a row of the table, and that row's kind. Answers -1. */
static int64_t hero_scm_failed_at(int64_t stage, DWORD e) {
    hero_scm_fail_why(hero_scm_reason(stage, (int64_t)e), (int64_t)e);
    return -1;
}

/* UTF-8 text of at most `most` bytes as a zero-ended wide string the caller
 * frees with `hero_layer_free`; NULL, the failure recorded, where it is longer
 * (the reason `too_long`), not UTF-8, or no memory is left. */
static wchar_t *hero_scm_wide(const char *text, size_t most, int64_t too_long) {
    size_t length = strlen(text);

    if (length > most) {
        hero_scm_fail_why(too_long, 0);
        return NULL;
    }
    int need = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, NULL, 0);

    if (need <= 0) {
        (void)hero_scm_failed_at(HERO_SCM_AT_TEXT, GetLastError());
        return NULL;
    }
    wchar_t *wide = (wchar_t *)hero_layer_alloc((size_t)need * sizeof(wchar_t));

    if (wide == NULL) {
        hero_scm_fail_why(HERO_SCM_WHY_NO_ROOM, 0);
        return NULL;
    }
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, wide, need) != need) {
        DWORD e = GetLastError();

        hero_layer_free(wide);
        (void)hero_scm_failed_at(HERO_SCM_AT_TEXT, e);
        return NULL;
    }
    return wide;
}

/* The name as a wide string, refused where it is empty (an argument, no
 * reason) or longer than the layer takes. */
static wchar_t *hero_scm_wide_name(const char *name) {
    if (name[0] == '\0') {
        hero_scm_fail(HERO_SCM_INVALID, 0);
        return NULL;
    }
    return hero_scm_wide(name, HERO_SCM_NAME_MOST, HERO_SCM_WHY_NAME_LONG);
}

/* The service `name` opened with `access` through a manager opened to
 * connect, a refusal of the service told at `stage`; NULL, the failure
 * recorded, where either refuses. The caller closes both, `*manager` too. */
static SC_HANDLE hero_scm_open(const char *name, DWORD access, int64_t stage, SC_HANDLE *manager) {
    wchar_t *wide = hero_scm_wide_name(name);

    *manager = NULL;
    if (wide == NULL) {
        return NULL;
    }
    SC_HANDLE m = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT);

    if (m == NULL) {
        (void)hero_scm_failed_at(HERO_SCM_AT_CONNECT, GetLastError());
        hero_layer_free(wide);
        return NULL;
    }
    SC_HANDLE s = OpenServiceW(m, wide, access);

    if (s == NULL) {
        (void)hero_scm_failed_at(stage, GetLastError());
        hero_layer_free(wide);
        (void)CloseServiceHandle(m);
        return NULL;
    }
    hero_layer_free(wide);
    *manager = m;
    return s;
}

static void hero_scm_close(SC_HANDLE service, SC_HANDLE manager) {
    (void)CloseServiceHandle(service);
    (void)CloseServiceHandle(manager);
}

int64_t hero_scm_supported(void) {
    return 1;
}

/* The description and the failure actions of the service `s` just created;
 * 0, or the system's error number with `*stage` the step it refused. */
static DWORD hero_scm_configure(SC_HANDLE s, wchar_t *description, int64_t restart_delay_ms, int64_t *stage) {
    if (description[0] != L'\0') {
        SERVICE_DESCRIPTIONW said;

        said.lpDescription = description;
        if (!ChangeServiceConfig2W(s, SERVICE_CONFIG_DESCRIPTION, &said)) {
            *stage = HERO_SCM_AT_DESCRIBE;
            return GetLastError();
        }
    }
    if (restart_delay_ms < 0) {
        return 0;
    }
    SC_ACTION actions[HERO_SCM_RESTARTS];

    for (int i = 0; i < HERO_SCM_RESTARTS; i += 1) {
        actions[i].Type = SC_ACTION_RESTART;
        actions[i].Delay = (DWORD)restart_delay_ms;
    }
    SERVICE_FAILURE_ACTIONSW failing;

    memset(&failing, 0, sizeof failing);
    failing.dwResetPeriod = HERO_SCM_RESET_SECONDS;
    failing.lpRebootMsg = NULL;
    failing.lpCommand = NULL;
    failing.cActions = HERO_SCM_RESTARTS;
    failing.lpsaActions = actions;
    if (!ChangeServiceConfig2W(s, SERVICE_CONFIG_FAILURE_ACTIONS, &failing)) {
        *stage = HERO_SCM_AT_RESTARTS;
        return GetLastError();
    }
    SERVICE_FAILURE_ACTIONS_FLAG counted;

    counted.fFailureActionsOnNonCrashFailures = TRUE;
    if (!ChangeServiceConfig2W(s, SERVICE_CONFIG_FAILURE_ACTIONS_FLAG, &counted)) {
        *stage = HERO_SCM_AT_COUNTED;
        return GetLastError();
    }
    return 0;
}

int64_t hero_scm_install(const char *name, const char *description, const char *command_line, int64_t at_boot, int64_t restart_delay_ms) {
    if ((at_boot != 0 && at_boot != 1) || restart_delay_ms < -1 || restart_delay_ms > (int64_t)UINT32_MAX || command_line[0] == '\0') {
        hero_scm_fail(HERO_SCM_INVALID, 0);
        return -1;
    }
    wchar_t *wide_name = hero_scm_wide_name(name);

    if (wide_name == NULL) {
        return -1;
    }
    wchar_t *wide_description = hero_scm_wide(description, HERO_SCM_TEXT_MOST, HERO_SCM_WHY_DESCRIPTION_LONG);

    if (wide_description == NULL) {
        hero_layer_free(wide_name);
        return -1;
    }
    wchar_t *wide_line = hero_scm_wide(command_line, HERO_SCM_TEXT_MOST, HERO_SCM_WHY_LINE_LONG);

    if (wide_line == NULL) {
        hero_layer_free(wide_name);
        hero_layer_free(wide_description);
        return -1;
    }
    int64_t answer = 0;
    SC_HANDLE m = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT | SC_MANAGER_CREATE_SERVICE);

    if (m == NULL) {
        answer = hero_scm_failed_at(HERO_SCM_AT_CREATE, GetLastError());
    } else {
        /* SERVICE_START beside the configuration: failure actions that
         * restart are written only through a handle that may start. */
        SC_HANDLE s = CreateServiceW(
            m, wide_name, wide_name, SERVICE_CHANGE_CONFIG | SERVICE_START | SERVICE_QUERY_STATUS | DELETE,
            SERVICE_WIN32_OWN_PROCESS, at_boot == 1 ? SERVICE_AUTO_START : SERVICE_DEMAND_START,
            SERVICE_ERROR_NORMAL, wide_line, NULL, NULL, NULL, NULL, NULL
        );

        if (s == NULL) {
            answer = hero_scm_failed_at(HERO_SCM_AT_CREATE, GetLastError());
        } else {
            int64_t step = HERO_SCM_AT_DESCRIBE;
            DWORD refused = hero_scm_configure(s, wide_description, restart_delay_ms, &step);

            /* The entry goes again, so nothing half configured stands; where
             * the system refuses that too, the reason says the entry stands,
             * whatever its number, and the number is the deletion's. */
            if (refused != 0) {
                BOOL undone = DeleteService(s);
                DWORD e = undone ? 0 : GetLastError();

                if (undone || e == ERROR_SERVICE_MARKED_FOR_DELETE) {
                    answer = hero_scm_failed_at(step, refused);
                } else {
                    hero_scm_fail_why(HERO_SCM_WHY_UNDO_REFUSED, (int64_t)e);
                    answer = -1;
                }
            }
            (void)CloseServiceHandle(s);
        }
        (void)CloseServiceHandle(m);
    }
    hero_layer_free(wide_name);
    hero_layer_free(wide_description);
    hero_layer_free(wide_line);
    if (answer == 0) {
        hero_scm_fail(HERO_SCM_OK, 0);
    }
    return answer;
}

int64_t hero_scm_start(const char *name) {
    SC_HANDLE m;
    SC_HANDLE s = hero_scm_open(name, SERVICE_START, HERO_SCM_AT_START, &m);

    if (s == NULL) {
        return -1;
    }
    int64_t answer = 0;

    if (!StartServiceW(s, 0, NULL)) {
        DWORD e = GetLastError();

        answer = e == ERROR_SERVICE_ALREADY_RUNNING ? 1 : hero_scm_failed_at(HERO_SCM_AT_START, e);
    }
    hero_scm_close(s, m);
    if (answer >= 0) {
        hero_scm_fail(HERO_SCM_OK, 0);
    }
    return answer;
}

int64_t hero_scm_stop(const char *name) {
    SC_HANDLE m;
    SC_HANDLE s = hero_scm_open(name, SERVICE_STOP, HERO_SCM_AT_STOP, &m);

    if (s == NULL) {
        return -1;
    }
    int64_t answer = 0;
    SERVICE_STATUS status;

    if (!ControlService(s, SERVICE_CONTROL_STOP, &status)) {
        DWORD e = GetLastError();

        answer = e == ERROR_SERVICE_NOT_ACTIVE ? 1 : hero_scm_failed_at(HERO_SCM_AT_STOP, e);
    }
    hero_scm_close(s, m);
    if (answer >= 0) {
        hero_scm_fail(HERO_SCM_OK, 0);
    }
    return answer;
}

/* 1 where the service `s` is started by the system at boot, 0 where not, -1
 * with the failure recorded. The configuration is asked its size, then read
 * into that much room, again while it grows between the two, at most
 * `HERO_SCM_ASKS` times. */
static int64_t hero_scm_starts_at_boot(SC_HANDLE s) {
    DWORD e = ERROR_INSUFFICIENT_BUFFER;

    for (int ask = 0; ask < HERO_SCM_ASKS; ask += 1) {
        DWORD need = 0;

        if (QueryServiceConfigW(s, NULL, 0, &need)) {
            hero_scm_fail_why(HERO_SCM_WHY_NO_SIZE, 0);
            return -1;
        }
        e = GetLastError();
        if (e != ERROR_INSUFFICIENT_BUFFER) {
            return hero_scm_failed_at(HERO_SCM_AT_QUERY, e);
        }
        if (need == 0) {
            hero_scm_fail_why(HERO_SCM_WHY_NO_SIZE, 0);
            return -1;
        }
        QUERY_SERVICE_CONFIGW *config = (QUERY_SERVICE_CONFIGW *)hero_layer_alloc(need);

        if (config == NULL) {
            hero_scm_fail_why(HERO_SCM_WHY_NO_ROOM, 0);
            return -1;
        }
        if (QueryServiceConfigW(s, config, need, &need)) {
            int64_t at_boot = config->dwStartType == SERVICE_AUTO_START ? 1 : 0;

            hero_layer_free(config);
            return at_boot;
        }
        e = GetLastError();
        hero_layer_free(config);
        if (e != ERROR_INSUFFICIENT_BUFFER) {
            return hero_scm_failed_at(HERO_SCM_AT_QUERY, e);
        }
    }
    return hero_scm_failed_at(HERO_SCM_AT_QUERY, e);
}

int64_t hero_scm_query(const char *name, int64_t *state, int64_t *pid, int64_t *at_boot, int64_t *exit_code) {
    SC_HANDLE m;
    SC_HANDLE s = hero_scm_open(name, SERVICE_QUERY_STATUS | SERVICE_QUERY_CONFIG, HERO_SCM_AT_QUERY, &m);

    if (s == NULL) {
        return -1;
    }
    SERVICE_STATUS_PROCESS status;
    DWORD got = 0;

    if (!QueryServiceStatusEx(s, SC_STATUS_PROCESS_INFO, (LPBYTE)&status, sizeof status, &got)) {
        int64_t answer = hero_scm_failed_at(HERO_SCM_AT_QUERY, GetLastError());

        hero_scm_close(s, m);
        return answer;
    }
    int64_t boot = hero_scm_starts_at_boot(s);

    hero_scm_close(s, m);
    if (boot < 0) {
        return -1;
    }
    *state = (int64_t)status.dwCurrentState;
    *pid = (int64_t)status.dwProcessId;
    *at_boot = boot;
    *exit_code = status.dwWin32ExitCode == ERROR_SERVICE_SPECIFIC_ERROR ? (int64_t)status.dwServiceSpecificExitCode
                                                                         : (int64_t)status.dwWin32ExitCode;
    hero_scm_fail(HERO_SCM_OK, 0);
    return 0;
}

int64_t hero_scm_remove(const char *name) {
    SC_HANDLE m;
    SC_HANDLE s = hero_scm_open(name, DELETE, HERO_SCM_AT_DELETE, &m);

    if (s == NULL) {
        return -1;
    }
    int64_t answer = 0;

    if (!DeleteService(s)) {
        DWORD e = GetLastError();

        answer = e == ERROR_SERVICE_MARKED_FOR_DELETE ? 0 : hero_scm_failed_at(HERO_SCM_AT_DELETE, e);
    }
    hero_scm_close(s, m);
    if (answer == 0) {
        hero_scm_fail(HERO_SCM_OK, 0);
    }
    return answer;
}

int64_t hero_scm_last_message(void *buffer, uint64_t n) {
    int64_t os = hero_scm_os;
    wchar_t wide[512];

    if (os <= 0 || os > (int64_t)UINT32_MAX) {
        return 0;
    }
    DWORD got = FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, (DWORD)os, 0, wide, (DWORD)(sizeof wide / sizeof wide[0]), NULL);

    while (got > 0 && (wide[got - 1] == L'\r' || wide[got - 1] == L'\n' || wide[got - 1] == L' ')) {
        got -= 1;
    }
    if (got == 0) {
        return 0;
    }
    int bytes = WideCharToMultiByte(CP_UTF8, 0, wide, (int)got, NULL, 0, NULL, NULL);

    if (bytes <= 0) {
        return 0;
    }
    if (buffer != NULL && n >= (uint64_t)bytes) {
        (void)WideCharToMultiByte(CP_UTF8, 0, wide, (int)got, (char *)buffer, (int)bytes, NULL, NULL);
    }
    return bytes;
}

#endif
