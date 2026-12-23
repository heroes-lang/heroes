/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_layer_launch.h — how long a line POSIX starts a program with,
 * and how long the system finds one, the one way the runtime and its platform
 * layer learn both (defect 3405, 2026-12-23).
 *
 * A HEADER OF THE MEMBERS ALONE, `hero_layer_page.h`'s shape: no Heroes group
 * names it, and no header a group names includes it. `runtime.c` names it
 * before `parts/launch.c`, which defines its functions, so the runtime's key
 * covers it and clang checks each definition against it; `parts/run.c` and
 * `hero_proc.c` word a start the system answered E2BIG with what they learn
 * here, each in its own sentence.
 *
 * WHY ONE WAY. Until that day both asked `sysconf(_SC_ARG_MAX)` for the limit
 * and told it beside the words' bytes. On musl that call is a constant,
 * 131,072, a sixteenth of what the kernel under it takes with a stack of 8
 * MiB; and every kernel counts 8 bytes of pointer with each word, so a line
 * of short words was refused under the limit it was told.
 *
 * POSIX'S ALONE: Windows starts a program with one line of characters, whose
 * limit and measure `parts/run.c` and `hero_proc.c` hold themselves, and
 * `parts/launch.c` defines nothing there. */

#ifndef HERO_LAYER_LAUNCH_H
#define HERO_LAYER_LAUNCH_H

#include <stdint.h>

/* What a start hands the system: how many words, the program's name among
 * them, and how many variables; their bytes in all and the longest of them,
 * each with the zero that ends it. */
typedef struct {
    int64_t words;
    int64_t variables;
    int64_t bytes;
    int64_t longest;
} hero_launch_line;

/* `words` and `variables`, each a list its NULL ends, measured; a list that
 * is NULL holds nothing. */
void hero_launch_measure(hero_launch_line *line, char *const words[], char *const variables[]);

/* The bytes the system compares with `hero_launch_most` where it is handed
 * `line` to start the file at `path`, "" where no path is known: more than
 * the bytes of the words, by what `hero_launch_counts` says. A script's
 * interpreter, whose own words the system adds, is not in it. */
int64_t hero_launch_counted(const hero_launch_line *line, const char *path);

/* What `hero_launch_counted` counts, as a clause after *counting*. */
const char *hero_launch_counts(void);

/* The most bytes this system starts a program with, counted as above; -1
 * where it tells none. Read as it stands now: on Linux it follows the soft
 * limit of this process's stack. */
int64_t hero_launch_most(void);

/* Where `most`, an answer of `hero_launch_most`, comes from. */
const char *hero_launch_from(int64_t most);

/* The most bytes one word or variable may hold, the zero that ends it among
 * them, 32 pages on Linux; 0 where the system sets no such limit, or tells no
 * page's size. */
int64_t hero_launch_most_alone(void);

#endif
