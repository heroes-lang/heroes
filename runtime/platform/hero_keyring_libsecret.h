/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_keyring_libsecret.h — the functions of libsecret and GIO that
 * `hero_keyring.c`'s Linux arm finds with `dlsym`, and the two records it
 * lays out by hand, one header read by the member, which loads them, and by
 * the check that holds them to libsecret's and GLib's own headers (task 2593,
 * in panel 266's R1 shape, as `hero_crypto_openssl.h` holds OpenSSL's).
 *
 * A HEADER OF THE MEMBER ALONE: no Heroes group names it, and no header a
 * group names includes it.
 *
 * WHY THE MEMBER READS NO `libsecret/secret.h`. It opens `libsecret-1.so.0`
 * at its first call (`hero_keyring.c`, THE LINUX ARM), so the ABI it binds is
 * that library's and GLib's, whatever header the building machine has, or
 * none. So the types are held where the project judges its own code:
 * `tests/runtime/hero_keyring_libsecret.c`, which the net's `runtime` suite
 * compiles on every Linux leg against libsecret's headers, GLib's beneath
 * them, every slot asserted to `__typeof__(&function)` and each record field
 * for field, its offset and its type.
 *
 * HOW THE TWO READERS SPELL ONE LIST. Each entry of `HERO_KEYRING_FUNCTIONS`
 * is `X(slot, function, returns, parameters)`, the library's types written
 * through HERO_GLIB_SECRET_VALUE (`SecretValue`), HERO_GLIB_CANCELLABLE
 * (`GCancellable`), HERO_GLIB_DBUS_CONNECTION (`GDBusConnection`),
 * HERO_GLIB_VARIANT (`GVariant`), HERO_GLIB_VARIANT_TYPE (`GVariantType`),
 * HERO_KEYRING_SCHEMA (`SecretSchema`) and HERO_KEYRING_GERROR (`GError`),
 * which the includer defines before it includes this file: the member as
 * `void`, pointers it never reads through, `char` for the type of a reply,
 * which it hands over as GIO's own macro does, a text, and the two records
 * below; the check as the library's own. An enumeration crosses as the
 * integer clang gives it: `int` for `GBusType`, which holds -1, and
 * `unsigned int` for `GDBusCallFlags` and the schema's two, which hold no
 * negative value.
 *
 * `g_free` IS A SLOT UNDER THE LIBRARY'S OWN NAME: a release of GLib's
 * memory, never C's `free` (the net's `runtime` suite reads a call to `free`
 * anywhere outside `parts/alloc.c` as a second allocation point).
 */
#ifndef HERO_KEYRING_LIBSECRET_H
#define HERO_KEYRING_LIBSECRET_H

#include <stddef.h>
#include <stdint.h>

/* GLib's `GError`: a domain, a code and the words. */
typedef struct hero_keyring_gerror {
    uint32_t domain;
    int code;
    char *message;
} hero_keyring_gerror;

/* libsecret's `SecretSchemaAttribute` and `SecretSchema`, field for field. */
typedef struct {
    const char *name;
    unsigned int type;
} hero_keyring_attribute;

typedef struct {
    const char *name;
    unsigned int flags;
    hero_keyring_attribute attributes[32];
    int reserved;
    void *reserved1;
    void *reserved2;
    void *reserved3;
    void *reserved4;
    void *reserved5;
    void *reserved6;
    void *reserved7;
} hero_keyring_schema;

#define HERO_KEYRING_FUNCTIONS(X)                                                                                       \
    X(value_new, secret_value_new, HERO_GLIB_SECRET_VALUE *, (const char *secret, ptrdiff_t length, const char *content_type))\
    X(value_get, secret_value_get, const char *, (HERO_GLIB_SECRET_VALUE *value, size_t *length))                       \
    X(value_unref, secret_value_unref, void, (void *value))                                                             \
    X(store_binary_sync, secret_password_store_binary_sync, int, (const HERO_KEYRING_SCHEMA *schema, const char *collection, const char *label, HERO_GLIB_SECRET_VALUE *value, HERO_GLIB_CANCELLABLE *cancellable, HERO_KEYRING_GERROR **error, ...))\
    X(lookup_binary_sync, secret_password_lookup_binary_sync, HERO_GLIB_SECRET_VALUE *, (const HERO_KEYRING_SCHEMA *schema, HERO_GLIB_CANCELLABLE *cancellable, HERO_KEYRING_GERROR **error, ...))\
    X(clear_sync, secret_password_clear_sync, int, (const HERO_KEYRING_SCHEMA *schema, HERO_GLIB_CANCELLABLE *cancellable, HERO_KEYRING_GERROR **error, ...))\
    X(secret_error_quark, secret_error_get_quark, uint32_t, (void))                                                     \
    X(dbus_error_quark, g_dbus_error_quark, uint32_t, (void))                                                           \
    X(io_error_quark, g_io_error_quark, uint32_t, (void))                                                               \
    X(bus_get_sync, g_bus_get_sync, HERO_GLIB_DBUS_CONNECTION *, (int bus_type, HERO_GLIB_CANCELLABLE *cancellable, HERO_KEYRING_GERROR **error))\
    X(call_sync, g_dbus_connection_call_sync, HERO_GLIB_VARIANT *, (HERO_GLIB_DBUS_CONNECTION *connection, const char *bus_name, const char *object_path, const char *interface_name, const char *method_name, HERO_GLIB_VARIANT *parameters, const HERO_GLIB_VARIANT_TYPE *reply_type, unsigned int flags, int timeout_msec, HERO_GLIB_CANCELLABLE *cancellable, HERO_KEYRING_GERROR **error))\
    X(variant_new_parsed, g_variant_new_parsed, HERO_GLIB_VARIANT *, (const char *format, ...))                         \
    X(variant_get, g_variant_get, void, (HERO_GLIB_VARIANT *value, const char *format, ...))                            \
    X(variant_lookup, g_variant_lookup, int, (HERO_GLIB_VARIANT *dictionary, const char *key, const char *format, ...)) \
    X(variant_unref, g_variant_unref, void, (HERO_GLIB_VARIANT *value))                                                 \
    X(strfreev, g_strfreev, void, (char **strings))                                                                     \
    X(g_free, g_free, void, (void *memory))                                                                             \
    X(object_unref, g_object_unref, void, (void *object))                                                               \
    X(error_free, g_error_free, void, (HERO_KEYRING_GERROR *error))

/* The functions the Linux arm calls, one slot each, found once. */
#define HERO_KEYRING_SLOT(slot, function, returns, parameters) returns(*slot) parameters;
typedef struct hero_keyring_libsecret {
    HERO_KEYRING_FUNCTIONS(HERO_KEYRING_SLOT)
} hero_keyring_libsecret;
#undef HERO_KEYRING_SLOT

#endif
