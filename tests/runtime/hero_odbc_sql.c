/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * tests/runtime/hero_odbc_sql.c — `runtime/platform/hero_odbc.c`'s slots of
 * ODBC 3's driver manager held to unixODBC's own `sql.h` and `sqlext.h` (task
 * 2593, panel 266's R1 shape).
 *
 * COMPILED BY THE NET'S `runtime` SUITE ALONE, never by a program's build:
 * `clang -fsyntax-only -I runtime` of this file on every Linux leg, where the
 * member's narrow calls are compiled. Each slot's type must be
 * `__typeof__(&SQL<slot>)` under unixODBC's declaration, the list the loader
 * reads being the list held here, so neither names a function the other does
 * not. The wide calls of the Windows arm are not held here. WHERE UNIXODBC'S
 * HEADER IS MISSING THIS FILE DOES NOT COMPILE, and the suite is red there,
 * never a skip.
 */
#include <sql.h>
#include <sqlext.h>

#include "platform/hero_odbc_sql.h"

#define HERO_ODBC_HELD(slot, kind, returns, parameters)                                                                 \
    _Static_assert(__builtin_types_compatible_p(__typeof__(&SQL##slot), __typeof__(((hero_odbc_calls *)0)->slot)),     \
                   "hero_odbc.c's slot for SQL" #slot " is not unixODBC's type");
HERO_ODBC_FUNCTIONS(HERO_ODBC_HELD)
