/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_tls_openssl.h — the functions of OpenSSL's libssl and
 * libcrypto that `hero_tls.c`'s Linux engine finds with `dlsym`, one list
 * read by the member, which loads them, and by the check that holds them to
 * OpenSSL's own headers, and the numbers the engine passes and reads, held
 * the same way (tasks 2593 and 3229, in panel 266's R1 shape, as
 * `hero_crypto_openssl.h` holds libcrypto's for `hero_crypto.c`).
 *
 * A HEADER OF THE MEMBER ALONE: no Heroes group names it, and no header a
 * group names includes it.
 *
 * WHY THE MEMBER READS NO `openssl/ssl.h`. It opens `libssl.so.3` with
 * `libcrypto.so.3` (or the `.so.4` pair) at its first call, so the ABI it
 * binds is those libraries', fixed by their names, whatever header the
 * building machine has, or none. So the types are held where the project
 * judges its own code: `tests/runtime/hero_tls_openssl.c`, which the net's
 * `runtime` suite compiles on every Linux leg against OpenSSL's headers.
 *
 * HOW THE TWO READERS SPELL ONE LIST. Each entry of
 * `HERO_TLS_OPENSSL_FUNCTIONS` is `X(function, returns, parameters)`, in the
 * order the loader looks for them, OpenSSL's types written through
 * HERO_OSSL_SSL_METHOD (`SSL_METHOD`), HERO_OSSL_SSL_CTX (`SSL_CTX`),
 * HERO_OSSL_SSL (`SSL`), HERO_OSSL_X509 (`X509`), HERO_OSSL_X509_STORE
 * (`X509_STORE`), HERO_OSSL_X509_STORE_CTX (`X509_STORE_CTX`),
 * HERO_OSSL_X509_VERIFY_PARAM (`X509_VERIFY_PARAM`), HERO_OSSL_BIO_METHOD
 * (`BIO_METHOD`), HERO_OSSL_BIO (`BIO`) and HERO_OSSL_PKEY (`EVP_PKEY`),
 * which the includer defines before it includes this file: the member as
 * `void`, pointers it never reads through; the check as OpenSSL's own, where
 * clang then holds every slot to `__typeof__(&function)`. The two callbacks
 * a slot takes are spelled whole, as OpenSSL's `SSL_verify_cb` and
 * `SSL_CTX_alpn_select_cb_func`, so the callback the member hands is held
 * with them.
 *
 * ONE DIFFERENCE BETWEEN OPENSSL 3 AND 4 IS SPELLED IN THE LIST:
 * HERO_OSSL_CONST_SINCE_4, on `X509_STORE_add_cert`'s certificate, which
 * OpenSSL 4.0 declares `const X509 *` where 3 declares `X509 *` (read in
 * 3.5.10's and 4.1.1's `x509_vfy.h`, 2026-12-20). The check spells it
 * `const` against a 4 and nothing against a 3, so each leg holds the slot to
 * the header it has; the member, which binds either library by one slot,
 * spells it as 3 does, a qualifier on the pointee that no C ABI passes.
 */
#ifndef HERO_TLS_OPENSSL_H
#define HERO_TLS_OPENSSL_H

#include <stddef.h>

#define HERO_TLS_OPENSSL_FUNCTIONS(X)                                                                                   \
    X(TLS_client_method, const HERO_OSSL_SSL_METHOD *, (void))                                                          \
    X(TLS_server_method, const HERO_OSSL_SSL_METHOD *, (void))                                                          \
    X(SSL_CTX_new, HERO_OSSL_SSL_CTX *, (const HERO_OSSL_SSL_METHOD *method))                                           \
    X(SSL_CTX_free, void, (HERO_OSSL_SSL_CTX *ctx))                                                                     \
    X(SSL_CTX_ctrl, long, (HERO_OSSL_SSL_CTX *ctx, int cmd, long larg, void *parg))                                     \
    X(SSL_CTX_set_default_verify_paths, int, (HERO_OSSL_SSL_CTX *ctx))                                                  \
    X(SSL_CTX_set_verify, void, (HERO_OSSL_SSL_CTX *ctx, int mode, int (*callback)(int preverified, HERO_OSSL_X509_STORE_CTX *store)))\
    X(SSL_CTX_get_cert_store, HERO_OSSL_X509_STORE *, (const HERO_OSSL_SSL_CTX *ctx))                                   \
    X(SSL_CTX_set_alpn_protos, int, (HERO_OSSL_SSL_CTX *ctx, const unsigned char *protos, unsigned int count))          \
    X(SSL_CTX_set_alpn_select_cb, void, (HERO_OSSL_SSL_CTX *ctx, int (*callback)(HERO_OSSL_SSL *ssl, const unsigned char **out, unsigned char *out_count, const unsigned char *in, unsigned int in_count, void *arg), void *arg))\
    X(SSL_CTX_use_certificate, int, (HERO_OSSL_SSL_CTX *ctx, HERO_OSSL_X509 *x509))                                     \
    X(SSL_CTX_use_PrivateKey, int, (HERO_OSSL_SSL_CTX *ctx, HERO_OSSL_PKEY *pkey))                                      \
    X(SSL_CTX_check_private_key, int, (const HERO_OSSL_SSL_CTX *ctx))                                                   \
    X(SSL_new, HERO_OSSL_SSL *, (HERO_OSSL_SSL_CTX *ctx))                                                               \
    X(SSL_free, void, (HERO_OSSL_SSL *ssl))                                                                             \
    X(SSL_set_connect_state, void, (HERO_OSSL_SSL *ssl))                                                                \
    X(SSL_set_accept_state, void, (HERO_OSSL_SSL *ssl))                                                                 \
    X(SSL_set_bio, void, (HERO_OSSL_SSL *ssl, HERO_OSSL_BIO *rbio, HERO_OSSL_BIO *wbio))                                \
    X(SSL_do_handshake, int, (HERO_OSSL_SSL *ssl))                                                                      \
    X(SSL_read, int, (HERO_OSSL_SSL *ssl, void *buffer, int count))                                                     \
    X(SSL_write, int, (HERO_OSSL_SSL *ssl, const void *data, int count))                                                \
    X(SSL_shutdown, int, (HERO_OSSL_SSL *ssl))                                                                          \
    X(SSL_get_error, int, (const HERO_OSSL_SSL *ssl, int answer))                                                       \
    X(SSL_set1_host, int, (HERO_OSSL_SSL *ssl, const char *host))                                                       \
    X(SSL_ctrl, long, (HERO_OSSL_SSL *ssl, int cmd, long larg, void *parg))                                             \
    X(SSL_get_verify_result, long, (const HERO_OSSL_SSL *ssl))                                                          \
    X(SSL_version, int, (const HERO_OSSL_SSL *ssl))                                                                     \
    X(SSL_get0_alpn_selected, void, (const HERO_OSSL_SSL *ssl, const unsigned char **data, unsigned int *count))        \
    X(SSL_get0_param, HERO_OSSL_X509_VERIFY_PARAM *, (HERO_OSSL_SSL *ssl))                                              \
    X(X509_VERIFY_PARAM_set1_ip_asc, int, (HERO_OSSL_X509_VERIFY_PARAM *param, const char *ip))                         \
    X(BIO_s_mem, const HERO_OSSL_BIO_METHOD *, (void))                                                                  \
    X(BIO_new, HERO_OSSL_BIO *, (const HERO_OSSL_BIO_METHOD *method))                                                   \
    X(BIO_read, int, (HERO_OSSL_BIO *bio, void *buffer, int count))                                                     \
    X(BIO_write, int, (HERO_OSSL_BIO *bio, const void *data, int count))                                                \
    X(BIO_ctrl, long, (HERO_OSSL_BIO *bio, int cmd, long larg, void *parg))                                             \
    X(BIO_free, int, (HERO_OSSL_BIO *bio))                                                                              \
    X(d2i_X509, HERO_OSSL_X509 *, (HERO_OSSL_X509 **out, const unsigned char **in, long count))                         \
    X(X509_free, void, (HERO_OSSL_X509 *x509))                                                                          \
    X(d2i_AutoPrivateKey, HERO_OSSL_PKEY *, (HERO_OSSL_PKEY **out, const unsigned char **in, long count))               \
    X(EVP_PKEY_free, void, (HERO_OSSL_PKEY *pkey))                                                                      \
    X(X509_STORE_add_cert, int, (HERO_OSSL_X509_STORE *store, HERO_OSSL_CONST_SINCE_4 HERO_OSSL_X509 *x509))            \
    X(ERR_get_error, unsigned long, (void))                                                                             \
    X(ERR_error_string_n, void, (unsigned long error, char *buffer, size_t count))                                      \
    X(ERR_clear_error, void, (void))                                                                                    \
    X(X509_verify_cert_error_string, const char *, (long error))                                                        \
    X(X509_get_default_cert_file, const char *, (void))                                                                 \
    X(X509_get_default_cert_dir, const char *, (void))                                                                  \
    X(X509_get_default_cert_file_env, const char *, (void))                                                             \
    X(X509_get_default_cert_dir_env, const char *, (void))

/* The functions this engine calls, one slot each, found once. */
#define HERO_TLS_OPENSSL_SLOT(function, returns, parameters) returns(*function) parameters;
typedef struct hero_tls_openssl {
    HERO_TLS_OPENSSL_FUNCTIONS(HERO_TLS_OPENSSL_SLOT)
} hero_tls_openssl;
#undef HERO_TLS_OPENSSL_SLOT

/* OpenSSL's numbers the engine passes and reads, each `X(name, value)` with
 * OpenSSL's own name, as its manual pages spell it: the member reads
 * `HERO_<name>`, an enumeration constant of `value` made below, and the
 * check holds it equal to OpenSSL's `<name>`. */
#define HERO_TLS_OPENSSL_NUMBERS(X)                                                                                     \
    X(SSL_ERROR_NONE, 0)                                                                                                \
    X(SSL_ERROR_SSL, 1)                                                                                                 \
    X(SSL_ERROR_WANT_READ, 2)                                                                                           \
    X(SSL_ERROR_WANT_WRITE, 3)                                                                                          \
    X(SSL_ERROR_SYSCALL, 5)                                                                                             \
    X(SSL_ERROR_ZERO_RETURN, 6)                                                                                         \
    X(SSL_VERIFY_NONE, 0)                                                                                               \
    X(SSL_VERIFY_PEER, 1)                                                                                               \
    X(SSL_CTRL_SET_TLSEXT_HOSTNAME, 55)                                                                                 \
    X(SSL_CTRL_CHAIN_CERT, 89)                                                                                          \
    X(SSL_CTRL_SET_MIN_PROTO_VERSION, 123)                                                                              \
    X(TLSEXT_NAMETYPE_host_name, 0)                                                                                     \
    X(TLS1_2_VERSION, 0x0303)                                                                                           \
    X(TLS1_3_VERSION, 0x0304)                                                                                           \
    X(SSL_TLSEXT_ERR_OK, 0)                                                                                             \
    X(SSL_TLSEXT_ERR_NOACK, 3)                                                                                          \
    X(BIO_CTRL_PENDING, 10)                                                                                             \
    X(BIO_C_SET_BUF_MEM_EOF_RETURN, 130)                                                                                \
    X(X509_V_OK, 0)                                                                                                     \
    X(X509_V_ERR_UNABLE_TO_GET_ISSUER_CERT, 2)                                                                          \
    X(X509_V_ERR_CERT_SIGNATURE_FAILURE, 7)                                                                             \
    X(X509_V_ERR_CERT_NOT_YET_VALID, 9)                                                                                 \
    X(X509_V_ERR_CERT_HAS_EXPIRED, 10)                                                                                  \
    X(X509_V_ERR_DEPTH_ZERO_SELF_SIGNED_CERT, 18)                                                                       \
    X(X509_V_ERR_SELF_SIGNED_CERT_IN_CHAIN, 19)                                                                         \
    X(X509_V_ERR_UNABLE_TO_GET_ISSUER_CERT_LOCALLY, 20)                                                                 \
    X(X509_V_ERR_UNABLE_TO_VERIFY_LEAF_SIGNATURE, 21)                                                                   \
    X(X509_V_ERR_CERT_REVOKED, 23)                                                                                      \
    X(X509_V_ERR_CERT_UNTRUSTED, 27)                                                                                    \
    X(X509_V_ERR_HOSTNAME_MISMATCH, 62)                                                                                 \
    X(X509_V_ERR_IP_ADDRESS_MISMATCH, 64)

#define HERO_TLS_OPENSSL_NUMBER(name, value) HERO_##name = value,
enum { HERO_TLS_OPENSSL_NUMBERS(HERO_TLS_OPENSSL_NUMBER) };
#undef HERO_TLS_OPENSSL_NUMBER

#endif
