/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_sys.c — the platform layer's questions about the machine and
 * the process, one member of the archive the compiler puts on every program's
 * link line (M-rebel-library; `compiler/cli/layer.hero` builds, keys and
 * links it). Its header, `hero_sys.h`, says what each function answers; this
 * file says how each platform gets there.
 *
 * ITS OWN HEADER FIRST (held by the net's `runtime` suite), so an arm that
 * defines another signature than the header's is `conflicting types` where
 * it is compiled. It is also why no feature macro stands above the include:
 * on Linux the member is compiled as the runtime is, `-std=gnu11`, whose
 * default names are enough for everything below but `sched_getaffinity`,
 * which is asked of the kernel by its number instead.
 *
 * NOTHING SURVIVES BETWEEN CALLS BUT THE LAST ERROR, which is per thread: no
 * table, no lock and no allocation (the runtime's allocator is reached only
 * through `parts/alloc.c`, the net's `runtime` suite, rule 1). Every answer
 * is written straight into the caller's buffer, through `hero_sys_put`,
 * which counts every byte of the answer and writes only those that fit.
 *
 * THE GROUPS ARE WIDENED WHERE THEY LAND. POSIX hands `gid_t`s, four bytes
 * each, and the header promises `int64_t`s; with no allocation and a list
 * that may hold 65,536 ids on Linux, the system writes them into the
 * caller's own buffer, which is at least twice the room they take, and they
 * are widened in place from the last to the first, each read and written
 * through `memcpy`, so no id is read as a type it was not written as and
 * none is overwritten before it is read.
 *
 * WINDOWS' TEXT IS ENCODED HERE, NOT BY `WideCharToMultiByte`, which replaces
 * a unit that is half of no pair or refuses the whole text: `hero_sys_wide`
 * writes such a unit as UTF-8's rule gives its number, so nothing is
 * replaced, one bad name hides no other, and the caller's own validation
 * refuses exactly that text (`hero_sys.h`, THE FILL FORM).
 */

#include "hero_sys.h"

/* A file of `/proc` read whole and given back before the call returns, through
 * `parts/alloc.c`, the single allocation point (design.md §4.20). */
#include "hero_layer_alloc.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#if defined(_WIN32)
/* Before `windows.h`, which otherwise reads the older `winsock.h`, whose names
 * `iphlpapi.h`'s own headers define again; `ws2tcpip.h` reads `ws2ipdef.h`,
 * without which `iphlpapi.h` declares no `MIB_IF_ROW2` (round 5, the order
 * `hero_net.c` reads them in). */
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <bcrypt.h>
#include <objbase.h>
#include <shlobj.h>
#include <tlhelp32.h>
#include <wchar.h>
/* A process's memory (`K32GetProcessMemoryInfo`, in `kernel32` since
 * Windows 7) and the interfaces' counters (`GetIfTable2`), round 5. */
#include <psapi.h>
#include <iphlpapi.h>
/* The libraries the member needs, named by the member, as `hero_net.c` names
 * `ws2_32`: the request travels in the object, and the linker reads it only
 * where it takes this member, so a program that asks nothing of this header
 * links none of them. `bcrypt` holds the random generator, `shell32` the
 * known folders, `ole32` the call that gives a known folder's path back, and
 * `uuid` the folders' ids. MSVC's word; a MinGW target links them by `-l`. */
#if defined(_MSC_VER)
#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "uuid.lib")
/* `GetUserNameW`, as `parts/replace.c` names it for `GetFileSecurityW`. */
#pragma comment(lib, "advapi32.lib")
/* `GetIfTable2` and `FreeMibTable`, for `hero_sys_network_counters` alone
 * (round 5). */
#pragma comment(lib, "iphlpapi.lib")
#endif
#else
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <pwd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/random.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <signal.h>
#include <spawn.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <unistd.h>
/* The environment's list: a global of the C library, which a program
 * declares itself (POSIX); on Darwin a library may not name it, and
 * `_NSGetEnviron()` answers where it is. */
#if defined(__APPLE__)
#include <crt_externs.h>
#else
extern char **environ;
#endif
#if defined(__linux__)
#include <sys/syscall.h>
#endif
/* The machine's memory: Darwin's counters of pages and its `sysctl`, and
 * Linux's `/proc/meminfo` with `sysinfo` behind it. */
#if defined(__APPLE__)
#include <mach/mach.h>
#include <sys/sysctl.h>
#endif
#if defined(__linux__)
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/sysinfo.h>
#endif
/* What a monitor reads (round 5): on Darwin a process's task by its id, the
 * clock that counts its time, and the interfaces' list and their MIB. */
#if defined(__APPLE__)
#include <libproc.h>
#include <mach/mach_time.h>
#include <sys/socket.h>
#include <net/if.h>
#include <net/if_mib.h>
#endif
#endif

/* The layer's one shape of a table of reasons, after the member's own
 * header. */
#include "hero_layer_reasons.h"
/* The page's size, the runtime's one reading of it (defect 3108). */
#include "hero_layer_page.h"

/* The room a host name is read into: POSIX promises at most 255 bytes, and a
 * DNS name has at most 255. */
#define HERO_SYS_NAME_ROOM 1024

static _Thread_local int64_t hero_sys_kind;
static _Thread_local int64_t hero_sys_os;
/* The reason of the last failure, a row of `hero_sys_reasons` below, 0 for a
 * refusal of an argument. */
static _Thread_local int64_t hero_sys_why;

static void hero_sys_fine(void) {
    hero_sys_kind = HERO_SYS_OK;
    hero_sys_os = 0;
    hero_sys_why = 0;
}

/* A refusal of an argument, which no row holds: a NULL buffer with a count,
 * a NULL pointer, an empty target, a count past 63 bits, an id below 1. Its
 * kind is the whole of it. */
static int64_t hero_sys_fail(int64_t kind, int64_t os) {
    hero_sys_kind = kind;
    hero_sys_os = os;
    hero_sys_why = 0;
    return -1;
}

/* -- why a call failed: the one table ---------------------------------------- */

/* **EVERY REASON A CALL OF THIS MEMBER FAILS FOR, ITS KIND AND ITS WORDS, IN
 * ONE TABLE** (lane b41-errno-sys, 2026-12-05; lane b41-errno-net's shape,
 * `platform/hero_layer_reasons.h`). Until then `hero_sys_kind_of` gave a
 * number its kind and Rebel's face one sentence for all of them, *the system
 * refused it (code, its number N)*, which named the object and never the
 * cause: a launcher's exit status read as an `errno` (Darwin's `open` ending
 * 1 for a path gone, *its number 1*), a URL of 1.1 MB refused `E2BIG` told
 * `failed` and echoed whole, a process ended and not yet waited for *no
 * process has the id*, another user's *the system refused it (permission,
 * its number 1)*, a time past 63 bits `limit`, xdg-open's 2 `not_found`
 * where a path names nothing, Windows' first call of its list of processes
 * failing *not_found, its number 0*, and on Linux a `/proc` not mounted, or
 * one whose `hidepid` hides another user's process, *no process has the
 * id*. Each row here is one reason, its stage, its number, its kind, whether
 * a call can meet it, and its words.
 *
 * THE SOURCES, READ 2026-12-04 AND 05. Darwin: the macOS 27.2.1 SDK's pages
 * (build 26B131): gethostname(3) (August 18, 2003), getgroups(2) (October 28,
 * 2011), sysconf(3) (December 14, 2006), getpwent(3) (October 26, 2011),
 * confstr(3) (June 18, 2001), posix_spawn(2) (November 2, 2010), fork(2)
 * (June 4, 1993), posix_spawnattr_init(3) and posix_spawn_file_actions_init(3)
 * (August 22, 2007), wait(2) (April 19, 1994), open(1) (April 14, 2017, which
 * names no exit status: 1 measured, os.ledger), getentropy(2) (October 2,
 * 2015), ioctl(2) (December 11, 1993) and tty(4) (August 14, 1992), uname(3)
 * (January 4, 1994), getrusage(2) (June 4, 1993), getloadavg(3) (June 4,
 * 1993), sysctl(3) (July 9, 2026), if_nametoindex(3) (November 23, 2005); the
 * Mach calls and `proc_pidinfo` have no page, `libproc.h` and the headers
 * name no error. Linux: man-pages 6.9.1 in the image `heroes-linux-gtk:arm64`
 * (Debian 13.8): gethostname(2), getgroups(2), sysconf(3), getpwnam(3),
 * posix_spawn(3), fork(2), clone(2), execve(2), wait(2), realpath(3),
 * getentropy(3), ioctl(2), ioctl_tty(2), uname(2), getrusage(2),
 * getloadavg(3), sysinfo(2), open(2), read(2), proc(5) and its `hidepid`,
 * proc_stat(5), proc_pid_stat(5), proc_pid_statm(5), proc_pid_smaps(5),
 * proc_pid_net(5); xdg-utils 1.0's xdg-open(1) (11/29/2024), whose EXIT
 * CODES are 1 a command line's syntax, 2 a file not there, 3 no tool found,
 * 4 the action failed, and posix_spawn(3)'s 127 of a child that could not
 * run. Windows: Microsoft's pages, read 2026-12-05 (their *updated* line):
 * ShellExecuteW (2025-07-08), SHGetKnownFolderPath (2025-10-31) and
 * KNOWN_FOLDER_FLAG (2024-02-22: without `KF_FLAG_DONT_VERIFY` a folder
 * *absent or inaccessible* is a failure code), GetStdHandle (2021-12-30),
 * GetConsoleScreenBufferInfo (2021-02-12), OpenProcess (2025-07-01),
 * GetIfTable2 (2024-02-22), BCryptGenRandom (2025-07-22),
 * SHParseDisplayName and ILCreateFromPathW (2025-07-01), RtlGetVersion
 * (2024-02-22: *returns STATUS_SUCCESS*), GetUserNameW (2024-11-20: UNLEN,
 * 256 in `lmcons.h`), Process32FirstW (2024-11-20), CreateToolhelp32Snapshot
 * (2024-02-22), GetEnvironmentStringsW (2024-11-20), MultiByteToWideChar
 * (2025-08-15), GetFullPathNameW (2025-07-01), SHOpenFolderAndSelectItems
 * (2025-07-01), GlobalMemoryStatusEx (2025-07-01), GetSystemTimes
 * (2025-08-15), GetComputerNameExW (2025-07-01), GetActiveProcessorCount
 * (2024-02-22); the numbers mingw-w64's `winerror.h`, `shellapi.h` and
 * `lmcons.h` as zig 0.15.2 carries them. The shell's calls and
 * GetFullPathNameW name no error by number: their rows read the Windows
 * error an `HRESULT` or `GetLastError` carries by that error's own meaning
 * in `winerror.h`, and which number each call answers is unrun.
 *
 * MEASURED: on this Mac, Darwin 27.2.1, through `os`
 * (`logs/b41/errno-sys/sys/shapes/`): a URL of 1,100,020 bytes `E2BIG`;
 * `open` and `open -R` of a path nobody has exit status 1; `proc_pidinfo` of
 * an id no process ever held and of a child ended and not yet waited for
 * `ESRCH`, of launchd as another user `EPERM`; the standard output a file
 * `ENOTTY`. In the image, as nobody with no desktop and no session bus:
 * xdg-open of a missing file 2, of a file and of a URL with no program to
 * open them 3, with no argument 1; dbus-send with no session bus 1.
 *
 * NOT ROWS, told by their stage's last row with their number: the reasons
 * of a call this member makes only to set what it never sets (gethostname's
 * and getgroups' `EPERM` of `sethostname` and `setgroups`, sysctl's `EPERM`
 * of a value written), clone(2)'s of namespaces and cgroups this member asks
 * none of (`EEXIST`, `EBUSY`, `EOPNOTSUPP`, `EUSERS`, `ENOSPC`), fork(2)'s
 * `ERESTARTNOINTR`, seen only under a tracer, waitpid's `ESRCH` of a pid of
 * `INT_MIN`, and on Darwin `EPERM` of `posix_spawn`, which its page does not
 * list. A Linux `ENOENT` of `getpwuid_r` and the others its page lists as
 * *not found* (`ESRCH`, `EBADF`, `EPERM`) is no record found, told as one. */
#define HERO_SYS_REASON_E_FAIL ((int64_t)0x80004005u - (int64_t)0x100000000)
#define HERO_SYS_REASON_STATUS_INVALID_HANDLE ((int64_t)0xC0000008u - (int64_t)0x100000000)
#define HERO_SYS_REASON_STATUS_INVALID_PARAMETER ((int64_t)0xC000000Du - (int64_t)0x100000000)

static const hero_reason hero_sys_reasons[] = {
    /* The layer's own bounds and findings, every platform. */
    {HERO_SYS_WHY_ANSWER_LONG, HERO_SYS_AT_LAYER, HERO_SYS_DOES_NOT_FIT, false, 0, HERO_REASON_NONE,
     "the answer is longer than a count of 63 bits holds, which no answer of the system's is"},
    {HERO_SYS_WHY_TOO_LARGE, HERO_SYS_AT_LAYER, HERO_SYS_DOES_NOT_FIT, true, 0, HERO_REASON_NONE,
     "the system answered a number larger than the 63 bits this layer answers it in hold"},
    {HERO_SYS_WHY_UNREADABLE, HERO_SYS_AT_LAYER, HERO_SYS_OTHER, false, 0, HERO_REASON_NONE,
     "the system answered in a form this layer does not read, which its pages never give"},
#if !defined(__APPLE__)
    {HERO_SYS_WHY_NO_ROOM, HERO_SYS_AT_LAYER, HERO_SYS_LIMIT, true, 0, HERO_REASON_NONE,
     "the system had no memory left for the room this layer keeps for what it hands the system or reads from it"},
#endif
#if defined(_WIN32)
    {HERO_SYS_WHY_NO_USER_IDS, HERO_SYS_AT_LAYER, HERO_SYS_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "Windows numbers no users and no groups: it names each by a security identifier"},
    {HERO_SYS_WHY_PARENT_UNLISTED, HERO_SYS_AT_LAYER, HERO_SYS_NOT_FOUND, false, 0, HERO_REASON_NONE,
     "this process is not in the system's list of the running processes, which names every one, this one "
     "among them"},
    {HERO_SYS_WHY_NAME_NO_RECORD, HERO_SYS_AT_LAYER, HERO_SYS_NOT_FOUND, false, 0, HERO_REASON_NONE,
     "the system named this thread's user with an empty name, which no Windows user has"},
    {HERO_SYS_WHY_RUNTIME_NONE, HERO_SYS_AT_LAYER, HERO_SYS_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "Windows keeps no folder of a user's own sockets, pipes and locks"},
    {HERO_SYS_WHY_PROCESS_ID_LARGE, HERO_SYS_AT_LAYER, HERO_SYS_INVALID, true, 0, HERO_REASON_NONE,
     "no process has an id this large: Windows' ids are below 4,294,967,296"},
    {HERO_SYS_WHY_TERMINAL_SIZELESS, HERO_SYS_AT_LAYER, HERO_SYS_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "the standard output is a console whose window tells no size: its width or its height is 0"},
    {HERO_SYS_WHY_TERMINAL_NO_OUTPUT, HERO_SYS_AT_LAYER, HERO_SYS_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "this program was started without a standard output"},
    {HERO_SYS_WHY_LOAD_WINDOWS, HERO_SYS_AT_LAYER, HERO_SYS_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "Windows keeps no average of the processes waiting to run"},

    /* Every stage. */
    {HERO_SYS_WHY_NO_MEMORY, HERO_SYS_AT_EVERY, HERO_SYS_LIMIT, true, ERROR_NOT_ENOUGH_MEMORY, ERROR_OUTOFMEMORY,
     "the system had no memory left for the call (system error {number})"},
    {HERO_SYS_WHY_BAD_DESCRIPTOR, HERO_SYS_AT_EVERY, HERO_SYS_OTHER, false, ERROR_INVALID_HANDLE, HERO_REASON_NONE,
     "the system was handed a handle that is not open, which this layer never hands it (system error {number})"},
    {HERO_SYS_WHY_BAD_ARGUMENT, HERO_SYS_AT_EVERY, HERO_SYS_OTHER, false, ERROR_INVALID_PARAMETER, HERO_REASON_NONE,
     "the system refused an argument this layer hands it valid (system error {number})"},

    /* The host's name: `GetComputerNameExW`, into 1,024 characters. */
    {HERO_SYS_WHY_HOST_LONG, HERO_SYS_AT_HOST, HERO_SYS_LIMIT, false, ERROR_MORE_DATA, HERO_REASON_NONE,
     "the host name is longer than the 1,024 characters this layer reads it into, which no DNS host name is: one "
     "holds at most 255 (system error {number})"},
    {HERO_SYS_WHY_HOST_REFUSED, HERO_SYS_AT_HOST, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell the host name (system error {number})"},

    /* The parent, read from the list of the running processes. */
    {HERO_SYS_WHY_PARENT_EMPTY, HERO_SYS_AT_PARENT, HERO_SYS_OTHER, false, ERROR_NO_MORE_FILES, HERO_REASON_NONE,
     "the system's list of the running processes held none, which it never does: this one runs (system error "
     "{number})"},
    {HERO_SYS_WHY_PARENT_REFUSED, HERO_SYS_AT_PARENT, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused its list of the running processes, which names each one's parent (system error {number})"},

    /* The processors: `GetActiveProcessorCount`. */
    {HERO_SYS_WHY_NUMBERS_REFUSED, HERO_SYS_AT_NUMBERS, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell how many processors it runs (system error {number})"},

    /* The known folders: `SHGetKnownFolderPath`, its `HRESULT` read as the
     * Windows error it carries. With no `KF_FLAG_DONT_VERIFY` it answers a
     * folder only where it stands. */
    {HERO_SYS_WHY_KNOWN_MISSING, HERO_SYS_AT_HOME, HERO_SYS_NOT_FOUND, true, ERROR_FILE_NOT_FOUND,
     ERROR_PATH_NOT_FOUND,
     "the folder is not on the disk: it was removed or never made, and Windows names a known folder only where it "
     "stands (system error {number})"},
    {HERO_SYS_WHY_KNOWN_DENIED, HERO_SYS_AT_HOME, HERO_SYS_DENIED, true, ERROR_ACCESS_DENIED, HERO_REASON_NONE,
     "this user may not read where the system keeps the folder (system error {number})"},
    {HERO_SYS_WHY_KNOWN_NONE, HERO_SYS_AT_HOME, HERO_SYS_UNSUPPORTED, false, ERROR_INVALID_PARAMETER,
     HERO_REASON_NONE,
     "this system knows no such folder, which every Windows since Vista knows (system error {number})"},
    {HERO_SYS_WHY_KNOWN_VIRTUAL, HERO_SYS_AT_HOME, HERO_SYS_OTHER, false, HERO_SYS_REASON_E_FAIL, HERO_REASON_NONE,
     "the system holds the folder as a virtual one with no path on the disk, which it never holds this folder as "
     "(system error {number})"},
    {HERO_SYS_WHY_HOME_REFUSED, HERO_SYS_AT_HOME, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused the folder's path (system error {number})"},

    /* The user's name: `GetUserNameW`, into 1,024 characters. */
    {HERO_SYS_WHY_NAME_LONG, HERO_SYS_AT_NAME, HERO_SYS_LIMIT, false, ERROR_INSUFFICIENT_BUFFER, HERO_REASON_NONE,
     "the user's name is longer than the 1,024 characters this layer reads it into, which no Windows user's name "
     "is: one holds at most 256 (system error {number})"},
    {HERO_SYS_WHY_NAME_REFUSED, HERO_SYS_AT_NAME, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell this thread's user's name (system error {number})"},

    /* A path made whole: `GetFullPathNameW`. */
    {HERO_SYS_WHY_FOLDER_NAME_LONG, HERO_SYS_AT_FOLDER, HERO_SYS_INVALID, true, ERROR_FILENAME_EXCED_RANGE,
     HERO_REASON_NONE, "the path is longer than Windows takes for one (system error {number})"},
    {HERO_SYS_WHY_FOLDER_BAD_NAME, HERO_SYS_AT_FOLDER, HERO_SYS_INVALID, true, ERROR_INVALID_NAME, HERO_REASON_NONE,
     "the path holds a character or a form Windows takes in no path (system error {number})"},
    {HERO_SYS_WHY_FOLDER_REFUSED, HERO_SYS_AT_FOLDER, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system could not make the path whole, from its drive on (system error {number})"},

    /* A target or a path in UTF-16: `MultiByteToWideChar` with
     * `MB_ERR_INVALID_CHARS`. A `str` is UTF-8, so Rebel never meets the
     * first; a C caller may. */
    {HERO_SYS_WHY_TEXT_NOT_UTF8, HERO_SYS_AT_TEXT, HERO_SYS_INVALID, true, ERROR_NO_UNICODE_TRANSLATION,
     HERO_REASON_NONE, "what was handed is not valid UTF-8 (system error {number})"},
    {HERO_SYS_WHY_TEXT_ARGUMENT, HERO_SYS_AT_TEXT, HERO_SYS_OTHER, false, ERROR_INSUFFICIENT_BUFFER,
     ERROR_INVALID_FLAGS,
     "the system refused the room or the flags this layer hands it, which it hands measured and valid (system "
     "error {number})"},
    {HERO_SYS_WHY_TEXT_REFUSED, HERO_SYS_AT_TEXT, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to write what was handed in UTF-16 (system error {number})"},

    /* `ShellExecuteW`'s own answers, its page's list: 0 *out of memory or
     * resources*, then `SE_ERR_*` and `ERROR_BAD_FORMAT`. */
    {HERO_SYS_WHY_SHELL_NO_FILE, HERO_SYS_AT_SHELL, HERO_SYS_FILE_NOT_FOUND, true, SE_ERR_FNF, SE_ERR_PNF,
     "the file it names, or the program Windows keeps to open its kind, is not there (system error {number})"},
    {HERO_SYS_WHY_SHELL_DENIED, HERO_SYS_AT_SHELL, HERO_SYS_DENIED, true, SE_ERR_ACCESSDENIED, HERO_REASON_NONE,
     "Windows refused this user the file, or the program it keeps to open its kind (system error {number})"},
    {HERO_SYS_WHY_SHELL_NO_MEMORY, HERO_SYS_AT_SHELL, HERO_SYS_LIMIT, true, 0, SE_ERR_OOM,
     "the system had no memory or resources left to start the program that opens it (system error {number})"},
    {HERO_SYS_WHY_SHELL_NOT_PROGRAM, HERO_SYS_AT_SHELL, HERO_SYS_OTHER, true, ERROR_BAD_FORMAT, HERO_REASON_NONE,
     "the program Windows keeps to open its kind is no program Windows runs (system error {number})"},
    {HERO_SYS_WHY_SHELL_SHARED, HERO_SYS_AT_SHELL, HERO_SYS_OTHER, true, SE_ERR_SHARE, HERO_REASON_NONE,
     "another program holds the file in a way that keeps it from being opened: a sharing violation (system error "
     "{number})"},
    {HERO_SYS_WHY_SHELL_NO_APPLICATION, HERO_SYS_AT_SHELL, HERO_SYS_UNSUPPORTED, true, SE_ERR_NOASSOC,
     SE_ERR_ASSOCINCOMPLETE,
     "Windows keeps no application for its kind, or its record of one is incomplete (system error {number})"},
    {HERO_SYS_WHY_SHELL_DDE_TIMEOUT, HERO_SYS_AT_SHELL, HERO_SYS_OTHER, true, SE_ERR_DDETIMEOUT, HERO_REASON_NONE,
     "the program that opens its kind did not answer its DDE request in time (system error {number})"},
    {HERO_SYS_WHY_SHELL_DDE_FAILED, HERO_SYS_AT_SHELL, HERO_SYS_OTHER, true, SE_ERR_DDEFAIL, SE_ERR_DDEBUSY,
     "the program that opens its kind failed its DDE request, or was busy with another (system error {number})"},
    {HERO_SYS_WHY_SHELL_NO_LIBRARY, HERO_SYS_AT_SHELL, HERO_SYS_OTHER, true, SE_ERR_DLLNOTFOUND, HERO_REASON_NONE,
     "a library the program that opens its kind needs is not there (system error {number})"},
    {HERO_SYS_WHY_SHELL_REFUSED, HERO_SYS_AT_SHELL, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the shell refused to open it (system error {number})"},

    /* The item to show: `SHParseDisplayName`, its `HRESULT` read as the
     * Windows error it carries (`E_OUTOFMEMORY` is every stage's). */
    {HERO_SYS_WHY_ITEM_NONE, HERO_SYS_AT_ITEM, HERO_SYS_FILE_NOT_FOUND, true, ERROR_FILE_NOT_FOUND,
     ERROR_PATH_NOT_FOUND, "the shell found nothing at the path now (system error {number})"},
    {HERO_SYS_WHY_ITEM_DENIED, HERO_SYS_AT_ITEM, HERO_SYS_DENIED, true, ERROR_ACCESS_DENIED, HERO_REASON_NONE,
     "the shell refused this user the item, or a folder on its path (system error {number})"},
    {HERO_SYS_WHY_ITEM_REFUSED, HERO_SYS_AT_ITEM, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the shell made no item of the path (system error {number})"},

    /* `SHOpenFolderAndSelectItems`, as the item's stage reads it. */
    {HERO_SYS_WHY_SHOW_DENIED, HERO_SYS_AT_SHOW, HERO_SYS_DENIED, true, ERROR_ACCESS_DENIED, HERO_REASON_NONE,
     "Explorer refused this user the item's folder (system error {number})"},
    {HERO_SYS_WHY_SHOW_REFUSED, HERO_SYS_AT_SHOW, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "Explorer refused to show the item (system error {number})"},

    /* `GetEnvironmentStringsW`, whose page names no error: NULL is all. */
    {HERO_SYS_WHY_ENVIRONMENT_NONE, HERO_SYS_AT_ENVIRONMENT, HERO_SYS_OTHER, true, 0, HERO_REASON_NONE,
     "the system made no copy of the environment, and told no reason"},
    {HERO_SYS_WHY_ENVIRONMENT_REFUSED, HERO_SYS_AT_ENVIRONMENT, HERO_SYS_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the system refused a copy of the environment (system error {number})"},

    /* `BCryptGenRandom` with the system's preferred generator, its
     * `NTSTATUS`: the page lists the two this layer never causes. */
    {HERO_SYS_WHY_RANDOM_ARGUMENT, HERO_SYS_AT_RANDOM, HERO_SYS_OTHER, false,
     HERO_SYS_REASON_STATUS_INVALID_PARAMETER, HERO_SYS_REASON_STATUS_INVALID_HANDLE,
     "the generator refused an argument this layer hands it valid: the system's preferred generator and a buffer "
     "of the count asked (system error {number})"},
    {HERO_SYS_WHY_RANDOM_REFUSED, HERO_SYS_AT_RANDOM, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system's generator for keys refused (system error {number})"},

    /* `GetConsoleScreenBufferInfo`: a handle that is no console's is
     * `ERROR_INVALID_HANDLE`, one opened for writing alone
     * `ERROR_ACCESS_DENIED` (its page: GENERIC_READ). */
    {HERO_SYS_WHY_TERMINAL_NOT_ONE, HERO_SYS_AT_TERMINAL, HERO_SYS_UNSUPPORTED, true, ERROR_INVALID_HANDLE,
     HERO_REASON_NONE,
     "the standard output is a file, a pipe or a device that is no console, so it has no size (system error "
     "{number})"},
    {HERO_SYS_WHY_TERMINAL_WRITE_ONLY, HERO_SYS_AT_TERMINAL, HERO_SYS_DENIED, true, ERROR_ACCESS_DENIED,
     HERO_REASON_NONE,
     "the standard output is a console this program may only write to, and its size is read through a handle "
     "that may read it (system error {number})"},
    {HERO_SYS_WHY_TERMINAL_REFUSED, HERO_SYS_AT_TERMINAL, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell the console's size (system error {number})"},

    /* `ntdll` found, `RtlGetVersion` in it, and its `NTSTATUS`. */
    {HERO_SYS_WHY_VERSION_NO_NTDLL, HERO_SYS_AT_VERSION, HERO_SYS_UNSUPPORTED, false, ERROR_MOD_NOT_FOUND,
     HERO_REASON_NONE, "this process has no ntdll.dll, which every Windows process has (system error {number})"},
    {HERO_SYS_WHY_VERSION_NO_CALL, HERO_SYS_AT_VERSION, HERO_SYS_UNSUPPORTED, false, ERROR_PROC_NOT_FOUND,
     HERO_REASON_NONE,
     "ntdll.dll holds no RtlGetVersion, which every Windows since 2000 holds (system error {number})"},
    {HERO_SYS_WHY_VERSION_REFUSED, HERO_SYS_AT_VERSION, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell its version (system error {number})"},

    {HERO_SYS_WHY_TIMES_REFUSED, HERO_SYS_AT_TIMES, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused this process's processor time (system error {number})"},
    {HERO_SYS_WHY_MEMORY_REFUSED, HERO_SYS_AT_MEMORY, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell its memory (system error {number})"},
    {HERO_SYS_WHY_PROCESSORS_REFUSED, HERO_SYS_AT_PROCESSORS, HERO_SYS_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the system refused to tell its processors' time (system error {number})"},

    /* Another process: `OpenProcess`'s page names `ERROR_INVALID_PARAMETER`
     * for the idle process, id 0, which this layer never asks, and
     * `ERROR_ACCESS_DENIED` for System and CSRSS; an id no process holds is
     * `ERROR_INVALID_PARAMETER` too as the call answers it, which psutil's
     * documentation reads the same way (unrun on the day). */
    {HERO_SYS_WHY_PROCESS_NONE, HERO_SYS_AT_PROCESS, HERO_SYS_NOT_FOUND, true, ERROR_INVALID_PARAMETER,
     HERO_REASON_NONE, "no process has the id now (system error {number})"},
    {HERO_SYS_WHY_PROCESS_DENIED, HERO_SYS_AT_PROCESS, HERO_SYS_DENIED, true, ERROR_ACCESS_DENIED, HERO_REASON_NONE,
     "Windows refuses this program that process: it is the system's own, as System and CSRSS are, or one whose "
     "rights to read it this program has not (system error {number})"},
    {HERO_SYS_WHY_PROCESS_REFUSED, HERO_SYS_AT_PROCESS, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell that process's usage (system error {number})"},

    /* `GetIfTable2`: its page names `ERROR_NOT_ENOUGH_MEMORY`, every
     * stage's, and any other. */
    {HERO_SYS_WHY_NET_REFUSED, HERO_SYS_AT_NET, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused its table of the network interfaces (system error {number})"},
#else
    {HERO_SYS_WHY_HOME_NO_RECORD, HERO_SYS_AT_LAYER, HERO_SYS_NOT_FOUND, true, 0, HERO_REASON_NONE,
     "HOME is not set or is empty, and the system holds no record of this user's id to name the home folder by"},
    {HERO_SYS_WHY_HOME_NO_FOLDER, HERO_SYS_AT_LAYER, HERO_SYS_NOT_FOUND, true, 0, HERO_REASON_NONE,
     "HOME is not set or is empty, and the system's record of this user names no home folder"},
    {HERO_SYS_WHY_NAME_NO_RECORD, HERO_SYS_AT_LAYER, HERO_SYS_NOT_FOUND, true, 0, HERO_REASON_NONE,
     "the system holds no record of this user's id, or one that names no user, and USER is not set or is empty"},
    {HERO_SYS_WHY_TERMINAL_SIZELESS, HERO_SYS_AT_LAYER, HERO_SYS_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "the standard output is a terminal whose size nobody set: it tells 0 columns or 0 rows"},
#if defined(__APPLE__)
    {HERO_SYS_WHY_RUNTIME_LONG, HERO_SYS_AT_LAYER, HERO_SYS_LIMIT, false, 0, HERO_REASON_NONE,
     "the user's temporary folder's path is longer than the 1,024 bytes this layer reads it into, which no such "
     "path is: Darwin keeps it under /var/folders, in some fifty bytes"},
#else
    {HERO_SYS_WHY_RUNTIME_UNSET, HERO_SYS_AT_LAYER, HERO_SYS_NOT_FOUND, true, 0, HERO_REASON_NONE,
     "XDG_RUNTIME_DIR is not set, or names no absolute path: the XDG Base Directory specification leaves the "
     "program to choose another folder"},
#endif
#if defined(__linux__)
    {HERO_SYS_WHY_PATH_LONG, HERO_SYS_AT_LAYER, HERO_SYS_INVALID, true, 0, HERO_REASON_NONE,
     "the path is longer than the 4,095 bytes a path holds on this system"},
    {HERO_SYS_WHY_PROC_LONG, HERO_SYS_AT_LAYER, HERO_SYS_LIMIT, true, 0, HERO_REASON_NONE,
     "the file of /proc that tells it is longer than the 16 MiB this layer reads of one"},
    {HERO_SYS_WHY_PROCESS_HIDDEN, HERO_SYS_AT_LAYER, HERO_SYS_DENIED, true, 0, HERO_REASON_NONE,
     "the process is another user's, and /proc is mounted with hidepid, which hides another user's processes from "
     "this one (system error {number})"},
#elif !defined(__APPLE__)
    {HERO_SYS_WHY_PATH_LONG, HERO_SYS_AT_LAYER, HERO_SYS_INVALID, true, 0, HERO_REASON_NONE,
     "the path is longer than a path holds on this system"},
#endif
#if defined(__APPLE__) || defined(__linux__)
    {HERO_SYS_WHY_PROCESS_ID_LARGE, HERO_SYS_AT_LAYER, HERO_SYS_INVALID, true, 0, HERO_REASON_NONE,
     "no process has an id this large: this system's ids are below 2,147,483,648"},
#else
    {HERO_SYS_WHY_SYSTEM_UNREAD, HERO_SYS_AT_LAYER, HERO_SYS_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "this layer reads it on Darwin, Linux and Windows, and this system is none of them"},
#endif

    /* Every stage. */
    {HERO_SYS_WHY_NO_MEMORY, HERO_SYS_AT_EVERY, HERO_SYS_LIMIT, true, ENOMEM, HERO_REASON_NONE,
     "the system had no memory left for the call (system error {number})"},
    {HERO_SYS_WHY_NO_DESCRIPTOR, HERO_SYS_AT_EVERY, HERO_SYS_LIMIT, true, EMFILE, HERO_REASON_NONE,
     "this program holds as many descriptors as it may open, and the call needed one more (system error {number})"},
    {HERO_SYS_WHY_NO_OPEN_FILE, HERO_SYS_AT_EVERY, HERO_SYS_LIMIT, true, ENFILE, HERO_REASON_NONE,
     "the system holds as many open files as it allows, and the call needed one more (system error {number})"},
    /* `getpwuid_r` is not asked again; a wait, a read and the generator are,
     * and never reach this row. */
    {HERO_SYS_WHY_INTERRUPTED, HERO_SYS_AT_EVERY, HERO_SYS_OTHER, true, EINTR, HERO_REASON_NONE,
     "a signal came while the system was asked, before it answered (system error {number})"},
    {HERO_SYS_WHY_FAULT, HERO_SYS_AT_EVERY, HERO_SYS_OTHER, false, EFAULT, HERO_REASON_NONE,
     "the system was handed an address outside this process, which this layer never hands it (system error "
     "{number})"},
    {HERO_SYS_WHY_BAD_DESCRIPTOR, HERO_SYS_AT_EVERY, HERO_SYS_OTHER, false, EBADF, HERO_REASON_NONE,
     "the system was handed a descriptor that is not open, which this layer never hands it (system error "
     "{number})"},
    {HERO_SYS_WHY_BAD_ARGUMENT, HERO_SYS_AT_EVERY, HERO_SYS_OTHER, false, EINVAL, HERO_REASON_NONE,
     "the system refused an argument this layer hands it valid (system error {number})"},

    /* The host's name: `gethostname`, into 1,024 bytes. */
    {HERO_SYS_WHY_HOST_LONG, HERO_SYS_AT_HOST, HERO_SYS_LIMIT, false, ENAMETOOLONG, HERO_REASON_NONE,
     "the host name is longer than the 1,024 bytes this layer reads it into, which no system's is: a host name "
     "holds at most 255 (system error {number})"},
    {HERO_SYS_WHY_HOST_REFUSED, HERO_SYS_AT_HOST, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell the host name (system error {number})"},

    /* The groups: `getgroups`, whose `EINVAL` of a list that grew between
     * the count and the reading is asked again four times. */
    {HERO_SYS_WHY_GROUPS_GREW, HERO_SYS_AT_GROUPS, HERO_SYS_OTHER, true, EINVAL, HERO_REASON_NONE,
     "the process's groups changed between their count and their reading each of the 4 times they were read "
     "(system error {number})"},
    {HERO_SYS_WHY_GROUPS_REFUSED, HERO_SYS_AT_GROUPS, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell the process's groups (system error {number})"},

    /* `sysconf`: -1 with no error is a value the system does not tell. */
    {HERO_SYS_WHY_NUMBERS_NONE, HERO_SYS_AT_NUMBERS, HERO_SYS_OTHER, false, 0, HERO_REASON_NONE,
     "the system tells no such number: sysconf answered -1 and no error, which it never does of the numbers this "
     "layer asks"},
    {HERO_SYS_WHY_NUMBERS_REFUSED, HERO_SYS_AT_NUMBERS, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell the number asked of sysconf (system error {number})"},

    /* The system's record of the user, read into 4,096 bytes where `HOME`
     * names no folder, and where `USER` names no user. */
    {HERO_SYS_WHY_HOME_LONG, HERO_SYS_AT_HOME, HERO_SYS_LIMIT, true, ERANGE, HERO_REASON_NONE,
     "the system's record of this user is longer than the 4,096 bytes this layer reads it into, and HOME is not "
     "set or is empty (system error {number})"},
    {HERO_SYS_WHY_HOME_UNREAD, HERO_SYS_AT_HOME, HERO_SYS_OTHER, true, EIO, HERO_REASON_NONE,
     "the system could not read its record of this user, an input or output error, and HOME is not set or is "
     "empty (system error {number})"},
    {HERO_SYS_WHY_HOME_REFUSED, HERO_SYS_AT_HOME, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused its record of this user, and HOME is not set or is empty (system error {number})"},
    {HERO_SYS_WHY_NAME_LONG, HERO_SYS_AT_NAME, HERO_SYS_LIMIT, true, ERANGE, HERO_REASON_NONE,
     "the system's record of this user is longer than the 4,096 bytes this layer reads it into, and USER is not "
     "set or is empty (system error {number})"},
    {HERO_SYS_WHY_NAME_UNREAD, HERO_SYS_AT_NAME, HERO_SYS_OTHER, true, EIO, HERO_REASON_NONE,
     "the system could not read its record of this user, an input or output error, and USER is not set or is "
     "empty (system error {number})"},
    {HERO_SYS_WHY_NAME_REFUSED, HERO_SYS_AT_NAME, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused its record of this user, and USER is not set or is empty (system error {number})"},

#if defined(__APPLE__)
    /* Darwin's user's temporary folder: `confstr`. */
    {HERO_SYS_WHY_RUNTIME_UNDEFINED, HERO_SYS_AT_RUNTIME, HERO_SYS_OTHER, false, 0, HERO_REASON_NONE,
     "the system defines no user's temporary folder, which Darwin always does"},
    {HERO_SYS_WHY_RUNTIME_HELPER, HERO_SYS_AT_RUNTIME, HERO_SYS_OTHER, true, EIO, HERO_REASON_NONE,
     "the system could not ask dirhelper(8), which makes and keeps each user's temporary folder: an input or "
     "output error (system error {number})"},
    {HERO_SYS_WHY_RUNTIME_REFUSED, HERO_SYS_AT_RUNTIME, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused the user's temporary folder (system error {number})"},

    /* `/usr/bin/open` started: on the sealed system volume, so the reasons
     * of a path and of a file's form never arise. */
    {HERO_SYS_WHY_LAUNCH_ARGUMENTS, HERO_SYS_AT_SPAWN, HERO_SYS_LIMIT, true, E2BIG, HERO_REASON_NONE,
     "the target, with `open`'s other arguments and this program's environment, is more bytes than this system "
     "hands a program it starts (system error {number})"},
    {HERO_SYS_WHY_LAUNCH_PROCESSES, HERO_SYS_AT_SPAWN, HERO_SYS_LIMIT, true, EAGAIN, HERO_REASON_NONE,
     "the system starts no more processes now: it holds as many as it allows, in all or for this user (system "
     "error {number})"},
    {HERO_SYS_WHY_LAUNCH_MEMORY, HERO_SYS_AT_SPAWN, HERO_SYS_LIMIT, true, ENOMEM, HERO_REASON_NONE,
     "the system had no memory left for a new process, or `open` would need more than this user may take (system "
     "error {number})"},
    {HERO_SYS_WHY_LAUNCH_MISSING, HERO_SYS_AT_SPAWN, HERO_SYS_NOT_FOUND, false, ENOENT, HERO_REASON_NONE,
     "`/usr/bin/open` is not there, which every Darwin keeps on its sealed system volume (system error {number})"},
    {HERO_SYS_WHY_LAUNCH_DENIED, HERO_SYS_AT_SPAWN, HERO_SYS_DENIED, false, EACCES, HERO_REASON_NONE,
     "this user may not run `/usr/bin/open`, which every user of Darwin may (system error {number})"},
    {HERO_SYS_WHY_LAUNCH_NOT_PROGRAM, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, false, ENOEXEC, HERO_REASON_NONE,
     "`/usr/bin/open` is no program this system runs, which Darwin's own always is (system error {number})"},
#if defined(EBADARCH)
    {HERO_SYS_WHY_LAUNCH_ARCH, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, false, EBADARCH, HERO_REASON_NONE,
     "`/usr/bin/open` holds no program for this machine's processor, which Darwin's own always does (system error "
     "{number})"},
#endif
    {HERO_SYS_WHY_LAUNCH_LOOPS, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, false, ELOOP, HERO_REASON_NONE,
     "the path `/usr/bin/open` runs through links that loop, which on Darwin's sealed system volume it never does "
     "(system error {number})"},
    {HERO_SYS_WHY_LAUNCH_NAME_LONG, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, false, ENAMETOOLONG, HERO_REASON_NONE,
     "the path `/usr/bin/open` is longer than this system takes, which it never is (system error {number})"},
    {HERO_SYS_WHY_LAUNCH_THROUGH_FILE, HERO_SYS_AT_SPAWN, HERO_SYS_NOT_FOUND, false, ENOTDIR, HERO_REASON_NONE,
     "a folder on the path `/usr/bin/open` is a file, which on Darwin's sealed system volume it never is (system "
     "error {number})"},
    {HERO_SYS_WHY_LAUNCH_BUSY, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, false, ETXTBSY, HERO_REASON_NONE,
     "`/usr/bin/open` is open for writing, which on Darwin's sealed system volume it never is (system error "
     "{number})"},
    {HERO_SYS_WHY_LAUNCH_UNREAD, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, true, EIO, HERO_REASON_NONE,
     "the system could not read `/usr/bin/open`: an input or output error (system error {number})"},
    {HERO_SYS_WHY_LAUNCH_REFUSED, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to start `/usr/bin/open` (system error {number})"},
#else
    /* `xdg-open`, or the reveal's `dbus-send`, found by `PATH`: Linux's
     * posix_spawn(3) answers the errors of clone(2) and, since glibc 2.24,
     * execve(2)'s. */
    {HERO_SYS_WHY_LAUNCH_ARGUMENTS, HERO_SYS_AT_SPAWN, HERO_SYS_LIMIT, true, E2BIG, HERO_REASON_NONE,
     "the target, with `xdg-open`'s other arguments and this program's environment, is more bytes than this "
     "system hands a program it starts, or the target alone is longer than one argument may be (system error "
     "{number})"},
    {HERO_SYS_WHY_LAUNCH_PROCESSES, HERO_SYS_AT_SPAWN, HERO_SYS_LIMIT, true, EAGAIN, HERO_REASON_NONE,
     "the system starts no more processes now: it holds as many as it allows, in all or for this user (system "
     "error {number})"},
#if defined(__linux__)
    {HERO_SYS_WHY_LAUNCH_MEMORY, HERO_SYS_AT_SPAWN, HERO_SYS_LIMIT, true, ENOMEM, HERO_REASON_NONE,
     "the system had no memory left for a new process, or this program's PID namespace has lost its first "
     "process, so none may start in it (system error {number})"},
#else
    {HERO_SYS_WHY_LAUNCH_MEMORY, HERO_SYS_AT_SPAWN, HERO_SYS_LIMIT, true, ENOMEM, HERO_REASON_NONE,
     "the system had no memory left for a new process (system error {number})"},
#endif
    {HERO_SYS_WHY_LAUNCH_MISSING, HERO_SYS_AT_SPAWN, HERO_SYS_NOT_FOUND, true, ENOENT, HERO_REASON_NONE,
     "no `xdg-open` stands in a folder PATH names, or the one found names an interpreter that is not there "
     "(system error {number})"},
    {HERO_SYS_WHY_LAUNCH_DENIED, HERO_SYS_AT_SPAWN, HERO_SYS_DENIED, true, EACCES, HERO_REASON_NONE,
     "this user may not run the `xdg-open` PATH finds: it, or a folder on its path, is not this user's to run or "
     "search, or it stands on a file system mounted without execution (system error {number})"},
    {HERO_SYS_WHY_LAUNCH_RULE, HERO_SYS_AT_SPAWN, HERO_SYS_DENIED, true, EPERM, HERO_REASON_NONE,
     "the system will not run `xdg-open`: a set-user-ID mark this start would not honour, or a rule of this "
     "system's keeps it from running (system error {number})"},
    {HERO_SYS_WHY_LAUNCH_NOT_PROGRAM, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, true, ENOEXEC, HERO_REASON_NONE,
     "the `xdg-open` PATH finds is no program this system runs: neither its machine's own nor a script it reads "
     "(system error {number})"},
    {HERO_SYS_WHY_LAUNCH_LOOPS, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, true, ELOOP, HERO_REASON_NONE,
     "the path to `xdg-open`, or to the interpreter it names, runs through links that loop, or through more links "
     "than the system follows (system error {number})"},
    {HERO_SYS_WHY_LAUNCH_NAME_LONG, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, true, ENAMETOOLONG, HERO_REASON_NONE,
     "a folder PATH names, with `xdg-open` after it, is longer than a path this system takes, or holds a name "
     "longer than it takes (system error {number})"},
    {HERO_SYS_WHY_LAUNCH_THROUGH_FILE, HERO_SYS_AT_SPAWN, HERO_SYS_NOT_FOUND, true, ENOTDIR, HERO_REASON_NONE,
     "a folder PATH names runs through a file as if it were a folder, so no `xdg-open` stands there (system error "
     "{number})"},
    {HERO_SYS_WHY_LAUNCH_BUSY, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, true, ETXTBSY, HERO_REASON_NONE,
     "the `xdg-open` PATH finds is open for writing, and the system starts no program while it is written (system "
     "error {number})"},
    {HERO_SYS_WHY_LAUNCH_UNREAD, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, true, EIO, HERO_REASON_NONE,
     "the system could not read `xdg-open`: an input or output error (system error {number})"},
#if defined(__linux__)
    {HERO_SYS_WHY_LAUNCH_LOADER, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, true, ELIBBAD, EISDIR,
     "the `xdg-open` PATH finds names a loader that is a folder, or one this system does not run (system error "
     "{number})"},
    {HERO_SYS_WHY_LAUNCH_NO_SPAWN, HERO_SYS_AT_SPAWN, HERO_SYS_UNSUPPORTED, false, ENOSYS, HERO_REASON_NONE,
     "the system starts no process: it has no fork, which every system this layer runs on has (system error "
     "{number})"},
#endif
    {HERO_SYS_WHY_LAUNCH_REFUSED, HERO_SYS_AT_SPAWN, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to start `xdg-open` (system error {number})"},
#endif

    /* The launcher waited for: `waitpid`, asked again where a signal broke
     * it. */
    {HERO_SYS_WHY_WAIT_TAKEN, HERO_SYS_AT_WAIT, HERO_SYS_OTHER, true, ECHILD, HERO_REASON_NONE,
     "the launcher started and its end was taken before this layer read it: this program ignores SIGCHLD, or a "
     "handler of its own reaps its children, so whether it opened anything is not known (system error {number})"},
    {HERO_SYS_WHY_WAIT_REFUSED, HERO_SYS_AT_WAIT, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell how the launcher ended (system error {number})"},

#if defined(__APPLE__)
    /* `open`'s exit status: 1 for every refusal, its words on the standard
     * error. */
    {HERO_SYS_WHY_LAUNCHER_REFUSED, HERO_SYS_AT_LAUNCHER, HERO_SYS_OTHER, true, 1, HERO_REASON_NONE,
     "`open` refused it and wrote why on the standard error: the path names nothing now, no application opens its "
     "kind, or the system refused the application it chose (exit status {number})"},
    {HERO_SYS_WHY_LAUNCHER_STATUS, HERO_SYS_AT_LAUNCHER, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "`open` ended with a status its page gives no meaning to (exit status {number})"},
    {HERO_SYS_WHY_LAUNCHER_SIGNAL, HERO_SYS_AT_SIGNALLED, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "a signal ended `open` before it answered (signal {number})"},
#else
    /* xdg-open(1)'s EXIT CODES, and posix_spawn(3)'s 127. */
    {HERO_SYS_WHY_LAUNCHER_SYNTAX, HERO_SYS_AT_LAUNCHER, HERO_SYS_OTHER, false, 1, HERO_REASON_NONE,
     "`xdg-open` refused its command line, which this layer writes as the one target it reads (exit status "
     "{number})"},
    {HERO_SYS_WHY_LAUNCHER_NO_FILE, HERO_SYS_AT_LAUNCHER, HERO_SYS_FILE_NOT_FOUND, true, 2, HERO_REASON_NONE,
     "`xdg-open` found nothing at the path it was handed: it names nothing now (exit status {number})"},
    {HERO_SYS_WHY_LAUNCHER_NO_TOOL, HERO_SYS_AT_LAUNCHER, HERO_SYS_UNSUPPORTED, true, 3, HERO_REASON_NONE,
     "`xdg-open` found no program on this machine to open it with: no desktop's own opener, and no browser it "
     "knows (exit status {number})"},
    {HERO_SYS_WHY_LAUNCHER_ACTION, HERO_SYS_AT_LAUNCHER, HERO_SYS_OTHER, true, 4, HERO_REASON_NONE,
     "`xdg-open` found a program to open it with, and that program failed (exit status {number})"},
    {HERO_SYS_WHY_LAUNCHER_UNRUN, HERO_SYS_AT_LAUNCHER, HERO_SYS_OTHER, true, 127, HERO_REASON_NONE,
     "`xdg-open` was not run after its start, or a program its script runs is not there (exit status {number})"},
    {HERO_SYS_WHY_LAUNCHER_STATUS, HERO_SYS_AT_LAUNCHER, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "`xdg-open` ended with a status its page gives no meaning to (exit status {number})"},
    {HERO_SYS_WHY_LAUNCHER_SIGNAL, HERO_SYS_AT_SIGNALLED, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "a signal ended `xdg-open` before it answered (signal {number})"},

    /* The real path of the folder an item is shown in: realpath(3). */
    {HERO_SYS_WHY_FOLDER_NONE, HERO_SYS_AT_FOLDER, HERO_SYS_FILE_NOT_FOUND, true, ENOENT, HERO_REASON_NONE,
     "the folder that holds the item, or a folder on its path, names nothing now (system error {number})"},
    {HERO_SYS_WHY_FOLDER_THROUGH_FILE, HERO_SYS_AT_FOLDER, HERO_SYS_FILE_NOT_FOUND, true, ENOTDIR, HERO_REASON_NONE,
     "a folder on the path to the item is a file, so the item names nothing (system error {number})"},
    {HERO_SYS_WHY_FOLDER_DENIED, HERO_SYS_AT_FOLDER, HERO_SYS_DENIED, true, EACCES, HERO_REASON_NONE,
     "a folder on the path to the item is not this user's to search or read (system error {number})"},
    {HERO_SYS_WHY_FOLDER_LOOPS, HERO_SYS_AT_FOLDER, HERO_SYS_INVALID, true, ELOOP, HERO_REASON_NONE,
     "the path to the item runs through links that loop, or through more links than the system follows (system "
     "error {number})"},
    {HERO_SYS_WHY_FOLDER_NAME_LONG, HERO_SYS_AT_FOLDER, HERO_SYS_INVALID, true, ENAMETOOLONG, HERO_REASON_NONE,
     "the path to the item, once its links are followed, holds a name longer than this system takes, or is longer "
     "than it takes (system error {number})"},
    {HERO_SYS_WHY_FOLDER_UNREAD, HERO_SYS_AT_FOLDER, HERO_SYS_OTHER, true, EIO, HERO_REASON_NONE,
     "the system could not read a folder on the path to the item: an input or output error (system error "
     "{number})"},
    {HERO_SYS_WHY_FOLDER_REFUSED, HERO_SYS_AT_FOLDER, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused the real path of the item's folder (system error {number})"},
#endif

    /* The generator: `getentropy`, in pieces of 256 bytes. */
    {HERO_SYS_WHY_RANDOM_FAILED, HERO_SYS_AT_RANDOM, HERO_SYS_OTHER, true, EIO, HERO_REASON_NONE,
     "the system's generator for keys failed with an error of its own (system error {number})"},
#if defined(__linux__)
    {HERO_SYS_WHY_RANDOM_NONE, HERO_SYS_AT_RANDOM, HERO_SYS_UNSUPPORTED, true, ENOSYS, HERO_REASON_NONE,
     "the kernel has no getrandom, which Linux has had since 3.17 (system error {number})"},
#endif
    {HERO_SYS_WHY_RANDOM_REFUSED, HERO_SYS_AT_RANDOM, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system's generator for keys refused (system error {number})"},

    /* The terminal: `ioctl`'s `TIOCGWINSZ` on the standard output. */
    {HERO_SYS_WHY_TERMINAL_NOT_ONE, HERO_SYS_AT_TERMINAL, HERO_SYS_UNSUPPORTED, true, ENOTTY, HERO_REASON_NONE,
     "the standard output is a file, a pipe or a device that is no terminal, so it has no size (system error "
     "{number})"},
    {HERO_SYS_WHY_TERMINAL_CLOSED, HERO_SYS_AT_TERMINAL, HERO_SYS_UNSUPPORTED, true, EBADF, HERO_REASON_NONE,
     "the standard output is not open: this program was started with it closed (system error {number})"},
    {HERO_SYS_WHY_TERMINAL_REFUSED, HERO_SYS_AT_TERMINAL, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell the terminal's size (system error {number})"},

    {HERO_SYS_WHY_VERSION_REFUSED, HERO_SYS_AT_VERSION, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell its version (system error {number})"},
    {HERO_SYS_WHY_TIMES_REFUSED, HERO_SYS_AT_TIMES, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused this process's processor time (system error {number})"},

    /* The load averages: glibc's `getloadavg` reads /proc/loadavg; Darwin's
     * asks `sysctl`, and keeps them always. */
#if defined(__linux__)
    {HERO_SYS_WHY_LOAD_UNREAD, HERO_SYS_AT_LOAD, HERO_SYS_UNSUPPORTED, true, 0, ENOENT,
     "/proc/loadavg cannot be read: /proc is not mounted on this system, and Linux tells its load averages there "
     "alone (system error {number})"},
#elif defined(__APPLE__)
    {HERO_SYS_WHY_LOAD_UNTOLD, HERO_SYS_AT_LOAD, HERO_SYS_OTHER, false, 0, HERO_REASON_NONE,
     "the system told no load averages, and no reason"},
#else
    {HERO_SYS_WHY_LOAD_UNTOLD, HERO_SYS_AT_LOAD, HERO_SYS_OTHER, true, 0, HERO_REASON_NONE,
     "the system told no load averages, and no reason"},
#endif
    {HERO_SYS_WHY_LOAD_REFUSED, HERO_SYS_AT_LOAD, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell its load averages (system error {number})"},

#if defined(__APPLE__)
    /* Darwin's `sysctl`: names that exist, sizes exact, nothing set. An
     * interface gone between the list and its question, `ENOENT` of the
     * interface MIB, is left out before this table is asked. */
    /* sysctl(3)'s three `ENOMEM`: a buffer too short, which this layer's
     * exact sizes never are, and the memory reading it would lock. */
    {HERO_SYS_WHY_SYSCTL_SHORT, HERO_SYS_AT_SYSCTL, HERO_SYS_LIMIT, true, ENOMEM, HERO_REASON_NONE,
     "reading the value would lock more of this process's memory than it may lock, or the value is longer than "
     "this layer reads it into, which no value of the names it asks is (system error {number})"},
    {HERO_SYS_WHY_SYSCTL_UNKNOWN, HERO_SYS_AT_SYSCTL, HERO_SYS_OTHER, false, ENOENT, ENOTDIR,
     "the system knows no such name of sysctl, which every Darwin knows (system error {number})"},
    {HERO_SYS_WHY_SYSCTL_REFUSED, HERO_SYS_AT_SYSCTL, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused the value asked of sysctl (system error {number})"},
    /* The Mach calls, which no page documents: their answer told as it is. */
    {HERO_SYS_WHY_MACH_REFUSED, HERO_SYS_AT_MACH, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the kernel refused the question asked of it (Mach error {number})"},

    /* Another process: `proc_pidinfo`'s `PROC_PIDTASKINFO`, which answers
     * fewer bytes than its record and sets `errno`. */
    {HERO_SYS_WHY_PROCESS_NONE, HERO_SYS_AT_PROCESS, HERO_SYS_NOT_FOUND, true, ESRCH, HERO_REASON_NONE,
     "no running process has the id: none holds it, or the one that holds it has ended and its parent has not yet "
     "read how, and Darwin tells nothing of a process that has ended (system error {number})"},
    {HERO_SYS_WHY_PROCESS_DENIED, HERO_SYS_AT_PROCESS, HERO_SYS_DENIED, true, EPERM, HERO_REASON_NONE,
     "this user may not read that process: it runs as another user, or the system protects it, and Darwin tells a "
     "program of its own user's processes alone unless it runs as root (system error {number})"},
    {HERO_SYS_WHY_PROCESS_UNTOLD, HERO_SYS_AT_PROCESS, HERO_SYS_OTHER, false, 0, HERO_REASON_NONE,
     "proc_pidinfo answered fewer bytes than its record holds, and told no reason"},
    {HERO_SYS_WHY_PROCESS_REFUSED, HERO_SYS_AT_PROCESS, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell that process's usage (system error {number})"},

    /* The interfaces' list: `if_nameindex`. */
    {HERO_SYS_WHY_NET_REFUSED, HERO_SYS_AT_NET, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused its list of the network interfaces (system error {number})"},
#elif defined(__linux__)
    {HERO_SYS_WHY_MEMORY_REFUSED, HERO_SYS_AT_MEMORY, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused to tell its memory (system error {number})"},

    /* Another process: its files in `/proc/<pid>/`. A file not there is
     * asked further (`hero_sys_proc_missing`): `/proc` not mounted, a process
     * `hidepid` hides, or none. */
    {HERO_SYS_WHY_PROCESS_NONE, HERO_SYS_AT_PROCESS, HERO_SYS_NOT_FOUND, true, ENOENT, ESRCH,
     "no process holds the id: none has it, or the one that had it ended while it was read (system error "
     "{number})"},
    {HERO_SYS_WHY_PROCESS_DENIED, HERO_SYS_AT_PROCESS, HERO_SYS_DENIED, true, EACCES, HERO_REASON_NONE,
     "this user may not read that process's files in /proc: /proc is mounted with hidepid, which keeps another "
     "user's processes from it, or a rule of the system's does (system error {number})"},
    {HERO_SYS_WHY_PROCESS_REFUSED, HERO_SYS_AT_PROCESS, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused that process's files in /proc (system error {number})"},

    /* The machine's files in `/proc`: `stat` and `net/dev`. */
    {HERO_SYS_WHY_PROC_UNMOUNTED, HERO_SYS_AT_PROC, HERO_SYS_UNSUPPORTED, true, ENOENT, HERO_REASON_NONE,
     "/proc is not mounted on this system, and Linux tells it there alone (system error {number})"},
    {HERO_SYS_WHY_PROC_DENIED, HERO_SYS_AT_PROC, HERO_SYS_DENIED, true, EACCES, HERO_REASON_NONE,
     "this user may not read the file of /proc that tells it: a rule of the system's keeps it from it (system "
     "error {number})"},
    {HERO_SYS_WHY_PROC_REFUSED, HERO_SYS_AT_PROC, HERO_SYS_OTHER, true, HERO_REASON_ANY, HERO_REASON_NONE,
     "the system refused the file of /proc that tells it (system error {number})"},
#endif
#endif
};

#define HERO_SYS_REASONS (sizeof hero_sys_reasons / sizeof hero_sys_reasons[0])

/* Whether the numbers of `stage` are no system's errors: an exit status, a
 * signal, a Mach call's answer, ShellExecute's own. Their stages pass over
 * the rows every stage shares, whose numbers are errors: a launcher's status
 * of 12 is no `ENOMEM`. */
static bool hero_sys_own_numbers(int64_t stage) {
    return stage == HERO_SYS_AT_LAUNCHER || stage == HERO_SYS_AT_SIGNALLED || stage == HERO_SYS_AT_MACH ||
           stage == HERO_SYS_AT_SHELL;
}

/* The reason the platform's number `number` is at `stage`: the layer's one
 * search (`hero_reason_of`), but at a stage of numbers of its own, the
 * stage's row of the number and then its last row alone. */
static int64_t hero_sys_reason(int64_t stage, int64_t number) {
    int64_t last = 0;

    if (!hero_sys_own_numbers(stage)) {
        return hero_reason_of(hero_sys_reasons, HERO_SYS_REASONS, stage, number);
    }
    for (size_t at = 0; at < HERO_SYS_REASONS; at += 1) {
        const hero_reason *row = &hero_sys_reasons[at];

        if (row->stage == stage && hero_reason_holds(row, number)) {
            return row->why;
        }
        if (row->stage == stage && row->number == HERO_REASON_ANY) {
            last = row->why;
        }
    }
    return last;
}

/* The failure of the reason `why`, the platform's number `os`: its row's
 * kind, `HERO_SYS_OTHER` where this platform holds no row for it. */
static int64_t hero_sys_fail_why(int64_t why, int64_t os) {
    const hero_reason *row = hero_reason_row(hero_sys_reasons, HERO_SYS_REASONS, why);

    hero_sys_kind = row != NULL ? row->kind : HERO_SYS_OTHER;
    hero_sys_os = os;
    hero_sys_why = row != NULL ? why : 0;
    return -1;
}

/* The failure the platform's number `code` is at `stage`. */
static int64_t hero_sys_failed_at(int64_t stage, int64_t code) {
    return hero_sys_fail_why(hero_sys_reason(stage, code), code);
}

int64_t hero_sys_last_why(void) {
    return hero_sys_why;
}

int64_t hero_sys_whys(void) {
    return (int64_t)HERO_SYS_REASONS;
}

int64_t hero_sys_why_at(int64_t row) {
    return row >= 0 && (uint64_t)row < HERO_SYS_REASONS ? hero_sys_reasons[row].why : 0;
}

int64_t hero_sys_why_of(int64_t stage, int64_t number) {
    return hero_sys_reason(stage, number);
}

int64_t hero_sys_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises) {
    return hero_reason_kind(hero_reason_row(hero_sys_reasons, HERO_SYS_REASONS, why), stage, number, arises);
}

int64_t hero_sys_why_words(int64_t why, int64_t number, void *buffer, uint64_t count) {
    return hero_reason_words(hero_reason_row(hero_sys_reasons, HERO_SYS_REASONS, why), number, buffer, count);
}

/* An answer on its way into the caller's buffer: the buffer and its bytes,
 * and how many bytes the answer has so far, written or not. */
typedef struct {
    unsigned char *room;
    uint64_t count;
    uint64_t used;
    /* The answer's count no longer fits 64 bits. */
    bool over;
} hero_sys_fill;

static hero_sys_fill hero_sys_into(void *buffer, uint64_t count) {
    hero_sys_fill f;

    f.room = buffer;
    f.count = count;
    f.used = 0;
    f.over = false;
    return f;
}

/* Whether a buffer and its count can be filled: a count has a buffer behind
 * it. */
static bool hero_sys_room(const void *buffer, uint64_t count) {
    return buffer != NULL || count == 0;
}

/* `n` more bytes of the answer: written where all of them fit behind the ones
 * before, counted either way. Once one piece did not fit, `used` is past
 * `count` and no later piece is written, so nothing lands past the buffer. */
static void hero_sys_put(hero_sys_fill *f, const void *bytes, size_t n) {
    if (n > 0 && f->used <= f->count && (uint64_t)n <= f->count - f->used) {
        memcpy(f->room + f->used, bytes, n);
    }
    if (__builtin_add_overflow(f->used, (uint64_t)n, &f->used)) {
        f->over = true;
    }
}

/* What a fill form answers: the bytes of the whole answer. */
static int64_t hero_sys_filled(const hero_sys_fill *f) {
    if (f->over || f->used > (uint64_t)INT64_MAX) {
        return hero_sys_fail_why(HERO_SYS_WHY_ANSWER_LONG, 0);
    }
    hero_sys_fine();
    return (int64_t)f->used;
}

int64_t hero_sys_last_error(void) {
    return hero_sys_kind;
}

int64_t hero_sys_last_os_error(void) {
    return hero_sys_os;
}

/* One question for both arms: the target clang compiles the member for. Its
 * GNU name and its MSVC name, since a Windows target may define either. */
int64_t hero_sys_architecture(void) {
    hero_sys_fine();
#if defined(__x86_64__) || defined(_M_X64)
    return HERO_SYS_ARCH_X86_64;
#elif defined(__aarch64__) || defined(_M_ARM64)
    return HERO_SYS_ARCH_ARM64;
#else
    return HERO_SYS_ARCH_OTHER;
#endif
}

/* `seconds` and the `parts` of a second below it, each `scale` nanoseconds,
 * as nanoseconds into `*out`; false where the sum does not fit or either is
 * below 0. */
static bool hero_sys_nanoseconds(int64_t seconds, int64_t parts, int64_t scale, int64_t *out) {
    int64_t whole = 0;
    int64_t below = 0;

    if (seconds < 0 || parts < 0) {
        return false;
    }
    if (__builtin_mul_overflow(seconds, (int64_t)1000000000, &whole) || __builtin_mul_overflow(parts, scale, &below) || __builtin_add_overflow(whole, below, out)) {
        return false;
    }
    return true;
}

#if defined(_WIN32) || defined(__APPLE__) || defined(__linux__)

/* `value` times `numerator` over `denominator`, rounded down, into `*out`,
 * computed so that no step passes 64 bits where the answer does not: a count
 * of ticks or of a clock's units turned into micro- or nanoseconds. False
 * where the answer does not fit an `int64_t` or the denominator is 0. */
static bool hero_sys_scaled(uint64_t value, uint64_t numerator, uint64_t denominator, int64_t *out) {
    uint64_t whole = 0;
    uint64_t part = 0;
    uint64_t sum = 0;

    if (denominator == 0) {
        return false;
    }
    if (__builtin_mul_overflow(value / denominator, numerator, &whole) || __builtin_mul_overflow(value % denominator, numerator, &part)) {
        return false;
    }
    if (__builtin_add_overflow(whole, part / denominator, &sum) || sum > (uint64_t)INT64_MAX) {
        return false;
    }
    *out = (int64_t)sum;
    return true;
}

/* One counter of `hero_sys_network_counters`: its decimal digits, no sign and
 * no zero before them, then one zero byte. */
static void hero_sys_counter(hero_sys_fill *f, uint64_t value) {
    char digits[21];
    size_t n = 0;

    do {
        digits[sizeof digits - 2 - n] = (char)('0' + (int)(value % 10u));
        value /= 10u;
        n += 1;
    } while (value > 0);
    digits[sizeof digits - 1] = '\0';
    hero_sys_put(f, digits + sizeof digits - 1 - n, n + 1);
}

/* The zero byte that ends a name, or a counter the platform does not keep. */
static void hero_sys_zero(hero_sys_fill *f) {
    hero_sys_put(f, "", 1);
}

#endif

#if defined(_WIN32)

/* The most one call of the generator is asked for, which its `ULONG` count
 * can say. */
#define HERO_SYS_RANDOM_CHUNK ((uint64_t)1 << 30)

/* `units` UTF-16 units as UTF-8: a pair as its one character, and a unit that
 * is half of no pair as the three bytes its own number takes. */
static void hero_sys_wide(hero_sys_fill *f, const WCHAR *wide, size_t units) {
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
        hero_sys_put(f, b, n);
    }
}

int64_t hero_sys_host_name(void *buffer, uint64_t count) {
    WCHAR name[HERO_SYS_NAME_ROOM];
    DWORD units = HERO_SYS_NAME_ROOM;
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (!GetComputerNameExW(ComputerNameDnsHostname, name, &units)) {
        return hero_sys_failed_at(HERO_SYS_AT_HOST, (int64_t)GetLastError());
    }
    hero_sys_wide(&f, name, units);
    return hero_sys_filled(&f);
}

/* Windows keeps no call for it: the list of running processes holds, for
 * each, the id of the one that made it. */
int64_t hero_sys_parent_pid(void) {
    DWORD self = GetCurrentProcessId();
    HANDLE all = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W entry;

    if (all == INVALID_HANDLE_VALUE) {
        return hero_sys_failed_at(HERO_SYS_AT_PARENT, (int64_t)GetLastError());
    }
    memset(&entry, 0, sizeof entry);
    entry.dwSize = sizeof entry;
    /* The first call's failure is the list's, told by its number; the walk
     * ending without this process is a list that names it not. */
    if (!Process32FirstW(all, &entry)) {
        DWORD code = GetLastError();

        (void)CloseHandle(all);
        return hero_sys_failed_at(HERO_SYS_AT_PARENT, (int64_t)code);
    }
    do {
        if (entry.th32ProcessID == self) {
            DWORD parent = entry.th32ParentProcessID;

            (void)CloseHandle(all);
            hero_sys_fine();
            return (int64_t)parent;
        }
    } while (Process32NextW(all, &entry));
    (void)CloseHandle(all);
    return hero_sys_fail_why(HERO_SYS_WHY_PARENT_UNLISTED, 0);
}

int64_t hero_sys_user_id(void) {
    return hero_sys_fail_why(HERO_SYS_WHY_NO_USER_IDS, 0);
}

int64_t hero_sys_effective_user_id(void) {
    return hero_sys_fail_why(HERO_SYS_WHY_NO_USER_IDS, 0);
}

int64_t hero_sys_group_id(void) {
    return hero_sys_fail_why(HERO_SYS_WHY_NO_USER_IDS, 0);
}

int64_t hero_sys_effective_group_id(void) {
    return hero_sys_fail_why(HERO_SYS_WHY_NO_USER_IDS, 0);
}

int64_t hero_sys_groups(int64_t *ids, uint64_t count) {
    (void)ids;
    (void)count;
    return hero_sys_fail_why(HERO_SYS_WHY_NO_USER_IDS, 0);
}

/* The runtime's one reading of the page (`hero_layer_page.h`, defect 3108),
 * `GetSystemInfo`'s `dwPageSize` there; a size that is none read as the
 * system's reading in no form. */
int64_t hero_sys_page_size(void) {
    int64_t page = hero_memory_page();

    if (page <= 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    hero_sys_fine();
    return page;
}

int64_t hero_sys_processor_count(void) {
    DWORD_PTR allowed = 0;
    DWORD_PTR machine = 0;
    DWORD active = 0;

    /* The mask is 0 where the process spans more than one group of
     * processors, which then are all its own. */
    if (GetProcessAffinityMask(GetCurrentProcess(), &allowed, &machine) && allowed != 0) {
        hero_sys_fine();
        return (int64_t)__builtin_popcountll((unsigned long long)allowed);
    }
    active = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
    if (active == 0) {
        return hero_sys_failed_at(HERO_SYS_AT_NUMBERS, (int64_t)GetLastError());
    }
    hero_sys_fine();
    return (int64_t)active;
}

/* The number an `HRESULT` is told by: the Windows error it carries, where its
 * facility is Windows' own (`E_ACCESSDENIED` is 5, `E_INVALIDARG` 87), so a
 * row reads it as `GetLastError` would be read; the `HRESULT` itself where
 * it carries none (`E_FAIL`), which no Windows error is, since it is below
 * 0. */
static int64_t hero_sys_hresult(HRESULT answer) {
    if (HRESULT_FACILITY(answer) == FACILITY_WIN32) {
        return (int64_t)HRESULT_CODE(answer);
    }
    return (int64_t)answer;
}

/* A known folder's path. The system allocates it and `CoTaskMemFree` gives it
 * back, whether the call answered one or not (SHGetKnownFolderPath's page). */
static int64_t hero_sys_known(void *buffer, uint64_t count, const KNOWNFOLDERID *which) {
    PWSTR wide = NULL;
    HRESULT answer = S_OK;
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    answer = SHGetKnownFolderPath(which, 0, NULL, &wide);
    if (FAILED(answer) || wide == NULL) {
        CoTaskMemFree(wide);
        if (!FAILED(answer)) {
            return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
        }
        return hero_sys_failed_at(HERO_SYS_AT_HOME, hero_sys_hresult(answer));
    }
    hero_sys_wide(&f, wide, wcslen(wide));
    CoTaskMemFree(wide);
    return hero_sys_filled(&f);
}

int64_t hero_sys_home_folder(void *buffer, uint64_t count) {
    return hero_sys_known(buffer, count, &FOLDERID_Profile);
}

int64_t hero_sys_cache_folder(void *buffer, uint64_t count) {
    return hero_sys_known(buffer, count, &FOLDERID_LocalAppData);
}

int64_t hero_sys_settings_folder(void *buffer, uint64_t count) {
    return hero_sys_known(buffer, count, &FOLDERID_RoamingAppData);
}

int64_t hero_sys_data_folder(void *buffer, uint64_t count) {
    return hero_sys_known(buffer, count, &FOLDERID_RoamingAppData);
}

int64_t hero_sys_state_folder(void *buffer, uint64_t count) {
    return hero_sys_known(buffer, count, &FOLDERID_LocalAppData);
}

int64_t hero_sys_runtime_folder(void *buffer, uint64_t count) {
    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    return hero_sys_fail_why(HERO_SYS_WHY_RUNTIME_NONE, 0);
}

/* ShellExecuteW answers a number above 32 where it did what it was asked, and
 * one of its own at or below it where not (its page). COM is begun for the
 * call where the thread had not begun it, as the page asks, since a handler
 * may be a COM object, and ended after only where this call began it. */
int64_t hero_sys_open(const char *target) {
    WCHAR *wide = NULL;
    int units = 0;
    HRESULT began = S_OK;
    HINSTANCE answer = NULL;
    INT_PTR code = 0;

    if (target == NULL || target[0] == '\0') {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    units = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, target, -1, NULL, 0);
    if (units <= 0) {
        return hero_sys_failed_at(HERO_SYS_AT_TEXT, (int64_t)GetLastError());
    }
    wide = (WCHAR *)HeapAlloc(GetProcessHeap(), 0, (SIZE_T)units * sizeof(WCHAR));
    if (wide == NULL) {
        return hero_sys_fail_why(HERO_SYS_WHY_NO_ROOM, 0);
    }
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, target, -1, wide, units) != units) {
        DWORD why = GetLastError();

        HeapFree(GetProcessHeap(), 0, wide);
        return hero_sys_failed_at(HERO_SYS_AT_TEXT, (int64_t)why);
    }
    began = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    answer = ShellExecuteW(NULL, L"open", wide, NULL, NULL, SW_SHOWNORMAL);
    code = (INT_PTR)answer;
    if (began == S_OK || began == S_FALSE) {
        CoUninitialize();
    }
    HeapFree(GetProcessHeap(), 0, wide);
    if (code > 32) {
        hero_sys_fine();
        return 0;
    }
    return hero_sys_failed_at(HERO_SYS_AT_SHELL, (int64_t)code);
}

/* `SHOpenFolderAndSelectItems` on the item's shell identifier, made from its
 * full path, COM begun on the calling thread where it was not, as
 * `hero_sys_open` begins it: Explorer opens the folder, or brings forward the
 * window already showing it, with the item selected. */
int64_t hero_sys_reveal(const char *path) {
    WCHAR *wide = NULL;
    WCHAR *full = NULL;
    int units = 0;
    DWORD need = 0;
    HRESULT began = S_OK;
    HRESULT made = S_OK;
    HRESULT shown = S_OK;
    PIDLIST_ABSOLUTE item = NULL;

    if (path == NULL || path[0] == '\0') {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    units = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, NULL, 0);
    if (units <= 0) {
        return hero_sys_failed_at(HERO_SYS_AT_TEXT, (int64_t)GetLastError());
    }
    wide = (WCHAR *)HeapAlloc(GetProcessHeap(), 0, (SIZE_T)units * sizeof(WCHAR));
    if (wide == NULL) {
        return hero_sys_fail_why(HERO_SYS_WHY_NO_ROOM, 0);
    }
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, wide, units) != units) {
        DWORD why = GetLastError();

        HeapFree(GetProcessHeap(), 0, wide);
        return hero_sys_failed_at(HERO_SYS_AT_TEXT, (int64_t)why);
    }
    need = GetFullPathNameW(wide, 0, NULL, NULL);
    if (need == 0) {
        DWORD why = GetLastError();

        HeapFree(GetProcessHeap(), 0, wide);
        return hero_sys_failed_at(HERO_SYS_AT_FOLDER, (int64_t)why);
    }
    full = (WCHAR *)HeapAlloc(GetProcessHeap(), 0, (SIZE_T)need * sizeof(WCHAR));
    if (full == NULL) {
        HeapFree(GetProcessHeap(), 0, wide);
        return hero_sys_fail_why(HERO_SYS_WHY_NO_ROOM, 0);
    }
    if (GetFullPathNameW(wide, need, full, NULL) == 0) {
        DWORD why = GetLastError();

        HeapFree(GetProcessHeap(), 0, full);
        HeapFree(GetProcessHeap(), 0, wide);
        return hero_sys_failed_at(HERO_SYS_AT_FOLDER, (int64_t)why);
    }
    HeapFree(GetProcessHeap(), 0, wide);
    began = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    /* `SHParseDisplayName` answers an `HRESULT` where it made no item;
     * `ILCreateFromPathW`, used until then, answers NULL alone, and its page
     * names no reason, so a path gone and no memory read alike. */
    made = SHParseDisplayName(full, NULL, &item, 0, NULL);
    if (SUCCEEDED(made) && item != NULL) {
        shown = SHOpenFolderAndSelectItems(item, 0, NULL, 0);
        ILFree(item);
    }
    if (began == S_OK || began == S_FALSE) {
        CoUninitialize();
    }
    HeapFree(GetProcessHeap(), 0, full);
    if (FAILED(made)) {
        return hero_sys_failed_at(HERO_SYS_AT_ITEM, hero_sys_hresult(made));
    }
    if (item == NULL) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    if (FAILED(shown)) {
        return hero_sys_failed_at(HERO_SYS_AT_SHOW, hero_sys_hresult(shown));
    }
    hero_sys_fine();
    return 0;
}

/* The units of an entry's name: to its first `=` after its first unit, as
 * `runtime/parts/run.c`'s `hero_run_win_name_length` reads one, or the whole
 * entry where it holds no `=` there. */
static size_t hero_sys_name_units(const WCHAR *entry) {
    const WCHAR *eq = entry[0] != L'\0' ? (wcschr)(entry + 1, L'=') : NULL;

    return eq != NULL ? (size_t)(eq - entry) : wcslen(entry);
}

/* Whether an entry of `block` before `e` names `e`'s variable, the names
 * compared as Windows compares them, ordinally and without case
 * (`CompareStringOrdinal`, as `run.c`'s `hero_run_win_name_order`). Only an
 * entry with a name and a `=` names one. */
static bool hero_sys_named_before(const WCHAR *block, const WCHAR *e, size_t units) {
    for (const WCHAR *b = block; b != e; b += wcslen(b) + 1) {
        size_t theirs = hero_sys_name_units(b);

        if (b[0] != L'=' && b[theirs] == L'=' && CompareStringOrdinal(b, (int)theirs, e, (int)units, TRUE) == CSTR_EQUAL) {
            return true;
        }
    }
    return false;
}

/* How `hero_sys_value_of` answered. */
typedef enum { HERO_SYS_VALUE_GIVEN, HERO_SYS_VALUE_UNSET, HERO_SYS_VALUE_NO_ROOM } hero_sys_value;

/* The value `GetEnvironmentVariableW` answers for the `units` units of name
 * `e` opens with, into `*value`, a buffer of the process's heap the caller
 * frees, its units without the zero after them in `*length`; asked again
 * where it grew between the size and the value, as `parts/os.c`'s
 * `hero_env_shown` asks. UNSET where the variable is not set now, NO_ROOM
 * where the heap has none. */
static hero_sys_value hero_sys_value_of(const WCHAR *e, size_t units, WCHAR **value, DWORD *length) {
    WCHAR *name = (WCHAR *)HeapAlloc(GetProcessHeap(), 0, (units + 1) * sizeof(WCHAR));
    DWORD room = 0;

    if (name == NULL) {
        return HERO_SYS_VALUE_NO_ROOM;
    }
    memcpy(name, e, units * sizeof(WCHAR));
    name[units] = L'\0';
    room = GetEnvironmentVariableW(name, NULL, 0);
    while (room > 0) {
        WCHAR *held = (WCHAR *)HeapAlloc(GetProcessHeap(), 0, (SIZE_T)room * sizeof(WCHAR));
        DWORD got = 0;

        if (held == NULL) {
            HeapFree(GetProcessHeap(), 0, name);
            return HERO_SYS_VALUE_NO_ROOM;
        }
        SetLastError(0);
        got = GetEnvironmentVariableW(name, held, room);
        if (got < room && !(got == 0 && GetLastError() == ERROR_ENVVAR_NOT_FOUND)) {
            HeapFree(GetProcessHeap(), 0, name);
            *value = held;
            *length = got;
            return HERO_SYS_VALUE_GIVEN;
        }
        HeapFree(GetProcessHeap(), 0, held);
        room = got;
    }
    HeapFree(GetProcessHeap(), 0, name);
    return HERO_SYS_VALUE_UNSET;
}

/* The block is a copy the system makes for this call, each variable ended by
 * a zero unit and the block by one more.
 *
 * A NAME IS HANDED ONCE, AS `hero_env_shown` READS IT (defect 2800). Windows
 * compares names without case, and a block this process was handed may hold
 * one name twice, `PATH` and `Path`, where a parent passed `CreateProcessW` a
 * block it built itself; the system's own setters keep a name once. Handed
 * through whole, the two became two keys of `os.env_all`, the second's value
 * not the one `os.env` answers. So an entry whose name an earlier entry
 * holds, compared as Windows compares names, is left out; the first keeps
 * its spelling, and its value is the one `GetEnvironmentVariableW` answers
 * for that name, which `parts/os.c`'s `hero_env_shown`, `os.env`'s read,
 * answers too, so the two agree whichever entry Windows reads (unrun on the
 * box: which one it reads, the issue's open question). A variable unset
 * between the two readings keeps the block's own value; the layer writes
 * none (NO DOOR WRITES THE ENVIRONMENT). */
int64_t hero_sys_environment(void *buffer, uint64_t count) {
    LPWCH block = NULL;
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    SetLastError(0);
    block = GetEnvironmentStringsW();
    if (block == NULL) {
        return hero_sys_failed_at(HERO_SYS_AT_ENVIRONMENT, (int64_t)GetLastError());
    }
    for (const WCHAR *e = block; *e != L'\0'; e += wcslen(e) + 1) {
        size_t whole = wcslen(e);
        size_t units = hero_sys_name_units(e);
        WCHAR *value = NULL;
        DWORD length = 0;
        hero_sys_value read = HERO_SYS_VALUE_UNSET;

        if (e[0] == L'=') {
            continue;
        }
        if (units == whole) {
            /* No `=`: handed as it stands, as on POSIX. */
            hero_sys_wide(&f, e, whole);
            hero_sys_put(&f, "", 1);
            continue;
        }
        if (hero_sys_named_before(block, e, units)) {
            continue;
        }
        read = hero_sys_value_of(e, units, &value, &length);
        if (read == HERO_SYS_VALUE_NO_ROOM) {
            (void)FreeEnvironmentStringsW(block);
            return hero_sys_fail_why(HERO_SYS_WHY_NO_ROOM, 0);
        }
        hero_sys_wide(&f, e, units + 1);
        if (read == HERO_SYS_VALUE_GIVEN) {
            hero_sys_wide(&f, value, (size_t)length);
            HeapFree(GetProcessHeap(), 0, value);
        } else {
            hero_sys_wide(&f, e + units + 1, whole - units - 1);
        }
        hero_sys_put(&f, "", 1);
    }
    (void)FreeEnvironmentStringsW(block);
    return hero_sys_filled(&f);
}

int64_t hero_sys_random(void *buffer, uint64_t count) {
    unsigned char *at = buffer;
    uint64_t left = count;

    if (!hero_sys_room(buffer, count) || count > (uint64_t)INT64_MAX) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    while (left > 0) {
        ULONG chunk = left < HERO_SYS_RANDOM_CHUNK ? (ULONG)left : (ULONG)HERO_SYS_RANDOM_CHUNK;
        NTSTATUS status = BCryptGenRandom(NULL, at, chunk, BCRYPT_USE_SYSTEM_PREFERRED_RNG);

        if (status < 0) {
            return hero_sys_failed_at(HERO_SYS_AT_RANDOM, (int64_t)status);
        }
        at += chunk;
        left -= chunk;
    }
    hero_sys_fine();
    return (int64_t)count;
}

int64_t hero_sys_terminal_size(int64_t *columns, int64_t *rows) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE out = NULL;
    int64_t wide = 0;
    int64_t tall = 0;

    if (columns == NULL || rows == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    /* NULL is a process started with no standard output (GetStdHandle's
     * page); `INVALID_HANDLE_VALUE` the call refused, by its number. */
    out = GetStdHandle(STD_OUTPUT_HANDLE);
    if (out == NULL) {
        return hero_sys_fail_why(HERO_SYS_WHY_TERMINAL_NO_OUTPUT, 0);
    }
    if (out == INVALID_HANDLE_VALUE) {
        return hero_sys_failed_at(HERO_SYS_AT_TERMINAL, (int64_t)GetLastError());
    }
    memset(&info, 0, sizeof info);
    if (!GetConsoleScreenBufferInfo(out, &info)) {
        return hero_sys_failed_at(HERO_SYS_AT_TERMINAL, (int64_t)GetLastError());
    }
    wide = (int64_t)info.srWindow.Right - (int64_t)info.srWindow.Left + 1;
    tall = (int64_t)info.srWindow.Bottom - (int64_t)info.srWindow.Top + 1;
    if (wide <= 0 || tall <= 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_TERMINAL_SIZELESS, 0);
    }
    *columns = wide;
    *rows = tall;
    hero_sys_fine();
    return 0;
}

int64_t hero_sys_system(void) {
    hero_sys_fine();
    return HERO_SYS_SYSTEM_WINDOWS;
}

/* `value` in decimal: its digits, no sign and no zero before them. */
static void hero_sys_decimal(hero_sys_fill *f, uint64_t value) {
    char digits[20];
    size_t n = 0;

    do {
        digits[sizeof digits - 1 - n] = (char)('0' + (int)(value % 10u));
        value /= 10u;
        n += 1;
    } while (value > 0);
    hero_sys_put(f, digits + sizeof digits - n, n);
}

/* `RtlGetVersion`'s shape, from its page: it fills the record whose size the
 * caller set and answers an `NTSTATUS`, below 0 where it failed. */
typedef LONG(WINAPI *hero_sys_rtl_version)(OSVERSIONINFOW *);

int64_t hero_sys_system_version(void *buffer, uint64_t count) {
    HMODULE ntdll = NULL;
    FARPROC found = NULL;
    hero_sys_rtl_version version = NULL;
    OSVERSIONINFOW info;
    LONG status = 0;
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    /* `ntdll` is in every process before its first instruction, so it is
     * found rather than loaded, and nothing is given back. */
    ntdll = GetModuleHandleW(L"ntdll.dll");
    if (ntdll == NULL) {
        return hero_sys_failed_at(HERO_SYS_AT_VERSION, (int64_t)GetLastError());
    }
    found = GetProcAddress(ntdll, "RtlGetVersion");
    if (found == NULL) {
        return hero_sys_failed_at(HERO_SYS_AT_VERSION, (int64_t)GetLastError());
    }
    /* Through the one function type C lets any other become and come back
     * from, so no cast joins two unrelated shapes. */
    version = (hero_sys_rtl_version)(void (*)(void))found;
    memset(&info, 0, sizeof info);
    info.dwOSVersionInfoSize = sizeof info;
    status = version(&info);
    if (status < 0) {
        return hero_sys_failed_at(HERO_SYS_AT_VERSION, (int64_t)status);
    }
    hero_sys_decimal(&f, info.dwMajorVersion);
    hero_sys_put(&f, ".", 1);
    hero_sys_decimal(&f, info.dwMinorVersion);
    hero_sys_put(&f, ".", 1);
    hero_sys_decimal(&f, info.dwBuildNumber);
    return hero_sys_filled(&f);
}

int64_t hero_sys_user_name(void *buffer, uint64_t count) {
    WCHAR name[HERO_SYS_NAME_ROOM];
    DWORD units = HERO_SYS_NAME_ROOM;
    size_t length = 0;
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (!GetUserNameW(name, &units)) {
        return hero_sys_failed_at(HERO_SYS_AT_NAME, (int64_t)GetLastError());
    }
    /* `units` counts the zero unit that ends the name; the name is read up
     * to that unit and never past the room. */
    while (length < (size_t)units && length < HERO_SYS_NAME_ROOM && name[length] != L'\0') {
        length += 1;
    }
    if (length == 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_NAME_NO_RECORD, 0);
    }
    hero_sys_wide(&f, name, length);
    return hero_sys_filled(&f);
}

/* A `FILETIME` span, 100-nanosecond units in two halves, as nanoseconds;
 * false where it does not fit. */
static bool hero_sys_filetime(const FILETIME *span, int64_t *out) {
    uint64_t units = ((uint64_t)span->dwHighDateTime << 32) | (uint64_t)span->dwLowDateTime;

    if (units > (uint64_t)INT64_MAX) {
        return false;
    }
    return hero_sys_nanoseconds((int64_t)(units / 10000000u), (int64_t)(units % 10000000u), 100, out);
}

int64_t hero_sys_process_times(int64_t *user_ns, int64_t *system_ns) {
    FILETIME created;
    FILETIME ended;
    FILETIME kernel;
    FILETIME user;
    int64_t in_user = 0;
    int64_t in_system = 0;

    if (user_ns == NULL || system_ns == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (!GetProcessTimes(GetCurrentProcess(), &created, &ended, &kernel, &user)) {
        return hero_sys_failed_at(HERO_SYS_AT_TIMES, (int64_t)GetLastError());
    }
    if (!hero_sys_filetime(&user, &in_user) || !hero_sys_filetime(&kernel, &in_system)) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    *user_ns = in_user;
    *system_ns = in_system;
    hero_sys_fine();
    return 0;
}

/* Windows keeps no average of the processes waiting to run. */
int64_t hero_sys_load_average(int64_t *one, int64_t *five, int64_t *fifteen) {
    if (one == NULL || five == NULL || fifteen == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    return hero_sys_fail_why(HERO_SYS_WHY_LOAD_WINDOWS, 0);
}

/* `ullAvailPhys` is the memory of the standby, free and zeroed lists, which
 * Windows hands a program without writing anything out (the reference of
 * `MEMORYSTATUSEX`). */
int64_t hero_sys_memory(int64_t *total, int64_t *available) {
    MEMORYSTATUSEX status;
    DWORDLONG free_now = 0;

    if (total == NULL || available == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    memset(&status, 0, sizeof status);
    status.dwLength = (DWORD)sizeof status;
    if (!GlobalMemoryStatusEx(&status)) {
        return hero_sys_failed_at(HERO_SYS_AT_MEMORY, (int64_t)GetLastError());
    }
    if (status.ullTotalPhys == 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    if (status.ullTotalPhys > (DWORDLONG)INT64_MAX) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    free_now = status.ullAvailPhys < status.ullTotalPhys ? status.ullAvailPhys : status.ullTotalPhys;
    *total = (int64_t)status.ullTotalPhys;
    *available = (int64_t)free_now;
    hero_sys_fine();
    return 0;
}

/* A `FILETIME` span's 100-nanosecond units, its two halves joined. */
static uint64_t hero_sys_units(const FILETIME *span) {
    return ((uint64_t)span->dwHighDateTime << 32) | (uint64_t)span->dwLowDateTime;
}

/* `GetSystemTimes` sums every processor's time; its kernel time holds the
 * idle time (its page), which is taken out of it here. Windows tells no time
 * waiting for a read and none stolen by a hypervisor apart. */
int64_t hero_sys_cpu_times(int64_t *user_us, int64_t *system_us, int64_t *idle_us, int64_t *waiting_us, int64_t *stolen_us) {
    FILETIME idle;
    FILETIME kernel;
    FILETIME user;
    uint64_t in_idle = 0;
    uint64_t in_kernel = 0;
    int64_t idle_now = 0;
    int64_t system_now = 0;
    int64_t user_now = 0;

    if (user_us == NULL || system_us == NULL || idle_us == NULL || waiting_us == NULL || stolen_us == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (!GetSystemTimes(&idle, &kernel, &user)) {
        return hero_sys_failed_at(HERO_SYS_AT_PROCESSORS, (int64_t)GetLastError());
    }
    in_idle = hero_sys_units(&idle);
    in_kernel = hero_sys_units(&kernel);
    if (in_kernel < in_idle) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    if (!hero_sys_scaled(in_idle, 1, 10, &idle_now) || !hero_sys_scaled(in_kernel - in_idle, 1, 10, &system_now) || !hero_sys_scaled(hero_sys_units(&user), 1, 10, &user_now)) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    *user_us = user_now;
    *system_us = system_now;
    *idle_us = idle_now;
    *waiting_us = 0;
    *stolen_us = 0;
    hero_sys_fine();
    return 0;
}

/* `OpenProcess` refuses an id no process has with `ERROR_INVALID_PARAMETER`
 * (its page), which is that id not found. The handle asks for the least
 * access both calls need, which a process of another user still grants where
 * it is not protected; it is closed before any answer. */
int64_t hero_sys_process_usage(int64_t pid, int64_t *resident, int64_t *virtual_bytes, int64_t *user_ns, int64_t *system_ns) {
    HANDLE process = NULL;
    FILETIME created;
    FILETIME ended;
    FILETIME kernel;
    FILETIME user;
    PROCESS_MEMORY_COUNTERS counters;
    int64_t in_user = 0;
    int64_t in_system = 0;
    BOOL timed = FALSE;
    BOOL counted = FALSE;
    DWORD code = 0;

    if (resident == NULL || virtual_bytes == NULL || user_ns == NULL || system_ns == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (pid < 1) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (pid > (int64_t)MAXDWORD) {
        return hero_sys_fail_why(HERO_SYS_WHY_PROCESS_ID_LARGE, 0);
    }
    process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, (DWORD)pid);
    if (process == NULL) {
        return hero_sys_failed_at(HERO_SYS_AT_PROCESS, (int64_t)GetLastError());
    }
    memset(&counters, 0, sizeof counters);
    counters.cb = (DWORD)sizeof counters;
    timed = GetProcessTimes(process, &created, &ended, &kernel, &user);
    if (!timed) {
        code = GetLastError();
    } else {
        counted = K32GetProcessMemoryInfo(process, &counters, (DWORD)sizeof counters);
        if (!counted) {
            code = GetLastError();
        }
    }
    (void)CloseHandle(process);
    if (!timed || !counted) {
        return hero_sys_failed_at(HERO_SYS_AT_PROCESS, (int64_t)code);
    }
    if (!hero_sys_filetime(&user, &in_user) || !hero_sys_filetime(&kernel, &in_system)) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    if ((uint64_t)counters.WorkingSetSize > (uint64_t)INT64_MAX || (uint64_t)counters.PagefileUsage > (uint64_t)INT64_MAX) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    *resident = (int64_t)counters.WorkingSetSize;
    *virtual_bytes = (int64_t)counters.PagefileUsage;
    *user_ns = in_user;
    *system_ns = in_system;
    hero_sys_fine();
    return 0;
}

/* `GetIfTable2` hands a table it allocated, given back by `FreeMibTable`
 * whatever is written. A filter interface (an NDIS filter over another,
 * which the row's flags name) counts again its interface's packets and is
 * left out. A row's counters are 64 bits; a sum that does not fit is a
 * reading gone wrong. */
int64_t hero_sys_network_counters(void *buffer, uint64_t count) {
    MIB_IF_TABLE2 *table = NULL;
    hero_sys_fill f = hero_sys_into(buffer, count);
    DWORD code = 0;
    bool over = false;

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    code = GetIfTable2(&table);
    if (code != NO_ERROR) {
        return hero_sys_failed_at(HERO_SYS_AT_NET, (int64_t)code);
    }
    if (table == NULL) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    for (ULONG i = 0; i < table->NumEntries && !over; i += 1) {
        const MIB_IF_ROW2 *row = &table->Table[i];
        uint64_t packets_in = 0;
        uint64_t packets_out = 0;

        if (row->InterfaceAndOperStatusFlags.FilterInterface) {
            continue;
        }
        if (__builtin_add_overflow((uint64_t)row->InUcastPkts, (uint64_t)row->InNUcastPkts, &packets_in) || __builtin_add_overflow((uint64_t)row->OutUcastPkts, (uint64_t)row->OutNUcastPkts, &packets_out)) {
            over = true;
            break;
        }
        hero_sys_wide(&f, row->Alias, wcsnlen(row->Alias, sizeof row->Alias / sizeof row->Alias[0]));
        hero_sys_zero(&f);
        hero_sys_counter(&f, (uint64_t)row->InOctets);
        hero_sys_counter(&f, (uint64_t)row->OutOctets);
        hero_sys_counter(&f, packets_in);
        hero_sys_counter(&f, packets_out);
        hero_sys_counter(&f, (uint64_t)row->InErrors);
        hero_sys_counter(&f, (uint64_t)row->OutErrors);
        hero_sys_counter(&f, (uint64_t)row->InDiscards);
        hero_sys_counter(&f, (uint64_t)row->OutDiscards);
    }
    FreeMibTable(table);
    if (over) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    return hero_sys_filled(&f);
}

#else

/* The most `getentropy` hands in one call (its page: `EIO` past 256). */
#define HERO_SYS_ENTROPY_CHUNK 256u
/* The room the system's record of a user is read into. */
#define HERO_SYS_RECORD_ROOM 4096
/* How often the groups are asked again where their list grew between the
 * count and the reading. */
#define HERO_SYS_GROUP_TRIES 4
/* The words of the set of processors Linux is asked for, 8,192 processors on
 * a machine of 64 bits. */
#define HERO_SYS_CPU_WORDS 128

_Static_assert(sizeof(gid_t) <= sizeof(int64_t) && _Alignof(gid_t) <= _Alignof(int64_t), "the groups are widened in the caller's own buffer");

static void hero_sys_text(hero_sys_fill *f, const char *text) {
    hero_sys_put(f, text, strlen(text));
}

int64_t hero_sys_host_name(void *buffer, uint64_t count) {
    char name[HERO_SYS_NAME_ROOM + 1];
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    /* A name cut short need not end with a zero byte (POSIX): the room is
     * zeroed, and its last byte is never the system's. */
    memset(name, 0, sizeof name);
    if (gethostname(name, HERO_SYS_NAME_ROOM) != 0) {
        return hero_sys_failed_at(HERO_SYS_AT_HOST, (int64_t)errno);
    }
    hero_sys_text(&f, name);
    return hero_sys_filled(&f);
}

int64_t hero_sys_parent_pid(void) {
    hero_sys_fine();
    return (int64_t)getppid();
}

int64_t hero_sys_user_id(void) {
    hero_sys_fine();
    return (int64_t)getuid();
}

int64_t hero_sys_effective_user_id(void) {
    hero_sys_fine();
    return (int64_t)geteuid();
}

int64_t hero_sys_group_id(void) {
    hero_sys_fine();
    return (int64_t)getgid();
}

int64_t hero_sys_effective_group_id(void) {
    hero_sys_fine();
    return (int64_t)getegid();
}

int64_t hero_sys_groups(int64_t *ids, uint64_t count) {
    if (ids == NULL && count > 0) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    for (int attempt = 0; attempt < HERO_SYS_GROUP_TRIES; attempt += 1) {
        int have = getgroups(0, NULL);
        int got = 0;

        if (have < 0) {
            return hero_sys_failed_at(HERO_SYS_AT_GROUPS, (int64_t)errno);
        }
        if (have == 0 || (uint64_t)have > count) {
            hero_sys_fine();
            return (int64_t)have;
        }
        got = getgroups(have, (gid_t *)(void *)ids);
        if (got < 0) {
            int code = errno;

            /* The list grew between the two calls: asked again. */
            if (code == EINVAL) {
                continue;
            }
            return hero_sys_failed_at(HERO_SYS_AT_GROUPS, (int64_t)code);
        }
        for (int i = got - 1; i >= 0; i -= 1) {
            gid_t id;
            int64_t widened = 0;

            memcpy(&id, (const unsigned char *)ids + (size_t)i * sizeof id, sizeof id);
            widened = (int64_t)id;
            memcpy((unsigned char *)ids + (size_t)i * sizeof widened, &widened, sizeof widened);
        }
        hero_sys_fine();
        return (int64_t)got;
    }
    return hero_sys_failed_at(HERO_SYS_AT_GROUPS, EINVAL);
}

/* The runtime's one reading of the page (`hero_layer_page.h`, defect 3108):
 * on Darwin the kernel's `vm_page_size`, which a sandbox refusing `sysctl`
 * reads leaves whole where `sysconf` answered -1 with EPERM. */
int64_t hero_sys_page_size(void) {
    int64_t page = hero_memory_page();

    if (page <= 0) {
        return hero_sys_failed_at(HERO_SYS_AT_NUMBERS, (int64_t)errno);
    }
    hero_sys_fine();
    return page;
}

int64_t hero_sys_processor_count(void) {
    long online = 0;

#if defined(__linux__)
    /* The kernel's own call, by its number: the C library declares its
     * wrapper only under `_GNU_SOURCE`, which this member cannot define above
     * its own header. It answers how many bytes of the set it wrote
     * (sched_setaffinity(2), "C library/kernel differences"), and refuses a
     * machine of more processors than the set holds, which is then asked how
     * many are online. */
    unsigned long allowed_set[HERO_SYS_CPU_WORDS];
    long wrote = 0;

    memset(allowed_set, 0, sizeof allowed_set);
    wrote = syscall(SYS_sched_getaffinity, 0, sizeof allowed_set, allowed_set);
    if (wrote > 0 && (size_t)wrote <= sizeof allowed_set) {
        int64_t allowed = 0;

        for (size_t i = 0; i < (size_t)wrote / sizeof allowed_set[0]; i += 1) {
            allowed += (int64_t)__builtin_popcountl(allowed_set[i]);
        }
        if (allowed > 0) {
            hero_sys_fine();
            return allowed;
        }
    }
#endif
    errno = 0;
    online = sysconf(_SC_NPROCESSORS_ONLN);
#if defined(__APPLE__)
    /* Darwin's `sysconf` reads `sysctl`'s `hw.activecpu`, which a sandbox
     * refusing `sysctl` reads keeps from it, -1 with EPERM; Mach's
     * `host_info` asks no `sysctl` and tells the processors now available
     * the same (defect 3114, measured on this Mac on 2026-12-08: 8 and 8
     * plain, -1 and 8 under `(deny sysctl-read)`). */
    if (online <= 0) {
        int refused = errno;
        host_basic_info_data_t basic;
        mach_msg_type_number_t words = HOST_BASIC_INFO_COUNT;
        /* The reference `mach_host_self` adds is given back whatever the
         * question answered, as in `hero_sys_memory`. */
        mach_port_t host = mach_host_self();
        kern_return_t asked = host_info(host, HOST_BASIC_INFO, (host_info_t)&basic, &words);

        (void)mach_port_deallocate(mach_task_self(), host);
        if (asked == KERN_SUCCESS && basic.avail_cpus > 0) {
            hero_sys_fine();
            return (int64_t)basic.avail_cpus;
        }
        errno = refused;
    }
#endif
    if (online <= 0) {
        return hero_sys_failed_at(HERO_SYS_AT_NUMBERS, (int64_t)errno);
    }
    hero_sys_fine();
    return (int64_t)online;
}

/* Whether `getpwuid_r`'s answer `refused`, with no record found, is no
 * record of the id. Darwin answers 0; Linux's getpwnam(3) lists `0 or ENOENT
 * or ESRCH or EBADF or EPERM or ...` under *the given name or uid was not
 * found*, as a module of the system's name service may answer it. */
static bool hero_sys_no_record(int refused) {
#if defined(__linux__)
    return refused == 0 || refused == ENOENT || refused == ESRCH || refused == EBADF || refused == EPERM;
#else
    return refused == 0;
#endif
}

/* The user's home folder: `$HOME`, or where it is unset or empty the folder
 * the system's record of the user names, read into `room`. NULL with the
 * failure set where neither names one. */
static const char *hero_sys_home(char *room, size_t size) {
    const char *home = getenv("HOME");
    struct passwd record;
    struct passwd *found = NULL;
    int refused = 0;

    if (home != NULL && home[0] != '\0') {
        return home;
    }
    refused = getpwuid_r(getuid(), &record, room, size, &found);
    if (found == NULL) {
        if (hero_sys_no_record(refused)) {
            (void)hero_sys_fail_why(HERO_SYS_WHY_HOME_NO_RECORD, refused);
        } else {
            (void)hero_sys_failed_at(HERO_SYS_AT_HOME, refused);
        }
        return NULL;
    }
    if (found->pw_dir == NULL || found->pw_dir[0] == '\0') {
        (void)hero_sys_fail_why(HERO_SYS_WHY_HOME_NO_FOLDER, 0);
        return NULL;
    }
    return found->pw_dir;
}

int64_t hero_sys_home_folder(void *buffer, uint64_t count) {
    char room[HERO_SYS_RECORD_ROOM];
    const char *home = NULL;
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    home = hero_sys_home(room, sizeof room);
    if (home == NULL) {
        return -1;
    }
    hero_sys_text(&f, home);
    return hero_sys_filled(&f);
}

/* The folder `variable` names where it is set to an absolute path (the XDG
 * rule: one that is not is ignored), else `below` under the home folder,
 * whose own last slashes are left out; a NULL `variable` asks none. */
static int64_t hero_sys_below_home(void *buffer, uint64_t count, const char *variable, const char *below) {
    char room[HERO_SYS_RECORD_ROOM];
    const char *named = variable != NULL ? getenv(variable) : NULL;
    const char *home = NULL;
    size_t length = 0;
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (named != NULL && named[0] == '/') {
        hero_sys_text(&f, named);
        return hero_sys_filled(&f);
    }
    home = hero_sys_home(room, sizeof room);
    if (home == NULL) {
        return -1;
    }
    length = strlen(home);
    while (length > 0 && home[length - 1] == '/') {
        length -= 1;
    }
    hero_sys_put(&f, home, length);
    hero_sys_text(&f, below);
    return hero_sys_filled(&f);
}

int64_t hero_sys_cache_folder(void *buffer, uint64_t count) {
#if defined(__APPLE__)
    return hero_sys_below_home(buffer, count, NULL, "/Library/Caches");
#else
    return hero_sys_below_home(buffer, count, "XDG_CACHE_HOME", "/.cache");
#endif
}

int64_t hero_sys_settings_folder(void *buffer, uint64_t count) {
#if defined(__APPLE__)
    return hero_sys_below_home(buffer, count, NULL, "/Library/Application Support");
#else
    return hero_sys_below_home(buffer, count, "XDG_CONFIG_HOME", "/.config");
#endif
}

int64_t hero_sys_data_folder(void *buffer, uint64_t count) {
#if defined(__APPLE__)
    return hero_sys_below_home(buffer, count, NULL, "/Library/Application Support");
#else
    return hero_sys_below_home(buffer, count, "XDG_DATA_HOME", "/.local/share");
#endif
}

int64_t hero_sys_state_folder(void *buffer, uint64_t count) {
#if defined(__APPLE__)
    return hero_sys_below_home(buffer, count, NULL, "/Library/Application Support");
#else
    return hero_sys_below_home(buffer, count, "XDG_STATE_HOME", "/.local/state");
#endif
}

/* The room Darwin's temporary folder is read into: a path under
 * `/var/folders`, some fifty bytes. */
#define HERO_SYS_TEMP_ROOM 1024

int64_t hero_sys_runtime_folder(void *buffer, uint64_t count) {
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
#if defined(__APPLE__)
    {
        char room[HERO_SYS_TEMP_ROOM];
        size_t needed = 0;
        size_t length = 0;

        errno = 0;
        needed = confstr(_CS_DARWIN_USER_TEMP_DIR, room, sizeof room);
        if (needed == 0) {
            return hero_sys_failed_at(HERO_SYS_AT_RUNTIME, (int64_t)errno);
        }
        if (needed > sizeof room) {
            return hero_sys_fail_why(HERO_SYS_WHY_RUNTIME_LONG, 0);
        }
        length = strlen(room);
        while (length > 1 && room[length - 1] == '/') {
            length -= 1;
        }
        hero_sys_put(&f, room, length);
    }
#else
    {
        const char *named = getenv("XDG_RUNTIME_DIR");

        if (named == NULL || named[0] != '/') {
            return hero_sys_fail_why(HERO_SYS_WHY_RUNTIME_UNSET, 0);
        }
        hero_sys_text(&f, named);
    }
#endif
    return hero_sys_filled(&f);
}

/* Starts the program `arguments[0]` names with the rest of `arguments`, no
 * shell between, every signal at its default and none blocked, whatever the
 * program set (a runtime that ignores SIGPIPE, a thread that blocks SIGINT),
 * its output and errors sent to `/dev/null` where `quiet`, and waits for it,
 * a wait that a signal breaks asked again. A name with a `/` is that file,
 * any other is found by `PATH`. 0 with `*code` its exit status and
 * `*by_signal` 0, or `*by_signal` the signal that ended it; -1 with the failure
 * set where it could not be started (`HERO_SYS_AT_SPAWN`) or its end was not
 * read (`HERO_SYS_AT_WAIT`). */
static int64_t hero_sys_launch(char *const arguments[], bool quiet, int *code, int *by_signal) {
#if defined(__APPLE__)
    char **environment = *_NSGetEnviron();
#else
    char **environment = environ;
#endif
    posix_spawnattr_t attributes;
    posix_spawn_file_actions_t actions;
    sigset_t none;
    sigset_t every;
    pid_t child = 0;
    int status = 0;
    int refused = 0;

    refused = posix_spawnattr_init(&attributes);
    if (refused != 0) {
        return hero_sys_failed_at(HERO_SYS_AT_SPAWN, refused);
    }
    refused = posix_spawn_file_actions_init(&actions);
    if (refused != 0) {
        (void)posix_spawnattr_destroy(&attributes);
        return hero_sys_failed_at(HERO_SYS_AT_SPAWN, refused);
    }
    sigemptyset(&none);
    sigfillset(&every);
    sigdelset(&every, SIGKILL);
    sigdelset(&every, SIGSTOP);
    refused = posix_spawnattr_setsigmask(&attributes, &none);
    if (refused == 0) {
        refused = posix_spawnattr_setsigdefault(&attributes, &every);
    }
    if (refused == 0) {
        refused = posix_spawnattr_setflags(&attributes, POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF);
    }
    if (refused == 0 && quiet) {
        refused = posix_spawn_file_actions_addopen(&actions, 1, "/dev/null", O_WRONLY, 0);
        if (refused == 0) {
            refused = posix_spawn_file_actions_addopen(&actions, 2, "/dev/null", O_WRONLY, 0);
        }
    }
    if (refused == 0) {
        if ((strchr)(arguments[0], '/') != NULL) {
            refused = posix_spawn(&child, arguments[0], &actions, &attributes, arguments, environment);
        } else {
            refused = posix_spawnp(&child, arguments[0], &actions, &attributes, arguments, environment);
        }
    }
    (void)posix_spawn_file_actions_destroy(&actions);
    (void)posix_spawnattr_destroy(&attributes);
    if (refused != 0) {
        return hero_sys_failed_at(HERO_SYS_AT_SPAWN, refused);
    }
    while (waitpid(child, &status, 0) < 0) {
        int why = errno;

        if (why != EINTR) {
            return hero_sys_failed_at(HERO_SYS_AT_WAIT, why);
        }
    }
    *by_signal = 0;
    if (WIFEXITED(status)) {
        *code = WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        *code = 0;
        *by_signal = WTERMSIG(status);
    } else {
        *code = status;
    }
    return 0;
}

/* What the launcher's end answers: 0 for an exit status of 0; the reason of
 * any other status (`HERO_SYS_AT_LAUNCHER`, the status the number), and of
 * a signal that ended it (`HERO_SYS_AT_SIGNALLED`, the signal the number),
 * never a status read as a system's error. */
static int64_t hero_sys_launched(int code, int by_signal) {
    if (by_signal != 0) {
        return hero_sys_failed_at(HERO_SYS_AT_SIGNALLED, by_signal);
    }
    if (code == 0) {
        hero_sys_fine();
        return 0;
    }
    return hero_sys_failed_at(HERO_SYS_AT_LAUNCHER, code);
}

#if defined(__APPLE__)
#define HERO_SYS_OPENER "/usr/bin/open"
#else
#define HERO_SYS_OPENER "xdg-open"
#endif

int64_t hero_sys_open(const char *target) {
    char opener[] = HERO_SYS_OPENER;
    char *arguments[3];
    int code = 0;
    int by_signal = 0;

    if (target == NULL || target[0] == '\0') {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    arguments[0] = opener;
    arguments[1] = (char *)(uintptr_t)target;
    arguments[2] = NULL;
    if (hero_sys_launch(arguments, false, &code, &by_signal) != 0) {
        return -1;
    }
    return hero_sys_launched(code, by_signal);
}

#if !defined(__APPLE__)

/* The bytes a `file:` URI writes as themselves in a path: RFC 3986's
 * unreserved characters and the `/` between segments. Every other byte is
 * written `%` and two hexadecimal digits, a `,` among them, which dbus-send
 * would otherwise read as the end of an array's element. */
static bool hero_sys_uri_plain(unsigned char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '.' ||
           c == '_' || c == '~' || c == '/';
}

/* The room a path's URI is built in: a folder's real path and a name, each
 * under `PATH_MAX` bytes and each byte at most three of the URI's, and the
 * words around them. */
#define HERO_SYS_URI (3 * 2 * PATH_MAX + 64)

#endif

/* On Darwin `/usr/bin/open -R`, which Finder answers by selecting the item in
 * a window of its folder. On every other POSIX the freedesktop.org file
 * manager interface over the session's D-Bus (`org.freedesktop.FileManager1`,
 * `ShowItems`, by `dbus-send`), the item named by a `file:` URI of its folder's
 * real path and its own name, so a link is shown as itself; where no file
 * manager answers it (no session bus, no `dbus-send`, a desktop with none),
 * the folder holding the item is opened by `xdg-open`, shown without the item
 * selected, as Chromium's `ShowItemInFolder` falls back. */
int64_t hero_sys_reveal(const char *path) {
    int code = 0;
    int by_signal = 0;

    if (path == NULL || path[0] == '\0') {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
#if defined(__APPLE__)
    {
        char opener[] = HERO_SYS_OPENER;
        char flag[] = "-R";
        char *arguments[4];

        arguments[0] = opener;
        arguments[1] = flag;
        arguments[2] = (char *)(uintptr_t)path;
        arguments[3] = NULL;
        if (hero_sys_launch(arguments, false, &code, &by_signal) != 0) {
            return -1;
        }
        return hero_sys_launched(code, by_signal);
    }
#else
    {
        char trimmed[PATH_MAX];
        char folder[PATH_MAX];
        char real[PATH_MAX];
        const char *name = NULL;
        size_t length = strlen(path);
        char *cut = NULL;
        char *uri = NULL;
        size_t at = 0;
        static const char hex[] = "0123456789ABCDEF";
        char sender[] = "dbus-send";
        char session[] = "--session";
        char reply[] = "--print-reply";
        char destination[] = "--dest=org.freedesktop.FileManager1";
        char call[] = "--type=method_call";
        char object[] = "/org/freedesktop/FileManager1";
        char method[] = "org.freedesktop.FileManager1.ShowItems";
        char startup[] = "string:";
        char opener[] = HERO_SYS_OPENER;
        char *arguments[10];
        char *folder_arguments[3];

        if (length >= sizeof trimmed) {
            return hero_sys_fail_why(HERO_SYS_WHY_PATH_LONG, 0);
        }
        memcpy(trimmed, path, length + 1);
        while (length > 1 && trimmed[length - 1] == '/') {
            length -= 1;
            trimmed[length] = '\0';
        }
        cut = (strrchr)(trimmed, '/');
        if (cut == NULL) {
            memcpy(folder, ".", 2);
            name = trimmed;
        } else if (cut == trimmed) {
            memcpy(folder, "/", 2);
            name = cut + 1;
        } else {
            *cut = '\0';
            memcpy(folder, trimmed, (size_t)(cut - trimmed) + 1);
            name = cut + 1;
        }
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
            /* The folder `.` or `..` names is the item, shown in its own
             * parent: its real path is the whole. */
            char whole[PATH_MAX];
            size_t folder_length = strlen(folder);

            if (folder_length + 1 + strlen(name) >= sizeof whole) {
                return hero_sys_fail_why(HERO_SYS_WHY_PATH_LONG, 0);
            }
            memcpy(whole, folder, folder_length);
            whole[folder_length] = '/';
            memcpy(whole + folder_length + 1, name, strlen(name) + 1);
            if (realpath(whole, real) == NULL) {
                return hero_sys_failed_at(HERO_SYS_AT_FOLDER, (int64_t)errno);
            }
            name = "";
        } else if (realpath(folder, real) == NULL) {
            return hero_sys_failed_at(HERO_SYS_AT_FOLDER, (int64_t)errno);
        }
        uri = hero_layer_alloc(HERO_SYS_URI);
        if (uri == NULL) {
            return hero_sys_fail_why(HERO_SYS_WHY_NO_ROOM, 0);
        }
        memcpy(uri, "array:string:file://", 20);
        at = 20;
        for (int part = 0; part < 2; part += 1) {
            const char *bytes = part == 0 ? real : name;

            if (part == 1 && name[0] != '\0' && !(real[0] == '/' && real[1] == '\0')) {
                uri[at] = '/';
                at += 1;
            }
            for (const unsigned char *c = (const unsigned char *)bytes; *c != '\0'; c += 1) {
                if (hero_sys_uri_plain(*c)) {
                    uri[at] = (char)*c;
                    at += 1;
                } else {
                    uri[at] = '%';
                    uri[at + 1] = hex[*c >> 4];
                    uri[at + 2] = hex[*c & 0x0F];
                    at += 3;
                }
            }
        }
        uri[at] = '\0';
        arguments[0] = sender;
        arguments[1] = session;
        arguments[2] = reply;
        arguments[3] = destination;
        arguments[4] = call;
        arguments[5] = object;
        arguments[6] = method;
        arguments[7] = uri;
        arguments[8] = startup;
        arguments[9] = NULL;
        if (hero_sys_launch(arguments, true, &code, &by_signal) == 0 && code == 0 && by_signal == 0) {
            hero_layer_free(uri);
            hero_sys_fine();
            return 0;
        }
        hero_layer_free(uri);
        /* No file manager took it: the folder holding the item, opened. */
        if (name[0] == '\0') {
            char *slash = (strrchr)(real, '/');

            if (slash != NULL && slash != real) {
                *slash = '\0';
            } else {
                memcpy(real, "/", 2);
            }
        }
        folder_arguments[0] = opener;
        folder_arguments[1] = real;
        folder_arguments[2] = NULL;
        if (hero_sys_launch(folder_arguments, false, &code, &by_signal) != 0) {
            return -1;
        }
        return hero_sys_launched(code, by_signal);
    }
#endif
}

int64_t hero_sys_environment(void *buffer, uint64_t count) {
#if defined(__APPLE__)
    char ***held = _NSGetEnviron();
    char **list = held != NULL ? *held : NULL;
#else
    char **list = environ;
#endif
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (list != NULL) {
        for (char **entry = list; *entry != NULL; entry += 1) {
            size_t length = strlen(*entry);

            if (length > 0) {
                hero_sys_put(&f, *entry, length + 1);
            }
        }
    }
    return hero_sys_filled(&f);
}

int64_t hero_sys_random(void *buffer, uint64_t count) {
    unsigned char *at = buffer;
    uint64_t left = count;

    if (!hero_sys_room(buffer, count) || count > (uint64_t)INT64_MAX) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    while (left > 0) {
        size_t chunk = left < HERO_SYS_ENTROPY_CHUNK ? (size_t)left : HERO_SYS_ENTROPY_CHUNK;

        if (getentropy(at, chunk) != 0) {
            int code = errno;

            if (code == EINTR) {
                continue;
            }
            return hero_sys_failed_at(HERO_SYS_AT_RANDOM, code);
        }
        at += chunk;
        left -= chunk;
    }
    hero_sys_fine();
    return (int64_t)count;
}

int64_t hero_sys_terminal_size(int64_t *columns, int64_t *rows) {
    struct winsize size;

    if (columns == NULL || rows == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    memset(&size, 0, sizeof size);
    /* `ENOTTY` is an output that is no terminal, `EBADF` one not open; each
     * its own row, and anything else its stage's last. */
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) != 0) {
        return hero_sys_failed_at(HERO_SYS_AT_TERMINAL, (int64_t)errno);
    }
    if (size.ws_col == 0 || size.ws_row == 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_TERMINAL_SIZELESS, 0);
    }
    *columns = (int64_t)size.ws_col;
    *rows = (int64_t)size.ws_row;
    hero_sys_fine();
    return 0;
}

int64_t hero_sys_system(void) {
    hero_sys_fine();
#if defined(__APPLE__)
    return HERO_SYS_SYSTEM_DARWIN;
#elif defined(__linux__)
    return HERO_SYS_SYSTEM_LINUX;
#else
    return HERO_SYS_SYSTEM_OTHER;
#endif
}

int64_t hero_sys_system_version(void *buffer, uint64_t count) {
    struct utsname names;
    const char *end = NULL;
    size_t length = 0;
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    memset(&names, 0, sizeof names);
    if (uname(&names) < 0) {
        return hero_sys_failed_at(HERO_SYS_AT_VERSION, (int64_t)errno);
    }
    /* POSIX ends the field with a zero byte; it is read no further than the
     * field either way. */
    end = (memchr)(names.release, '\0', sizeof names.release);
    length = end != NULL ? (size_t)(end - names.release) : sizeof names.release;
    if (length == 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    hero_sys_put(&f, names.release, length);
    return hero_sys_filled(&f);
}

int64_t hero_sys_user_name(void *buffer, uint64_t count) {
    char room[HERO_SYS_RECORD_ROOM];
    struct passwd record;
    struct passwd *found = NULL;
    const char *name = NULL;
    int refused = 0;
    hero_sys_fill f = hero_sys_into(buffer, count);

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    refused = getpwuid_r(geteuid(), &record, room, sizeof room, &found);
    if (refused == 0 && found != NULL && found->pw_name != NULL && found->pw_name[0] != '\0') {
        name = found->pw_name;
    } else {
        name = getenv("USER");
        if (name == NULL || name[0] == '\0') {
            if (found != NULL || hero_sys_no_record(refused)) {
                return hero_sys_fail_why(HERO_SYS_WHY_NAME_NO_RECORD, refused);
            }
            return hero_sys_failed_at(HERO_SYS_AT_NAME, refused);
        }
    }
    hero_sys_text(&f, name);
    return hero_sys_filled(&f);
}

int64_t hero_sys_process_times(int64_t *user_ns, int64_t *system_ns) {
    struct rusage usage;
    int64_t in_user = 0;
    int64_t in_system = 0;

    if (user_ns == NULL || system_ns == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    memset(&usage, 0, sizeof usage);
    if (getrusage(RUSAGE_SELF, &usage) != 0) {
        return hero_sys_failed_at(HERO_SYS_AT_TIMES, (int64_t)errno);
    }
    if (!hero_sys_nanoseconds((int64_t)usage.ru_utime.tv_sec, (int64_t)usage.ru_utime.tv_usec, 1000, &in_user) || !hero_sys_nanoseconds((int64_t)usage.ru_stime.tv_sec, (int64_t)usage.ru_stime.tv_usec, 1000, &in_system)) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    *user_ns = in_user;
    *system_ns = in_system;
    hero_sys_fine();
    return 0;
}

/* The largest average that, multiplied by 1000, still fits: no machine has
 * so many processes waiting, so one above it is a reading gone wrong. */
#define HERO_SYS_LOAD_MOST 9.0e15

int64_t hero_sys_load_average(int64_t *one, int64_t *five, int64_t *fifteen) {
    double loads[3] = {0.0, 0.0, 0.0};
    int64_t scaled[3] = {0, 0, 0};
    int got = 0;

    if (one == NULL || five == NULL || fifteen == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    errno = 0;
    got = getloadavg(loads, 3);
    /* A Linux with no `/proc` refuses with no number or with `ENOENT`, which
     * its row says; Darwin keeps them always. */
    if (got < 0) {
        return hero_sys_failed_at(HERO_SYS_AT_LOAD, (int64_t)errno);
    }
    if (got < 3) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    for (int i = 0; i < 3; i += 1) {
        /* A NaN fails the first comparison. */
        if (!(loads[i] >= 0.0 && loads[i] < HERO_SYS_LOAD_MOST)) {
            return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
        }
        scaled[i] = (int64_t)(loads[i] * 1000.0 + 0.5);
    }
    *one = scaled[0];
    *five = scaled[1];
    *fifteen = scaled[2];
    hero_sys_fine();
    return 0;
}

#if defined(__APPLE__) || defined(__linux__)

/* The two answers of `hero_sys_memory` written, the available never above
 * the total: two readings of counters that move apart are not one. */
static int64_t hero_sys_memory_answer(uint64_t whole, uint64_t free_now, int64_t *total, int64_t *available) {
    if (whole == 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    if (whole > (uint64_t)INT64_MAX) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    *total = (int64_t)whole;
    *available = (int64_t)(free_now < whole ? free_now : whole);
    hero_sys_fine();
    return 0;
}

#endif

#if defined(__APPLE__)

int64_t hero_sys_memory(int64_t *total, int64_t *available) {
    uint64_t whole = 0;
    size_t whole_size = sizeof whole;
    vm_statistics64_data_t pages;
    mach_msg_type_number_t words = HOST_VM_INFO64_COUNT;
    vm_size_t page = 0;
    mach_port_t host = MACH_PORT_NULL;
    kern_return_t counted = KERN_SUCCESS;
    kern_return_t paged = KERN_SUCCESS;
    uint64_t free_pages = 0;
    uint64_t free_now = 0;

    if (total == NULL || available == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (sysctlbyname("hw.memsize", &whole, &whole_size, NULL, 0) != 0) {
        /* A sandbox refusing `sysctl` reads keeps `hw.memsize` from this
         * program, EPERM; Mach's `host_info` asks no `sysctl` and tells the
         * same bytes (defect 3114, measured on this Mac on 2026-12-08:
         * 25,769,803,776 both, plain and under `(deny sysctl-read)`). */
        int refused = errno;
        host_basic_info_data_t basic;
        mach_msg_type_number_t basic_words = HOST_BASIC_INFO_COUNT;
        mach_port_t asked_host = mach_host_self();
        kern_return_t asked = host_info(asked_host, HOST_BASIC_INFO, (host_info_t)&basic, &basic_words);

        (void)mach_port_deallocate(mach_task_self(), asked_host);
        if (asked != KERN_SUCCESS || basic_words != HOST_BASIC_INFO_COUNT || basic.max_mem == 0) {
            return hero_sys_failed_at(HERO_SYS_AT_SYSCTL, (int64_t)refused);
        }
        whole = (uint64_t)basic.max_mem;
        whole_size = sizeof whole;
    }
    if (whole_size != sizeof whole) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    memset(&pages, 0, sizeof pages);
    /* `mach_host_self` adds a reference to the host's port each call, which
     * is given back below whatever the two questions answered. */
    host = mach_host_self();
    counted = host_statistics64(host, HOST_VM_INFO64, (host_info64_t)&pages, &words);
    paged = host_page_size(host, &page);
    (void)mach_port_deallocate(mach_task_self(), host);
    if (counted != KERN_SUCCESS || paged != KERN_SUCCESS) {
        return hero_sys_failed_at(HERO_SYS_AT_MACH, counted != KERN_SUCCESS ? (int64_t)counted : (int64_t)paged);
    }
    if (page == 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    /* The free count holds the speculative pages already (`vm_stat` prints
     * them apart by taking them out of it), so they are not added again. */
    free_pages = (uint64_t)pages.free_count + (uint64_t)pages.inactive_count;
    if (__builtin_mul_overflow(free_pages, (uint64_t)page, &free_now)) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    return hero_sys_memory_answer(whole, free_now, total, available);
}

#elif defined(__linux__)

/* The room `/proc/meminfo` is read into: its two lines asked are its first
 * and third, and the whole file is about 1.5 KB on Linux 6. */
#define HERO_SYS_MEMINFO_ROOM 8192

/* The bytes the line of `text` named `name` gives, its number of KiB times
 * 1024, into `*bytes`; false where no line opens with `name`, its number has
 * no digit or does not fit, or it is not counted in `kB`. */
static bool hero_sys_meminfo_line(const char *text, size_t length, const char *name, uint64_t *bytes) {
    size_t named = strlen(name);
    size_t at = 0;

    while (at < length) {
        size_t end = at;

        while (end < length && text[end] != '\n') {
            end += 1;
        }
        if (end - at > named && memcmp(text + at, name, named) == 0) {
            size_t i = at + named;
            uint64_t kib = 0;
            bool digits = false;

            while (i < end && (text[i] == ' ' || text[i] == '\t')) {
                i += 1;
            }
            while (i < end && text[i] >= '0' && text[i] <= '9') {
                if (__builtin_mul_overflow(kib, (uint64_t)10, &kib) || __builtin_add_overflow(kib, (uint64_t)(text[i] - '0'), &kib)) {
                    return false;
                }
                digits = true;
                i += 1;
            }
            while (i < end && text[i] == ' ') {
                i += 1;
            }
            if (!digits || end - i < 2 || text[i] != 'k' || text[i + 1] != 'B') {
                return false;
            }
            return !__builtin_mul_overflow(kib, (uint64_t)1024, bytes);
        }
        at = end + 1;
    }
    return false;
}

/* `/proc/meminfo` read whole into `room`, its length into `*length`; false
 * where it cannot be opened or read, a Linux with no `/proc`. */
static bool hero_sys_meminfo(char *room, size_t size, size_t *length) {
    int file = open("/proc/meminfo", O_RDONLY | O_CLOEXEC);
    size_t got = 0;

    if (file < 0) {
        return false;
    }
    while (got < size) {
        ssize_t read_now = read(file, room + got, size - got);

        if (read_now < 0 && errno == EINTR) {
            continue;
        }
        if (read_now < 0) {
            (void)close(file);
            return false;
        }
        if (read_now == 0) {
            break;
        }
        got += (size_t)read_now;
    }
    (void)close(file);
    *length = got;
    return true;
}

int64_t hero_sys_memory(int64_t *total, int64_t *available) {
    char room[HERO_SYS_MEMINFO_ROOM];
    size_t length = 0;
    uint64_t whole = 0;
    uint64_t free_now = 0;
    struct sysinfo info;
    uint64_t unit = 0;
    uint64_t loose = 0;

    if (total == NULL || available == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (hero_sys_meminfo(room, sizeof room, &length) && hero_sys_meminfo_line(room, length, "MemTotal:", &whole) && hero_sys_meminfo_line(room, length, "MemAvailable:", &free_now)) {
        return hero_sys_memory_answer(whole, free_now, total, available);
    }
    memset(&info, 0, sizeof info);
    if (sysinfo(&info) != 0) {
        return hero_sys_failed_at(HERO_SYS_AT_MEMORY, (int64_t)errno);
    }
    /* `mem_unit` is 0 on kernels before 2.3.23, whose sizes are bytes. */
    unit = info.mem_unit == 0 ? 1 : (uint64_t)info.mem_unit;
    if (__builtin_mul_overflow((uint64_t)info.totalram, unit, &whole) || __builtin_add_overflow((uint64_t)info.freeram, (uint64_t)info.bufferram, &loose) || __builtin_mul_overflow(loose, unit, &free_now)) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    return hero_sys_memory_answer(whole, free_now, total, available);
}

#else

/* A POSIX system neither Darwin nor Linux: no reading of its memory is
 * written for it, and none is invented. */
int64_t hero_sys_memory(int64_t *total, int64_t *available) {
    if (total == NULL || available == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    return hero_sys_fail_why(HERO_SYS_WHY_SYSTEM_UNREAD, 0);
}

#endif

/* ---- What a monitor reads (round 5): the processors' time, a process by
 * its id, a volume's space and the interfaces' counters. ---- */

#if defined(__APPLE__)

int64_t hero_sys_cpu_times(int64_t *user_us, int64_t *system_us, int64_t *idle_us, int64_t *waiting_us, int64_t *stolen_us) {
    struct clockinfo clock;
    size_t clock_size = sizeof clock;
    natural_t processors = 0;
    processor_info_array_t info = NULL;
    mach_msg_type_number_t words = 0;
    mach_port_t host = MACH_PORT_NULL;
    kern_return_t asked = KERN_SUCCESS;
    uint64_t sums[CPU_STATE_MAX];
    int64_t user_now = 0;
    int64_t system_now = 0;
    int64_t idle_now = 0;
    bool whole = true;

    if (user_us == NULL || system_us == NULL || idle_us == NULL || waiting_us == NULL || stolen_us == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    memset(&clock, 0, sizeof clock);
    if (sysctlbyname("kern.clockrate", &clock, &clock_size, NULL, 0) != 0) {
        return hero_sys_failed_at(HERO_SYS_AT_SYSCTL, (int64_t)errno);
    }
    if (clock_size != sizeof clock || clock.hz <= 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    /* As in `hero_sys_memory`, the reference `mach_host_self` adds is given
     * back whatever the question answered; the array the kernel hands is the
     * caller's to give back too. */
    host = mach_host_self();
    asked = host_processor_info(host, PROCESSOR_CPU_LOAD_INFO, &processors, &info, &words);
    (void)mach_port_deallocate(mach_task_self(), host);
    if (asked != KERN_SUCCESS) {
        return hero_sys_failed_at(HERO_SYS_AT_MACH, (int64_t)asked);
    }
    memset(sums, 0, sizeof sums);
    if ((uint64_t)words < (uint64_t)processors * (uint64_t)CPU_STATE_MAX) {
        whole = false;
    }
    for (natural_t p = 0; whole && p < processors; p += 1) {
        for (int state = 0; state < CPU_STATE_MAX; state += 1) {
            /* Each processor's count is 32 bits; the sums of a machine's
             * processors, fewer than 2^32 of them, are not. */
            sums[state] += (uint64_t)(uint32_t)info[(uint64_t)p * CPU_STATE_MAX + (uint64_t)state];
        }
    }
    (void)vm_deallocate(mach_task_self(), (vm_address_t)info, (vm_size_t)words * sizeof(integer_t));
    if (!whole) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    if (!hero_sys_scaled(sums[CPU_STATE_USER] + sums[CPU_STATE_NICE], 1000000, (uint64_t)clock.hz, &user_now) || !hero_sys_scaled(sums[CPU_STATE_SYSTEM], 1000000, (uint64_t)clock.hz, &system_now) || !hero_sys_scaled(sums[CPU_STATE_IDLE], 1000000, (uint64_t)clock.hz, &idle_now)) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    *user_us = user_now;
    *system_us = system_now;
    *idle_us = idle_now;
    *waiting_us = 0;
    *stolen_us = 0;
    hero_sys_fine();
    return 0;
}

/* `proc_pidinfo` answers the bytes it wrote, and fewer than the record's,
 * with `errno` set, where it refused: `ESRCH` for an id no process has (an
 * ended process not yet waited for among them), `EPERM` for a process of
 * another user. Its times are counted in the units of `mach_absolute_time`,
 * which `mach_timebase_info` turns into nanoseconds (125/3 on Apple's arm64
 * processors, 1/1 on Intel's: measured 2026-11-17 against `getrusage`). */
int64_t hero_sys_process_usage(int64_t pid, int64_t *resident, int64_t *virtual_bytes, int64_t *user_ns, int64_t *system_ns) {
    struct proc_taskinfo task;
    mach_timebase_info_data_t base;
    kern_return_t timed = KERN_SUCCESS;
    int got = 0;
    int64_t in_user = 0;
    int64_t in_system = 0;

    if (resident == NULL || virtual_bytes == NULL || user_ns == NULL || system_ns == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (pid < 1) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (pid > (int64_t)INT32_MAX) {
        return hero_sys_fail_why(HERO_SYS_WHY_PROCESS_ID_LARGE, 0);
    }
    memset(&task, 0, sizeof task);
    errno = 0;
    got = proc_pidinfo((int)pid, PROC_PIDTASKINFO, 0, &task, (int)sizeof task);
    if (got != (int)sizeof task) {
        return hero_sys_failed_at(HERO_SYS_AT_PROCESS, (int64_t)errno);
    }
    memset(&base, 0, sizeof base);
    timed = mach_timebase_info(&base);
    if (timed != KERN_SUCCESS) {
        return hero_sys_failed_at(HERO_SYS_AT_MACH, (int64_t)timed);
    }
    if (base.denom == 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    if (!hero_sys_scaled(task.pti_total_user, base.numer, base.denom, &in_user) || !hero_sys_scaled(task.pti_total_system, base.numer, base.denom, &in_system)) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    if (task.pti_resident_size > (uint64_t)INT64_MAX || task.pti_virtual_size > (uint64_t)INT64_MAX) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    *resident = (int64_t)task.pti_resident_size;
    *virtual_bytes = (int64_t)task.pti_virtual_size;
    *user_ns = in_user;
    *system_ns = in_system;
    hero_sys_fine();
    return 0;
}

/* The interfaces are listed by `if_nameindex`, and each one's counters asked
 * of the interface MIB by its index (`net/if_mib.h`: `IFMIB_IFDATA` and
 * `IFDATA_GENERAL`), which answers its exact 64-bit counters. The list
 * `sysctl`'s `NET_RT_IFLIST2` gives, and `getifaddrs`, hand an ordinary
 * process the bytes cut to 32 bits and rounded down to KiB (measured
 * 2026-11-17: 950,809,600 bytes received on `en0` where `netstat -ib` and
 * this MIB said 31,015,581,622). An interface gone between the list and its
 * question (`ENOENT`) is left out. The packets dropped sent are the drops of
 * the interface's send queue, which Darwin counts in 32 bits. */
int64_t hero_sys_network_counters(void *buffer, uint64_t count) {
    hero_sys_fill f = hero_sys_into(buffer, count);
    struct if_nameindex *interfaces = NULL;

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    errno = 0;
    interfaces = if_nameindex();
    if (interfaces == NULL) {
        int code = errno;

        return code == 0 ? hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0) : hero_sys_failed_at(HERO_SYS_AT_NET, code);
    }
    for (struct if_nameindex *one = interfaces; one->if_index != 0; one += 1) {
        int names[6] = {CTL_NET, PF_LINK, NETLINK_GENERIC, IFMIB_IFDATA, (int)one->if_index, IFDATA_GENERAL};
        struct ifmibdata data;
        size_t size = sizeof data;

        if (one->if_index > (unsigned int)INT32_MAX) {
            continue;
        }
        memset(&data, 0, sizeof data);
        if (sysctl(names, 6, &data, &size, NULL, 0) != 0) {
            int code = errno;

            if (code == ENOENT) {
                continue;
            }
            if_freenameindex(interfaces);
            return hero_sys_failed_at(HERO_SYS_AT_SYSCTL, code);
        }
        if (size != sizeof data) {
            if_freenameindex(interfaces);
            return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
        }
        hero_sys_put(&f, data.ifmd_name, strnlen(data.ifmd_name, sizeof data.ifmd_name));
        hero_sys_zero(&f);
        hero_sys_counter(&f, data.ifmd_data.ifi_ibytes);
        hero_sys_counter(&f, data.ifmd_data.ifi_obytes);
        hero_sys_counter(&f, data.ifmd_data.ifi_ipackets);
        hero_sys_counter(&f, data.ifmd_data.ifi_opackets);
        hero_sys_counter(&f, data.ifmd_data.ifi_ierrors);
        hero_sys_counter(&f, data.ifmd_data.ifi_oerrors);
        hero_sys_counter(&f, data.ifmd_data.ifi_iqdrops);
        hero_sys_counter(&f, (uint64_t)data.ifmd_snd_drops);
    }
    if_freenameindex(interfaces);
    return hero_sys_filled(&f);
}

#elif defined(__linux__)

/* The most a file of `/proc` is read into: `/proc/net/dev` holds about 120
 * bytes an interface, so some hundred thousand interfaces. */
#define HERO_SYS_PROC_MOST ((size_t)16 << 20)

/* The file at `path` read whole into memory `*text` the caller gives back
 * with `hero_layer_free`, its length into `*length`; -1 with the failure set
 * where it cannot be opened or read, its number read at `stage`
 * (`HERO_SYS_AT_PROC` for a file of the machine's, `HERO_SYS_AT_PROCESS` for
 * a process's), or holds more than `HERO_SYS_PROC_MOST`. A file of `/proc`
 * tells no size, so the room grows until a read finds the end. */
static int64_t hero_sys_proc_file(const char *path, int64_t stage, char **text, size_t *length) {
    int file = open(path, O_RDONLY | O_CLOEXEC);
    size_t room = 4096;
    size_t got = 0;
    char *bytes = NULL;

    if (file < 0) {
        return hero_sys_failed_at(stage, (int64_t)errno);
    }
    bytes = hero_layer_alloc(room);
    if (bytes == NULL) {
        (void)close(file);
        return hero_sys_fail_why(HERO_SYS_WHY_NO_ROOM, 0);
    }
    for (;;) {
        ssize_t read_now = 0;

        if (got == room) {
            char *larger = NULL;

            if (room >= HERO_SYS_PROC_MOST) {
                hero_layer_free(bytes);
                (void)close(file);
                return hero_sys_fail_why(HERO_SYS_WHY_PROC_LONG, 0);
            }
            larger = hero_layer_grow(bytes, room * 2);
            if (larger == NULL) {
                hero_layer_free(bytes);
                (void)close(file);
                return hero_sys_fail_why(HERO_SYS_WHY_NO_ROOM, 0);
            }
            bytes = larger;
            room *= 2;
        }
        read_now = read(file, bytes + got, room - got);
        if (read_now < 0 && errno == EINTR) {
            continue;
        }
        if (read_now < 0) {
            int code = errno;

            hero_layer_free(bytes);
            (void)close(file);
            return hero_sys_failed_at(stage, code);
        }
        if (read_now == 0) {
            break;
        }
        got += (size_t)read_now;
    }
    (void)close(file);
    *text = bytes;
    *length = got;
    return 0;
}

/* The unsigned decimal number at `*at` in `text`, spaces before it skipped,
 * into `*value`, `*at` moved past it; false where no digit stands there
 * before the line's end or the number does not fit. */
static bool hero_sys_proc_number(const char *text, size_t length, size_t *at, uint64_t *value) {
    size_t i = *at;
    uint64_t n = 0;
    bool digits = false;

    while (i < length && (text[i] == ' ' || text[i] == '\t')) {
        i += 1;
    }
    while (i < length && text[i] >= '0' && text[i] <= '9') {
        if (__builtin_mul_overflow(n, (uint64_t)10, &n) || __builtin_add_overflow(n, (uint64_t)(text[i] - '0'), &n)) {
            return false;
        }
        digits = true;
        i += 1;
    }
    *at = i;
    *value = n;
    return digits;
}

/* The number `sysconf` tells of `name`, into `*value`; -1 with the failure
 * set where it tells none (`HERO_SYS_AT_NUMBERS`). */
static int64_t hero_sys_proc_sysconf(int name, uint64_t *value) {
    long told = 0;

    errno = 0;
    told = sysconf(name);
    if (told <= 0) {
        return hero_sys_failed_at(HERO_SYS_AT_NUMBERS, (int64_t)errno);
    }
    *value = (uint64_t)told;
    return 0;
}

/* The page's size into `*value`, the runtime's one reading of it
 * (`hero_layer_page.h`, defect 3108): 0, or -1 with its refusal told at the
 * numbers' stage, as `hero_sys_proc_sysconf` tells its own. */
static int64_t hero_sys_proc_page(uint64_t *value) {
    int64_t page = hero_memory_page();

    if (page <= 0) {
        return hero_sys_failed_at(HERO_SYS_AT_NUMBERS, (int64_t)errno);
    }
    *value = (uint64_t)page;
    return 0;
}

/* Where a file of the process `pid` in `/proc` is not there (`ENOENT`), what
 * that says: `/proc` not mounted, where `/proc/self` is not there either; a
 * process `hidepid` hides, where `kill` with no signal finds it there and
 * another user's (`EPERM`); no process of the id, where it finds none
 * (`ESRCH`). A process `kill` may signal whose files are not there is
 * neither, told by its stage's last row. Always -1, the failure set. */
static int64_t hero_sys_proc_missing(pid_t pid) {
    struct stat self;

    if (stat("/proc/self", &self) != 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_PROC_UNMOUNTED, ENOENT);
    }
    if (kill(pid, 0) == 0) {
        return hero_sys_fail_why(HERO_SYS_WHY_PROCESS_REFUSED, ENOENT);
    }
    if (errno == EPERM) {
        return hero_sys_fail_why(HERO_SYS_WHY_PROCESS_HIDDEN, ENOENT);
    }
    return hero_sys_fail_why(HERO_SYS_WHY_PROCESS_NONE, ENOENT);
}

/* A process's file read whole, as `hero_sys_proc_file` reads it at
 * `HERO_SYS_AT_PROCESS`, a file not there asked further
 * (`hero_sys_proc_missing`). */
static int64_t hero_sys_proc_pid_file(const char *path, pid_t pid, char **text, size_t *length) {
    if (hero_sys_proc_file(path, HERO_SYS_AT_PROCESS, text, length) == 0) {
        return 0;
    }
    if (hero_sys_last_why() == HERO_SYS_WHY_PROCESS_NONE && hero_sys_last_os_error() == ENOENT) {
        return hero_sys_proc_missing(pid);
    }
    return -1;
}

/* `/proc/stat`'s first line is `cpu` and the machine's sums: user, nice,
 * system, idle, iowait, irq, softirq, steal, then guest and guest_nice, which
 * the user's and nice already hold (proc(5)); a kernel before 2.6 writes the
 * first four alone. A Linux with no `/proc` has nothing to give. */
int64_t hero_sys_cpu_times(int64_t *user_us, int64_t *system_us, int64_t *idle_us, int64_t *waiting_us, int64_t *stolen_us) {
    char *text = NULL;
    size_t length = 0;
    size_t at = 0;
    uint64_t columns[8];
    int read_columns = 0;
    uint64_t hertz = 0;
    uint64_t user = 0;
    uint64_t system = 0;
    int64_t out[5];

    if (user_us == NULL || system_us == NULL || idle_us == NULL || waiting_us == NULL || stolen_us == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (hero_sys_proc_sysconf(_SC_CLK_TCK, &hertz) != 0) {
        return -1;
    }
    if (hero_sys_proc_file("/proc/stat", HERO_SYS_AT_PROC, &text, &length) != 0) {
        return -1;
    }
    memset(columns, 0, sizeof columns);
    if (length < 4 || memcmp(text, "cpu ", 4) != 0) {
        hero_layer_free(text);
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    at = 4;
    while (read_columns < 8 && hero_sys_proc_number(text, length, &at, &columns[read_columns])) {
        read_columns += 1;
    }
    hero_layer_free(text);
    if (read_columns < 4) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    if (__builtin_add_overflow(columns[0], columns[1], &user) || __builtin_add_overflow(columns[2], columns[5], &system) || __builtin_add_overflow(system, columns[6], &system)) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    if (!hero_sys_scaled(user, 1000000, hertz, &out[0]) || !hero_sys_scaled(system, 1000000, hertz, &out[1]) || !hero_sys_scaled(columns[3], 1000000, hertz, &out[2]) || !hero_sys_scaled(columns[4], 1000000, hertz, &out[3]) || !hero_sys_scaled(columns[7], 1000000, hertz, &out[4])) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    *user_us = out[0];
    *system_us = out[1];
    *idle_us = out[2];
    *waiting_us = out[3];
    *stolen_us = out[4];
    hero_sys_fine();
    return 0;
}

/* The number after the label `label` that opens a line of `text`, as
 * `/proc/<pid>/smaps_rollup` writes `Rss:   2972 kB`; false where no line
 * opens with it or no number follows. */
static bool hero_sys_proc_labelled(const char *text, size_t length, const char *label, uint64_t *value) {
    size_t wide = strlen(label);
    size_t at = 0;

    while (at < length) {
        if (length - at > wide && memcmp(text + at, label, wide) == 0) {
            at += wide;
            return hero_sys_proc_number(text, length, &at, value);
        }
        while (at < length && text[at] != '\n') {
            at += 1;
        }
        at += 1;
    }
    return false;
}

/* The resident memory of the process `pid` in bytes, into `*bytes`. The
 * `Rss:` line of `/proc/<pid>/smaps_rollup`, in KiB, which the kernel counts
 * by walking the process's pages; where that file cannot be read (one of
 * another user's, which its owner or a tracer alone may read; a process that
 * has ended and is not yet waited for, whose file opens `ESRCH` where its
 * `statm` reads seven zeros, measured) or holds no such line, the second
 * field of `/proc/<pid>/statm`, in pages. Never the 24th field of `/proc/<pid>/stat`:
 * the kernel keeps that count in parts, one for each processor, and adds them
 * up only now and then (proc(5): "inaccurate because of a kernel-internal
 * scalability optimization"), so a child read as it starts read 0, in 682
 * of 3,000 children of `posix_spawn` in the Linux arm64 image (kernel
 * 7.0.14, 2026-11-27), where `statm` read 0 in none and `smaps_rollup` in
 * none. -1 with the kind set where neither can be read. */
static int64_t hero_sys_proc_resident(const char *digits, pid_t pid, uint64_t page, uint64_t *bytes) {
    char path[48];
    size_t wide = strlen(digits);
    char *text = NULL;
    size_t length = 0;
    size_t at = 0;
    uint64_t value = 0;
    uint64_t skipped = 0;
    bool counted = false;

    /* `digits` holds at most the ten of an id below 2^31. */
    if (wide > 10) {
        return hero_sys_fail_why(HERO_SYS_WHY_PROCESS_ID_LARGE, 0);
    }
    memcpy(path, "/proc/", 6);
    memcpy(path + 6, digits, wide);
    memcpy(path + 6 + wide, "/smaps_rollup", 14);
    if (hero_sys_proc_file(path, HERO_SYS_AT_PROCESS, &text, &length) == 0) {
        counted = hero_sys_proc_labelled(text, length, "Rss:", &value);
        hero_layer_free(text);
        if (counted) {
            if (__builtin_mul_overflow(value, (uint64_t)1024, bytes)) {
                return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
            }
            return 0;
        }
    }
    memcpy(path + 6 + wide, "/statm", 7);
    if (hero_sys_proc_pid_file(path, pid, &text, &length) != 0) {
        return -1;
    }
    counted = hero_sys_proc_number(text, length, &at, &skipped) && hero_sys_proc_number(text, length, &at, &value);
    hero_layer_free(text);
    if (!counted) {
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    if (__builtin_mul_overflow(value, page, bytes)) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    return 0;
}

/* `/proc/<pid>/stat` (proc(5)): the id, the command in parentheses, which
 * may hold spaces and parentheses itself, so the fields are counted from the
 * LAST `)`, then the state and the numbers; `utime` and `stime` are the 14th
 * and 15th fields, in ticks, and `vsize` the 23rd, in bytes. The resident
 * memory is `hero_sys_proc_resident`'s, read after it. A process that has
 * ended and is not yet waited for answers a resident size of 0. */
int64_t hero_sys_process_usage(int64_t pid, int64_t *resident, int64_t *virtual_bytes, int64_t *user_ns, int64_t *system_ns) {
    char path[32];
    char digits[20];
    size_t n = 0;
    size_t p = 0;
    char *text = NULL;
    size_t length = 0;
    size_t at = 0;
    uint64_t fields[22];
    uint64_t hertz = 0;
    uint64_t page = 0;
    uint64_t resident_bytes = 0;
    int64_t out[2];
    uint64_t id = 0;

    if (resident == NULL || virtual_bytes == NULL || user_ns == NULL || system_ns == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (pid < 1) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (pid > (int64_t)INT32_MAX) {
        return hero_sys_fail_why(HERO_SYS_WHY_PROCESS_ID_LARGE, 0);
    }
    if (hero_sys_proc_sysconf(_SC_CLK_TCK, &hertz) != 0 || hero_sys_proc_page(&page) != 0) {
        return -1;
    }
    id = (uint64_t)pid;
    do {
        digits[n] = (char)('0' + (int)(id % 10u));
        id /= 10u;
        n += 1;
    } while (id > 0);
    memcpy(path, "/proc/", 6);
    p = 6;
    while (n > 0) {
        n -= 1;
        path[p] = digits[n];
        p += 1;
    }
    memcpy(path + p, "/stat", 6);
    if (hero_sys_proc_pid_file(path, (pid_t)pid, &text, &length) != 0) {
        return -1;
    }
    at = length;
    while (at > 0 && text[at - 1] != ')') {
        at -= 1;
    }
    /* After the `)`, a space, the state's one letter, then the numbers from
     * the 4th field on: `fields[k]` is field `k + 4`. */
    if (at == 0 || length - at < 3 || text[at] != ' ') {
        hero_layer_free(text);
        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
    }
    at += 2;
    memset(fields, 0, sizeof fields);
    for (int k = 0; k < 21; k += 1) {
        if (!hero_sys_proc_number(text, length, &at, &fields[k])) {
            /* A field before `rss` may be negative (the priority and the
             * nice value): read past its sign, its value never used. */
            if (at < length && text[at] == '-' && k != 10 && k != 11 && k != 19 && k != 20) {
                at += 1;
                if (hero_sys_proc_number(text, length, &at, &fields[k])) {
                    continue;
                }
            }
            hero_layer_free(text);
            return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
        }
    }
    hero_layer_free(text);
    /* `fields[10]` is utime, `[11]` stime, `[19]` vsize; the 24th field,
     * `fields[20]`, is read past and never used (`hero_sys_proc_resident`). */
    if (fields[19] > (uint64_t)INT64_MAX) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    if (!hero_sys_scaled(fields[10], 1000000000, hertz, &out[0]) || !hero_sys_scaled(fields[11], 1000000000, hertz, &out[1])) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    path[p] = 0;
    if (hero_sys_proc_resident(path + 6, (pid_t)pid, page, &resident_bytes) != 0) {
        return -1;
    }
    if (resident_bytes > (uint64_t)INT64_MAX) {
        return hero_sys_fail_why(HERO_SYS_WHY_TOO_LARGE, 0);
    }
    *resident = (int64_t)resident_bytes;
    *virtual_bytes = (int64_t)fields[19];
    *user_ns = out[0];
    *system_ns = out[1];
    hero_sys_fine();
    return 0;
}

/* `/proc/net/dev` (proc(5)): two lines of headings, then a line for each
 * interface: its name, which holds no `:`, a `:`, eight counters received
 * (bytes, packets, errs, drop, fifo, frame, compressed, multicast) and eight
 * sent (bytes, packets, errs, drop, fifo, colls, carrier, compressed). */
int64_t hero_sys_network_counters(void *buffer, uint64_t count) {
    hero_sys_fill f = hero_sys_into(buffer, count);
    char *text = NULL;
    size_t length = 0;
    size_t at = 0;
    int line = 0;

    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    if (hero_sys_proc_file("/proc/net/dev", HERO_SYS_AT_PROC, &text, &length) != 0) {
        return -1;
    }
    while (at < length) {
        size_t end = at;
        size_t name_from = at;
        size_t name_to = 0;
        uint64_t columns[16];

        while (end < length && text[end] != '\n') {
            end += 1;
        }
        line += 1;
        if (line > 2 && end > at) {
            while (name_from < end && text[name_from] == ' ') {
                name_from += 1;
            }
            name_to = name_from;
            while (name_to < end && text[name_to] != ':') {
                name_to += 1;
            }
            if (name_to == end || name_to == name_from) {
                hero_layer_free(text);
                return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
            }
            {
                size_t i = name_to + 1;

                for (int k = 0; k < 16; k += 1) {
                    if (!hero_sys_proc_number(text, end, &i, &columns[k])) {
                        hero_layer_free(text);
                        return hero_sys_fail_why(HERO_SYS_WHY_UNREADABLE, 0);
                    }
                }
            }
            hero_sys_put(&f, text + name_from, name_to - name_from);
            hero_sys_zero(&f);
            hero_sys_counter(&f, columns[0]);
            hero_sys_counter(&f, columns[8]);
            hero_sys_counter(&f, columns[1]);
            hero_sys_counter(&f, columns[9]);
            hero_sys_counter(&f, columns[2]);
            hero_sys_counter(&f, columns[10]);
            hero_sys_counter(&f, columns[3]);
            hero_sys_counter(&f, columns[11]);
        }
        at = end + 1;
    }
    hero_layer_free(text);
    return hero_sys_filled(&f);
}

#else

/* A POSIX system neither Darwin nor Linux: none of these readings is written
 * for it, and none is invented. */
int64_t hero_sys_cpu_times(int64_t *user_us, int64_t *system_us, int64_t *idle_us, int64_t *waiting_us, int64_t *stolen_us) {
    if (user_us == NULL || system_us == NULL || idle_us == NULL || waiting_us == NULL || stolen_us == NULL) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    return hero_sys_fail_why(HERO_SYS_WHY_SYSTEM_UNREAD, 0);
}

int64_t hero_sys_process_usage(int64_t pid, int64_t *resident, int64_t *virtual_bytes, int64_t *user_ns, int64_t *system_ns) {
    if (resident == NULL || virtual_bytes == NULL || user_ns == NULL || system_ns == NULL || pid < 1) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    return hero_sys_fail_why(HERO_SYS_WHY_SYSTEM_UNREAD, 0);
}

int64_t hero_sys_network_counters(void *buffer, uint64_t count) {
    if (!hero_sys_room(buffer, count)) {
        return hero_sys_fail(HERO_SYS_INVALID, 0);
    }
    return hero_sys_fail_why(HERO_SYS_WHY_SYSTEM_UNREAD, 0);
}

#endif

#endif
