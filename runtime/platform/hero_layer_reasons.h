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
 * and `hero_poll.c` read it.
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
            const char *open = strstr(at, slot);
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

#endif
