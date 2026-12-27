/* The header of the case beside it: structs whose arrays are of `bool`, by its
 * own word and by others, and enumerations that hold a `bool`'s two values. */
#include <stdbool.h>
#include <stdint.h>

typedef bool flag_t;
typedef bool three_t[3];
enum answer : bool { ANSWER_NO, ANSWER_YES };

typedef struct { bool set[3]; } flags;
typedef struct { bool set[3]; } signs;
typedef struct { flag_t set[3]; } owns;
typedef struct { three_t set; } threes;
typedef struct { bool set[2]; } inner;
typedef struct { inner held; int32_t n; } outer;
typedef union { bool set[4]; int32_t n; } mixed;
typedef struct { union { bool set[4]; uint8_t raw[4]; }; int32_t n; } either;
typedef struct { enum answer set[3]; } answers;
typedef struct { enum answer one; } answer_one;

static inline int32_t lib_flags(flags f) { return f.set[1]; }
static inline int32_t lib_outer(outer o) { return o.held.set[1]; }
