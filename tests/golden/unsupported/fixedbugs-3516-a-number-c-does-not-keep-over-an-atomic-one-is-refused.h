/* The header of the case beside it: functions taking an `_Atomic(T)` by
 * value, which C converts any number to with no word from clang. The names
 * hide a `bool`, a byte and an enumeration, since clang reads no typedef
 * within an `_Atomic`. */
#include <stdbool.h>
#include <stdint.h>

typedef _Atomic(int) count_t;
typedef unsigned char byte_t;
typedef bool flag_t;
typedef enum { MODE_BACK = -1, MODE_ON = 1 } mode_type;

static inline int32_t lib_count(count_t v) { return v; }
static inline int32_t lib_count_sign(_Atomic int v) { return v; }
static inline int32_t lib_count_part(const count_t v) { return v; }
static inline int32_t lib_byte(_Atomic(byte_t) v) { return v; }
static inline int32_t lib_byte_sign(_Atomic(byte_t) v) { return v; }
static inline double lib_real(_Atomic(double) v) { return v; }
static inline double lib_real_count(_Atomic(double) v) { return v; }
static inline double lib_half(_Atomic(float) v) { return (double)v; }
static inline int32_t lib_mode(_Atomic(mode_type) v) { return (int32_t)v; }
static inline int32_t lib_mode_part(_Atomic(mode_type) v) { return (int32_t)v; }
static inline int32_t lib_on(_Atomic(bool) v) { return v; }
static inline int32_t lib_on_part(_Atomic(bool) v) { return v; }
static inline int32_t lib_on_pointer(_Atomic(bool) v) { return v; }
static inline int32_t lib_flag(_Atomic(flag_t) v) { return v; }
static inline int32_t lib_flag_part(_Atomic(flag_t) v) { return v; }
static inline int32_t lib_flag_pointer(_Atomic(flag_t) v) { return v; }
