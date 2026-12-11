/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * tests/runtime/hero_keyring_libsecret.c — `runtime/platform/hero_keyring.c`'s
 * slots of libsecret and GIO, and the two records it lays out by hand, held to
 * libsecret's own header and GLib's beneath it (task 2593, panel 266's R1
 * shape).
 *
 * COMPILED BY THE NET'S `runtime` SUITE ALONE, never by a program's build:
 * `clang -fsyntax-only -I runtime` of this file with `pkg-config --cflags
 * libsecret-1`'s words, on every Linux leg, where the member's Linux arm is
 * compiled. Each slot's type must be `__typeof__(&function)` under the
 * library's declaration, the list the loader reads being the list held here,
 * so neither names a function the other does not; each record must be the
 * library's, its size, its alignment and every field's offset and type; and
 * each number `HERO_<name>` must equal libsecret's or GIO's `<name>` (task
 * 3246). WHERE
 * LIBSECRET'S HEADER IS MISSING THIS FILE DOES NOT COMPILE, and the suite is
 * red there, never a skip.
 */
#include <stddef.h>

#include <libsecret/secret.h>

#define HERO_GLIB_SECRET_VALUE SecretValue
#define HERO_GLIB_CANCELLABLE GCancellable
#define HERO_GLIB_DBUS_CONNECTION GDBusConnection
#define HERO_GLIB_VARIANT GVariant
#define HERO_GLIB_VARIANT_TYPE GVariantType
#define HERO_KEYRING_SCHEMA SecretSchema
#define HERO_KEYRING_GERROR GError
#include "platform/hero_keyring_libsecret.h"

#define HERO_KEYRING_HELD(slot, function, returns, parameters)                                                          \
    _Static_assert(__builtin_types_compatible_p(__typeof__(&function), __typeof__(((hero_keyring_libsecret *)0)->slot)), \
                   "hero_keyring.c's slot for " #function " is not its library's type");
HERO_KEYRING_FUNCTIONS(HERO_KEYRING_HELD)

/* A record the member lays out by hand: its size and alignment the library's,
 * and each field at the library's offset with the library's type, or, for an
 * array of records held below, its size. */
#define HERO_KEYRING_RECORD(ours, theirs)                                                                               \
    _Static_assert(sizeof(ours) == sizeof(theirs) && _Alignof(ours) == _Alignof(theirs),                               \
                   #ours " is not laid out as " #theirs);
#define HERO_KEYRING_FIELD(ours, theirs, field)                                                                         \
    _Static_assert(offsetof(ours, field) == offsetof(theirs, field)                                                     \
                       && __builtin_types_compatible_p(__typeof__(((ours *)0)->field), __typeof__(((theirs *)0)->field)), \
                   #ours "'s " #field " is not " #theirs "'s");
#define HERO_KEYRING_SPAN(ours, theirs, field)                                                                          \
    _Static_assert(offsetof(ours, field) == offsetof(theirs, field)                                                     \
                       && sizeof(((ours *)0)->field) == sizeof(((theirs *)0)->field),                                   \
                   #ours "'s " #field " does not span " #theirs "'s");

HERO_KEYRING_RECORD(hero_keyring_gerror, GError)
HERO_KEYRING_FIELD(hero_keyring_gerror, GError, domain)
HERO_KEYRING_FIELD(hero_keyring_gerror, GError, code)
HERO_KEYRING_FIELD(hero_keyring_gerror, GError, message)

HERO_KEYRING_RECORD(hero_keyring_attribute, SecretSchemaAttribute)
HERO_KEYRING_FIELD(hero_keyring_attribute, SecretSchemaAttribute, name)
HERO_KEYRING_FIELD(hero_keyring_attribute, SecretSchemaAttribute, type)

HERO_KEYRING_RECORD(hero_keyring_schema, SecretSchema)
HERO_KEYRING_FIELD(hero_keyring_schema, SecretSchema, name)
HERO_KEYRING_FIELD(hero_keyring_schema, SecretSchema, flags)
HERO_KEYRING_SPAN(hero_keyring_schema, SecretSchema, attributes)
HERO_KEYRING_FIELD(hero_keyring_schema, SecretSchema, reserved)
HERO_KEYRING_FIELD(hero_keyring_schema, SecretSchema, reserved1)
HERO_KEYRING_FIELD(hero_keyring_schema, SecretSchema, reserved2)
HERO_KEYRING_FIELD(hero_keyring_schema, SecretSchema, reserved3)
HERO_KEYRING_FIELD(hero_keyring_schema, SecretSchema, reserved4)
HERO_KEYRING_FIELD(hero_keyring_schema, SecretSchema, reserved5)
HERO_KEYRING_FIELD(hero_keyring_schema, SecretSchema, reserved6)
HERO_KEYRING_FIELD(hero_keyring_schema, SecretSchema, reserved7)

#define HERO_KEYRING_NUMBER_HELD(name, value) _Static_assert(HERO_##name == name, "hero_keyring_libsecret.h's " #name " is not its library's");
HERO_KEYRING_NUMBERS(HERO_KEYRING_NUMBER_HELD)
