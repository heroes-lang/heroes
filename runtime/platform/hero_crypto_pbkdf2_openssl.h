/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_crypto_pbkdf2_openssl.h — the functions of OpenSSL 3's
 * libcrypto that `hero_crypto_pbkdf2.c`'s Linux arm finds with `dlsym`, one
 * list read by the member, which loads them, and by the check that holds them
 * to OpenSSL's own header (task 2593, in panel 266's R1 shape, as
 * `hero_printing_cups.h` holds CUPS's).
 *
 * A HEADER OF THE MEMBER ALONE: no Heroes group names it, and no header a
 * group names includes it.
 *
 * WHY THE MEMBER READS NO `openssl/evp.h`. It opens `libcrypto.so.3` (or
 * `.so.4`) at its first call, so the ABI it binds is that library's, fixed
 * by its name, whatever header the building machine has, or none. So the
 * types are held where the project judges its own code:
 * `tests/runtime/hero_crypto_pbkdf2_openssl.c`, which the net's `runtime`
 * suite compiles on every Linux leg against OpenSSL's headers.
 *
 * HOW THE TWO READERS SPELL ONE LIST. Each entry of `HERO_PBKDF2_FUNCTIONS`
 * is `X(function, returns, parameters)`, a message digest written
 * `HERO_PBKDF2_MD`, which the includer defines before it includes this file:
 * the member as `void`, a pointer it never reads through; the check as
 * OpenSSL's `EVP_MD`, where clang then holds every slot to
 * `__typeof__(&function)`.
 */
#ifndef HERO_CRYPTO_PBKDF2_OPENSSL_H
#define HERO_CRYPTO_PBKDF2_OPENSSL_H

#include <stddef.h>

#define HERO_PBKDF2_FUNCTIONS(X)                                                                                        \
    X(EVP_sha1, const HERO_PBKDF2_MD *, (void))                                                                         \
    X(EVP_sha256, const HERO_PBKDF2_MD *, (void))                                                                       \
    X(EVP_sha384, const HERO_PBKDF2_MD *, (void))                                                                       \
    X(EVP_sha512, const HERO_PBKDF2_MD *, (void))                                                                       \
    X(PKCS5_PBKDF2_HMAC, int,                                                                                           \
      (const char *password, int password_count, const unsigned char *salt, int salt_count, int iterations,            \
       const HERO_PBKDF2_MD *digest, int count, unsigned char *out))                                                    \
    X(ERR_get_error, unsigned long, (void))                                                                             \
    X(ERR_error_string_n, void, (unsigned long error, char *buffer, size_t count))

/* The functions this arm calls, one slot each, found once. */
#define HERO_PBKDF2_SLOT(function, returns, parameters) returns(*function) parameters;
typedef struct hero_pbkdf2_openssl {
    HERO_PBKDF2_FUNCTIONS(HERO_PBKDF2_SLOT)
} hero_pbkdf2_openssl;
#undef HERO_PBKDF2_SLOT

#endif
