/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_os.h — the program's three edges: files, arguments, exit status.
 *
 * A SEPARATE HEADER, AND THAT IS THE POINT (design.md §1.11, panel 036).
 *
 * These are not built-ins. `read_file`, `write_file`, `args` and `exit` are
 * written **in Heroes**, in `compiler/library_source.hero`, over
 * `extern` declarations against this file — so they arrive by the same door as
 * SQLite and libm, and clang checks their signatures against these declarations
 * exactly as it checks a binding against `<sqlite3.h>`.
 *
 * Three judges argued for that over making them built-ins, and the record is
 * worth keeping beside the code. §1.7's mechanical test: a `T?` is a
 * per-translation-unit generated struct, so the C runtime cannot name one and
 * `read_file -> str?` cannot be a runtime entry point without a second
 * composition form in the emitter. And the precedent runs the same way — Pascal
 * predeclared file I/O, command-line access and termination; Kernighan's 1981
 * paper itemises all three as defects; Oberon predefines none of them; Nim, whose
 * surface this project copies, reaches the same ergonomics from an auto-imported
 * module rather than from the compiler.
 *
 * So what is here is only what the language cannot express: the syscalls, and a
 * status code the Heroes side turns into a `T?`.
 */

#ifndef HERO_OS_H
#define HERO_OS_H

#include "heroes_runtime.h"

/* The status codes the Heroes wrappers translate into error codes. Small
 * integers rather than errno: errno's values are platform-specific, and the
 * Heroes side must produce the same `e.code` string everywhere. */
#define HERO_OS_OK 0
#define HERO_OS_NOT_FOUND 1
#define HERO_OS_FAILED 2
/* The file was there, it read whole, and its bytes are not text. A `str` is
 * UTF-8 by definition (spec § 3 Types), so this is the one failure a caller cannot
 * discover by looking at the value it got back — and until panel 087 it was not
 * a failure at all but an abort inside `hero_str_from_bytes`, unreachable by any
 * Heroes branch. The Tier-2 wrapper answers `not_text` for it since 2026-09-03 —
 * the code `validated` already gives a cstr in the same state — after collapsing
 * it into `read_failed` for two weeks (panel 087 left the naming to the author,
 * who chose the robust form: a code that says what happened). */
#define HERO_OS_NOT_TEXT 3
/* Panel 192: a name holding a NUL byte, which names no file on any platform
 * and which `fopen` would read only to its first NUL: answered, never opened. */
#define HERO_OS_BAD_NAME 5

/* The whole file, as an owned `str` (+1). `*status` says whether it worked; on
 * anything but HERO_OS_OK the returned string is empty and owns nothing — which
 * HERO_OS_NOT_TEXT keeps: the buffer is released before the empty str is built.
 *
 * Owning rather than borrowing because §4.20 says so: a `str` that came from a
 * foreign pointer must be copied through `hero_str_from_bytes`, or its bytes
 * outlive nothing and the magic word that catches a fabricated `HeroStr` is
 * absent. */
HeroStr hero_file_read(const char *path, int64_t *status);

/* The compiler's read of a source file it will tell about, never a program's
 * (panel 189, defect 227): bound in `compiler/module/reading.hero`'s own group,
 * so no emitted program names it and the ABI stamp does not move (panel 089's
 * reading: adding a function is self-guarding, an old runtime is an undefined
 * symbol at link). `*status` is `hero_file_read`'s, and so is the result for
 * every status but one. For HERO_OS_NOT_TEXT the result is the file as a `str`
 * can hold it, preceded by its MARKS: each byte that is not part of a
 * well-formed UTF-8 sequence is one U+FFFD in the text, and the marks give two
 * characters for every U+FFFD of the text in order, that byte in upper-case
 * hexadecimal or `--` for a U+FFFD the file itself held. `*marks` is how many
 * bytes of the result are marks; the text is the rest. Zero for every other
 * status. `parts/os.c` says why each choice was made. */
HeroStr hero_file_read_shown(const char *path, int64_t *status, int64_t *marks);

/* One environment variable read as the shown read reads a file (defect 243):
 * HERO_OS_NOT_FOUND and "" where it is unset, HERO_OS_OK and its value where
 * that is UTF-8, HERO_OS_NOT_TEXT with marks and the shown value where it is
 * not, the marks counted in `*marks` as `hero_file_read_shown` counts them.
 * Bound in `compiler/cli/process.hero`'s own group, like the read above. */
HeroStr hero_env_shown(const char *name, int64_t *status, int64_t *marks);

/* The text, written whole, replacing whatever was there. Returns a status.
 * Through a private name and a rename since defect 438, so the name holds the
 * old text or the new and never a part, and in place where a rename could not
 * make the new file everything the old one was (`parts/write.c` names each). */
int64_t hero_file_write(const char *path, HeroStr text);
/* The same two doors taking the program's `str` rather than a lend of it
 * (panel 192), so a name holding a NUL is a status the prelude turns into a
 * failure, where the lend would abort before the door could answer. */
HeroStr hero_file_read_str(HeroStr path, int64_t *status);
int64_t hero_file_write_str(HeroStr path, HeroStr text);

/* One blob to the error stream, written whole, no newline added and no status
 * returned (author decision 2026-08-24; `runtime/parts/os.c` carries the whole
 * argument). It exists so the compiler's own `eprint` does not have to bind
 * POSIX: `compiler/cli/io.hero` reached `write(2)` through `extern "unistd.h"`,
 * which put that header into `seed/heroes.c` and made the self-hosted compiler
 * unbuildable on a platform without POSIX headers.
 *
 * No status because there is nothing a caller could do with one, and because the
 * count `write(2)` returns was being discarded at two of three call sites — a
 * short write that looked like a whole one. This writes all of it or the process
 * has no error channel left. */
void hero_write_err(HeroStr text);

/* The arguments after the program's name: `hero_args_count()` of them, each
 * `hero_args_at(i)` an owned `str` (+1).
 *
 * `hero_args_set` is called by the generated `main` before anything else. Out of
 * range is a panic rather than an empty string — an out-of-range index aborts
 * everywhere else in this language (§4.9), and this is the same rule. */
void hero_args_set(int argc, char **argv);
int64_t hero_args_count(void);
HeroStr hero_args_at(int64_t index);

/* The same argument, BORROWED and unconverted, so a program can decide what to do
 * about bytes that are not text (panel 089). `hero_args_at` converts eagerly and
 * aborts on ill-formed input — right for a program that knows its arguments are
 * text, wrong for the one input a program cannot decline to receive.
 *
 * Out of range is **NULL rather than a panic**, unlike its neighbour: a caller
 * that must branch cannot branch on a panic. The bytes belong to `main`'s argv,
 * so nothing here allocates and nothing here can leak. */
const char *hero_args_raw(int64_t index);

/* The same argument read as the shown read reads a file (defect 281):
 * HERO_OS_OK and the argument where it is UTF-8, HERO_OS_NOT_TEXT with marks
 * and the shown text where it is not, counted as `hero_file_read_shown`
 * counts them, so the compiler can name an argument of its own by its bytes.
 * Bound in `compiler/cli/process.hero`'s own group, like the reads above; out
 * of range is `hero_args_at`'s panic. */
HeroStr hero_args_shown(int64_t index, int64_t *status, int64_t *marks);

/* Ends the program with this status, and never returns.
 *
 * `_Noreturn` is not decoration: without it clang's flow analysis treats the
 * call as ordinary and `-Werror=conditional-uninitialized` fires on code after
 * it. C itself took 22 years and WG14 N1453 to admit that, and the paper's
 * nominated functions are exactly this one and its neighbours.
 *
 * **It bypasses `hero_runtime_check_leaks()`**, deliberately and on the record: a
 * program that asks to stop now is not asking for its allocations to be audited,
 * and the alternative — running the gate here — would report a leak for every
 * live value in every frame the exit unwinds past. Panel 036 flagged it; the
 * cost is that a golden which exits via `exit` loses its leak check, and the
 * corpus keeps one path that does not.
 *
 * **It ends even while another thread is blocked printing** (defect 2600): the
 * functions registered with `atexit` while the program ran are run, and where
 * a thread holds stdout or stderr past a bound the process then ends at once,
 * with this status, without C's own flushes (`parts/os.c`, `hero_exit_end`). */
_Noreturn void hero_exit(int64_t code);

/* How wide C's `long` is on THIS target, in bits.
 *
 * **A width is not a constant to be tabled; it is a question about the target**
 * — `emit_c_spellings.hero` has said so in prose since the port, and then passed
 * the literal 64 at every call site, which is the one option that comment calls
 * out as forbidden ("derived, never tabled"). The bootstrap derived it from
 * `size_of::<c_ulong>()`; Heroes has no such thing, and an `extern constant`
 * cannot carry it either, because declaring `ULONG_MAX` at one width fails the
 * width assertion on the other platform. So it comes from here, which is the
 * one place that can ask C directly. Author decision 2026-08-26, `/decide`
 * answer `4a`.
 *
 * **What it is FOR is a diagnostic, and that is why the wrong answer is quiet.**
 * The compiler tells an author which Heroes type a C `long` is, and 64 is right
 * on Darwin and Linux and wrong on Windows, where `long` is 32 bits under LLP64.
 * Nothing crashes: the author is simply told `i64` where the header means
 * `i32`, on the one platform where this project has a CI leg and no local
 * machine. */
int64_t hero_word_bits(void);

/* THE FILESYSTEM, AND WHY IT IS NOT AN `extern` IN `compiler/`.
 *
 * The compiler used to create a directory by writing `mkdir -p 'build/x'` for a
 * shell. Panel 097 vetoed the obvious repair — binding `mkdir` from
 * `sys/stat.h` and `_mkdir` from `direct.h` — because it cannot be written:
 * `direct.h` is `ffi_missing_header` off Windows, this language has no `#if`,
 * and `struct stat`'s `st_mode` is two bytes on Darwin against four on glibc,
 * so no `record` spelling passes both. The platform arm lives in
 * `parts/fs.c`; `compiler/` sees the names below and no platform word.
 * (This said *these six names* until 2026-09-30, when `hero_fs_why` made them
 * seven; a count in prose expires in silence, so the sentence carries none.)
 *
 * Each answers HERO_OS_OK or HERO_OS_FAILED, and each is the shell utility's
 * meaning rather than the C call's: an existing directory is a successful
 * `mkdir_all`, an absent file is a successful `remove`. The difference matters
 * because `mkdir`'s errno says EEXIST for a directory that is already there AND
 * for a file sitting where the directory should be, so the runtime asks
 * `hero_fs_is_directory` rather than trusting the code.
 *
 * `hero_fs_exists` and `hero_fs_is_directory` answer 1, 0, or HERO_FS_UNKNOWN
 * with `hero_fs_why` set where the system will not look at the path for its
 * length (defect 3518): that is no answer about what stands there, and a
 * caller that reads it as 0 says *not there* of a file that is. */
#define HERO_FS_PATH_MAX 4096

int64_t hero_fs_exists(const char *path);
int64_t hero_fs_is_directory(const char *path);

/* The running executable's own path, the links it was started through followed,
 * read as the shown read reads a file:
 * HERO_OS_OK and the path, HERO_OS_NOT_TEXT with marks, or HERO_OS_NOT_FOUND
 * where this machine gives none (defect 277). `parts/fs.c` names each
 * platform's call. Bound in `compiler/cli/toolchain.hero`'s own group. */
HeroStr hero_exe_path_shown(int64_t *status, int64_t *marks);
int64_t hero_fs_mkdir_all(const char *path);
int64_t hero_fs_remove(const char *path);

/* 1 when `path` is newer than `reference`, 0 when it is not, -1 when either is
 * not there — a distinction `find -newer` could not make. */
int64_t hero_fs_newer_than(const char *path, const char *reference);

/* Replace `to` with `from`. Atomic on POSIX, and the cache depends on that: an
 * object is published by renaming it into place after its dependencies are
 * recorded, so a reader never sees it absent. The Windows arm asks
 * `MoveFileEx` for the same guarantee and `parts/fs.c` records that it is NOT
 * VERIFIED there. */
int64_t hero_fs_rename(const char *from, const char *to);

/* The operating system's OWN number for why the last `hero_fs_rename`,
 * `hero_fs_mkdir_all`, `hero_fs_remove`, `hero_file_read` or `hero_file_write`
 * on this thread failed: `errno` on POSIX, and on Windows `GetLastError()`'s,
 * for a failed call of the C library's too, whose `errno` is another set of
 * numbers (defects 3439 and 3471); and 0 after one that succeeded.
 * `hero_run_why`'s counterpart for the files a build writes (defect 134): a
 * publish that failed said *cannot publish* and nothing else, where the number
 * separates a full disk, a read-only directory and a file another process holds
 * open. `parts/os.c` holds it.
 *
 * **Below zero it is the runtime's own reason**, the negation of the number
 * the system gives for that reason: a path refused before any system call
 * (empty, past HERO_FS_PATH_MAX, or a name holding a NUL), a link's chain past
 * forty or its target not UTF-8, a name the wide API cannot be handed. No
 * system answers below zero, so the sign alone says whose reason it is; until
 * defect 346 these were set as the system's own numbers, and told as the
 * system's. */
int64_t hero_fs_why(void);

/* REPLACING A FILE WHOSE NAME THE AUTHOR GAVE, WHOLE OR NOT AT ALL (defect
 * 136): the source `fmt --in-place` and `check --apply --in-place` rewrite, and
 * an `-o`. `parts/replace.c` carries why a rename owes the file it replaces
 * everything besides its bytes, and what each call below answers; the policy
 * that asks them is `compiler/cli/publish.hero`'s. Each sets `hero_fs_why`. */

/* The file a write to `path` lands in: `path`, or the file its chain of links
 * finally names, which need not exist. "" when the chain cannot be followed. */
HeroStr hero_fs_landing(const char *path);

/* The place `path` names as the filesystem resolves it (defect 2474):
 * absolute, every link on the way followed, the parts not there yet as
 * written; read as the shown read reads a file, HERO_OS_FAILED and "" with
 * `hero_fs_why` where it cannot be resolved. `parts/replace.c` says how. */
HeroStr hero_fs_resolved_shown(const char *path, int64_t *status, int64_t *marks);

/* What is at `path`, the link itself where it is one. */
#define HERO_FS_UNKNOWN -1
#define HERO_FS_ABSENT 0
#define HERO_FS_FILE 1
#define HERO_FS_DIRECTORY 2
#define HERO_FS_LINK 3
#define HERO_FS_OTHER 4
int64_t hero_fs_kind(const char *path);

/* How many names the file at `path` has; -1 when it cannot be asked. */
int64_t hero_fs_links(const char *path);

/* What `path` names on its device, every link followed, as text: two names
 * of one file or folder answer alike whatever their spelling, and "" where
 * the system will not say, `hero_fs_why` saying why (defect
 * d-lane-blocking-small2-2). `parts/replace.c` says how. */
HeroStr hero_fs_identity(const char *path);

/* 1 when `path` could be opened for writing, as `fopen` would ask, else 0. */
int64_t hero_fs_writable(const char *path);

/* `text` into a NEW file at `staged`, flushed, and given the owner, group,
 * permission bits, flags, ACL and extended attributes of `like` unless `like`
 * is "". HERO_STAGE_DONE, or the step that failed; a failed stage leaves no
 * file. */
#define HERO_STAGE_DONE 0
#define HERO_STAGE_CREATE 1
#define HERO_STAGE_WRITE 2
#define HERO_STAGE_OWNER 3
#define HERO_STAGE_MODE 4
#define HERO_STAGE_ATTRIBUTES 5
#define HERO_STAGE_FLUSH 6
#define HERO_STAGE_FLAGS 7
int64_t hero_file_stage(const char *staged, HeroStr text, const char *like);

/* `staged` put in place of `path`, and the directory holding them flushed. */
int64_t hero_fs_replace(const char *staged, const char *path);

/* A file another process wrote, clang's object or the linker's binary,
 * flushed to the device before it is renamed into place (defect 357).
 * HERO_OS_OK or HERO_OS_FAILED. */
int64_t hero_fs_flush(const char *path);

/* A staged file that could not be put in place, removed even where it carries
 * an ACL that denies deleting it. HERO_OS_OK or HERO_OS_FAILED. */
int64_t hero_file_unstage(const char *staged);

/* What the cases build their files with: the permission bits (Windows keeps
 * read-only alone, 0444 or 0666), `chmod`, a second name, a symbolic link, an
 * ACL entry denying this user the file's deletion, and the one flag each
 * platform carries that a case can set (nodump; hidden on Windows). A shape a
 * platform or a filesystem does not have answers HERO_OS_UNSUPPORTED. */
#define HERO_OS_UNSUPPORTED 4
int64_t hero_fs_mode(const char *path);
int64_t hero_fs_set_mode(const char *path, int64_t mode);
int64_t hero_fs_link(const char *existing, const char *name);
int64_t hero_fs_symlink(const char *target, const char *name);
int64_t hero_fs_deny_delete(const char *path);
int64_t hero_fs_flagged(const char *path);
int64_t hero_fs_set_flag(const char *path);

/* RUNNING A PROGRAM, BY ARGUMENT LIST RATHER THAN BY SENTENCE.
 *
 * Three calls because one is not writable: `argv: [str]` is `error[ffi_type]`
 * and a NUL-packed string is `error[unknown_escape]`, so there is no Heroes
 * value that can carry an argument list (panel 098). Push the words, run, reset.
 * `hero_run_words[0]` is argv[0] by convention, so the program's own name is
 * pushed first like every other word. **A first word that is not `program` is
 * a panic, on every system** (2026-11-29): POSIX starts `program` and Windows
 * the first word, so the two disagreeing started different programs.
 *
 * An empty `out_path` or `err_path` INHERITS that stream, so the child writes
 * where this process writes — the right default for `heroes run`, whose whole
 * point is the program's own output. To throw a stream away, ask
 * `hero_run_discard_path()` for the local spelling and pass it as the path:
 * "discard" is a word the runtime knows and `compiler/` does not.
 *
 * READ `*status` BEFORE THE RETURN VALUE. HERO_OS_OK means the program ran and
 * the return value is its exit code (or 128 + the signal that killed it);
 * HERO_OS_NOT_FOUND means it never started, which `system()` could not
 * distinguish from a program that legitimately exits 127; HERO_OS_NO_FOLDER
 * that the folder `hero_run_dir` staged for it could not be entered; and
 * HERO_OS_NO_STREAM that the file one of its streams was handed could not be
 * opened, `hero_run_stream` saying which (defect 2858). */
HeroStr hero_run_discard_path(void);

/* `.exe` on Windows, "" elsewhere. A binary built without it is created fine
 * and then cannot be started, because CreateProcess's search appends the
 * executable extensions rather than trying the bare name. */
HeroStr hero_run_exe_suffix(void);

/* THIS PROCESS'S OWN ID, as the operating system numbers it (`getpid` /
 * `GetCurrentProcessId`). The test harness puts it in the name of its scratch
 * directory so that two harnesses started together never share one
 * (M-robustness-guards step 5). The collision was found by doing it: two runs
 * in one `build/harness`, and a blessing wrote the other run's capture to disk
 * while both reported success. ABI 18 -> 19 for this declaration. */
int64_t hero_os_pid(void);
/* LISTING A DIRECTORY, AND REMOVING A TREE.
 *
 * The test harness reached these through `find … -print0` and `rm -rf`, which
 * are POSIX utilities and die on cmd.exe. The listing cannot be returned as a
 * `[str]` for the reason the argument list cannot be passed as one, so it is
 * built here and read back a name at a time.
 *
 * `want` is HERO_DIR_FILES or HERO_DIR_DIRECTORIES; `recursive` walks down.
 * Names come back RELATIVE to the directory scanned, joined with `/`, and
 * neither `.` nor `..` is ever among them. -1 means the directory could not be
 * read — a failure the shell's `2>/dev/null` used to hide. */
#define HERO_DIR_FILES 0
#define HERO_DIR_DIRECTORIES 1

int64_t hero_dir_scan(const char *root, int64_t want, int64_t recursive);
HeroStr hero_dir_at(int64_t index);

/* The name at that index read as `hero_file_read_shown` reads a file: a name
 * that is not UTF-8 is HERO_OS_NOT_TEXT with marks, never a panic (defect
 * 239). Bound in `compiler/cli/process.hero`'s own group. */
HeroStr hero_dir_at_shown(int64_t index, int64_t *status, int64_t *marks);

/* Release the listing once its names have been read. A listing nobody releases
 * is a leak the gate reports at exit. */
void hero_dir_release(void);
int64_t hero_dir_remove_tree(const char *path);

void hero_run_reset(void);
void hero_run_arg(HeroStr word);

/* ONE VARIABLE FOR THE NEXT CHILD ALONE (panel 242's R6, ratified 2026-11-10;
 * feature 2424), staged as a word is and given back by `hero_run_reset`: this
 * process's own environment is never written, so no other thread's child, and
 * no later child, sees it. The child's environment is this process's, each
 * staged variable taking the place of its namesake (compared as the system
 * compares names: by bytes on POSIX, without case on Windows), a name staged
 * twice taking its later value; with nothing staged the child inherits this
 * process's environment exactly. **The program is found through THIS
 * process's `PATH` on every system**, never the child's, so a staged `PATH`
 * is the child's alone and means one thing everywhere. An empty value is a
 * variable set empty, never one removed. An empty name, a name holding `=`,
 * and a NUL in either are panics. `parts/run.c` carries why each is so, and
 * which platform measured which promise. */
void hero_run_env(HeroStr name, HeroStr value);

/* ONE VARIABLE THE NEXT CHILD ALONE DOES NOT HOLD, whatever this process's
 * environment says (defect 3482), staged and given back as one it is given is;
 * of the two for one name the later staged is the child's. An empty value is
 * no stand-in for it: a program may ask whether a variable is there and never
 * what it holds, as git asks `GIT_SSL_NO_VERIFY`. The name's panics are
 * `hero_run_env`'s. */
void hero_run_unset(HeroStr name);

/* THE NEXT CHILD'S WORKING FOLDER ALONE (panel 248's R3, provisional, author
 * ratification pending; defect 2490), staged as a variable is and given back
 * by `hero_run_reset`: this process's own folder is never changed, so no other
 * thread's child, and no later child, starts there. Staged twice, the later
 * folder is the child's. **Every relative path of the launch is read in THIS
 * process's folder, on every system**: the folder itself, the three streams'
 * paths, a program path holding a folder, and a relative entry of the `PATH` a
 * bare program name is found through (an empty entry is this folder), as
 * `CreateProcessW` reads them; POSIX is made to match. **A path the child is
 * handed in a word or a variable is the child's to read, in ITS folder**:
 * give it whole where it must name what this process names. A folder the
 * launch cannot enter (missing, a file, or not this user's to enter) is
 * refused before any program runs, `hero_run_go` answering
 * HERO_OS_NO_FOLDER, never a missing program's HERO_OS_NOT_FOUND, and
 * `hero_run_why` the system's own reason. An empty folder and a NUL in it are
 * panics. `parts/run.c` carries why each is so, and which platform measured
 * which promise. */
void hero_run_dir(HeroStr folder);

/* The answer of a launch whose staged folder could not be entered; 6 is
 * `hero_compiler.h`'s HERO_LOCK_HELD, beside these answers. */
#define HERO_OS_NO_FOLDER 7

/* The answer of a launch the file of whose input, output or errors could not
 * be opened (defect 2858): the program never started, and the refusal is the
 * file's, `hero_run_stream` naming the stream and `hero_run_why` the reason. */
#define HERO_OS_NO_STREAM 8

/* Seconds after which the next `hero_run_go` kills its child and answers 124 —
 * coreutils' `timeout` code, on purpose, so a caller that used to read that
 * program's answer reads the same number. 0 is no limit and is the default.
 * `parts/run.c` carries the reason this is a runtime call and not a program. */
void hero_run_limit(int64_t seconds);

/* A ceiling of `bytes` on any file the NEXT child writes, so that a write past
 * it fails as a full disk fails (defect 136's case in the net). 1 where the
 * next child will be held to it, 0 where the platform has no such limit
 * (Windows); 0 bytes clears it. `parts/run.c` carries why. */
int64_t hero_run_limit_writes(int64_t bytes);

/* A FOLDER THE NEXT CHILD MAY FILL ONLY SO FAR (defect 3487), on every system:
 * once the files under `folder` hold `bytes` more than when the child started,
 * whichever process wrote them, the child and what it started are ended as the
 * watchdog of `hero_run_limit` ends them, `hero_run_go` answers 124 and
 * `hero_run_outgrew` 1; a child that ended by itself with the folder past its
 * bound is answered the same. The folder is read every 10 ms or so, so what
 * stands in it past the bound is what the child writes in that time. 0 bytes
 * clears it; the next `hero_run_go` takes it, and it never reaches a second
 * child. An empty folder and a NUL in it are panics. `parts/grown.c` says what
 * is counted, `parts/run.c` the rest. */
void hero_run_limit_folder(HeroStr folder, int64_t bytes);
int64_t hero_run_outgrew(void);
int64_t hero_run_go(const char *program, const char *in_path,
                    const char *out_path,
                    const char *err_path, int64_t *status);

/* The operating system's OWN number for why the last `hero_run_go` could not
 * start a child: `GetLastError()` on Windows, `errno` on POSIX. It is 0 after a
 * call that started one, so it is read only where `*status` is not HERO_OS_OK.
 *
 * It exists because the number was being thrown away at the one place it was
 * the whole answer. On 2026-09-21 the Windows CI leg reported 101 of 136 `run`
 * cases as `did not build (exit -1)` with an empty stderr; -1 is the harness's
 * sentinel for a child that never started, and the runtime had held
 * `GetLastError()` in its hand at that exact point and returned without asking
 * it. A sharing violation, an out-of-memory and a missing file are three
 * different repairs and they were one silence. */
int64_t hero_run_why(void);

/* The signal that ended the last child, or on Windows the exception code a
 * crashed child exited with; 0 where the child ended itself (defect 170).
 * `parts/run.c` carries why. */
int64_t hero_run_signal(void);

/* Which stream's file the last `hero_run_go` could not open where it answered
 * HERO_OS_NO_STREAM: 0 its input, 1 its output, 2 its errors; -1 otherwise
 * (defect 2858). `parts/run.c` carries why. */
int64_t hero_run_stream(void);

/* THE LONGEST LINE THIS SYSTEM STARTS A PROGRAM WITH, AND WHETHER THE LAST
 * LAUNCH'S WAS REFUSED FOR ITS LENGTH (defect 3267). No count of words bounds
 * a launch, the list growing as it is pushed; the system's limit does, in its
 * own unit. `hero_run_line_limit`: on POSIX the bytes of a program's words and
 * its environment together, each counted with the zero that ends it and a
 * pointer of 8 bytes: `sysconf(_SC_ARG_MAX)` on Darwin, and on Linux, under
 * every C library, a quarter of the soft limit of this process's stack, from
 * 131,072 to 6,291,456 (defect 3405); -1 where the system tells none; on
 * Windows the characters of its one command line, the closing NUL among them,
 * 32,767. `hero_run_line_refused(why)`: where `why`, read after a launch that
 * answered HERO_OS_NOT_FOUND, is this system's refusal of that launch's line
 * for its length, the clause that says so, the limit and the line's measure
 * named, a limit on one word where one word is why; "" for any other reason.
 * Read before this thread's next launch. `parts/launch.c` and `parts/run.c`
 * carry why each is so. */
int64_t hero_run_line_limit(void);
HeroStr hero_run_line_refused(int64_t why);

/* The file the last `hero_run_go` on this thread found where it searched and
 * could not start, where it answered HERO_OS_NOT_FOUND and a file stood at one
 * of the paths it tried: POSIX's `execve` answers ENOENT, 2, for a file whose
 * interpreter or loader is missing exactly as for no file, and EACCES, 13, for
 * one this user may not run, so `hero_run_why` alone cannot say the program is
 * there. "" where no file stood, where the program started, and on Windows,
 * whose search tells such a file by a number of its own. Read as
 * `hero_dir_at_shown` reads a name: HERO_OS_NOT_TEXT with marks for a path that
 * is not UTF-8, never a panic. Given back by the next `hero_run_go` and by
 * `hero_run_reset`, so it is read before the reset. `parts/run.c` carries why. */
HeroStr hero_run_found(int64_t *status, int64_t *marks);

/* A number this process has not answered before, so a caller can name a file
 * that no earlier call can still be holding open. `parts/run.c` carries why it
 * is here rather than in the language (panel 174, route B). */
int64_t hero_run_serial(void);

/* -- threads (design.md Part 7.13; panels 111, 113 and 114) ------------------
 *
 * A FOURTH EDGE, and the header's opening line names three. It is here rather
 * than in a header a program writes because there is no header that spells
 * threads on all three platforms: `pthread.h` is absent under clang targeting
 * MSVC and C11's `<threads.h>` is absent from the macOS SDK, both measured
 * 2026-09-06, so the intersection is empty. `parts/spawn.c` carries the arms
 * and the reasoning.
 *
 * The handle is an `int64_t` index and never a `pthread_t`, which has three
 * spellings and no portable one. Joining twice, or joining a handle nobody was
 * given, are named panics here rather than undefined behaviour in C, and a
 * thread nobody joins is one when `main` returns, naming how many and where
 * each was started (spec section 13; panel 251's R2).
 *
 * WHAT CROSSES IS ONE `int64_t` EACH WAY, the body's type below, and spec
 * section 13 says so since panel 246's R3 (2026-11-13). A Heroes program binds
 * `hero_thread_spawn` through this file: `compiler/check/ffi.hero` refuses a
 * `[T]` or a `{K: V}` in the callback's signature (`error[ffi_type]` on the
 * author's line), and any other type, a `str` or a handle, passes the checker
 * and is refused by clang at the build against this prototype
 * (`ffi_callback_type`), as panel 246's seats measured. Until that day this
 * comment said the checker decided what crosses, which held for arrays and
 * maps alone. Part 7.13's isolation is obtained from this prototype and the
 * type rule together. Beside it, one `str` each way, copied, through
 * `hero_thread_spawn_str` below (decision 2498; feature 2521), whose type
 * the same rule holds. A socket crosses as a number through `hero_net.h`'s
 * own doors (R6). */
int64_t hero_thread_spawn(int64_t (*body)(int64_t), int64_t arg);

/* The same, on a stack of at least `bytes` that the caller chooses (panel 184
 * R5): the compiler runs every command on one. A refusal is answered rather
 * than panicked, -1 with the operating system's own number in `*why`, so the
 * caller can say what it needed the thread for. `parts/spawn.c` says why. */
int64_t hero_thread_spawn_sized(int64_t (*body)(int64_t), int64_t arg, int64_t bytes,
                                int64_t *why);
int64_t hero_thread_join(int64_t handle);

/* ONE `str` IN AND ONE `str` BACK, EACH COPIED (decision 2498, the author's
 * `2a`; feature 2521; panel 113's R5). `body` runs on a thread of its own on
 * a copy of `arg`'s bytes made here, and the `str` it gives back is copied
 * on its thread and made a `str` again by `hero_thread_join_str`, so no
 * `str`'s block is ever held by two threads (`parts/spawn_str.c`). A door
 * beside `hero_thread_spawn`, whose type does not move (panel 232's promise).
 * A thread is joined by the door of its kind: `hero_thread_join` on a thread
 * started here, or `hero_thread_join_str` on one `hero_thread_spawn` started,
 * is a named panic before any wait, since each would read the other's answer
 * as what it is not. A thread nobody joins, of either door, ends the program
 * when `main` returns, saying how many (spec section 13; panel 251's R2,
 * `parts/spawn.c`). Bound from Heroes as
 * `hero_thread_spawn_str(body: (function(str) -> str), arg: str) -> i64` and
 * `hero_thread_join_str(handle: i64) -> str`. */
int64_t hero_thread_spawn_str(HeroStr (*body)(HeroStr), HeroStr arg);
HeroStr hero_thread_join_str(int64_t handle);

/* The same, on a stack of at least `bytes`, and a refusal ANSWERED rather
 * than panicked: -1, `*why` the operating system's own number, as
 * `hero_thread_spawn_sized` answers one (the coherence review of Rebel's X08,
 * 2026-11-20), so a library that starts a thread of text can fail where the
 * system refuses one instead of stopping the program. 0 bytes asks the
 * runtime's own floor; fewer than 0 is a panic. Bound from Heroes as
 * `hero_thread_spawn_str_sized(body: (function(str) -> str), arg: str,
 * bytes: i64, @why: i64) -> i64`, joined by `hero_thread_join_str`. */
int64_t hero_thread_spawn_str_sized(HeroStr (*body)(HeroStr), HeroStr arg, int64_t bytes, int64_t *why);

/* How many may run at once, so a program can ask instead of meeting the panic.
 * A value rather than a form — `hero_word_bits`'s precedent. */
int64_t hero_thread_limit(void);

/* -- the blocks the program's values hold (task 1072) ---------------------
 *
 * How many blocks of the heap the program's values hold at this moment, all
 * its threads' together: a `str`'s bytes, an array's elements, a map's table,
 * the count the end of `main` asks to be 0 (`hero_runtime_check_leaks`,
 * `parts/alloc.c`). A program that runs for a long time reads it where no
 * other thread of its own runs, before a stretch of work and after it, and
 * the two are equal where the work kept nothing: a count off by one a request
 * is a count that grows by one a request. Read while another of its threads
 * runs, it is that moment's, every thread counting into it. It counts no
 * scratch a runtime call borrows, no lease, no C handle and none of the
 * platform layer's own memory (`platform/hero_layer_alloc.h`), which no
 * counter of this runtime weighs.
 *
 * A DOOR OF ITS OWN, and not `heroes_runtime.h`'s `hero_runtime_live`, which
 * answers the same: that header's functions count the references of the
 * program's own values and free them, and no program binds one (panel 232's
 * R6, defect 2256); this one reads and changes nothing. `examples/server/`
 * reads it around its long run. */
int64_t hero_blocks_live(void);

/* -- a signal counted, never handled in Heroes (panel 247's G) -------------
 *
 * No Heroes function is a signal handler, nor one a handler calls (panel 246's
 * R4; a program that hands C one is stopped by name, `parts/sigguard.c`). To
 * stop on Ctrl-C or SIGTERM, `hero_net_catch_stop` in `hero_net.h`; to count
 * them, `hero_net_count_signal` there; for any other signal, this door. `hero_signal_watch` installs the runtime's own C
 * handler for the signal, which counts each delivery in one counter of the
 * process and writes one byte down a pipe: 0, or -1 for a fault's signal,
 * SIGKILL, SIGSTOP, SIGINT or SIGTERM, a number no signal has, or where the
 * system refused. `hero_signal_take` gives the deliveries counted since its
 * last call and sets the count back to 0: the kernel merges a signal sent
 * while one is pending, so it counts deliveries, never sends. `hero_signal_fd`
 * is readable once a watched signal has come, for a program that waits with
 * `poll`; -1 before the first watch. Two modules read one count. On Windows
 * the door watches nothing: -1, 0 and -1 (`parts/sigdoor.c` says why).
 *
 * SIGINT AND SIGTERM COUNTED THE SAME WAY, WHERE THE PLATFORM LAYER HANDS
 * THEM OVER (feature 2669): the watch refuses the two, which are the stop's,
 * and `hero_net.h`'s `hero_net_count_signal` gives them to this door
 * instead of the stop, so a shell or a REPL survives every Ctrl-C; from then
 * `hero_signal_take(SIGINT)` gives their count as it gives any other, and on
 * Windows the count of Ctrl-C and Ctrl-Break. */
int64_t hero_signal_watch(int32_t);
int64_t hero_signal_take(int32_t);
int32_t hero_signal_fd(void);

/* -- a signal named the same on every platform (feature 2669) -------------
 *
 * A signal's number is the platform's own: SIGTSTP is 18 on Darwin and 20 on
 * Linux, SIGUSR1 30 and 10. A program that names a signal by one of these
 * and asks `hero_signal_number` gets this platform's number, read from its
 * `<signal.h>` where the runtime was compiled, to watch, to take, or to send
 * to a child (`hero_proc.h`'s `hero_proc_signal`); -1 for a name no signal
 * of this platform has, which on Windows is every one but
 * `HERO_SIGNAL_INTERRUPT`, the console's Ctrl-C and Ctrl-Break. A number
 * that is none of these is -1 too. */
#define HERO_SIGNAL_HANGUP 1
#define HERO_SIGNAL_INTERRUPT 2
#define HERO_SIGNAL_QUIT 3
#define HERO_SIGNAL_KILL 4
#define HERO_SIGNAL_USER1 5
#define HERO_SIGNAL_USER2 6
#define HERO_SIGNAL_TERMINATE 7
#define HERO_SIGNAL_CHILD 8
#define HERO_SIGNAL_CONTINUE 9
#define HERO_SIGNAL_STOP 10
#define HERO_SIGNAL_TERMINAL_STOP 11
#define HERO_SIGNAL_TERMINAL_INPUT 12
#define HERO_SIGNAL_TERMINAL_OUTPUT 13
#define HERO_SIGNAL_WINDOW 14
int32_t hero_signal_number(int32_t name);

/* -- three the Heroes sources bind, here since defect 2256 (2026-10-29) ------
 *
 * A program binds nothing of `heroes_runtime.h`, the interface the C this
 * compiler writes calls (panel 232's R6): its functions count the references
 * of a program's own values and free them, and one bound from Heroes freed a
 * string the program still held. The Heroes library and the compiler bound
 * three of them; two stand here now, where every unit reads them before its
 * groups as it read them there, and the third, `print`'s printer of a `str`,
 * went back to that interface with defect 2607, the door below in its place. */

/* The bytes of a `str` to stdout, nothing added, as one span of their own:
 * stdout's lock taken, the bytes written whole, the lock given back, so no
 * other thread's line falls inside them and none waits on them after the call
 * (defect 2607). The compiler binds it for its artifact
 * (`compiler/cli/io.hero`). Until defect 2607 this door was `print`'s own
 * printer, `hero_print_str`, which opens a span only `print`'s newline
 * closes: called alone in a thread that kept running, it held stdout's lock,
 * and `main`'s `print` waited 3.0 s for the thread's three sleeps to end. */
void hero_write_out(HeroStr text);

/* The conversion with a status instead of a grave (panel 089). The Heroes side
 * is `validated(c: cstr) -> str?` in the Tier-2 library, and these three codes
 * are what it branches on — small integers rather than errno, for the reason
 * given above about this header's own set: the `e.code` string a program sees
 * must be the same on every platform.
 *
 * **The codes are written HERE and nowhere else.** M-header-constants moved
 * this header's set into it for exactly this, and `library_source.hero`
 * records the rule in its own words: the header is the only place they live, so
 * renumbering cannot leave the Heroes side behind. */
#define HERO_STR_OK 0
#define HERO_STR_NULL 1
#define HERO_STR_NOT_TEXT 2
HeroStr hero_str_try_from_cstr(const char *p, int64_t *status);

/* The same conversion, the C string read through the cell that holds it, so
 * the null test is this door's (panel 269, the author's *1b* of 2026-12-09).
 * The Tier-2 library's `validated` hands its `cstr` here as `@cell`: what
 * crosses is the cell's address, never null, which the emitter's guard
 * leaves alone (`guard_arguments` passes an `@` argument as it is), where a
 * `cstr` handed by value is guarded and aborts on NULL before any C could
 * ask. Until that day `validated` asked `c == nullptr` in Heroes, and
 * `nullptr` is no `cstr`'s null since panel 269, in the library as in every
 * program. The door reads the cell and never writes it. */
HeroStr hero_str_try_from_cstr_cell(const char *const *cell, int64_t *status);

/* -- what the program was compiled from (panel 222's R1) ------------------
 * Sixteen characters, the key of the modules a program's root reaches, the
 * library compiled into it and the runtime it links, which the emitter writes
 * beside `main` in every program's root unit (`compiler/emit/provenance.hero`):
 * the definition is the program's, and this declaration is what clang holds
 * it to. The runtime neither defines nor calls it, so no ABI stamp moves
 * (panel 089's reading); the compiler prints its own on `--version`'s second
 * line (`compiler/cli/help.hero`). */
HeroStr hero_program_sources(void);

#endif /* HERO_OS_H */
