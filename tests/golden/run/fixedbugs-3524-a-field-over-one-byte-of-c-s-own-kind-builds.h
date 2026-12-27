/* The header of the case beside it: fields one byte wide, a number's, a
 * character's, a `bool`'s and an enumeration's, alone and in an array. */
#include <stdbool.h>
#include <stdint.h>

typedef bool flag_t;
enum shade : unsigned char { SHADE_LIGHT = 1, SHADE_DARK = 200 };
enum answer : bool { ANSWER_NO, ANSWER_YES };

typedef struct {
    uint8_t raw[3];
    char text[3];
    signed char low[3];
    enum shade shades[2];
    enum shade shade;
    uint8_t one;
    bool set[3];
    flag_t own[2];
    enum answer said[2];
    enum answer answer;
} bytes;

static inline int32_t lib_sum(const bytes *b) {
    return b->raw[1] + b->text[1] + b->low[1] + b->shades[1] + b->shade + b->one + b->set[1] + b->own[1] + b->said[1] + b->answer;
}
