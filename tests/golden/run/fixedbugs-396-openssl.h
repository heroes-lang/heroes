#ifndef FIXEDBUGS_396_OPENSSL_H
#define FIXEDBUGS_396_OPENSSL_H

/* Defect 396's own function (lane b13-land-buf, 2026-10-07): OpenSSL's, read
   whole. OpenSSL 3 marks `SHA256_Init` and its two siblings deprecated, and a
   clang warning on a correct program fails the `warnings` suite, so this
   header asks OpenSSL not to mark them, and names the `const EVP_MD` its
   digests are, which OpenSSL gives no name of its own. */
#define OPENSSL_SUPPRESS_DEPRECATED 1
#include <openssl/sha.h>
#include <openssl/evp.h>
typedef const EVP_MD hero_const_md;

#endif
