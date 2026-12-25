/* The package `pk`'s own header, placed beside its module by `heroes fetch`
 * (task 2358, panel 271's R3): values C defines that a fetched package's
 * reading refused until then, a float, a record, a value read through an
 * enumerator or an object, and a float converted to an integer inside its
 * range at every width, each valued by clang's front end with nothing of the
 * package run. Its constructor appends a line to a file of the build's own
 * scratch wherever its code runs, and `pk_witnessed` counts those lines and
 * takes the file away: a build that runs the header's code leaves lines the
 * program then counts. */
#include <stdint.h>
#include <stdio.h>

#define PK_WITNESS "build/task-2358-witness.txt"

/* A float, an enumerator read through the one before it, an object. */
#define PK_HALF 0.5
enum pk_colour { PK_RED = 7, PK_GREEN };
static const int pk_k = 5;
#define PK_OBJECT pk_k
#define PK_OBJECT_SUM (pk_k + PK_GREEN)

/* A float converted to an integer, in range: an enumerator's initialiser, an
 * object's, and one at each width, the 64-bit minimum C converts exactly. */
enum { PK_FDIV = (int)(1000.0 / 60) };
static const int pk_fdiv = (int)(1000.0 / 60);
#define PK_FDIV_OBJECT (pk_fdiv)
#define PK_I8 ((int8_t)(-128.9))
#define PK_I16 ((int16_t)(32767.5))
#define PK_I32_LOW ((int32_t)(-2147483648.5))
#define PK_I32_HIGH ((int32_t)(2147483647.9))
#define PK_I64_LOW ((int64_t)(-0x1p63))
#define PK_I64_HIGH ((int64_t)(0x1p63 - 1024.0))
#define PK_U8 ((uint8_t)(255.9))
#define PK_U16 ((uint16_t)(-0.5))
#define PK_U32 ((uint32_t)(4294967295.5))
#define PK_U64 ((uint64_t)(0x1p64 - 2048.0))

/* Annex F's infinity, and raylib's two shapes: a float over a float literal,
 * and a record written as a compound literal. */
#define PK_INF (1.0 / 0.0)
#define PK_DEG ((3.14159265358979323846 / 180.0f))
typedef struct pk_rgba { uint8_t r; uint8_t g; uint8_t b; uint8_t a; } pk_rgba;
#define PK_RAYWHITE ((pk_rgba){ 245, 245, 245, 255 })

/* Records: a brace list reading an enumerator and a float converted in
 * range, and one read through an object. */
struct pk_pair { int x; int y; };
#define PK_PAIR { PK_GREEN, (int)16.9 }
static const struct pk_pair pk_pair_object = { 1 << 30, -1 };
#define PK_PAIR_OBJECT (pk_pair_object)

__attribute__((constructor)) static void pk_ran(void) {
    FILE *f = fopen(PK_WITNESS, "a");
    if (f) {
        fputs("ran\n", f);
        fclose(f);
    }
}

static inline int64_t pk_witnessed(void) {
    FILE *f = fopen(PK_WITNESS, "r");
    if (!f) {
        return 0;
    }
    int64_t lines = 0;
    int ch;
    while ((ch = fgetc(f)) != EOF) {
        if (ch == '\n') {
            lines++;
        }
    }
    fclose(f);
    remove(PK_WITNESS);
    return lines;
}
