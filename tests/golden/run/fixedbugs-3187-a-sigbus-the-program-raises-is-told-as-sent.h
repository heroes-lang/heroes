/* Defect 3187: a door of the program's own raises SIGBUS. No access to
 * memory is made, and the runtime told it as a null read at offset 0x0 on
 * this Mac and at the sender's pid in Linux arm64. */
#include <signal.h>
#include <stdint.h>

static __attribute__((noinline)) void fixedbugs_3187_raise(int64_t unused) {
    (void)unused;
    raise(SIGBUS);
}
