/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/owner.c: whether a file or a folder is the user's this process runs
 * as, the question git asks of a repository before it trusts it
 * (`safe.directory`, git-config(1); panel 270's R2, feature 3222;
 * `hero_compiler.h` declares it and `compiler/fetch/repo_root.hero` binds
 * it). After `os.c`, which defines `hero_fs_why_code`, and `codepage.c`,
 * whose `hero_win_wide_deep` widens a path for Windows.
 *
 * ONLY A CERTAIN YES IS 1. The compiler finds a program's repository itself,
 * so that a consumer of an index starts no `git`, and git refuses a
 * repository another user owns unless its configuration names it safe. That
 * configuration is not read here: where the answer is not a certain yes, the
 * compiler asks git, which reads it, or refuses where git cannot start. So an
 * answer of 1 must never stand where git would refuse, and every case this
 * file cannot settle as git settles it is -1, never 1:
 *
 * - POSIX: the path's own owner (`lstat`, as git's
 *   `is_path_owned_by_current_uid` asks it) against `geteuid()`. Root owning
 *   nothing it runs in is -1, since git then reads `SUDO_UID`;
 * - Windows: the owner's SID (`GetNamedSecurityInfoW`) against the token's
 *   user. An owner that is the Administrators group is 1 where this user is
 *   one of them, as git for Windows asks it (`hero_fs_administrator`), and -1
 *   otherwise; a volume that keeps no owner, FAT's, answers no SID and is
 *   -1. An elevated process writes what it creates as the Administrators'
 *   (defect 3318: GitHub's Windows runner, whose checkout git trusts). */

#include <errno.h>
#if defined(_WIN32)
#include <windows.h>
#include <aclapi.h>
/* advapi32's, as `parts/replace.c` says for its own door: the request travels
 * in the object, so every link of the runtime takes it with no word on any
 * link line. */
#pragma comment(lib, "advapi32.lib")
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

#if defined(_WIN32)
/* Whether this process's user is one of the Administrators, as git for
 * Windows asks it of a path that group owns (`is_path_owned_by_current_sid`,
 * `compat/mingw.c`): the token's own membership, or, where an administrator
 * runs unelevated (`TokenElevationTypeLimited`), its linked token's. A yes
 * is git's yes, so the path is this user's; a no is -1, never 0, and git
 * is asked, since its `safe.directory` may still name the path. */
static int hero_fs_administrator(HANDLE token, PSID group) {
    BOOL member = FALSE;
    if (CheckTokenMembership(NULL, group, &member) && member) return 1;
    TOKEN_ELEVATION_TYPE kind;
    DWORD size = 0;
    if (!GetTokenInformation(token, TokenElevationType, &kind, sizeof(kind), &size) ||
        kind != TokenElevationTypeLimited) {
        return 0;
    }
    TOKEN_LINKED_TOKEN linked;
    if (!GetTokenInformation(token, TokenLinkedToken, &linked, sizeof(linked), &size)) return 0;
    member = FALSE;
    int answer = CheckTokenMembership(linked.LinkedToken, group, &member) && member;
    CloseHandle(linked.LinkedToken);
    return answer;
}
#endif

int64_t hero_fs_owned_here(const char *path) {
    hero_fs_why_code = 0;
#if defined(_WIN32)
    wchar_t *wide = hero_win_wide_deep(path, NULL);
    if (wide == NULL) {
        hero_fs_why_code = -(int64_t)HERO_WHY_NOT_TEXT;
        return -1;
    }
    PSID owner = NULL;
    PSECURITY_DESCRIPTOR described = NULL;
    DWORD asked = GetNamedSecurityInfoW(wide, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION, &owner, NULL, NULL,
                                        NULL, &described);
    hero_release(wide);
    if (asked != ERROR_SUCCESS) {
        hero_fs_why_code = (int64_t)asked;
        return -1;
    }
    int64_t answer = -1;
    HANDLE token = NULL;
    if (owner == NULL || !IsValidSid(owner)) {
        answer = -1;
    } else if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        hero_fs_why_code = (int64_t)GetLastError();
    } else {
        DWORD size = 0;
        (void)GetTokenInformation(token, TokenUser, NULL, 0, &size);
        TOKEN_USER *user = size > 0 ? hero_alloc((size_t)size) : NULL;
        if (user != NULL && GetTokenInformation(token, TokenUser, user, size, &size)) {
            if (EqualSid(owner, user->User.Sid)) {
                answer = 1;
            } else if (IsWellKnownSid(owner, WinBuiltinAdministratorsSid)) {
                answer = hero_fs_administrator(token, owner) ? 1 : -1;
            } else {
                answer = 0;
            }
        } else {
            hero_fs_why_code = (int64_t)GetLastError();
        }
        if (user != NULL) hero_release(user);
        CloseHandle(token);
    }
    if (described != NULL) LocalFree(described);
    return answer;
#else
    struct stat info;
    if (lstat(path, &info) != 0) {
        hero_fs_why_code = (int64_t)errno;
        return -1;
    }
    uid_t me = geteuid();
    if (info.st_uid == me) return 1;
    if (me == 0) return -1;
    return 0;
#endif
}
