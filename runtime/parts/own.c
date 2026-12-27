/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * parts/own.c: HOW A WORD OF THE RUNTIME THAT EACH THREAD HAS ITS OWN OF IS
 * DECLARED (defects 3496, 3512 and 3527, 2026-12-27). Included first, before
 * `parts/panic.c`, since almost every part declares one.
 *
 * ONE SPELLING, SO THAT WHERE THE WORDS LIVE IS DECIDED IN ONE PLACE. Until
 * then each part wrote `static _Thread_local` for itself, and where such a word
 * lives, and how long, is the system's to say: Darwin gives a thread's
 * thread-locals back, and hands out zeroed ones, several times while C's own
 * destructors still run on it, and Linux and Windows hand a thread that starts
 * the place of one that ended. The `runtime` suite's rule 14
 * (`tests/harness/thread_words.hero`) refuses a word declared past these. */
#define HERO_THREAD_LOCAL(type, name) _Thread_local type name
/* One that begins at another value than zero. */
#define HERO_THREAD_LOCAL_FROM(type, name, first) _Thread_local type name = first
/* One `heroes_runtime.h` declares, which the program's C reads. */
#define HERO_THREAD_EXPORTED(type, name) _Thread_local type name
