/* The header of the case beside it: functions that read and write a `bool`
 * through a pointer, a byte that holds two values. */
#include <stdbool.h>
#include <stdint.h>

typedef bool flag_t;
enum answer : bool { ANSWER_NO, ANSWER_YES };

static inline int32_t lib_flag(bool *on) { return *on ? 1 : 0; }
static inline int32_t lib_read(const bool *on) { return *on ? 1 : 0; }
static inline int32_t lib_seen(volatile bool *on) { return *on ? 1 : 0; }
static inline int32_t lib_own(flag_t *on) { return *on ? 1 : 0; }
static inline int32_t lib_atomic(_Atomic(bool) *on) { return *on ? 1 : 0; }
static inline int32_t lib_answer(enum answer *on) { return *on ? 1 : 0; }
static inline int32_t lib_sign(bool *on) { return *on ? 1 : 0; }
static inline int32_t lib_wide(bool *on) { return *on ? 1 : 0; }
static inline int32_t lib_part(flag_t *on) { return *on ? 1 : 0; }
