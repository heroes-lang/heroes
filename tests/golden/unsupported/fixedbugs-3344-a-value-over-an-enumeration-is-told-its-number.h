/* The header of the case beside it: functions that take an enumeration by
 * value. Each is as wide on every platform as on this one: `level_t` names a
 * value below zero, which makes it an `int`, and `enum small` says
 * its one byte, since `packed` makes it one everywhere but on Windows. */
#include <stdbool.h>

typedef enum level { LEVEL_LOW = -1, LEVEL_HIGH = 1 } level_t;
enum small : unsigned char { SMALL_NONE, SMALL_FULL = 200 };
typedef enum { MODE_BACK = -1, MODE_ON = 1 } mode_type;

static inline int lib_level(level_t level) { return (int)level; }
static inline int lib_mode(mode_type mode) { return (int)mode; }
static inline int lib_mode_again(mode_type mode) { return (int)mode; }
static inline int lib_small(enum small small) { return (int)small; }
static inline int lib_small_held(enum small small) { return (int)small; }
static inline int lib_flag(bool flag) { return flag ? 1 : 0; }
