/* Defect 3344's case. Above, a library whose C types are `long`'s, 32 bits on
   Windows and 64 on Linux and macOS, at the five places a binding holds to the
   header's own width; below, what the message names: `static inline` functions
   of the program's own that take and give a fixed width and convert. */
#include <stdint.h>

typedef unsigned long lib_len;
typedef struct lib_box { long size; } lib_box;

static inline int lib_unpack(lib_len *len, lib_len holds) {
    if (*len < holds) return -5;
    *len = holds;
    return 0;
}
static inline void lib_fill(long *out, int n) {
    for (int i = 0; i < n; i++) out[i] = 1000L * (i + 1);
}
static inline lib_box *lib_new(void) {
    static lib_box one = { 7 };
    return &one;
}
static inline long lib_walk(long (*step)(long, void *), void *ctx, long n) {
    long sum = 0;
    for (long i = 1; i <= n; i++) sum += step(i, ctx);
    return sum;
}

/* An `@` parameter: a cell of C's own, converted both ways. */
static inline int32_t own_unpack(uint64_t *len, uint64_t holds) {
    lib_len held = *len > (lib_len)-1 ? (lib_len)-1 : (lib_len)*len;
    int got = lib_unpack(&held, (lib_len)holds);
    *len = held;
    return got;
}
/* A counted array: an element at a time. */
static inline void own_fill(int64_t *out, int32_t n) {
    for (int32_t i = 0; i < n; i++) {
        long one[1];
        lib_fill(one, 1);
        out[i] = (int64_t)one[0] + i;
    }
}
/* A field, read and written through its struct. */
static inline int64_t own_size(lib_box *box) { return box->size; }
static inline void own_set_size(lib_box *box, int32_t size) { box->size = size; }
/* A callback's parameter and its result. */
struct own_step { int64_t (*step)(int64_t, void *); void *ctx; };
static inline long own_stepped(long v, void *held) {
    struct own_step *s = held;
    return (long)s->step(v, s->ctx);
}
static inline int64_t own_walk(int64_t (*step)(int64_t, void *), void *ctx, int32_t n) {
    struct own_step s = { step, ctx };
    return lib_walk(own_stepped, &s, n);
}
