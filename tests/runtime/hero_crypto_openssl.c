/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * tests/runtime/hero_crypto_openssl.c — `runtime/platform/hero_crypto.c`'s
 * slots of OpenSSL 3's libcrypto held to OpenSSL's own headers (task 2593,
 * panel 266's R1 shape).
 *
 * COMPILED BY THE NET'S `runtime` SUITE ALONE, never by a program's build:
 * `clang -fsyntax-only -I runtime` of this file on every Linux leg, where the
 * member's OpenSSL arm is compiled. Each slot's type must be
 * `__typeof__(&function)` under OpenSSL's declaration, the list the loader
 * reads being the list held here, so neither names a function the other does
 * not; and each number `HERO_<name>` must equal OpenSSL's `<name>` (task
 * 3246). WHERE OPENSSL'S HEADERS ARE MISSING THIS FILE DOES NOT COMPILE, and
 * the suite is red there, never a skip.
 */
/* OpenSSL's deprecated declarations taken away, so a slot naming one is an
 * undeclared function here: the member's word that none of its functions is
 * deprecated, held (task 3246). */
#define OPENSSL_NO_DEPRECATED

#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/rsa.h>
#include <openssl/x509.h>

#define HERO_OSSL_CIPHER EVP_CIPHER
#define HERO_OSSL_CIPHER_CTX EVP_CIPHER_CTX
#define HERO_OSSL_ENGINE ENGINE
#define HERO_OSSL_PKEY_CTX EVP_PKEY_CTX
#define HERO_OSSL_LIB_CTX OSSL_LIB_CTX
#define HERO_OSSL_PKEY EVP_PKEY
#define HERO_OSSL_MD_CTX EVP_MD_CTX
#define HERO_OSSL_PARAM OSSL_PARAM
#define HERO_OSSL_P8INFO PKCS8_PRIV_KEY_INFO
#include "platform/hero_crypto_openssl.h"

#define HERO_CRYPTO_HELD(function, returns, parameters)                                                                 \
    _Static_assert(__builtin_types_compatible_p(__typeof__(&function), __typeof__(((hero_crypto_openssl *)0)->function)), \
                   "hero_crypto.c's slot for " #function " is not OpenSSL's type");
HERO_CRYPTO_FUNCTIONS(HERO_CRYPTO_HELD)

#define HERO_CRYPTO_NUMBER_HELD(name, value) _Static_assert(HERO_##name == name, "hero_crypto_openssl.h's " #name " is not OpenSSL's");
HERO_CRYPTO_NUMBERS(HERO_CRYPTO_NUMBER_HELD)
