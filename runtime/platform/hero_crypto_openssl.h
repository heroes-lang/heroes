/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_crypto_openssl.h — the functions of OpenSSL 3's libcrypto
 * that `hero_crypto.c`'s Linux arm finds with `dlsym`, one list read by the
 * member, which loads them, and by the check that holds them to OpenSSL's
 * own headers, and the numbers the arm passes, held the same way (tasks 2593
 * and 3246, in panel 266's R1 shape, as `hero_printing_cups.h` holds CUPS's).
 *
 * A HEADER OF THE MEMBER ALONE: no Heroes group names it, and no header a
 * group names includes it.
 *
 * WHY THE MEMBER READS NO `openssl/evp.h`. It opens `libcrypto.so.3` (or
 * `.so.4`) at its first call, so the ABI it binds is that library's, fixed
 * by its name, whatever header the building machine has, or none. So the
 * types are held where the project judges its own code:
 * `tests/runtime/hero_crypto_openssl.c`, which the net's `runtime` suite
 * compiles on every Linux leg against OpenSSL's headers.
 *
 * HOW THE TWO READERS SPELL ONE LIST. Each entry of `HERO_CRYPTO_FUNCTIONS`
 * is `X(function, returns, parameters)`, OpenSSL's types written through
 * HERO_OSSL_CIPHER (`EVP_CIPHER`), HERO_OSSL_CIPHER_CTX (`EVP_CIPHER_CTX`),
 * HERO_OSSL_ENGINE (`ENGINE`), HERO_OSSL_PKEY_CTX (`EVP_PKEY_CTX`),
 * HERO_OSSL_LIB_CTX (`OSSL_LIB_CTX`), HERO_OSSL_PKEY (`EVP_PKEY`),
 * HERO_OSSL_MD_CTX (`EVP_MD_CTX`), HERO_OSSL_PARAM (`OSSL_PARAM`) and
 * HERO_OSSL_P8INFO (`PKCS8_PRIV_KEY_INFO`), which the includer defines before it includes this file: the
 * member as `void`, pointers it never reads through; the check as OpenSSL's
 * own, where clang then holds every slot to `__typeof__(&function)`.
 */
#ifndef HERO_CRYPTO_OPENSSL_H
#define HERO_CRYPTO_OPENSSL_H

#include <stddef.h>

#define HERO_CRYPTO_FUNCTIONS(X)                                                                                        \
    X(EVP_aes_128_gcm, const HERO_OSSL_CIPHER *, (void))                                                                \
    X(EVP_aes_256_gcm, const HERO_OSSL_CIPHER *, (void))                                                                \
    X(EVP_chacha20_poly1305, const HERO_OSSL_CIPHER *, (void))                                                          \
    X(EVP_CIPHER_CTX_new, HERO_OSSL_CIPHER_CTX *, (void))                                                               \
    X(EVP_CIPHER_CTX_free, void, (HERO_OSSL_CIPHER_CTX *ctx))                                                           \
    X(EVP_EncryptInit_ex, int, (HERO_OSSL_CIPHER_CTX *ctx, const HERO_OSSL_CIPHER *cipher, HERO_OSSL_ENGINE *engine, const unsigned char *key, const unsigned char *iv))\
    X(EVP_EncryptUpdate, int, (HERO_OSSL_CIPHER_CTX *ctx, unsigned char *out, int *out_count, const unsigned char *in, int in_count))\
    X(EVP_EncryptFinal_ex, int, (HERO_OSSL_CIPHER_CTX *ctx, unsigned char *out, int *out_count))                        \
    X(EVP_DecryptInit_ex, int, (HERO_OSSL_CIPHER_CTX *ctx, const HERO_OSSL_CIPHER *cipher, HERO_OSSL_ENGINE *engine, const unsigned char *key, const unsigned char *iv))\
    X(EVP_DecryptUpdate, int, (HERO_OSSL_CIPHER_CTX *ctx, unsigned char *out, int *out_count, const unsigned char *in, int in_count))\
    X(EVP_DecryptFinal_ex, int, (HERO_OSSL_CIPHER_CTX *ctx, unsigned char *out, int *out_count))                        \
    X(EVP_CIPHER_CTX_ctrl, int, (HERO_OSSL_CIPHER_CTX *ctx, int type, int arg, void *ptr))                              \
    X(RAND_bytes, int, (unsigned char *buffer, int count))                                                              \
    X(EVP_PKEY_CTX_new_from_name, HERO_OSSL_PKEY_CTX *, (HERO_OSSL_LIB_CTX *library, const char *name, const char *properties))\
    X(EVP_PKEY_CTX_new_from_pkey, HERO_OSSL_PKEY_CTX *, (HERO_OSSL_LIB_CTX *library, HERO_OSSL_PKEY *pkey, const char *properties))\
    X(EVP_PKEY_CTX_free, void, (HERO_OSSL_PKEY_CTX *ctx))                                                               \
    X(EVP_PKEY_keygen_init, int, (HERO_OSSL_PKEY_CTX *ctx))                                                             \
    X(EVP_PKEY_CTX_set_group_name, int, (HERO_OSSL_PKEY_CTX *ctx, const char *name))                                    \
    X(EVP_PKEY_CTX_set_rsa_keygen_bits, int, (HERO_OSSL_PKEY_CTX *ctx, int bits))                                       \
    X(EVP_PKEY_generate, int, (HERO_OSSL_PKEY_CTX *ctx, HERO_OSSL_PKEY **pkey))                                         \
    X(EVP_PKEY_free, void, (HERO_OSSL_PKEY *pkey))                                                                      \
    X(EVP_PKEY_is_a, int, (const HERO_OSSL_PKEY *pkey, const char *name))                                               \
    X(EVP_MD_CTX_new, HERO_OSSL_MD_CTX *, (void))                                                                       \
    X(EVP_MD_CTX_free, void, (HERO_OSSL_MD_CTX *ctx))                                                                   \
    X(EVP_DigestSignInit_ex, int, (HERO_OSSL_MD_CTX *ctx, HERO_OSSL_PKEY_CTX **pkey_ctx, const char *digest, HERO_OSSL_LIB_CTX *library, const char *properties, HERO_OSSL_PKEY *pkey, const HERO_OSSL_PARAM *params))\
    X(EVP_DigestSign, int, (HERO_OSSL_MD_CTX *ctx, unsigned char *signature, size_t *signature_count, const unsigned char *message, size_t count))\
    X(EVP_DigestVerifyInit_ex, int, (HERO_OSSL_MD_CTX *ctx, HERO_OSSL_PKEY_CTX **pkey_ctx, const char *digest, HERO_OSSL_LIB_CTX *library, const char *properties, HERO_OSSL_PKEY *pkey, const HERO_OSSL_PARAM *params))\
    X(EVP_DigestVerify, int, (HERO_OSSL_MD_CTX *ctx, const unsigned char *signature, size_t signature_count, const unsigned char *message, size_t count))\
    X(EVP_PKEY_CTX_set_rsa_padding, int, (HERO_OSSL_PKEY_CTX *ctx, int padding))                                        \
    X(EVP_PKEY_CTX_set_rsa_pss_saltlen, int, (HERO_OSSL_PKEY_CTX *ctx, int length))                                     \
    X(EVP_PKEY_CTX_set_rsa_oaep_md_name, int, (HERO_OSSL_PKEY_CTX *ctx, const char *digest, const char *properties))    \
    X(EVP_PKEY_CTX_set_rsa_mgf1_md_name, int, (HERO_OSSL_PKEY_CTX *ctx, const char *digest, const char *properties))    \
    X(EVP_PKEY_encrypt_init, int, (HERO_OSSL_PKEY_CTX *ctx))                                                            \
    X(EVP_PKEY_encrypt, int, (HERO_OSSL_PKEY_CTX *ctx, unsigned char *out, size_t *out_count, const unsigned char *in, size_t in_count))\
    X(EVP_PKEY_decrypt_init, int, (HERO_OSSL_PKEY_CTX *ctx))                                                            \
    X(EVP_PKEY_decrypt, int, (HERO_OSSL_PKEY_CTX *ctx, unsigned char *out, size_t *out_count, const unsigned char *in, size_t in_count))\
    X(EVP_PKEY_derive_init, int, (HERO_OSSL_PKEY_CTX *ctx))                                                             \
    X(EVP_PKEY_derive_set_peer, int, (HERO_OSSL_PKEY_CTX *ctx, HERO_OSSL_PKEY *peer))                                   \
    X(EVP_PKEY_derive, int, (HERO_OSSL_PKEY_CTX *ctx, unsigned char *secret, size_t *count))                            \
    X(d2i_PKCS8_PRIV_KEY_INFO, HERO_OSSL_P8INFO *, (HERO_OSSL_P8INFO **out, const unsigned char **in, long count))      \
    X(EVP_PKCS82PKEY, HERO_OSSL_PKEY *, (const HERO_OSSL_P8INFO *info))                                                 \
    X(PKCS8_PRIV_KEY_INFO_free, void, (HERO_OSSL_P8INFO *info))                                                         \
    X(EVP_PKEY2PKCS8, HERO_OSSL_P8INFO *, (const HERO_OSSL_PKEY *pkey))                                                 \
    X(i2d_PKCS8_PRIV_KEY_INFO, int, (const HERO_OSSL_P8INFO *info, unsigned char **out))                                \
    X(d2i_PUBKEY, HERO_OSSL_PKEY *, (HERO_OSSL_PKEY **out, const unsigned char **in, long count))                       \
    X(i2d_PUBKEY, int, (const HERO_OSSL_PKEY *pkey, unsigned char **out))                                               \
    X(ERR_get_error, unsigned long, (void))                                                                             \
    X(ERR_error_string_n, void, (unsigned long error, char *buffer, size_t count))                                      \
    X(ERR_clear_error, void, (void))

/* The functions this arm calls, one slot each, found once. */
#define HERO_CRYPTO_SLOT(function, returns, parameters) returns(*function) parameters;
typedef struct hero_crypto_openssl {
    HERO_CRYPTO_FUNCTIONS(HERO_CRYPTO_SLOT)
} hero_crypto_openssl;
#undef HERO_CRYPTO_SLOT

/* OpenSSL's numbers the arm passes, each `X(name, value)` with OpenSSL's own
 * name: the member reads `HERO_<name>`, an enumeration constant of `value`
 * made below, and the check holds it equal to OpenSSL's `<name>`. */
#define HERO_CRYPTO_NUMBERS(X)                                                                                          \
    X(EVP_CTRL_AEAD_SET_IVLEN, 0x9)                                                                                     \
    X(EVP_CTRL_AEAD_GET_TAG, 0x10)                                                                                      \
    X(EVP_CTRL_AEAD_SET_TAG, 0x11)                                                                                      \
    X(RSA_PKCS1_PADDING, 1)                                                                                             \
    X(RSA_PKCS1_OAEP_PADDING, 4)                                                                                        \
    X(RSA_PKCS1_PSS_PADDING, 6)                                                                                         \
    X(RSA_PSS_SALTLEN_DIGEST, (-1))

#define HERO_CRYPTO_NUMBER(name, value) HERO_##name = value,
enum { HERO_CRYPTO_NUMBERS(HERO_CRYPTO_NUMBER) };
#undef HERO_CRYPTO_NUMBER

#endif
