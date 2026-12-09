/* Defect 3213, lane c-windows, 2026-12-09: a header of C whose door holds
   locals of types a header found nowhere would declare, as a POSIX header
   on Windows declares `sigset_t pending;` and `pid_t` without `unistd.h`.
   Inside a body clang reading C calls such a type an undeclared identifier
   and clang reading C++ an unknown type name, so each language's reading
   stood it in for otherwise. */
#include <stdint.h>
#include <fixedbugs_3213_found_nowhere.h>
static inline int32_t fixedbugs_3213_pending(int32_t sig) {
    mask_of_signals pending;
    owner_of_process *who = 0;
    span_in_bytes n = 0, m = 0;
    (void)who;
    (void)m;
    if (filled_with_signal(&pending, sig) != 0) return -1;
    return (int32_t)n;
}
