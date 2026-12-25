/* Defect 2257: the program's own C for its case, a handler for SIGABRT that
 * says so and leaves with status 0, which the program hands to C's `signal`
 * from Heroes as an `extern` function; no Heroes function is a handler
 * (panel 247's R1). */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

/* What `signal` answers with: the handler it replaces. */
typedef void handler_of_signal(int);

static void leave_on_abort(int sig) {
    (void)sig;
    fputs("C code ran inside the stop: the stop did not stop\n", stderr);
    _Exit(0);
}
