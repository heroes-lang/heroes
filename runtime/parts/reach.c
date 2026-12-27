/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * parts/reach.c — a path in the form Windows opens at any depth (defect 3518,
 * 2026-12-27). `platform/hero_layer_path.h` says what each function answers
 * and why there is one way; this file says where each number comes from.
 *
 * WHAT WINDOWS READS OF A PATH AS IT IS WRITTEN, measured 2026-12-27 on
 * Windows Server 2025 with `LongPathsEnabled` 0 (1 is unrun), each call at a path of
 * 200 to 32,766 units, whole: a file is opened, moved, linked and asked about
 * to 259, and past it the answer is *not found*; a folder is made to 247 and
 * refused 206 from 248. Behind `\\?\` every one of them took 32,760.
 *
 * ONE SWITCH, AT 247, FOR FILES AND FOLDERS ALIKE: a name of 248 to 259 opens
 * the same file in both forms, and a door need not say which it makes.
 *
 * THE SAME FILE IN BOTH FORMS, since the longer one is written from what
 * `GetFullPathNameW` answers, the reading Windows itself makes of a short
 * path before it opens it: every `/` a `\`, `.` and `..` gone, a dot or a
 * space that ends the name dropped, `C:x` and `\x` read from where the
 * process stands. A device's name comes back as `\\.\NUL` and is handed over
 * so; a share's, `\\host\share`, is written `\\?\UNC\host\share`. A path the
 * caller wrote behind `\\?\` itself says it is to be read as it stands, and
 * is. */

#if defined(_WIN32)
#include <windows.h>
#include <string.h>
#include <wchar.h>

/* The most units, no zero counted, handed over as they are written. */
#define HERO_REACH_PLAIN ((size_t)MAX_PATH - 13)
/* The most units the longer form was seen to take: a whole path of 32,760. */
#define HERO_REACH_MOST ((size_t)32764)
/* `\\?\UNC` and one more: where the whole path is read to, so that either
 * opening fits before it. */
#define HERO_REACH_LEAD ((size_t)8)

/* The units `GetFullPathNameW` asks for `written`, its zero counted, or 0
 * where it is to be handed over as it stands: short both as written and
 * whole, behind `\\?\` already, or nothing the system reads as a path, whose
 * own refusal then follows. `always` asks it of a short one too. */
static DWORD hero_reach_whole(const wchar_t *written, bool always) {
    if (wcsncmp(written, L"\\\\?\\", 4) == 0 || wcsncmp(written, L"\\??\\", 4) == 0) return 0;
    DWORD size = GetFullPathNameW(written, 0, NULL, NULL);
    return !always && size <= HERO_REACH_PLAIN + 1 && wcslen(written) <= HERO_REACH_PLAIN ? 0 : size;
}

size_t hero_path_reach_units(const wchar_t *written) {
    size_t plain = wcslen(written) + 1;
    size_t whole = (size_t)hero_reach_whole(written, true) + HERO_REACH_LEAD;
    return whole > plain ? whole : plain;
}

bool hero_path_deep(const wchar_t *written) {
    return hero_reach_whole(written, false) != 0;
}

/* What `hero_path_reach` answers where no form of a path can be handed over. */
static bool hero_reach_refused(void) {
    SetLastError(ERROR_FILENAME_EXCED_RANGE);
    return false;
}

/* `whole`, a path as the system makes one, a `\` for each `/` and no `.` or
 * `..` in it, behind the opening its kind takes, into `out`, which `whole` may
 * stand in from its unit HERO_REACH_LEAD on. No call of the system's: calls.c
 * asks it in a program that is ending. */
static bool hero_reach_opened(const wchar_t *whole, wchar_t *out, size_t room) {
    const wchar_t *opening = L"\\\\?\\";
    if (whole[0] == L'\\' && whole[1] == L'\\') {
        /* `\\host` keeps its second `\`, the one after `UNC`. */
        opening = L"\\\\?\\UNC";
        if ((whole[2] == L'?' || whole[2] == L'.') && whole[3] == L'\\') {
            opening = L"";
        } else {
            whole += 1;
        }
    }
    size_t lead = wcslen(opening);
    size_t rest = wcslen(whole);
    if (lead + rest > HERO_REACH_MOST || lead + rest >= room) return hero_reach_refused();
    memcpy(out, opening, lead * sizeof *out);
    memmove(out + lead, whole, (rest + 1) * sizeof *out);
    return true;
}

/* `hero_path_reach`, and with `always` the longer form of a short path too: a
 * folder's, whose names are added under it one by one (parts/grown.c). */
static bool hero_reach_form(const wchar_t *written, wchar_t *out, size_t room, bool always) {
    size_t plain = wcslen(written);
    if (hero_reach_whole(written, always) == 0) {
        if (plain > HERO_REACH_MOST || plain >= room) return hero_reach_refused();
        memcpy(out, written, (plain + 1) * sizeof *out);
        return true;
    }
    if (room <= HERO_REACH_LEAD) return hero_reach_refused();
    size_t left = room - HERO_REACH_LEAD;
    wchar_t *whole = out + HERO_REACH_LEAD;
    DWORD got = GetFullPathNameW(written, left > HERO_REACH_MOST ? (DWORD)HERO_REACH_MOST : (DWORD)left, whole, NULL);
    if (got == 0 || got >= left || got >= HERO_REACH_MOST) return hero_reach_refused();
    return hero_reach_opened(whole, out, room);
}

bool hero_path_reach(const wchar_t *written, wchar_t *out, size_t room) {
    return hero_reach_form(written, out, room, false);
}

wchar_t *hero_path_reached(const wchar_t *written) {
    /* Again where this process's folder moved between the two calls. */
    for (int tries = 0; tries < 4; tries += 1) {
        size_t room = hero_path_reach_units(written);
        wchar_t *out = hero_layer_alloc(room * sizeof *out);
        if (out == NULL) {
            SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return NULL;
        }
        if (hero_path_reach(written, out, room)) return out;
        hero_layer_free(out);
        if (room > HERO_REACH_MOST) break;
    }
    SetLastError(ERROR_FILENAME_EXCED_RANGE);
    return NULL;
}

/* Whether a file, and no folder, stands at `wide`. */
static bool hero_reach_is_file(const wchar_t *wide) {
    DWORD attributes = GetFileAttributesW(wide);
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

/* BY NAME, BECAUSE BY A LINE NO FORM SERVES: `CreateProcessW` finds the
 * program its line names to 259 units and answers 2 past it, 206 behind
 * `\\?\`, and starts one named beside the line at 4,000 (measured with the
 * rest). A name with no separator is the system's to search for, and stays. */
wchar_t *hero_path_program(const wchar_t *program) {
    static const wchar_t exe[] = L".exe";
    if (wcspbrk(program, L"\\/:") == NULL || !hero_path_deep(program)) return NULL;
    wchar_t *reached = hero_path_reached(program);
    if (reached == NULL || hero_reach_is_file(reached)) return reached;
    const wchar_t *name = wcsrchr(reached, L'\\');
    if (name == NULL || wcschr(name, L'.') != NULL) return reached;
    size_t length = wcslen(reached);
    wchar_t *named = hero_layer_alloc((length + 5) * sizeof *named);
    if (named == NULL) return reached;
    memcpy(named, reached, length * sizeof *named);
    memcpy(named + length, exe, sizeof exe);
    hero_layer_free(reached);
    return named;
}

size_t hero_path_whole(const wchar_t *written) {
    DWORD size = GetFullPathNameW(written, 0, NULL, NULL);
    size_t length = size == 0 ? 0 : (size_t)size - 1;
    size_t plain = wcslen(written);
    bool ended = plain > 0 && (written[plain - 1] == L'\\' || written[plain - 1] == L'/');
    return ended && length > 3 ? length - 1 : length;
}
#endif
