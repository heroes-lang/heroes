/* The header of the case beside it: an enumeration that names a value below
 * zero, an `int` on every platform, and a `bool` that is a `typedef int` of
 * the header's own. */
#undef bool
typedef int bool;
typedef enum level { LEVEL_LOW = -1, LEVEL_HIGH = 1 } level_t;

static inline int lib_level(level_t level) { return level; }
static inline int lib_own(bool on) { return on; }
