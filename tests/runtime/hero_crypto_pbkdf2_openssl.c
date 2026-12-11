/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * tests/runtime/hero_crypto_pbkdf2_openssl.c — `runtime/platform/
 * hero_crypto_pbkdf2.c`'s slots of OpenSSL 3's libcrypto held to OpenSSL's
 * own header (task 2593, panel 266's R1 shape).
 *
 * COMPILED BY THE NET'S `runtime` SUITE ALONE, never by a program's build:
 * `clang -fsyntax-only -I runtime` of this file on every Linux leg, where the
 * member's OpenSSL arm is compiled. Each slot's type must be
 * `__typeof__(&function)` under OpenSSL's declaration, the list the loader
 * reads being the list held here, so neither names a function the other does
 * not. WHERE OPENSSL'S HEADER IS MISSING THIS FILE DOES NOT COMPILE, and the
 * suite is red there, never a skip.
 */
/* OpenSSL's deprecated declarations taken away, so a slot naming one is an
 * undeclared function here: the member's word that none of its functions is
 * deprecated, held (task 3246). */
#define OPENSSL_NO_DEPRECATED

#include <openssl/err.h>
#include <openssl/evp.h>

#define HERO_PBKDF2_MD EVP_MD
#include "platform/hero_crypto_pbkdf2_openssl.h"

#define HERO_PBKDF2_HELD(function, returns, parameters)                                                                 \
    _Static_assert(__builtin_types_compatible_p(__typeof__(&function), __typeof__(((hero_pbkdf2_openssl *)0)->function)), \
                   "hero_crypto_pbkdf2.c's slot for " #function " is not OpenSSL's type");
HERO_PBKDF2_FUNCTIONS(HERO_PBKDF2_HELD)
