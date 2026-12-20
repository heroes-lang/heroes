/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * tests/runtime/hero_tls_openssl.c — `runtime/platform/hero_tls.c`'s slots
 * of OpenSSL's libssl and libcrypto, and the numbers its Linux engine passes
 * and reads, held to OpenSSL's own headers (tasks 2593 and 3229, panel 266's
 * R1 shape, as `hero_crypto_openssl.c` holds `hero_crypto.c`'s).
 *
 * COMPILED BY THE NET'S `runtime` SUITE ALONE, never by a program's build:
 * `clang -fsyntax-only -I runtime` of this file on every Linux leg, where the
 * member's OpenSSL engine is compiled. Each slot's type must be
 * `__typeof__(&function)` under OpenSSL's declaration, the list the loader
 * reads being the list held here, so neither names a function the other does
 * not, and the two callbacks a slot takes are held with it; and each number
 * `HERO_<name>` must equal OpenSSL's `<name>`. WHERE OPENSSL'S HEADERS ARE
 * MISSING THIS FILE DOES NOT COMPILE, and the suite is red there, never a
 * skip.
 */
/* OpenSSL's deprecated declarations taken away, so a slot naming one is an
 * undeclared function here: the member's word that none of its functions is
 * deprecated, held as `hero_crypto_openssl.c` holds libcrypto's, whole
 * against an OpenSSL 3. AGAINST AN OPENSSL 4 ONE FUNCTION IS KEPT: 4.0
 * deprecates `SSL_set1_host` for `SSL_set1_dnsname`, which no OpenSSL 3 has,
 * and the member binds `libssl.so.3` first and either library by one slot
 * (read in 4.1.1's `ssl.h`, 2026-12-20). So against a 4 the API asked is
 * 3.6's, every declaration deprecated by 3.6 or before taken away and 4.0's
 * kept; `configuration.h` names the level a library was built for and
 * includes nothing, so it is read before the level is chosen. */
#include <openssl/configuration.h>
#if OPENSSL_CONFIGURED_API >= 40000
#define OPENSSL_API_COMPAT 30600
#endif
#define OPENSSL_NO_DEPRECATED

#include <openssl/bio.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/ssl.h>
#include <openssl/tls1.h>
#include <openssl/x509.h>
#include <openssl/x509_vfy.h>

#define HERO_OSSL_SSL_METHOD SSL_METHOD
#define HERO_OSSL_SSL_CTX SSL_CTX
#define HERO_OSSL_SSL SSL
#define HERO_OSSL_X509 X509
#define HERO_OSSL_X509_STORE X509_STORE
#define HERO_OSSL_X509_STORE_CTX X509_STORE_CTX
#define HERO_OSSL_X509_VERIFY_PARAM X509_VERIFY_PARAM
#define HERO_OSSL_BIO_METHOD BIO_METHOD
#define HERO_OSSL_BIO BIO
#define HERO_OSSL_PKEY EVP_PKEY
/* `const` where OpenSSL 4 declares it and 3 does not (the header's note). */
#if OPENSSL_VERSION_MAJOR >= 4
#define HERO_OSSL_CONST_SINCE_4 const
#else
#define HERO_OSSL_CONST_SINCE_4
#endif
#include "platform/hero_tls_openssl.h"

#define HERO_TLS_OPENSSL_HELD(function, returns, parameters)                                                            \
    _Static_assert(__builtin_types_compatible_p(__typeof__(&function), __typeof__(((hero_tls_openssl *)0)->function)), \
                   "hero_tls.c's slot for " #function " is not OpenSSL's type");
HERO_TLS_OPENSSL_FUNCTIONS(HERO_TLS_OPENSSL_HELD)

#define HERO_TLS_OPENSSL_NUMBER_HELD(name, value) _Static_assert(HERO_##name == name, "hero_tls_openssl.h's " #name " is not OpenSSL's");
HERO_TLS_OPENSSL_NUMBERS(HERO_TLS_OPENSSL_NUMBER_HELD)
