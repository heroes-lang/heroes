/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/stack_check.c — C's stack protector speaks through the runtime
 * (design.md §1.12; defect 3180, 2026-12-08).
 *
 * WHAT IT ENDED IN SILENCE. clang compiles a C function holding a local array
 * with a guard value beside the array, checked as the function returns; a
 * value that changed is a call to `__stack_chk_fail`, which the C library
 * defines and which never returns. A door of the program's own writing nine
 * bytes into its `char buf[8]`, built at `-O0`, died at 134 with both streams
 * empty (panel 268's ffi-pragmatist, Q7), beside a runtime that names a null
 * read and a SIGTRAP. No handler could have spoken: Darwin's `__stack_chk_fail`
 * ends the process without delivering a signal a handler sees, measured as C
 * alone on this Mac with handlers on SIGABRT, SIGTRAP, SIGBUS and SIGSEGV, exit
 * 134 and none of them run (2026-12-08). glibc's prints `*** stack smashing
 * detected ***` and calls `abort`, which the lease handler (`parts/os.c`)
 * hears and tells only as a SIGABRT this runtime did not raise (unrun in the
 * Linux image).
 *
 * SO THE RUNTIME DEFINES IT, HIDDEN. A definition in the runtime's object binds
 * every reference the program's own objects make, the units and the runtime
 * and a static library the link takes, since the static linker resolves a name
 * an object defines before it looks in a shared library; measured on this Mac
 * with the definition in an object and in an archive, both `-O0` and `-O2`.
 * `visibility("hidden")` keeps it out of the executable's exported symbols, so
 * no shared library the program loads, the C library's own included, binds to
 * it: each keeps the C library's, and `-rdynamic` on Linux exports nothing
 * hidden. The name is reserved to the implementation (C11 7.1.3), and this is
 * the implementation's own use of it: the hook every stack protector calls,
 * which a freestanding C program must define itself.
 *
 * WHAT IT SAYS AND HOW IT ENDS. What it holds is that the guard value changed,
 * and the Heroes frame it ran under, by the walk the other reports make,
 * bounded by the thread's stack; the frame records of the function whose guard
 * failed may be overwritten too, and a record that leads off the stack ends
 * the walk with no name. On Linux the walk leaves the C function that called
 * this one by the call frame information, from this function's own frame
 * (defect 3452, 2026-12-25): it took C's frame register for a record's address,
 * and C that keeps none may hold anything there, so a report read `under
 * main.under`, which had returned, where `main.leaf` had called that C (Linux
 * arm64, 3 runs of 3 at `-O0` and at `-O2`). The shapes that change a guard are named by example
 * (panel 173's rule, said for the lease line), since a stack switched under a
 * running function changes one too (`parts/sigguard.c`, defect 2871). Then the
 * runtime's own end, `hero_abort`: SIGABRT, exit 134, the status C's own gave,
 * and no handler a C library installed runs after it, as none ran after the C
 * library's (`parts/panic.c`, *THE STOP IS FINAL*).
 *
 * NOT ON WINDOWS. The MSVC target's protector is `/GS`'s
 * `__security_check_cookie`, which ends by `__fastfail` where no handler of any
 * kind is shown, and clang's driver turns it on only when asked; whether a
 * program there carries one at all is unrun on the box.
 *
 * What it does not reach, said: a C library's own functions, which call the
 * C library's `__stack_chk_fail` (hidden from them, by design), and a fortified
 * call's failure (`__memcpy_chk` and kin), which Darwin ends by a trap the
 * lease handler already tells as a SIGTRAP (measured that day). */

#if !defined(_WIN32)

/* The guard value's report, one string. */
#define HERO_SMASHED_TAIL \
    "  The guard value C keeps beside a function's local arrays had changed when the function\n" \
    "  came to return, so C stopped the process before that return read what was written there.\n" \
    "  A C write past the end of a local array is the usual cause; `--sanitize` names its line.\n"

/* `no_stack_protector`, so this function's own frame is never checked, and
 * `noinline` so its frame record is the walk's first. The walk's bounds are
 * the thread's stack, the sanitizer's own under `--sanitize`, where the guard
 * yields and measures none (`parts/stack.c`), and `hero_stack_blame_in` reads
 * nothing below the lowest. A thread nobody measured has bounds of
 * zero, and the walk then reads nothing. */
__attribute__((visibility("hidden"), noreturn, noinline, no_stack_protector, used)) void __stack_chk_fail(void);

__attribute__((visibility("hidden"), noreturn, noinline, no_stack_protector, used)) void __stack_chk_fail(void) {
    hero_stack_tell_first();
#if defined(HERO_STACK_GUARD_YIELDS_TO_ASAN)
    uintptr_t lo = hero_stack_walk_lo, hi = hero_stack_walk_hi;
#else
    uintptr_t lo = hero_stack_lo, hi = hero_stack_hi;
#endif
    uintptr_t fp = (uintptr_t)__builtin_frame_address(0);
    uintptr_t lr = (uintptr_t)__builtin_return_address(0);
    uintptr_t pc = 0, sp = 0;
#if defined(HERO_CFI)
    HERO_STACK_HERE(pc, sp);
#endif
    const char *who = hi == 0 ? NULL : hero_stack_blame_in(pc, fp, sp, lr, lo, hi);
    hero_stack_say("panic: C's stack protector found a C function's stack overwritten");
    if (who != NULL) {
        hero_stack_say(", under ");
        hero_stack_say_heroes_name(who);
    }
    hero_stack_say("\n" HERO_SMASHED_TAIL);
    hero_abort();
}

#endif
