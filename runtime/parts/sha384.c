/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sha384.c: the SHA-384 of bytes in hand, one half of a package's sum
 * (panel 274's R1 and R2; `parts/sums.c` holds the doors that call it, and
 * `parts/sha3.c` the other half), and one half of the pair the index's log
 * is hashed with (R5; `parts/digests.c` holds its door).
 *
 * THE ALGORITHM IS FIPS 180-4's, section 6.5, written out: SHA-512's
 * compression (section 6.4), eight 64-bit words of state and 128-byte
 * blocks, started from SHA-384's own initial value (section 5.3.4) and cut to
 * its first six words. The message is padded with a 1 bit, zeros, and its
 * length in bits as a 128-bit big-endian number (section 5.1.2), written
 * whole: the high word is `n >> 61`, so no length a `uint64_t` counts is cut.
 * Written from the standard, never from Rebel's code
 * (`.claude/rules/rebel.md`). Held to the standard's vectors and to Python's
 * `hashlib` by `tests/golden/run/sums-the-runtimes-sha384-and-sha3-384-are-
 * the-standards.hero` and by `compiler/module/fingerprint.hero`'s tests.
 *
 * Every word is unsigned, so each addition is modulo 2^64 as the standard
 * says, and no arithmetic here can reach C's undefined behaviour. */

/* Section 4.2.3: the first 64 bits of the fractional parts of the cube roots
 * of the first eighty primes. */
static const uint64_t hero_sha512_k[80] = {
    0x428a2f98d728ae22u, 0x7137449123ef65cdu, 0xb5c0fbcfec4d3b2fu, 0xe9b5dba58189dbbcu,
    0x3956c25bf348b538u, 0x59f111f1b605d019u, 0x923f82a4af194f9bu, 0xab1c5ed5da6d8118u,
    0xd807aa98a3030242u, 0x12835b0145706fbeu, 0x243185be4ee4b28cu, 0x550c7dc3d5ffb4e2u,
    0x72be5d74f27b896fu, 0x80deb1fe3b1696b1u, 0x9bdc06a725c71235u, 0xc19bf174cf692694u,
    0xe49b69c19ef14ad2u, 0xefbe4786384f25e3u, 0x0fc19dc68b8cd5b5u, 0x240ca1cc77ac9c65u,
    0x2de92c6f592b0275u, 0x4a7484aa6ea6e483u, 0x5cb0a9dcbd41fbd4u, 0x76f988da831153b5u,
    0x983e5152ee66dfabu, 0xa831c66d2db43210u, 0xb00327c898fb213fu, 0xbf597fc7beef0ee4u,
    0xc6e00bf33da88fc2u, 0xd5a79147930aa725u, 0x06ca6351e003826fu, 0x142929670a0e6e70u,
    0x27b70a8546d22ffcu, 0x2e1b21385c26c926u, 0x4d2c6dfc5ac42aedu, 0x53380d139d95b3dfu,
    0x650a73548baf63deu, 0x766a0abb3c77b2a8u, 0x81c2c92e47edaee6u, 0x92722c851482353bu,
    0xa2bfe8a14cf10364u, 0xa81a664bbc423001u, 0xc24b8b70d0f89791u, 0xc76c51a30654be30u,
    0xd192e819d6ef5218u, 0xd69906245565a910u, 0xf40e35855771202au, 0x106aa07032bbd1b8u,
    0x19a4c116b8d2d0c8u, 0x1e376c085141ab53u, 0x2748774cdf8eeb99u, 0x34b0bcb5e19b48a8u,
    0x391c0cb3c5c95a63u, 0x4ed8aa4ae3418acbu, 0x5b9cca4f7763e373u, 0x682e6ff3d6b2b8a3u,
    0x748f82ee5defb2fcu, 0x78a5636f43172f60u, 0x84c87814a1f0ab72u, 0x8cc702081a6439ecu,
    0x90befffa23631e28u, 0xa4506cebde82bde9u, 0xbef9a3f7b2c67915u, 0xc67178f2e372532bu,
    0xca273eceea26619cu, 0xd186b8c721c0c207u, 0xeada7dd6cde0eb1eu, 0xf57d4f7fee6ed178u,
    0x06f067aa72176fbau, 0x0a637dc5a2c898a6u, 0x113f9804bef90daeu, 0x1b710b35131c471bu,
    0x28db77f523047d84u, 0x32caab7b40c72493u, 0x3c9ebe0a15c9bebcu, 0x431d67c49c100d4cu,
    0x4cc5d4becb3e42b6u, 0x597f299cfc657e2au, 0x5fcb6fab3ad6faecu, 0x6c44198c4a475817u
};

static uint64_t hero_sha512_rotr(uint64_t x, unsigned n) {
    return (x >> n) | (x << (64u - n));
}

/* Section 6.4.2's steps 1 to 4 over the 128-byte block at `p`. */
static void hero_sha512_block(uint64_t h[8], const unsigned char *p) {
    uint64_t w[80];
    for (int i = 0; i < 16; i++) {
        uint64_t v = 0;
        for (int j = 0; j < 8; j++) v = (v << 8) | (uint64_t)p[8 * i + j];
        w[i] = v;
    }
    for (int i = 16; i < 80; i++) {
        uint64_t s0 = hero_sha512_rotr(w[i - 15], 1) ^ hero_sha512_rotr(w[i - 15], 8) ^ (w[i - 15] >> 7);
        uint64_t s1 = hero_sha512_rotr(w[i - 2], 19) ^ hero_sha512_rotr(w[i - 2], 61) ^ (w[i - 2] >> 6);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    uint64_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], k = h[7];
    for (int i = 0; i < 80; i++) {
        uint64_t s1 = hero_sha512_rotr(e, 14) ^ hero_sha512_rotr(e, 18) ^ hero_sha512_rotr(e, 41);
        uint64_t ch = (e & f) ^ (~e & g);
        uint64_t t1 = k + s1 + ch + hero_sha512_k[i] + w[i];
        uint64_t s0 = hero_sha512_rotr(a, 28) ^ hero_sha512_rotr(a, 34) ^ hero_sha512_rotr(a, 39);
        uint64_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint64_t t2 = s0 + maj;
        k = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }
    h[0] += a;
    h[1] += b;
    h[2] += c;
    h[3] += d;
    h[4] += e;
    h[5] += f;
    h[6] += g;
    h[7] += k;
}

/* The SHA-384 of `n` bytes at `p`, its 48 bytes written into `digest`:
 * the first six words of the state, each big-endian (section 6.5.2). */
static void hero_sha384_digest(const unsigned char *p, uint64_t n, unsigned char digest[48]) {
    uint64_t h[8] = {
        0xcbbb9d5dc1059ed8u, 0x629a292a367cd507u, 0x9159015a3070dd17u, 0x152fecd8f70e5939u,
        0x67332667ffc00b31u, 0x8eb44a8768581511u, 0xdb0c2e0d64f98fa7u, 0x47b5481dbefa4fa4u
    };
    uint64_t whole = n - n % 128u;
    for (uint64_t at = 0; at < whole; at += 128u) hero_sha512_block(h, p + at);
    unsigned char tail[256];
    uint64_t left = n - whole;
    memset(tail, 0, sizeof tail);
    if (left > 0) memcpy(tail, p + whole, (size_t)left);
    tail[left] = 0x80u;
    uint64_t room = left + 1u + 16u <= 128u ? 128u : 256u;
    uint64_t high = n >> 61;
    uint64_t low = n << 3;
    for (int i = 0; i < 8; i++) {
        tail[room - 1u - (uint64_t)i] = (unsigned char)(low >> (8 * i));
        tail[room - 9u - (uint64_t)i] = (unsigned char)(high >> (8 * i));
    }
    hero_sha512_block(h, tail);
    if (room == 256u) hero_sha512_block(h, tail + 128);
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 8; j++) digest[8 * i + j] = (unsigned char)(h[i] >> (56 - 8 * j));
    }
}

/* The SHA-384 of `n` bytes at `p`, written as 96 lower-case hexadecimal
 * digits into `out`. */
static void hero_sha384_bytes(const unsigned char *p, uint64_t n, char out[96]) {
    unsigned char digest[48];
    hero_sha384_digest(p, n, digest);
    static const char digits[] = "0123456789abcdef";
    for (int i = 0; i < 48; i++) {
        out[2 * i] = digits[digest[i] >> 4];
        out[2 * i + 1] = digits[digest[i] & 0xFu];
    }
}
