/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/digests.c: the doors the compiler's verifiers hash bytes through
 * (panel 274's R7; `hero_compiler.h` declares them, `compiler/verify/
 * hashes.hero` binds them). After `sha256.c` and `sha3.c`, whose digest and
 * sponge they hand out.
 *
 * BYTES IN, BYTES OUT. The verifiers hash keys, signatures and the values
 * they compute, none of them text, so a door takes the bytes it hashes and
 * writes the bytes it makes into a buffer the caller lends, each with its
 * count (`@data: [u8] counted_by n lent`, spec § 13): no hexadecimal to
 * read back, and no `str` that would have to be UTF-8.
 *
 * WHY IN C, as `parts/sha256.c` and `parts/sums.c` said of theirs: one
 * Keccak and one SHA-256 are held to the standards' vectors for every hash
 * the compiler takes, and the verifiers hash much: ML-DSA-87 squeezes about
 * 47,000 bytes of SHAKE128 for each signature it checks, and LMS under
 * `w = 8` runs up to 6,630 SHA-256 compressions of one block, which the
 * compiler would otherwise pay at `-O0` in Heroes (each landing's commit
 * says what that measured). */

/* SHAKE128 (FIPS 202 section 6.2) of the `n` bytes at `in`, its first `m`
 * bytes written at `out`. */
void hero_bytes_shake128(const void *in, uint64_t n, void *out, uint64_t m) {
    hero_keccak_sponge(168u, 0x1Fu, (const unsigned char *)in, n, (unsigned char *)out, m);
}

/* SHAKE256 of the `n` bytes at `in`, its first `m` bytes written at `out`. */
void hero_bytes_shake256(const void *in, uint64_t n, void *out, uint64_t m) {
    hero_keccak_sponge(136u, 0x1Fu, (const unsigned char *)in, n, (unsigned char *)out, m);
}

/* SHA-256 (FIPS 180-4) of the `n` bytes at `in`, its 32 bytes written at
 * `out`: the hash LMS at SP 800-208's SHA-256/192 cuts to 24 bytes, and the
 * one a signed note's key ID is made of (panel 274's R6 and R7). */
void hero_bytes_sha256(const void *in, uint64_t n, void *out) {
    hero_sha256_digest((const unsigned char *)in, n, (unsigned char *)out);
}
