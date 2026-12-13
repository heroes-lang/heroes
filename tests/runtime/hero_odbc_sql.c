/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * tests/runtime/hero_odbc_sql.c — `runtime/platform/hero_odbc.c`'s slots of
 * ODBC 3's driver manager, its timestamp record and its numbers, and the
 * column types `runtime/hero_odbc.h` gives a program, held to unixODBC's own
 * `sql.h` and `sqlext.h` (tasks 2593 and 3246, panel 266's R1 shape).
 *
 * COMPILED BY THE NET'S `runtime` SUITE ALONE, never by a program's build:
 * `clang -fsyntax-only -I runtime` of this file on every Linux leg, where the
 * member's narrow calls are compiled. Each slot's type must be
 * `__typeof__(&SQL<slot>)` under unixODBC's declaration, the list the loader
 * reads being the list held here, so neither names a function the other does
 * not; each number `HERO_<name>` must equal unixODBC's `<name>`, the record
 * must be `SQL_TIMESTAMP_STRUCT` field for field, and each of `hero_odbc.h`'s
 * `HERO_ODBC_TYPE_<name>` must equal `SQL_<name>`. The wide calls of the
 * Windows arm are not held here. WHERE UNIXODBC'S HEADER IS MISSING THIS FILE
 * DOES NOT COMPILE, and the suite is red there, never a skip.
 */
#include <stddef.h>

#include <sql.h>
#include <sqlext.h>

#include "hero_odbc.h"
#include "platform/hero_odbc_sql.h"

#define HERO_ODBC_HELD(slot, kind, returns, parameters)                                                                 \
    _Static_assert(__builtin_types_compatible_p(__typeof__(&SQL##slot), __typeof__(((hero_odbc_calls *)0)->slot)),     \
                   "hero_odbc.c's slot for SQL" #slot " is not unixODBC's type");
HERO_ODBC_FUNCTIONS(HERO_ODBC_HELD)

#define HERO_ODBC_NUMBER_HELD(name, value) _Static_assert(HERO_##name == name, "hero_odbc_sql.h's " #name " is not unixODBC's");
HERO_ODBC_NUMBERS(HERO_ODBC_NUMBER_HELD)
HERO_ODBC_C_TYPES(HERO_ODBC_NUMBER_HELD)
HERO_ODBC_SQL_TYPES(HERO_ODBC_NUMBER_HELD)

_Static_assert(sizeof(hero_sql_timestamp) == sizeof(SQL_TIMESTAMP_STRUCT) && _Alignof(hero_sql_timestamp) == _Alignof(SQL_TIMESTAMP_STRUCT), "hero_sql_timestamp is not SQL_TIMESTAMP_STRUCT's size");
#define HERO_ODBC_STAMP_HELD(field)                                                                                     \
    _Static_assert(offsetof(hero_sql_timestamp, field) == offsetof(SQL_TIMESTAMP_STRUCT, field) &&                      \
                       __builtin_types_compatible_p(__typeof__(((hero_sql_timestamp *)0)->field), __typeof__(((SQL_TIMESTAMP_STRUCT *)0)->field)), \
                   "hero_sql_timestamp's " #field " is not SQL_TIMESTAMP_STRUCT's");
HERO_ODBC_STAMP_HELD(year)
HERO_ODBC_STAMP_HELD(month)
HERO_ODBC_STAMP_HELD(day)
HERO_ODBC_STAMP_HELD(hour)
HERO_ODBC_STAMP_HELD(minute)
HERO_ODBC_STAMP_HELD(second)
HERO_ODBC_STAMP_HELD(fraction)

/* `hero_odbc.h`'s column types, every one it defines (the net's own tests
 * hold this list to that header's). */
#define HERO_ODBC_COLUMN_HELD(name) _Static_assert(HERO_ODBC_TYPE_##name == SQL_##name, "hero_odbc.h's HERO_ODBC_TYPE_" #name " is not unixODBC's SQL_" #name);
HERO_ODBC_COLUMN_HELD(CHAR)
HERO_ODBC_COLUMN_HELD(NUMERIC)
HERO_ODBC_COLUMN_HELD(DECIMAL)
HERO_ODBC_COLUMN_HELD(INTEGER)
HERO_ODBC_COLUMN_HELD(SMALLINT)
HERO_ODBC_COLUMN_HELD(FLOAT)
HERO_ODBC_COLUMN_HELD(REAL)
HERO_ODBC_COLUMN_HELD(DOUBLE)
HERO_ODBC_COLUMN_HELD(DATE)
HERO_ODBC_COLUMN_HELD(TIME)
HERO_ODBC_COLUMN_HELD(TIMESTAMP)
HERO_ODBC_COLUMN_HELD(VARCHAR)
HERO_ODBC_COLUMN_HELD(TYPE_DATE)
HERO_ODBC_COLUMN_HELD(TYPE_TIME)
HERO_ODBC_COLUMN_HELD(TYPE_TIMESTAMP)
HERO_ODBC_COLUMN_HELD(LONGVARCHAR)
HERO_ODBC_COLUMN_HELD(BINARY)
HERO_ODBC_COLUMN_HELD(VARBINARY)
HERO_ODBC_COLUMN_HELD(LONGVARBINARY)
HERO_ODBC_COLUMN_HELD(BIGINT)
HERO_ODBC_COLUMN_HELD(TINYINT)
HERO_ODBC_COLUMN_HELD(BIT)
HERO_ODBC_COLUMN_HELD(WCHAR)
HERO_ODBC_COLUMN_HELD(WVARCHAR)
HERO_ODBC_COLUMN_HELD(WLONGVARCHAR)
HERO_ODBC_COLUMN_HELD(GUID)
