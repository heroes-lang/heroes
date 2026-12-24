/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sums.c: the two doors a package's sum is made through (panel 274's
 * R1 and R2; `hero_compiler.h` declares them, `compiler/module/
 * fingerprint.hero` binds them). After `os.c`, whose `hero_file_bytes` reads
 * the file, `sha384.c` and `sha3.c`.
 *
 * WHAT THEY ANSWER. Both hashes of the same bytes, the SHA-384 first, one
 * space between them, each as 96 lower-case hexadecimal digits: 193
 * characters, from which a listing's own sum, `sha384-<hex>
 * sha3-384-<hex>`, is spelt. A file's door answers one word more, a space and
 * the count of its bytes in decimal (panel 277's R7): the head of the file's
 * line in a package's listing, `<sha384> <sha3-384> <size>  <name>`, so what
 * a download will weigh is signed with what it holds and known before a byte
 * of it is asked for. A file is read once, and both hashes and the size are
 * of that one read, so no file can change between the parts of its line.
 *
 * WHY IN C, as `parts/sha256.c` said of the SHA-256 they replace: a package's
 * fingerprint covers every regular file under its root, a header or an image
 * as well as a module, a file that is not UTF-8 is no `str`, and the tree is
 * hashed at every build that reads it (R3), so the bytes are hashed where they
 * lie and never in Heroes at `-O0` (R1's route (b), refused at about +40 s a
 * `check`). */

/* The 193 characters of both hashes of `n` bytes at `p` into `out`. */
static void hero_sums_bytes(const unsigned char *p, uint64_t n, char out[193]) {
    hero_sha384_bytes(p, n, out);
    out[96] = ' ';
    hero_sha3_384_bytes(p, n, out + 97);
}

/* THE DOOR (`hero_compiler.h`): the SHA-384 and the SHA3-384 of the bytes of
 * the file at `path`, whatever they are, and how many they are, with
 * `*status` HERO_OS_OK; or "" with the read's own failure, HERO_OS_NOT_FOUND
 * or HERO_OS_FAILED. */
HeroStr hero_file_sums(const char *path, int64_t *status) {
    int64_t got = 0;
    char *buffer = hero_file_bytes(path, &got, status);
    if (buffer == NULL) return hero_str_from_bytes("", 0);
    /* The hashes, a space, an int64_t's 19 digits at most, and snprintf's
     * zero: a count of bytes is never negative. */
    char out[193 + 1 + 19 + 1];
    hero_sums_bytes((const unsigned char *)buffer, (uint64_t)got, out);
    hero_release(buffer);
    int size = snprintf(out + 193, sizeof out - 193, " %lld", (long long)got);
    *status = HERO_OS_OK;
    return hero_str_from_bytes(out, 193 + size);
}

/* Both hashes alone over a text in hand: the listing whose sum is a
 * package's, and the listing less some of its lines, which
 * `fingerprint.added` tries. */
HeroStr hero_text_sums(HeroStr text) {
    hero_str_require(text);
    char out[193];
    hero_sums_bytes((const unsigned char *)text.ptr, (uint64_t)text.len, out);
    return hero_str_from_bytes(out, 193);
}
