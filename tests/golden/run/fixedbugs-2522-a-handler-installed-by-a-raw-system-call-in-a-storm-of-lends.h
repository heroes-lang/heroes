/* Defect 2522 (panel 251's R1): the program's own C for its case, defect
 * 2494's lender (`fixedbugs-2494-a-thread-of-cs-own-sends-the-signal-to-a-lender.h`)
 * with its handler installed by a raw system call, which no route of the
 * runtime sees, as `fixedbugs-2522-a-handler-installed-by-a-raw-system-call-in-a-storm.h`
 * says; so the lend tracking's guard is what stands there (panel 247's R2).
 *
 * Since defect 3147 (2026-12-05) its sender is paced and its outcomes counted
 * (`fixedbugs-2522-a-sender-paced-into-a-guard.h` says why), and `main`'s
 * thread stands in a loop of this file's C lending a local through the
 * runtime and giving it back, as the C the compiler writes for a local lent
 * through `@` does: the runtime's `hero_lend_local` and
 * `hero_lend_local_give`, whose bodies are the lend tracking's bracket
 * (`runtime/parts/lend.c`'s `hero_lend_enter`), under the case's own mark. */
#include <unistd.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>

static void lender_touch_once(void);
#define PACED_TOUCH lender_touch_once
#define PACED_GUARD "the lend tracking"
#include "fixedbugs-2522-a-sender-paced-into-a-guard.h"

/* One local of four bytes lent and given back, the mark standing from just
 * before the first call to just after the second. */
static void lender_touch_once(void) {
    paced_inside = 1;
    atomic_signal_fence(memory_order_seq_cst);
    void *cell = hero_lend_local(sizeof(int32_t), "fixedbugs-2522.lender", "cell");
    hero_lend_local_give(cell);
    atomic_signal_fence(memory_order_seq_cst);
    paced_inside = 0;
}

/* The handler, installed for SIGUSR1 by a raw system call: 0, or -1 where
 * the system refused. */
static inline int32_t lender_install(void (*called)(int32_t)) { return paced_install(called); }

/* What the handler's lend reaches: the cell C was lent, one more. */
static inline int32_t lender_touch(int32_t *cell) {
    *cell += 1;
    return *cell;
}

/* The paced storm, `main` in the loop above until it ends: 1, or 0 where the
 * sender could not be started. */
static inline int64_t lender_run(void) { return paced_run(); }
