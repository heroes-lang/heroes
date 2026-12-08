/* Defect 3187: a door of the program's own sends the process SIGSEGV, as a
 * library's watchdog or a test harness may. No access to memory is made, and
 * the runtime told it as one, `a null pointer was read through, at offset
 * 0x0` on this Mac and `at offset 0x29` in Linux arm64, where the kernel
 * writes the sender's pid in the field a fault's address goes in. */
#include <signal.h>
#include <stdint.h>
#include <unistd.h>

static __attribute__((noinline)) void fixedbugs_3187_send(int64_t unused) {
    (void)unused;
    kill(getpid(), SIGSEGV);
}
