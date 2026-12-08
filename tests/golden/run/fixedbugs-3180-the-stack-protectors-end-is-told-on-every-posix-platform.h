/* Defect 3180: a door calls the stack protector's end itself, the call clang
 * compiles into a protected function whose guard value changed. Whether a
 * function carries a protector is the compiler's default, Apple's clang yes
 * and this Mac's clang asked for the Linux target no (read with `-S`,
 * 2026-12-08), so this case asks the half the runtime owns on every POSIX
 * platform: that its own `__stack_chk_fail` is the one the program's objects
 * reach, before the C library's, and that it speaks.
 *
 * Since defect 3188 (2026-12-08) every unit compiles with
 * `-fstack-protector-strong`, so the Linux targets carry a protector too and
 * `fixedbugs-3180-a-c-write-past-a-local-array-is-told` is judged there; this
 * case stays the end's own witness, whatever a compile guards.
 *
 * The MSVC target has no such entry point, so there the door aborts and the
 * case is not judged (`platform_skips`). */
#if defined(_WIN32)
#include <stdlib.h>

static __attribute__((noinline)) void fixedbugs_3180_guard_failed(void) { abort(); }
#else
void __stack_chk_fail(void);

static __attribute__((noinline)) void fixedbugs_3180_guard_failed(void) { __stack_chk_fail(); }
#endif
