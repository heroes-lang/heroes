/* Defect 3359's cell, for both `fixedbugs-3359-` cases (panel 275's
 * `alias.h` and `msg.h`, one file): a pool of eight cells whose close marks
 * the cell given back and keeps it for the next open, `cell_same` handing back
 * the cell it is given, and a queue of one message that hands back, in a
 * struct, the cell `multi_add` was given, as curl's `curl_multi_info_read`
 * hands back the easy handle. */
#include <stddef.h>
#include <stdint.h>

typedef struct cell {
    int64_t v;
} cell;

typedef struct msg {
    cell *easy;
    int64_t code;
} msg;

static inline __attribute__((noinline)) cell *cell_pool(int64_t v, cell *back) {
    static cell cells[8];
    static int64_t next = 0;
    static cell *given_back = NULL;
    if (back != NULL) {
        back->v = -1;
        given_back = back;
        return NULL;
    }
    cell *c = given_back != NULL ? given_back : &cells[next++];
    given_back = NULL;
    c->v = v;
    return c;
}

static inline __attribute__((noinline)) cell *cell_open(int64_t v) { return cell_pool(v, NULL); }

static inline __attribute__((noinline)) void cell_close(cell *c) { (void)cell_pool(0, c); }

static inline __attribute__((noinline)) cell *cell_same(cell *c) { return c; }

static inline __attribute__((noinline)) int64_t cell_value(cell *c) { return c->v; }

static inline __attribute__((noinline)) cell **multi_added(void) {
    static cell *added = NULL;
    return &added;
}

static inline __attribute__((noinline)) void multi_add(cell *c) { *multi_added() = c; }

static inline __attribute__((noinline)) msg multi_info_read(void) {
    msg m = {*multi_added(), 0};
    return m;
}
