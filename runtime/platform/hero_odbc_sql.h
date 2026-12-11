/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_odbc_sql.h — the functions of ODBC 3's driver manager that
 * `hero_odbc.c` finds by name, and the types they cross in, one list read by
 * the member, which loads them, and by the check that holds them to
 * unixODBC's own `sql.h` and `sqlext.h` (task 2593, in panel 266's R1 shape,
 * as `hero_crypto_openssl.h` holds OpenSSL's).
 *
 * A HEADER OF THE MEMBER ALONE: no Heroes group names it, and no header a
 * group names includes it.
 *
 * WHY THE MEMBER READS NO `sql.h`. It opens the driver manager at its first
 * call (`hero_odbc.c`, WHY LOADED AND NEVER LINKED), so the ABI it binds is
 * that library's, whatever header the building machine has, or none. So the
 * types are held where the project judges its own code:
 * `tests/runtime/hero_odbc_sql.c`, which the net's `runtime` suite compiles
 * on every Linux leg against unixODBC's headers.
 *
 * THE TYPES ARE WIDTHS, NOT NAMES: `SQLSMALLINT` is 16 bits, `SQLINTEGER` 32
 * on every 64-bit manager (Windows' `long`, unixODBC's and iODBC's `int`),
 * `SQLLEN` and `SQLULEN` 64, a handle a pointer. They stand here, beside the
 * functions that take them, so the check reads the member's own.
 *
 * HOW THE LIST IS SPELLED. Each entry of `HERO_ODBC_FUNCTIONS` is
 * `X(slot, kind, returns, parameters)`, the function being `SQL<slot>`:
 * `TEXT` where it takes or gives text, whose name on Windows is the wide
 * one, `SQL<slot>W` (the member's `HERO_ODBC_TEXT_NAME`), and `NARROW`
 * where it does not. The check holds each slot to `__typeof__(&SQL<slot>)`
 * under unixODBC's narrow declarations, the calls the member makes on Linux
 * and macOS. The wide calls of the Windows arm are held to no header here:
 * the net's check runs on the Linux legs alone.
 */
#ifndef HERO_ODBC_SQL_H
#define HERO_ODBC_SQL_H

#include <stdint.h>

typedef int16_t hero_sql_return;
typedef int16_t hero_sql_small;
typedef uint16_t hero_sql_usmall;
typedef int32_t hero_sql_int;
typedef uint32_t hero_sql_uint;
typedef int64_t hero_sql_len;
typedef uint64_t hero_sql_ulen;
typedef void *hero_sql_handle;

/* The unit of a text the driver manager reads and writes: a UTF-16 code unit
 * on Windows (`SQLWCHAR`), a byte elsewhere (`SQLCHAR`). */
#if defined(_WIN32)
typedef uint16_t hero_odbc_unit;
#else
typedef unsigned char hero_odbc_unit;
#endif

#define HERO_ODBC_FUNCTIONS(X)                                                                                          \
    X(AllocHandle, NARROW, hero_sql_return, (hero_sql_small type, hero_sql_handle input, hero_sql_handle *output))      \
    X(FreeHandle, NARROW, hero_sql_return, (hero_sql_small type, hero_sql_handle handle))                               \
    X(SetEnvAttr, NARROW, hero_sql_return, (hero_sql_handle env, hero_sql_int attribute, void *value, hero_sql_int length))\
    X(SetConnectAttr, TEXT, hero_sql_return, (hero_sql_handle dbc, hero_sql_int attribute, void *value, hero_sql_int length))\
    X(GetConnectAttr, TEXT, hero_sql_return, (hero_sql_handle dbc, hero_sql_int attribute, void *value, hero_sql_int length, hero_sql_int *written))\
    X(SetStmtAttr, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_sql_int attribute, void *value, hero_sql_int length))\
    X(DriverConnect, TEXT, hero_sql_return, (hero_sql_handle dbc, void *window, hero_odbc_unit *in, hero_sql_small in_length, hero_odbc_unit *out, hero_sql_small out_room, hero_sql_small *out_length, hero_sql_usmall completion))\
    X(Connect, TEXT, hero_sql_return, (hero_sql_handle dbc, hero_odbc_unit *dsn, hero_sql_small dsn_length, hero_odbc_unit *user, hero_sql_small user_length, hero_odbc_unit *password, hero_sql_small password_length))\
    X(Disconnect, NARROW, hero_sql_return, (hero_sql_handle dbc))                                                       \
    X(GetInfo, TEXT, hero_sql_return, (hero_sql_handle dbc, hero_sql_usmall item, void *value, hero_sql_small room, hero_sql_small *length))\
    X(EndTran, NARROW, hero_sql_return, (hero_sql_small type, hero_sql_handle handle, hero_sql_small completion))       \
    X(Prepare, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *text, hero_sql_int length))                \
    X(NumParams, NARROW, hero_sql_return, (hero_sql_handle stmt, hero_sql_small *count))                                \
    X(BindParameter, NARROW, hero_sql_return, (hero_sql_handle stmt, hero_sql_usmall number, hero_sql_small direction, hero_sql_small c_type, hero_sql_small sql_type, hero_sql_ulen size, hero_sql_small digits, void *value, hero_sql_len room, hero_sql_len *indicator))\
    X(Execute, NARROW, hero_sql_return, (hero_sql_handle stmt))                                                         \
    X(ExecDirect, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *text, hero_sql_int length))             \
    X(NumResultCols, NARROW, hero_sql_return, (hero_sql_handle stmt, hero_sql_small *count))                            \
    X(DescribeCol, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_sql_usmall column, hero_odbc_unit *name, hero_sql_small room, hero_sql_small *name_length, hero_sql_small *type, hero_sql_ulen *size, hero_sql_small *digits, hero_sql_small *nullable))\
    X(ColAttribute, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_sql_usmall column, hero_sql_usmall field, void *text, hero_sql_small room, hero_sql_small *length, hero_sql_len *number))\
    X(RowCount, NARROW, hero_sql_return, (hero_sql_handle stmt, hero_sql_len *rows))                                    \
    X(Fetch, NARROW, hero_sql_return, (hero_sql_handle stmt))                                                           \
    X(MoreResults, NARROW, hero_sql_return, (hero_sql_handle stmt))                                                     \
    X(FreeStmt, NARROW, hero_sql_return, (hero_sql_handle stmt, hero_sql_usmall option))                                \
    X(GetData, NARROW, hero_sql_return, (hero_sql_handle stmt, hero_sql_usmall column, hero_sql_small c_type, void *value, hero_sql_len room, hero_sql_len *indicator))\
    X(GetDiagRec, TEXT, hero_sql_return, (hero_sql_small type, hero_sql_handle handle, hero_sql_small record, hero_odbc_unit *state, hero_sql_int *native, hero_odbc_unit *text, hero_sql_small room, hero_sql_small *length))\
    X(Drivers, TEXT, hero_sql_return, (hero_sql_handle env, hero_sql_usmall direction, hero_odbc_unit *name, hero_sql_small name_room, hero_sql_small *name_length, hero_odbc_unit *attributes, hero_sql_small attributes_room, hero_sql_small *attributes_length))\
    X(DataSources, TEXT, hero_sql_return, (hero_sql_handle env, hero_sql_usmall direction, hero_odbc_unit *name, hero_sql_small name_room, hero_sql_small *name_length, hero_odbc_unit *description, hero_sql_small description_room, hero_sql_small *description_length))\
    X(Tables, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *a, hero_sql_small a_length, hero_odbc_unit *b, hero_sql_small b_length, hero_odbc_unit *c, hero_sql_small c_length, hero_odbc_unit *d, hero_sql_small d_length))\
    X(Columns, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *a, hero_sql_small a_length, hero_odbc_unit *b, hero_sql_small b_length, hero_odbc_unit *c, hero_sql_small c_length, hero_odbc_unit *d, hero_sql_small d_length))\
    X(PrimaryKeys, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *a, hero_sql_small a_length, hero_odbc_unit *b, hero_sql_small b_length, hero_odbc_unit *c, hero_sql_small c_length))\
    X(ForeignKeys, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *a, hero_sql_small a_length, hero_odbc_unit *b, hero_sql_small b_length, hero_odbc_unit *c, hero_sql_small c_length, hero_odbc_unit *d, hero_sql_small d_length, hero_odbc_unit *e, hero_sql_small e_length, hero_odbc_unit *f, hero_sql_small f_length))\
    X(Statistics, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *a, hero_sql_small a_length, hero_odbc_unit *b, hero_sql_small b_length, hero_odbc_unit *c, hero_sql_small c_length, hero_sql_usmall unique, hero_sql_usmall reserved))\
    X(Procedures, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *a, hero_sql_small a_length, hero_odbc_unit *b, hero_sql_small b_length, hero_odbc_unit *c, hero_sql_small c_length))\
    X(ProcedureColumns, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *a, hero_sql_small a_length, hero_odbc_unit *b, hero_sql_small b_length, hero_odbc_unit *c, hero_sql_small c_length, hero_odbc_unit *d, hero_sql_small d_length))\
    X(GetTypeInfo, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_sql_small type))                                  \
    X(SpecialColumns, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_sql_usmall identifier, hero_odbc_unit *a, hero_sql_small a_length, hero_odbc_unit *b, hero_sql_small b_length, hero_odbc_unit *c, hero_sql_small c_length, hero_sql_usmall scope, hero_sql_usmall nullable))\
    X(TablePrivileges, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *a, hero_sql_small a_length, hero_odbc_unit *b, hero_sql_small b_length, hero_odbc_unit *c, hero_sql_small c_length))\
    X(ColumnPrivileges, TEXT, hero_sql_return, (hero_sql_handle stmt, hero_odbc_unit *a, hero_sql_small a_length, hero_odbc_unit *b, hero_sql_small b_length, hero_odbc_unit *c, hero_sql_small c_length, hero_odbc_unit *d, hero_sql_small d_length))

/* The functions this member calls, one slot each, found once. A text's unit
 * is the manager's: the wide call on Windows, the narrow one elsewhere. */
#define HERO_ODBC_SLOT(slot, kind, returns, parameters) returns(*slot) parameters;
typedef struct hero_odbc_calls {
    HERO_ODBC_FUNCTIONS(HERO_ODBC_SLOT)
} hero_odbc_calls;
#undef HERO_ODBC_SLOT

#endif
