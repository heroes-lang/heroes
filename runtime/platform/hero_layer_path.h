/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_layer_path.h — a path in the form Windows opens at any
 * length, the one way the runtime and its platform layer make it (defect
 * 3518, 2026-12-27).
 *
 * A HEADER OF THE MEMBERS ALONE, `hero_layer_page.h`'s shape: no Heroes group
 * names it, and no header a group names includes it. `runtime.c` names it
 * before `parts/reach.c`, which defines its functions, so the runtime's key
 * covers it and clang checks each definition against it. `parts/reach.c`
 * tells Windows' limits and what each number was measured by.
 *
 * WHY ONE WAY. Windows reads a path as it is written into a buffer of
 * MAX_PATH, 260 units with the zero, and a folder it makes into 12 fewer: a
 * program in a folder of 185 characters could not be built, for the names a
 * build writes under it passed that. Behind `\\?\` the same calls take about
 * 32,700, but only a path made whole first, since nothing there is read but
 * as it stands: no `/`, no `..`, no relative name. Seven files widened a path
 * each by itself; a door that forgot one of those rules would open another
 * file than the one it was asked for.
 *
 * WHO DOES NOT ASK IT. A process's working folder, which Windows holds to 258
 * units in every form and in this one to fewer; a file named to the shell,
 * which refuses this form; the text a symbolic link carries, which is the
 * author's. Each says so where it stands.
 *
 * WINDOWS' ALONE: `parts/reach.c` defines nothing elsewhere, where a path is
 * the bytes the kernel is handed. NO CONDITIONAL BUT THE GUARD. */

#ifndef HERO_LAYER_PATH_H
#define HERO_LAYER_PATH_H

#include <stdbool.h>
#include <stddef.h>

/* Whether `written` stands past what Windows reads of a path as it is, so
 * that `hero_path_reach` writes another form of it. */
bool hero_path_deep(const wchar_t *written);

/* Room enough for what `hero_path_reach` writes for `written`, in units, the
 * zero that ends it counted. Asked again where the answer did not serve: this
 * process's folder may move between the two calls. */
size_t hero_path_reach_units(const wchar_t *written);

/* `written` into `out`, of `room` units and no part of `written`, as Windows
 * opens it: the same file, at any depth. As it stands where it is short
 * enough to be read so, by itself and whole. False, with the last error
 * ERROR_FILENAME_EXCED_RANGE, where `room` is short of it or no form of it
 * can be handed to the system. */
bool hero_path_reach(const wchar_t *written, wchar_t *out, size_t room);

/* The same in a block of its own, which the caller gives back with
 * `hero_layer_free`; NULL, the last error saying why, where it cannot be made:
 * ERROR_FILENAME_EXCED_RANGE, or ERROR_NOT_ENOUGH_MEMORY. */
wchar_t *hero_path_reached(const wchar_t *written);

/* The file `CreateProcessW` is to be named beside the line, in a block of its
 * own the caller gives back with `hero_layer_free`, where `program`, the
 * line's first word, is a path past what Windows finds by a line: with the
 * `.exe` a line's search would add. NULL where the line alone serves, and
 * where the block cannot be had: the start's own refusal then follows. */
wchar_t *hero_path_program(const wchar_t *program);

/* How many units `written` takes whole, a separator it ends in left out but a
 * root's; 0 where the system will not say. For the two that no form carries
 * further: the folder a process works in, at most HERO_PATH_FOLDER_MOST, and
 * a local socket's file, at most HERO_PATH_SOCKET_MOST. */
size_t hero_path_whole(const wchar_t *written);
#define HERO_PATH_FOLDER_MOST 258
#define HERO_PATH_SOCKET_MOST 259

#endif
