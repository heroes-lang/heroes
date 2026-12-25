/* For the test of the handle tag alone, in `hero_stream_net.hero`: one of the
 * process's streams as a pointer of no type, which no binding of
 * `hero_stream_std` is, so that test can hand it to a socket's door. */
#include "hero_stream.h"

static inline void *rebel_untyped_stream(int64_t which) {
    return hero_stream_std(which);
}
