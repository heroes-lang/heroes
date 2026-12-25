/* For the test of the handle tag alone, in `hero_proc.hero`: a datagram
 * socket as a pointer of no type, which no binding of `hero_net_udp` is, so
 * that test can hand it to a stream's door. */
#include "hero_net.h"

static inline void *rebel_untyped_socket(const char *address, int64_t port) {
    return hero_net_udp(address, port);
}
