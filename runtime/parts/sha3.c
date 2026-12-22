/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sha3.c: the one Keccak of the runtime, and the three sponges made of
 * it: SHA3-384, the other half of a package's sum (panel 274's R1 and R2;
 * `parts/sums.c` holds the doors that call it, and `parts/sha384.c` the first
 * half), and SHAKE128 and SHAKE256, the hashes ML-DSA-87's verifier draws on
 * (panel 274's R7; `parts/digests.c` holds their doors, and the door of the
 * pair the index's log is hashed with, SHA-384 then SHA3-384, R5).
 *
 * THE ALGORITHM IS FIPS 202's, written out: a sponge over Keccak-f[1600]
 * (sections 3 and 4), whose state is 25 lanes of 64 bits, lane (x, y) at
 * `a[x + 5 * y]`, each lane's bytes little-endian (section 3.1.2). SHA3-384
 * is KECCAK[768], its rate 1600 - 2 * 384 bits, 104 bytes, the message
 * followed by SHA-3's two domain bits `01` (section 6.1); SHAKE128 and
 * SHAKE256 are KECCAK[256] and KECCAK[512], their rates 168 and 136 bytes,
 * the message followed by SHAKE's four bits `1111` (section 6.2). Then
 * pad10*1 (appendix B.2), which in bytes is the suffix, 0x06 or 0x1F, after
 * the last byte of the message, zeros, and 0x80 or'ed into the last byte of
 * the block, the two meeting in one byte where the message leaves one free.
 * The output is read from the state's first `rate` bytes, and the state
 * permuted again each time they are spent (Algorithm 8, steps 8 to 10): 48
 * bytes for SHA3-384, as many as asked for SHAKE.
 *
 * ONE KECCAK, NOT TWO (panel 274's R7, lane dt-verify, 2026-12-22). ML-DSA-87
 * draws every one of its random-looking values from SHAKE128 and SHAKE256,
 * and the prototype carried its own Keccak in Heroes (`build-mldsa.md`); the
 * landing measured this one against it (the commit body has the numbers) and
 * keeps one permutation, one sponge and one set of vectors for all three
 * hashes, the SHAKE doors being `parts/digests.c`'s.
 *
 * THE STRAIGHT ROUND. Each round is theta, rho and pi, chi, iota (sections
 * 3.2.1 to 3.2.5), with rho's offsets and pi's moves written out lane by
 * lane rather than walked as a chain: panel 274's R1 chose this shape,
 * measured at 1.55 to 1.62 times SHA-256's time at `-O0`, against 2.02 to
 * 2.14 for the chained one (the compiler-engineer's prototype, whose round
 * this follows; the lines were generated from Algorithm 2's offsets and
 * Algorithm 3's moves and read). Lane (x, y), its theta applied, goes to
 * lane (y, 2x + 3y mod 5), rotated left by its offset; the round constants
 * are Algorithm 6's.
 *
 * Written from the standard, never from Rebel's code
 * (`.claude/rules/rebel.md`). Held to the standard's vectors and to Python's
 * `hashlib` by `tests/golden/run/sums-the-runtimes-sha384-and-sha3-384-are-
 * the-standards.hero` and by `compiler/module/fingerprint.hero`'s tests for
 * SHA3-384, and for SHAKE by `tests/golden/run/bytes-the-runtimes-digests-of-
 * bytes-are-the-standards.hero` and `compiler/verify/hashes.hero`'s tests.
 * Every word is unsigned, and every shift is by 1 to 63, so nothing here can
 * reach C's undefined behaviour. */

/* Algorithm 6's RC for each of the 24 rounds, from Algorithm 5's rc. */
static const uint64_t hero_keccak_rc[24] = {
    0x0000000000000001u, 0x0000000000008082u, 0x800000000000808au, 0x8000000080008000u,
    0x000000000000808bu, 0x0000000080000001u, 0x8000000080008081u, 0x8000000000008009u,
    0x000000000000008au, 0x0000000000000088u, 0x0000000080008009u, 0x000000008000000au,
    0x000000008000808bu, 0x800000000000008bu, 0x8000000000008089u, 0x8000000000008003u,
    0x8000000000008002u, 0x8000000000000080u, 0x000000000000800au, 0x800000008000000au,
    0x8000000080008081u, 0x8000000000008080u, 0x0000000080000001u, 0x8000000080008008u
};

/* A left rotation by `n`, 1 to 63: no offset of zero reaches it. */
static uint64_t hero_keccak_rotl(uint64_t x, unsigned n) {
    return (x << n) | (x >> (64u - n));
}

/* Keccak-f[1600], the 24 rounds of Algorithm 7, over the state `a`. */
static void hero_keccak_f1600(uint64_t a[25]) {
    uint64_t b[25];
    for (int round = 0; round < 24; round++) {
        /* theta: each column's parity, and what it adds to the lanes. */
        uint64_t c0 = a[0] ^ a[5] ^ a[10] ^ a[15] ^ a[20];
        uint64_t c1 = a[1] ^ a[6] ^ a[11] ^ a[16] ^ a[21];
        uint64_t c2 = a[2] ^ a[7] ^ a[12] ^ a[17] ^ a[22];
        uint64_t c3 = a[3] ^ a[8] ^ a[13] ^ a[18] ^ a[23];
        uint64_t c4 = a[4] ^ a[9] ^ a[14] ^ a[19] ^ a[24];
        uint64_t d0 = c4 ^ hero_keccak_rotl(c1, 1);
        uint64_t d1 = c0 ^ hero_keccak_rotl(c2, 1);
        uint64_t d2 = c1 ^ hero_keccak_rotl(c3, 1);
        uint64_t d3 = c2 ^ hero_keccak_rotl(c4, 1);
        uint64_t d4 = c3 ^ hero_keccak_rotl(c0, 1);
        /* rho and pi: lane (x, y) to (y, 2x + 3y mod 5), rotated. */
        b[0] = a[0] ^ d0;
        b[16] = hero_keccak_rotl(a[5] ^ d0, 36);
        b[7] = hero_keccak_rotl(a[10] ^ d0, 3);
        b[23] = hero_keccak_rotl(a[15] ^ d0, 41);
        b[14] = hero_keccak_rotl(a[20] ^ d0, 18);
        b[10] = hero_keccak_rotl(a[1] ^ d1, 1);
        b[1] = hero_keccak_rotl(a[6] ^ d1, 44);
        b[17] = hero_keccak_rotl(a[11] ^ d1, 10);
        b[8] = hero_keccak_rotl(a[16] ^ d1, 45);
        b[24] = hero_keccak_rotl(a[21] ^ d1, 2);
        b[20] = hero_keccak_rotl(a[2] ^ d2, 62);
        b[11] = hero_keccak_rotl(a[7] ^ d2, 6);
        b[2] = hero_keccak_rotl(a[12] ^ d2, 43);
        b[18] = hero_keccak_rotl(a[17] ^ d2, 15);
        b[9] = hero_keccak_rotl(a[22] ^ d2, 61);
        b[5] = hero_keccak_rotl(a[3] ^ d3, 28);
        b[21] = hero_keccak_rotl(a[8] ^ d3, 55);
        b[12] = hero_keccak_rotl(a[13] ^ d3, 25);
        b[3] = hero_keccak_rotl(a[18] ^ d3, 21);
        b[19] = hero_keccak_rotl(a[23] ^ d3, 56);
        b[15] = hero_keccak_rotl(a[4] ^ d4, 27);
        b[6] = hero_keccak_rotl(a[9] ^ d4, 20);
        b[22] = hero_keccak_rotl(a[14] ^ d4, 39);
        b[13] = hero_keccak_rotl(a[19] ^ d4, 8);
        b[4] = hero_keccak_rotl(a[24] ^ d4, 14);
        /* chi, row by row, then iota. */
        for (int y = 0; y < 25; y += 5) {
            a[y] = b[y] ^ (~b[y + 1] & b[y + 2]);
            a[y + 1] = b[y + 1] ^ (~b[y + 2] & b[y + 3]);
            a[y + 2] = b[y + 2] ^ (~b[y + 3] & b[y + 4]);
            a[y + 3] = b[y + 3] ^ (~b[y + 4] & b[y]);
            a[y + 4] = b[y + 4] ^ (~b[y] & b[y + 1]);
        }
        a[0] ^= hero_keccak_rc[round];
    }
}

/* The largest rate of the three sponges, SHAKE128's, in bytes. */
#define HERO_KECCAK_MOST_RATE 168

/* One block of `rate` bytes at `p` absorbed into the state, lanes read
 * little-endian byte by byte, so no alignment and no byte order is assumed.
 * `rate` is 104, 136 or 168, a whole number of lanes. */
static void hero_keccak_absorb(uint64_t a[25], const unsigned char *p, unsigned rate) {
    for (unsigned i = 0; i < rate / 8u; i++) {
        uint64_t v = 0;
        for (int j = 7; j >= 0; j--) v = (v << 8) | (uint64_t)p[8u * i + (unsigned)j];
        a[i] ^= v;
    }
    hero_keccak_f1600(a);
}

/* THE SPONGE (Algorithm 8): the `n` bytes at `p` absorbed `rate` bytes a
 * block, then the last block padded with `suffix` (0x06 for SHA-3, 0x1F for
 * SHAKE) and pad10*1's last bit, then `m` bytes squeezed into `out`. Neither
 * pointer is offset where its count is 0, so an empty input or output may be
 * handed as a null pointer. */
static void hero_keccak_sponge(unsigned rate, unsigned char suffix, const unsigned char *p, uint64_t n,
                               unsigned char *out, uint64_t m) {
    uint64_t a[25];
    memset(a, 0, sizeof a);
    uint64_t at = 0;
    while (n - at >= rate) {
        hero_keccak_absorb(a, p + at, rate);
        at += rate;
    }
    unsigned char block[HERO_KECCAK_MOST_RATE];
    memset(block, 0, sizeof block);
    if (n > at) memcpy(block, p + at, (size_t)(n - at));
    block[n - at] ^= suffix;
    block[rate - 1u] ^= 0x80u;
    hero_keccak_absorb(a, block, rate);
    uint64_t done = 0;
    while (done < m) {
        for (unsigned i = 0; i < rate && done < m; i++, done++) out[done] = (unsigned char)(a[i / 8u] >> (8u * (i % 8u)));
        if (done < m) hero_keccak_f1600(a);
    }
}

/* The SHA3-384 of `n` bytes at `p`, its 48 bytes written into `digest`. */
static void hero_sha3_384_digest(const unsigned char *p, uint64_t n, unsigned char digest[48]) {
    hero_keccak_sponge(104u, 0x06u, p, n, digest, 48u);
}

/* The SHA3-384 of `n` bytes at `p`, written as 96 lower-case hexadecimal
 * digits into `out`. */
static void hero_sha3_384_bytes(const unsigned char *p, uint64_t n, char out[96]) {
    unsigned char digest[48];
    hero_sha3_384_digest(p, n, digest);
    static const char digits[] = "0123456789abcdef";
    for (int i = 0; i < 48; i++) {
        out[2 * i] = digits[digest[i] >> 4];
        out[2 * i + 1] = digits[digest[i] & 0xFu];
    }
}
