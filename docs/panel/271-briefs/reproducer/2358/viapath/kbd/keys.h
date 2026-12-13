/* keys.h: a keyboard library's key codes, its repeat delay and its highlight colour. */
#include <stdint.h>

enum key_code { KEY_NONE = 0, KEY_A = 65, KEY_B, KEY_C, KEY_ESCAPE = 256 };

#define KEY_REPEAT_DELAY 0.25
#define KEY_MAX_HELD 6

typedef struct Colour {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
} Colour;

#define KEY_HIGHLIGHT ((Colour){255, 200, 0, 255})
