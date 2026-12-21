/* parts/replace.c: replacing a file whose name the AUTHOR gave, whole or not
 * at all (design.md §1.12; defect 136).
 *
 * WHY THIS EXISTS. `heroes fmt --in-place` and `heroes check --apply
 * --in-place` wrote the author's source through `hero_file_write`, which is
 * `fopen(path, "wb")`: the file is emptied before a byte of the new text is
 * written. Measured 2026-09-30 on a 2 MB HFS+ image: `fmt` left 0 bytes of a
 * 62,706-byte program with 8 KB free, `check --apply` left 57,344 of the 59,312
 * bytes it meant, cut inside `return`; a SIGKILL the instant the file changed
 * left 0 bytes in 6 runs of 6, and one 40 to 100 microseconds later left
 * 1,204,224 of a 1,206,709-byte text. So the new text is written under a private name beside the
 * file, flushed to the device, and only then renamed over it: the name holds the
 * old text or the new one, never a part of either (the same kills after it: 25
 * of 25 left the old text or the new, and a kill before the rename leaves the
 * private name beside it).
 *
 * WHAT A RENAME OWES THE FILE IT REPLACES. The in-place write kept everything a
 * file is besides its bytes, because it wrote into the same file; a rename puts a
 * new one there. Measured the same day, before this part existed, the in-place
 * write kept every one of these: the mode (444, 600, 640, 755), a group other than
 * its directory's, both names of a hard link, a symbolic link and a chain of two,
 * an extended attribute, an ACL, and the file's flags (`hidden` and `nodump` on
 * Darwin, `nodump` and `noatime` on Linux). So each is carried to the new file,
 * or the rewrite is refused before anything is written:
 *
 *   - a symbolic link is followed to the file it names, and THAT file is
 *     replaced: the link stays a link (`hero_fs_landing`);
 *   - a file that could not be opened for writing is refused, as `fopen`
 *     refused it: a read-only mode, an immutable flag, an ACL that denies
 *     writing (`hero_fs_writable`). A rename needs only the DIRECTORY to be
 *     writable, so without the question it would replace what the author
 *     protected, which is exactly what `--emit-c -o` did from defect 134's
 *     repair until this one, measured;
 *   - the owner, the group, the permission bits, the flags, the ACL and the
 *     extended attributes are given to the new file before it takes the name
 *     (`hero_file_stage`), and a new file that cannot have them is removed with
 *     the old one untouched. The flags were missing from this part's first
 *     version, which lost them on both platforms (measured);
 *   - a new file that could not take the name is removed whatever it carries: a
 *     Darwin ACL denying the file's deletion refuses the rename, and carried to
 *     the copy it refused the copy's own removal too, which stayed beside the
 *     author's file until `hero_file_unstage` (measured);
 *   - a file with more than one name cannot be carried at all, since the other
 *     names would go on holding the old text; `hero_fs_links` is how the caller
 *     sees one and refuses it.
 *
 * WHAT IS NOT HERE is the policy: which questions are asked of which file, and
 * the words said when one is refused, are `compiler/cli/publish.hero`'s. This
 * part answers and does not decide.
 *
 * THE WINDOWS ARM, MEASURED ON THE BOX on 2026-09-30 (lane 136, at `2339c6a7`):
 * the compiler's own tests 947, all passed, and `surface`, `fixes` and `probe`
 * at 0 failed. `fmt --in-place` on a 16 MB NTFS volume left the file byte for
 * byte at 8, 32 and 64 KB free (ERROR_DISK_FULL, 112), where the write before
 * this part left it at 0 bytes. A read-only file and one another process holds
 * open for reading alone are refused untouched (5 and 32); a hidden, a system
 * and a hidden system file are rewritten with their attributes, where `fopen`
 * refused all three; a second name is refused; a link, to a source or as an
 * `-o`, is written through and stays a link; `-o NUL` is written into. It
 * carried the file's attributes but not its owner, its explicit ACL entries or
 * its alternate data streams: a new file there took its owner and the inherited
 * entries of its directory, which no case there measured. **Measured on the
 * box on 2026-10-08 (defect 461, clang 23.1.1, NTFS), and it was so**: a file
 * with an explicit ACE, a mark of the web and the hidden attribute came out of
 * the route with none of the three but the attribute, and one owned by the
 * Administrators group came out owned by the user. Now the stage is created
 * under the file's own owner, group and DACL (`hero_stage_security`) and put in
 * its place with `ReplaceFileW` (`hero_fs_replace_windows`), and all four are
 * kept, SDDL for SDDL; `write_file` takes the same route over a file already
 * there (`parts/write.c`). What is not tried: an owner this process may not
 * assign, which refuses the create and is told as `fchown` refused is on POSIX
 * (NOT RUN: the box has no second account), and a file's inherited ACEs under a
 * different owner, which Windows computes again (one CREATOR OWNER entry
 * differed in that shape). No kill landed inside
 * the write there: of 13 per compiler, a Git Bash watcher's came after the write
 * and the fixed delays before or after it.
 */

#include <errno.h>
#if defined(_WIN32)
#include <windows.h>
/* `GetFileSecurityW` is advapi32's (defect 461), the first door of this
 * runtime that library holds, and clang links no import library a source does
 * not ask for. Asked here, the request travels in the object (`/DEFAULTLIB`),
 * so every link of the runtime takes it with no word on any link line: a
 * program's, through the compiler, and the compiler's own from the seed.
 * Measured on the box (clang 23.1.1, lld-link): without it every program's
 * link failed, `GetFileSecurityW` undefined. */
#pragma comment(lib, "advapi32.lib")
/* FSCTL_GET_REPARSE_POINT, which reads a link's own text (`hero_fs_win_hop`). */
#include <winioctl.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <copyfile.h>
#include <membership.h>
#include <sys/acl.h>
#elif defined(__linux__)
#include <linux/fs.h>
#include <sys/ioctl.h>
#include <sys/xattr.h>
/* The type of `ioctl`'s request, read from the C library's own declaration
 * (task 3158): glibc declares `unsigned long`, musl `int`, as POSIX writes it
 * (Alpine 3.25's `<sys/ioctl.h>`, musl 1.2.6, read 2026-12-21). Every request
 * below is converted to it in the open: `FS_IOC_GETFLAGS` does not fit an
 * `int`, and the runtime's `-Werror -Wsign-conversion` refused the conversion
 * a call made silently there. The kernel reads the request's low 32 bits,
 * which the conversion keeps. Where the declaration is glibc's the cast is to
 * the macro's own type and changes nothing. */
typedef __typeof__(_Generic(ioctl, int (*)(int, int, ...): (int)0, default: (unsigned long)0)) HeroIoctlRequest;
#endif
#endif

/* Each call below clears `hero_fs_why_code` on the way in and sets it where it
 * fails; `parts/os.c` defines it. */

/* A path the runtime found, handed to Heroes as a `str`, or "" with EILSEQ,
 * negated as the runtime's own reason (`hero_os.h`, `hero_fs_why`; defect 346),
 * where its bytes are not UTF-8, which `hero_str_from_bytes` would otherwise
 * abort on: a link's target is whatever bytes somebody wrote into it. */
static HeroStr hero_fs_found_path(const char *path) {
    int64_t length = (int64_t)strlen(path);
    if (!hero_utf8_valid(path, length)) {
        hero_fs_why_code = -(int64_t)EILSEQ;
        return hero_str_from_bytes("", 0);
    }
    return hero_str_from_bytes(path, length);
}

/* `hero_fs_is_surrogate`, whether a path is a link on Windows, lives in
 * parts/fs.c since 2026-10-05, where `hero_dir_remove_tree` asks it too
 * (defect 345). */

#if defined(_WIN32)
/* A WINDOWS LINK WHOSE CHAIN ENDS AT NOTHING IS FOLLOWED BY ITS TEXT, AS
 * POSIX FOLLOWS ONE (defect d-windows-ci-4-1). The Windows arms below open a
 * link with FILE_FLAG_BACKUP_SEMANTICS, which follows every link and junction
 * to the end of the chain, and ask the system for the file found there; where
 * nothing is at that end the open fails, ERROR_FILE_NOT_FOUND (2), or
 * ERROR_PATH_NOT_FOUND (3) where a folder on the way is missing, and until
 * this repair both arms gave no answer for it. So a link to nothing was told
 * *a link to a chain of links the system cannot follow*, the words of a loop,
 * where POSIX, reading each link with `readlink`, says *a link to nothing*:
 * three of the compiler's own tests red on the CI's Windows x86-64 leg (run
 * 45654270318), a source, a `heroes new` folder and what stands at a name.
 * A loop is no such failure: Windows stops it itself, ERROR_CANT_RESOLVE_FILENAME
 * (1921), and that stays the arms' answer, no chain being followed by text
 * past one the system refused.
 *
 * Each link of the chain is read as `readlink` reads one: opened as itself,
 * FILE_FLAG_OPEN_REPARSE_POINT, and its reparse point asked with
 * FSCTL_GET_REPARSE_POINT. A symbolic link holds its target as written, a
 * relative one flagged SYMLINK_FLAG_RELATIVE and read from the folder holding
 * the link; a junction holds an absolute one. Both hold it as Windows' own
 * kernel names a file, `\??\C:\dir`, which a Win32 call takes as `C:\dir`,
 * `\??\UNC\server\share` as `\\server\share`, and any other `\??\` name, a
 * volume's GUID, behind `\\?\`. Unrun on Windows when it was written
 * (the box was off on 2026-11-25); RUN on the box on 2026-11-26 with the
 * second repair below, built by MSVC's target: the tests of
 * `module/reading.hero` and `cli/stub.hero` that hold every shape pass
 * there; whether its junction row, made by `mklink /J` and skipped where
 * none is made, ran there is unread. */
#if !defined(SYMLINK_FLAG_RELATIVE)
#define SYMLINK_FLAG_RELATIVE 0x1
#endif
#if !defined(MAXIMUM_REPARSE_DATA_BUFFER_SIZE)
#define MAXIMUM_REPARSE_DATA_BUFFER_SIZE (16 * 1024)
#endif

/* The head of REPARSE_DATA_BUFFER for a symbolic link and a junction, as
 * Microsoft documents it in `ntifs.h`, a driver kit's header that neither
 * MSVC's nor mingw-w64's `windows.h` carries: the tag, the data's length,
 * then the substitute and the print name's offsets and lengths in bytes,
 * counted from the names' buffer. A symbolic link's four bytes of flags come
 * before that buffer; a junction's buffer follows the head at once. */
typedef struct {
    DWORD tag;
    WORD data_length;
    WORD reserved;
    WORD substitute_offset;
    WORD substitute_length;
    WORD print_offset;
    WORD print_length;
} HeroReparseHead;

/* One link of a chain read by its text: where `current` names a symbolic
 * link or a junction (a reparse point that names another file, the question
 * `hero_fs_is_surrogate` asks), `current` becomes the name it holds and the
 * answer is 1. 0, `current` untouched, where it names no link, or nothing
 * the system will open as itself: the chain ends there, as it ends where
 * POSIX's `lstat` fails. -1 with `hero_fs_why` set where the link cannot be
 * read: its reparse point refused, of a kind neither link is, holding no
 * name, or one longer than HERO_FS_PATH_MAX. */
static int hero_fs_win_hop(char current[HERO_FS_PATH_MAX]) {
    wchar_t *wide = hero_win_wide(current, NULL);
    if (wide == NULL) return 0;
    HANDLE h = CreateFileW(wide, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                           FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_BACKUP_SEMANTICS, NULL);
    hero_release(wide);
    if (h == INVALID_HANDLE_VALUE) return 0;
    FILE_ATTRIBUTE_TAG_INFO kind;
    if (!GetFileInformationByHandleEx(h, FileAttributeTagInfo, &kind, sizeof kind) ||
        (kind.FileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0 || !IsReparseTagNameSurrogate(kind.ReparseTag)) {
        CloseHandle(h);
        return 0;
    }
    /* In scratch memory, not on the stack: every write through a link may
     * come here, on whatever thread it runs. */
    BYTE *data = hero_alloc(MAXIMUM_REPARSE_DATA_BUFFER_SIZE);
    DWORD got = 0;
    BOOL read = DeviceIoControl(h, FSCTL_GET_REPARSE_POINT, NULL, 0, data, (DWORD)MAXIMUM_REPARSE_DATA_BUFFER_SIZE,
                                &got, NULL);
    /* Read before `CloseHandle`, which may set the last error itself. */
    DWORD why = read ? 0 : GetLastError();
    CloseHandle(h);
    HeroReparseHead head = {0};
    size_t names = sizeof head;
    int relative = 0;
    int64_t refused = 0;
    if (!read) {
        refused = (int64_t)why;
    } else if (got < names) {
        refused = -(int64_t)ERROR_INVALID_REPARSE_DATA;
    } else {
        memcpy(&head, data, sizeof head);
        if (head.tag == IO_REPARSE_TAG_SYMLINK) {
            DWORD flags = 0;
            if (got < names + sizeof flags) {
                refused = -(int64_t)ERROR_INVALID_REPARSE_DATA;
            } else {
                memcpy(&flags, data + names, sizeof flags);
                relative = (flags & SYMLINK_FLAG_RELATIVE) != 0;
                names += sizeof flags;
            }
        } else if (head.tag != IO_REPARSE_TAG_MOUNT_POINT) {
            refused = -(int64_t)ERROR_CANT_ACCESS_FILE;
        }
    }
    size_t from = refused == 0 ? names + head.substitute_offset : 0;
    size_t size = refused == 0 ? head.substitute_length : 0;
    if (refused == 0 && (size == 0 || size % sizeof(wchar_t) != 0 || from + size > got)) {
        refused = -(int64_t)ERROR_INVALID_REPARSE_DATA;
    }
    if (refused != 0) {
        hero_release(data);
        hero_fs_why_code = refused;
        return -1;
    }
    size_t units = size / sizeof(wchar_t);
    wchar_t *text = hero_alloc((units + 1) * sizeof *text);
    memcpy(text, data + from, size);
    text[units] = 0;
    hero_release(data);
    /* The kernel's name as a Win32 call takes it. */
    const wchar_t *body = text;
    const char *lead = "";
    if (units >= 4 && wcsncmp(text, L"\\??\\", 4) == 0) {
        body = text + 4;
        if (units >= 8 && wcsncmp(body, L"UNC\\", 4) == 0) {
            body += 4;
            lead = "\\\\";
        } else if (!(units >= 6 && body[1] == L':')) {
            lead = "\\\\?\\";
        }
    }
    char target[HERO_FS_PATH_MAX];
    size_t lead_length = strlen(lead);
    memcpy(target, lead, lead_length);
    int64_t written = hero_win_name_bytes(body, target + lead_length, sizeof target - lead_length);
    hero_release(text);
    if (written < 0) {
        hero_fs_why_code = -(int64_t)ERROR_FILENAME_EXCED_RANGE;
        return -1;
    }
    size_t length = lead_length + (size_t)written;
    /* A relative target is read from the folder holding the link: the part
     * of `current` up to its last `/` or `\`, or its drive's `C:` where it
     * names a drive and no folder; one opening with a separator, from the
     * root of the link's drive. */
    size_t keep = 0;
    if (relative) {
        int drive = current[0] != '\0' && current[1] == ':';
        if (target[0] == '\\' || target[0] == '/') {
            keep = drive ? 2 : 0;
        } else {
            for (size_t i = 0; current[i] != '\0'; i += 1) {
                if (current[i] == '/' || current[i] == '\\') keep = i + 1;
            }
            if (keep == 0 && drive) keep = 2;
        }
    }
    if (keep + length >= HERO_FS_PATH_MAX) {
        hero_fs_why_code = -(int64_t)ERROR_FILENAME_EXCED_RANGE;
        return -1;
    }
    memcpy(current + keep, target, length + 1);
    return 1;
}

/* The chain of links at `path` read by its text, as POSIX's arm reads it,
 * into `current`: 1 where it ends, `current` then the name at its end; 0
 * with `hero_fs_why` set where it cannot be followed, forty deep at most,
 * the runtime then refusing with the system's number for a chain it cannot
 * resolve, ERROR_CANT_RESOLVE_FILENAME, as it refuses with ELOOP there. */
static int hero_fs_win_text_chain(const char *path, char current[HERO_FS_PATH_MAX]) {
    size_t length = strlen(path);
    if (length >= HERO_FS_PATH_MAX) {
        hero_fs_why_code = -(int64_t)ERROR_FILENAME_EXCED_RANGE;
        return 0;
    }
    memcpy(current, path, length + 1);
    for (int hops = 0; hops < 40; hops += 1) {
        int hop = hero_fs_win_hop(current);
        if (hop < 0) return 0;
        if (hop == 0) return 1;
    }
    hero_fs_why_code = -(int64_t)ERROR_CANT_RESOLVE_FILENAME;
    return 0;
}

/* Whether nothing stands at `name`, the name itself asked and no link
 * followed: the system finds no file there, or no folder on the way to it,
 * as POSIX's `lstat` fails with ENOENT. Anything else, something there or a
 * name the system will not look at, is no such answer. */
static int hero_fs_win_nothing_at(const char *name) {
    wchar_t *wide = hero_win_wide(name, NULL);
    if (wide == NULL) return 0;
    DWORD attrs = GetFileAttributesW(wide);
    /* Read before `hero_release`, which may move the last error. */
    DWORD why = attrs == INVALID_FILE_ATTRIBUTES ? GetLastError() : 0;
    hero_release(wide);
    return attrs == INVALID_FILE_ATTRIBUTES && (why == ERROR_FILE_NOT_FOUND || why == ERROR_PATH_NOT_FOUND);
}

/* WHETHER THE SYSTEM'S REFUSAL TO FOLLOW A CHAIN IS A CHAIN THAT ENDS AT
 * NOTHING, WHATEVER NUMBER IT GAVE (defect d-windows-ci-4-1, its second
 * repair). Windows fixes a link's kind when it is made, a file's or a
 * folder's (`hero_fs_symlink` below), and a link made to a link whose chain
 * then ended at nothing is a file's whatever the link it names is: the
 * compiler's own tests make `via`, a file's link, to `to-gone`, a folder's
 * link whose folder was removed. Windows' open of that chain failed with
 * neither ERROR_FILE_NOT_FOUND nor ERROR_PATH_NOT_FOUND, the two numbers the
 * arms below read as nothing at the end, so `via` was told *a link to a
 * chain of links the system cannot follow* on the CI's Windows x86-64 leg
 * (run 45809762298), while in the same run a file's link to a file's link to
 * nothing and a folder's link to nothing were told *a link to nothing*, which
 * only one of the two numbers gives. Measured on the box on 2026-11-26 (a
 * probe opening each shape as these arms do): a file's link to a folder's
 * link to nothing fails with ERROR_ACCESS_DENIED (5), a folder's link to a
 * file's link to nothing with ERROR_DIRECTORY (267), a link to nothing and a
 * file's link to a file's link to nothing with ERROR_FILE_NOT_FOUND (2), a
 * loop with ERROR_CANT_RESOLVE_FILENAME (1921); a file's link to a folder's
 * link to a folder that is there fails with 5 as well, and a folder's link to
 * a folder's link to one opens. Every link opens as itself
 * (FILE_FLAG_OPEN_REPARSE_POINT), and `GetFileAttributesW` of a name where
 * nothing stands fails with 2.
 *
 * So a refusal with any other number asks the chain's text: where it ends at
 * a name where nothing stands, the chain ends at nothing, as POSIX's
 * `readlink` finds it, and that name is the landing; where it ends at
 * something that stands, or cannot be read, the system's refusal is the
 * answer with its own number, since the runtime never writes through a chain
 * the system will not follow to a file that is there (a symbolic link
 * evaluation policy's refusal among them). A loop keeps the system's
 * ERROR_CANT_RESOLVE_FILENAME (1921). `current` is the chain's end where the
 * answer is 1; `hero_fs_why` is left as it was either way. */
static int hero_fs_win_ends_at_nothing(const char *path, char current[HERO_FS_PATH_MAX]) {
    int64_t kept = hero_fs_why_code;
    int ends = hero_fs_win_text_chain(path, current) && hero_fs_win_nothing_at(current);
    hero_fs_why_code = kept;
    return ends;
}
#endif

/* The file a write to `path` lands in: `path` itself, or, where `path` is a
 * symbolic link, the file its chain of links finally names, which need not
 * exist yet, so a dangling link is written through and creates what it names, as
 * `fopen` did. A relative target is read from the directory holding the link.
 * "" with `hero_fs_why` set where the chain cannot be followed: forty links deep
 * (ELOOP, the limit Linux itself stops at), or longer than HERO_FS_PATH_MAX.
 * Windows asks its own open of the chain first, which answers a loop by
 * itself, and reads a chain that ends at nothing by its text, the same forty
 * deep (`hero_fs_win_text_chain`, defect d-windows-ci-4-1): where the open
 * finds nothing at the end, and where it refuses for another reason and the
 * text ends at a name where nothing stands (`hero_fs_win_ends_at_nothing`).
 *
 * Only the LAST part of the path is followed. A link among the directories on
 * the way is the kernel's to follow, and it follows it the same way for the
 * private name beside the landing, so the rename stays inside one directory and
 * therefore on one volume. */
HeroStr hero_fs_landing(const char *path) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    if (!hero_fs_is_surrogate(path)) return hero_fs_found_path(path);
    HANDLE h = CreateFileA(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        DWORD e = GetLastError();
        char current[HERO_FS_PATH_MAX];
        /* Nothing at the chain's end: read by its text (defect d-windows-ci-4-1). */
        if (e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND) {
            if (!hero_fs_win_text_chain(path, current)) return hero_str_from_bytes("", 0);
            return hero_fs_found_path(current);
        }
        /* Another refusal whose chain's text ends at nothing (defect
         * d-windows-ci-4-1): the name at its end. */
        if (hero_fs_win_ends_at_nothing(path, current)) return hero_fs_found_path(current);
        hero_fs_why_code = (int64_t)e;
        return hero_str_from_bytes("", 0);
    }
    /* WIDE, and carried back as the listing carries a name (parts/codepage.c):
     * the narrow door answered a target holding a surrogate standing alone
     * as U+FFFD under the UTF-8 code page, valid text naming a file that is
     * not there, which the write below then made beside the link (defect
     * 238). As bytes it is not UTF-8, and `hero_fs_found_path` refuses it as
     * Linux's arm refuses a target whose bytes are not. */
    wchar_t final[HERO_FS_PATH_MAX];
    DWORD got = GetFinalPathNameByHandleW(h, final, (DWORD)HERO_FS_PATH_MAX, FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
    if (got == 0 || got >= (DWORD)HERO_FS_PATH_MAX) {
        hero_fs_why_code = got == 0 ? (int64_t)GetLastError() : -(int64_t)ERROR_FILENAME_EXCED_RANGE;
        CloseHandle(h);
        return hero_str_from_bytes("", 0);
    }
    CloseHandle(h);
    /* `\\?\C:\dir\name` for a path on a drive: the prefix goes, so the name
     * reads as the author writes one. A UNC or volume path keeps it. */
    const wchar_t *at = final;
    if (got > 6 && wcsncmp(final, L"\\\\?\\", 4) == 0 && final[5] == L':') at = final + 4;
    int64_t length = 0;
    char *bytes = hero_win_bytes(at, &length);
    HeroStr found = hero_fs_found_path(bytes);
    hero_release(bytes);
    return found;
#else
    char current[HERO_FS_PATH_MAX];
    size_t length = strlen(path);
    if (length >= sizeof current) {
        hero_fs_why_code = -(int64_t)ENAMETOOLONG;
        return hero_str_from_bytes("", 0);
    }
    memcpy(current, path, length + 1);
    for (int hops = 0; hops < 40; hops += 1) {
        struct stat info;
        /* Not there, or not a link: this is where the write lands. A path
         * that cannot be asked about at all lands here too, and the write
         * itself then says why. */
        if (lstat(current, &info) != 0 || !S_ISLNK(info.st_mode)) return hero_fs_found_path(current);
        char target[HERO_FS_PATH_MAX];
        ssize_t got = readlink(current, target, sizeof target - 1);
        if (got < 0) {
            hero_fs_why_code = (int64_t)errno;
            return hero_str_from_bytes("", 0);
        }
        if ((size_t)got >= sizeof target - 1) {
            hero_fs_why_code = -(int64_t)ENAMETOOLONG;
            return hero_str_from_bytes("", 0);
        }
        target[got] = '\0';
        if (target[0] == '/') {
            memcpy(current, target, (size_t)got + 1);
            continue;
        }
        char *slash = strrchr(current, '/');
        size_t keep = slash == NULL ? 0 : (size_t)(slash - current) + 1;
        if (keep + (size_t)got >= sizeof current) {
            hero_fs_why_code = -(int64_t)ENAMETOOLONG;
            return hero_str_from_bytes("", 0);
        }
        memcpy(current + keep, target, (size_t)got + 1);
    }
    hero_fs_why_code = -(int64_t)ELOOP;
    return hero_str_from_bytes("", 0);
#endif
}

/* THE PLACE A PATH NAMES, AS THE FILESYSTEM RESOLVES IT (defect 2474): its
 * absolute path, every symbolic link on the way followed, a folder's as well
 * as the last part's, so a question of its folders' names is asked of where
 * a write through it lands and never of how it was spelled. Until it,
 * `compiler/cli/placed_files.hero` asked the letters alone, and `-o lnk/out.c`,
 * `lnk` a link to `heroes.packages/`, wrote into a placed tree at exit 0, as
 * a relative `-o` did from a folder inside one (measured on this Mac).
 *
 * `hero_fs_landing` follows the LAST part alone; this follows every part,
 * and `..` after a link is read as the kernel reads it, from the link's
 * target: `lnk/..` is the folder holding `heroes.packages/`, never the one
 * holding `lnk`. The parts after the last one that is there are written as
 * the path writes them, a separator before each, so a file not made yet has
 * a place: being nothing yet, they hold no link. A dangling link is followed
 * as `hero_fs_landing` follows one, since a write through it creates what it
 * names, forty deep at most (ELOOP). Separators at the end say nothing a
 * place has, and the caller keeps its own.
 *
 * The answer is the shown read's (`hero_bytes_shown`, parts/os.c): HERO_OS_OK
 * and the place, HERO_OS_NOT_TEXT and its marks where its bytes are not UTF-8,
 * a link's target holding whatever bytes were written into it. HERO_OS_FAILED
 * and "", `hero_fs_why` saying why, where the place cannot be resolved: an
 * empty path, a loop of links, a folder on the way that cannot be searched, a
 * path past HERO_FS_PATH_MAX. On POSIX each of those is a path the kernel's
 * own walk refuses at a write as well, which the caller's test holds where a
 * loop can be made.
 *
 * POSIX asks `realpath`, the C library's own walk, of the longest part of the
 * path that is there. Windows opens that part as `hero_fs_landing` opens a
 * link, FILE_FLAG_BACKUP_SEMANTICS following every link and junction, and asks
 * `GetFinalPathNameByHandleW`; a device, `NUL`, has no folders and answers as
 * it is written; a dangling link there is followed by its text, as
 * `hero_fs_landing`'s Windows arm follows one, forty deep at most
 * (ERROR_CANT_RESOLVE_FILENAME, the runtime's refusal), and a loop is the
 * open's own refusal. Until defect d-windows-ci-4-1 a dangling link there was
 * no answer, as that arm gave none; and until its second repair, one whose
 * open the system refused with another number than nothing found, a file's
 * link to a folder's link to nothing (`hero_fs_win_ends_at_nothing`). Run
 * on the box on 2026-11-26: `module/reading.hero`'s test asks this door of a
 * link to a folder that is gone, a file's link to a folder's link to nothing,
 * the converse and two loops, and passes there. */

/* `path` with its separators at the end taken away, the root's own kept:
 * `/`, and on Windows `\` and `C:\`. */
static void hero_fs_unslashed(char *path) {
    size_t n = strlen(path);
#if defined(_WIN32)
    while (n > 1 && (path[n - 1] == '/' || path[n - 1] == '\\') && !(n == 3 && path[1] == ':')) path[--n] = '\0';
#else
    while (n > 1 && path[n - 1] == '/') path[--n] = '\0';
#endif
}

/* Where `path`'s last separator stands, NULL where it holds none. */
static char *hero_fs_last_separator(char *path) {
    char *slash = strrchr(path, '/');
#if defined(_WIN32)
    char *back = strrchr(path, '\\');
    if (back != NULL && (slash == NULL || back > slash)) slash = back;
#endif
    return slash;
}

/* `found`, the resolved part, and `tail`, the parts not there yet, as one
 * shown answer; the root's own separator never doubled. */
static HeroStr hero_fs_joined_shown(const char *found, const char *tail, int64_t *status, int64_t *marks) {
    char whole[HERO_FS_PATH_MAX];
    size_t f = strlen(found);
    size_t t = strlen(tail);
    if (f > 0 && t > 0 && (found[f - 1] == '/' || found[f - 1] == '\\')) f -= 1;
    if (f + t >= sizeof whole) {
        hero_fs_why_code = -(int64_t)ENAMETOOLONG;
        *status = HERO_OS_FAILED;
        return hero_str_from_bytes("", 0);
    }
    memcpy(whole, found, f);
    memcpy(whole + f, tail, t + 1);
    return hero_bytes_shown(whole, (int64_t)(f + t), status, marks);
}

HeroStr hero_fs_resolved_shown(const char *path, int64_t *status, int64_t *marks) {
    hero_fs_why_code = 0;
    *marks = 0;
    *status = HERO_OS_FAILED;
    char pending[HERO_FS_PATH_MAX];
    char tail[HERO_FS_PATH_MAX];
    size_t length = strlen(path);
    if (length == 0 || length >= sizeof pending) {
        hero_fs_why_code = length == 0 ? -(int64_t)ENOENT : -(int64_t)ENAMETOOLONG;
        return hero_str_from_bytes("", 0);
    }
    memcpy(pending, path, length + 1);
    tail[0] = '\0';
    size_t tail_length = 0;
#if defined(_WIN32)
    const char separator = '\\';
#else
    const char separator = '/';
#endif
    int hops = 0;
    for (;;) {
        hero_fs_unslashed(pending);
#if defined(_WIN32)
        HANDLE h = CreateFileA(pending, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                               OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
        if (h != INVALID_HANDLE_VALUE) {
            /* A device has no folders: `NUL` answers as it is written. */
            if (GetFileType(h) != FILE_TYPE_DISK) {
                CloseHandle(h);
                return hero_fs_joined_shown(pending, tail, status, marks);
            }
            wchar_t final[HERO_FS_PATH_MAX];
            DWORD got = GetFinalPathNameByHandleW(h, final, (DWORD)HERO_FS_PATH_MAX, FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
            if (got == 0 || got >= (DWORD)HERO_FS_PATH_MAX) {
                hero_fs_why_code = got == 0 ? (int64_t)GetLastError() : -(int64_t)ERROR_FILENAME_EXCED_RANGE;
                CloseHandle(h);
                return hero_str_from_bytes("", 0);
            }
            CloseHandle(h);
            /* `\\?\C:\dir` as `hero_fs_landing` reads it: the prefix goes
             * for a path on a drive, a UNC or volume path keeps it. */
            const wchar_t *at = final;
            if (got > 6 && wcsncmp(final, L"\\\\?\\", 4) == 0 && final[5] == L':') at = final + 4;
            int64_t bytes_length = 0;
            char *bytes = hero_win_bytes(at, &bytes_length);
            HeroStr shown = hero_fs_joined_shown(bytes, tail, status, marks);
            hero_release(bytes);
            return shown;
        }
        DWORD e = GetLastError();
        /* Another refusal is the answer, but where the chain's text at
         * `pending` ends at nothing (defect d-windows-ci-4-1, beside
         * `hero_fs_landing`'s arm). */
        char end[HERO_FS_PATH_MAX];
        if (e != ERROR_FILE_NOT_FOUND && e != ERROR_PATH_NOT_FOUND && !hero_fs_win_ends_at_nothing(pending, end)) {
            hero_fs_why_code = (int64_t)e;
            return hero_str_from_bytes("", 0);
        }
        /* A dangling link: its target takes its place, read by its text from
         * the folder holding the link, as the POSIX arm reads one (defect
         * d-windows-ci-4-1; until then no answer). */
        int hop = hero_fs_win_hop(pending);
        if (hop < 0) return hero_str_from_bytes("", 0);
        if (hop > 0) {
            hops += 1;
            if (hops > 40) {
                hero_fs_why_code = -(int64_t)ERROR_CANT_RESOLVE_FILENAME;
                return hero_str_from_bytes("", 0);
            }
            continue;
        }
#else
        char found[HERO_FS_PATH_MAX];
        if (realpath(pending, found) != NULL) return hero_fs_joined_shown(found, tail, status, marks);
        int e = errno;
        if (e != ENOENT && e != ENOTDIR) {
            hero_fs_why_code = (int64_t)e;
            return hero_str_from_bytes("", 0);
        }
        struct stat info;
        if (lstat(pending, &info) == 0 && S_ISLNK(info.st_mode)) {
            /* A dangling link: its target takes its place, read from the
             * folder holding the link where it is relative. */
            hops += 1;
            if (hops > 40) {
                hero_fs_why_code = -(int64_t)ELOOP;
                return hero_str_from_bytes("", 0);
            }
            char target[HERO_FS_PATH_MAX];
            ssize_t got = readlink(pending, target, sizeof target - 1);
            if (got < 0) {
                hero_fs_why_code = (int64_t)errno;
                return hero_str_from_bytes("", 0);
            }
            if ((size_t)got >= sizeof target - 1) {
                hero_fs_why_code = -(int64_t)ENAMETOOLONG;
                return hero_str_from_bytes("", 0);
            }
            target[got] = '\0';
            char *slash = strrchr(pending, '/');
            size_t keep = target[0] == '/' || slash == NULL ? 0 : (size_t)(slash - pending) + 1;
            if (keep + (size_t)got >= sizeof pending) {
                hero_fs_why_code = -(int64_t)ENAMETOOLONG;
                return hero_str_from_bytes("", 0);
            }
            memcpy(pending + keep, target, (size_t)got + 1);
            continue;
        }
#endif
        /* Not there: its last part goes before the tail, and the folder
         * holding it is asked. The working folder and a root that are not
         * there leave nothing to ask. */
        char *slash = hero_fs_last_separator(pending);
        const char *last = slash == NULL ? pending : slash + 1;
        size_t last_length = strlen(last);
        if (last_length == 0 || strcmp(pending, ".") == 0) {
            hero_fs_why_code = (int64_t)e;
            return hero_str_from_bytes("", 0);
        }
        if (1 + last_length + tail_length >= sizeof tail) {
            hero_fs_why_code = -(int64_t)ENAMETOOLONG;
            return hero_str_from_bytes("", 0);
        }
        memmove(tail + 1 + last_length, tail, tail_length + 1);
        tail[0] = separator;
        memcpy(tail + 1, last, last_length);
        tail_length += 1 + last_length;
        if (slash == NULL) {
            memcpy(pending, ".", 2);
        } else if (slash == pending) {
            slash[1] = '\0';
#if defined(_WIN32)
        } else if (slash == pending + 2 && pending[1] == ':') {
            slash[1] = '\0';
#endif
        } else {
            *slash = '\0';
        }
    }
}

/* What is at `path`: the LINK itself where it is one, as `lstat` answers.
 * HERO_FS_OTHER is what is neither a file, a directory nor a link: a device, a
 * FIFO, a socket, on Windows `NUL`. HERO_FS_UNKNOWN when the question itself
 * failed, with `hero_fs_why` saying why. */
/* WHAT A NAME IS ON ITS DEVICE, WHATEVER IT IS CALLED (defect
 * d-lane-blocking-small2-2): the device and the file's number on it, every
 * link followed, as text; "" where the system will not say, `hero_fs_why`
 * saying why. A program's catalogue naming one folder twice, `../lib` and
 * `/abs/lib`, through a link, in another case on a volume that folds case,
 * or through macOS's `/System/Volumes/Data` firmlink, which `realpath`
 * answers as another place (measured on this Mac), names one folder by this
 * answer and by no spelling; a bind mount on Linux answers its source's
 * pair (read, unrun). Windows opens the name as `hero_fs_kind` does and asks
 * the volume's serial and the file's 128-bit id, `FileIdInfo`, which ReFS
 * needs, and the 64-bit index where the volume answers none (unrun there). */
HeroStr hero_fs_identity(const char *path) {
    hero_fs_why_code = 0;
    char text[96];
    int written = -1;
#if defined(_WIN32)
    HANDLE h = CreateFileA(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        hero_fs_why_code = (int64_t)GetLastError();
        return hero_str_from_bytes("", 0);
    }
    FILE_ID_INFO id;
    BY_HANDLE_FILE_INFORMATION info;
    if (GetFileInformationByHandleEx(h, FileIdInfo, &id, sizeof id)) {
        written = snprintf(text, sizeof text, "%016llx:", (unsigned long long)id.VolumeSerialNumber);
        for (int i = 15; i >= 0; i -= 1) {
            written += snprintf(text + written, sizeof text - (size_t)written, "%02x", (unsigned)id.FileId.Identifier[i]);
        }
    } else if (GetFileInformationByHandle(h, &info)) {
        written = snprintf(text, sizeof text, "%08lx:%08lx%08lx", (unsigned long)info.dwVolumeSerialNumber,
                           (unsigned long)info.nFileIndexHigh, (unsigned long)info.nFileIndexLow);
    }
    /* Read before `CloseHandle`, which may set the last error itself. */
    DWORD why = written < 0 ? GetLastError() : 0;
    CloseHandle(h);
    if (written < 0) {
        hero_fs_why_code = (int64_t)why;
        return hero_str_from_bytes("", 0);
    }
#else
    struct stat info;
    if (stat(path, &info) != 0) {
        hero_fs_why_code = (int64_t)errno;
        return hero_str_from_bytes("", 0);
    }
    written = snprintf(text, sizeof text, "%llx:%llx", (unsigned long long)info.st_dev, (unsigned long long)info.st_ino);
#endif
    return hero_str_from_bytes(text, (int64_t)written);
}

int64_t hero_fs_kind(const char *path) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    if (hero_fs_is_surrogate(path)) return HERO_FS_LINK;
    /* Opened for no access at all, which asks nothing of the file's own
     * permissions: a handle's type is what tells `NUL` from a file, where the
     * attributes do not. */
    HANDLE h = CreateFileA(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        DWORD e = GetLastError();
        if (e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND) return HERO_FS_ABSENT;
        hero_fs_why_code = (int64_t)e;
        return HERO_FS_UNKNOWN;
    }
    DWORD type = GetFileType(h);
    BY_HANDLE_FILE_INFORMATION info;
    BOOL known = type == FILE_TYPE_DISK && GetFileInformationByHandle(h, &info);
    /* Read before `CloseHandle`, which may set the thread's last error
     * itself (`parts/run.c` measured a success setting it to 0): a reason is
     * the failed call's (defect d-lane-blocking-small2-1's class). */
    DWORD why = known ? 0 : GetLastError();
    CloseHandle(h);
    if (type != FILE_TYPE_DISK) return HERO_FS_OTHER;
    if (!known) {
        hero_fs_why_code = (int64_t)why;
        return HERO_FS_UNKNOWN;
    }
    return (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 ? HERO_FS_DIRECTORY : HERO_FS_FILE;
#else
    struct stat info;
    if (lstat(path, &info) != 0) {
        if (errno == ENOENT) return HERO_FS_ABSENT;
        hero_fs_why_code = (int64_t)errno;
        return HERO_FS_UNKNOWN;
    }
    if (S_ISLNK(info.st_mode)) return HERO_FS_LINK;
    if (S_ISREG(info.st_mode)) return HERO_FS_FILE;
    if (S_ISDIR(info.st_mode)) return HERO_FS_DIRECTORY;
    return HERO_FS_OTHER;
#endif
}

/* What a name `hero_fs_kind` calls HERO_FS_OTHER is (defect 2572, declared in
 * `hero_compiler.h`): the compiler tells an author what stands where a file
 * was wanted, and *a name that is neither a folder, a file nor a link* named
 * no thing the author could look for. The name itself is asked and no link
 * followed, and nothing is opened for reading: `lstat` on POSIX, and on
 * Windows a handle opened for no access at all, as `hero_fs_kind` opens one,
 * whose type tells a device (`NUL`, `CON`) and a pipe. */
int64_t hero_fs_special(const char *path) {
#if defined(_WIN32)
    if (hero_fs_is_surrogate(path)) return HERO_FS_OTHER;
    HANDLE h = CreateFileA(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (h == INVALID_HANDLE_VALUE) return HERO_FS_OTHER;
    DWORD type = GetFileType(h);
    CloseHandle(h);
    if (type == FILE_TYPE_CHAR) return HERO_FS_DEVICE;
    if (type == FILE_TYPE_PIPE) return HERO_FS_FIFO;
    return HERO_FS_OTHER;
#else
    struct stat info;
    if (lstat(path, &info) != 0) return HERO_FS_OTHER;
    if (S_ISFIFO(info.st_mode)) return HERO_FS_FIFO;
    if (S_ISSOCK(info.st_mode)) return HERO_FS_SOCKET;
    if (S_ISCHR(info.st_mode) || S_ISBLK(info.st_mode)) return HERO_FS_DEVICE;
    return HERO_FS_OTHER;
#endif
}

/* How many names the file at `path` has, following a link: 1 for an ordinary
 * file, more for one with hard links. -1 where it cannot be asked. */
int64_t hero_fs_links(const char *path) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    HANDLE h = CreateFileA(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        hero_fs_why_code = (int64_t)GetLastError();
        return -1;
    }
    BY_HANDLE_FILE_INFORMATION info;
    BOOL known = GetFileInformationByHandle(h, &info);
    if (!known) hero_fs_why_code = (int64_t)GetLastError();
    CloseHandle(h);
    return known ? (int64_t)info.nNumberOfLinks : -1;
#else
    struct stat info;
    if (stat(path, &info) != 0) {
        hero_fs_why_code = (int64_t)errno;
        return -1;
    }
    return (int64_t)info.st_nlink;
#endif
}

/* Could the file at `path` be opened for writing (the question `fopen(path,
 * "wb")` asked of it) without emptying it? 1 or 0, and `hero_fs_why` says why
 * not. ETXTBSY is a yes: it says a program is running from the file, which a
 * rename replaces without touching the running image, and it is what a binary
 * rebuilt under its own `-o` meets on Linux. */
int64_t hero_fs_writable(const char *path) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    HANDLE h = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        hero_fs_why_code = (int64_t)GetLastError();
        return 0;
    }
    CloseHandle(h);
    return 1;
#else
    int fd = open(path, O_WRONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) {
        if (errno == ETXTBSY) return 1;
        hero_fs_why_code = (int64_t)errno;
        return 0;
    }
    close(fd);
    return 1;
#endif
}

#if !defined(_WIN32)
/* The new file's bytes and metadata on the device before its name moves: a
 * rename that reached the disk ahead of the data it names is a file of zeros
 * after a power cut, on the filesystems that delay allocation. Darwin's plain
 * `fsync` leaves the drive free to reorder, so the barrier is asked for there,
 * and a filesystem that does not know it (a network one) gets `fsync`. A
 * filesystem that cannot flush at all (EINVAL, ENOTSUP) has nothing this can
 * ask of it, and the write goes on without the promise. NOT RUN: a power cut is
 * not something this Mac can be asked for; the calls are what POSIX and
 * Darwin's `fcntl(2)` document for this order. */
static int hero_stage_flush(int fd) {
#if defined(__APPLE__) && defined(F_BARRIERFSYNC)
    if (fcntl(fd, F_BARRIERFSYNC) == 0) return 0;
#endif
    if (fsync(fd) == 0) return 0;
    return errno == EINVAL || errno == ENOTSUP ? 0 : -1;
}

#if defined(__linux__)
/* Attributes that are about a file's BYTES and not about the file, which the
 * kernel itself does not keep across a write in place (file capabilities:
 * `cap_inode_killpriv`) or that vouch for the old bytes alone (the integrity
 * module's hash and its HMAC): the new bytes are not carried what was said of
 * the old ones (the head of `hero_stage_attributes`). */
static int hero_stage_bound_to_bytes(const char *name) {
    return strcmp(name, "security.capability") == 0 || strcmp(name, "security.ima") == 0 ||
           strcmp(name, "security.evm") == 0;
}

/* Whether the new file, open at `fd`, already holds exactly `value` of
 * `size` bytes under `name`: what its creation gave it, which is then no
 * change. */
static int hero_stage_has_value(int fd, const char *name, const char *value, ssize_t size) {
    ssize_t held = fgetxattr(fd, name, NULL, 0);
    if (held != size) return 0;
    if (size == 0) return 1;
    char *now = hero_alloc((size_t)size);
    ssize_t got = fgetxattr(fd, name, now, (size_t)size);
    int same = got == size && memcmp(now, value, (size_t)size) == 0;
    hero_release(now);
    return same;
}
#endif

/* The ACL and the extended attributes of `like`, given to the new file. */
static int64_t hero_stage_attributes(int fd, const char *like) {
#if defined(__APPLE__)
    int from = open(like, O_RDONLY | O_CLOEXEC);
    if (from < 0) {
        hero_fs_why_code = (int64_t)errno;
        return HERO_STAGE_ATTRIBUTES;
    }
    int copied = fcopyfile(from, fd, NULL, COPYFILE_ACL | COPYFILE_XATTR);
    if (copied != 0) hero_fs_why_code = (int64_t)errno;
    close(from);
    return copied == 0 ? HERO_STAGE_DONE : HERO_STAGE_ATTRIBUTES;
#elif defined(__linux__)
    /* Linux keeps a POSIX ACL as the extended attribute
     * `system.posix_acl_access`, so copying every attribute copies it. The
     * `security.` namespace is the security module's (SELinux, Smack), and it
     * is the one place where the new file is not a blank: it was labelled at
     * its creation, by the module's own rule for a new file in that directory,
     * and an in-place write would have kept the OLD file's label. So a label
     * is carried or the rewrite is refused (defect 463, measured on Fedora 44,
     * SELinux enforcing, 2026-10-08): the same rule as every other attribute,
     * where this arm skipped any `security.` attribute it could not set, so
     * that a policy could not make every rewrite impossible, and a process
     * the policy confined, rewriting a file another SELinux user had labelled,
     * left `unconfined_u:object_r:user_tmp_t:s0` as `user_u:object_r:
     * user_home_t:s0` in silence through both doors. What a policy forbids is
     * not an excuse to change the label, it is a reason to write in place,
     * which keeps it: HERO_STAGE_ATTRIBUTES is what `hero_file_write` answers
     * by writing in place (`parts/write.c`) and the publish route by refusing
     * with the file untouched (`compiler/cli/publish.hero`). The one thing a
     * refused set does not refuse is a new file that already HAS the old
     * file's value, the common case of a directory whose default label is the
     * file's.
     *
     * NOT CARRIED, and not refused: the names `hero_stage_bound_to_bytes`
     * lists, which are about the bytes and not about the file, so an in-place
     * write drops them too (measured: the kernel drops `security.capability`
     * on a write, and this arm, running as root, had been giving it to the
     * new bytes). Every other attribute is carried or the rewrite is refused. */
    int from = open(like, O_RDONLY | O_CLOEXEC);
    if (from < 0) {
        hero_fs_why_code = (int64_t)errno;
        return HERO_STAGE_ATTRIBUTES;
    }
    int64_t step = HERO_STAGE_DONE;
    ssize_t room = flistxattr(from, NULL, 0);
    if (room < 0) {
        /* A filesystem with no attributes has none to carry. */
        if (errno != ENOTSUP) {
            hero_fs_why_code = (int64_t)errno;
            step = HERO_STAGE_ATTRIBUTES;
        }
        close(from);
        return step;
    }
    char *names = room > 0 ? hero_alloc((size_t)room) : NULL;
    ssize_t listed = room > 0 ? flistxattr(from, names, (size_t)room) : 0;
    if (listed < 0) {
        hero_fs_why_code = (int64_t)errno;
        step = HERO_STAGE_ATTRIBUTES;
        listed = 0;
    }
    for (ssize_t at = 0; at < listed && step == HERO_STAGE_DONE;) {
        const char *name = names + at;
        size_t name_length = strlen(name);
        at += (ssize_t)name_length + 1;
        if (hero_stage_bound_to_bytes(name)) continue;
        ssize_t size = fgetxattr(from, name, NULL, 0);
        if (size < 0) {
            hero_fs_why_code = (int64_t)errno;
            step = HERO_STAGE_ATTRIBUTES;
            break;
        }
        char *value = hero_alloc(size > 0 ? (size_t)size : 1);
        ssize_t read_back = size > 0 ? fgetxattr(from, name, value, (size_t)size) : 0;
        int why = errno;
        if (read_back < 0 || fsetxattr(fd, name, value, (size_t)read_back, 0) != 0) {
            if (read_back >= 0) why = errno;
            if (strncmp(name, "security.", 9) != 0 || read_back < 0 || !hero_stage_has_value(fd, name, value, read_back)) {
                hero_fs_why_code = (int64_t)why;
                step = HERO_STAGE_ATTRIBUTES;
            }
        }
        hero_release(value);
    }
    if (names != NULL) hero_release(names);
    close(from);
    return step;
#else
    (void)fd;
    (void)like;
    return HERO_STAGE_DONE;
#endif
}

/* The file's own flags, given to the new file: measured 2026-09-30 on this
 * Mac, `chflags hidden` and `chflags nodump` both survived the in-place write
 * and both were lost by this part's first version, which carried everything
 * else. Carried are the flags an owner sets that say how the file is TREATED,
 * and no flag that says how its bytes are STORED, which is the filesystem's to
 * decide for a new file: Darwin's `compressed` given to a file written without
 * compression would read as garbage. Immutable and append-only are not among
 * them because such a file was refused before a byte was written
 * (`hero_fs_writable`: `open` for writing answers EPERM on both). A filesystem
 * that keeps no flags has none to carry; one that keeps them and refuses them
 * to the new file is a refusal like any other. */
#if defined(__APPLE__)
#define HERO_CARRIED_FLAGS (UF_NODUMP | UF_OPAQUE | UF_HIDDEN)

static int64_t hero_stage_flags(int fd, const struct stat *old, const struct stat *now) {
    if ((old->st_flags & HERO_CARRIED_FLAGS) == (now->st_flags & HERO_CARRIED_FLAGS)) return HERO_STAGE_DONE;
    if (fchflags(fd, (now->st_flags & ~(uint32_t)HERO_CARRIED_FLAGS) | (old->st_flags & HERO_CARRIED_FLAGS)) == 0) {
        return HERO_STAGE_DONE;
    }
    hero_fs_why_code = (int64_t)errno;
    return HERO_STAGE_FLAGS;
}
#elif defined(__linux__)
/* `chattr`'s d, A and S: no dump, no access time, synchronous updates. */
#define HERO_CARRIED_FLAGS (FS_NODUMP_FL | FS_NOATIME_FL | FS_SYNC_FL)

static int64_t hero_stage_flags(int fd, const char *like) {
    int from = open(like, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (from < 0) {
        hero_fs_why_code = (int64_t)errno;
        return HERO_STAGE_FLAGS;
    }
    int old = 0;
    int asked = ioctl(from, (HeroIoctlRequest)FS_IOC_GETFLAGS, &old);
    int why = errno;
    close(from);
    if (asked != 0) {
        if (why == ENOTTY || why == EOPNOTSUPP || why == EINVAL || why == ENOSYS) return HERO_STAGE_DONE;
        hero_fs_why_code = (int64_t)why;
        return HERO_STAGE_FLAGS;
    }
    int wanted = old & HERO_CARRIED_FLAGS;
    if (wanted == 0) return HERO_STAGE_DONE;
    int now = 0;
    if (ioctl(fd, (HeroIoctlRequest)FS_IOC_GETFLAGS, &now) != 0) {
        hero_fs_why_code = (int64_t)errno;
        return HERO_STAGE_FLAGS;
    }
    if ((now & HERO_CARRIED_FLAGS) == wanted) return HERO_STAGE_DONE;
    int given = (now & ~HERO_CARRIED_FLAGS) | wanted;
    if (ioctl(fd, (HeroIoctlRequest)FS_IOC_SETFLAGS, &given) == 0) return HERO_STAGE_DONE;
    hero_fs_why_code = (int64_t)errno;
    return HERO_STAGE_FLAGS;
}
#endif

/* Everything after the create, on the open file: the bytes, then who owns it
 * and what it permits, then its flags, its ACL and its extended attributes,
 * then the flush. Owner and group first, because a
 * `fchown` may clear the set-id bits the `fchmod` after it restores; and only
 * where they differ, because a user who is not a member of the group a new file
 * inherited cannot even set it to itself. */
static int64_t hero_stage_fill(int fd, HeroStr text, const char *like) {
    const char *bytes = hero_str_cstr(text);
    int64_t left = hero_str_len(text);
    while (left > 0) {
        size_t chunk = left > (int64_t)(1 << 30) ? (size_t)(1 << 30) : (size_t)left;
        ssize_t put = write(fd, bytes, chunk);
        if (put < 0) {
            if (errno == EINTR) continue;
            hero_fs_why_code = (int64_t)errno;
            return HERO_STAGE_WRITE;
        }
        bytes += put;
        left -= (int64_t)put;
    }
    if (like[0] != '\0') {
        struct stat old;
        struct stat now;
        if (stat(like, &old) != 0 || fstat(fd, &now) != 0) {
            hero_fs_why_code = (int64_t)errno;
            return HERO_STAGE_OWNER;
        }
        /* `fchown` and `fchmod` asked again where a signal interrupts them,
         * which Darwin's chown(2) and chmod(2) list (defect 3116). */
        int owned = 0;
        if (now.st_uid != old.st_uid || now.st_gid != old.st_gid) {
            do owned = fchown(fd, old.st_uid, old.st_gid); while (owned != 0 && errno == EINTR);
        }
        if (owned != 0) {
            hero_fs_why_code = (int64_t)errno;
            return HERO_STAGE_OWNER;
        }
        int moded;
        do moded = fchmod(fd, old.st_mode & 07777); while (moded != 0 && errno == EINTR);
        if (moded != 0) {
            hero_fs_why_code = (int64_t)errno;
            return HERO_STAGE_MODE;
        }
#if defined(__APPLE__)
        int64_t flagged = hero_stage_flags(fd, &old, &now);
#elif defined(__linux__)
        int64_t flagged = hero_stage_flags(fd, like);
#else
        int64_t flagged = HERO_STAGE_DONE;
#endif
        if (flagged != HERO_STAGE_DONE) return flagged;
        int64_t carried = hero_stage_attributes(fd, like);
        if (carried != HERO_STAGE_DONE) return carried;
    }
    if (hero_stage_flush(fd) != 0) {
        hero_fs_why_code = (int64_t)errno;
        return HERO_STAGE_FLUSH;
    }
    return HERO_STAGE_DONE;
}
#endif

#if defined(_WIN32)
/* `like`'s owner, group and DACL, into a self-relative descriptor `hero_release`
 * frees, for the new file to be created with (defect 461). HERO_STAGE_DONE, or
 * HERO_STAGE_OWNER with `hero_fs_why` set where they cannot be read. Asked
 * wide, as every question about a name the author gave is (parts/codepage.c). */
static int64_t hero_stage_security(const char *like, PSECURITY_DESCRIPTOR *out) {
    *out = NULL;
    wchar_t *wide = hero_win_wide(like, NULL);
    if (wide == NULL) {
        hero_fs_why_code = (int64_t)GetLastError();
        return HERO_STAGE_OWNER;
    }
    SECURITY_INFORMATION what = OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION;
    DWORD need = 0;
    GetFileSecurityW(wide, what, NULL, 0, &need);
    DWORD why = GetLastError();
    PSECURITY_DESCRIPTOR sd = need > 0 ? hero_alloc((size_t)need) : NULL;
    if (sd == NULL || !GetFileSecurityW(wide, what, sd, need, &need)) {
        if (sd != NULL) why = GetLastError();
        if (sd != NULL) hero_release(sd);
        hero_release(wide);
        /* A volume that keeps no security (FAT, exFAT) has no owner or DACL to
         * carry, as a Linux filesystem with no attributes has none: the new
         * file is created as it was before this arm asked. */
        if (why == ERROR_NOT_SUPPORTED || why == ERROR_INVALID_FUNCTION) return HERO_STAGE_DONE;
        hero_fs_why_code = (int64_t)why;
        return HERO_STAGE_OWNER;
    }
    hero_release(wide);
    *out = sd;
    return HERO_STAGE_DONE;
}
#endif

/* `text`, written whole into a NEW file at `staged`, flushed to the device, and
 * given `like`'s owner, group, permission bits, flags, ACL and extended
 * attributes when `like` is not "": the author's file the new text is for. Answers
 * HERO_STAGE_DONE, or the step that failed with `hero_fs_why` saying why.
 *
 * THE NAME MUST NOT EXIST, and that is what makes the name safe to predict: a
 * file, or a link, somebody put at `staged` beforehand is never opened, written
 * or followed: the create answers EEXIST instead (O_EXCL, CREATE_NEW). And
 * because only this function knows whether it made the file, it is the one that
 * removes it when a later step fails: a caller cleaning up after a failed
 * create would remove what somebody else had put there. */
int64_t hero_file_stage(const char *staged, HeroStr text, const char *like) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    /* **Created with `like`'s owner, group and DACL** (defect 461): the bytes
     * go into a file that is already the old one's to own and to read, as the
     * POSIX arm's copy is its owner's alone until it is given `like`'s mode,
     * and the owner is one no later step could give it (`hero_fs_replace`
     * keeps the DACL and the streams, not the owner, measured on the box).
     * An owner this process may not assign refuses the create, and that is
     * HERO_STAGE_OWNER, as `fchown` refused is on POSIX: the caller writes in
     * place or says so. */
    PSECURITY_DESCRIPTOR sd = NULL;
    if (like[0] != '\0') {
        int64_t asked = hero_stage_security(like, &sd);
        if (asked != HERO_STAGE_DONE) return asked;
    }
    SECURITY_ATTRIBUTES sa = {sizeof sa, sd, FALSE};
    wchar_t *wide = hero_win_wide(staged, NULL);
    if (wide == NULL) {
        hero_fs_why_code = (int64_t)GetLastError();
        if (sd != NULL) hero_release(sd);
        return HERO_STAGE_CREATE;
    }
    HANDLE h = CreateFileW(wide, GENERIC_WRITE, 0, sd != NULL ? &sa : NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    DWORD made = GetLastError();
    hero_release(wide);
    if (sd != NULL) hero_release(sd);
    if (h == INVALID_HANDLE_VALUE) {
        hero_fs_why_code = (int64_t)made;
        return made == ERROR_INVALID_OWNER || made == ERROR_PRIVILEGE_NOT_HELD ? HERO_STAGE_OWNER : HERO_STAGE_CREATE;
    }
    int64_t step = HERO_STAGE_DONE;
    const char *bytes = hero_str_cstr(text);
    int64_t left = hero_str_len(text);
    while (left > 0 && step == HERO_STAGE_DONE) {
        DWORD chunk = left > (int64_t)(1 << 30) ? (DWORD)(1 << 30) : (DWORD)left;
        DWORD put = 0;
        if (!WriteFile(h, bytes, chunk, &put, NULL) || put == 0) {
            hero_fs_why_code = (int64_t)GetLastError();
            step = HERO_STAGE_WRITE;
            break;
        }
        bytes += put;
        left -= (int64_t)put;
    }
    if (step == HERO_STAGE_DONE && !FlushFileBuffers(h)) {
        hero_fs_why_code = (int64_t)GetLastError();
        step = HERO_STAGE_FLUSH;
    }
    CloseHandle(h);
    if (step == HERO_STAGE_DONE && like[0] != '\0') {
        /* The attributes a file carries besides its bytes, the ones a caller
         * may set. Read-only is not among them: a read-only file was refused
         * before anything was written. */
        DWORD attrs = GetFileAttributesA(like);
        DWORD kept = attrs == INVALID_FILE_ATTRIBUTES ? 0
                     : attrs & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_ARCHIVE |
                                FILE_ATTRIBUTE_NOT_CONTENT_INDEXED);
        if (kept != 0 && !SetFileAttributesA(staged, kept)) {
            hero_fs_why_code = (int64_t)GetLastError();
            step = HERO_STAGE_MODE;
        }
    }
    if (step != HERO_STAGE_DONE) {
        int64_t why = hero_fs_why_code;
        DeleteFileA(staged);
        hero_fs_why_code = why;
    }
    return step;
#else
    /* **Its owner's alone until it is given `like`'s mode** (defect 438). The
     * bytes are written before the mode is carried, so a copy made at 0666
     * under the umask stood readable by others while a 0600 file's new text
     * went into it: measured 2026-10-07 on this Mac, a 0600 file's copy seen at
     * 644 during a 64 MB stage, 600 only at its end, where an open made in
     * that window keeps reading. A new name, `like` "", is made as `fopen`
     * makes one. */
    int fd = open(staged, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, like[0] != '\0' ? 0600 : 0666);
    if (fd < 0) {
        hero_fs_why_code = (int64_t)errno;
        return HERO_STAGE_CREATE;
    }
    int64_t step = hero_stage_fill(fd, text, like);
    /* A full disk is often reported at the close and not at the write, where
     * the filesystem held the bytes back (the same note as `hero_file_write`). */
    if (close(fd) != 0 && step == HERO_STAGE_DONE) {
        hero_fs_why_code = (int64_t)errno;
        step = HERO_STAGE_WRITE;
    }
    if (step != HERO_STAGE_DONE) {
        int64_t why = hero_fs_why_code;
        unlink(staged);
        hero_fs_why_code = why;
    }
    return step;
#endif
}

#if !defined(_WIN32)
/* The directory holding `path`, flushed, so the rename in it outlives a power
 * cut too. Best effort, and deliberately so: the rename has already happened
 * when this runs, and a filesystem that cannot flush a directory must not turn a
 * file that WAS replaced into a report that it was not. */
static void hero_fs_sync_directory_of(const char *path) {
    char directory[HERO_FS_PATH_MAX];
    size_t length = strlen(path);
    if (length >= sizeof directory) return;
    memcpy(directory, path, length + 1);
    char *slash = strrchr(directory, '/');
    if (slash == NULL) {
        directory[0] = '.';
        directory[1] = '\0';
    } else if (slash == directory) {
        directory[1] = '\0';
    } else {
        *slash = '\0';
    }
    int fd = open(directory, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return;
    (void)fsync(fd);
    close(fd);
}
#endif

#if defined(_WIN32)
/* THE WINDOWS REPLACE KEEPS WHAT A RENAME LOSES (defect 461, measured on the
 * box on 2026-10-08 with a file holding an explicit ACE, a mark of the web
 * and the hidden attribute): `MoveFileEx` over it, this arm until then, put a
 * file with the directory's inherited ACEs alone, no stream and the new
 * file's own owner in its place; `ReplaceFileW` keeps the DACL, its
 * auto-inherit flag, the named streams and the attributes, and with the stage
 * made under `like`'s descriptor (`hero_file_stage`) the owner too, SDDL for
 * SDDL. So a file already there is replaced through `ReplaceFileW`; a name
 * not taken yet is a plain move, there being nothing to keep.
 *
 * WITH A BACKUP NAME, because without one a failure can lose the file: the
 * documentation's ERROR_UNABLE_TO_MOVE_REPLACEMENT leaves *the replaced file
 * no longer exists* when no backup was named, and with one both keep their
 * names. ERROR_UNABLE_TO_MOVE_REPLACEMENT_2 leaves the old file under the
 * backup name, which is put back here. The backup is the staged name with
 * its `.tmp` read as `.bak` (`hero_fs_backup_name`), taken only where
 * nothing is there, and removed once the replace is done. The file is replaced by then, so the answer is OK whether
 * or not the removal is granted: a `DeleteFileW` of a file another process
 * holds open with delete shared, which the replace itself needed, marks it
 * for removal at the last close and answers yes, so a backup left beside the
 * file is one nothing on the box was found to leave (NOT REACHED by a case).
 * No write-through: the stage flushed the bytes before this, and
 * `REPLACEFILE_WRITE_THROUGH` is documented as unsupported. */
/* THE BACKUP TAKES NO MORE OF THE LIMIT THAN THE STAGE (M-rebel-library step
 * 223d): `staged` with its `.tmp` read as `.bak`, one name as long as the
 * stage, which its maker kept within MAX_PATH (`publish.private_name`,
 * `hero_write_private_name`); `.bak` after a staged name that ends otherwise,
 * which no caller writes. Until then it was the staged name with `.bak` after
 * it: from a folder of 19 characters, the CI runner's and the box's alike, a
 * file whose whole path took 257 units was staged at 259 and its backup named
 * at 263, `ReplaceFileW` refused it with 3, *the path is not found*, and the
 * file the system takes was told as one whose new text could not be put in
 * its place (measured on the box, 2026-11-28, the compiler's own test of step
 * 218e). */
static wchar_t *hero_fs_backup_name(const char *staged) {
    wchar_t *named = hero_win_wide(staged, NULL);
    if (named == NULL) return NULL;
    size_t units = wcslen(named);
    if (units > 4 && wcscmp(named + units - 4, L".tmp") == 0) {
        named[units - 3] = L'b';
        named[units - 2] = L'a';
        named[units - 1] = L'k';
        return named;
    }
    hero_release(named);
    return hero_win_wide(staged, L".bak");
}

static int64_t hero_fs_replace_windows(const char *staged, const char *path) {
    wchar_t *from = hero_win_wide(staged, NULL);
    wchar_t *to = hero_win_wide(path, NULL);
    wchar_t *backup = hero_fs_backup_name(staged);
    int64_t answer = HERO_OS_FAILED;
    if (from == NULL || to == NULL || backup == NULL) {
        hero_fs_why_code = (int64_t)GetLastError();
    } else if (GetFileAttributesW(to) == INVALID_FILE_ATTRIBUTES) {
        if (MoveFileExW(from, to, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) answer = HERO_OS_OK;
        else hero_fs_why_code = (int64_t)GetLastError();
    } else if (GetFileAttributesW(backup) != INVALID_FILE_ATTRIBUTES) {
        hero_fs_why_code = (int64_t)ERROR_ALREADY_EXISTS;
    } else if (ReplaceFileW(to, from, backup, 0, NULL, NULL)) {
        SetFileAttributesW(backup, FILE_ATTRIBUTE_NORMAL);
        (void)DeleteFileW(backup);
        answer = HERO_OS_OK;
    } else {
        DWORD why = GetLastError();
        hero_fs_why_code = (int64_t)why;
        if (why == ERROR_UNABLE_TO_MOVE_REPLACEMENT_2) {
            /* The old text is under the backup name and `staged` still holds
             * the new one: the old file goes back to its own name. */
            MoveFileExW(backup, to, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
        }
    }
    if (from != NULL) hero_release(from);
    if (to != NULL) hero_release(to);
    if (backup != NULL) hero_release(backup);
    return answer;
}
#endif

/* Put `staged` in place of `path`: one atomic rename on POSIX, and on Windows
 * `MoveFileEx` with the replacement and the write-through the Win32
 * documentation gives it (`parts/fs.c`'s `hero_fs_rename` carries the caveat
 * that arm lives with). */
int64_t hero_fs_replace(const char *staged, const char *path) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    return hero_fs_replace_windows(staged, path);
#else
    if (rename(staged, path) != 0) {
        hero_fs_why_code = (int64_t)errno;
        return HERO_OS_FAILED;
    }
    hero_fs_sync_directory_of(path);
    return HERO_OS_OK;
#endif
}

/* A file ANOTHER process wrote, flushed to the device before the publisher
 * renames it into place (defect 357, its object row, 2026-10-06). clang writes
 * an object, and the linker a binary, under a private name and exit with no
 * flush of their own; after a power cut a name renamed over such a file can
 * hold its length in zeros, as 11 kept texts did on the Windows box on
 * 2026-10-04, and a zeroed object stopped every later link at `ld: unknown
 * file type` (planted on this Mac). `hero_file_stage` flushes what this
 * process writes itself; this is the same flush asked of a path, and a
 * filesystem that cannot flush (EINVAL, ENOTSUP) is no failure, as there.
 *
 * POSIX opens the file read-only, which is all `fsync` and Darwin's
 * F_BARRIERFSYNC need (measured 2026-10-06 on this Mac, on a file of mode
 * 444: both answered 0); Windows opens it for writing, which
 * `FlushFileBuffers` needs, sharing it with any reader. NOT RUN: a power cut,
 * on any machine here. */
int64_t hero_fs_flush(const char *path) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    HANDLE h = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        hero_fs_why_code = (int64_t)GetLastError();
        return HERO_OS_FAILED;
    }
    BOOL flushed = FlushFileBuffers(h);
    DWORD why = GetLastError();
    CloseHandle(h);
    if (flushed) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)why;
    return HERO_OS_FAILED;
#else
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        hero_fs_why_code = (int64_t)errno;
        return HERO_OS_FAILED;
    }
    int flushed = hero_stage_flush(fd);
    int why = errno;
    close(fd);
    if (flushed == 0) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)why;
    return HERO_OS_FAILED;
#endif
}

/* The staged file removed, after `hero_fs_replace` could not put it in place;
 * a file that is not there is removed already. Only the caller that staged it
 * calls this, which is what makes removing it safe (`hero_file_stage`'s THE
 * NAME MUST NOT EXIST).
 *
 * A PLAIN `unlink` IS NOT ENOUGH ON DARWIN, measured 2026-09-30. A file whose
 * ACL denies deleting it, `everyone deny delete`, cannot be renamed over
 * (EACCES), and the staged copy carries that same ACL, so its own `unlink`
 * failed too and the copy stayed beside the author's file. The owner may
 * always clear an ACL (`chmod -N`, then `rm`, measured, `writesecurity` denied
 * as well), so where the removal is refused the ACL is cleared and it is asked
 * again. Linux decides a removal by the directory alone, and the Windows arm
 * carries no ACL. */
int64_t hero_file_unstage(const char *staged) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    if (DeleteFileA(staged) || GetLastError() == ERROR_FILE_NOT_FOUND) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)GetLastError();
    return HERO_OS_FAILED;
#else
    if (unlink(staged) == 0 || errno == ENOENT) return HERO_OS_OK;
    int why = errno;
#if defined(__APPLE__)
    if (why == EACCES || why == EPERM) {
        acl_t none = acl_init(0);
        if (none != NULL) {
            int cleared = acl_set_file(staged, ACL_TYPE_EXTENDED, none);
            acl_free(none);
            if (cleared == 0 && unlink(staged) == 0) return HERO_OS_OK;
            if (cleared == 0) why = errno;
        }
    }
#endif
    hero_fs_why_code = (int64_t)why;
    return HERO_OS_FAILED;
#endif
}

/* ---- The four the cases build their files with -----------------------------
 *
 * A read-only file, a file with a mode of its own, a second name, a symbolic
 * link: the shapes the rules above answer, which the compiler's own tests and
 * the net must be able to MAKE on every platform, and which the language cannot
 * make (`chmod` is `sys/stat.h`, whose `mode_t` has two widths, and panel 097's
 * reason keeps the arm here). */

/* The permission bits of the file at `path`, following a link; -1 where there
 * is none. Windows keeps one of them, read-only: 0444 or 0666 there, and a
 * folder, always searched there, 0555 or 0777, as Rebel's `fs` reads one
 * (runtime/platform/hero_disk.c, `hero_disk_bits_of`). */
int64_t hero_fs_mode(const char *path) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    DWORD attrs = GetFileAttributesA(path);
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        hero_fs_why_code = (int64_t)GetLastError();
        return -1;
    }
    int64_t bits = (attrs & FILE_ATTRIBUTE_READONLY) != 0 ? 0444 : 0666;
    return (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0 ? bits | 0111 : bits;
#else
    struct stat info;
    if (stat(path, &info) != 0) {
        hero_fs_why_code = (int64_t)errno;
        return -1;
    }
    return (int64_t)(info.st_mode & 07777);
#endif
}

/* `chmod`. On Windows the read-only attribute, set where `mode` grants nobody
 * writing and cleared where it grants somebody. */
int64_t hero_fs_set_mode(const char *path, int64_t mode) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    DWORD attrs = GetFileAttributesA(path);
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        hero_fs_why_code = (int64_t)GetLastError();
        return HERO_OS_FAILED;
    }
    DWORD wanted = (mode & 0222) == 0 ? (attrs | FILE_ATTRIBUTE_READONLY) : (attrs & ~(DWORD)FILE_ATTRIBUTE_READONLY);
    if (wanted == 0) wanted = FILE_ATTRIBUTE_NORMAL;
    if (SetFileAttributesA(path, wanted)) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)GetLastError();
    return HERO_OS_FAILED;
#else
    /* Asked again where a signal interrupts it, which Darwin's chmod(2)
     * lists (defect 3116). */
    int moded;
    do moded = chmod(path, (mode_t)(mode & 07777)); while (moded != 0 && errno == EINTR);
    if (moded == 0) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)errno;
    return HERO_OS_FAILED;
#endif
}

/* A second name, `name`, for the file at `existing`: `link`, `CreateHardLinkA`. */
int64_t hero_fs_link(const char *existing, const char *name) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    if (CreateHardLinkA(name, existing, NULL)) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)GetLastError();
    return HERO_OS_FAILED;
#else
    if (link(existing, name) == 0) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)errno;
    return HERO_OS_FAILED;
#endif
}

/* A symbolic link at `name` that reads `target`. Windows grants the call only
 * to an administrator, or to anybody in developer mode where the flag below is
 * passed; its refusal answers like any other.
 *
 * **A WINDOWS LINK HAS A KIND, AND POSIX'S HAS NONE** (defect 2488). POSIX's
 * `symlink` makes one link whatever it names, and the kind is the target's,
 * asked each time the link is followed. Windows fixes it when the link is
 * made: without SYMBOLIC_LINK_FLAG_DIRECTORY the link is a file's, and a
 * directory it names is not opened as one through it, so
 * `GetFileAttributesA` on the link carries no FILE_ATTRIBUTE_DIRECTORY and
 * `hero_fs_is_directory`, which asked the link itself until defect 2491,
 * answered 0 (the CI's Windows leg, run 43116127087:
 * defect 2484's case, a link to `inner`, read as no directory). So the arm
 * below asks the target's kind first, as the link will read it
 * (`hero_fs_link_names_directory`), and gives a directory's link the flag.
 * A target that is not there yet stays a file's link: its kind is unknown,
 * as a dangling POSIX link's is, and it is not made again when a directory
 * appears there. CPython's `os.symlink` asks the same question on Windows
 * (`_check_dirW` in `Modules/posixmodule.c`: the target joined to the link's
 * folder unless it is absolute, then FILE_ATTRIBUTE_DIRECTORY; read
 * 2026-11-12).
 *
 * **And a Windows link's text is written with `\`.** Git for Windows does the
 * same before it makes a link (`mingw_create_symlink` in `compat/mingw.c`,
 * *convert target dir separators to backslashes*; read 2026-11-12). A
 * relative target is stored as written, and that a `/` in it, which Win32's
 * calls take as a separator, is none when Windows follows the link is an
 * inference this runtime has not run, so every `/` of the target is written
 * `\`, which no Windows name may hold otherwise; the directory question is
 * asked of that text. NOT RUN on Windows: the box was off on 2026-11-12, and
 * the CI's Windows leg judges both after the push. The POSIX arm is
 * unchanged. */
#if defined(_WIN32) && !defined(SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE)
#define SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE 0x2
#endif
#if defined(_WIN32) && !defined(SYMBOLIC_LINK_FLAG_DIRECTORY)
#define SYMBOLIC_LINK_FLAG_DIRECTORY 0x1
#endif
#if defined(_WIN32)
/* Whether `target`, as a link at `name` reads it, names a directory now. A
 * relative target is read from the folder holding the link, never from this
 * process's working folder, as Windows and POSIX both follow one: `name`'s
 * part up to its last `/` or `\` goes before it, or its drive's `C:` where it
 * names a drive and no folder; a name with neither stands in the working
 * folder, which is then the link's. A target opening with `/` or `\`, or
 * with a drive's `X:`, is read alone. A target and folder longer than a path
 * may be is no directory this can ask about, and makes a file's link. A
 * target that is itself a link is asked by what its chain ends at, as the
 * new link will be read (`hero_fs_is_directory`, parts/fs.c; defect 2491),
 * never by that link's own kind. */
static int hero_fs_link_names_directory(const char *target, const char *name) {
    int absolute = target[0] == '/' || target[0] == '\\' || (target[0] != '\0' && target[1] == ':');
    size_t folder = 0;
    if (!absolute) {
        for (size_t i = 0; name[i] != '\0'; i += 1) {
            if (name[i] == '/' || name[i] == '\\') folder = i + 1;
        }
        if (folder == 0 && name[0] != '\0' && name[1] == ':') folder = 2;
    }
    size_t length = strlen(target);
    char probe[HERO_FS_PATH_MAX];
    if (folder + length + 1 > sizeof probe) return 0;
    memcpy(probe, name, folder);
    memcpy(probe + folder, target, length + 1);
    return hero_fs_is_directory(probe) != 0;
}
#endif
int64_t hero_fs_symlink(const char *target, const char *name) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    char written[HERO_FS_PATH_MAX];
    size_t length = strlen(target);
    if (length + 1 > sizeof written) {
        hero_fs_why_code = -(int64_t)ERROR_FILENAME_EXCED_RANGE;
        return HERO_OS_FAILED;
    }
    for (size_t i = 0; i <= length; i += 1) written[i] = target[i] == '/' ? '\\' : target[i];
    DWORD flags = SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE;
    if (hero_fs_link_names_directory(written, name)) flags |= SYMBOLIC_LINK_FLAG_DIRECTORY;
    if (CreateSymbolicLinkA(name, written, flags)) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)GetLastError();
    return HERO_OS_FAILED;
#else
    if (symlink(target, name) == 0) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)errno;
    return HERO_OS_FAILED;
#endif
}

/* An ACL entry denying this process's own user the deletion of `path`: the
 * shape whose staged copy `hero_file_unstage` must still remove. Darwin alone
 * has one a rewrite carries; elsewhere HERO_OS_UNSUPPORTED. */
int64_t hero_fs_deny_delete(const char *path) {
    hero_fs_why_code = 0;
#if defined(__APPLE__)
    uuid_t me;
    /* `mbr_uid_to_uuid` answers its reason rather than setting `errno`. */
    int unmapped = mbr_uid_to_uuid(getuid(), me);
    if (unmapped != 0) {
        hero_fs_why_code = (int64_t)unmapped;
        return HERO_OS_FAILED;
    }
    acl_t acl = acl_get_file(path, ACL_TYPE_EXTENDED);
    if (acl == NULL) acl = acl_init(1);
    if (acl == NULL) {
        hero_fs_why_code = (int64_t)errno;
        return HERO_OS_FAILED;
    }
    acl_entry_t entry;
    acl_permset_t permits;
    int made = acl_create_entry(&acl, &entry) == 0 && acl_set_tag_type(entry, ACL_EXTENDED_DENY) == 0 &&
               acl_set_qualifier(entry, me) == 0 && acl_get_permset(entry, &permits) == 0 &&
               acl_clear_perms(permits) == 0 && acl_add_perm(permits, ACL_DELETE) == 0 &&
               acl_set_permset(entry, permits) == 0 && acl_set_file(path, ACL_TYPE_EXTENDED, acl) == 0;
    if (!made) hero_fs_why_code = (int64_t)errno;
    acl_free(acl);
    return made ? HERO_OS_OK : HERO_OS_FAILED;
#else
    (void)path;
    return HERO_OS_UNSUPPORTED;
#endif
}

/* The one flag each platform keeps on a file besides its mode that a case can
 * set and read back: `nodump` on Darwin and Linux, `hidden` on Windows.
 * `hero_fs_flagged` answers 1 or 0, or -1 where the filesystem keeps no flags;
 * `hero_fs_set_flag` answers HERO_OS_UNSUPPORTED there. */
int64_t hero_fs_flagged(const char *path) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    DWORD attrs = GetFileAttributesA(path);
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        hero_fs_why_code = (int64_t)GetLastError();
        return -1;
    }
    return (attrs & FILE_ATTRIBUTE_HIDDEN) != 0 ? 1 : 0;
#elif defined(__APPLE__)
    struct stat info;
    if (stat(path, &info) != 0) {
        hero_fs_why_code = (int64_t)errno;
        return -1;
    }
    return (info.st_flags & UF_NODUMP) != 0 ? 1 : 0;
#elif defined(__linux__)
    int fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) {
        hero_fs_why_code = (int64_t)errno;
        return -1;
    }
    int flags = 0;
    int asked = ioctl(fd, (HeroIoctlRequest)FS_IOC_GETFLAGS, &flags);
    if (asked != 0) hero_fs_why_code = (int64_t)errno;
    close(fd);
    return asked != 0 ? -1 : (flags & FS_NODUMP_FL) != 0 ? 1 : 0;
#else
    (void)path;
    return -1;
#endif
}

int64_t hero_fs_set_flag(const char *path) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    DWORD attrs = GetFileAttributesA(path);
    if (attrs != INVALID_FILE_ATTRIBUTES && SetFileAttributesA(path, attrs | FILE_ATTRIBUTE_HIDDEN)) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)GetLastError();
    return HERO_OS_FAILED;
#elif defined(__APPLE__)
    struct stat info;
    if (stat(path, &info) == 0 && chflags(path, info.st_flags | UF_NODUMP) == 0) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)errno;
    return HERO_OS_FAILED;
#elif defined(__linux__)
    int fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) {
        hero_fs_why_code = (int64_t)errno;
        return HERO_OS_FAILED;
    }
    int flags = 0;
    int64_t answer = HERO_OS_OK;
    if (ioctl(fd, (HeroIoctlRequest)FS_IOC_GETFLAGS, &flags) != 0) {
        answer = errno == ENOTTY || errno == EOPNOTSUPP || errno == EINVAL ? HERO_OS_UNSUPPORTED : HERO_OS_FAILED;
        hero_fs_why_code = (int64_t)errno;
    } else {
        flags |= FS_NODUMP_FL;
        if (ioctl(fd, (HeroIoctlRequest)FS_IOC_SETFLAGS, &flags) != 0) {
            answer = errno == ENOTTY || errno == EOPNOTSUPP || errno == EINVAL ? HERO_OS_UNSUPPORTED : HERO_OS_FAILED;
            hero_fs_why_code = (int64_t)errno;
        }
    }
    close(fd);
    return answer;
#else
    (void)path;
    return HERO_OS_UNSUPPORTED;
#endif
}
