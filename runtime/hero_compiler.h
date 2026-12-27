/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_compiler.h: the doors the compiler binds for itself, which no program
 * needs (a golden case binds one to hold it to its contract).
 *
 * A HEADER OF ITS OWN, AND NOT LINES OF `hero_os.h`: every unit a program is
 * compiled into reads `hero_os.h` and saves every word it writes around its
 * groups' headers (`heroes_guard_open.h`, held to `compiler/emit/
 * guarded_names.hero`), and these are the compiler's alone, bound in its own
 * groups, so no program's unit pays for them. Adding a function moves no ABI
 * stamp (panel 089's reading): an older runtime is an undefined symbol at the
 * link. `runtime.c` includes this file, so clang checks the definitions
 * against it and the runtime's key covers it. */
#ifndef HERO_COMPILER_H
#define HERO_COMPILER_H

#include "heroes_runtime.h"

/* `name` set to `value` in this process's environment, which every child it
 * starts afterwards inherits: HERO_OS_OK, or HERO_OS_FAILED where the system
 * refused or either is not UTF-8 on Windows (defect 509).
 *
 * **NO SOURCE OF THIS TREE CALLS IT SINCE FEATURE 2424**, which gives a child
 * its variables at the spawn (`hero_run_env`, `hero_os.h`; panel 242's R6),
 * and R6 retires it from this header. It stays for one reader alone, the
 * committed `seed/heroes.c`, emitted before its five callers moved, which
 * binds it (eleven references, `grep -c hero_env_put seed/heroes.c` on
 * 2026-11-10): the first command of CLAUDE.md § Commands compiles that seed
 * against this runtime, and every route a refresh of the seed is rebuilt by
 * (`seed/README.md`, `one-stage`, `abi-put-back`, `scaffold`) compiles the
 * seed before it against the refresh's own runtime. So it leaves in the first
 * commit after the refresh whose seed no longer names it, and not before. */
int64_t hero_env_put(const char *name, const char *value);

/* The key of a file's bytes, as the compiler's build cache takes it (defect
 * 484, `parts/key.c`, bound by `compiler/module/reading.hero`): the sixteen
 * characters `reading.keyed` makes in Heroes, byte for byte, without building
 * the text it hashed. For a file of UTF-8, `digest` of its bytes; for one that
 * is not, `n` and the last fifteen characters of `digest` of the shown read's
 * whole answer, its marks then its text (`hero_file_read_shown`,
 * `hero_os.h`). `*status` is that read's: HERO_OS_OK or HERO_OS_NOT_TEXT with
 * the key, and HERO_OS_NOT_FOUND or HERO_OS_FAILED with "". */
HeroStr hero_file_key(const char *path, int64_t *status);

/* What the file at `path` stands as, asked before its bytes are read, for the
 * build cache's records (defect 3129, `parts/key.c`, bound by
 * `compiler/cli/stood.hero`): six decimal numbers between single spaces,
 * `<asked> <device> <file> <size> <written> <changed>`. `asked` is the clock
 * a file system stamps a change with, read before the file is asked, in
 * nanoseconds since 1970, and taken down to its even second where the file's
 * own change time holds no nanoseconds, a volume stamping whole seconds or
 * two; the rest are the file's identity, its size, and its modification and
 * change times in the same unit (Windows: the volume's serial, the file's
 * index, `LastWriteTime` and `ChangeTime`, `LastWriteTime` where a volume
 * keeps no `ChangeTime`). A file whose change time stands in the clock's
 * current step is asked again, a millisecond at a time, until the clock has
 * left it, so on return its change time lies below `asked` but where it
 * stands more than three seconds ahead or the waiting ran out. `*status` is
 * HERO_OS_OK with the text, else HERO_OS_NOT_FOUND or HERO_OS_FAILED with
 * "", `hero_fs_why` saying why. */
HeroStr hero_file_facts(const char *path, int64_t *status);

/* The clock `hero_file_facts` reads `asked` from, read now (defect 3129,
 * `parts/key.c`, bound by `compiler/cli/stood.hero`): what a compile is
 * started after, so a file a record names that changed once it started is
 * stamped at this or later. */
int64_t hero_file_clock(void);

/* The key of a text in hand, `cli/digest.hero`'s over its bytes, as
 * `hero_file_key` keys a file of UTF-8 (`parts/key.c`, bound by
 * `compiler/emit/provenance.hero`): each module's text as the compilation
 * holds it, keyed where it is rather than read from the disk again. */
HeroStr hero_text_key(HeroStr text);

/* The SHA-256 of the bytes of the file at `path`, whatever they are, as 64
 * lower-case hexadecimal digits (panel 235's R6, `parts/sha256.c`): a
 * package's fingerprint covered every file of its tree, a header or an image
 * as well as a module, and a file that is not UTF-8 is no `str` to hash in
 * Heroes. `*status` is HERO_OS_OK, or the read's HERO_OS_NOT_FOUND or
 * HERO_OS_FAILED with "".
 *
 * **NO SOURCE OF THIS TREE CALLS IT OR `hero_text_sha256` SINCE PANEL 274'S
 * R3**, which took SHA-256 out of the fingerprint for the pair below. Both
 * stay for one reader alone, the committed `seed/heroes.c`, emitted before
 * the move, which binds them (25 and 29 references, `grep -c` on
 * 2026-12-21), for the reason `hero_env_put` above stays: they leave in the
 * first commit after the refresh whose seed no longer names them. */
HeroStr hero_file_sha256(const char *path, int64_t *status);

/* The same over a text in hand: the listing of a tree's files the
 * fingerprint was the SHA-256 of until panel 274. */
HeroStr hero_text_sha256(HeroStr text);

/* The SHA-384 (FIPS 180-4) and the SHA3-384 (FIPS 202) of the bytes of the
 * file at `path`, whatever they are, and how many they are, all over one
 * read: 96 lower-case hexadecimal digits each, the SHA-384 first, and the
 * count in decimal, one space between, 195 to 213 characters (panel 274's R1
 * and R2, the count panel 277's R7; `parts/sums.c`, bound by
 * `compiler/module/fingerprint.hero`). That is the head of the file's line
 * in a package's listing, `<sha384> <sha3-384> <size>  <name>`. `*status` is
 * HERO_OS_OK, or the read's HERO_OS_NOT_FOUND or HERO_OS_FAILED with "". */
HeroStr hero_file_sums(const char *path, int64_t *status);

/* The two hashes alone, 193 characters, over a text in hand: a package's
 * listing, whose two hashes spell its sum, `sha384-<hex> sha3-384-<hex>`. */
HeroStr hero_text_sums(HeroStr text);

/* SHAKE128 and SHAKE256 (FIPS 202 section 6.2) of the `n` bytes at `in`, the
 * first `m` bytes of each written at `out` (panel 274's R7, `parts/sha3.c`'s
 * one Keccak through `parts/digests.c`, bound by `compiler/verify/
 * hashes.hero`): the hashes ML-DSA-87's verifier draws every value from.
 * Either pointer may be null where its count is 0. */
void hero_bytes_shake128(const void *in, uint64_t n, void *out, uint64_t m);
void hero_bytes_shake256(const void *in, uint64_t n, void *out, uint64_t m);

/* SHA-256 (FIPS 180-4) of the `n` bytes at `in`, its 32 bytes written at
 * `out` (panel 274's R6 and R7, `parts/sha256.c` through `parts/
 * digests.c`, bound by `compiler/verify/hashes.hero`): LMS's hash, cut to
 * 24 bytes, and a signed note's key ID. `in` may be null where `n` is 0. */
void hero_bytes_sha256(const void *in, uint64_t n, void *out);

/* SHA-384 (FIPS 180-4) and then SHA3-384 (FIPS 202) of the `n` bytes at
 * `in`, their 96 bytes written at `out`, SHA-384's first (panel 274's R5,
 * `parts/sha384.c` and `parts/sha3.c` through `parts/digests.c`, bound by
 * `compiler/verify/hashes.hero`): the pair every leaf and node of the
 * index's log is hashed with. `in` may be null where `n` is 0. */
void hero_bytes_sha384_sha3_384(const void *in, uint64_t n, void *out);

/* The answer of one `git cat-file --batch` at `batch` split into its
 * objects (panel 270's R2, feature 3222, `parts/batch.c`, bound by
 * `compiler/fetch/git_batch.hero`): for each of the first `count` objects,
 * its header line handed back, and its bytes, where its header gives a size,
 * written to a new file `<dir>/<k>`, `k` from 0, `dir` an existing folder.
 * The answer is the header lines read, each with its LF, so the caller holds
 * every object's name, type and size to what it asked. `*status` is
 * HERO_OS_OK where exactly `count` objects stood in the answer, each framed
 * as git frames one, and nothing after them; HERO_OS_NOT_FOUND where `batch`
 * is not there; HERO_OS_NOT_TEXT where a header line is not UTF-8; and
 * HERO_OS_FAILED where a read or a write failed, `hero_fs_why` saying why,
 * or with `hero_fs_why` 0 where the answer is framed otherwise: cut short, a
 * header longer than 1,024 bytes or not of two or three fields, a size that
 * is not one, no LF after an object's bytes, or bytes after the last. */
HeroStr hero_file_split_batch(const char *batch, const char *dir, int64_t count, int64_t *status);

/* Whether the file or folder at `path`, itself and not what a link names,
 * is the user's this process runs as, git's question before it trusts a
 * repository (`safe.directory`; feature 3222, `parts/owner.c`, bound by
 * `compiler/fetch/repo_root.hero`): 1 where it certainly is, 0 where another
 * user owns it, and -1 where this cannot be settled as git settles it, root
 * running beside another owner, an owner that is Windows' Administrators
 * group, a volume that keeps no owner, or a path that cannot be asked,
 * `hero_fs_why` saying why in that last case. */
int64_t hero_fs_owned_here(const char *path);

/* 1 where this machine's clang probes a frame larger than a page only when a
 * compile asks it to, with `-fstack-clash-protection`, and 0 where its
 * prologue probes unasked (defect 2253, `parts/run.c`, bound by
 * `compiler/cli/flags.hero`). */
int64_t hero_frame_probes_asked(void);

/* 1 where this runtime's abort reads the frame records up the stack to tell
 * the calls that led to it (`parts/calls.c`, panel 253's R5), so every unit
 * keeps one, `-fno-omit-frame-pointer`; 0 where it walks nothing (Windows).
 * Bound by `compiler/cli/flags.hero`. */
int64_t hero_frame_records_asked(void);

/* 1 where this runtime is compiled for an Apple system, whose linker and C
 * libraries come with the Command Line Tools and whose `xcrun` clang reads
 * `SDKROOT`, and 0 elsewhere (defect 3083, `parts/run.c`, bound by
 * `compiler/cli/doctor_asks.hero`): the compile's answer, as
 * `hero_run_exe_suffix` answers Windows, which no `uname` that cannot start
 * can take away. */
int64_t hero_apple_system(void);

/* The architecture this runtime is compiled for, by the name `uname -m` gives
 * it where the system has that program: `x86_64`, `arm64` on an Apple system
 * and `aarch64` elsewhere, `i386`, `arm`, `riscv64`, `loongarch64`, `s390x`,
 * `ppc64le`, `ppc64`, `arm64ec`; "" for one it has no name for (defect 3086,
 * `parts/run.c`, bound by `compiler/cli/doctor_asks.hero`). The compile's
 * answer, as `hero_apple_system` is, which `heroes doctor` asked of `uname`
 * until then, on a Windows prompt that has none. */
HeroStr hero_compiled_architecture(void);

/* Why a clang this process needed an answer of did not start, in the words its
 * reader is told: the first `why` handed is kept, and every call answers the one
 * kept, "" where none was. Handing "" asks alone. It is the process's, whichever
 * thread asks, and nothing clears it (defect 3545, `parts/run.c`, bound by
 * `compiler/cli/unasked.hero`). */
HeroStr hero_run_unasked(HeroStr why);

/* The binary32 nearest a decimal's value, read once in the C locale
 * (`parts/f32-literal.c`, bound by `compiler/emit/literal.hero`, defect 2276): what an
 * `f32` literal holds. A double narrowed to a float rounds twice, and at a
 * decimal just off a binary32 midpoint the second rounding takes the far
 * neighbour. */
float hero_f32_of_decimal(const char *text);

/* A lock one run of the compiler holds on a file beside a folder it works in
 * (defect 2453, `parts/lock.c`, bound by `compiler/fetch/run_lock.hero`;
 * panel 246's R1): a group declares it as a handle, `record Lock tag
 * hero_lock`, which `hero_lock_take` acquires and `hero_lock_drop` consumes. */
typedef struct hero_lock hero_lock;

/* The lock is another run's: held by a live run, in this process or another,
 * or, asked `fresh`, a file of that name stands already. Beside the
 * HERO_OS_* answers, none of which it takes. */
#define HERO_LOCK_HELD 6

/* An exclusive lock on the file at `path`, taken without waiting, held until
 * `hero_lock_drop` or the end of this process however it ends, and never held
 * by a program this process starts once it runs. `fresh` nonzero makes the
 * file and answers HERO_LOCK_HELD where one stands; zero opens one that
 * stands, HERO_OS_NOT_FOUND where none does. `*status` is HERO_OS_OK with the
 * lock held, else HERO_LOCK_HELD, HERO_OS_UNSUPPORTED where the file system
 * keeps no lock (a file a fresh take made removed again), HERO_OS_NOT_FOUND
 * or HERO_OS_FAILED, `hero_fs_why` saying why. A block comes back whatever the
 * status, and is given back through `hero_lock_drop` once. */
hero_lock *hero_lock_take(const char *path, int64_t fresh, int64_t *status);

/* The block given back, and its lock where it holds one: with `keep` zero the
 * file is removed first, while still held, and with `keep` nonzero it stays,
 * so the folder beside it reads as a dead run's to the next run. HERO_OS_OK,
 * or HERO_OS_FAILED where the removal or the close failed, the lock given back
 * either way. */
int64_t hero_lock_drop(hero_lock *lock, int64_t keep);

/* The lines a Windows build's PDB holds at each of `addresses`, hexadecimal
 * addresses of the binary at `binary` as its file gives them, between spaces
 * (panel 253's R5, `parts/pdb_door.c`, bound by
 * `compiler/cli/abort_symbolized.hero`): per address, per inlined level from
 * the innermost, the function's name on a line and `<file>:<line>:0` on the
 * next, `??` and `??:0:0` where nothing is known, and a blank line after each,
 * `llvm-symbolizer --inlines`'s words, the file named from this process's
 * folder. `*status` is HERO_OS_OK with the text, else HERO_OS_FAILED with "":
 * a binary that is not a PE32+ image, or whose PDB is not beside it or not the
 * one it names. */
HeroStr hero_pdb_symbolized(const char *binary, const char *addresses, int64_t *status);

/* The lines an ELF build's own DWARF holds at each of `addresses`, as
 * `hero_pdb_symbolized` says them (defect 2857, `parts/dwarf_door.c`, bound
 * by `compiler/cli/abort_symbolized.hero`), the file named as
 * `llvm-symbolizer --relativenames` names it and `<line>:<column>` after it.
 * `*status` is HERO_OS_OK with the text, else HERO_OS_FAILED with "": a
 * binary that is not an executable or shared ELF image, or whose tables are
 * compressed, written apart or not there. */
HeroStr hero_dwarf_symbolized(const char *binary, const char *addresses, int64_t *status);

/* What a name that is neither a file, a directory nor a link is, the name
 * itself asked and no link followed, as `hero_fs_kind` asks (defect 2572,
 * `parts/replace.c`, bound by `compiler/cli/stands.hero`): HERO_FS_FIFO,
 * HERO_FS_SOCKET, HERO_FS_DEVICE for a character or a block device, Windows'
 * `NUL` and `CON` among them, and HERO_FS_OTHER for anything else, a name that
 * is none of these or that the question failed on included. Nothing is opened
 * for reading, so a FIFO is asked without waiting for a writer. */
#define HERO_FS_FIFO 5
#define HERO_FS_SOCKET 6
#define HERO_FS_DEVICE 7
int64_t hero_fs_special(const char *path);

/* The bytes of the file at `from`, and `text`'s, written into what stands at
 * `into`, a device or a FIFO, nothing renamed over it and nothing made beside
 * it (defect 3414, `parts/pour.c`, bound by `compiler/cli/pour.hero`).
 * HERO_OS_OK; HERO_POUR_UNREAD where it is a FIFO nothing read, `wait_ms`
 * milliseconds having gone by with no reader; HERO_POUR_LEFT where its reader
 * left with a part of it; and HERO_OS_FAILED where a read or a write failed,
 * `hero_fs_why` saying why in all three. And HERO_POUR_WAITS where something
 * holds it open and nothing was taken for `wait_ms` milliseconds, a slow
 * reader's or a file watcher's doing, which nothing tells apart (defect
 * 3470): the pour is not over, and `hero_fs_pour_on` goes on with this
 * thread's, answering as they do. */
#define HERO_POUR_UNREAD 9
#define HERO_POUR_LEFT 10
#define HERO_POUR_WAITS 11
int64_t hero_fs_pour(const char *from, const char *into, int64_t wait_ms);
int64_t hero_fs_pour_text(HeroStr text, const char *into, int64_t wait_ms);
int64_t hero_fs_pour_on(void);

/* `hero_fs_flush` (`hero_os.h`) of a file made for this compiler under a
 * private name of its own, clang's object or the linker's binary: HERO_OS_OK,
 * or HERO_OS_FAILED and `hero_fs_why` saying why. On Windows, where the
 * folder's rule lets nobody open its new files to write, the file is made again
 * by this process, whole, and flushed as it is made (defect 3472,
 * `parts/flush.c`, bound by `compiler/cli/files.hero`). */
int64_t hero_fs_flush_made(const char *path);

/* The path the system holds to its limit when `path` is handed to it, and in
 * `*units` how much of that limit it takes (M-rebel-library step 212a,
 * `parts/fs.c`, bound by `compiler/cli/path_room.hero`). Windows reads a path
 * into this process's folder and judges it whole: the answer is
 * `GetFullPathNameW`'s whole path and its UTF-16 units, which every other
 * program there counts. A POSIX kernel judges a path as it is handed over, at most PATH_MAX
 * bytes with its NUL: the answer is `path` and its bytes. `*status` is the
 * shown read's, HERO_OS_OK or HERO_OS_NOT_TEXT and its marks; `*units` is -1,
 * with "", where the system refused the question, `hero_fs_why` saying why. */
HeroStr hero_path_judged_shown(const char *path, int64_t *units, int64_t *status, int64_t *marks);

/* The most bytes such a path may take, a file's, and with `folder` nonzero a
 * folder's own, one number on every system since defect 3518: PATH_MAX less
 * one, and on Windows, whose own 259 and 247 this runtime's doors pass
 * (`parts/reach.c`), the room it keeps for a path, HERO_FS_PATH_MAX less one. */
int64_t hero_path_limit(int64_t folder);

/* The most units one part of a path may take, a name between two
 * separators: NAME_MAX bytes on a POSIX system, 255 on this Mac and on
 * Linux, and 255 UTF-16 units on Windows, NTFS's own (M-rebel-library step
 * 212g). A POSIX kernel refuses a longer part with ENAMETOOLONG however
 * short the whole path is. */
int64_t hero_path_part_limit(void);

/* A short name for `folder` on Windows, a junction to it in the system's
 * temporary folder, for a program that opens no path past MAX_PATH (defect
 * 3518, `parts/junction.c`, bound by `compiler/cli/link_deep.hero`): its whole
 * path and HERO_OS_OK, or "" and HERO_OS_FAILED with `hero_fs_why` saying why,
 * nothing left behind. Hand it a folder of the compiler's own alone, which
 * whoever cleans the temporary folder may walk into. HERO_OS_UNSUPPORTED, and
 * no reason kept, for a folder on a share, by its own spelling or a drive's
 * letter for one, which no junction leads to; and on every other system, where
 * no path is so held.
 *
 * `hero_junction_removed` takes one off by its own name and leaves what it led
 * to as it stands; HERO_OS_FAILED where the name is no junction, or the system
 * refused. */
HeroStr hero_junction_made(const char *folder, int64_t *status);
int64_t hero_junction_removed(const char *junction);

#endif
