/* The header of the case beside it: functions taking by value a `bool` or an
 * enumeration, the two types C converts another kind of value to with no word
 * from clang. `level_t` names a value below zero, which makes it an `int` on
 * every platform, and `enum small` says its one byte, since
 * `packed` makes it one everywhere but on Windows. */
#include <stdbool.h>
#include <stdint.h>

typedef bool flag_t;
typedef enum level { LEVEL_LOW = -1, LEVEL_HIGH = 1 } level_t;
enum small : unsigned char { SMALL_NONE, SMALL_FULL = 200 };
typedef enum { MODE_BACK = -1, MODE_ON = 1 } mode_type;
struct session { int id; };

static inline int32_t lib_flag(bool on) { return on; }
static inline int32_t lib_flag_named(flag_t on) { return on; }
static inline int32_t lib_flag_const(const bool on) { return on; }
static inline int32_t lib_flag_byte(_Bool on) { return on; }
static inline int32_t lib_flag_small(bool on) { return on; }
static inline int32_t lib_flag_pointer(bool on) { return on; }
static inline int32_t lib_flag_text(bool on) { return on; }
static inline int32_t lib_flag_handle(bool on) { return on; }
static inline int32_t lib_flag_cell(bool on) { return on; }
static inline int32_t lib_flag_bytes(bool on) { return on; }
static inline int32_t lib_flag_call(bool on) { return on; }
static inline int32_t lib_level(level_t level) { return level; }
static inline int32_t lib_level_half(const enum level level) { return level; }
static inline int32_t lib_small(enum small small) { return (int32_t)small; }
static inline int32_t lib_mode(mode_type mode) { return mode; }
static inline int32_t lib_three(int32_t count, bool on, level_t level) { return count + on + level; }
static inline int32_t lib_after(int32_t count, bool on) { return count + on; }
static inline struct session *lib_open(void) { static struct session one = { 1 }; return &one; }
