/* The package `pk`'s own header (task 2358, panel 271's R3): values C leaves
 * undefined, each refused by clang's front end with nothing of the package
 * run. The critic's shapes of panel 271 (its § 1 and § 2), which panel 244's
 * static initialiser accepted, and defect 2109's, fetched. */
#include <limits.h>
#include <stdint.h>

/* An integer's own overflow, and one read through an enumerator and an
 * object whose initialisers hold it. */
#define PK_MINDIV (INT64_MIN / -1)
#define PK_INTDIV (INT_MIN / -1)
enum { PK_SHIFT = 1 << 31, PK_AFTER = PK_SHIFT + 1 };
static const int pk_folded = INT_MIN / -1;
#define PK_FOLDED (pk_folded)

/* A float converted to an integer outside its range, at each width, and a
 * NaN and an infinity, which no integer holds. */
#define PK_CAST ((int)1e10)
#define PK_CAST_PRODUCT ((int)(1e10 * 1.0))
#define PK_NAN ((int)(0.0 / 0.0))
#define PK_INF ((int)(1.0 / 0.0))
#define PK_I8 ((int8_t)(-129.0))
#define PK_I16 ((int16_t)(32768.0))
#define PK_I32 ((int32_t)(-2147483649.0))
#define PK_I64 ((int64_t)(0x1p63))
#define PK_U8 ((uint8_t)(256.0))
#define PK_U16 ((uint16_t)(-1.0))
#define PK_U32 ((uint32_t)(4294967296.0))
#define PK_U64 ((uint64_t)(0x1p64))

/* A float whose integer part C leaves undefined. */
#define PK_FLOAT_DIV ((double)(INT_MIN / -1))

/* Records: a leaf C leaves undefined written, as a compound literal, read
 * through an object, into a field of an unnamed enumeration, and a float
 * leaf out of its integer field's range. */
struct pk_pair { int x; int y; };
#define PK_BRACE { INT_MIN / -1, 2 }
#define PK_LITERAL ((struct pk_pair){ INT_MIN / -1, 2 })
static const struct pk_pair pk_pair_object = { INT_MIN / -1, 3 };
#define PK_PAIR_OBJECT (pk_pair_object)
struct pk_ae { enum { PK_AE_NEG = -1, PK_AE0 } k; int y; };
#define PK_AE { INT_MIN / -1, 2 }
struct pk_mixed { int x; double y; };
#define PK_MIXED { (int)1e10, 0.5 }
