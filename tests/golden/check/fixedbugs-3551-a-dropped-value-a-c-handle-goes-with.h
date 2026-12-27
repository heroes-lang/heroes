#include <stdint.h>
typedef struct ob { int64_t refs; } ob;
typedef struct seat { int64_t row; } seat;
static inline ob *ob_new(void) { static ob one; one.refs = 1; return &one; }
static inline ob *ob_same(ob *o) { return o; }
static inline void ob_put(ob *o) { o->refs--; }
static inline seat *seat_first(void) { static seat one; return &one; }
