/* The header of the case beside it: a `bool` behind a pointer by each word C
 * has for one, and a byte's number beside it. */
#include <stdbool.h>
#include <stdint.h>

typedef bool flag_t;
enum answer : bool { ANSWER_NO, ANSWER_YES };
enum shade : unsigned char { SHADE_LIGHT = 1, SHADE_DARK = 200 };

static inline void lib_flag(bool *on) { *on = !*on; }
static inline int32_t lib_read(const bool *on) { return *on ? 1 : 0; }
static inline void lib_seen(volatile bool *on) { *on = !*on; }
static inline void lib_own(flag_t *on) { *on = !*on; }
static inline void lib_atomic(_Atomic(bool) *on) { *on = !*on; }
static inline void lib_answer(enum answer *on) { *on = ANSWER_YES; }
static inline void lib_byte(uint8_t *n) { *n += 1; }
static inline void lib_shade(enum shade *n) { *n = SHADE_DARK; }
