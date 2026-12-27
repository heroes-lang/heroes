/* The header of the case beside it: arrays of enumerations whose width and
 * sign are the same on every platform, one that holds a value below zero and
 * two that say their type. */
#include <stdbool.h>

enum level { LEVEL_LOW = -1, LEVEL_HIGH = 5 };
enum shade : unsigned char { SHADE_LIGHT, SHADE_DARK = 200 };
enum answer : bool { ANSWER_NO, ANSWER_YES };
typedef enum level pair_t[2];

typedef struct { enum level set[3]; } levels;
typedef struct { enum level set[3]; } shorts;
typedef struct { enum shade set[4]; } shades;
typedef struct { enum answer set[2]; } answers;
typedef struct { pair_t set; } pairs;
typedef struct { const enum level set[3]; } fixed;
typedef struct { enum level set[2][2]; } grid;
