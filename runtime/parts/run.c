/* parts/run.c — running a program by argument list, instead of by writing a
 * sentence for a shell to parse.
 *
 * WHAT THIS REPLACES. The compiler used to build a command LINE as a string and
 * hand it to `system()`, quoting every filename on the way with a hand-written
 * POSIX quoter. Panel 098 measured what that costs: the same argument
 * `a b 'c' $HOME` arrives as 14 bytes through an argument list and as 20 —
 * `a b c /Users/joseph`, three words, quotes eaten, the variable expanded —
 * through a shell with the quoter removed. The quoter was a parser defence
 * maintained by hand across 189 call sites. An argument list deletes the parser.
 *
 * WHY A BUILDER AND NOT ONE CALL. `hero_run(program, argv: [str])` cannot be
 * declared: `[str]` is `error[ffi_type]`, and packing the arguments into one
 * NUL-separated string is `error[unknown_escape]`. There is no single Heroes
 * value that can carry an argument list, so the list is pushed one word at a
 * time and this file holds it between the calls (panel 098 conditions 1 and 2).
 * The buffers are `hero_alloc`, which `parts/alloc.c` has counted since
 * 2026-08-30 — so a word that is never released is a panic at exit rather than
 * a leak nothing reports.
 *
 * "NEVER STARTED" IS ITS OWN ANSWER, AND THAT IS THE POINT. `system()` answers
 * 127 both for a program that does not exist and for one that ran and exited
 * 127, and a program killed by a signal decodes to `WEXITSTATUS = 0`, which
 * reads as success. That collision is why `heroes build` on a machine with no
 * clang used to say *"internal error: the runtime did not compile"* — the
 * compiler blaming itself for the machine. Here the child reports a failed
 * `exec` through a close-on-exec pipe, so the parent knows the difference
 * without guessing, and a signal comes back as 128 + the signal.
 */

#if defined(_WIN32)
#include <windows.h>
#include <wchar.h>
#else
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <paths.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/select.h>
#include <sys/types.h>
#include <time.h>
#if defined(__linux__)
#include <sys/prctl.h>
#endif
#if defined(__APPLE__)
#include <pthread.h>
#include <spawn.h>
#endif
#endif

/* **THE ARGUMENT LIST BEING BUILT GROWS, AND NO COUNT OF WORDS BOUNDS IT**
 * (defect 3267, 2026-12-12). What bounds a command line is the system that
 * starts it, and in bytes, never in words: on POSIX the most it takes for a
 * program's words and its environment together, a pointer counted with each
 * (`parts/launch.c`, defect 3405), 1,048,576 on this Mac, and on Linux also
 * any one word past 32 pages, both answered E2BIG (measured by lane
 * b41-proctable, `platform/hero_proc.c`'s E2BIG row); on Windows
 * `CreateProcessW`'s 32,767
 * characters, the line's closing NUL among them (Microsoft's page on it, read
 * that day). A launch the system refuses for its length is told, with the
 * system's limit, never a panic (`hero_run_line_refused`).
 *
 * Until that day the list was bounded, `HERO_RUN_MAX_ARGS` words and a panic
 * past them, on the premise that *the longest line this compiler writes is a
 * clang invocation*: 256 words, then 4,096 from 2026-09-25, when the link line
 * of the compiler itself, one object per module, reached 233 words and the
 * 234th module could not be added (found by the landing review of
 * M-agreed-retention step 11). The premise was never this file's to make:
 * `heroes run <file> -- <words>` hands its program every word its caller
 * gives, and 4,096 of them panicked the compiler, *a command line reached 4096
 * arguments*, where the system would have started the program; and a program
 * launching one through these calls met the same panic. The list holds one
 * pointer more than its words, for the NULL `hero_run_go` ends it with, and is
 * given back with them by `hero_run_reset`. */
static HERO_THREAD_LOCAL(char **, hero_run_words);
static HERO_THREAD_LOCAL(int64_t, hero_run_count);
static HERO_THREAD_LOCAL(int64_t, hero_run_room);

/* Every block of pointers every thread's lists hold, the words' and the
 * variables', counted apart so the exit check tells a list left standing by
 * its words and its variables, never as a runtime call that kept what it
 * borrowed (defect 573's rule). */
static _Atomic int64_t hero_run_blocks_held = 0;

static int64_t hero_run_blocks_held_at_exit(void) {
    return atomic_load(&hero_run_blocks_held);
}

/* `list`, with room for one more entry and the NULL that may follow it: where
 * it is full, a block twice its room, the entries moved and the old block given
 * back. A list past what this process can address is a panic, which no launch
 * reaches before the system refuses its line. */
static char **hero_run_room_for(char **list, int64_t count, int64_t *room) {
    if (count + 2 <= *room) return list;
    if (*room > INT64_MAX / 2 / (int64_t)sizeof(char *)) {
        hero_panic("a launch's list of words or variables outgrew what this process can address");
    }
    int64_t wanted = *room == 0 ? 64 : *room * 2;
    char **grown = hero_alloc((size_t)wanted * sizeof *grown);
    atomic_fetch_add(&hero_run_blocks_held, 1);
    for (int64_t i = 0; i < count; i += 1) grown[i] = list[i];
    if (list != NULL) {
        hero_release(list);
        atomic_fetch_sub(&hero_run_blocks_held, 1);
    }
    *room = wanted;
    return grown;
}

/* The line the last launch on this thread handed the system, measured for
 * `hero_run_line_refused` (defect 3267), whose comment says what each holds,
 * and Windows' limit on it. */
#if defined(_WIN32)
#define HERO_RUN_WIN_LINE_MOST 32767
static HERO_THREAD_LOCAL(int64_t, hero_run_line_words);
static HERO_THREAD_LOCAL(int64_t, hero_run_line_size);
#else
static HERO_THREAD_LOCAL(hero_launch_line, hero_run_line);
/* What the system counted, and its limits, read as it refused the line; 0
 * after any other launch. */
static HERO_THREAD_LOCAL(int64_t, hero_run_line_counted);
static HERO_THREAD_LOCAL(int64_t, hero_run_line_most);
static HERO_THREAD_LOCAL(int64_t, hero_run_line_alone);
#endif

/* A list's block given back, its room none. */
static void hero_run_drop_list(char ***list, int64_t *room) {
    if (*list == NULL) return;
    hero_release(*list);
    atomic_fetch_sub(&hero_run_blocks_held, 1);
    *list = NULL;
    *room = 0;
}

/* Every word every thread's list holds, so the exit check can tell a list the
 * program never gave back from a runtime call that kept what it borrowed
 * (defect 573): the words are scratch, and the scratch count alone said *this
 * is a runtime bug* of a program that left its last list standing. */
static _Atomic int64_t hero_run_words_held = 0;

static int64_t hero_run_words_held_at_exit(void) {
    return atomic_load(&hero_run_words_held);
}

/* **THE CHILD'S OWN VARIABLES, GIVEN AT THE SPAWN** (panel 242's R6, ratified
 * 2026-11-10; feature 2424). Each is one `NAME=VALUE` pair, staged as the words
 * are and read by the next `hero_run_go` alone, so no variable is ever written
 * into this process: the child's environment is this process's own, each
 * staged variable taking the place of its namesake, and a child with nothing
 * staged inherits this process's environment exactly as it did before the door
 * existed. Until then a caller wrote this process's environment
 * (`hero_env_put`, `setenv`), which every later child of every thread
 * inherited; the sitting's historian read Go's open issue 63567 recording
 * `os.Setenv` crashing beside glibc's `getenv`, and Rust 2024 making `set_var`
 * unsafe and pointing at `Command::env`, which this door is.
 *
 * A name staged twice is one variable, the later value its own, decided where
 * the child's environment is built: by bytes on POSIX, and without case on
 * Windows, as each system compares two names. Grown as the words are, since
 * defect 3267: until then bounded at 1,024 and a panic past them, *the bound
 * being far above any launch (the net's largest stages six)*, a premise about
 * the callers of the kind the words' bound died of, where the system's own
 * bound is the bytes of the words and the environment together. */
static HERO_THREAD_LOCAL(char **, hero_run_variables);
static HERO_THREAD_LOCAL(int64_t, hero_run_variable_count);
static HERO_THREAD_LOCAL(int64_t, hero_run_variable_room);

/* Every pair every thread's launch holds, told apart from the words at exit
 * (defect 573's rule): a variable staged and never given back is the
 * program's, and the call that gives it back is named. */
static _Atomic int64_t hero_run_variables_held = 0;

static int64_t hero_run_variables_held_at_exit(void) {
    return atomic_load(&hero_run_variables_held);
}

/* **THE CHILD'S OWN FOLDER, GIVEN AT THE SPAWN** (panel 248's R3, provisional,
 * author ratification pending; defect 2490), staged as a variable is and read
 * by the next `hero_run_go` alone, so this process's own folder is never
 * changed: a `chdir` here would move every thread's relative paths and every
 * later child at once. NULL for this process's folder. Until then the spawn
 * could start a child in no folder but this one, and the net reached for
 * `/usr/bin/env -C`, which Windows has not. Held apart from the variables at
 * exit, so a folder left staged is told as one. */
static HERO_THREAD_LOCAL(char *, hero_run_folder);
static _Atomic int64_t hero_run_folders_held = 0;

static int64_t hero_run_folders_held_at_exit(void) {
    return atomic_load(&hero_run_folders_held);
}

static void hero_run_drop_folder(void) {
    if (hero_run_folder == NULL) return;
    hero_release(hero_run_folder);
    hero_run_folder = NULL;
    atomic_fetch_sub(&hero_run_folders_held, 1);
}

/* **A FOLDER THE NEXT CHILD MAY FILL ONLY SO FAR** (defect 3487), staged as
 * the folder it starts in is and counted with it at exit: `most` more bytes
 * than the files under it hold when the child starts, 0 for no such bound.
 * What it is for is a child that writes what another machine sends, whose end
 * is that machine's to choose: `git fetch` told to read a pack that never
 * ends. `parts/grown.c` reads the bytes; `hero_run_go` ends the child. */
typedef struct HeroRunWatch {
    char *folder;
    int64_t most;
    int64_t from;
} HeroRunWatch;

static HERO_THREAD_LOCAL(HeroRunWatch, hero_run_watched);

/* Whether the last child outgrew the folder it was given: cleared by every
 * `hero_run_go`, thread-local as the why is. */
static HERO_THREAD_LOCAL(int64_t, hero_run_outgrew_code);

int64_t hero_run_outgrew(void) {
    return hero_run_outgrew_code;
}

static void hero_run_drop_watch(HeroRunWatch *watch) {
    if (watch->folder != NULL) {
        hero_release(watch->folder);
        atomic_fetch_sub(&hero_run_folders_held, 1);
    }
    watch->folder = NULL;
    watch->most = 0;
    watch->from = 0;
}

/* The bound staged for this child, taken so it never reaches a second one,
 * the folder's bytes read before the child is started. */
static HeroRunWatch hero_run_take_watch(void) {
    HeroRunWatch taken = hero_run_watched;
    hero_run_watched.folder = NULL;
    hero_run_watched.most = 0;
    hero_run_watched.from = 0;
    if (taken.most > 0) taken.from = hero_grown_bytes(taken.folder);
    return taken;
}

/* Whether the folder holds more than it may, said through
 * `hero_run_outgrew`. */
static bool hero_run_has_outgrown(const HeroRunWatch *watch) {
    if (watch->most <= 0) return false;
    if (hero_grown_bytes(watch->folder) - watch->from <= watch->most) return false;
    hero_run_outgrew_code = 1;
    return true;
}

/* How long one wait lasts between two readings of a watched folder: at a
 * gigabyte a second, ten megabytes past the bound. */
#define HERO_RUN_WATCH_MS 10

/* **THE FILE THE SEARCH FOUND AND COULD NOT START** (2026-12-04, lane
 * b41-dwarf, from lane b41-harness's draft beside defect 3057): the path, one
 * of those the search tried, at which a file stood where the last launch on
 * this thread answered HERO_OS_NOT_FOUND; NULL where none stood or the program
 * started. POSIX's `execve` answers ENOENT for a file that is there and names
 * what it needs to start as missing, a script's interpreter or an ELF
 * program's loader, exactly as for no file, so `hero_run_why`'s 2 alone told a
 * `pkg-config` standing first on the PATH as *not on this machine*; and a file
 * this user may not run answers EACCES, 13, whatever else the search finds.
 * The search's own `stat` is what tells them apart (`hero_run_exec`), and this
 * is its answer. Set by the launch, given back by the next `hero_run_go` and
 * by `hero_run_reset` (the launch's scratch, so a program that ends after its
 * last launch has given back what it held, the words included), and counted
 * apart at exit as the folder is. Windows' search never sets it: a file there
 * that cannot start is refused by its own number, never by 2. */
static HERO_THREAD_LOCAL(char *, hero_run_found_path);
static _Atomic int64_t hero_run_found_held = 0;

static int64_t hero_run_found_held_at_exit(void) {
    return atomic_load(&hero_run_found_held);
}

static void hero_run_drop_found(void) {
    if (hero_run_found_path == NULL) return;
    hero_release(hero_run_found_path);
    hero_run_found_path = NULL;
    atomic_fetch_sub(&hero_run_found_held, 1);
}

#if !defined(_WIN32)
/* The path the search found, kept as this thread's answer (+1 scratch); the
 * POSIX arm's alone, the one that searches by `execve`. */
static void hero_run_keep_found(const char *path) {
    hero_run_drop_found();
    size_t n = strlen(path);
    hero_run_found_path = hero_alloc(n + 1);
    memcpy(hero_run_found_path, path, n + 1);
    atomic_fetch_add(&hero_run_found_held, 1);
}
#endif

HeroStr hero_run_found(int64_t *status, int64_t *marks) {
    const char *path = hero_run_found_path != NULL ? hero_run_found_path : "";
    return hero_bytes_shown(path, (int64_t)strlen(path), status, marks);
}

/* Drop every word, every variable, the two folders and the file the last search
 * found. Safe to call twice, and called before every build. */
void hero_run_reset(void) {
    for (int64_t i = 0; i < hero_run_count; i += 1) {
        hero_release(hero_run_words[i]);
        hero_run_words[i] = NULL;
        atomic_fetch_sub(&hero_run_words_held, 1);
    }
    hero_run_count = 0;
    hero_run_drop_list(&hero_run_words, &hero_run_room);
    for (int64_t i = 0; i < hero_run_variable_count; i += 1) {
        hero_release(hero_run_variables[i]);
        hero_run_variables[i] = NULL;
        atomic_fetch_sub(&hero_run_variables_held, 1);
    }
    hero_run_variable_count = 0;
    hero_run_drop_list(&hero_run_variables, &hero_run_variable_room);
    hero_run_drop_folder();
    hero_run_drop_watch(&hero_run_watched);
    hero_run_drop_found();
}

/* One word, copied. The copy is this file's, because the `str` it came from may
 * be gone before `hero_run_go` is called.
 *
 * A NUL inside the word is a panic rather than a truncation: a `str`'s `len` is
 * authoritative (spec § 3 Types) and `execve` reads to the first NUL, so the two
 * disagree exactly when an argument would silently become a shorter one. */
void hero_run_arg(HeroStr word) {
    size_t length = (size_t)hero_str_len(word);
    if (strlen(word.ptr) != length) {
        hero_panic("an argument contains a NUL byte");
    }
    hero_run_words = hero_run_room_for(hero_run_words, hero_run_count, &hero_run_room);
    char *copy = hero_alloc(length + 1);
    memcpy(copy, word.ptr, length);
    copy[length] = '\0';
    hero_run_words[hero_run_count] = copy;
    hero_run_count += 1;
    atomic_fetch_add(&hero_run_words_held, 1);
}

/* One variable for the next child alone, copied as a word is.
 *
 * **Four shapes are panics, as a word's NUL is, each told by its own words**:
 * an empty name, which no environment holds; a name holding `=`, which ends a
 * name in every environment, so `A=B` given `1` would reach the child as `A`
 * given `B=1`; and a NUL in the name or in the value, which C reads as the
 * pair's end. A value holding `=` is a value (`ASAN_OPTIONS` holds several),
 * and an empty value is a variable set empty, never one unset: the child reads
 * `""`, on Windows too, whose `_wputenv_s` would have removed it (the
 * ffi-pragmatist's measurement on the box, panel 242). */
void hero_run_env(HeroStr name, HeroStr value) {
    size_t n = (size_t)hero_str_len(name);
    size_t v = (size_t)hero_str_len(value);
    if (n == 0) {
        hero_panic("a variable given to a child has an empty name");
    }
    if (strlen(name.ptr) != n) {
        hero_panic("a variable's name given to a child contains a NUL byte");
    }
    if (memchr(name.ptr, '=', n) != NULL) {
        hero_panic("a variable's name given to a child holds `=`, which ends a name in an environment");
    }
    if (strlen(value.ptr) != v) {
        hero_panic("a variable's value given to a child contains a NUL byte");
    }
    char *pair = hero_alloc(n + v + 2);
    memcpy(pair, name.ptr, n);
    pair[n] = '=';
    memcpy(pair + n + 1, value.ptr, v);
    pair[n + v + 1] = '\0';
    hero_run_variables = hero_run_room_for(hero_run_variables, hero_run_variable_count, &hero_run_variable_room);
    hero_run_variables[hero_run_variable_count] = pair;
    hero_run_variable_count += 1;
    atomic_fetch_add(&hero_run_variables_held, 1);
}

/* One variable the next child alone does not hold, whatever this process's
 * environment says (defect 3482), staged among the variables as its name with
 * no `=`, which no variable set is spelled as, so the later of the two for one
 * name is the child's as ever.
 *
 * **It is not `hero_run_env` with an empty value**, because a program may ask
 * whether a variable is there and never what it holds: git reads
 * `GIT_SSL_NO_VERIFY` so, and a child given it empty checks no certificate
 * (measured 2026-12-24 with git 2.25.1, 2.47.3 and 2.98.0). The shapes that
 * are panics are the name's, as above. */
void hero_run_unset(HeroStr name) {
    size_t n = (size_t)hero_str_len(name);
    if (n == 0) {
        hero_panic("a variable kept from a child has an empty name");
    }
    if (strlen(name.ptr) != n) {
        hero_panic("a variable's name kept from a child contains a NUL byte");
    }
    if (memchr(name.ptr, '=', n) != NULL) {
        hero_panic("a variable's name kept from a child holds `=`, which ends a name in an environment");
    }
    char *alone = hero_alloc(n + 1);
    memcpy(alone, name.ptr, n);
    alone[n] = '\0';
    hero_run_variables = hero_run_room_for(hero_run_variables, hero_run_variable_count, &hero_run_variable_room);
    hero_run_variables[hero_run_variable_count] = alone;
    hero_run_variable_count += 1;
    atomic_fetch_add(&hero_run_variables_held, 1);
}

/* The next child's folder, copied as a word is, the later of two staged its
 * own.
 *
 * **Two shapes are panics, as a variable's are**: an empty folder, which
 * names no folder on any system (POSIX's `open("")` answers ENOENT) and would
 * otherwise have to be given a meaning of this runtime's own; and a NUL,
 * which C reads as the folder's end, so `sub\0x` would start the child in
 * `sub`. Everything else is the system's to judge, at the launch: a folder
 * that is missing, a file, or not this user's to enter is HERO_OS_NO_FOLDER
 * there, an answer the program can act on. */
void hero_run_dir(HeroStr folder) {
    size_t n = (size_t)hero_str_len(folder);
    if (n == 0) {
        hero_panic("a working folder given to a child is empty, which names no folder");
    }
    if (strlen(folder.ptr) != n) {
        hero_panic("a working folder given to a child contains a NUL byte");
    }
    hero_run_drop_folder();
    char *copy = hero_alloc(n + 1);
    memcpy(copy, folder.ptr, n);
    copy[n] = '\0';
    hero_run_folder = copy;
    atomic_fetch_add(&hero_run_folders_held, 1);
}

/* Where a stream goes when the caller wants it thrown away. The word is spelled
 * here and nowhere else: `compiler/` never writes `/dev/null`, which is a
 * platform word panel 097 keeps out of the compiler (condition 7). A caller
 * that wants to discard asks `hero_run_discard_path()` for the local spelling
 * and passes it back as an ordinary path.
 *
 * **An empty path means INHERIT, and that is the safer default of the two.**
 * `heroes run` hands the program the terminal it was called from: its output is
 * the point of the command, and a stream that vanishes by default would be a
 * silence nobody asked for. Discarding is the exception and says so at the call
 * site. */
#if defined(_WIN32)
#define HERO_RUN_DISCARD "NUL"
#else
#define HERO_RUN_DISCARD "/dev/null"
#endif

/* What an executable is called on this machine: `.exe` on Windows, nothing
 * elsewhere.
 *
 * **This is not cosmetic and it is not the linker's habit.** clang honours `-o`
 * exactly, so a binary named `prog` is a file named `prog` on every platform.
 * But `CreateProcess` with a NULL application name — which is what makes a bare
 * `clang` resolve against PATH — runs the documented search, and that search
 * appends the executable extensions rather than trying the bare name. So a
 * binary with no extension is built successfully and then cannot be started:
 * `error: cannot execute build/405f1a3d19a003e7/00first`, measured on the CI's
 * Windows leg.
 *
 * The driver asks this and names its output accordingly, which is
 * the rule of https://github.com/heroes-lang/heroes/issues/424 — a fact about the machine, measured on the machine,
 * rather than a word the compiler has to know. */
HeroStr hero_run_exe_suffix(void) {
#if defined(_WIN32)
    return hero_str_from_bytes(".exe", 4);
#else
    return hero_str_from_bytes("", 0);
#endif
}

/* WHETHER A FRAME IS PROBED ONLY WHEN THE COMPILE ASKS (`hero_compiler.h`,
 * defect 2253), a fact about this machine's C that the driver asks rather than
 * knows, as it asks the suffix above. On Linux clang moves `sp` by a whole
 * frame in one instruction, however large, unless the compile carries
 * `-fstack-clash-protection`: `sub sp, sp, #1024, lsl #12` for a 4 MiB array
 * on AArch64 and `subq $4194320, %rsp` on x86-64, with no touch between (Apple
 * clang 21's assembly for both Linux targets, 2026-10-29); in the Linux arm64
 * image (Debian clang 22.1.8) eight of ten thread stacks sized around such a
 * frame died at 139 with nothing said that day, and none with the word.
 * Darwin's prologue calls `___chkstk_darwin` and Windows' `__chkstk` with no
 * word at all, and clang there calls the word unused, a warning on every
 * compile, measured the same day for both targets. Its falsifiers are
 * `compiler/cli/flags.hero`'s test of a probed frame on every leg and
 * `tests/golden/run/fixedbugs-2253-*`. */
int64_t hero_frame_probes_asked(void) {
#if defined(__linux__)
    return 1;
#else
    return 0;
#endif
}

/* WHETHER EVERY UNIT KEEPS A FRAME RECORD (`hero_compiler.h`, panel 253's
 * R5): where `parts/calls.c` walks the records at an abort, every POSIX
 * system; its Windows arm walks nothing yet. Its falsifiers are the cases
 * `tests/golden/run/abort-calls-*`, which tell no call at `-O2` on x86-64
 * without it (the sitting's ffi-pragmatist, Linux x86-64 emulated). */
int64_t hero_frame_records_asked(void) {
#if defined(_WIN32)
    return 0;
#else
    return 1;
#endif
}

/* WHETHER THIS RUNTIME IS AN APPLE SYSTEM'S (`hero_compiler.h`, defect
 * 3083): the compile's answer, as the suffix above is Windows', where
 * `heroes doctor` asked `uname -s`, and a `uname` that could not start or
 * stood nowhere on the PATH sent a Mac to Linux's `cc` row and its
 * *build-essential* advice. Its falsifier is `compiler/cli/doctor.hero`'s
 * test of the linker's row, which holds it to `uname -s` where that answers. */
int64_t hero_apple_system(void) {
#if defined(__APPLE__)
    return 1;
#else
    return 0;
#endif
}

/* THE ARCHITECTURE THIS RUNTIME IS COMPILED FOR (`hero_compiler.h`, defect
 * 3086): the compile's answer, as the system above is, where `heroes doctor`
 * asked `uname -m`, and a prompt with no `uname` (Windows without Git's
 * tools) read `FAIL` and exit 2. The macros are the ones clang predefines for
 * each target, read with `clang --target=<t> -dM -E` on 2026-12-04: the GNU
 * names on the MSVC targets too, and `arm64ec` defining `__x86_64__` and
 * `_M_X64` beside `_M_ARM64EC`, so it is asked first. Each name is the one
 * `uname -m` gives where the system has it, Apple's `arm64` and Linux's
 * `aarch64` among them. Its falsifier is `compiler/cli/doctor.hero`'s test of
 * the arch row, which holds it to `uname -m` where that answers. */
HeroStr hero_compiled_architecture(void) {
#if defined(_M_ARM64EC)
    return hero_str_from_cstr("arm64ec");
#elif defined(__x86_64__)
    return hero_str_from_cstr("x86_64");
#elif defined(__aarch64__) && defined(__APPLE__)
    return hero_str_from_cstr("arm64");
#elif defined(__aarch64__)
    return hero_str_from_cstr("aarch64");
#elif defined(__i386__)
    return hero_str_from_cstr("i386");
#elif defined(__arm__)
    return hero_str_from_cstr("arm");
#elif defined(__riscv) && __riscv_xlen == 64
    return hero_str_from_cstr("riscv64");
#elif defined(__loongarch_lp64)
    return hero_str_from_cstr("loongarch64");
#elif defined(__s390x__)
    return hero_str_from_cstr("s390x");
#elif defined(__powerpc64__) && defined(__LITTLE_ENDIAN__)
    return hero_str_from_cstr("ppc64le");
#elif defined(__powerpc64__)
    return hero_str_from_cstr("ppc64");
#else
    return hero_str_empty();
#endif
}

int64_t hero_os_pid(void) {
#if defined(_WIN32)
    return (int64_t)GetCurrentProcessId();
#else
    return (int64_t)getpid();
#endif
}

HeroStr hero_run_discard_path(void) {
    return hero_str_from_bytes(HERO_RUN_DISCARD, (int64_t)strlen(HERO_RUN_DISCARD));
}

static int hero_run_inherits(const char *path) {
    return path == NULL || path[0] == '\0';
}

#if defined(_WIN32)
/* THE QUOTING DOES NOT DISAPPEAR ON WINDOWS, IT MOVES HERE.
 *
 * `CreateProcess` takes one string and the child's C runtime parses it back
 * into words, so an argument list has to be re-flattened. The rules are the
 * CRT's, and they are not the shell's: a word is wrapped in double quotes when
 * it holds a space, a tab or a quote; a `"` inside becomes `\"`; and every
 * backslash immediately before a quote — the closing one included — is doubled,
 * which is why `C:\dir\` at the end of a quoted word needs `C:\dir\\`.
 *
 * This function replaces one that had a test (`cli_shell.hero`'s `sq`) AND HAS
 * NONE OF ITS OWN. This comment claimed a golden that was never written — `git
 * log --diff-filter=A` finds zero commits adding it — and it said so from the
 * day the function landed until 2026-09-06, when the citation check learned to
 * read the compiler's own comments and reported it. The round trip is
 * `tests/golden/run/every-argument-a-program-hands-a-child-comes-back-whole.hero`
 * since 2026-10-25 (issue 936), which every CI leg runs with the whole net, the
 * Windows one through here; unrun on Windows the day it landed.
 * **NOT VERIFIED on a real Windows CRT** — the round trip is checked against
 * this project's own parser on the platforms it can run on, and the first green
 * Windows tag run is what closes that gap. */
static void hero_run_win_quote(const char *word, char *out, size_t *at) {
    size_t needs_quotes = 0;
    for (const char *p = word; *p != '\0'; p += 1) {
        if (*p == ' ' || *p == '\t' || *p == '"') needs_quotes = 1;
    }
    if (word[0] == '\0') needs_quotes = 1;

    if (!needs_quotes) {
        for (const char *p = word; *p != '\0'; p += 1) out[(*at)++] = *p;
        return;
    }

    out[(*at)++] = '"';
    for (const char *p = word; *p != '\0'; ) {
        size_t slashes = 0;
        while (*p == '\\') { slashes += 1; p += 1; }
        if (*p == '\0') {
            /* Trailing backslashes precede the closing quote: double them, or
             * the CRT reads the quote as escaped and the word never ends. */
            for (size_t i = 0; i < slashes * 2; i += 1) out[(*at)++] = '\\';
            break;
        }
        if (*p == '"') {
            for (size_t i = 0; i < slashes * 2 + 1; i += 1) out[(*at)++] = '\\';
            out[(*at)++] = '"';
        } else {
            for (size_t i = 0; i < slashes; i += 1) out[(*at)++] = '\\';
            out[(*at)++] = *p;
        }
        p += 1;
    }
    out[(*at)++] = '"';
}

/* Every pushed word, flattened into the one string CreateProcess wants. Owned,
 * and the caller decrefs it. Worst case per word is 2n+3 bytes — every byte a
 * backslash before a quote, plus the wrapping quotes and the separator. */
static HeroStr hero_run_win_command_line(void) {
    size_t room = 1;
    for (int64_t i = 0; i < hero_run_count; i += 1) {
        room += strlen(hero_run_words[i]) * 2 + 3;
    }
    char *line = hero_alloc(room);
    size_t at = 0;
    for (int64_t i = 0; i < hero_run_count; i += 1) {
        if (i > 0) line[at++] = ' ';
        hero_run_win_quote(hero_run_words[i], line, &at);
    }
    line[at] = '\0';
    HeroStr built = hero_str_from_bytes(line, (int64_t)at);
    hero_release(line);
    return built;
}

/* THE CHILD'S BLOCK ON WINDOWS IS WIDE (panel 242's R6, its second choice):
 * `CreateProcessW` with `CREATE_UNICODE_ENVIRONMENT`, so a value is the UTF-16
 * this process's own block holds, and the ANSI call's limit does not apply
 * (*"CreateProcessA fails if the total size of the environment block for the
 * process exceeds 32,767 characters"*, Microsoft's page on `CreateProcessW`,
 * read 2026-11-10). A name runs to its first `=` after its first character,
 * since the block's drive entries (`=C:=C:\w`) open with one. */
static size_t hero_run_win_name_length(const wchar_t *entry) {
    const wchar_t *eq = entry[0] != 0 ? wcschr(entry + 1, L'=') : NULL;
    return eq != NULL ? (size_t)(eq - entry) : wcslen(entry);
}

/* Two names compared as Windows compares them, ordinally and without case:
 * `CompareStringOrdinal`'s answer, -1, 0 or 1, the order the block must be
 * sorted in (*"All strings in the environment block must be sorted
 * alphabetically by name. The sort is case-insensitive, Unicode order, without
 * regard to locale."*, Microsoft's page *Changing Environment Variables*, read
 * 2026-11-10). */
static int hero_run_win_name_order(const wchar_t *a, const wchar_t *b) {
    return CompareStringOrdinal(a, (int)hero_run_win_name_length(a),
                                b, (int)hero_run_win_name_length(b), TRUE) - CSTR_EQUAL;
}

/* For `qsort`: by name, and two entries of one name, which only a block this
 * process was handed can hold, by their whole text, so the order is one. */
static int hero_run_win_entry_order(const void *x, const void *y) {
    const wchar_t *a = *(const wchar_t *const *)x;
    const wchar_t *b = *(const wchar_t *const *)y;
    int by_name = hero_run_win_name_order(a, b);
    return by_name != 0 ? by_name : wcscmp(a, b);
}

/* The child's block: this process's own (`GetEnvironmentStringsW`, which a
 * child given no block inherits), each variable staged taking the place of
 * every entry of its name, without case as Windows compares names, then the
 * staged ones, a name staged twice taking its later value and a name staged
 * to be kept from the child (`hero_run_unset`) nothing; sorted. NULL where
 * nothing is staged, so the child inherits as it always did; NULL and the
 * system's reason in `*failed` where this process's block cannot be read, or a
 * staged pair is not text, which no `str` reaches and which fails the launch
 * rather than guessing. The block is the caller's to release. */
static wchar_t *hero_run_win_environment(DWORD *failed) {
    *failed = 0;
    if (hero_run_variable_count == 0) return NULL;
    size_t staged = (size_t)hero_run_variable_count;
    wchar_t **mine = hero_alloc(staged * sizeof *mine);
    for (size_t i = 0; i < staged; i += 1) {
        mine[i] = hero_win_wide(hero_run_variables[i], NULL);
        if (mine[i] == NULL) {
            *failed = GetLastError();
            for (size_t k = 0; k < i; k += 1) hero_release(mine[k]);
            hero_release(mine);
            return NULL;
        }
    }
    wchar_t *current = GetEnvironmentStringsW();
    if (current == NULL) {
        *failed = GetLastError() != 0 ? GetLastError() : (DWORD)ERROR_OUTOFMEMORY;
        for (size_t k = 0; k < staged; k += 1) hero_release(mine[k]);
        hero_release(mine);
        return NULL;
    }
    size_t have = 0;
    for (const wchar_t *e = current; *e != 0; e += wcslen(e) + 1) have += 1;
    const wchar_t **all = hero_alloc((have + staged) * sizeof *all);
    size_t n = 0;
    for (const wchar_t *e = current; *e != 0; e += wcslen(e) + 1) {
        bool replaced = false;
        for (size_t i = 0; i < staged && !replaced; i += 1) replaced = hero_run_win_name_order(e, mine[i]) == 0;
        if (!replaced) all[n++] = e;
    }
    for (size_t i = 0; i < staged; i += 1) {
        bool later = false;
        for (size_t j = i + 1; j < staged && !later; j += 1) later = hero_run_win_name_order(mine[i], mine[j]) == 0;
        /* A name with no `=` is one the child does not hold. */
        if (!later && wcschr(mine[i], L'=') != NULL) all[n++] = mine[i];
    }
    qsort(all, n, sizeof *all, hero_run_win_entry_order);
    /* Each entry ends with its zero and the block with one more: *"A Unicode
     * environment block is terminated by four zero bytes: two for the last
     * string, two more to terminate the block"* (the same page). */
    size_t units = 1;
    for (size_t k = 0; k < n; k += 1) units += wcslen(all[k]) + 1;
    wchar_t *block = hero_alloc(units * sizeof *block);
    size_t put = 0;
    for (size_t k = 0; k < n; k += 1) {
        size_t length = wcslen(all[k]) + 1;
        memcpy(block + put, all[k], length * sizeof *block);
        put += length;
    }
    block[put] = 0;
    hero_release(all);
    for (size_t k = 0; k < staged; k += 1) hero_release(mine[k]);
    hero_release(mine);
    FreeEnvironmentStringsW(current);
    return block;
}

/* THE FOLDER STAGED FOR THE NEXT CHILD, WHOLE AND WIDE (+1), resolved and
 * asked here, before any stream is opened (panel 248's R3; the POSIX arm opens
 * it before the fork, so a refused folder truncates no stream there either).
 * `GetFullPathNameW` resolves a relative folder in this process's folder, as
 * `CreateProcessW` resolves a relative `lpCurrentDirectory` (measured on the
 * box by panel 248's compiler-engineer: `sub` started the child in the
 * parent's `sub`), so the folder asked is the folder entered. Asked whether it
 * is one, a missing folder is told by the system's own reason (2 or 3) and a
 * file by ERROR_DIRECTORY, 267, the number `CreateProcessW` gives both
 * (measured on the box by panel 248's ffi-pragmatist). One that stands past
 * the 258 units a process's folder may take, which no form carries further,
 * is told by ERROR_FILENAME_EXCED_RANGE, 206, where `CreateProcessW` says 267 of it
 * (defect 3518). NULL where it is not one, `*status` HERO_OS_NO_FOLDER, or HERO_OS_FAILED where the name is not
 * text; `*why` the reason. */
static wchar_t *hero_run_win_folder(const char *folder, DWORD *why, int64_t *status) {
    wchar_t *wide = hero_win_wide(folder, NULL);
    if (wide == NULL) {
        *why = GetLastError();
        *status = HERO_OS_FAILED;
        return NULL;
    }
    /* Asked until the answer fits: the folder it is read in may change
     * between the two calls, as another thread may move this process. */
    DWORD size = GetFullPathNameW(wide, 0, NULL, NULL);
    DWORD failed = size == 0 ? GetLastError() : (DWORD)ERROR_INSUFFICIENT_BUFFER;
    wchar_t *whole = NULL;
    for (int tries = 0; size != 0 && tries < 4; tries += 1) {
        whole = hero_alloc((size_t)size * sizeof *whole);
        DWORD got = GetFullPathNameW(wide, size, whole, NULL);
        if (got != 0 && got < size) break;
        /* Read before the release below, which may move it. */
        if (got == 0) failed = GetLastError();
        hero_release(whole);
        whole = NULL;
        size = got;
    }
    hero_release(wide);
    if (whole == NULL) {
        *why = failed != 0 ? failed : (DWORD)ERROR_INSUFFICIENT_BUFFER;
        *status = HERO_OS_NO_FOLDER;
        return NULL;
    }
    DWORD kind = hero_named_attributes(folder);
    DWORD unasked = kind == INVALID_FILE_ATTRIBUTES ? GetLastError() : 0;
    bool room = hero_path_whole(whole) <= HERO_PATH_FOLDER_MOST;
    if (unasked != 0 || (kind & FILE_ATTRIBUTE_DIRECTORY) == 0 || !room) {
        *why = unasked != 0 ? unasked
               : (kind & FILE_ATTRIBUTE_DIRECTORY) == 0 ? (DWORD)ERROR_DIRECTORY
                                                        : (DWORD)ERROR_FILENAME_EXCED_RANGE;
        hero_release(whole);
        *status = HERO_OS_NO_FOLDER;
        return NULL;
    }
    return whole;
}
#else
extern char **environ;

/* How long an entry's name is: up to its first `=`, or all of it. */
static size_t hero_run_name_length(const char *entry) {
    const char *eq = strchr(entry, '=');
    return eq != NULL ? (size_t)(eq - entry) : strlen(entry);
}

/* Whether two entries name one variable, as POSIX compares names: byte for
 * byte, case and all. */
static bool hero_run_same_name(const char *a, const char *b) {
    size_t n = hero_run_name_length(a);
    return n == hero_run_name_length(b) && memcmp(a, b, n) == 0;
}

/* The child's environment: this process's `environ`, each variable staged
 * taking the place of every entry of its name, then the staged ones, a name
 * staged twice taking its later value and a name staged to be kept from the
 * child (`hero_run_unset`) nothing. NULL where nothing is staged, so the
 * child is handed `environ` and inherits exactly as it always did. Built in
 * the parent, before the fork, because the child may not allocate: another
 * thread may hold the allocator's lock at the fork, and the child would wait
 * on it for ever. The array is the caller's to release; its strings are
 * `environ`'s and the staged pairs, which the fork copies with it. */
static char **hero_run_child_environment(void) {
    if (hero_run_variable_count == 0) return NULL;
    size_t staged = (size_t)hero_run_variable_count;
    size_t have = 0;
    if (environ != NULL) {
        for (char **e = environ; *e != NULL; e += 1) have += 1;
    }
    char **out = hero_alloc((have + staged + 1) * sizeof *out);
    size_t at = 0;
    for (size_t k = 0; k < have; k += 1) {
        bool replaced = false;
        for (size_t i = 0; i < staged && !replaced; i += 1) replaced = hero_run_same_name(environ[k], hero_run_variables[i]);
        if (!replaced) out[at++] = environ[k];
    }
    for (size_t i = 0; i < staged; i += 1) {
        bool later = false;
        for (size_t j = i + 1; j < staged && !later; j += 1) later = hero_run_same_name(hero_run_variables[i], hero_run_variables[j]);
        /* A name with no `=` is one the child does not hold. */
        if (!later && strchr(hero_run_variables[i], '=') != NULL) out[at++] = hero_run_variables[i];
    }
    out[at] = NULL;
    return out;
}

/* **THE PROGRAM IS FOUND THROUGH THIS PROCESS'S `PATH`, never the child's**
 * (panel 242's R6, its first choice; the critic's measurement that route (e)
 * as first built searched the child's), and the search is made HERE, before
 * the fork (defect 2531): this process's `PATH`, or where it is unset the
 * default the C library's own `execvp` reads, so a program is found where it
 * was found before the search moved out of the child: glibc's `CS_PATH`,
 * `/bin:/usr/bin` (`posix/execvpe.c`), and Darwin's and musl's
 * `_PATH_DEFPATH`. Read once, while the launch is built. */
static const char *hero_run_search_path(void) {
    const char *path = getenv("PATH");
    if (path != NULL) return path;
#if defined(__GLIBC__)
    return "/bin:/usr/bin";
#else
    return _PATH_DEFPATH;
#endif
}

/* -- the launch, built before the fork (panel 248's R3; defects 2490, 2531) -
 *
 * **EVERY RELATIVE PATH OF A LAUNCH IS READ IN THIS PROCESS'S FOLDER**, which
 * is what `CreateProcessW` does: it resolves a relative `lpCurrentDirectory`,
 * the program path and its search in the folder of the process that calls it,
 * since all of that happens before the child exists (measured on the box by
 * both building seats of panel 248: folder `sub` and program `sub\subonly.exe`
 * started, a bare name present only in `sub` failed with 2). A POSIX child
 * would read them after the fork, in whatever folder it then stands in, so each
 * is made to read here: the folder is opened by this process before the fork;
 * the child opens its three streams before it enters the folder, which is its
 * last act before `exec`; a program path holding a `/` is written whole here;
 * and where a bare name is searched, every relative entry of this process's
 * `PATH` is written whole, an empty one (the current folder, as every search
 * reads it) as this folder itself. **A path handed to the child in a word or a
 * variable is the child's to read, in its own folder**, on every system: the
 * runtime does not know which words are paths, so a caller gives those whole.
 *
 * **AND THE CHILD CALLS ONLY WHAT POSIX PROMISES IT AFTER A FORK** (defect
 * 2531). *"If a multi-threaded process calls fork(), ... the application
 * shall ensure that the child process only executes async-signal-safe
 * operations until such time as one of the exec functions is successful"*
 * (IEEE Std 1003.1-2024, `fork`; the list is XSH 2.4.3). Another thread may
 * hold the allocator's lock, or the environment's, at the fork, and the child
 * would wait on it for ever. `execve`, `stat`, `fchdir`, `open`, `dup2`,
 * `sigaction` stand on the list; `execvp`, `getrlimit` and `setrlimit` do
 * not. So the search `execvp` made in the child is made here: the paths the
 * child's `execve` tries, in the order `execvp` tried them, and the shell's
 * words for a file that is no program, which `execvp` runs as a script; and
 * the write ceiling is read here against this process's limit. The child
 * keeps one call off the list, `setrlimit`, because no call sets another
 * process's limit everywhere: Linux's `prlimit` on the child's pid races the
 * child's `exec` and its first write, and Darwin has no such call. It is a
 * bare system call on both C libraries, no lock and no allocation, read
 * 2026-11-14: Darwin's `setrlimit` is a branch to `__setrlimit`, system call
 * 195 by `svc #0x80` (`lldb` on this Mac), and glibc 2.41's is system call
 * 261, `prlimit64`, by `svc #0x0` (`objdump` in the Linux arm64 image).
 *
 * Everything here is built before the fork, because the child may not
 * allocate (`hero_run_child_environment`'s comment says why). */
typedef struct HeroRunLaunch {
    /* The child's block (`hero_run_child_environment`), NULL for this
     * process's own. */
    char **environment;
    /* The argument list, this thread's, read here so the child names no
     * thread-local variable. */
    char **words;
    /* Every path the child's `execve` tries, in order, NULL-ended
     * (`hero_run_candidates`). */
    char **candidates;
    /* The words a file that is no program is handed to the shell with,
     * `sh <its path> <every word after the first>` (`hero_run_shell_words`);
     * slot 1 is the path, written by the child. */
    char **shell;
    /* The program path written whole, NULL where it is read as given. */
    char *program;
    /* The folder opened for the child, -1 for this process's own. */
    int folder;
    /* Whether the child holds itself to `most`: the ceiling
     * `hero_run_limit_writes` asked, under this process's hard limit. */
    bool ceiling;
    struct rlimit most;
} HeroRunLaunch;

/* How a folder is opened for a child: for search alone where the system has
 * the flag, so a folder this user may enter but not list is entered, as
 * `chdir` and `CreateProcessW` enter it. Measured on this Mac on 2026-11-14:
 * a folder of mode 0100 opens with `O_SEARCH` and is refused EACCES with
 * `O_RDONLY`; a folder of mode 0000 is refused EACCES by both, a file ENOTDIR
 * and a missing folder ENOENT. Linux's `O_PATH` opens without asking leave,
 * so there a folder this user may not enter is refused by the child's
 * `fchdir`, told the same way. */
#if defined(O_SEARCH)
#define HERO_RUN_FOLDER_OPEN (O_SEARCH | O_DIRECTORY | O_CLOEXEC)
#elif defined(O_PATH)
#define HERO_RUN_FOLDER_OPEN (O_PATH | O_DIRECTORY | O_CLOEXEC)
#else
#define HERO_RUN_FOLDER_OPEN (O_RDONLY | O_DIRECTORY | O_CLOEXEC)
#endif

/* The parent's pieces of a launch, given back once the child holds its own
 * copies or no child was started. */
static void hero_run_give_back(HeroRunLaunch *launch) {
    if (launch->environment != NULL) hero_release(launch->environment);
    if (launch->candidates != NULL) hero_release(launch->candidates);
    if (launch->shell != NULL) hero_release(launch->shell);
    if (launch->program != NULL) hero_release(launch->program);
    if (launch->folder >= 0) close(launch->folder);
}

/* This process's folder, whole (+1), or NULL with `errno` the system's reason:
 * the buffer grown until `getcwd` fits in it, so no folder is too deep. */
static char *hero_run_here(void) {
    size_t size = 512;
    for (;;) {
        char *buffer = hero_alloc(size);
        if (getcwd(buffer, size) != NULL) return buffer;
        int failure = errno;
        hero_release(buffer);
        if (failure != ERANGE || size > ((size_t)1 << 24)) {
            errno = failure;
            return NULL;
        }
        size *= 2;
    }
}

/* `n` bytes of `path` written after `here` and one `/` into `out` at `*at`. */
static void hero_run_put_whole(char *out, size_t *at, const char *here, const char *path, size_t n) {
    size_t h = strlen(here);
    memcpy(out + *at, here, h);
    *at += h;
    if (n == 0) return;
    if (h == 0 || here[h - 1] != '/') out[(*at)++] = '/';
    memcpy(out + *at, path, n);
    *at += n;
}

/* Whether every entry of the search path `path` is whole: none empty, each
 * opening with `/`. */
static bool hero_run_search_whole(const char *path) {
    for (const char *at = path;;) {
        if (*at != '/') return false;
        const char *end = strchr(at, ':');
        if (end == NULL) return true;
        at = end + 1;
    }
}

/* `path` with each relative entry written whole in `here`, an empty one as
 * `here` itself (+1). */
static char *hero_run_whole_search(const char *path, const char *here) {
    size_t entries = 1;
    for (const char *c = path; *c != '\0'; c += 1) entries += *c == ':';
    char *out = hero_alloc(strlen(path) + entries * (strlen(here) + 1) + 1);
    size_t at = 0;
    for (const char *entry = path;;) {
        const char *end = strchr(entry, ':');
        size_t n = end != NULL ? (size_t)(end - entry) : strlen(entry);
        if (n > 0 && entry[0] == '/') {
            memcpy(out + at, entry, n);
            at += n;
        } else {
            hero_run_put_whole(out, &at, here, entry, n);
        }
        if (end == NULL) break;
        out[at++] = ':';
        entry = end + 1;
    }
    out[at] = '\0';
    return out;
}

/* THE PATHS THE CHILD'S `execve` TRIES, in order, NULL-ended, in one
 * allocation (+1): the pointers, then the bytes they point at, so the child
 * reads them and gives nothing back. A name holding a `/` is its one path,
 * searched nowhere; an empty name has none, and the child is told ENOENT, as
 * `execvp` tells it; a bare name is tried in each entry of `path` in turn, a
 * `/` put between the two only where the entry does not end in one, and an
 * empty entry read as the current folder, `./` (XBD 8, `PATH`: *"A
 * zero-length prefix is a legacy feature that indicates the current working
 * directory"*), so the shell given a script found there reads a path and
 * never searches one. `path` is NULL where no search is made. */
static char **hero_run_candidates(const char *program, const char *path) {
    size_t length = strlen(program);
    size_t entries = 0;
    size_t bytes = 1;
    if (path == NULL) {
        entries = length > 0 ? 1 : 0;
        bytes = length + 1;
    } else {
        entries = 1;
        for (const char *c = path; *c != '\0'; c += 1) entries += *c == ':';
        /* An entry's own bytes, at most two more (`./`, or its `/`), the name
         * and its NUL; the separators the entries no longer hold pay for the
         * rest. */
        bytes = strlen(path) + entries * (length + 3);
    }
    char **out = hero_alloc((entries + 1) * sizeof *out + bytes);
    char *put = (char *)(out + entries + 1);
    size_t k = 0;
    if (path == NULL && length > 0) {
        out[k++] = put;
        memcpy(put, program, length + 1);
    }
    for (const char *entry = path; entry != NULL;) {
        const char *end = strchr(entry, ':');
        size_t n = end != NULL ? (size_t)(end - entry) : strlen(entry);
        out[k++] = put;
        if (n == 0) {
            *put++ = '.';
        } else {
            memcpy(put, entry, n);
            put += n;
        }
        if (n == 0 || entry[n - 1] != '/') *put++ = '/';
        memcpy(put, program, length + 1);
        put += length + 1;
        entry = end != NULL ? end + 1 : NULL;
    }
    out[k] = NULL;
    return out;
}

/* THE WORDS A FILE THAT IS NO PROGRAM IS HANDED TO THE SHELL WITH (+1), as
 * `execvp` hands it on ENOEXEC: *"execl(<shell path>, <name>, file, <args>,
 * (char *)0)"*, which POSIX.1-2024 requires of `execvp` (its `exec` page).
 * `<name>` is `sh`: the standard leaves it unspecified and warns that
 * *"blindly passing the original arg0 on to the fallback execution can fail
 * to invoke a compliant shell environment"*, Darwin's `execvp` passes `sh`,
 * and the script reads its own path as `$0` whatever this word is. Slot 1 is
 * the file, written by the child once it has found it; then every word after
 * the first. */
static char **hero_run_shell_words(char **words, int64_t count) {
    size_t n = (size_t)count;
    char **out = hero_alloc((n + 2) * sizeof *out);
    out[0] = (char *)"sh";
    out[1] = NULL;
    for (size_t i = 1; i < n; i += 1) out[i + 1] = words[i];
    out[n + 1] = NULL;
    return out;
}

/* Everything the child reads, built here (the section's opening says why):
 * the staged folder opened, the program path or the search written whole
 * where a folder is staged, the paths the child tries and the shell's words.
 * HERO_OS_OK, or HERO_OS_NO_FOLDER where the folder cannot be opened, or
 * HERO_OS_FAILED where this process's own folder cannot be read to write a
 * path whole; `*why` is the system's reason. */
static int64_t hero_run_prepare(HeroRunLaunch *launch, const char *program, int64_t *why) {
    launch->shell = hero_run_shell_words(launch->words, hero_run_count);
    bool bare = strchr(program, '/') == NULL;
    const char *path = bare && program[0] != '\0' ? hero_run_search_path() : NULL;
    char *whole_search = NULL;
    if (hero_run_folder != NULL) {
        launch->folder = open(hero_run_folder, HERO_RUN_FOLDER_OPEN);
        if (launch->folder < 0) {
            *why = (int64_t)errno;
            return HERO_OS_NO_FOLDER;
        }
        bool relative_program = !bare && program[0] != '/';
        bool relative_search = path != NULL && !hero_run_search_whole(path);
        if (relative_program || relative_search) {
            char *here = hero_run_here();
            if (here == NULL) {
                *why = (int64_t)errno;
                return HERO_OS_FAILED;
            }
            if (relative_program) {
                size_t n = strlen(program);
                launch->program = hero_alloc(strlen(here) + n + 2);
                size_t at = 0;
                hero_run_put_whole(launch->program, &at, here, program, n);
                launch->program[at] = '\0';
            } else {
                whole_search = hero_run_whole_search(path, here);
                path = whole_search;
            }
            hero_release(here);
        }
    }
    launch->candidates = hero_run_candidates(launch->program != NULL ? launch->program : program, path);
    if (whole_search != NULL) hero_release(whole_search);
    return HERO_OS_OK;
}

/* The child's word to its parent that it could not become the program: the
 * stage it failed at and the system's reason, in one write, which a pipe
 * delivers whole (eight bytes, far under PIPE_BUF). `errno` is read first,
 * before anything here can move it. */
#define HERO_RUN_FAILED_START 0
#define HERO_RUN_FAILED_FOLDER 1

/* A stream's file the child could not open, its input, its output or its
 * errors, each a stage of its own, this one plus the stream's number (defect
 * 2858, 2026-12-03). Until then each said HERO_RUN_FAILED_START, so a `build/`
 * this user may not write was answered as a program that could not be
 * started, and its caller named clang and the PATH, never the folder. */
#define HERO_RUN_FAILED_STREAM 2

/* The third word is the start's alone (2026-12-04): the index, among the paths
 * the search tried (`launch->candidates`), of the file the failed start is
 * about, where `stat` found one there (`hero_run_exec`); -1 for every other
 * stage and where no file stood. Twelve bytes, still one write a pipe
 * delivers whole. */
static void hero_run_say_failed(int report, int stage, int found) {
    int words[3];
    words[1] = errno;
    words[0] = stage;
    words[2] = found;
    ssize_t ignored = write(report, words, sizeof words);
    (void)ignored;
}
#endif

/* -- the clock every wait of this file reads (defects 2503 and 2512) -----
 *
 * The time this machine runs, never the time it sleeps, on both arms, so a
 * limit or a grace means one thing everywhere: a child does not run while the
 * machine sleeps, and neither passes then. On POSIX it is the platform layer's
 * clock (`platform/hero_time.c`, panel 234's F.0): Darwin's `CLOCK_MONOTONIC`
 * counts a sleep and `CLOCK_UPTIME_RAW` does not, Linux's `CLOCK_MONOTONIC`
 * does not. On Windows it is `QueryUnbiasedInterruptTime`, in 100 ns, which
 * *does not include time the system spends in sleep or hibernation*, and the
 * same as the interval `WaitForSingleObject` waits since Windows 8, which
 * *does not include time spent in low-power states* (Microsoft's pages for
 * the two, read 2026-11-13). */
#if defined(_WIN32)
/* Milliseconds on that clock, or -1 where it cannot be read. */
static int64_t hero_run_clock_ms(void) {
    ULONGLONG ticks = 0;
    if (!QueryUnbiasedInterruptTime(&ticks)) return -1;
    return (int64_t)(ticks / 10000u);
}
#else
#if defined(__APPLE__)
#define HERO_RUN_CLOCK CLOCK_UPTIME_RAW
#else
#define HERO_RUN_CLOCK CLOCK_MONOTONIC
#endif

/* Milliseconds on that clock, or -1 where it cannot be read. A signal
 * handler may call it: `clock_gettime` is on POSIX's list of async-signal-safe
 * functions (XSH § 2.4.3, below at `hero_run_ended`). */
static int64_t hero_run_clock_ms(void) {
    struct timespec now;
    int64_t ms = 0;
    if (clock_gettime(HERO_RUN_CLOCK, &now) != 0) return -1;
    if (now.tv_sec < 0 || now.tv_nsec < 0 ||
        __builtin_mul_overflow((int64_t)now.tv_sec, (int64_t)1000, &ms) ||
        __builtin_add_overflow(ms, (int64_t)(now.tv_nsec / 1000000), &ms)) {
        return -1;
    }
    return ms;
}
#endif

/* How long a wait has lasted: the clock's milliseconds since `began`, a
 * reading of `hero_run_clock_ms` taken as it began; and `napped`, the
 * milliseconds its naps asked for, only where the clock cannot answer (it
 * could not be read, then or now, or reads earlier than it did), so a clock
 * the system refuses still ends every wait. */
static int64_t hero_run_waited_ms(int64_t began, int64_t napped) {
    if (began < 0) return napped;
    int64_t now = hero_run_clock_ms();
    if (now < began) return napped;
    return now - began;
}

#if defined(_WIN32)
/* The longest one wait of the watchdog asks `WaitForSingleObject` for:
 * 2^31 - 1 ms, about 24.8 days, below `INFINITE` (0xFFFFFFFF), which *will
 * return only when the object is signaled*, and positive wherever the count
 * is read as a signed 32-bit number. A limit past it is waited in several. */
#define HERO_RUN_WAIT_MOST INT64_C(0x7FFFFFFF)

/* How long the next of the watchdog's waits asks for, with `left`
 * milliseconds of the limit still to run: all of it, or the most one wait
 * asks; 0 once nothing is left. Never `INFINITE`, never a cut count. */
static DWORD hero_run_win_slice(int64_t left) {
    if (left <= 0) return 0;
    return (DWORD)(left < HERO_RUN_WAIT_MOST ? left : HERO_RUN_WAIT_MOST);
}

/* **A CHILD INHERITS ITS OWN THREE STREAMS AND NOTHING ELSE** (defect 3157,
 * 2026-12-08). `CreateProcessW` with `bInheritHandles` alone hands the child
 * every inheritable handle this process holds at that instant, and the C
 * runtime's `fopen` opens an inheritable one, as `CreateFileA` does each
 * child's streams below. So while a thread of this process read a file, or
 * had just opened the streams of its own child, a child another thread
 * started at that instant held the handle until it exited, and the first
 * thread's removal of the file, refused for a sharing violation the whole
 * time, gave up after its retries and left the name: defect 3154's six
 * builds in one process on the Windows box left
 * `runtime-reached.d.4436-58.tmp`, a dependency listing clang wrote and
 * this process read and removed, and in 2 of 22 runs before it the staged
 * name of the runtime's object. A process of its own, defect 134's six, did
 * not (0 of 20). So the child is given a list,
 * `PROC_THREAD_ATTRIBUTE_HANDLE_LIST`, holding inheritable copies of its
 * three streams, as `platform/hero_proc.c` launches. `given` receives the
 * copies, which the caller closes with `hero_run_win_streams_free` after the
 * launch, and `room` holds the list; NULL where a copy or the list cannot be
 * made, every copy closed, and the caller launches as before: the list is a
 * guard, as the job is. */
typedef union {
    unsigned char bytes[512];
    void *aligned;
} HeroRunWinRoom;

static void hero_run_win_streams_free(LPPROC_THREAD_ATTRIBUTE_LIST attributes, HANDLE given[3]) {
    if (attributes != NULL) DeleteProcThreadAttributeList(attributes);
    for (int which = 0; which < 3; which += 1) {
        if (given[which] != NULL) CloseHandle(given[which]);
        given[which] = NULL;
    }
}

static LPPROC_THREAD_ATTRIBUTE_LIST hero_run_win_streams_only(const STARTUPINFOW *startup, HANDLE given[3],
                                                              HeroRunWinRoom *room) {
    HANDLE streams[3] = {startup->hStdInput, startup->hStdOutput, startup->hStdError};
    for (int which = 0; which < 3; which += 1) {
        given[which] = NULL;
        if (streams[which] == NULL || streams[which] == INVALID_HANDLE_VALUE ||
            !DuplicateHandle(GetCurrentProcess(), streams[which], GetCurrentProcess(), &given[which], 0, TRUE,
                             DUPLICATE_SAME_ACCESS)) {
            given[which] = NULL;
            hero_run_win_streams_free(NULL, given);
            return NULL;
        }
    }
    SIZE_T size = 0;
    /* Asked for its size first, which fails by design and sets it. */
    (void)InitializeProcThreadAttributeList(NULL, 1, 0, &size);
    LPPROC_THREAD_ATTRIBUTE_LIST attributes = (LPPROC_THREAD_ATTRIBUTE_LIST)room->bytes;
    if (size == 0 || size > sizeof room->bytes || !InitializeProcThreadAttributeList(attributes, 1, 0, &size)) {
        hero_run_win_streams_free(NULL, given);
        return NULL;
    }
    if (!UpdateProcThreadAttribute(attributes, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, given, 3 * sizeof given[0],
                                   NULL, NULL)) {
        hero_run_win_streams_free(attributes, given);
        return NULL;
    }
    return attributes;
}

/* **THE WINDOWS WATCHDOG'S WAIT** (defect 2512): `process` waited for at most
 * `limit_ms` on the clock above, 0 waiting for ever, in waits of at most
 * HERO_RUN_WAIT_MOST each; WAIT_TIMEOUT once the clock says the limit has
 * passed, else what the wait that ended answered. Until then one wait was
 * asked for the limit's milliseconds cut to 32 bits, so a limit of 49 days
 * and more could become a short one. A folder `watch` bounds is read between
 * two waits of HERO_RUN_WATCH_MS, and past its bound the answer is
 * WAIT_TIMEOUT too, `hero_run_outgrew` saying which. */
static DWORD hero_run_win_wait(HANDLE process, int64_t limit_ms, const HeroRunWatch *watch) {
    if (limit_ms <= 0 && watch->most <= 0) return WaitForSingleObject(process, INFINITE);
    int64_t began = hero_run_clock_ms();
    int64_t napped = 0;
    for (;;) {
        /* What has passed is never negative, so the difference cannot
         * overflow. */
        int64_t left = limit_ms > 0 ? limit_ms - hero_run_waited_ms(began, napped) : HERO_RUN_WAIT_MOST;
        DWORD slice = hero_run_win_slice(left);
        if (slice == 0) return WAIT_TIMEOUT;
        if (watch->most > 0 && slice > HERO_RUN_WATCH_MS) slice = HERO_RUN_WATCH_MS;
        DWORD waited = WaitForSingleObject(process, slice);
        if (waited != WAIT_TIMEOUT) return waited;
        if (hero_run_has_outgrown(watch)) return WAIT_TIMEOUT;
        if (__builtin_add_overflow(napped, (int64_t)slice, &napped)) napped = INT64_MAX;
    }
}
#endif

#if !defined(_WIN32)
/* **WHEN THIS PROCESS IS ENDED, THE CHILDREN IT WAITS ON END FIRST** (defect
 * 425, 2026-10-07).
 *
 * Every child gets a process group of its own (below), which is what lets the
 * terminal's Ctrl-C reach the program in front and the sweep reach what it
 * left behind. Its price was that a signal ending THIS process reached no
 * child: `timeout 3 heroes run forever.hero` exited 124 and the program ran on
 * with parent 1, and so did every program under a `heroes` the harness's
 * watchdog ended. On 2026-10-06 one of them wrote 146 GB in 44 minutes and
 * filled the disk every lane works on.
 *
 * So while a child is waited on, SIGTERM, SIGINT, SIGHUP and SIGQUIT are
 * caught where this process had left them at their default, and the handler
 * does what a shell does for its jobs: the same signal to every child's group,
 * `HERO_RUN_GRACE_MS` for them to end, SIGKILL for any group still standing,
 * the terminal handed back where a child held it, and then this process dies
 * of the signal itself, its default restored, so whoever waits on it reads
 * the status that signal means. A signal this process ignores stays ignored,
 * and one a C library already handles stays its own: neither is caught.
 *
 * **Everything the handler touches is async-signal-safe**: `kill`, `waitid`,
 * `select` as a sleep, `clock_gettime`, `sigaction`, `tcsetpgrp`, and
 * lock-free atomics (C11 7.14.1.1p5). The list read is POSIX's own, the table
 * of XSH § 2.4.3 *Signal Actions* in IEEE Std 1003.1-2024 (read 2026-11-13 at
 * pubs.opengroup.org, defect 2503), which names each of the six; Darwin's
 * `sigaction(2)` page carries an older list naming none of `select`,
 * `waitid` or `clock_gettime`. The children it may signal are a table of pids
 * rather than a list, so it allocates nothing and takes no lock.
 *
 * **Its waits are read on the clock, never counted in naps** (defect 2503,
 * 2026-11-13): a nap under load lasts longer than asked, and the grace
 * counted as 200 naps of 10 ms measured 2.96 s on this Mac under the lanes'
 * load; the day it was repaired, a `heroes run` whose child would not end
 * ended 2.56 to 2.73 s after its SIGTERM, at a load of 6 to 7. Read on the
 * clock the grace is its two seconds and one look and one nap more, whatever
 * the load.
 *
 * **Two races are closed by construction rather than by timing.**
 *
 * - A launch in flight: between its look at `hero_run_ending` and its pid in
 *   the table, a thread counts itself in `hero_run_launching` with the four
 *   signals blocked, so the handler never runs on it there; the handler,
 *   having claimed `hero_run_ending` first, waits for that count to fall
 *   before it reads the table. Either the launch saw the ending and started
 *   nothing, or its child is in the table when the handler reads it.
 * - A pid reused: a waiter leaves the table before it reaps, and once the
 *   process is ending it does not reap at all (`hero_run_unless_ending`), so a
 *   pid the handler read is still this process's unreaped child, its group's
 *   number pinned, whatever it signals.
 *
 * A child is given its dispositions back before exec, and the mask the
 * launch blocked, so a program never starts with a signal held.
 *
 * SIGKILL is not among them, and no process can catch it. On Linux the child
 * asks before exec to be sent SIGKILL when the thread that started it ends
 * (defect 437, `hero_run_child`), so a `heroes` killed with it takes its child
 * along; the Windows arm's job object is closed with the last handle a killed
 * process held, which is the same end by another road (its design, not run
 * against a killed caller here). Darwin has no such request; there a
 * process apart, the runner's SENTINEL, holds the read end of a pipe whose
 * write ends are the runner's alone, and ends every child still named down it
 * when that pipe reads its end, whatever ended the runner (defect 465, panel
 * 200's R2, below `hero_run_let_go`). */

/* How long a child forwarded the signal ending this process has to end before
 * SIGKILL. */
#define HERO_RUN_GRACE_MS 2000

/* How long a child the watchdog asked to end with SIGTERM has before SIGKILL:
 * longer than `HERO_RUN_GRACE_MS`, so a `heroes` the watchdog ends has ended
 * its own child before it is killed. Both are read on one clock (defect
 * 2503), so the load that lengthens a nap cannot carry the shorter past the
 * longer. */
#define HERO_RUN_WATCHDOG_GRACE_MS 5000

/* Children waited on at once: one a thread, and `parts/spawn.c` starts 256. */
#define HERO_RUN_LIVE 1024

/* The pid of each child a `hero_run_go` is waiting on, 0 for a free slot. */
static _Atomic int hero_run_live[HERO_RUN_LIVE];

/* Launches between their look at `hero_run_ending` and their pid's slot. */
static _Atomic int hero_run_launching = 0;

/* The signal ending this process, 0 while none is. */
static _Atomic int hero_run_ending = 0;

/* The group to hand the terminal back to while a child holds it, 0 when none
 * does. */
static _Atomic int hero_run_tty_back = 0;

/* Bits 0 to 3, which of the four this file caught; `HERO_RUN_CAUGHT` once they
 * are installed, `HERO_RUN_CATCHING` while one thread installs them. */
static _Atomic int hero_run_guard = 0;
#define HERO_RUN_CATCHING 256
#define HERO_RUN_CAUGHT 512

/* The four signals that end a process and are its to answer, by index. */
static int hero_run_ending_signal(int at) {
    switch (at) {
        case 0: return SIGTERM;
        case 1: return SIGINT;
        case 2: return SIGHUP;
        default: return SIGQUIT;
    }
}

static void hero_run_ending_set(sigset_t *set) {
    sigemptyset(set);
    for (int at = 0; at < 4; at += 1) sigaddset(set, hero_run_ending_signal(at));
}

/* A sleep a handler may take. It may last longer than asked, under load, and
 * shorter, where a signal this process catches interrupts it: so a nap is a
 * pause between two looks, and how long a wait has lasted is the clock's
 * answer below, never a count of naps. */
static void hero_run_nap(int ms) {
    struct timeval wait;
    wait.tv_sec = ms / 1000;
    wait.tv_usec = (ms % 1000) * 1000;
    (void)select(0, NULL, NULL, NULL, &wait);
}

static void hero_run_tty_give(pid_t group);

/* Whether the child `pid` is still running: an exit not yet reaped answers no,
 * and leaves it to be reaped. */
static int hero_run_standing(int pid) {
    siginfo_t seen;
    memset(&seen, 0, sizeof seen);
    if (waitid(P_PID, (id_t)pid, &seen, WEXITED | WNOHANG | WNOWAIT) != 0) return 0;
    return seen.si_pid == 0;
}

static void hero_run_ended(int sig) {
    int none = 0;
    if (!atomic_compare_exchange_strong(&hero_run_ending, &none, sig)) return;

    /* Two seconds at most for a launch in flight to put its pid in the table,
     * as long as the grace below and read on the same clock. */
    int64_t began = hero_run_clock_ms();
    int64_t napped = 0;
    while (atomic_load(&hero_run_launching) > 0 && hero_run_waited_ms(began, napped) < HERO_RUN_GRACE_MS) {
        hero_run_nap(1);
        napped += 1;
    }

    /* SIGCONT after it, as a shell's `kill` does for a stopped job: a child
     * stopped at the terminal (defect 436) acts on the signal now rather than
     * at the SIGKILL. */
    for (int i = 0; i < HERO_RUN_LIVE; i += 1) {
        int pid = atomic_load(&hero_run_live[i]);
        if (pid > 0) {
            kill(-(pid_t)pid, sig);
            kill(-(pid_t)pid, SIGCONT);
        }
    }
    /* The grace, from the signals sent: a look at every child, then a nap,
     * until none stands or the clock says the grace is over. */
    began = hero_run_clock_ms();
    napped = 0;
    for (;;) {
        int standing = 0;
        for (int i = 0; i < HERO_RUN_LIVE; i += 1) {
            int pid = atomic_load(&hero_run_live[i]);
            if (pid > 0 && hero_run_standing(pid)) standing = 1;
        }
        if (!standing || hero_run_waited_ms(began, napped) >= HERO_RUN_GRACE_MS) break;
        hero_run_nap(10);
        napped += 10;
    }
    for (int i = 0; i < HERO_RUN_LIVE; i += 1) {
        int pid = atomic_load(&hero_run_live[i]);
        if (pid > 0) kill(-(pid_t)pid, SIGKILL);
    }

    int back = atomic_load(&hero_run_tty_back);
    if (back > 0) hero_run_tty_give((pid_t)back);

    struct sigaction plain;
    memset(&plain, 0, sizeof plain);
    plain.sa_handler = SIG_DFL;
    sigemptyset(&plain.sa_mask);
    sigaction(sig, &plain, NULL);
    kill(getpid(), sig);
}

/* Catch the four where this process left them at their default, once for the
 * process: a disposition is the process's, not a thread's. */
static void hero_run_catch_endings(void) {
    int state = atomic_load(&hero_run_guard);
    if (state & HERO_RUN_CAUGHT) return;
    int clear = 0;
    if (!atomic_compare_exchange_strong(&hero_run_guard, &clear, HERO_RUN_CATCHING)) {
        while (!(atomic_load(&hero_run_guard) & HERO_RUN_CAUGHT)) hero_run_nap(1);
        return;
    }
    sigset_t all;
    hero_run_ending_set(&all);
    int caught = 0;
    for (int at = 0; at < 4; at += 1) {
        int sig = hero_run_ending_signal(at);
        struct sigaction before;
        if (sigaction(sig, NULL, &before) != 0) continue;
        if ((before.sa_flags & SA_SIGINFO) || before.sa_handler != SIG_DFL) continue;
        struct sigaction ours;
        memset(&ours, 0, sizeof ours);
        ours.sa_handler = hero_run_ended;
        ours.sa_mask = all;
        if (sigaction(sig, &ours, NULL) == 0) caught |= 1 << at;
    }
    atomic_store(&hero_run_guard, HERO_RUN_CAUGHT | caught);
}

/* In the child, before exec: the four this file caught back at their default,
 * and the mask as it was before the launch blocked them. */
static void hero_run_child_signals(const sigset_t *before) {
    int caught = atomic_load(&hero_run_guard);
    for (int at = 0; at < 4; at += 1) {
        if (!(caught & (1 << at))) continue;
        struct sigaction plain;
        memset(&plain, 0, sizeof plain);
        plain.sa_handler = SIG_DFL;
        sigemptyset(&plain.sa_mask);
        sigaction(hero_run_ending_signal(at), &plain, NULL);
    }
    sigprocmask(SIG_SETMASK, before, NULL);
}

/* The child's slot in the table, or -1 where every slot is taken. */
static int hero_run_hold(pid_t child) {
    for (int i = 0; i < HERO_RUN_LIVE; i += 1) {
        int free_slot = 0;
        if (atomic_compare_exchange_strong(&hero_run_live[i], &free_slot, (int)child)) return i;
    }
    return -1;
}

#if defined(__APPLE__)
static void hero_run_sentinel_say(char op, int32_t pid);
static void hero_run_sentinel_let_go(int slot);
#endif

/* Out of the table, before it is reaped; on Darwin unnamed to the sentinel in
 * the same step, so the pid it held is never one a later process can be given
 * and a sentinel started meanwhile is never told it (`hero_run_sentinel_let_go`). */
static void hero_run_let_go(int slot) {
    if (slot < 0) return;
#if defined(__APPLE__)
    hero_run_sentinel_let_go(slot);
#else
    atomic_store(&hero_run_live[slot], 0);
#endif
}

#if defined(__APPLE__)
/* **THE SENTINEL, DARWIN'S ANSWER TO PR_SET_PDEATHSIG** (defect 465; panel 200's
 * R2, ratified 2026-10-09; started by `posix_spawn` since defect 575). Before
 * it, 0 of 5 programs ended when the `heroes` that ran them was killed with
 * SIGKILL: each was adopted by launchd and ran on.
 *
 * A process apart, started at the runner's first launch, reads a pipe whose
 * write end is the runner's alone, close-on-exec, so a child holds a copy only
 * between its fork and its exec. Each child names itself down it before it
 * asks after its parent (`h <pid>`), the runner names it again once its pid is
 * in the table and unnames it before it is reaped (`f <pid>`), and when the
 * pipe reads its end the runner is gone, by whatever signal, and the sentinel
 * ends every child still named, its group first, and exits. A name given twice
 * is held once.
 *
 * **IT IS THE SYSTEM'S OWN `/bin/sh`, STARTED BY `posix_spawn`** (defect 575,
 * 2026-10-10). Defect 465 forked the runner for it, and a fork of `heroes`
 * cost 38.5 million instructions of `heroes run hello`'s 578.8 (7.1%): the
 * runner's address space copied for a process that needs ten lines. A spawn
 * copies nothing, needs no fork-safety of the runner's threads or of a C
 * library it loaded, and gives the sentinel exactly its descriptors
 * (`POSIX_SPAWN_CLOEXEC_DEFAULT`: the pipe as its input, `/dev/null` as its
 * output, the life line below as its fourth, nothing else), its own group and
 * an empty mask; in `ps` it is `sh`, never the runner's name a kill by name
 * would reach. `HERO_RUN_SENTINEL_SCRIPT` is the whole of it, POSIX `sh` alone
 * (`read`, `case`, `${…%…}`, `kill`, every one a builtin), and the runner
 * writes no word of a program into it: the pids arrive down the pipe.
 *
 * **A SENTINEL THAT DIES IS REPLACED AT ONCE** (defect 575). It holds the write
 * end of a second pipe, its life line, and a thread of the runner, the only
 * reader, blocks on the read end: the read answers when the sentinel ends,
 * however, and the thread starts another under the lock and names to it every
 * child of the table. Until then a sentinel killed was noticed at the
 * runner's next word, and a runner killed in between left its child. The
 * thread starts with every signal blocked, so no signal meant for the process
 * lands on it; where it cannot be started, the runner asks before each launch
 * whether its sentinel stands, as defect 465 did.
 *
 * **THE WRITE END** is `F_SETNOSIGPIPE` and `O_NONBLOCK`: a word the sentinel
 * cannot take (it is gone, or stopped and behind) never ends the runner nor
 * holds it or a child before exec; the runner ends that sentinel, and the
 * thread replaces it. A word is one line under PIPE_BUF, written whole, so no
 * two threads' words interleave.
 *
 * **THE PREMISES, written as such**: `/bin/sh` is a POSIX shell, as it is on
 * every macOS; a process this runtime does not start, forked by a program
 * through C without an exec, holds a copy of the write end and keeps the
 * sentinel waiting while it lives; and a held child's pid reused between
 * launchd's reap and the sentinel's kill, after the runner has gone, would be
 * ended as well, a window of the time the sentinel takes to read one end of
 * file, which no check of a pid alone closes. */
#define HERO_RUN_SENTINEL_SCRIPT \
    "trap '' INT HUP QUIT PIPE\n" \
    "held=' '\n" \
    "while read -r op pid; do\n" \
    "  case $op in\n" \
    "    h) case $held in *\" $pid \"*) ;; *) held=\"$held$pid \" ;; esac ;;\n" \
    "    f) case $held in *\" $pid \"*) held=\"${held%%\" $pid \"*} ${held#*\" $pid \"}\" ;; esac ;;\n" \
    "  esac\n" \
    "done\n" \
    "for pid in $held; do kill -KILL -- \"-$pid\" 2>/dev/null; kill -KILL \"$pid\" 2>/dev/null; done\n"

/* The write end, -1 while there is none: read by a child after its fork, so
 * written only under the lock and before or after a close, never between. */
static _Atomic int hero_run_sentinel_fd = -1;
/* The read end of the sentinel's life line, read by the watching thread alone
 * and replaced under the lock by the thread itself. */
static _Atomic int hero_run_sentinel_life = -1;
/* The sentinel's pid, and whether a thread watches it: the lock's own state,
 * read and written under it alone. */
static pid_t hero_run_sentinel_pid = 0;
static int hero_run_sentinel_watched = 0;
static pthread_mutex_t hero_run_sentinel_lock = PTHREAD_MUTEX_INITIALIZER;

/* `h <pid>` or `f <pid>` down `fd`, one line written whole. 0, or -1 where the
 * sentinel cannot take it, EPIPE or EAGAIN, never SIGPIPE. Digits by hand: a
 * child calls it between fork and exec, where `snprintf` is not safe. */
static int hero_run_sentinel_put(int fd, char op, int32_t pid) {
    char line[16];
    char digits[12];
    int n = 0;
    uint32_t value = pid > 0 ? (uint32_t)pid : 0u;
    do {
        digits[n] = (char)('0' + (int)(value % 10u));
        n += 1;
        value /= 10u;
    } while (value > 0u && n < 11);
    int at = 0;
    line[at++] = op;
    line[at++] = ' ';
    while (n > 0) line[at++] = digits[--n];
    line[at++] = '\n';
    for (;;) {
        ssize_t wrote = write(fd, line, (size_t)at);
        if (wrote == (ssize_t)at) return 0;
        if (wrote < 0 && errno == EINTR) continue;
        return -1;
    }
}

/* A descriptor moved to 10 or above, close-on-exec, so no spawn file action
 * below can write over another before it is read; -1 where it cannot be. */
static int hero_run_sentinel_high(int fd) {
    if (fd >= 10) return fd;
    int high = fcntl(fd, F_DUPFD_CLOEXEC, 10);
    close(fd);
    return high;
}

/* Under the lock: the old sentinel ended and reaped, a new one spawned, and
 * every child of the table named to it. A runner whose pipe or spawn fails
 * runs on unguarded, as the Linux arm does on a refused request. */
static void hero_run_sentinel_restart_locked(void) {
    if (hero_run_sentinel_pid > 0) {
        kill(hero_run_sentinel_pid, SIGKILL);
        while (waitpid(hero_run_sentinel_pid, NULL, 0) < 0 && errno == EINTR) { }
        hero_run_sentinel_pid = 0;
    }
    int old = atomic_load(&hero_run_sentinel_fd);
    atomic_store(&hero_run_sentinel_fd, -1);
    if (old >= 0) close(old);
    int old_life = atomic_load(&hero_run_sentinel_life);
    atomic_store(&hero_run_sentinel_life, -1);
    if (old_life >= 0) close(old_life);

    int words[2];
    int life[2];
    if (pipe(words) != 0) return;
    if (pipe(life) != 0) {
        close(words[0]);
        close(words[1]);
        return;
    }
    for (int i = 0; i < 2; i += 1) {
        words[i] = hero_run_sentinel_high(words[i]);
        life[i] = hero_run_sentinel_high(life[i]);
    }
    int usable = words[0] >= 0 && words[1] >= 0 && life[0] >= 0 && life[1] >= 0;
    usable = usable && fcntl(words[0], F_SETFD, FD_CLOEXEC) == 0 && fcntl(words[1], F_SETFD, FD_CLOEXEC) == 0;
    usable = usable && fcntl(life[0], F_SETFD, FD_CLOEXEC) == 0 && fcntl(life[1], F_SETFD, FD_CLOEXEC) == 0;
    usable = usable && fcntl(words[1], F_SETNOSIGPIPE, 1) == 0 && fcntl(words[1], F_SETFL, O_NONBLOCK) == 0;

    pid_t s = 0;
    if (usable) {
        posix_spawn_file_actions_t actions;
        posix_spawnattr_t attributes;
        posix_spawn_file_actions_init(&actions);
        posix_spawnattr_init(&attributes);
        posix_spawn_file_actions_adddup2(&actions, words[0], 0);
        posix_spawn_file_actions_addopen(&actions, 1, "/dev/null", O_WRONLY, 0);
        posix_spawn_file_actions_addopen(&actions, 2, "/dev/null", O_WRONLY, 0);
        posix_spawn_file_actions_adddup2(&actions, life[1], 3);
        posix_spawnattr_setflags(&attributes, (short)(POSIX_SPAWN_CLOEXEC_DEFAULT | POSIX_SPAWN_SETPGROUP | POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF));
        posix_spawnattr_setpgroup(&attributes, 0);
        sigset_t none;
        sigemptyset(&none);
        posix_spawnattr_setsigmask(&attributes, &none);
        sigset_t plain;
        sigemptyset(&plain);
        sigaddset(&plain, SIGTERM);
        sigaddset(&plain, SIGINT);
        sigaddset(&plain, SIGHUP);
        sigaddset(&plain, SIGQUIT);
        sigaddset(&plain, SIGPIPE);
        posix_spawnattr_setsigdefault(&attributes, &plain);
        char *argv[] = {"sh", "-c", HERO_RUN_SENTINEL_SCRIPT, NULL};
        char *envp[] = {NULL};
        if (posix_spawn(&s, "/bin/sh", &actions, &attributes, argv, envp) != 0) s = 0;
        posix_spawn_file_actions_destroy(&actions);
        posix_spawnattr_destroy(&attributes);
    }
    if (words[0] >= 0) close(words[0]);
    if (life[1] >= 0) close(life[1]);
    if (s <= 0) {
        if (words[1] >= 0) close(words[1]);
        if (life[0] >= 0) close(life[0]);
        return;
    }
    hero_run_sentinel_pid = s;
    atomic_store(&hero_run_sentinel_fd, words[1]);
    atomic_store(&hero_run_sentinel_life, life[0]);
    for (int i = 0; i < HERO_RUN_LIVE; i += 1) {
        int pid = atomic_load(&hero_run_live[i]);
        if (pid > 0 && hero_run_sentinel_put(words[1], 'h', (int32_t)pid) != 0) {
            kill(s, SIGKILL);
            return;
        }
    }
}

/* The watching thread: a read of the life line answers when the sentinel
 * ends, and the one that ended is replaced. A sentinel that cannot be started
 * is asked for again a tenth of a second on, so a full descriptor table does
 * not spin it. */
static void *hero_run_sentinel_watch(void *unused) {
    (void)unused;
    for (;;) {
        int fd = atomic_load(&hero_run_sentinel_life);
        if (fd >= 0) {
            char byte;
            ssize_t got = read(fd, &byte, 1);
            if (got < 0 && errno == EINTR) continue;
        } else {
            struct timespec wait;
            wait.tv_sec = 0;
            wait.tv_nsec = 100L * 1000L * 1000L;
            nanosleep(&wait, NULL);
        }
        pthread_mutex_lock(&hero_run_sentinel_lock);
        if (atomic_load(&hero_run_sentinel_life) == fd) hero_run_sentinel_restart_locked();
        pthread_mutex_unlock(&hero_run_sentinel_lock);
    }
    return NULL;
}

/* Under the lock, where no thread watches: whether the sentinel stands, its
 * own child reaped here when it has ended (defect 465's check before a launch). */
static int hero_run_sentinel_stands_locked(void) {
    if (hero_run_sentinel_pid <= 0 || atomic_load(&hero_run_sentinel_fd) < 0) return 0;
    pid_t seen = waitpid(hero_run_sentinel_pid, NULL, WNOHANG);
    if (seen == 0) return 1;
    hero_run_sentinel_pid = 0;
    return 0;
}

/* Before a launch: the first starts the sentinel and its watching thread, the
 * thread created with every signal blocked; with no thread, a sentinel gone is
 * replaced here. */
static void hero_run_sentinel_ready(void) {
    pthread_mutex_lock(&hero_run_sentinel_lock);
    if (hero_run_sentinel_watched) {
        pthread_mutex_unlock(&hero_run_sentinel_lock);
        return;
    }
    if (!hero_run_sentinel_stands_locked()) hero_run_sentinel_restart_locked();
    if (hero_run_sentinel_pid > 0) {
        sigset_t all;
        sigset_t before;
        sigfillset(&all);
        pthread_sigmask(SIG_SETMASK, &all, &before);
        pthread_attr_t attributes;
        pthread_t watcher;
        if (pthread_attr_init(&attributes) == 0) {
            pthread_attr_setdetachstate(&attributes, PTHREAD_CREATE_DETACHED);
            if (pthread_create(&watcher, &attributes, hero_run_sentinel_watch, NULL) == 0) {
                hero_run_sentinel_watched = 1;
            }
            pthread_attr_destroy(&attributes);
        }
        pthread_sigmask(SIG_SETMASK, &before, NULL);
    }
    pthread_mutex_unlock(&hero_run_sentinel_lock);
}

/* The runner's word, after a launch: a word the sentinel cannot take ends it,
 * and the watching thread replaces it and names the table, this child
 * included; with no thread, it is replaced here and the word said again. */
static void hero_run_sentinel_say(char op, int32_t pid) {
    pthread_mutex_lock(&hero_run_sentinel_lock);
    int fd = atomic_load(&hero_run_sentinel_fd);
    if (fd < 0 || hero_run_sentinel_put(fd, op, pid) != 0) {
        if (hero_run_sentinel_watched) {
            if (hero_run_sentinel_pid > 0) kill(hero_run_sentinel_pid, SIGKILL);
        } else {
            hero_run_sentinel_restart_locked();
            fd = atomic_load(&hero_run_sentinel_fd);
            if (fd >= 0) (void)hero_run_sentinel_put(fd, op, pid);
        }
    }
    pthread_mutex_unlock(&hero_run_sentinel_lock);
}

/* Out of the table and unnamed in one step under the lock, so a sentinel the
 * thread starts meanwhile is named only the children still in the table. */
static void hero_run_sentinel_let_go(int slot) {
    pthread_mutex_lock(&hero_run_sentinel_lock);
    int pid = atomic_load(&hero_run_live[slot]);
    atomic_store(&hero_run_live[slot], 0);
    int fd = atomic_load(&hero_run_sentinel_fd);
    if (pid > 0 && fd >= 0 && hero_run_sentinel_put(fd, 'f', (int32_t)pid) != 0 && hero_run_sentinel_pid > 0) {
        kill(hero_run_sentinel_pid, SIGKILL);
    }
    pthread_mutex_unlock(&hero_run_sentinel_lock);
}

/* The child's own word, after its fork and before it asks after its parent:
 * its copy of the write end, no lock, and a word it cannot write left to the
 * runner, which names it once its pid is in the table. */
static void hero_run_sentinel_child_hold(void) {
    int fd = atomic_load(&hero_run_sentinel_fd);
    if (fd >= 0) (void)hero_run_sentinel_put(fd, 'h', (int32_t)getpid());
}
#endif

/* A waiter about to reap: while the process is ending it waits for the handler
 * to end it instead, so no pid the handler may still hold is freed. */
static void hero_run_unless_ending(void) {
    if (atomic_load(&hero_run_ending) == 0) return;
    for (;;) pause();
}

/* The child half of the POSIX arm: redirect, exec, and if the exec fails say so
 * down the pipe before dying. Never returns. */
/* **THE CHILD ALWAYS GETS A GROUP, AND WHERE THERE IS A TERMINAL IT GETS THAT
 * TOO.**
 *
 * A group is what makes the whole tree killable, and it is the POSIX answer to
 * the job object on the Windows arm. It has one cost and it is not theoretical:
 * a program in a BACKGROUND process group that READS the controlling terminal
 * is stopped with SIGTTIN and never exits, so the caller waits out the whole
 * watchdog. Measured at panel 174 on Darwin and on Linux, same program, same
 * answer — `Stopped (tty input)`, signal 21.
 *
 * **The first repair made the group CONDITIONAL — no group where stdin was the
 * terminal — and the author refused it** (2026-09-22, in their words: *avoid
 * these compromises, make things more robust; if you have to handle it
 * differently, handle it differently and make it more robust*). They were
 * right: skipping the group leaves `heroes run` on a program that reads the
 * keyboard with exactly the orphan this file is about. It is a case left out
 * rather than solved.
 *
 * What solves it is what every shell has done for forty years: make the child's
 * group the FOREGROUND one while it runs, and take the terminal back
 * afterwards. Then no case is left out —
 *
 *   stdin is a file            no SIGTTIN is possible; group, nothing else
 *   stdin inherited, not a tty no SIGTTIN is possible; group, nothing else
 *   stdin IS the terminal
 *     and we hold it           group, and the child is handed the terminal
 *     and we do not            group; the child would have been background
 *                              today as well, so nothing changes for it
 *
 * That last row is what keeps this a fact about the VALUE rather than a premise
 * about the world (`.claude/rules/module-shape.md`): the question is whether
 * THIS process holds the terminal, never whether a terminal exists somewhere.
 *
 * -1 means there is nothing to hand over; otherwise it is the group that holds
 * the terminal now and must get it back. */
static pid_t hero_run_tty_holder(void) {
    if (!isatty(0)) return -1;

    pid_t mine = getpgrp();
    pid_t holder = tcgetpgrp(0);

    /* Only a process that HOLDS the terminal may hand it on. Taking it while
     * background would steal it from whoever has it. */
    if (mine == -1 || holder == -1 || holder != mine) return -1;
    return holder;
}

/* Hand the terminal to `group` — or take it back, when `group` is the holder
 * saved before the child started.
 *
 * **SIGTTOU IS IGNORED ACROSS THE CALL, AND THE SECOND CALL IS WHY.** By the
 * time the terminal is taken back, this process is itself in a background group
 * — the child's group holds it — and `tcsetpgrp` from a background process
 * raises SIGTTOU, whose default action would STOP this very process. A guard
 * against one program hanging must not hang the program running it. The
 * disposition is restored, so nothing a later program does inherits our
 * choice. */
static void hero_run_tty_give(pid_t group) {
    struct sigaction ignore;
    struct sigaction saved;
    memset(&ignore, 0, sizeof ignore);
    ignore.sa_handler = SIG_IGN;
    sigemptyset(&ignore.sa_mask);

    if (sigaction(SIGTTOU, &ignore, &saved) != 0) return;
    (void)tcsetpgrp(0, group);
    (void)sigaction(SIGTTOU, &saved, NULL);
}

/* **THE TERMINAL COMES BACK ON EVERY EXIT, AND NOT BECAUSE ANYBODY REMEMBERED
 * TO WRITE IT FIVE TIMES.**
 *
 * The POSIX arm below leaves through five returns — two `waitpid` failures, the
 * watchdog's 124, a child that never exec'd, and the ordinary answer — and a
 * `heroes run` that took any of them must not leave the author's shell without
 * its terminal. Five call sites is five chances to forget one, and the one
 * forgotten is the one nobody runs.
 *
 * So it is a destructor instead. `__attribute__((cleanup))` runs when the
 * variable leaves scope, early returns included; it is a GNU extension and
 * `-std=gnu11` is what this project names rather than inherits
 * (`.claude/rules/generated-c.md`). The Windows arm never reaches here. */
static void hero_run_tty_restore(pid_t *holder) {
    if (*holder == -1) return;
    atomic_store(&hero_run_tty_back, 0);
    hero_run_tty_give(*holder);
}

/* **A CHILD STOPPED AT THE TERMINAL STOPS THIS PROCESS WITH IT** (defect 436,
 * 2026-10-07), the job control a shell user expects. A child handed the
 * terminal is the program in front, so Ctrl-Z stops it and not this process,
 * which went on waiting for an exit that could not come while the shell waited
 * for this process: the terminal answered nobody. So where this process held
 * the terminal and handed it on (`holder`), a stop is waited for as well as an
 * exit, and on one the terminal is taken back where the child holds it and
 * this process stops itself with SIGTSTP, so the shell sees its job stopped
 * and has its prompt. `fg` continues this process in front: the terminal goes
 * to the child again and the child is continued with SIGCONT. `bg` continues
 * it in the background, holding no terminal, so the child is continued and
 * left in the background, where a read of the terminal stops it again and
 * this process with it, until a `fg`. With no terminal handed on, a stop is
 * not waited for, as before.
 *
 * Where SIGTSTP is ignored there is no job control to answer, and SIGSTOP
 * stops this process all the same; where this process is a group no shell
 * holds, an orphaned one, the kernel discards SIGTSTP, the call returns at
 * once, and the child is continued, which is what a session without job
 * control does with Ctrl-Z. */
static void hero_run_stopped(pid_t child, pid_t holder) {
    if (tcgetpgrp(0) == child) hero_run_tty_give(holder);

    struct sigaction now;
    int stop = SIGTSTP;
    if (sigaction(SIGTSTP, NULL, &now) == 0 && !(now.sa_flags & SA_SIGINFO) && now.sa_handler == SIG_IGN) {
        stop = SIGSTOP;
    }
    /* `raise` and not `kill(getpid(), …)`: the signal must stop THIS thread
     * before the call returns. Sent to the process, it was taken by another
     * of `heroes`'s threads on Linux arm64, and this one went on past the
     * stop, gave the terminal back to the child and continued it: `ps` read
     * `heroes` stopped and the program running in the background. */
    raise(stop);

    /* Continued. In front again, the terminal is the child's. */
    if (tcgetpgrp(0) == getpgrp()) hero_run_tty_give(child);
    kill(-child, SIGCONT);
}

/* Wait for the child, and sweep its group before its pid can be reused.
 *
 * **WNOWAIT IS THE WHOLE POINT.** `waitid` reports the exit without reaping, so
 * the child stays a zombie and its pid — which is also its GROUP id — is pinned
 * by the kernel. Reap first and `kill(-pgid)` afterwards and this runtime is
 * signalling a group number somebody else may already own, which is a
 * corruption class rather than a leak (design.md §1.12).
 *
 * `si_pid` is zeroed first because POSIX leaves it unspecified when WNOHANG
 * finds nothing; zero is then the documented way to tell "not yet" from "here
 * it is". */
static pid_t hero_run_reap(pid_t child, int slot, int *wait_status, int nohang,
                           pid_t holder) {
    siginfo_t seen;
    memset(&seen, 0, sizeof seen);
    int flags = WEXITED | WNOWAIT | (nohang ? WNOHANG : 0) | (holder != -1 ? WSTOPPED : 0);
    if (waitid(P_PID, (id_t)child, &seen, flags) != 0) return -1;
    if (seen.si_pid == 0) return 0;

    /* A stop is no exit (defect 436). WNOWAIT leaves its report standing, so
     * it is taken here, without waiting, and answered where the child held the
     * terminal; one already gone, the child continued by somebody else, is no
     * stop to answer. **Darwin reports a stop to WEXITED alone**, measured on
     * macOS 26 with WNOWAIT: `si_code` CLD_STOPPED, again at every call until
     * WSTOPPED takes it. Read as an exit, the sweep's SIGKILL ended the
     * stopped program and `heroes run` answered 137, at Ctrl-Z and at a
     * `kill -STOP` with no terminal alike; so it is taken with no terminal
     * too, and the wait goes on, as it does on Linux. */
    if (seen.si_code == CLD_STOPPED || seen.si_code == CLD_TRAPPED) {
        siginfo_t taken;
        memset(&taken, 0, sizeof taken);
        if (waitid(P_PID, (id_t)child, &taken, WSTOPPED | WNOHANG) == 0 && taken.si_pid != 0 && holder != -1) {
            hero_run_stopped(child, holder);
        }
        return 0;
    }

    /* Anything the child left behind dies here, on the ORDINARY exit as well as
     * on the timeout: the recorded holder was left by a compiler driver whose
     * parent had finished. */
    kill(-child, SIGKILL);

    /* Out of the table before it is reaped, and not reaped at all once this
     * process is ending (defect 425). */
    hero_run_let_go(slot);
    hero_run_unless_ending();
    return waitpid(child, wait_status, 0);
}

/* THE SEARCH'S LAST HALF, in the child (defect 2531): each path the parent
 * found (`hero_run_candidates`) tried by `execve`, which returns only where it
 * failed. The rule is `execvp`'s, in one form on every system. A path that
 * names nothing, or holds a folder that is not one, goes on to the next:
 * ENOENT, ENOTDIR, ELOOP, ENAMETOOLONG, and glibc's ESTALE, ENODEV and
 * ETIMEDOUT for a file system that did not answer. A file this user may not
 * run goes on too (XBD 8: the search runs *"until an executable file with
 * appropriate execution permissions is found"*), remembered where `stat`
 * finds a file there, so a program found nowhere is told ENOENT and one found
 * and refused EACCES, as Darwin's `execvP` tells them. A file that is no
 * program goes to the shell (ENOEXEC, `hero_run_shell_words`), whose own
 * answer is then the launch's; any other answer ends the search with itself.
 * Returns the reason the child tells its parent. `execve` and `stat` are on
 * POSIX's list; nothing here allocates or takes a lock.
 *
 * **AND WHICH FILE THE REASON IS ABOUT, WHERE ONE STOOD** (2026-12-04, lane
 * b41-dwarf): `*found` is the index of that path among the candidates, or -1.
 * An ENOENT where `stat` finds a file is no missing program: `execve` says it
 * of a file that is there and names what it needs to start as missing, a
 * script's interpreter or an ELF program's loader (POSIX's `execve`, ENOENT:
 * *"A component of path does not name an existing file"*, which the kernel
 * applies to the interpreter's path; measured on this Mac, a script of mode
 * 755 opening `#!/nonexistent/...`). The search goes on past it as `execvp`
 * does, so a program of that name further along still starts; where none
 * does, the first such file is the answer's, as the first refused one is for
 * EACCES, which outranks it as before. A dangling link is no file (`stat`
 * follows it). The parent names the file (`hero_run_found`).
 *
 * **AND SO IS EVERY OTHER REASON THE SEARCH PASSES OVER, WITH ITS OWN
 * NUMBER** (defect 3087): `execve` answers ENOTDIR for a script whose
 * interpreter's path runs through a file (`#!/etc/hosts/sh`), ELOOP for one
 * through links that loop, ENAMETOOLONG on Darwin for a name in it past
 * NAME_MAX, as it answers them of a candidate that names nothing (measured
 * here, 20, 62 and 63, and in the Linux arm64 image, 20 and 40; Linux's
 * execve(2) names *a script or ELF interpreter* under ENOENT and ENOTDIR,
 * which is what defect 3087 quotes). Where `stat` finds the
 * candidate, the reason is about what it needs to start, and the first such
 * file is kept with it; until then each was passed over silently and the
 * search answered ENOENT with no file, *not on this machine* to every reader. */
static int hero_run_exec(const HeroRunLaunch *launch, int *found) {
    char **block = launch->environment != NULL ? launch->environment : environ;
    int refused = -1;
    int stranded = -1;
    int stranded_why = ENOENT;
    *found = -1;
    for (int k = 0; launch->candidates[k] != NULL; k += 1) {
        char *at = launch->candidates[k];
        execve(at, launch->words, block);
        int failure = errno;
        struct stat seen;
        switch (failure) {
        case ENOEXEC:
            launch->shell[1] = at;
            execve(_PATH_BSHELL, launch->shell, block);
            *found = k;
            return errno;
        case EACCES:
            if (refused < 0 && stat(at, &seen) == 0) refused = k;
            break;
        case ENOENT:
        case ENOTDIR:
        case ELOOP:
        case ENAMETOOLONG:
        case ESTALE:
        case ENODEV:
        case ETIMEDOUT:
            if (stranded < 0 && stat(at, &seen) == 0) {
                stranded = k;
                stranded_why = failure;
            }
            break;
        default:
            if (stat(at, &seen) == 0) *found = k;
            return failure;
        }
    }
    if (refused >= 0) {
        *found = refused;
        return EACCES;
    }
    *found = stranded;
    return stranded >= 0 ? stranded_why : ENOENT;
}

static void hero_run_child(int report, int tty, const char *in_path,
                           const char *out_path, const char *err_path,
                           const sigset_t *before, pid_t parent,
                           const HeroRunLaunch *launch) {
#if defined(__linux__)
    /* **AND IT DIES WITH THIS PROCESS, SIGKILL INCLUDED** (defect 437,
     * 2026-10-07). A signal this process can catch reaches the child through
     * `hero_run_ended`; SIGKILL cannot be caught, and a `heroes` killed with
     * it left its program running with parent 1 (measured on Linux arm64: a
     * `sleep 30` run through `hero_run_go` outlived its runner's `kill -9`).
     * Linux sends a child the signal it asks for when the THREAD that forked
     * it ends, and that thread waits here in `hero_run_go` until the child is
     * reaped, so its end is this process's. Asked before exec, which keeps the
     * request (a set-user-ID program's exec clears it); and the parent asked
     * for again after it, because a parent that died first left nobody whose
     * end could send it, so the child ends itself the same way. A refusal
     * leaves the child unguarded rather than not run, as the Windows arm
     * treats its job. Every child this runtime starts asks the same, so a
     * chain of them, a `heroes` running a `heroes` running a program, ends
     * link by link; what a program starts by other means is its own. */
    (void)prctl(PR_SET_PDEATHSIG, SIGKILL);
    if (getppid() != parent) raise(SIGKILL);
#elif defined(__APPLE__)
    /* The same end on Darwin through the sentinel (defect 465): the child
     * names itself in its own group BEFORE it asks after its parent, holding
     * its copy of the write end until exec, so a runner gone already is seen
     * here and one that goes later leaves the sentinel holding this name. */
    setpgid(0, 0);
    hero_run_sentinel_child_hold();
    if (getppid() != parent) raise(SIGKILL);
#else
    (void)parent;
#endif

    /* Between fork and exec is the only place this can go. The parent cannot
     * know the pid soon enough to win the race against the child's own first
     * spawn, so both sides set it and whichever runs first wins — the
     * documented way to close it. */
    setpgid(0, 0);

    /* The dispositions this process caught given back, and the mask the
     * launch held, before anything here can block (defect 425). */
    hero_run_child_signals(before);

    /* The ceiling `hero_run_limit_writes` asked for, on this child alone, read
     * by the parent (`hero_run_go`): the soft limit only, so the hard one the
     * parent had is left as it was, and SIGXFSZ ignored, which exec keeps, so
     * a write past it answers EFBIG rather than killing the child. The one
     * call here POSIX does not list, the section's opening says why. */
    if (launch->ceiling) {
        struct sigaction ignore;
        memset(&ignore, 0, sizeof ignore);
        ignore.sa_handler = SIG_IGN;
        sigemptyset(&ignore.sa_mask);
        if (sigaction(SIGXFSZ, &ignore, NULL) != 0 || setrlimit(RLIMIT_FSIZE, &launch->most) != 0) {
            hero_run_say_failed(report, HERO_RUN_FAILED_START, -1);
            _exit(126);
        }
    }

    /* And the same race for the terminal: the child may reach its first read
     * before the parent's `tcsetpgrp` lands. */
    if (tty) hero_run_tty_give(getpid());

    /* An empty path leaves the stream alone, so the child reads and writes
     * whatever this process was reading and writing.
     *
     * STDIN JOINED THE OTHER TWO ON 2026-09-04, and the reason it was missing
     * says something about how a harness grows: the two streams a golden
     * DIFFS were plumbed first, and nothing had ever needed to feed a program.
     * The corpus has no program that reads its input, every other language's
     * example suite has one (Wren spells it `// stdin:`), and the price was
     * measured before it was paid — one handle here and one on the Windows
     * arm, which is exactly the gate the scheduling item set. */
    if (!hero_run_inherits(in_path)) {
        int in = open(in_path, O_RDONLY);
        if (in < 0) {
            hero_run_say_failed(report, HERO_RUN_FAILED_STREAM + 0, -1);
            _exit(126);
        }
        dup2(in, 0);
        if (in > 2) close(in);
    }
    if (!hero_run_inherits(out_path)) {
        int out = open(out_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (out < 0) {
            hero_run_say_failed(report, HERO_RUN_FAILED_STREAM + 1, -1);
            _exit(126);
        }
        dup2(out, 1);
        if (out > 2) close(out);
    }
    if (!hero_run_inherits(err_path)) {
        int err = open(err_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (err < 0) {
            hero_run_say_failed(report, HERO_RUN_FAILED_STREAM + 2, -1);
            _exit(126);
        }
        dup2(err, 2);
        if (err > 2) close(err);
    }

    /* THE FOLDER LAST, after every path the launch opens (panel 248's R3):
     * the folder this process opened before the fork, entered by `fchdir`,
     * which POSIX lists as async-signal-safe, so nothing between the fork and
     * the `exec` takes a lock; the descriptor is close-on-exec. A refusal
     * here (Linux's `O_PATH` asked no leave to enter) is the folder's, told
     * as the parent's own refusal would be. */
    if (launch->folder >= 0 && fchdir(launch->folder) != 0) {
        hero_run_say_failed(report, HERO_RUN_FAILED_FOLDER, -1);
        _exit(126);
    }

    /* The program, found through THIS process's `PATH` (panel 242's R6) by
     * the paths the parent built, into the child's block or this process's
     * own (`hero_run_exec`), and the file its answer is about where one
     * stood. */
    int found = -1;
    errno = hero_run_exec(launch, &found);

    /* Only reachable when the exec failed. The pipe is close-on-exec, so the
     * parent seeing bytes here means "never started" and seeing none means the
     * program ran — which is the distinction `system()` cannot make. */
    hero_run_say_failed(report, HERO_RUN_FAILED_START, found);
    _exit(127);
}
#endif

/* **THE WATCHDOG LIVES HERE, and it used to be a program called `timeout`.**
 *
 * A program that never returns burns a whole unattended run rather than one
 * case — measured 2026-08-14, when an `examples/sdl/` binding opened a MODAL
 * DIALOG on a machine with no SDL3 and two processes sat at 0% CPU for ninety
 * minutes waiting for a click nobody could give them.
 *
 * The harness used to buy that protection by prefixing every invocation with
 * coreutils' `timeout 120`. Windows ships a `TIMEOUT.EXE` that PAUSES for N
 * seconds and launches nothing, so on that platform the prefix broke 271 of
 * the net's checks (2026-08-31) — and once the probe was taught to reject it,
 * Windows had no watchdog at all. It showed within one run: two orphan
 * `heroes.exe` and a `clang.exe` held `build/harness/stdout` open, and Windows
 * will not let anybody delete a file a handle still holds, so the NEXT run
 * could not even clear its build directory.
 *
 * So the limit stops being an external program with two meanings and becomes
 * what this milestone made everything else: a runtime call. `WaitForSingleObject`
 * already takes a deadline on Windows, and POSIX gets one by waiting in small
 * steps instead of forever. Both answer **124** on a kill, which is coreutils'
 * own code — chosen so the callers that used to read `timeout`'s answer read the
 * same number here.
 *
 * Zero means no limit, which is the default and what every existing caller
 * gets. */
static HERO_THREAD_LOCAL(int64_t, hero_run_limit_seconds);

void hero_run_limit(int64_t seconds) {
    hero_run_limit_seconds = seconds > 0 ? seconds : 0;
}

/* **THE LIMIT IN MILLISECONDS, ONE CONVERSION FOR BOTH ARMS** (defect 2512,
 * 2026-11-13): 0 for none, and a limit past what milliseconds can count is
 * the furthest one they can, never a product that overflows. Until then the
 * POSIX arm multiplied in place, undefined past 2^63 / 1000 seconds (repaired
 * with defect 2503), and the Windows arm cut the product to a `DWORD`, so
 * 536,870,912 s, 125 times 2^32 ms, waited 0 ms, and 4,294,968 s waited
 * 704. */
static int64_t hero_run_limit_ms(int64_t seconds) {
    int64_t ms = 0;
    if (seconds <= 0) return 0;
    if (__builtin_mul_overflow(seconds, (int64_t)1000, &ms)) return INT64_MAX;
    return ms;
}

/* **A CEILING ON WHAT THE NEXT CHILD MAY WRITE**, for the one case in the net
 * that must make a write fail half-way (defect 136). That case holds that a
 * verb rewriting the author's file and unable to finish leaves the file as it
 * was, and the failure it must make is the defect's own: a disk that fills while
 * the new text is written. A full disk cannot be asked for in a test (the
 * reproduction used a 2 MB disk image), so the kernel is asked for the nearest
 * thing: RLIMIT_FSIZE, with SIGXFSZ ignored, makes a write past `bytes` fail
 * with EFBIG as a full disk fails with ENOSPC, on the child alone, set between
 * fork and exec. The next `hero_run_go` takes it and clears it, so it never
 * reaches a second child. Windows keeps no ceiling on the size a process may
 * write, so there the answer is 0 and the case says it did not run. */
#if !defined(_WIN32)
static HERO_THREAD_LOCAL(int64_t, hero_run_write_limit);
#endif

int64_t hero_run_limit_writes(int64_t bytes) {
#if defined(_WIN32)
    (void)bytes;
    return 0;
#else
    hero_run_write_limit = bytes > 0 ? bytes : 0;
    return 1;
#endif
}

/* The bound on a folder, staged for the next child (`hero_run_watched`, above),
 * the later of two its own; `bytes` of 0 or less clears it. An empty folder and
 * a NUL in it are panics, as the child's own folder's are. Unlike the ceiling
 * on one file, every system holds a child to it. */
void hero_run_limit_folder(HeroStr folder, int64_t bytes) {
    size_t n = (size_t)hero_str_len(folder);
    if (n == 0) {
        hero_panic("a folder a child may fill only so far is empty, which names no folder");
    }
    if (strlen(folder.ptr) != n) {
        hero_panic("a folder a child may fill only so far contains a NUL byte");
    }
    hero_run_drop_watch(&hero_run_watched);
    if (bytes <= 0) return;
    char *copy = hero_alloc(n + 1);
    memcpy(copy, folder.ptr, n);
    copy[n] = '\0';
    hero_run_watched.folder = copy;
    hero_run_watched.most = bytes;
    atomic_fetch_add(&hero_run_folders_held, 1);
}

/* A number no other call in this process will answer, for a caller that needs
 * a FILE NAME nothing else will reuse.
 *
 * **It is here because the language has no mutable global** (spec § 2: *"There
 * are no mutable globals"*), so a Heroes caller cannot keep a counter of its
 * own; and it is `_Atomic` rather than `_Thread_local` because two threads
 * sharing one directory must not both be handed 1. `alloc.c`'s live-block
 * counters are the precedent (panel 174, route B). */
static _Atomic int64_t hero_run_serial_next = 0;

int64_t hero_run_serial(void) {
    return ++hero_run_serial_next;
}

/* WHY A CLANG THIS PROCESS NEEDED AN ANSWER OF DID NOT START
 * (`hero_compiler.h`, defect 3545, 2026-12-27), kept for the process. The
 * compiler asks clang many questions of one program, and the askers of most read
 * a clang that did not start as one that refused nothing, so a program no check
 * had passed was written and told as right. After such a start nothing that rests
 * on answers may be written, so that is asked where files are written
 * (`compiler/cli/publish.hero`, `compiler/cli/link.hero`), once, whatever each
 * asker makes of its own silence.
 *
 * Here for the reason the serial above is, and one value of the process rather
 * than of a thread, since the thread that writes need not be the one that asked.
 * **The first reason stands**, the one that began the rest: a copy is made whole
 * and then put in the one empty place, so no thread reads half of one, and a
 * second is given back. The one kept is never freed: it is the process's own, as
 * long as it lives, so neither the blocks' count nor the scratch's holds it. */
typedef struct hero_run_reason {
    int64_t length;
    char said[];
} hero_run_reason;

static _Atomic(hero_run_reason *) hero_run_unasked_first = NULL;

HeroStr hero_run_unasked(HeroStr why) {
    int64_t length = hero_str_len(why);
    if (length > 0 && atomic_load(&hero_run_unasked_first) == NULL) {
        hero_run_reason *copy = hero_malloc_raw(sizeof *copy + (size_t)length);
        copy->length = length;
        memcpy(copy->said, why.ptr, (size_t)length);
        hero_run_reason *none = NULL;
        if (!atomic_compare_exchange_strong(&hero_run_unasked_first, &none, copy)) hero_free_raw(copy);
    }
    const hero_run_reason *first = atomic_load(&hero_run_unasked_first);
    if (first == NULL) return hero_str_from_bytes("", 0);
    return hero_str_from_bytes(first->said, first->length);
}

/* The operating system's reason for the last refusal to start a child, held
 * until the next `hero_run_go` clears it. `hero_os.h` carries what it is for;
 * what it is NOT is a second status: 0 here means either that the child started
 * or that the failure was this runtime's own, and `*status` is what separates
 * those two. Thread-local for the same reason the limit is. */
static HERO_THREAD_LOCAL(int64_t, hero_run_why_code);

int64_t hero_run_why(void) {
    return hero_run_why_code;
}

/* WHAT ENDED THE LAST CHILD WHEN IT DID NOT END ITSELF (defect 170,
 * 2026-10-03). `hero_run_go` answers a child a signal killed as 128 plus the
 * signal, which a child may also exit with of its own accord; this says which
 * it was, POSIX's own number, so a caller can tell a C compiler that died from
 * one that refused. Debian clang 22.1.8 killed on its own stack by 10,000
 * nested variants wrote nothing at all, measured on Linux arm64. Windows has
 * no signals: a child that crashed exits with its exception's code, in
 * NTSTATUS's error range (0xC0000000 and above), and that code is the answer
 * there, unrun on the box. 0 where the child exited by itself or the watchdog
 * ended it; cleared by every `hero_run_go`. Thread-local, as the why is. */
static HERO_THREAD_LOCAL(int64_t, hero_run_signal_code);

int64_t hero_run_signal(void) {
    return hero_run_signal_code;
}

/* WHICH STREAM THE LAST LAUNCH COULD NOT OPEN (defect 2858, 2026-12-03): 0 its
 * input, 1 its output, 2 its errors, where `hero_run_go` answered
 * HERO_OS_NO_STREAM, the file being the path it was handed for that stream and
 * `hero_run_why` the system's refusal of it; -1 otherwise. Cleared by every
 * `hero_run_go`, thread-local as the why is. */
static HERO_THREAD_LOCAL_FROM(int64_t, hero_run_stream_code, -1);

int64_t hero_run_stream(void) {
    return hero_run_stream_code;
}

/* **A LINE THE SYSTEM REFUSES FOR ITS LENGTH IS TOLD, AND WITH THE SYSTEM'S
 * LIMIT** (defect 3267, 2026-12-12). Each launch measures the line it hands
 * the system, kept until the next on this thread as the why is: on POSIX its
 * words and its variables, their bytes and the longest of them, each with its
 * zero (`hero_launch_measure`); on Windows its words and the characters of
 * the line `CreateProcessW` is handed, the NUL among them. POSIX's `execve`
 * answers E2BIG for a line past its limit, which comes back as a start that
 * failed (HERO_OS_NOT_FOUND, `hero_run_why` E2BIG). Microsoft's page names
 * Windows' limit and no answer for a line past it, so the launch refuses such
 * a line itself, before the system is asked, its reason the runtime's own
 * (defect 346): ERROR_FILENAME_EXCED_RANGE, *the filename or extension is too
 * long*, negated, under HERO_OS_NOT_FOUND as POSIX's is. */
/* The longest line this system starts a program with: on POSIX the bytes of
 * its words and its environment together, a pointer counted with each
 * (`hero_launch_most`), -1 where the system tells none; on Windows the
 * characters of its one command line, the closing NUL among them. */
int64_t hero_run_line_limit(void) {
#if defined(_WIN32)
    return HERO_RUN_WIN_LINE_MOST;
#else
    return hero_launch_most();
#endif
}

/* Where `why` is this system's refusal of the last launch's line for its
 * length, the clause that says so, the system's limit and the line's measure
 * named; "" for any other reason. A caller reads it as it reads `why`, before
 * this thread's next launch.
 *
 * **THE MEASURE TOLD IS THE ONE THE LIMIT IS HELD AGAINST** (defect 3405,
 * 2026-12-23): on POSIX `hero_launch_counted`'s, the pointers in it, so a
 * line refused for its length is told a count past the limit beside it.
 * Until then the words' bytes alone were told, and a line of 209,708 bytes
 * was refused against a limit of 1,048,576. Three reasons are E2BIG, and the
 * numbers say which: the count is past the limit; one word or variable is
 * past the 32 pages Linux gives any one; or neither, and what the system
 * adds to the line itself, an interpreter's words, took it past. */
HeroStr hero_run_line_refused(int64_t why) {
    char said[768];
    int wrote = 0;
#if defined(_WIN32)
    if (why != -(int64_t)ERROR_FILENAME_EXCED_RANGE) return hero_str_from_bytes("", 0);
    wrote = snprintf(said, sizeof said,
                     "Windows starts a program with one command line of at most %d characters, its closing NUL "
                     "among them (`CreateProcessW`), and this one, its %lld words quoted for the program to read "
                     "back, held %lld",
                     HERO_RUN_WIN_LINE_MOST, (long long)hero_run_line_words, (long long)hero_run_line_size);
#else
    if (why != (int64_t)E2BIG) return hero_str_from_bytes("", 0);
    long long words = (long long)hero_run_line.words;
    long long variables = (long long)hero_run_line.variables;
    long long longest = (long long)hero_run_line.longest;
    long long counted = (long long)hero_run_line_counted;
    long long most = (long long)hero_run_line_most;
    long long alone = (long long)hero_run_line_alone;
    bool past = most > 0 && counted > most;
    bool one = alone > 0 && longest > alone;
    if (one && !past) {
        wrote = snprintf(said, sizeof said,
                         "this system takes at most %lld bytes, 32 pages, in any one word or variable of a launch, "
                         "the zero that ends it among them, and the longest of this launch's %lld words and %lld "
                         "variables holds %lld (system error %d)",
                         alone, words, variables, longest, E2BIG);
    } else if (most > 0) {
        char also[192] = "";
        if (one) {
            snprintf(also, sizeof also,
                     ", the longest of them %lld where any one may hold at most %lld, 32 pages", longest, alone);
        } else if (!past) {
            snprintf(also, sizeof also,
                     ", within it until the system adds words of its own, a script's interpreter among them");
        }
        wrote = snprintf(said, sizeof said,
                         "this system starts a program with at most %lld bytes of words and variables (%s), "
                         "counting %s, and this launch's %lld words and %lld variables come to %lld%s "
                         "(system error %d)",
                         most, hero_launch_from(most), hero_launch_counts(), words, variables, counted, also,
                         E2BIG);
    } else {
        wrote = snprintf(said, sizeof said,
                         "this system refused the line for its length and tells this process no limit: its %lld "
                         "words and %lld variables come to %lld bytes, counting %s (system error %d)",
                         words, variables, counted, hero_launch_counts(), E2BIG);
    }
#endif
    if (wrote < 0) wrote = 0;
    if ((size_t)wrote >= sizeof said) wrote = (int)(sizeof said - 1);
    return hero_str_from_bytes(said, (int64_t)wrote);
}

/* Run the program with the words pushed so far, `hero_run_words[0]` included as
 * argv[0] by convention. Returns the exit code; `*status` is HERO_OS_OK when the
 * program ran at all, HERO_OS_NOT_FOUND when it could not be started,
 * HERO_OS_NO_FOLDER when its folder could not be entered, HERO_OS_NO_STREAM when
 * a stream's file could not be opened (`hero_run_stream` says which), and
 * HERO_OS_FAILED when this runtime could not try. A caller reads `*status`
 * first and the code second (panel 098 condition 3).
 *
 * The word list is left in place: `hero_run_reset` is the caller's to call, and
 * the leak gate says so at exit if it forgets. */
int64_t hero_run_go(const char *program, const char *in_path,
                    const char *out_path, const char *err_path,
                    int64_t *status) {
    /* Cleared on the way in, so a reader of `hero_run_why` after a successful
     * call sees 0 rather than the last refusal of an hour ago. */
    hero_run_why_code = 0;
    hero_run_signal_code = 0;
    hero_run_stream_code = -1;
    hero_run_outgrew_code = 0;
    HeroRunWatch watch __attribute__((cleanup(hero_run_drop_watch))) = hero_run_take_watch();
#if defined(_WIN32)
    hero_run_line_words = hero_run_count;
    hero_run_line_size = 0;
#else
    memset(&hero_run_line, 0, sizeof hero_run_line);
    hero_run_line_counted = 0;
    hero_run_line_most = 0;
    hero_run_line_alone = 0;
#endif
    hero_run_drop_found();

    /* A refusal of the runtime's own, before the system is asked, carries
     * its reason negated as `hero_fs_why`'s do (defect 346), so no caller
     * tells a run that did not start by a 0 (defect
     * d-lane-blocking-small2-1's class). */
    if (hero_run_count == 0) {
        hero_run_why_code = -(int64_t)HERO_WHY_ASKED;
        *status = HERO_OS_FAILED;
        return -1;
    }
    hero_run_words[hero_run_count] = NULL;

    /* **THE FIRST WORD IS THE PROGRAM, OR NOTHING RUNS ON ANY SYSTEM**
     * (2026-11-29, the CI's Windows leg at a1d66991d). The two arms below
     * start different things: POSIX starts `program` and hands the words as
     * its argv, Windows starts the command line's first word and reads no
     * `program` at all (`CreateProcessW` with no application name, below). A
     * launch whose first word is not its program therefore ran two programs
     * on two systems, and the compiler's own test of the runtime's paths was
     * one: its words opened with `-std=gnu11`, so Windows looked for a
     * program of that name and started none, while Darwin and Linux started
     * clang, gave it `-std=gnu11` as its own name, and compiled the runtime
     * without that word, green. Every launch this tree makes names its
     * program twice, as `program` and as its first word (read that day over
     * `compiler/`, `tests/harness/` and the `run` cases), so the two
     * disagreeing is the caller's mistake and stops it here, by name, on
     * every system, as a malformed word or variable does above. */
    if (strcmp(hero_run_words[0], program) != 0) {
        char said[640];
        snprintf(said, sizeof said,
                 "a program was started as `%.200s` with `%.200s` as its first word, which is the name it is "
                 "handed and the one Windows starts: push the program's own name first",
                 program, hero_run_words[0]);
        hero_panic(said);
    }

#if defined(_WIN32)
    /* Windows has no argv at the operating-system level: `CreateProcess` takes
     * one command-line STRING which the child's C runtime parses back. So the
     * quoting an argument list deletes on POSIX does not disappear here, it
     * changes algorithm and moves into C — see `hero_run_win_quote`. */
    HeroStr line = hero_run_win_command_line();

    /* **WIDE, THE LINE AND THE BLOCK** (panel 242's R6, its second choice):
     * `CreateProcessW`, so the child's block can be the UTF-16 this process's
     * own holds. The line is the same UTF-8 the ANSI call read in this
     * process's code page, which is UTF-8 (`parts/codepage.c`), so a word
     * reaches the child as it did; a line that is not text fails the launch
     * rather than reaching the child as other characters. Built first, so a
     * failure here has no handle to close. */
    wchar_t *wide_line = hero_win_wide(line.ptr, NULL);
    hero_str_decref(line);
    if (wide_line == NULL) {
        hero_run_why_code = (int64_t)GetLastError();
        *status = HERO_OS_FAILED;
        return -1;
    }
    /* A line past the characters `CreateProcessW` takes is refused here, by
     * the runtime, with the system's limit (defect 3267; the measure's
     * comment, above `hero_run_line_limit`, says why here). */
    hero_run_line_size = (int64_t)wcslen(wide_line) + 1;
    if (hero_run_line_size > HERO_RUN_WIN_LINE_MOST) {
        hero_run_why_code = -(int64_t)ERROR_FILENAME_EXCED_RANGE;
        hero_release(wide_line);
        *status = HERO_OS_NOT_FOUND;
        return -1;
    }
    DWORD block_failed = 0;
    wchar_t *env_block = hero_run_win_environment(&block_failed);
    if (block_failed != 0) {
        hero_run_why_code = (int64_t)block_failed;
        hero_release(wide_line);
        *status = HERO_OS_FAILED;
        return -1;
    }
    wchar_t *folder_wide = NULL;
    if (hero_run_folder != NULL) {
        DWORD folder_why = 0;
        int64_t folder_status = HERO_OS_OK;
        folder_wide = hero_run_win_folder(hero_run_folder, &folder_why, &folder_status);
        if (folder_wide == NULL) {
            hero_run_why_code = (int64_t)folder_why;
            hero_release(wide_line);
            if (env_block != NULL) hero_release(env_block);
            *status = folder_status;
            return -1;
        }
    }
    SECURITY_ATTRIBUTES inherit;
    inherit.nLength = sizeof inherit;
    inherit.lpSecurityDescriptor = NULL;
    inherit.bInheritHandle = TRUE;

    /* **THE STREAMS IN POSIX'S ORDER, ITS INPUT, ITS OUTPUT, ITS ERRORS, AND THE
     * FIRST FILE REFUSED IS NAMED** (defect 2858, 2026-12-03): a file the
     * launch was handed and could not open answers HERO_OS_NO_STREAM and
     * `hero_run_stream` its number, as the POSIX child's stage does; a std
     * handle this process cannot give stays this runtime's own failure,
     * HERO_OS_FAILED. Until then the two writers were opened together and
     * either refusal answered HERO_OS_FAILED, the input after them. Unrun on
     * the box; compiled by `zig cc` 0.15.2 for both Windows targets. */
    HANDLE in = INVALID_HANDLE_VALUE;
    HANDLE nul_in = INVALID_HANDLE_VALUE;
    HANDLE file_in = INVALID_HANDLE_VALUE;

    /* A named path is a file the child reads; an empty one is the inherited
     * handle, and the paragraph below is why inheriting needs a probe. */
    if (!hero_run_inherits(in_path)) {
        file_in = hero_named_opened(in_path, GENERIC_READ, FILE_SHARE_READ, &inherit, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL);
        if (file_in == INVALID_HANDLE_VALUE) {
            hero_run_why_code = (int64_t)GetLastError();
            hero_run_stream_code = 0;
            hero_release(wide_line);
            if (env_block != NULL) hero_release(env_block);
            if (folder_wide != NULL) hero_release(folder_wide);
            *status = HERO_OS_NO_STREAM;
            return -1;
        }
        in = file_in;
    }

    /* **`FILE_SHARE_DELETE` and NOT `FILE_SHARE_WRITE`, and the difference is
     * the whole of panel 174.**
     *
     * DELETE lets a directory holding one of these files be removed while a
     * descendant still holds it: without it `hero_dir_remove_tree` fails,
     * `tests/harness/main.hero` exits 2 after printing a green line, and that
     * is the failure `tests/harness/shell.hero` recorded in August. Measured at
     * the sitting: `RemoveDirectory` refused, error 145.
     *
     * WRITE is vetoed. It would let the reopen succeed under a live writer, so
     * `CREATE_ALWAYS` truncates while an orphan keeps its own file offset and
     * that orphan's later bytes land in the capture a DIFFERENT case is judged
     * on — measured at 150 bytes where 17 were owed, on Windows, Darwin and
     * Linux alike. A loud `ERROR_SHARING_VIOLATION` traded for a silent wrong
     * answer, which design.md §1.12 refuses. */
    HANDLE out = hero_run_inherits(out_path)
        ? GetStdHandle(STD_OUTPUT_HANDLE)
        : hero_named_opened(out_path, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_DELETE, &inherit, CREATE_ALWAYS,
                            FILE_ATTRIBUTE_NORMAL);
    HANDLE err = INVALID_HANDLE_VALUE;
    if (out != INVALID_HANDLE_VALUE) {
        err = hero_run_inherits(err_path)
            ? GetStdHandle(STD_ERROR_HANDLE)
            : hero_named_opened(err_path, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_DELETE, &inherit, CREATE_ALWAYS,
                                FILE_ATTRIBUTE_NORMAL);
    }
    if (out == INVALID_HANDLE_VALUE || err == INVALID_HANDLE_VALUE) {
        /* Asked BEFORE the CloseHandle calls below, which would overwrite it. */
        hero_run_why_code = (int64_t)GetLastError();
        bool named = out == INVALID_HANDLE_VALUE ? !hero_run_inherits(out_path) : !hero_run_inherits(err_path);
        if (named) hero_run_stream_code = out == INVALID_HANDLE_VALUE ? 1 : 2;
        if (out != INVALID_HANDLE_VALUE && !hero_run_inherits(out_path)) CloseHandle(out);
        if (file_in != INVALID_HANDLE_VALUE) CloseHandle(file_in);
        hero_release(wide_line);
        if (env_block != NULL) hero_release(env_block);
        if (folder_wide != NULL) hero_release(folder_wide);
        *status = named ? HERO_OS_NO_STREAM : HERO_OS_FAILED;
        return -1;
    }

    /* **A std handle can be DEAD, and inheriting a dead one kills the launch.**
     * A detached compiler — `nohup` on a build server, an ssh session that
     * ended, a CI daemon — keeps the VALUE GetStdHandle answers while the
     * console behind it is gone, and CreateProcess refuses to inherit it:
     * the child never starts, the error file stays empty, and the caller
     * reports "the runtime did not compile" with nothing to read. Measured
     * 2026-08-31 on the Windows VPS: the same net run works in a live ssh
     * session and dies at the FIRST clang the moment the session that
     * spawned it is gone. GetFileType is the probe — a live handle has a
     * type, a dead one answers UNKNOWN with an error — and the stand-in is
     * NUL, which is what a detached process's stdin honestly is. */
    SetLastError(0);
    if (file_in == INVALID_HANDLE_VALUE) {
        in = GetStdHandle(STD_INPUT_HANDLE);
    }
    if (file_in == INVALID_HANDLE_VALUE &&
        (in == NULL || in == INVALID_HANDLE_VALUE ||
         (GetFileType(in) == FILE_TYPE_UNKNOWN && GetLastError() != 0))) {
        nul_in = hero_named_opened("NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &inherit, OPEN_EXISTING, 0);
        in = nul_in;
    }

    STARTUPINFOW startup;
    memset(&startup, 0, sizeof startup);
    startup.cb = sizeof startup;
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = in;
    startup.hStdOutput = out;
    startup.hStdError = err;

    PROCESS_INFORMATION child;
    memset(&child, 0, sizeof child);

    /* **`NULL` for the application name, and the program is the command
     * line's first word instead.** Passing it as `lpApplicationName` makes
     * Windows look for that exact path: no PATH search and no `.exe` appended,
     * so `clang` is not found on a machine that has `clang.exe` on its PATH —
     * which is precisely how the first Windows run of this file failed, with
     * `heroes doctor` reporting no C toolchain on a runner that ships one.
     * With NULL, the documented search runs: the working directory, the
     * system directories, then PATH, with the executable extensions applied.
     *
     * `hero_run_win_command_line` already puts the program first, because
     * argv[0] is a pushed word like every other. */

    /* **THE CHILD IS PUT IN A JOB, AND THE JOB IS WHAT DIES.**
     *
     * `TerminateProcess` kills one process and not its descendants — measured
     * on the author's Windows box at panel 174, where a terminated middle
     * process left its own child STILL_ACTIVE with the heartbeat still growing,
     * and the next `CreateFileA` on the redirect path answered
     * ERROR_SHARING_VIOLATION. That is defect 074's signature end to end, and
     * `tests/harness/shell.hero` had recorded the holder a month before
     * anybody measured it: a `clang.exe` under a `heroes.exe`.
     *
     * A job object closes it, because a process created by a process in a job
     * joins that job by default: the grandchild was measured inside ours
     * without ever being named. `JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE` then makes
     * the last handle's close a kill, so no path out of this function can leave
     * the tree running.
     *
     * `CREATE_SUSPENDED` is not decoration. Assigning after the child is
     * running leaves a window in which it can spawn a grandchild OUTSIDE the
     * job, and the grandchild is the holder.
     *
     * A failure to make the job is not a failure to run the program: the job is
     * a guard, so `job == NULL` falls back to exactly what this function did
     * before. */
    HANDLE job = CreateJobObjectA(NULL, NULL);
    if (job != NULL) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits;
        memset(&limits, 0, sizeof limits);
        limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if (!SetInformationJobObject(job, JobObjectExtendedLimitInformation,
                                     &limits, sizeof limits)) {
            CloseHandle(job);
            job = NULL;
        }
    }

    /* The program is found as before, by the search `CreateProcessW` makes
     * with no application name, which R6's first choice wants through THIS
     * process's `PATH`. Microsoft's page names *"the directories that are
     * listed in the PATH environment variable"* and not whose (read
     * 2026-11-10); the ffi-pragmatist read it as this process's, since the
     * search runs before the child exists, and that is an inference until the
     * CI's Windows leg runs `run/a-child-is-found-through-the-parents-path`,
     * unrun on the box the day this was written. A NULL block gives the child
     * this process's own, exactly as before the door. The line is writable, as
     * the wide call may write it. The folder is `hero_run_win_folder`'s whole
     * one, NULL for this process's own; the program and its search are read
     * in this process's folder whichever it is (panel 248's R3, measured on
     * the box). */
    /* The child's own three streams alone, as inheritable copies in a list
     * (`hero_run_win_streams_only`, defect 3157); as before where the list
     * cannot be made. */
    HANDLE given[3] = {NULL, NULL, NULL};
    HeroRunWinRoom room;
    LPPROC_THREAD_ATTRIBUTE_LIST attributes = hero_run_win_streams_only(&startup, given, &room);
    STARTUPINFOEXW listed;
    memset(&listed, 0, sizeof listed);
    listed.StartupInfo = startup;
    listed.StartupInfo.cb = sizeof listed;
    listed.lpAttributeList = attributes;
    listed.StartupInfo.hStdInput = given[0];
    listed.StartupInfo.hStdOutput = given[1];
    listed.StartupInfo.hStdError = given[2];
    /* Named beside its line where it is a path no line finds, one past 259
     * units (`hero_path_program`, parts/reach.c; defect 3518). */
    wchar_t *typed = hero_win_wide(program, NULL);
    wchar_t *named_program = typed == NULL ? NULL : hero_path_program(typed);
    if (typed != NULL) hero_release(typed);
    BOOL started = CreateProcessW(named_program, wide_line, NULL, NULL, TRUE,
                                  (job != NULL ? CREATE_SUSPENDED : 0) |
                                      (env_block != NULL ? CREATE_UNICODE_ENVIRONMENT : 0) |
                                      (attributes != NULL ? EXTENDED_STARTUPINFO_PRESENT : 0),
                                  env_block, folder_wide, attributes != NULL ? &listed.StartupInfo : &startup,
                                  &child);
    /* **Read on the very next line, because every call below resets it.**
     * `CloseHandle` succeeding sets the thread's last error to 0 on some
     * Windows versions, so a `GetLastError` after the cleanup answers about the
     * cleanup. This is the number the caller wants and the only place it is
     * still true. */
    if (!started) hero_run_why_code = (int64_t)GetLastError();
    hero_layer_free(named_program);
    hero_run_win_streams_free(attributes, given);
    /* A folder removed between the question above and the launch is still
     * the folder's refusal: `CreateProcessW` answers ERROR_DIRECTORY for it. */
    bool folder_refused = !started && folder_wide != NULL && hero_run_why_code == (int64_t)ERROR_DIRECTORY;
    hero_release(wide_line);
    if (env_block != NULL) hero_release(env_block);
    if (folder_wide != NULL) hero_release(folder_wide);
    if (started && job != NULL) {
        /* If the assignment is refused the child is still suspended, so it is
         * resumed unguarded rather than left frozen for ever. */
        if (!AssignProcessToJobObject(job, child.hProcess)) {
            CloseHandle(job);
            job = NULL;
        }

        /* **AND IF THE RESUME ITSELF FAILS THE CHILD IS KILLED, not waited
         * for.** A thread that never resumes never exits, so the wait below
         * would hang this process and the 120 s limit would only shorten it. A
         * launch we cannot complete is a launch that did not happen, and the
         * caller is told so in the one vocabulary it has. */
        if (ResumeThread(child.hThread) == (DWORD)-1) {
            hero_run_why_code = (int64_t)GetLastError();

            if (job != NULL) {
                TerminateJobObject(job, 1);
                CloseHandle(job);
                /* NULLed, because the `!started` line below closes it again
                 * otherwise — a double CloseHandle, which is the one thing a
                 * guard against a hang must not introduce. */
                job = NULL;
            } else {
                TerminateProcess(child.hProcess, 1);
            }
            CloseHandle(child.hProcess);
            CloseHandle(child.hThread);
            started = FALSE;
        }
    }

    if (!started && job != NULL) CloseHandle(job);
    if (!hero_run_inherits(out_path)) CloseHandle(out);
    if (!hero_run_inherits(err_path)) CloseHandle(err);
    if (nul_in != INVALID_HANDLE_VALUE) CloseHandle(nul_in);
    if (file_in != INVALID_HANDLE_VALUE) CloseHandle(file_in);
    if (!started) {
        *status = folder_refused ? HERO_OS_NO_FOLDER : HERO_OS_NOT_FOUND;
        return -1;
    }

    DWORD waited = hero_run_win_wait(child.hProcess, hero_run_limit_ms(hero_run_limit_seconds), &watch);
    if (waited == WAIT_TIMEOUT) {
        /* 124 is what the caller is told, whatever the kill reports: the child
         * is gone by our hand, so its own code would be a fiction. */
        if (job != NULL) TerminateJobObject(job, 124);
        else TerminateProcess(child.hProcess, 124);
        WaitForSingleObject(child.hProcess, 5000);
        if (job != NULL) CloseHandle(job);
        CloseHandle(child.hProcess);
        CloseHandle(child.hThread);
        *status = HERO_OS_OK;
        return 124;
    }
    DWORD code = 0;
    GetExitCodeProcess(child.hProcess, &code);
    if (code >= 0xC0000000u) hero_run_signal_code = (int64_t)code;

    /* **THE SWEEP RUNS ON THE ORDINARY EXIT TOO, and that is the point.** The
     * recorded holder was left by a `heroes.exe` that FINISHED; no watchdog was
     * involved, and the timestamps of the failing CI run exclude one — the
     * whole 136-case `run` suite took 65 s against a 120 s limit. A
     * `hero_run_go` call means "run this and give me its exit code", so a
     * descendant outliving the call is the defect rather than a feature. */
    if (job != NULL) {
        TerminateJobObject(job, 0);
        CloseHandle(job);
    }
    CloseHandle(child.hProcess);
    CloseHandle(child.hThread);
    *status = HERO_OS_OK;
    /* Read once more, so the answer is the folder's and never a matter of
     * which reading met the child's end. */
    if (hero_run_has_outgrown(&watch)) return 124;
    return (int64_t)code;
#else
    /* This child's alone, and never a second one's. */
    int64_t write_limit = hero_run_write_limit;
    hero_run_write_limit = 0;

    int report[2];
    if (pipe(report) != 0) {
        hero_run_why_code = (int64_t)errno;
        *status = HERO_OS_FAILED;
        return -1;
    }
    if (fcntl(report[1], F_SETFD, FD_CLOEXEC) != 0) {
        /* Before the closes, which are free to set `errno` themselves. */
        hero_run_why_code = (int64_t)errno;
        close(report[0]);
        close(report[1]);
        *status = HERO_OS_FAILED;
        return -1;
    }

    /* The child's environment, the paths its `execve` tries, the shell's
     * words, the write ceiling and the staged folder, all built here, before
     * the launch's window below and before the fork, and all given back on
     * every path out of this call (the launch's section says why the child
     * cannot build them). */
    HeroRunLaunch launch;
    launch.environment = hero_run_child_environment();
    hero_launch_measure(&hero_run_line, hero_run_words, launch.environment != NULL ? launch.environment : environ);
    launch.words = hero_run_words;
    launch.candidates = NULL;
    launch.shell = NULL;
    launch.program = NULL;
    launch.folder = -1;
    launch.ceiling = false;
    memset(&launch.most, 0, sizeof launch.most);

    /* The ceiling under this process's own hard limit, read here, where a
     * refusal is this runtime's and no child's (HERO_OS_FAILED). */
    if (write_limit > 0) {
        if (getrlimit(RLIMIT_FSIZE, &launch.most) != 0) {
            hero_run_why_code = (int64_t)errno;
            close(report[0]);
            close(report[1]);
            hero_run_give_back(&launch);
            *status = HERO_OS_FAILED;
            return -1;
        }
        rlim_t asked = (rlim_t)write_limit;
        bool lower = launch.most.rlim_max != RLIM_INFINITY && launch.most.rlim_max < asked;
        launch.most.rlim_cur = lower ? launch.most.rlim_max : asked;
        launch.ceiling = true;
    }

    /* A folder this process cannot open is the launch's refusal before any
     * child exists, as `CreateProcessW` refuses it, and its own answer:
     * HERO_OS_NO_FOLDER, never a missing program's HERO_OS_NOT_FOUND. */
    int64_t why = 0;
    int64_t prepared = hero_run_prepare(&launch, program, &why);
    if (prepared != HERO_OS_OK) {
        hero_run_why_code = why;
        close(report[0]);
        close(report[1]);
        hero_run_give_back(&launch);
        *status = prepared;
        return -1;
    }

    pid_t tty_holder __attribute__((cleanup(hero_run_tty_restore))) =
        hero_run_tty_holder();

    /* A signal ending this process reaches the child it is about to wait on
     * (defect 425): the four caught where they were at their default, and held
     * on this thread from the look at `hero_run_ending` until the child's pid
     * is in the table, so the handler finds it there or the launch never
     * happens. */
    hero_run_catch_endings();
#if defined(__APPLE__)
    hero_run_sentinel_ready();
#endif
    sigset_t endings;
    sigset_t before;
    hero_run_ending_set(&endings);
    pthread_sigmask(SIG_BLOCK, &endings, &before);
    atomic_fetch_add(&hero_run_launching, 1);
    if (atomic_load(&hero_run_ending) != 0) {
        atomic_fetch_sub(&hero_run_launching, 1);
        pthread_sigmask(SIG_SETMASK, &before, NULL);
        close(report[0]);
        close(report[1]);
        hero_run_give_back(&launch);
        /* This process is ending on a signal: the runtime's refusal. */
        hero_run_why_code = -(int64_t)EINTR;
        *status = HERO_OS_FAILED;
        return -1;
    }

    /* Asked before the fork, so the child compares its parent with this
     * process and not with whatever adopted it (defect 437). */
    pid_t parent = getpid();
    pid_t child = fork();
    if (child < 0) {
        hero_run_why_code = (int64_t)errno;
        atomic_fetch_sub(&hero_run_launching, 1);
        pthread_sigmask(SIG_SETMASK, &before, NULL);
        close(report[0]);
        close(report[1]);
        hero_run_give_back(&launch);
        *status = HERO_OS_FAILED;
        return -1;
    }
    if (child == 0) {
        close(report[0]);
        hero_run_child(report[1], tty_holder != -1, in_path, out_path, err_path, &before, parent, &launch);
    }

    /* The child holds its own copy of every piece from the fork on; the
     * paths it tries stay here until its report is read, which may name one
     * of them (`hero_run_exec`). */
    char **tried = launch.candidates;
    launch.candidates = NULL;
    hero_run_give_back(&launch);

    /* The other half of the race: EACCES here means the child has already
     * exec'd, having set it itself, which is the outcome we wanted. */
    setpgid(child, child);

    int slot = hero_run_hold(child);
    atomic_fetch_sub(&hero_run_launching, 1);
#if defined(__APPLE__)
    hero_run_sentinel_say(slot < 0 ? 'f' : 'h', (int32_t)child);
#endif
    if (slot < 0) {
        kill(-child, SIGKILL);
        while (waitpid(child, NULL, 0) < 0 && errno == EINTR) { }
        if (tried != NULL) hero_release(tried);
        hero_panic("more than 1024 children were waited on at once");
    }

    if (tty_holder != -1) {
        atomic_store(&hero_run_tty_back, (int)tty_holder);
        hero_run_tty_give(child);
    }
    pthread_sigmask(SIG_SETMASK, &before, NULL);

    close(report[1]);
    int failure[3] = {0, 0, -1};
    ssize_t got = read(report[0], failure, sizeof failure);
    close(report[0]);

    /* The file a start that failed is about, kept as this thread's answer
     * before the paths go: an index the child gave, held to the list it was
     * an index of. */
    if (got == (ssize_t)sizeof failure && failure[0] == HERO_RUN_FAILED_START && failure[2] >= 0 && tried != NULL) {
        int k = 0;
        while (tried[k] != NULL && k < failure[2]) k += 1;
        if (k == failure[2] && tried[k] != NULL) hero_run_keep_found(tried[k]);
    }
    if (tried != NULL) hero_release(tried);

    int wait_status = 0;
    int killed = 0;

    if (hero_run_limit_seconds > 0 || watch.most > 0) {
        /* Polling rather than `alarm` plus EINTR, because `alarm` reaches into a
         * signal disposition this runtime does not own and a program that binds
         * C may have its own SIGALRM.
         *
         * **THE STEP DOUBLES, and that is a measurement rather than a
         * flourish.** A flat 20 ms step was written first, on the reasoning
         * that 20 ms is under a frame and 120 s is only 6,000 polls. That
         * reasoning is about the LIMIT and the cost is paid by the COMMON CASE:
         * the net starts thousands of processes, most of which live a few
         * milliseconds, and a flat step adds up to a full step of latency to
         * every one of them. The net went past 600 s where it had been ~300.
         *
         * So the first check is free (WNOHANG, no sleep at all), and the step
         * starts at 1 ms and doubles to a 50 ms ceiling. A child that exits in
         * 5 ms is reaped after ~3 polls and under 7 ms of sleeping; a child
         * that hangs costs 12 polls to reach a second and then one every 50 ms,
         * which is nothing beside the thing it is waiting for.
         *
         * **The limit and its grace are read on the clock** (defect 2503,
         * 2026-11-13), as the Windows arm's `WaitForSingleObject` reads its
         * deadline: a step under load sleeps longer than asked, and a limit
         * counted in steps passed later than its seconds by as much. The
         * steps' sum is the answer only where the clock cannot be read
         * (`hero_run_waited_ms`). The limit is `hero_run_limit_ms`'s, as the
         * Windows arm reads it.
         *
         * **A watched folder is read at every step**, which stops doubling at
         * HERO_RUN_WATCH_MS there, and a child that has filled it past its
         * bound is ended as one past its seconds is. */
        int64_t began = hero_run_clock_ms();
        int64_t slept_ms = 0;
        int64_t step_ms = 1;
        int64_t limit_ms = hero_run_limit_ms(hero_run_limit_seconds);
        for (;;) {
            pid_t seen = hero_run_reap(child, slot, &wait_status, 1, tty_holder);
            if (seen == child) break;
            if (seen < 0 && errno != EINTR) {
                hero_run_why_code = (int64_t)errno;
                hero_run_let_go(slot);
                hero_run_drop_found();
                *status = HERO_OS_FAILED;
                return -1;
            }
            if ((limit_ms > 0 && hero_run_waited_ms(began, slept_ms) >= limit_ms) || hero_run_has_outgrown(&watch)) {
                /* The negative pid is the group, and the child is still alive,
                 * so its pid is its own and cannot be anybody else's.
                 *
                 * **SIGTERM FIRST, SIGKILL AFTER A GRACE** (defect 425). A
                 * child killed outright cannot end its own children, and
                 * every child of `hero_run_go` is in a group of its own: a
                 * `heroes` this watchdog killed left the program it ran,
                 * which the harness then never saw. Asked with SIGTERM, a
                 * `heroes` ends its child within `HERO_RUN_GRACE_MS`, and
                 * this grace is longer. SIGCONT after it, so a child stopped
                 * meanwhile acts on it now rather than at the SIGKILL
                 * (defect 436). */
                kill(-child, SIGTERM);
                kill(-child, SIGCONT);
                int64_t grace_began = hero_run_clock_ms();
                int64_t grace_ms = 0;
                while (hero_run_waited_ms(grace_began, grace_ms) < HERO_RUN_WATCHDOG_GRACE_MS) {
                    seen = hero_run_reap(child, slot, &wait_status, 1, tty_holder);
                    if (seen == child || (seen < 0 && errno != EINTR)) break;
                    struct timespec pause_ms;
                    pause_ms.tv_sec = 0;
                    pause_ms.tv_nsec = 10L * 1000L * 1000L;
                    nanosleep(&pause_ms, NULL);
                    grace_ms += 10;
                }
                if (seen != child) {
                    kill(-child, SIGKILL);
                    hero_run_let_go(slot);
                    hero_run_unless_ending();
                    while (waitpid(child, &wait_status, 0) < 0 && errno == EINTR) { }
                }
                killed = 1;
                break;
            }
            struct timespec step;
            step.tv_sec = 0;
            step.tv_nsec = step_ms * 1000L * 1000L;
            nanosleep(&step, NULL);
            slept_ms += step_ms;
            if (step_ms < (watch.most > 0 ? HERO_RUN_WATCH_MS : 50)) step_ms *= 2;
        }
    } else {
        /* A stop answered is 0, and the wait goes on (defect 436). */
        for (;;) {
            pid_t seen = hero_run_reap(child, slot, &wait_status, 0, tty_holder);
            if (seen == child) break;
            if (seen < 0 && errno != EINTR) {
                hero_run_why_code = (int64_t)errno;
                hero_run_let_go(slot);
                hero_run_drop_found();
                *status = HERO_OS_FAILED;
                return -1;
            }
        }
    }

    if (killed) {
        *status = HERO_OS_OK;
        return 124;
    }

    if (got == (ssize_t)sizeof failure) {
        /* `failure[1]` IS the child's `errno` at the failed step, written down
         * the report pipe before `_exit`, and `failure[0]` the step: the
         * folder it could not enter, or the start itself. It is the POSIX half
         * of what `GetLastError` gives the Windows arm, and it was already
         * being read here to decide NOT_FOUND while its value was thrown
         * away. A stream's file the child could not open is that stream's,
         * HERO_OS_NO_STREAM (defect 2858). `failure[2]`, the file a failed
         * start is about, is kept above, `hero_run_found`'s answer. */
        hero_run_why_code = (int64_t)failure[1];
        /* What the system held the line against, read as it refused it. */
        if (failure[1] == E2BIG) {
            const char *path = hero_run_found_path != NULL ? hero_run_found_path : "";
            hero_run_line_counted = hero_launch_counted(&hero_run_line, path);
            hero_run_line_most = hero_launch_most();
            hero_run_line_alone = hero_launch_most_alone();
        }
        if (failure[0] >= HERO_RUN_FAILED_STREAM && failure[0] <= HERO_RUN_FAILED_STREAM + 2) {
            hero_run_stream_code = (int64_t)(failure[0] - HERO_RUN_FAILED_STREAM);
            *status = HERO_OS_NO_STREAM;
        } else {
            *status = failure[0] == HERO_RUN_FAILED_FOLDER ? HERO_OS_NO_FOLDER : HERO_OS_NOT_FOUND;
        }
        return -1;
    }
    *status = HERO_OS_OK;
    /* Read once more, so the answer is the folder's and never a matter of
     * which reading met the child's end. */
    if (hero_run_has_outgrown(&watch)) return 124;
    if (WIFSIGNALED(wait_status)) {
        hero_run_signal_code = (int64_t)WTERMSIG(wait_status);
        return 128 + WTERMSIG(wait_status);
    }
    return WIFEXITED(wait_status) ? WEXITSTATUS(wait_status) : -1;
#endif
}
