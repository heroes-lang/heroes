/* Defect 2522 (panel 251's R1): the program's own C for its allocator's case,
 * defect 2494's storm (`fixedbugs-2494-a-thread-of-cs-own-sends-the-signal.h`)
 * with one difference: the handler is installed by a raw system call
 * (`fixedbugs-2522-a-raw-install.h`), which no route of the runtime sees. It
 * was installed through the `sigaction` `dlsym` found in the C library's
 * image until the author's ruling C of 2026-11-20 made `dlsym` answer the
 * runtime's own (lane-signals-2). So the thunk's route has no entry for this
 * handler, and the allocator's guard is what stands there, as it stood before
 * the routes (panel 247's R2).
 *
 * Since defect 3147 (2026-12-05) its sender is paced and its outcomes counted
 * (`fixedbugs-2522-a-sender-paced-into-a-guard.h` says why), and `main`'s
 * thread stands in a loop of this file's C making an array through the
 * runtime and dropping it, as defect 314's header makes one: the runtime's
 * `hero_array_new` and `hero_array_decref`, whose allocation and give-back go
 * through the allocator's bracket (`runtime/parts/alloc.c`'s
 * `hero_alloc_enter`), under the case's own mark. */
#include <unistd.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>

static void storm_touch(void);
#define PACED_TOUCH storm_touch
#define PACED_GUARD "the allocator"
#include "fixedbugs-2522-a-sender-paced-into-a-guard.h"

/* One array of two elements made and dropped, the mark standing from just
 * before the first call to just after the second. */
static void storm_touch(void) {
    paced_inside = 1;
    atomic_signal_fence(memory_order_seq_cst);
    HeroArrayHeader *made = hero_array_new(&hero_desc_int, 2);
    hero_array_decref(made);
    atomic_signal_fence(memory_order_seq_cst);
    paced_inside = 0;
}

/* The handler, installed for SIGUSR1 by a raw system call: 0, or -1 where
 * the system refused. */
static inline int32_t storm_install(void (*called)(int32_t)) { return paced_install(called); }

/* The paced storm, `main` in the loop above until it ends: 1, or 0 where the
 * sender could not be started. */
static inline int64_t storm_run(void) { return paced_run(); }
