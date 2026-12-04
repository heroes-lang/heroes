/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_layer_reason.h — WHY A MEMBER'S CALL FAILED, ONE TABLE PER
 * MEMBER: the shape of a row and the reading of a table, which the members
 * that tell the file system's reasons share (lane b41-errno-files of batch
 * 41, 2026-12-04; defect 3098). The model is lane b41-proctable's table of
 * the reasons a start fails for, `hero_proc_reasons` in `hero_proc.c`.
 *
 * A HEADER OF THE MEMBERS ALONE: no Heroes group names it, and no header a
 * group names includes it. Each function is `static inline`, so a member that
 * includes it holds its own copy and no member of the archive defines it, as
 * `hero_layer_maths.h`'s are.
 *
 * WHY A TABLE. Until this lane each member gave a system's number its kind in
 * a `switch`, and each Rebel package gave a kind one sentence, so every
 * reason of one kind read alike, and a reason classed by the nearest kind
 * read false: a path holding a name too long was told *no descriptor, room
 * or memory left* (defect 3098), a loop *the system failed*. In a table each
 * row is one reason: the call it is met at, the system's number, its kind,
 * whether a call of the member can meet it, and its words, true of every way
 * the reason arises at that call. A row the manual names and the member
 * cannot meet is kept, said so, never left out.
 *
 * WHAT A ROW IS.
 *
 *   - `why`: the reason, the member's own number, the same on every
 *     platform; a platform the reason is none of holds no row for it.
 *   - `call`: the member's own call the row is met at, 0 for a row every call
 *     shares (`HERO_LAYER_REASON_EVERY`).
 *   - `number`: the system's number; for a row the member finds itself, with
 *     no number of the system's, its bound or 0; `HERO_LAYER_REASON_ANY` for
 *     the last row of a call, which holds every number no other row does.
 *   - `kind`: the member's kind of failure (`HERO_<M>_*`).
 *   - `arises`: whether a call of the member can meet the reason. False where
 *     the member never hands the system what would give it: a flag it never
 *     passes, an address it never hands, a call it asks again.
 *   - `told`: a row the member names itself where it meets it, never the
 *     answer for a number alone: the member's own refusals, and a reason a
 *     number shares with another, told apart by asking the object again.
 *   - `words`: what is said, after the package's own words for what was
 *     asked (`opening "notes.txt" to read: ...`). Two slots: `{number}` the
 *     system's number, `{room}` the row's own number grouped by threes, a
 *     bound as a reader reads one (`65,536`). A slot no row should hold is
 *     written as it stands, so a test sees it.
 *
 * HOW A NUMBER FINDS ITS ROW (`hero_layer_reason_of`): the call's own row of
 * that number, then a number the member's `also` list gives that call, then
 * the row every call shares, then the `also` list's row for every call, then
 * the call's last row, then the last row every call shares; 0 where there is
 * none. A `told` row is never the answer.
 *
 * WHAT EVERY MEMBER'S WORDS SHARE are the phrases below, each written once:
 * the reasons a path, a volume and a process's descriptors fail for are the
 * same causes whichever member's call met them. */
#ifndef HERO_LAYER_REASON_H
#define HERO_LAYER_REASON_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    int16_t why;
    int8_t call;
    int8_t kind;
    bool arises;
    bool told;
    int64_t number;
    const char *words;
} hero_layer_reason;

/* A number a call's reason takes beside the row's own: a second number for
 * one cause (`EWOULDBLOCK` where a system gives it its own, Windows'
 * `ERROR_OUTOFMEMORY` beside `ERROR_NOT_ENOUGH_MEMORY`). */
typedef struct {
    int8_t call;
    int64_t number;
    int16_t why;
} hero_layer_reason_also;

/* The call of a row every call of the member shares. */
#define HERO_LAYER_REASON_EVERY 0
/* A row's number where it is its call's last row. */
#define HERO_LAYER_REASON_ANY (-1)

/* A row and its `also` list, read together. */
typedef struct {
    const hero_layer_reason *rows;
    size_t count;
    const hero_layer_reason_also *also;
    size_t also_count;
} hero_layer_reason_table;

/* The row of `why` in `table`; NULL where it holds none. */
static inline const hero_layer_reason *hero_layer_reason_row(const hero_layer_reason_table *table, int64_t why) {
    for (size_t at = 0; at < table->count; at += 1) {
        if (table->rows[at].why == why) {
            return &table->rows[at];
        }
    }
    return NULL;
}

/* The reason at row `row`, from 0; 0 past the rows. */
static inline int64_t hero_layer_reason_at(const hero_layer_reason_table *table, int64_t row) {
    return row >= 0 && (uint64_t)row < (uint64_t)table->count ? table->rows[row].why : 0;
}

/* The row of `call` and `number`, `told` rows and last rows skipped; 0 where
 * none. */
static inline int64_t hero_layer_reason_exact(const hero_layer_reason_table *table, int64_t call, int64_t number) {
    for (size_t at = 0; at < table->count; at += 1) {
        const hero_layer_reason *row = &table->rows[at];

        if (!row->told && row->call == call && row->number == number && number != HERO_LAYER_REASON_ANY) {
            return row->why;
        }
    }
    for (size_t at = 0; at < table->also_count; at += 1) {
        if (table->also[at].call == call && table->also[at].number == number) {
            return table->also[at].why;
        }
    }
    return 0;
}

/* The last row of `call`; 0 where it has none. */
static inline int64_t hero_layer_reason_last(const hero_layer_reason_table *table, int64_t call) {
    for (size_t at = 0; at < table->count; at += 1) {
        const hero_layer_reason *row = &table->rows[at];

        if (!row->told && row->call == call && row->number == HERO_LAYER_REASON_ANY) {
            return row->why;
        }
    }
    return 0;
}

/* The reason the system's `number` is at `call` (the order is the header's
 * comment's); 0 where the table holds none for it. */
static inline int64_t hero_layer_reason_of(const hero_layer_reason_table *table, int64_t call, int64_t number) {
    int64_t why = hero_layer_reason_exact(table, call, number);

    if (why == 0 && call != HERO_LAYER_REASON_EVERY) {
        why = hero_layer_reason_exact(table, HERO_LAYER_REASON_EVERY, number);
    }
    if (why == 0) {
        why = hero_layer_reason_last(table, call);
    }
    if (why == 0 && call != HERO_LAYER_REASON_EVERY) {
        why = hero_layer_reason_last(table, HERO_LAYER_REASON_EVERY);
    }
    return why;
}

/* The kind of `why`, and its call, its number and 1 or 0 for whether a call
 * can meet it, each set where its pointer is not NULL; -1 and nothing set
 * where the table holds no row for it. */
static inline int64_t hero_layer_reason_kind(const hero_layer_reason_table *table, int64_t why, int64_t *call, int64_t *number,
                                             int64_t *arises) {
    const hero_layer_reason *row = hero_layer_reason_row(table, why);

    if (row == NULL) {
        return -1;
    }
    if (call != NULL) {
        *call = row->call;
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
 * byte asked, written or not, so one pass with no `out` measures. */
typedef struct {
    char *out;
    uint64_t room;
    uint64_t at;
} hero_layer_reason_pen;

static inline void hero_layer_reason_put(hero_layer_reason_pen *pen, const char *bytes, size_t n) {
    if (pen->out != NULL && pen->at <= pen->room && (uint64_t)n <= pen->room - pen->at) {
        memcpy(pen->out + pen->at, bytes, n);
    }
    pen->at += (uint64_t)n;
}

/* `value` in digits, a comma before each three from the right where
 * `grouped`. */
static inline void hero_layer_reason_put_number(hero_layer_reason_pen *pen, int64_t value, bool grouped) {
    char backwards[32];
    size_t n = 0;
    uint64_t left = value < 0 ? (uint64_t)0 - (uint64_t)value : (uint64_t)value;
    size_t digits = 0;

    do {
        if (grouped && digits > 0 && digits % 3 == 0) {
            backwards[n] = ',';
            n += 1;
        }
        backwards[n] = (char)('0' + (int)(left % 10));
        n += 1;
        digits += 1;
        left /= 10;
    } while (left != 0);
    if (value < 0) {
        backwards[n] = '-';
        n += 1;
    }
    while (n > 0) {
        n -= 1;
        hero_layer_reason_put(pen, &backwards[n], 1);
    }
}

static inline void hero_layer_reason_put_words(hero_layer_reason_pen *pen, const hero_layer_reason *row, int64_t number) {
    const char *at = row->words;

    while (*at != '\0') {
        const char *open = strchr(at, '{');
        const char *close = open != NULL ? strchr(open, '}') : NULL;

        if (open == NULL || close == NULL) {
            hero_layer_reason_put(pen, at, strlen(at));
            return;
        }
        hero_layer_reason_put(pen, at, (size_t)(open - at));
        size_t length = (size_t)(close - open - 1);

        if (length == 6 && memcmp(open + 1, "number", 6) == 0) {
            hero_layer_reason_put_number(pen, number, false);
        } else if (length == 4 && memcmp(open + 1, "room", 4) == 0) {
            hero_layer_reason_put_number(pen, row->number, true);
        } else {
            hero_layer_reason_put(pen, open, length + 2);
        }
        at = close + 1;
    }
}

/* The words of `why`, the system's number `number` in them, into `buffer`,
 * with no zero after them: their length in bytes, an answer greater than
 * `count` saying the buffer was short, which then holds nothing; -1 where the
 * table holds no row for `why`. */
static inline int64_t hero_layer_reason_words(const hero_layer_reason_table *table, int64_t why, int64_t number, void *buffer,
                                              uint64_t count) {
    const hero_layer_reason *row = hero_layer_reason_row(table, why);
    hero_layer_reason_pen measure = {NULL, 0, 0};

    if (row == NULL) {
        return -1;
    }
    hero_layer_reason_put_words(&measure, row, number);
    if (buffer != NULL && measure.at <= count) {
        hero_layer_reason_pen pen = {(char *)buffer, count, 0};

        hero_layer_reason_put_words(&pen, row, number);
    }
    return (int64_t)measure.at;
}

/* -- THE PHRASES MORE THAN ONE MEMBER'S TABLE SAYS -------------------------
 *
 * Each the words of one cause, whichever member's call met it, read from the
 * manuals of 2026-12-04: Darwin's of the macOS 27.2.1 SDK on this Mac, Linux
 * man-pages 6.9.1 of the image `heroes-linux-gtk:arm64` (Debian 13.8), and
 * mingw-w64's `winerror.h` as zig 0.15.2 carries it. */

/* ENAMETOOLONG: Darwin's *a component of a pathname exceeds {NAME_MAX}
 * characters, or an entire path name exceeded {PATH_MAX}*, Linux's
 * *pathname was too long*, its links followed (path_resolution(7)). */
#define HERO_LAYER_REASON_PATH_LONG                                                                                       \
    "the path holds a name longer than this system takes, or is longer than it takes once its links are followed "  \
    "(system error {number})"
/* ELOOP: Darwin's *too many symbolic links were encountered in translating
 * the pathname*, Linux's *too many symbolic links were encountered in
 * resolving pathname*, a loop among them. */
#define HERO_LAYER_REASON_PATH_LOOPS                                                                                      \
    "the path runs through links that loop, or through more links than the system follows (system error {number})"
/* EROFS. */
#define HERO_LAYER_REASON_READ_ONLY                                                                                       \
    "the file stands on a volume mounted read-only, and this asks to change it (system error {number})"
/* ENOSPC: no block left, or no file entry (inode) left, for what was asked. */
#define HERO_LAYER_REASON_NO_SPACE                                                                                        \
    "the volume the file stands on has no room left for it (system error {number})"
/* EDQUOT. */
#define HERO_LAYER_REASON_QUOTA                                                                                           \
    "this user's quota of room or of files on the volume the file stands on is spent (system error {number})"
/* EMFILE. */
#define HERO_LAYER_REASON_NO_DESCRIPTOR                                                                                   \
    "this program holds as many descriptors as it may open, and the call needed one more (system error {number})"
/* ENFILE. */
#define HERO_LAYER_REASON_NO_OPEN_FILE                                                                                    \
    "the system holds as many open files as it allows, and the call needed one more (system error {number})"
/* EFAULT: an address outside the process, which no member hands. */
#define HERO_LAYER_REASON_FAULT                                                                                           \
    "the system was handed an address outside this process, which this layer never hands it (system error {number})"
/* EINTR, where the member asks the call again. */
#define HERO_LAYER_REASON_INTERRUPTED                                                                                     \
    "a signal interrupted the call, which this layer then asks again (system error {number})"
/* Every number no other row holds. */
#define HERO_LAYER_REASON_REFUSED "the system refused it, for a reason this layer does not name (system error {number})"

#endif
