/* Panel 263's R15 (lane widedirect): callbacks of C types that pass arguments in memory, each called by C `n` times
 * with values that move with the call, every one checked back. `mixed`: ten doubles and ten integers, past both
 * conventions' registers; `packed`: eight integers and eight doubles, then an 8, 16 and 32-bit integer, a `bool`, a
 * float and a 16-bit and an 8-bit integer, which Darwin's AArch64 convention packs on the stack at their own sizes;
 * `records`: seven integers, then a 12-byte record of integers that finds one integer register and goes on the stack,
 * every integer register after it closed too, a 1-byte record, a record of a double and an integer, and a record
 * holding a record and an array, returning the 12-byte record; `points`: seven doubles, then two records of two
 * doubles each, past the floating point registers, whose bytes on the stack no question asked of the C type counts,
 * so C is handed the thunk. Off Windows, `records` is called a last time by the entry of a `makecontext` coroutine
 * whose stack has a page of no access right above its top: the entry's frame is the stack's outermost, so a copy
 * reading past what C passed would read into that page. */
#if !defined(_WIN32)
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>
#endif
#include <stdbool.h>
#include <stdint.h>

typedef struct R12 { int32_t a, b, c; } R12;
typedef struct R1 { uint8_t a; } R1;
typedef struct Mix { double d; int64_t i; } Mix;
typedef struct Nest { R12 r; int8_t k[3]; } Nest;
typedef struct Pt { double x, y; } Pt;

typedef int64_t (*mixed_fn)(double, double, double, double, double, double, double, double, double, double,
                            int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t);
typedef int64_t (*packed_fn)(int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t,
                             double, double, double, double, double, double, double, double,
                             int8_t, int16_t, int32_t, bool, float, uint16_t, int8_t);
typedef R12 (*records_fn)(int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, R12, int64_t, R1, Mix, Nest);
typedef Pt (*points_fn)(double, double, double, double, double, double, double, Pt, Pt, int64_t);

static inline int64_t mixed_call(mixed_fn f, int64_t n) {
    int64_t bad = 0;
    for (int64_t i = 0; i < n; i++) {
        double d[10];
        int64_t v[10], want = 0;
        for (int k = 0; k < 10; k++) {
            d[k] = (k + 1) * 0.25 + (double)i;
            v[k] = i * 3 + k;
            want += ((k + 1) + 4 * i) * (k + 1) + v[k] * (k + 11);
        }
        int64_t got = f(d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7], d[8], d[9],
                        v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9]);
        bad += got != want;
    }
    return bad;
}

static inline int64_t packed_call(packed_fn f, int64_t n) {
    int64_t bad = 0;
    for (int64_t i = 0; i < n; i++) {
        int64_t a[8], want = 0;
        double g[8];
        for (int k = 0; k < 8; k++) {
            a[k] = i + k;
            g[k] = (k + i) * 0.25;
            want += a[k] * (k + 1) + (k + i) * (k + 9);
        }
        int8_t b = (int8_t)-(i % 100);
        int16_t h = (int16_t)(1000 + i % 20000);
        int32_t w = (int32_t)(-70000 - i);
        bool t = i % 2 != 0;
        float s = (float)(i % 50) * 0.5f;
        uint16_t u = (uint16_t)(60000 - i % 1000);
        int8_t c = (int8_t)(i % 120);
        want += b * 17 + h * 18 + (int64_t)w * 19 + (t ? 20 : 0) + (i % 50) * 21 + u * 22 + c * 23;
        int64_t got = f(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], g[0], g[1], g[2], g[3], g[4], g[5], g[6], g[7],
                        b, h, w, t, s, u, c);
        bad += got != want;
    }
    return bad;
}

static inline int64_t records_want(int64_t i) {
    int64_t want = 0;
    for (int k = 0; k < 7; k++) want += (i + k) * (k + 1);
    want += (i + 1) * 8 + (i + 2) * 9 + (i + 3) * 10 + (i * 5) * 11 + (i % 200) * 12 + (2 * i + 1) * 13 + (i + 7) * 14;
    want += (i + 4) * 15 + (i + 5) * 16 + (i + 6) * 17 + 1 * 18 + 2 * 19 + (i % 100) * 20;
    return want;
}

static inline R12 records_once(records_fn f, int64_t i) {
    R12 r = {(int32_t)(i + 1), (int32_t)(i + 2), (int32_t)(i + 3)};
    R1 o = {(uint8_t)(i % 200)};
    Mix m = {(2 * i + 1) * 0.25, i + 7};
    Nest z = {{(int32_t)(i + 4), (int32_t)(i + 5), (int32_t)(i + 6)}, {1, 2, (int8_t)(i % 100)}};
    return f(i, i + 1, i + 2, i + 3, i + 4, i + 5, i + 6, r, i * 5, o, m, z);
}

static inline int64_t records_right(R12 got, int64_t i) {
    return got.a == (int32_t)records_want(i) && got.b == (int32_t)(i + 2) && got.c == (int32_t)(i + 6);
}

#if !defined(_WIN32)
static ucontext_t records_home, records_co;
static records_fn records_f;
static int64_t records_ok;
static void records_entry(void) { records_ok = records_right(records_once(records_f, 41), 41); }
#endif

/* The last call from the outermost frame of a stack with a page of no access above its top. */
static inline int64_t records_at_top(records_fn f) {
#if defined(_WIN32)
    return records_right(records_once(f, 41), 41);
#else
    size_t page = (size_t)sysconf(_SC_PAGESIZE), size = (size_t)64 << 10;
    unsigned char *block = mmap(NULL, size + page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (block == MAP_FAILED || mprotect(block + size, page, PROT_NONE) != 0) return -1;
    records_f = f;
    records_ok = 0;
    if (getcontext(&records_co) != 0) return -2;
    records_co.uc_stack.ss_sp = block;
    records_co.uc_stack.ss_size = size;
    records_co.uc_link = &records_home;
    makecontext(&records_co, records_entry, 0);
    if (swapcontext(&records_home, &records_co) != 0) return -3;
    munmap(block, size + page);
    return records_ok;
#endif
}

static inline int64_t records_call(records_fn f, int64_t n) {
    int64_t bad = 0;
    for (int64_t i = 0; i < n; i++) bad += !records_right(records_once(f, i), i);
    return bad + !records_at_top(f);
}

static inline int64_t points_call(points_fn f, int64_t n) {
    int64_t bad = 0;
    for (int64_t i = 0; i < n; i++) {
        double d[7], sum = 0;
        for (int k = 0; k < 7; k++) {
            d[k] = (k + 1) * 0.5 + (double)i;
            sum += d[k];
        }
        Pt p = {i * 0.25, 2.0}, q = {1.5, i * 0.5};
        Pt got = f(d[0], d[1], d[2], d[3], d[4], d[5], d[6], p, q, i);
        bad += got.x != sum + p.x + q.x + (double)i || got.y != p.y * q.y;
    }
    return bad;
}
