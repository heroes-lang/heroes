/* The four functions door.swift exports with `@c`, declared by hand for the
 * signer's `extern` group to be held to; `native.hero` compiles this header
 * beside the one swiftc writes, and clang refuses the pair where they
 * disagree, so the hand header is held to the Swift it declares. */
#ifndef HEROES_SIGNER_DOOR_H
#define HEROES_SIGNER_DOOR_H
#include <stdint.h>
int64_t hero_signer_mldsa87_make(int64_t enclave, uint8_t *blob, int64_t blob_cap, uint8_t *pk, int64_t pk_cap);
int64_t hero_signer_mldsa87_public(int64_t enclave, const uint8_t *blob, int64_t blob_count, uint8_t *pk, int64_t pk_cap);
int64_t hero_signer_mldsa87_sign(int64_t enclave, int64_t asking, const uint8_t *blob, int64_t blob_count, const uint8_t *msg, int64_t msg_count, uint8_t *sig, int64_t sig_cap);
int64_t hero_signer_mldsa87_verify(const uint8_t *pk, int64_t pk_count, const uint8_t *msg, int64_t msg_count, const uint8_t *sig, int64_t sig_count);
#endif
