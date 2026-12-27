/* The header of the case beside it: every value here is one C converts
 * exactly, or converts nothing of. `BOOL` is Windows' own, an `int`. */
#include <stdbool.h>
#include <stdint.h>

typedef int BOOL;
typedef bool flag_t;
typedef enum level { LEVEL_LOW = -1, LEVEL_HIGH = 1 } level_t;
enum __attribute__((packed)) small { SMALL_NONE, SMALL_FULL = 200 };
struct pair { int32_t a; bool on; enum level level; };
struct session { int id; };

static inline int32_t lib_flag(bool on) { return on; }
static inline int32_t lib_flag_named(flag_t on) { return on; }
static inline int32_t lib_windows(BOOL on) { return on; }
static inline int32_t lib_number(int32_t on) { return on; }
static inline int32_t lib_level(level_t level) { return level; }
static inline int32_t lib_level_narrow(enum level level) { return level; }
static inline int32_t lib_small(enum small small) { return (int32_t)small; }
static inline double lib_half(double value) { return value / 2; }
static inline int32_t lib_pair(struct pair pair, bool on) { return pair.a + pair.on + pair.level + on; }
static inline void lib_fill(bool *on, enum level *level) { *on = true; *level = LEVEL_LOW; }
static inline int32_t lib_ask(bool (*f)(bool), bool on) { return f(on); }
static inline int32_t lib_rank(int32_t (*f)(enum level)) { return f(LEVEL_LOW); }
static inline struct session *lib_open(void) { static struct session one = { 7 }; return &one; }
static inline int32_t lib_id(struct session *session, const void *data, const char *name) { return session->id + (data == 0) + name[0]; }
static inline int32_t lib_sum(const uint8_t *bytes, int32_t count, bool twice) {
    int32_t sum = 0;
    for (int32_t at = 0; at < count; at++) sum += bytes[at];
    return twice ? sum * 2 : sum;
}
