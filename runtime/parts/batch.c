/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/batch.c: one answer of `git cat-file --batch` split into its objects'
 * files, so a git source is fetched with one `git` process where it took one
 * a file (panel 270's R2, feature 3222; `hero_compiler.h` declares it and
 * `compiler/fetch/git_batch.hero` binds it). After `os.c`, whose
 * `hero_file_opened` opens the answer and which defines `hero_fs_why_code`.
 *
 * WHY IN C. An object of a package's tree is any bytes, a PNG among them, and
 * a `str` holds only UTF-8 (spec § 3), so the bytes go from the answer's file
 * to files of their own here, where they lie, as `sha256.c` hashes them where
 * they lie. Only the copying is done here: every header line is handed back
 * as text, so the compiler holds each object's name, type and size to what it
 * asked before anything this wrote is placed, and the rules of what a package
 * may hold stay in Heroes.
 *
 * THE ANSWER'S SHAPE is git's own (git-cat-file(1), BATCH OUTPUT): for each
 * object asked, one line `<object> SP <type> SP <size> LF`, then `<size>`
 * bytes, then LF; for one git cannot give, one line of two fields, `<object>
 * SP missing LF` or `ambiguous`, and nothing after it. The answer is read
 * once, front to back, 64 KiB at a time, so no package is ever held whole in
 * memory, whatever its size. */

#include <errno.h>
#include <stdio.h>
#include <string.h>

/* The longest header line read: an object's name in SHA-256's 64 digits, a
 * type and a size take under 100 bytes, so a line past this is no header of
 * git's and the answer is refused as unframed. */
#define HERO_BATCH_HEAD_MOST 1024
/* The bytes copied at a time from the answer to an object's file. */
#define HERO_BATCH_CHUNK 65536

/* The header lines read so far, each with its LF, grown by doubling. */
typedef struct {
    char *bytes;
    size_t len;
    size_t room;
} HeroBatchHeads;

static void hero_batch_heads_add(HeroBatchHeads *h, const char *s, size_t n) {
    if (h->len + n > h->room) {
        size_t room = h->room == 0 ? 256 : h->room;
        while (room < h->len + n) room *= 2;
        char *grown = hero_alloc(room);
        if (h->len > 0) memcpy(grown, h->bytes, h->len);
        if (h->bytes != NULL) hero_release(h->bytes);
        h->bytes = grown;
        h->room = room;
    }
    memcpy(h->bytes + h->len, s, n);
    h->len += n;
}

/* The size a header's third field writes, or -1 where that field is not one:
 * one to nineteen decimal digits and at most INT64_MAX. */
static int64_t hero_batch_size(const char *s, size_t n) {
    if (n == 0 || n > 19) return -1;
    uint64_t value = 0;
    for (size_t i = 0; i < n; i += 1) {
        if (s[i] < '0' || s[i] > '9') return -1;
        value = value * 10u + (uint64_t)(s[i] - '0');
    }
    return value > (uint64_t)INT64_MAX ? -1 : (int64_t)value;
}

/* How a split ended, before it is told through `*status`. */
#define HERO_BATCH_WHOLE 0
#define HERO_BATCH_UNFRAMED 1
#define HERO_BATCH_IO 2
#define HERO_BATCH_NOT_TEXT 3

/* `size` bytes of `in` copied into a new file at `path`, through `chunk`. */
static int hero_batch_copied(FILE *in, const char *path, int64_t size, char *chunk) {
    hero_fs_own_ask();
    FILE *out = hero_named_stream(path, "wb");
    if (out == NULL) {
        hero_fs_why_code = (int64_t)hero_fs_own_why(HERO_WHY_OPEN);
        return HERO_BATCH_IO;
    }
    int64_t left = size;
    int ended = HERO_BATCH_WHOLE;
    while (left > 0) {
        size_t want = left > HERO_BATCH_CHUNK ? (size_t)HERO_BATCH_CHUNK : (size_t)left;
        hero_fs_own_ask();
        size_t got = fread(chunk, 1, want, in);
        if (got > 0 && fwrite(chunk, 1, got, out) != got) {
            hero_fs_why_code = (int64_t)hero_fs_own_why(HERO_WHY_WRITE);
            ended = HERO_BATCH_IO;
            break;
        }
        left -= (int64_t)got;
        if (got < want) {
            /* The answer ended inside an object: git's I/O or a cut answer. */
            if (ferror(in)) {
                hero_fs_why_code = (int64_t)hero_fs_own_why(HERO_WHY_READ);
                ended = HERO_BATCH_IO;
            } else {
                ended = HERO_BATCH_UNFRAMED;
            }
            break;
        }
    }
    hero_fs_own_ask();
    if (fclose(out) != 0 && ended == HERO_BATCH_WHOLE) {
        hero_fs_why_code = (int64_t)hero_fs_own_why(HERO_WHY_WRITE);
        ended = HERO_BATCH_IO;
    }
    return ended;
}

/* One object's header read into `line` and added to `heads`; its content, if
 * it has one, written to `<dir>/<k>`; and the LF after it read. */
static int hero_batch_one(FILE *in, const char *dir, int64_t k, HeroBatchHeads *heads, char *chunk) {
    char line[HERO_BATCH_HEAD_MOST];
    size_t n = 0;
    int c;
    hero_fs_own_ask();
    while ((c = getc(in)) != EOF && c != '\n') {
        if (n == HERO_BATCH_HEAD_MOST) return HERO_BATCH_UNFRAMED;
        line[n] = (char)c;
        n += 1;
    }
    if (c == EOF) {
        if (ferror(in)) {
            hero_fs_why_code = (int64_t)hero_fs_own_why(HERO_WHY_READ);
            return HERO_BATCH_IO;
        }
        return HERO_BATCH_UNFRAMED;
    }
    if (!hero_utf8_valid(line, (int64_t)n)) return HERO_BATCH_NOT_TEXT;
    hero_batch_heads_add(heads, line, n);
    hero_batch_heads_add(heads, "\n", 1);

    /* The fields between single spaces: two, an object git cannot give, with
     * nothing after its line; three, an object and its bytes. */
    const char *first = memchr(line, ' ', n);
    if (first == NULL) return HERO_BATCH_UNFRAMED;
    size_t after = (size_t)(first - line) + 1;
    const char *second = memchr(line + after, ' ', n - after);
    if (second == NULL) return HERO_BATCH_WHOLE;
    size_t from = (size_t)(second - line) + 1;
    if (memchr(line + from, ' ', n - from) != NULL) return HERO_BATCH_UNFRAMED;
    int64_t size = hero_batch_size(line + from, n - from);
    if (size < 0) return HERO_BATCH_UNFRAMED;

    size_t room = strlen(dir) + 24;
    char *path = hero_alloc(room);
    snprintf(path, room, "%s/%lld", dir, (long long)k);
    int ended = hero_batch_copied(in, path, size, chunk);
    hero_release(path);
    if (ended != HERO_BATCH_WHOLE) return ended;

    hero_fs_own_ask();
    c = getc(in);
    if (c == '\n') return HERO_BATCH_WHOLE;
    if (c == EOF && ferror(in)) {
        hero_fs_why_code = (int64_t)hero_fs_own_why(HERO_WHY_READ);
        return HERO_BATCH_IO;
    }
    return HERO_BATCH_UNFRAMED;
}

HeroStr hero_file_split_batch(const char *batch, const char *dir, int64_t count, int64_t *status) {
    hero_fs_why_code = 0;
    *status = HERO_OS_OK;
    FILE *in = hero_file_opened(batch, 1, status);
    if (in == NULL) return hero_str_from_bytes("", 0);

    HeroBatchHeads heads = {NULL, 0, 0};
    char *chunk = hero_alloc(HERO_BATCH_CHUNK);
    int ended = HERO_BATCH_WHOLE;
    for (int64_t k = 0; k < count && ended == HERO_BATCH_WHOLE; k += 1) {
        ended = hero_batch_one(in, dir, k, &heads, chunk);
    }
    /* Nothing may follow the last object asked: more is an answer to
     * something else, and git writes none. */
    if (ended == HERO_BATCH_WHOLE) {
        hero_fs_own_ask();
        int c = getc(in);
        if (c != EOF) {
            ended = HERO_BATCH_UNFRAMED;
        } else if (ferror(in)) {
            hero_fs_why_code = (int64_t)hero_fs_own_why(HERO_WHY_READ);
            ended = HERO_BATCH_IO;
        }
    }
    fclose(in);
    hero_release(chunk);

    if (ended == HERO_BATCH_NOT_TEXT) {
        *status = HERO_OS_NOT_TEXT;
    } else if (ended == HERO_BATCH_UNFRAMED) {
        hero_fs_why_code = 0;
        *status = HERO_OS_FAILED;
    } else if (ended == HERO_BATCH_IO) {
        *status = HERO_OS_FAILED;
    }
    HeroStr told = hero_str_from_bytes(heads.bytes == NULL ? "" : heads.bytes, (int64_t)heads.len);
    if (heads.bytes != NULL) hero_release(heads.bytes);
    return told;
}
