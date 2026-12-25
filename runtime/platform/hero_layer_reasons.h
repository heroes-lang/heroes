/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_layer_reasons.h — the one shape of a member's table of the
 * reasons the system gives its calls (lane b41-errno-net, 2026-12-04), lane
 * b41-proctable's `hero_proc_reasons` (`hero_proc.c`) made a header the
 * members share: `hero_net.c`, `hero_tls.c`, `hero_ipc.c`, `hero_serial.c`
 * and `hero_poll.c` read it, and since 2026-12-05 the file system's members,
 * `hero_stream.c`, `hero_disk.c`, `hero_xattr.c`, `hero_acl.c`,
 * `hero_volumes.c` and `hero_watch.c` (lane b41-errno-files, whose own header
 * of the same day, `hero_layer_reason.h`, is folded here: A TABLE WHOSE ROWS A
 * LIST COMPLETES, below).
 *
 * A HEADER OF THE MEMBERS ALONE, `hero_layer_alloc.h`'s shape: no Heroes group
 * names it, and a member includes it after its own header. Its functions are
 * `static inline`, each member a unit of its own (`runtime.c` names this
 * header in its never-read block, so the runtime's key covers it).
 *
 * WHY ONE ROW PER REASON. Until then each member classed a system's number
 * by a `switch` into a kind, and Rebel's face gave each kind one sentence, so
 * a number met at two calls, or two numbers of one kind, read one sentence
 * that was false of one of them: `EAI_AGAIN`, the resolver not answering, read
 * *no route reaches it*; `EMFILE`, this program's own descriptors, *the system
 * has no socket left*. Here each row is one reason: the stage of the member it
 * is met at (`stage`, the member's `HERO_<M>_AT_*`, or `HERO_REASON_EVERY` for
 * a reason worded the same at every call), the system's number (`number`, and
 * `also` where a second number is the same reason), its kind (the member's
 * `HERO_<M>_*`), whether a call of the member can meet it (`arises`: a row the
 * system documents and the member never meets is kept, said so, never left
 * out), and its words, true of every way the reason arises there, the object
 * and the cause named. The words end with the system's number, `{number}`;
 * what the call was about, the address, the port's path, the set, is named by
 * the message Rebel's face begins with, which says what was asked.
 *
 * THE SEARCH. A failure's number at a stage is the stage's row of that number,
 * then the row of that number every stage shares, then the stage's last row
 * (`number` `HERO_REASON_ANY`), then the last row every stage shares; 0 where
 * none is, which a member's table never leaves: each holds a last row. */
#ifndef HERO_LAYER_REASONS_H
#define HERO_LAYER_REASONS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* A row's stage where the reason is worded the same at every call. */
#define HERO_REASON_EVERY 0
/* A row's number where it is its stage's last, for every number the stage
 * holds no other row for: a value no system's number takes, since Linux's
 * resolver numbers are negative and Windows' are 32-bit. */
#define HERO_REASON_ANY INT64_MIN
/* A row's `also` where no second number is the same reason. */
#define HERO_REASON_NONE (INT64_MIN + 1)

typedef struct {
    int16_t why;
    int8_t stage;
    int8_t kind;
    bool arises;
    int64_t number;
    int64_t also;
    const char *words;
} hero_reason;

/* The row of the reason `why` among `count` rows; NULL where none holds it. */
static inline const hero_reason *hero_reason_row(const hero_reason *rows, size_t count, int64_t why) {
    for (size_t at = 0; at < count; at += 1) {
        if (rows[at].why == why) {
            return &rows[at];
        }
    }
    return NULL;
}

/* Whether `row` holds the number `number`, itself or as its `also`. */
static inline bool hero_reason_holds(const hero_reason *row, int64_t number) {
    return number != HERO_REASON_ANY && number != HERO_REASON_NONE && (row->number == number || row->also == number);
}

/* The reason the number `number` is at the stage `stage` (above, THE SEARCH);
 * 0 where the table holds no row the search reaches. */
static inline int64_t hero_reason_of(const hero_reason *rows, size_t count, int64_t stage, int64_t number) {
    int64_t shared = 0;
    int64_t last = 0;
    int64_t shared_last = 0;

    for (size_t at = 0; at < count; at += 1) {
        const hero_reason *row = &rows[at];

        if (row->stage == stage && hero_reason_holds(row, number)) {
            return row->why;
        }
        if (row->stage == HERO_REASON_EVERY && hero_reason_holds(row, number) && shared == 0) {
            shared = row->why;
        }
        if (row->stage == stage && row->number == HERO_REASON_ANY) {
            last = row->why;
        }
        if (row->stage == HERO_REASON_EVERY && row->number == HERO_REASON_ANY) {
            shared_last = row->why;
        }
    }
    if (shared != 0) {
        return shared;
    }
    return last != 0 ? last : shared_last;
}

/* The kind of `row`, and its stage, its number (`HERO_REASON_ANY` where it is
 * its stage's last) and 1 or 0 for whether a call can meet it, each set where
 * its pointer is not NULL; -1, nothing set, where `row` is NULL. */
static inline int64_t hero_reason_kind(const hero_reason *row, int64_t *stage, int64_t *number, int64_t *arises) {
    if (row == NULL) {
        return -1;
    }
    if (stage != NULL) {
        *stage = row->stage;
    }
    if (number != NULL) {
        *number = row->number;
    }
    if (arises != NULL) {
        *arises = row->arises ? 1 : 0;
    }
    return row->kind;
}

/* Where words are written: `out` holds `room` bytes, and `at` counts every
 * byte asked, written or not, so one pass measures what a second writes. */
typedef struct {
    char *out;
    uint64_t room;
    uint64_t at;
} hero_reason_pen;

static inline void hero_reason_put(hero_reason_pen *pen, const char *bytes, size_t n) {
    if (pen->out != NULL && pen->at <= pen->room && (uint64_t)n <= pen->room - pen->at) {
        memcpy(pen->out + pen->at, bytes, n);
    }
    pen->at += (uint64_t)n;
}

/* `number` in decimal, its sign where it is below 0. */
static inline void hero_reason_put_number(hero_reason_pen *pen, int64_t number) {
    char digits[24];
    size_t n = 0;
    uint64_t left = number < 0 ? (uint64_t)0 - (uint64_t)number : (uint64_t)number;

    do {
        digits[sizeof digits - 1 - n] = (char)('0' + (int)(left % 10u));
        n += 1;
        left /= 10u;
    } while (left != 0 && n < sizeof digits - 1);
    if (number < 0) {
        digits[sizeof digits - 1 - n] = '-';
        n += 1;
    }
    hero_reason_put(pen, digits + sizeof digits - n, n);
}

/* The words of `row` with the platform's number `number` for `{number}`, into
 * `buffer`, with no zero after them: their length in bytes, an answer greater
 * than `count` saying the buffer was short, which then holds nothing; -1
 * where `row` is NULL. A NULL buffer, or a `count` of 0, asks the length. */
static inline int64_t hero_reason_words(const hero_reason *row, int64_t number, void *buffer, uint64_t count) {
    static const char slot[] = "{number}";

    if (row == NULL) {
        return -1;
    }
    for (int pass = 0; pass < 2; pass += 1) {
        hero_reason_pen pen = {pass == 0 ? NULL : (char *)buffer, count, 0};
        const char *at = row->words;

        while (*at != '\0') {
            const char *open = (strstr)(at, slot);
            size_t plain = open == NULL ? strlen(at) : (size_t)(open - at);

            hero_reason_put(&pen, at, plain);
            at += plain;
            if (open != NULL) {
                hero_reason_put_number(&pen, number);
                at += sizeof slot - 1;
            }
        }
        if (pass == 0 && (buffer == NULL || pen.at > count)) {
            return pen.at > (uint64_t)INT64_MAX ? INT64_MAX : (int64_t)pen.at;
        }
        if (pass == 1) {
            return (int64_t)pen.at;
        }
    }
    return -1;
}

/* -- A TABLE WHOSE ROWS A LIST COMPLETES (lane b41-errno-files, 2026-12-05) --
 *
 * The file system's members meet one reason under several numbers, and at a
 * call other than its row's: Windows' `ERROR_FILE_NOT_FOUND`,
 * `ERROR_PATH_NOT_FOUND`, `ERROR_INVALID_DRIVE` and `ERROR_BAD_NET_NAME` are
 * one path that names nothing; `ESPIPE` of a seek is the stream's own
 * refusal of positions. A row's `also` holds one second number at the row's
 * own stage, so these members complete their rows with a list,
 * `hero_reason_also`, each entry a stage, a number and the reason it is
 * there. And a row a number must never find, a refusal the member makes
 * itself, or a reason it tells by asking the object again, holds
 * `HERO_REASON_NONE` as its number, which `hero_reason_holds` never matches;
 * a bound such a row names stands in its words, held to its constant by a
 * `_Static_assert` beside the table. Nothing above changes: a table with no
 * list reads as it did.
 *
 * THE SEARCH OF A TABLE: the stage's own row of the number, the list's entry
 * for the stage, the row of that number every stage shares, the list's entry
 * for every stage, the stage's last row, the last row every stage shares; 0
 * where none is. */

/* A number the reason `why` takes at the stage `stage`, beside its row's. */
typedef struct {
    int8_t stage;
    int64_t number;
    int16_t why;
} hero_reason_also;

/* A member's rows and the list that completes them. */
typedef struct {
    const hero_reason *rows;
    size_t count;
    const hero_reason_also *also;
    size_t also_count;
} hero_reason_table;

/* The row of `why` in `table`; NULL where it holds none. */
static inline const hero_reason *hero_reason_table_row(const hero_reason_table *table, int64_t why) {
    return hero_reason_row(table->rows, table->count, why);
}

/* The reason at row `row`, from 0; 0 past the rows. */
static inline int64_t hero_reason_table_at(const hero_reason_table *table, int64_t row) {
    return row >= 0 && (uint64_t)row < (uint64_t)table->count ? table->rows[row].why : 0;
}

/* The list's reason for `number` at `stage`; 0 where it holds none. */
static inline int64_t hero_reason_also_of(const hero_reason_table *table, int64_t stage, int64_t number) {
    if (number == HERO_REASON_ANY || number == HERO_REASON_NONE) {
        return 0;
    }
    for (size_t at = 0; at < table->also_count; at += 1) {
        if (table->also[at].stage == stage && table->also[at].number == number) {
            return table->also[at].why;
        }
    }
    return 0;
}

/* The reason the number `number` is at the stage `stage` in `table` (above,
 * THE SEARCH OF A TABLE). */
static inline int64_t hero_reason_table_of(const hero_reason_table *table, int64_t stage, int64_t number) {
    int64_t shared = 0;
    int64_t last = 0;
    int64_t shared_last = 0;
    int64_t listed = 0;

    for (size_t at = 0; at < table->count; at += 1) {
        const hero_reason *row = &table->rows[at];

        if (row->stage == stage && hero_reason_holds(row, number)) {
            return row->why;
        }
        if (row->stage == HERO_REASON_EVERY && hero_reason_holds(row, number) && shared == 0) {
            shared = row->why;
        }
        if (row->stage == stage && row->number == HERO_REASON_ANY) {
            last = row->why;
        }
        if (row->stage == HERO_REASON_EVERY && row->number == HERO_REASON_ANY) {
            shared_last = row->why;
        }
    }
    listed = hero_reason_also_of(table, stage, number);
    if (listed != 0) {
        return listed;
    }
    if (shared != 0) {
        return shared;
    }
    listed = hero_reason_also_of(table, HERO_REASON_EVERY, number);
    if (listed != 0) {
        return listed;
    }
    return last != 0 ? last : shared_last;
}

/* The words more than one of the file system's members says, each written
 * once, read from the manuals of 2026-12-04: Darwin's of the macOS 27.2.1
 * SDK, Linux man-pages 6.9.1 of the image `heroes-linux-gtk:arm64`. */

/* ENAMETOOLONG: a name past NAME_MAX, or the path past PATH_MAX, its links
 * followed (path_resolution(7)). */
#define HERO_REASON_WORDS_PATH_LONG                                                                                       \
    "the path holds a name longer than this system takes, or is longer than it takes once its links are followed "  \
    "(system error {number})"
/* ELOOP: a loop among the links, or more of them than the system follows. */
#define HERO_REASON_WORDS_PATH_LOOPS                                                                                      \
    "the path runs through links that loop, or through more links than the system follows (system error {number})"
#define HERO_REASON_WORDS_READ_ONLY                                                                                       \
    "the file stands on a volume mounted read-only, and this asks to change it (system error {number})"
/* ENOSPC: no block left, or no file entry (inode) left. */
#define HERO_REASON_WORDS_NO_SPACE "the volume the file stands on has no room left for it (system error {number})"
#define HERO_REASON_WORDS_QUOTA                                                                                           \
    "this user's quota of room or of files on the volume the file stands on is spent (system error {number})"
#define HERO_REASON_WORDS_NO_DESCRIPTOR                                                                                   \
    "this program holds as many descriptors as it may open, and the call needed one more (system error {number})"
#define HERO_REASON_WORDS_NO_OPEN_FILE                                                                                    \
    "the system holds as many open files as it allows, and the call needed one more (system error {number})"
/* EFAULT: an address outside the process, which no member hands. */
#define HERO_REASON_WORDS_FAULT                                                                                           \
    "the system was handed an address outside this process, which this layer never hands it (system error {number})"
/* EINTR, where the member asks the call again. */
#define HERO_REASON_WORDS_INTERRUPTED                                                                                     \
    "a signal interrupted the call, which this layer then asks again (system error {number})"
/* Every number no other row holds. */
#define HERO_REASON_WORDS_REFUSED "the system refused it, for a reason this layer does not name (system error {number})"

#endif
