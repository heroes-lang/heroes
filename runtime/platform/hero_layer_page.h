/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_layer_page.h — the size of this process's memory pages, the
 * one way the runtime and its platform layer learn it (defect 3108, lane
 * b41-errno-sys, 2026-12-05).
 *
 * A HEADER OF THE MEMBERS ALONE, `hero_layer_signal.h`'s shape: no Heroes
 * group names it, and no header a group names includes it. `runtime.c` names
 * it before `parts/page.c`, which defines its function, so the runtime's key
 * covers it and clang checks the definition against it; `hero_sys.c` and
 * `hero_procs.c` ask it for the page their doors tell.
 *
 * WHY ONE WAY. Until that day five places of the runtime asked
 * `sysconf(_SC_PAGESIZE)` and four cast its answer unchecked, and two members
 * asked it again. In a Darwin sandbox that refuses `sysctl` reads it answers
 * -1 with EPERM while the kernel's `vm_page_size` holds 16384 (measured on
 * this Mac, Darwin 27.2.1): a program ended before `main` (`parts/cbstack.c`),
 * the signal stack began one byte below its mapping with no guard
 * (`parts/stack.c`), and `os.page_size()` was refused a size the process
 * held.
 *
 * NO CONDITIONAL BUT THE GUARD: both arms of `parts/page.c` define it. */

#ifndef HERO_LAYER_PAGE_H
#define HERO_LAYER_PAGE_H

#include <stdint.h>

/* The size in bytes of this process's memory pages, a power of two: on Darwin
 * `vm_page_size`, which the kernel sets before the program's first line and
 * no sandbox's rule refuses; on Windows `GetSystemInfo`'s `dwPageSize`, a
 * call with no failure; elsewhere `sysconf(_SC_PAGESIZE)`. -1 where the
 * system told no such size, below 1 or no power of two, `errno` then the
 * system's number (0 where it set none). Asked of the system until it
 * answers, then kept for the process's life; any thread may ask. */
int64_t hero_memory_page(void);

#endif
