/* Defect 3421's C, for both of its cases: a cell the program opens and closes, a
 * box that keeps one and closes it with the function it was handed, a counted
 * reference, a string C allocates, and two calls that may leave the cell alive:
 * a close that refuses, and a box that takes the cell it is made of or is null. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct cell { int64_t n; } cell;
typedef struct box { cell *held; void (*destroy)(cell *); } box;
typedef struct ref { int64_t count; } ref;

static inline cell *cell_open(int64_t n) { cell *c = malloc(sizeof *c); if (c) c->n = n; return c; }
static inline void cell_close(cell *c) { free(c); }
static inline int64_t cell_read(cell *c) { return c->n; }

static inline box *box_open(void) { return calloc(1, sizeof(box)); }
static inline void box_put(box *b, cell *c) { b->held = c; b->destroy = cell_close; }
static inline void box_set(box *b, cell *c, void (*destroy)(cell *)) { b->held = c; b->destroy = destroy; }
static inline void box_ended_by(void (*destroy)(cell *), box *b) { b->destroy = destroy; }
static inline cell *box_held(box *b) { return b->held; }
static inline void box_close(box *b) { if (b->held && b->destroy) b->destroy(b->held); free(b); }

static inline ref *ref_new(void) { ref *r = malloc(sizeof *r); if (r) r->count = 1; return r; }
static inline ref *ref_up(ref *r) { r->count++; return r; }
static inline void ref_down(ref *r) { if (--r->count == 0) free(r); }

static inline char *word_made(int64_t n) { char *p = malloc(8); if (p) memcpy(p, n > 0 ? "made" : "none", 5); return p; }
static inline int64_t counted(const void *p, int64_t n) { return p ? n : 0; }
static inline int64_t word_length(char *(*with)(int64_t)) { char *p = with(1); int64_t n = p ? (int64_t)strlen(p) : 0; free(p); return n; }
static inline void *bytes_new(int64_t n) { return malloc((size_t)n); }
static inline void bytes_ended(void *p, void (*destroy)(void *)) { destroy(p); }

static inline int64_t cell_try_close(cell *c) { if (c->n < 0) return 5; free(c); return 0; }
static inline box *box_of(cell *c) { if (c->n < 0) return NULL; box *b = box_open(); if (b) box_put(b, c); return b; }
