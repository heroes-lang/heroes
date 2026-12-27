/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* heroes_runtime.h — the C runtime interface (design.md §4.20).
 *
 * Generated C #includes this header, so clang type-checks every runtime call
 * against it. Keep declarations exact: this file IS the contract.
 *
 * M-strings-ownership scope: `str` with reference counting, canonical `f64` rendering, and the
 * live-block counter. M-value-aggregates adds the descriptor ABI and `[T]`, with the
 * representation spike 04 froze — the map and COW's write-back follow.
 *
 * HERO_RUNTIME_ABI moves whenever the declarations change shape (CLAUDE.md §7):
 * every generated translation unit _Static_asserts it, so a `runtime/` from
 * another milestone is a compile error rather than a wrong answer. **The number
 * itself is below and nowhere else** — this line said "is 3" while the `#define`
 * said 14, for eleven milestones, and a reader who trusted the prose was reading
 * a count that had expired in silence (found by panel 088's ffi-pragmatist,
 * 2026-08-23; CLAUDE.md §11's named failure). What the stamp catches is version
 * skew and not a decoy: a `runtime/` that copies the number passes, and the cache
 * key is what covers a decoy's contents.
 */

#ifndef HEROES_RUNTIME_H
#define HEROES_RUNTIME_H

/* **DARWIN IS ARM64 ALONE** (feature 3172; the author's answer *4c* of
 * 2026-12-07, meant as *we no longer support Intel Macs*;
 * `.claude/rules/platforms.md`). Every unit reads this header first, the
 * runtime's own and every one a build emits, so a compile for Darwin x86-64,
 * an Intel Mac or a clang on an Apple silicon Mac that targets one, is
 * refused here by name, before any other word, as defect 2849 refused 64-bit
 * POWER and 32-bit x86. Until then the runtime held 98 lines that Darwin
 * x86-64 alone compiled and no machine of the project ever ran (its system
 * calls, its signal context's registers, its assembly entries), counted by
 * preprocessing the runtime for it and for every other machine it builds
 * for; the `runtime` suite's rule 9, `tests/harness/darwin_alone.hero`,
 * holds both facts, this refusal and no line kept for that machine alone. */
#if defined(__APPLE__) && defined(__x86_64__)
#error "the Heroes runtime does not build for Darwin x86-64: Darwin is arm64 alone, so an Intel Mac is no platform of Heroes, and a clang on an Apple silicon Mac must target arm64 (`clang -dumpmachine` names arm64-apple-darwin) (feature 3172)"
#endif

/* **The two macros `heroes build` passes for Windows are the unit's own**
 * (defect 192). Without `_CRT_SECURE_NO_WARNINGS` MSVC's headers deprecate
 * ISO C's `getenv` and `fopen` in favour of Annex K (`runtime/runtime.c`
 * says why the switch is the documented one and not a workaround), and
 * without `_USE_MATH_DEFINES` they hide `M_PI`; `compiler/cli/flags.hero`
 * passes both on every compile `heroes build` makes. A unit compiled any
 * other way, the seed by its own documented command or an `--emit-c` by
 * hand, had only what it says itself: the seed built on the Windows box by
 * `seed/README.md`'s line printed three `getenv` deprecations (2026-10-02).
 * This header is every emitted unit's first include, so the two are defined
 * here, before its first system include and any header a group names; the
 * guard keeps a command line's definition, and `runtime.c`'s own. */
#if defined(_WIN32)
#  if !defined(_CRT_SECURE_NO_WARNINGS)
#    define _CRT_SECURE_NO_WARNINGS 1
#  endif
#  if !defined(_USE_MATH_DEFINES)
#    define _USE_MATH_DEFINES 1
#  endif
#endif

#include <stdbool.h>
#include <stddef.h>

/* **No header of the C library is read before a unit's groups** (panel 205's
 * R3, defect 568). A switch the library reads once, at its first header,
 * `_GNU_SOURCE` at glibc's `features.h` and `_POSIX_C_SOURCE` at Darwin's
 * `sys/cdefs.h`, works only from a header read before every other: this
 * header included `<stdint.h>` and the unit `<math.h>` first, so a header of
 * the program's own defining `_GNU_SOURCE` and named by a module's first
 * group did nothing, and `sched_getcpu` was refused as undeclared. So a unit
 * the compiler writes says first that it reads the library's standard
 * headers after its groups (`heroes_unit.h`, then `heroes_standard.h`), and
 * the integer types are clang's own, which C11 6.7p3 lets `<stdint.h>`
 * declare again identically, as it does on every platform this compiler
 * builds for; `<stdbool.h>` and `<stddef.h>` above are clang's own headers
 * and read no switch. A unit that does not say so, written before then, the
 * seed among them, or `runtime.c`, reads `<stdint.h>` here as it always
 * did. */
#if !defined(HERO_STANDARD_AFTER_GROUPS)
#include <stdint.h>
#endif
typedef __INT8_TYPE__ int8_t;
typedef __INT16_TYPE__ int16_t;
typedef __INT32_TYPE__ int32_t;
typedef __INT64_TYPE__ int64_t;
typedef __UINT8_TYPE__ uint8_t;
typedef __UINT16_TYPE__ uint16_t;
typedef __UINT32_TYPE__ uint32_t;
typedef __UINT64_TYPE__ uint64_t;
typedef __INTPTR_TYPE__ intptr_t;
typedef __UINTPTR_TYPE__ uintptr_t;

/* **The unit's own evaluation method, read before any group** (defect 590).
 * A header of the program's own writing `#pragma clang fp eval_method(...)`
 * at file scope makes clang refuse every later expansion of
 * `__FLT_EVAL_METHOD__` in the unit, and `<math.h>`, read after the groups
 * (`heroes_standard.h`), expands it to choose `float_t`: the header compiled
 * alone, and the program was *internal error* at exit 2. The value is read
 * here, where no group has spoken, so `heroes_standard.h` can hand `<math.h>`
 * the unit's own; a value C11 does not name is left unread, and `<math.h>`
 * asks clang as before. */
#if __FLT_EVAL_METHOD__ == -1
#  define HERO_FLT_EVAL_METHOD (-1)
#endif
#if __FLT_EVAL_METHOD__ == 0
#  define HERO_FLT_EVAL_METHOD 0
#endif
#if __FLT_EVAL_METHOD__ == 1
#  define HERO_FLT_EVAL_METHOD 1
#endif
#if __FLT_EVAL_METHOD__ == 2
#  define HERO_FLT_EVAL_METHOD 2
#endif

#define HERO_RUNTIME_ABI 32

_Noreturn void hero_panic(const char *msg);
_Noreturn void hero_unreachable(void);

/* The entry of a function this program hands to C as a callback, so that C
 * calling it back from a thread of its own stops by name instead of corrupting
 * a refcount (panel 111 R9; parts/thread.c carries the reasoning and the
 * measurements). `what` is the Heroes name, `module.function`, because the
 * reader of the message is looking at a .hero file. It is DECLARED HERE, under
 * the ABI stamp, on purpose: a runtime that predates the guard must be a
 * compile error rather than a program that quietly runs unguarded. */
void hero_thread_guard(const char *what);

/* The first line of every function's thunk, the address C is handed, which
 * stops the program by name where a signal's delivery called it, directly or
 * through a handler of C's (panel 247's R1, defect 2494): `what` as above, then
 * the thunk's own `__builtin_return_address(0)` and `__builtin_frame_address(0)`.
 * And the probe that learns the delivery's address, once per process, which the
 * table that hands C a thunk runs first (`parts/sigguard.c` holds both). The
 * line after the thunk's call, `hero_callback_left`, ends the count the first
 * line began (`parts/callback.c`, defect 2704): a thunk C jumped over never
 * reaches it, and the end of the program reads what stayed counted. */
void hero_callback_entered(const char *what, void *, void *);
/* And the same question where C was handed the callback's trampoline itself
 * (`HERO_CB_DIRECT`): no frame of a thunk's stands on C's stack, so the
 * runner hands over the stub's record, which names C's own frame pointer, its
 * return address and its stack pointer where it called (`HERO_CB_ENTERED`). */
void hero_callback_entered_c(const char *what, const void *);
void hero_callback_left(void);
/* PANEL 263'S ROUTE (b'') (`parts/cbstack.c`). C is handed the callback's
 * TRAMPOLINE, which names its descriptor (`HERO_CB_DOOR_IN(...);`, a
 * declaration wherever it expands) and branches to the runtime's stub, or,
 * where C may pass the callback arguments in memory, its THUNK, a C function
 * of the callback's own type that calls the trampoline (`HERO_CB_DIRECT`): the
 * arguments travel in the registers C's convention gave them, those C passed
 * in memory copied out of the thunk's frame, while the stub decides, on a
 * stack of the thread's own, where the RUNNER, the program's side, runs, and
 * runs it on a stack of this runtime's (`hero_cb_enter_s`). So C's stack keeps
 * of a callback while it runs its call's return address alone (none on
 * AArch64, whose call leaves it in a register), or the thunk's frame. The
 * runner asks the question (`HERO_CB_ENTERED`) with the stub's record, which
 * stands above its own frame and names where C called. The switch is written
 * for AArch64 outside Windows and for x86-64, System V and Windows; where none
 * is written C is handed the thunk, which calls the runner itself, one frame
 * above. A door per extern, where `hero_cb_current` says its caller stands on
 * a runtime stack, opens (`hero_cb_door_open`), makes the C call through
 * `hero_cb_door_switch` on the stack C entered the callback on, and closes.
 * `hero_direct` is whether C is handed the trampoline, which the stub's
 * decision reads to know whose frame pointer and return address it was
 * handed: C's own, or the thunk's (0). C's own with the bytes it passed in
 * memory counted (1), or, on AArch64, where they cannot be counted from the
 * callback's C type, bounded by the stack C called on (2): the stub copies
 * at most `hero_args` of them and never past the top of C's known range, or
 * where none is known, past what the system says can be read (lane
 * thunkfree, panel 263's R26), so no thunk's frame stands on C's stack. */
typedef struct HeroCbDesc {
    void (*hero_run)(void);
    const char *hero_who;
    uintptr_t hero_args;
    uintptr_t hero_direct;
} HeroCbDesc;
/* The bytes of outgoing stack arguments a callback of `n` parameters can be
 * handed, at most, which is what the stub copies of the thunk's frame: under
 * AAPCS64 a parameter takes at most 64 bytes of the argument area (a vector
 * aggregate of four 16-byte members; a larger aggregate is passed by its
 * address), and at most 16 of alignment before it. Under the System V
 * x86-64 convention an aggregate C passes in memory is copied whole into that
 * area, whatever its size, so no count of parameters bounds it there: the
 * stub copies the thunk's frame below its record whole. Under Microsoft's x64
 * convention every parameter takes one 8-byte slot (a larger aggregate passes
 * its address), the first four in registers, and a result returned through
 * memory takes one slot more. */
#if defined(__x86_64__) && !defined(_WIN32)
#define HERO_CB_ARGS(n) (~(__UINTPTR_TYPE__)0)
#endif
#if defined(__x86_64__) && defined(_WIN32)
#define HERO_CB_ARGS(n) ((__UINTPTR_TYPE__)((n) > 3 ? (n) - 3 : 0) * 8)
#endif
#if !defined(__x86_64__)
#define HERO_CB_ARGS(n) ((__UINTPTR_TYPE__)(n) * 80)
#endif
#if defined(__aarch64__) && !defined(_WIN32)
#define HERO_CB_SWITCHED 1
#if defined(__APPLE__)
#define HERO_CB_ASM_NAME(x) "_" #x
#define HERO_CB_ASM_HIDE(x) ".private_extern _" #x "\n"
#define HERO_CB_ASM_TO(d) "adrp x9, _" #d "@PAGE\nadd x9, x9, _" #d "@PAGEOFF\n"
#else
#define HERO_CB_ASM_NAME(x) #x
#define HERO_CB_ASM_HIDE(x) ".hidden " #x "\n.type " #x ", %function\n"
#define HERO_CB_ASM_TO(d) "adrp x9, " #d "\nadd x9, x9, :lo12:" #d "\n"
#endif
#define HERO_CB_TRAMPOLINE(t, d)                                                                                  \
    __asm__(".text\n.p2align 2\n.globl " HERO_CB_ASM_NAME(t) "\n" HERO_CB_ASM_HIDE(t) HERO_CB_ASM_NAME(t) ":\n" \
            ".cfi_startproc\n" HERO_CB_ASM_TO(d) "b " HERO_CB_ASM_NAME(hero_cb_enter_s) "\n.cfi_endproc\n")
#endif
/* x86-64 (panel 263's R13 items 14 and 15): the trampoline loads the
 * descriptor into r11, which neither convention passes an argument in, and
 * jumps to the stub, leaving C's stack as the thunk's call left it. A leaf
 * that moves no stack pointer, so the System V unwind's default rule and
 * Windows' rule for a function with no table entry both describe it. */
#if defined(__x86_64__) && !defined(_WIN32)
#define HERO_CB_SWITCHED 1
#define HERO_CB_ASM_NAME(x) #x
#define HERO_CB_ASM_HIDE(x) ".hidden " #x "\n.type " #x ", @function\n"
#define HERO_CB_TRAMPOLINE(t, d)                                                                                  \
    __asm__(".text\n.p2align 4\n.globl " HERO_CB_ASM_NAME(t) "\n" HERO_CB_ASM_HIDE(t) HERO_CB_ASM_NAME(t) ":\n" \
            ".cfi_startproc\nleaq " HERO_CB_ASM_NAME(d) "(%rip), %r11\njmp " HERO_CB_ASM_NAME(hero_cb_enter_s)    \
            "\n.cfi_endproc\n")
#endif
#if defined(__x86_64__) && defined(_WIN32)
#define HERO_CB_SWITCHED 1
#define HERO_CB_TRAMPOLINE(t, d)                                                                                  \
    __asm__(".text\n.p2align 4\n.globl " #t "\n.def " #t "\n.scl 2\n.type 32\n.endef\n" #t ":\nleaq " #d          \
            "(%rip), %r11\njmp hero_cb_enter_s\n")
#endif
/* WHETHER C IS HANDED THE TRAMPOLINE ITSELF, AND WHAT IT PASSED IN MEMORY
 * (panel 263's item C, lane cposix; its R15, lane widedirect), asked of the
 * callback's C type by clang. The stub copies, where C is handed the
 * trampoline, exactly the bytes C passed the callback in memory, read at
 * C's stack pointer (above its call's return address on System V), so C's
 * stack keeps nothing of the callback's while it runs; where those bytes
 * cannot be known, the trampoline all the same, the stub bounding its copy
 * by C's stack itself, since a bound past them would read above C's stack
 * pointer what may be no stack (`HERO_CB_DIRECT` 2; lane thunkfree on
 * AArch64, lane sysv on System V, panel 263's R26). Until lane sysv C was
 * handed the thunk there on System V, whose frame then stood below C's
 * stack where C called it with no room left (x86-64 Linux, the alternation
 * one past its deepest: the thunk's saved frame pointer and its call's
 * return address, 16 bytes under C's own).
 *
 * THE COUNT IS THE CONVENTION'S OWN ALLOCATION, one enumerator a parameter
 * that the emitter writes (`emit/callback_fold.hero`): `HERO_CB_FOLD_IN` of
 * the result (`HERO_CB_FOLD_VOID` for none), then `HERO_CB_FOLD` of the
 * state and each parameter's C type in order, the state packing the integer
 * registers used (bits 0 to 3), the floating point ones (4 to 7), the bytes
 * of the argument area (8 to 29) and whether the count cannot be known (bit
 * 30). AAPCS64: eight integer and eight floating point registers, an
 * argument that finds none on the stack and, for an aggregate, every
 * integer one after it too; a slot of 8 bytes and 8-aligned in Linux, the
 * scalar's own size and alignment on Darwin (Apple's convention, which
 * packs them); a result in memory names x8 and takes no argument's
 * register. System V: six integer registers and eight floating point ones,
 * slots of 8 bytes, an aggregate over 16 bytes copied whole into the
 * argument area, and a result in memory takes the first integer register.
 * Read against clang's own code: lane widedirect compared the count with the
 * bytes clang's caller stores at its stack pointer before the call, 2,006
 * signatures at `-O2` for Darwin and Linux AArch64 and Linux and Darwin
 * x86-64, and found no difference.
 *
 * A RECORD BY VALUE IS COUNTED ONLY WHERE WHAT IT NAMES DECIDES ITS
 * CLASS, whatever a member the binding leaves unnamed holds (a `partial`
 * record's, or a union's other arms, which a record may leave unnamed):
 * where a field it names is an integer, a `bool` or a pointer at any depth
 * (`hero_int` 1, the emitter's code), AAPCS64 can make no homogeneous
 * floating point aggregate of it, so it takes integer registers by its size
 * or, past 16 bytes, its address, a union's and a 16-aligned record's too;
 * System V passes it in memory past 16 bytes. Where every leaf it names is
 * an `f32` or an `f64` (codes 2 and 3), AArch64 asks both answers below
 * (lane thunkfree, panel 263's R26). Every other record, a System V record
 * of 16 bytes or less, a union and one aligned past 8 bytes there, and a
 * scalar wider than 8 bytes cannot be counted here: C is handed the
 * trampoline with the copy bounded by C's stack, on System V by the fold's
 * bound too. Windows x64 hands the trampoline for every callback: each parameter
 * there takes one slot, and the stub copies those past the fourth
 * (`HERO_CB_ARGS`; lane bpp-win). Where no switch is written, the thunk. */
#if defined(HERO_CB_SWITCHED) && !defined(_WIN32)
#define HERO_CB_CLASS(type) __builtin_classify_type(*(__typeof__(type) *)0)
#define HERO_CB_SCALAR(type) (HERO_CB_CLASS(type) >= 1 && HERO_CB_CLASS(type) <= 5 && sizeof(type) <= 8)
#define HERO_CB_REAL(type) (HERO_CB_CLASS(type) == 8 && sizeof(type) <= 8)
#define HERO_CB_USED_INTS(hero_params) ((hero_params) & 15)
#define HERO_CB_USED_REALS(hero_params) ((hero_params) >> 4 & 15)
#define HERO_CB_STACKED(hero_params) ((hero_params) >> 8 & 0x3FFFFF)
#define HERO_CB_UNKNOWN(hero_params) ((hero_params) >> 30 & 1)
#if defined(__aarch64__)
/* AARCH64 (lane thunkfree, panel 263's R26): a record or a union by value,
 * `hero_int` its code (`emit/callback_fold.hero`): 1 names an integer, so it
 * is no homogeneous floating point aggregate and goes by its size, in
 * integer registers to 16 bytes and by its address past them; 2 and 3 name
 * only `f32` or only `f64` leaves, so it is such an aggregate of 4- or 8-byte
 * members, as many as its size holds, or, where a member the binding leaves
 * unnamed is anything else, one by its size. That question, and on Linux
 * whether a 16-byte record aligned to 16 starts at an even register (its
 * unadjusted alignment, a member's or the type's own, which `_Alignof` does
 * not tell apart; Darwin starts it anywhere), is `hero_reading`'s: 0 the
 * first answer, 1 the second, 2 neither, the parameter then unknown. The
 * emitter folds twice, once under each, where one record type is passed, and
 * `HERO_CB_EITHER` keeps the count only where both agree. Unknown: a record
 * of code 0, one aligned past 16, one of code 2 or 3 aligned past 8, a
 * scalar wider than 8 bytes. */
#define HERO_CB_INTS 8
#define HERO_CB_AGG(type) ((HERO_CB_CLASS(type) == 12 || HERO_CB_CLASS(type) == 13) && sizeof(type) > 0)
#define HERO_CB_BASE(hero_int) ((hero_int) == 2 ? 4 : (hero_int) == 3 ? 8 : 0)
#define HERO_CB_HFA_MAY(type, hero_int)                                                                               \
    (HERO_CB_AGG(type) && HERO_CB_BASE(hero_int) != 0 && _Alignof(type) <= 8 &&                                       \
     sizeof(type) % HERO_CB_BASE(hero_int) == 0 && sizeof(type) / HERO_CB_BASE(hero_int) <= 4)
#if defined(__APPLE__)
#define HERO_CB_EVEN_MAY(type, hero_int) 0
#else
#define HERO_CB_EVEN_MAY(type, hero_int) (HERO_CB_AGG(type) && (hero_int) == 1 && _Alignof(type) == 16 && sizeof(type) == 16)
#endif
#define HERO_CB_OPEN(type, hero_int) (HERO_CB_HFA_MAY(type, hero_int) || HERO_CB_EVEN_MAY(type, hero_int))
#define HERO_CB_COUNTED(type, hero_int, hero_reading)                                                                 \
    ((HERO_CB_SCALAR(type) || HERO_CB_REAL(type) ||                                                                   \
      (HERO_CB_AGG(type) && (((hero_int) == 1 && _Alignof(type) <= 16) ||                                             \
                             (HERO_CB_BASE(hero_int) != 0 && _Alignof(type) <= 8)))) &&                               \
     ((hero_reading) != 2 || !HERO_CB_OPEN(type, hero_int)))
#define HERO_CB_HFA(type, hero_int, hero_reading) (HERO_CB_HFA_MAY(type, hero_int) && (hero_reading) == 1)
#define HERO_CB_EVEN(type, hero_int, hero_reading) (HERO_CB_EVEN_MAY(type, hero_int) && (hero_reading) == 1)
#define HERO_CB_FPRS_R(type, hero_int, hero_reading)                                                                  \
    (HERO_CB_REAL(type) ? 1 : HERO_CB_HFA(type, hero_int, hero_reading) ? (int)(sizeof(type) / HERO_CB_BASE(hero_int)) : 0)
#define HERO_CB_GPRS_R(type, hero_int, hero_reading)                                                                  \
    (HERO_CB_SCALAR(type) ? 1                                                                                         \
     : HERO_CB_AGG(type) && !HERO_CB_HFA(type, hero_int, hero_reading) ? (sizeof(type) > 16 ? 1 : ((int)sizeof(type) + 7) / 8) \
                                                                        : 0)
#define HERO_CB_FIRST(hero_params, type, hero_int, hero_reading)                                                      \
    (HERO_CB_EVEN(type, hero_int, hero_reading) ? (HERO_CB_USED_INTS(hero_params) + 1) / 2 * 2 : HERO_CB_USED_INTS(hero_params))
#define HERO_CB_ON_STACK(hero_params, type, hero_int, hero_reading)                                                   \
    (HERO_CB_GPRS_R(type, hero_int, hero_reading) != 0                                                                \
         ? HERO_CB_FIRST(hero_params, type, hero_int, hero_reading) + HERO_CB_GPRS_R(type, hero_int, hero_reading) > 8 \
         : HERO_CB_USED_REALS(hero_params) + HERO_CB_FPRS_R(type, hero_int, hero_reading) > 8)
/* A slot of the argument area: Darwin packs a scalar at its own size and
 * alignment and a homogeneous aggregate at its members', Linux gives each
 * 8 bytes and 8 of alignment; a record by its size rounded to 8, or 8 for
 * its address; 16-aligned where its alignment is 16 (Darwin) or it starts at
 * an even register (Linux). */
#if defined(__APPLE__)
#define HERO_CB_SLOT_R(type, hero_int, hero_reading)                                                                  \
    (HERO_CB_SCALAR(type) || HERO_CB_REAL(type) || HERO_CB_HFA(type, hero_int, hero_reading)                          \
         ? (int)sizeof(type)                                                                                          \
         : (sizeof(type) > 16 ? 8 : ((int)sizeof(type) + 7) / 8 * 8))
#define HERO_CB_ALIGN_R(type, hero_int, hero_reading)                                                                 \
    (HERO_CB_SCALAR(type) || HERO_CB_REAL(type) ? (int)sizeof(type)                                                   \
     : HERO_CB_HFA(type, hero_int, hero_reading) ? HERO_CB_BASE(hero_int)                                             \
     : sizeof(type) <= 16 && _Alignof(type) == 16 ? 16                                                                \
                                                  : 8)
#else
#define HERO_CB_SLOT_R(type, hero_int, hero_reading)                                                                  \
    (HERO_CB_SCALAR(type) || HERO_CB_REAL(type) ? 8 : sizeof(type) > 16 && !HERO_CB_HFA(type, hero_int, hero_reading) ? 8 \
                                                                                         : ((int)sizeof(type) + 7) / 8 * 8)
#define HERO_CB_ALIGN_R(type, hero_int, hero_reading) (HERO_CB_EVEN(type, hero_int, hero_reading) ? 16 : 8)
#endif
#define HERO_CB_AREA_R(hero_params, type, hero_int, hero_reading)                                                     \
    (HERO_CB_ON_STACK(hero_params, type, hero_int, hero_reading)                                                      \
         ? (HERO_CB_STACKED(hero_params) + HERO_CB_ALIGN_R(type, hero_int, hero_reading) - 1) /                       \
                   HERO_CB_ALIGN_R(type, hero_int, hero_reading) * HERO_CB_ALIGN_R(type, hero_int, hero_reading) +   \
               HERO_CB_SLOT_R(type, hero_int, hero_reading)                                                           \
         : HERO_CB_STACKED(hero_params))
#define HERO_CB_FOLD_R(hero_params, type, hero_int, hero_reading)                                                     \
    (HERO_CB_UNKNOWN(hero_params) || !HERO_CB_COUNTED(type, hero_int, hero_reading) ||                                \
             HERO_CB_AREA_R(hero_params, type, hero_int, hero_reading) > 0x3FFFFF                                     \
         ? 1 << 30                                                                                                    \
         : (HERO_CB_GPRS_R(type, hero_int, hero_reading) == 0 ? HERO_CB_USED_INTS(hero_params)                        \
            : HERO_CB_ON_STACK(hero_params, type, hero_int, hero_reading)                                             \
                ? 8                                                                                                   \
                : HERO_CB_FIRST(hero_params, type, hero_int, hero_reading) + HERO_CB_GPRS_R(type, hero_int, hero_reading)) | \
               (HERO_CB_FPRS_R(type, hero_int, hero_reading) == 0 ? HERO_CB_USED_REALS(hero_params)                   \
                : HERO_CB_ON_STACK(hero_params, type, hero_int, hero_reading)                                         \
                    ? 8                                                                                               \
                    : HERO_CB_USED_REALS(hero_params) + HERO_CB_FPRS_R(type, hero_int, hero_reading))                 \
                   << 4 |                                                                                             \
               HERO_CB_AREA_R(hero_params, type, hero_int, hero_reading) << 8)
#define HERO_CB_FOLD(hero_params, type, hero_int) HERO_CB_FOLD_R(hero_params, type, hero_int, 2)
#define HERO_CB_FOLD_IN(type, hero_int) 0
#define HERO_CB_FOLD_VOID 0
#else
/* System V: a record by value counted where it names an integer (code 1) and
 * is past 16 bytes, copied whole into the argument area; one of 16 bytes or
 * less, whose class every member decides, a union and one aligned past 8
 * are unknown, and the fold's second reading is its first. Its C type and
 * code do not decide where C passes a record of 16 bytes or less: a field the
 * record misplaces (`packed`) sends it to memory whole, and a twin of the same
 * size, alignment and code goes in registers (lane sysv, clang -S). So an
 * unknown state keeps instead a BOUND of the bytes C passed in memory (bits 8
 * to 29), each parameter from the first unknown on counted as if it went to
 * memory: its size rounded to 8, after the bytes its alignment past 8 may
 * skip, since the address it is aligned to is C's stack pointer's, which only
 * the return address C's call pushed holds to 8 (Darwin x86-64 put a 32-aligned
 * record 16 bytes past where an offset aligned to 32 from the area's start
 * would, clang -S, lane sysv's oracle). C puts each parameter on the stack no
 * later than that, so the bound holds every byte C passed there; 0x3FFFFF
 * (4 MiB) saturates it, the bound then unknown too (lane sysv, panel 263's
 * R26). */
#define HERO_CB_MOST_ALIGN(type) (_Alignof(type) > 8 ? _Alignof(type) : 8)
#define HERO_CB_MOST(hero_params, type)                                                                               \
    ((HERO_CB_STACKED(hero_params) + 7) / 8 * 8 + (HERO_CB_MOST_ALIGN(type) - 8) + (sizeof(type) + 7) / 8 * 8)
#define HERO_CB_BOUNDED_BY(hero_params, type)                                                                         \
    (1 << 30 | (HERO_CB_STACKED(hero_params) == 0x3FFFFF || HERO_CB_MOST(hero_params, type) > 0x3FFFFF                \
                    ? 0x3FFFFF                                                                                        \
                    : HERO_CB_MOST(hero_params, type))                                                                \
                   << 8)
#define HERO_CB_BY_VALUE(type, hero_int)                                                                              \
    (HERO_CB_CLASS(type) == 12 && (hero_int) == 1 && _Alignof(type) <= 8 && sizeof(type) > 16)
#define HERO_CB_INTS 6
#define HERO_CB_GPRS(type, hero_int) (HERO_CB_SCALAR(type) ? 1 : 0)
#define HERO_CB_ARG_SLOT(type, hero_int)                                                                              \
    (HERO_CB_SCALAR(type) || HERO_CB_REAL(type) ? 8 : HERO_CB_BY_VALUE(type, hero_int) ? ((int)sizeof(type) + 7) / 8 * 8 : 0)
#define HERO_CB_ARG_ALIGN(type, hero_int) 8
#define HERO_CB_FOLD_IN(type, hero_int)                                                                               \
    (HERO_CB_SCALAR(type) || HERO_CB_REAL(type) ? 0 : HERO_CB_BY_VALUE(type, hero_int) ? 1 : 1 << 30)
#define HERO_CB_FOLD_VOID 0
#define HERO_CB_FPRS(type) (HERO_CB_REAL(type) ? 1 : 0)
/* The argument area after one more argument: a parameter goes on the stack
 * where it takes no register (a System V record past 16 bytes) or finds too
 * few of its kind, aligned as its slot is. */
#define HERO_CB_AREA(hero_params, type, hero_int)                                                                     \
    ((HERO_CB_GPRS(type, hero_int) == 0 && HERO_CB_FPRS(type) == 0) ||                                                \
             (HERO_CB_GPRS(type, hero_int) != 0 &&                                                                    \
              HERO_CB_USED_INTS(hero_params) + HERO_CB_GPRS(type, hero_int) > HERO_CB_INTS) ||                        \
             (HERO_CB_FPRS(type) != 0 && HERO_CB_USED_REALS(hero_params) + HERO_CB_FPRS(type) > 8)                    \
         ? (HERO_CB_STACKED(hero_params) + HERO_CB_ARG_ALIGN(type, hero_int) - 1) / HERO_CB_ARG_ALIGN(type, hero_int) * \
                   HERO_CB_ARG_ALIGN(type, hero_int) +                                                                \
               HERO_CB_ARG_SLOT(type, hero_int)                                                                       \
         : HERO_CB_STACKED(hero_params))
#define HERO_CB_FOLD(hero_params, type, hero_int)                                                                     \
    (HERO_CB_UNKNOWN(hero_params) ||                                                                                  \
             !(HERO_CB_SCALAR(type) || HERO_CB_REAL(type) || HERO_CB_BY_VALUE(type, hero_int)) ||                    \
             HERO_CB_AREA(hero_params, type, hero_int) > 0x3FFFFF                                                     \
         ? HERO_CB_BOUNDED_BY(hero_params, type)                                                                      \
         : (HERO_CB_GPRS(type, hero_int) == 0 ? HERO_CB_USED_INTS(hero_params)                                         \
            : HERO_CB_USED_INTS(hero_params) + HERO_CB_GPRS(type, hero_int) > HERO_CB_INTS                             \
                ? HERO_CB_INTS                                                                                        \
                : HERO_CB_USED_INTS(hero_params) + HERO_CB_GPRS(type, hero_int)) |                                     \
               (HERO_CB_FPRS(type) == 0 || HERO_CB_USED_REALS(hero_params) == 8 ? HERO_CB_USED_REALS(hero_params)       \
                                                                             : HERO_CB_USED_REALS(hero_params) + 1)    \
                   << 4 |                                                                                             \
               HERO_CB_AREA(hero_params, type, hero_int) << 8)
#define HERO_CB_FOLD_R(hero_params, type, hero_int, hero_reading) HERO_CB_FOLD(hero_params, type, hero_int)
#endif
/* Both readings' states: the first where they count the same bytes in
 * memory, which is then what C passed either way, else unknown; on System V,
 * whose readings are one, unknown with the larger bound, since each reading's
 * bound holds what C passed where its reading is C's. */
#if defined(__aarch64__)
#define HERO_CB_EITHER(hero_first, hero_second)                                                                       \
    (HERO_CB_UNKNOWN(hero_first) || HERO_CB_UNKNOWN(hero_second) ||                                                   \
             HERO_CB_STACKED(hero_first) != HERO_CB_STACKED(hero_second)                                              \
         ? 1 << 30                                                                                                    \
         : (hero_first))
#else
#define HERO_CB_EITHER(hero_first, hero_second)                                                                       \
    (HERO_CB_UNKNOWN(hero_first) || HERO_CB_UNKNOWN(hero_second) ||                                                   \
             HERO_CB_STACKED(hero_first) != HERO_CB_STACKED(hero_second)                                              \
         ? 1 << 30 | (HERO_CB_STACKED(hero_first) > HERO_CB_STACKED(hero_second) ? HERO_CB_STACKED(hero_first)        \
                                                                                 : HERO_CB_STACKED(hero_second))      \
                         << 8                                                                                         \
         : (hero_first))
#endif
/* C is handed the trampoline wherever a switch is written (lane thunkfree on
 * AArch64, lane sysv on System V; panel 263's R26): 1 where the fold counts
 * what C passed in memory, 2 where it cannot, the stub's copy then bounded
 * by C's stack and by what the system says can be read. */
#define HERO_CB_DIRECT(hero_params) (HERO_CB_UNKNOWN(hero_params) == 0 ? 1 : 2)
#endif
#if defined(__x86_64__) && defined(_WIN32)
#define HERO_CB_DIRECT(hero_params) 1
#endif
#if !defined(HERO_CB_SWITCHED)
#define HERO_CB_DIRECT(hero_params) 0
#endif
#if !defined(HERO_CB_SWITCHED) || defined(_WIN32)
#define HERO_CB_FOLD_IN(type, hero_int) 0
#define HERO_CB_FOLD_VOID 0
#define HERO_CB_FOLD(hero_params, type, hero_int) 0
#define HERO_CB_FOLD_R(hero_params, type, hero_int, hero_reading) 0
#define HERO_CB_EITHER(hero_first, hero_second) 0
#endif
/* What the stub copies of C's stack for the runner (`HeroCbDesc.hero_args`):
 * on AArch64 and System V, where C is handed the trampoline with the bytes C
 * passed in memory counted, exactly those; where they cannot be counted, a
 * bound, which the stub bounds again by C's stack: on AArch64 one from the
 * count of parameters (`HERO_CB_ARGS`), on System V the fold's own
 * (`HERO_CB_MOST`), or none where it saturated; on Windows x64 C's own slots
 * past the fourth. */
#if defined(HERO_CB_SWITCHED) && !defined(_WIN32) && defined(__aarch64__)
#define HERO_CB_COPIED(n, hero_params) (HERO_CB_DIRECT(hero_params) == 1 ? (__UINTPTR_TYPE__)HERO_CB_STACKED(hero_params) : HERO_CB_ARGS(n))
#elif defined(HERO_CB_SWITCHED) && !defined(_WIN32)
#define HERO_CB_COPIED(n, hero_params)                                                                                \
    (HERO_CB_DIRECT(hero_params) == 2 && HERO_CB_STACKED(hero_params) == 0x3FFFFF                                    \
         ? HERO_CB_ARGS(n)                                                                                            \
         : (__UINTPTR_TYPE__)HERO_CB_STACKED(hero_params))
#else
#define HERO_CB_COPIED(n, hero_params) HERO_CB_ARGS(n)
#endif
/* The descriptor, declared where a table or a runner names it before the
 * thunk's text defines it; a global of the program, so a table in another
 * unit reads whether C is handed the trampoline (`HERO_CB_HANDED`). */
#define HERO_CB_DESC(desc) extern const HeroCbDesc desc
/* And the door as the constants' probe writes it, `HERO_CB_DOOR_PROBED`
 * (`compiler/emit/value_probe.hero`, defect 3047): the same trampoline and
 * descriptor, the descriptor without `__used__`. The probe links a module's
 * own unit with the runtime alone and leaves to the platform's stripping every
 * function that reaches past it, and on Darwin a `used` object is never
 * stripped: the descriptor kept its runner, the runner the function C is
 * handed, and that function its calls into another module, so the link failed
 * and a correct program was refused. Nothing the probe runs calls back, so
 * nothing there needs the descriptor kept; the program's own unit writes
 * `HERO_CB_DOOR_IN` as before. Defined where no switch is written too, as that
 * branch's `HERO_CB_DOOR_IN`, so the probe's text compiles on every target. */
#if defined(HERO_CB_SWITCHED)
#define HERO_CB_UP 2
#define HERO_CB_IN(trampoline, runner) trampoline
#define HERO_CB_DOOR_IN(trampoline, desc, runner, who, n, hero_params)                                                          \
    HERO_CB_TRAMPOLINE(trampoline, desc);                                                                             \
    void trampoline(void);                                                                                            \
    __attribute__((__used__)) const HeroCbDesc desc = {(void (*)(void))runner, who, HERO_CB_COPIED(n, hero_params),             \
                                                       HERO_CB_DIRECT(hero_params)}
#define HERO_CB_DOOR_PROBED(trampoline, desc, runner, who, n, hero_params)                                            \
    HERO_CB_TRAMPOLINE(trampoline, desc);                                                                             \
    void trampoline(void);                                                                                            \
    const HeroCbDesc desc = {(void (*)(void))runner, who, HERO_CB_COPIED(n, hero_params), HERO_CB_DIRECT(hero_params)}
#endif
#if !defined(HERO_CB_SWITCHED)
#define HERO_CB_UP 1
#define HERO_CB_IN(trampoline, runner) runner
#define HERO_CB_DOOR_IN(trampoline, desc, runner, who, n, hero_params) \
    const HeroCbDesc desc = {(void (*)(void))runner, who, HERO_CB_ARGS(n), 0}
#define HERO_CB_DOOR_PROBED(trampoline, desc, runner, who, n, hero_params) \
    const HeroCbDesc desc = {(void (*)(void))runner, who, HERO_CB_ARGS(n), 0}
#endif
/* WHAT C IS HANDED FOR A FUNCTION (every table's `hero_callback_of`): the
 * trampoline itself where `HERO_CB_DIRECT` says so (on Windows x64 for every
 * callback), which leaves C's stack as C's call left it, so C's stack holds
 * of a callback its call's return address alone, as a thunk of no frame would
 * (one that jumps cannot be written in C for every signature: a record of no
 * register's size is passed by its address, and a jump through `musttail`
 * passed the address of a copy in the frame it had left, and a `naked` thunk
 * taking such a record crashed the compiler at `-O0`, Apple clang 21 for the
 * Windows target, lane bpp-win's `-S`, run); elsewhere the thunk, whose frame
 * record the AArch64 and System V stubs read. The thunk is written on every
 * target, so its type is checked against the function's
 * (`callback_thunk.hero`). */
#if defined(__x86_64__) && defined(_WIN32)
#define HERO_CB_HANDED(trampoline, thunk, desc) trampoline
#endif
#if defined(HERO_CB_SWITCHED) && !defined(_WIN32)
#define HERO_CB_HANDED(trampoline, thunk, desc) \
    ((desc).hero_direct ? (void (*)(void))trampoline : (void (*)(void))thunk)
#endif
#if !defined(HERO_CB_SWITCHED)
#define HERO_CB_HANDED(trampoline, thunk, desc) thunk
#endif
/* ONE WORD OF A FRAME RECORD, read by the macros below: a plain load, but
 * under MemorySanitizer, which no build of `heroes` asks and the CI's
 * instrument leg does (task 3171, `tests/harness/msan.hero`), a call to the
 * runtime's unchecked read (`parts/stack.c`), since a record's words are a
 * prologue's push, which the sanitizer never sees: a thread's body was
 * reported at its runner's first line, at `-O0`, reading its own record
 * (Linux arm64, 2026-12-11). */
#if defined(__has_feature)
#if __has_feature(memory_sanitizer)
void *hero_frame_word_unchecked(const void *at);
#define HERO_FRAME_WORD(at) hero_frame_word_unchecked(at)
#endif
#endif
#if !defined(HERO_FRAME_WORD)
#define HERO_FRAME_WORD(at) (*(void *const *)(at))
#endif
/* The thunk's frame record and its return address into C, read by the runner
 * from `HERO_CB_UP` frame records above its own: AArch64's and x86-64's records
 * alike hold the caller's frame pointer and then the return address. Macros,
 * since this header holds no code (the `runtime` suite's rule 2). */
#if defined(HERO_CB_SWITCHED) && !defined(_WIN32)
#define HERO_CB_FRAME(hero_fp) HERO_FRAME_WORD(HERO_FRAME_WORD(hero_fp))
#endif
#if !defined(HERO_CB_SWITCHED)
#define HERO_CB_FRAME(hero_fp) HERO_FRAME_WORD(hero_fp)
#endif
#if !defined(_WIN32) || !defined(HERO_CB_SWITCHED)
#define HERO_CB_RET(hero_fp) HERO_FRAME_WORD((void *const *)HERO_CB_FRAME(hero_fp) + 1)
#endif
/* Windows asks neither (`parts/sigguard.c`'s `hero_callback_entered` there
 * reads no signal's delivery), and a thunk built without frame records keeps
 * C's own value in rbp, which a walk would read as an address: switched, the
 * runner reads nothing. */
#if defined(_WIN32) && defined(HERO_CB_SWITCHED)
#define HERO_CB_FRAME(hero_fp) ((void *)(hero_fp))
#define HERO_CB_RET(hero_fp) ((void *)(hero_fp))
#endif
/* THE RUNNER'S FIRST LINE, the question (`hero_callback_entered`), asked of
 * where C called. Where C was handed the trampoline on AArch64 or System V,
 * the stub's record, the frame record above the runner's own, holds C's own
 * frame pointer and return address in its first two words and C's stack
 * pointer where it called in its word `HERO_CB_RECORD_SP` (`parts/cbstack.c`,
 * `HeroCbDecided`), and the runtime reads the three there
 * (`hero_callback_entered_c`); where it was handed the thunk, the thunk's frame
 * record and return address, as above. `desc` is the callback's descriptor,
 * whose `hero_direct` says which, a constant of the unit. */
#if defined(HERO_CB_SWITCHED) && !defined(_WIN32)
#if defined(__aarch64__)
#define HERO_CB_RECORD_SP 2
#else
#define HERO_CB_RECORD_SP 4
#endif
#define HERO_CB_ENTERED(who, desc)                                                                                \
    ((desc).hero_direct ? hero_callback_entered_c(who, HERO_FRAME_WORD(__builtin_frame_address(0)))               \
                        : hero_callback_entered(who, HERO_CB_RET(__builtin_frame_address(0)),                     \
                                                HERO_CB_FRAME(__builtin_frame_address(0))))
#else
#define HERO_CB_ENTERED(who, desc) \
    hero_callback_entered(who, HERO_CB_RET(__builtin_frame_address(0)), HERO_CB_FRAME(__builtin_frame_address(0)))
#endif
/* A door's record, in its own frame on the runtime stack: on Windows x64 it
 * also keeps the registers the runtime's code keeps while the door's C call
 * runs with C's (`parts/cbstack.c`, `hero_cb_door_switch`), above the place
 * a callback nested under the door begins. */
typedef struct HeroCbDoorSpace {
#if defined(__x86_64__) && defined(_WIN32)
    void *hero_words[40];
#else
    void *hero_words[10];
#endif
} HeroCbDoorSpace;
void *hero_cb_door_open(HeroCbDoorSpace *, void *);
void hero_cb_door_close(HeroCbDoorSpace *);
void hero_cb_door_switch(void *, void *, void *);
int64_t hero_cb_stacks_count(void);
/* `hero_cb_current` is declared below, beside `hero_entered`. */
/* THE VALUE C IS HANDED FOR A BOUND FUNCTION TAKEN AS A VALUE where the
 * program hands C a function (panel 263's R13 item 12): the program's value is
 * the function's adapter, whose call goes through the binding's door, and C is
 * handed what it was handed before the route, the function itself where its C
 * type is the program's type and the adapter where it is not, so a function C
 * compares with its own is the same function (defect 2519's case). Each unit
 * lists its adapters once, before `main`; a crossing's table asks the list of
 * every unit, since a value made in one unit is handed to C in another: pairs
 * of the adapter and what C is handed, filled by the unit's constructor. */
typedef struct HeroCbValues {
    void (**hero_pairs)(void);
    int64_t hero_count;
    struct HeroCbValues *hero_next;
} HeroCbValues;
void hero_cb_values_add(HeroCbValues *, void (**)(void), int64_t);
void (*hero_cb_value_given(void (*)(void)))(void);
void hero_signal_learn(void);

/* THE VALUES A C JUMP ABANDONS ARE RELEASED WHEN THE CALL HOLDING ITS CATCH
 * RETURNS (panel 258's R2, ratified 2026-11-27; `parts/unwind.c` holds the
 * mechanism and its reasons). In a program that hands a function to a C
 * library's own group, each counted slot of a function C may call back, and
 * of every function it reaches, is declared with one of the cleanups below,
 * its unit built `-fexceptions`; the jump's hook unwinds the frames it
 * abandons, and each cleanup moves its slot's value onto a list, which
 * `hero_unwind_returned`, written after every call of such a group, gives
 * back once the call holding the jump's target has returned. On every other
 * path a cleanup reads one word and does nothing: `hero_unwind_running` is
 * how many threads are inside an unwind this runtime began. The thunk's
 * cleanup ends its callback's count as unwound (`hero_unwind_thunk`), a
 * function holding what the unwind leaves held says so (`hero_unwind_residue`),
 * every other collected frame says it was reached (`hero_unwind_frame`), and
 * the thunk's mark is initialised by the call that opens the program to the
 * unwind and gives the thunk's activation its own number, by which a group
 * tells a frame on a stack a C library copies from another at its address
 * (`hero_unwind_handed`). Added beside the declarations above and changing
 * none of them, so `HERO_RUNTIME_ABI` stands: a runtime without them is a
 * compile error at the first unit that names one. The cleanups are the
 * runtime's functions, their bodies in `parts/unwind.c`, as this header holds
 * no code (the `runtime` suite's rule 2: until 2026-11-28 nine `static inline`
 * bodies stood here, and the suite was red on `main`). */
void hero_unwind_kept(void *, size_t, void (*)(void *));
void hero_unwind_kept_str(void *);
void hero_unwind_kept_array(void *);
void hero_unwind_kept_map(void *);
void hero_unwind_kept_failure(void *);
void hero_unwind_kept_mail(void *);
void hero_unwind_unwound(void);
void hero_unwind_framed(void);
void hero_unwind_held(void);
void hero_unwind_returned(void *);
uint64_t hero_unwind_handed(void *, void *, void (*)(void));
void hero_unwind_slot(void *, size_t, void (*)(void *));
void hero_unwind_str(void *);
void hero_unwind_array(void *);
void hero_unwind_map(void *);
void hero_unwind_failure(void *);
void hero_unwind_mail(void *);
void hero_unwind_thunk(void *);
void hero_unwind_frame(void *);
void hero_unwind_residue(void *);

/* `heroes test`'s argument, parsed here so a generated unit still includes this
 * header and nothing else (CLAUDE.md §7). */
int64_t hero_test_index(int argc, char **argv);

void hero_print_int(int64_t v);
void hero_print_uint(uint64_t v);
void hero_print_bool(bool v);
void hero_print_end(void);

/* -- str (design.md §4.20) --------------------------------------------------
 * A str value is a fat pointer PASSED BY VALUE: the bytes and the refcount
 * live in one heap block, laid out as HeroStrHeader followed by len+1 bytes,
 * the last of which is NUL. So `.cstr()` is `s.ptr` — zero copies, §4.20's
 * "single highest-return decision".
 *
 * ptr == NULL is the ONE non-value: an unassigned or moved-out slot. Every
 * legitimate str has a non-NULL ptr, because "" is the static empty literal.
 * That is what lets the prologue zero-init a str slot (proposal point 2) while
 * keeping a read of an unassigned slot a LOUD panic instead of a silent "".
 */

typedef struct {
    const char *ptr; /* NUL-terminated; NULL only for the non-value */
    int64_t len;     /* bytes, excluding the NUL */
} HeroStr;

/* -- the reference count, and why it has a name (design.md:2618-2624) --------
 *
 * design.md names two v1 invariants and this is the second one: keep refcount
 * operations behind a narrow, never-inlined boundary *"so no inlining can smear
 * refcount arithmetic across code that a thread-local counter would later have
 * to change"*. The boundary was built and held. The counter behind it stayed a
 * plain `int64_t` in three structs until M-isolated-threads step 3, and panel
 * 111 measured what that costs the day C hands a Heroes function to a thread of
 * its own: a shared `str` across 32 threads is `heap-use-after-free` or a double
 * free in 9 ASan runs of 10, and without a sanitizer the count drifts to
 * 6290-9785 where it should be 1.
 *
 * ONE TYPEDEF RATHER THAN THREE FIELDS, because the invariant is one: `str`,
 * `[T]` and `{K: V}` are counted the same way, and three independent `_Atomic
 * int64_t`s would be three places to forget. `_Atomic` and not a discipline of
 * calling the right builtin on a plain integer: a plain field lets an ordinary
 * `+= 1` compile and be wrong, where this one makes the same line correct (and
 * sequentially consistent, which is slower and never wrong). The two hot paths
 * ask for a weaker order explicitly, in `str.c`, `array.c` and `map.c`, and
 * nowhere else.
 *
 * WHAT THIS DOES NOT FIX, named here because the cheap half is the easy half:
 * `cow.c`'s `if (refcount == 1)` is a test and then a mutate, so two threads can
 * both read 1 and both mutate. An atomic load makes that read whole; it does not
 * make the pair one operation. That is a protocol, it is this milestone's, and
 * `cow.c` carries the sentence at the line itself. */
typedef _Atomic int64_t HeroRefcount;

/* THE LAYOUT MUST NOT MOVE, and it is asserted rather than assumed. The emitter
 * lays out a static literal's header with `HERO_STR_STATIC` below, so a wider or
 * differently aligned counter would silently change what generated C emits.
 * Lock-free matters for the same literal from the other side: its block is
 * `static const`, so it can live in read-only memory, and a load that a lock had
 * to guard would take a write lock on a page nobody may write.
 *
 * The lock-free question is asked with `__atomic_always_lock_free` rather than
 * with `<stdatomic.h>`'s `ATOMIC_LLONG_LOCK_FREE`, for two reasons that are both
 * facts about this repository: that macro names `long long`, and `int64_t` is
 * `long` on one of the three platforms here, so it would answer about a type
 * this header does not use; and the builtin needs no `#include`, which keeps
 * this file — the one every generated translation unit reads — at the three
 * includes it already had. */
_Static_assert(sizeof(HeroRefcount) == sizeof(int64_t), "the refcount changed width");
/* A machine whose atomic 64-bit integer is aligned otherwise than its
 * `int64_t` is refused by its own words rather than built with another
 * layout: 32-bit x86, whose `_Alignof(int64_t)` is 4 and whose
 * `_Alignof(_Atomic(int64_t))` is 8 (`zig cc` 0.15.2, `-target
 * x86-linux-gnu`, measured 2026-11-25 and 2026-12-03; defect 2849).
 * Whether a 32-bit machine is one Heroes builds for is
 * M-microcontroller-verdict's to rule
 * (`docs/measurements/026-the-two-facts-a-32-bit-target-refuses.md`). */
_Static_assert(_Alignof(HeroRefcount) == _Alignof(int64_t), "the Heroes runtime does not build for this machine: its refcount, an atomic 64-bit integer, must be laid out as int64_t is, and here the two are aligned differently (32-bit x86 aligns int64_t to 4 bytes and its atomic to 8)");
_Static_assert(__atomic_always_lock_free(sizeof(HeroRefcount), 0),
               "a 64-bit atomic needs a lock here, and a str literal's block is read-only");

/* The heap block header, immediately before ptr. Declared (not private) so the
 * emitter's static literals can be laid out by clang rather than by malloc.
 * refcount < 0 means "static, never freed". */
typedef struct {
    HeroRefcount refcount;
    uint64_t magic; /* HERO_STR_MAGIC — see hero_str_decref */
} HeroStrHeader;

/* The tag exists because HeroStr is a plain two-field struct, so
 * `HeroStr fake = {c_pointer, n};` compiles with zero warnings even under
 * -Weverything, and decref then decrements a word inside a BOUND LIBRARY's heap
 * block. Measured (panel 021): with SQLite's own text buffer that write landed
 * inside a valid allocation, so ASan said nothing and the program exited 0 —
 * silent corruption of foreign memory. The tag turns it into a panic. */
#define HERO_STR_MAGIC ((__UINT64_TYPE__)0x4845524f53535452ULL) /* "HEROSSTR" */
/* The same mark with its low bit set: this block's bytes hold a NUL (panel
 * 192's R1, defect 245). A fact kept from the block's making, so the lend and
 * the lease ask it in one load and one test; `parts/str.c` says who sets it.
 * Every check of the mark accepts both values. */
#define HERO_STR_MAGIC_NUL (HERO_STR_MAGIC | (__UINT64_TYPE__)1) /* "HEROSSTS" */

/* -- a lease, the held buffer (design.md §4.19's fourth case, panel 124) ---------------
 * Bytes the PROGRAM owns, copied out of a `str`, which C may read for as long
 * as the program says and which `end_lease` frees. It is the mirror of `owned`:
 * that is C's pointer on Heroes' schedule, this is Heroes' bytes on C's reach.
 *
 * A COPY AND NEVER A PIN, which panel 124 R3 makes binding: sharing the `str`'s
 * own allocation would alias `.cstr()`, and a copy-on-write mutation through the
 * `str` would then rewrite what C is reading — §4.20's "they may be shared with
 * other values" is the sentence that makes that a corruption class.
 *
 * The header sits immediately before the bytes, exactly as a `str`'s does, and
 * carries its own magic word for the same reason: `end_lease` on a pointer this
 * runtime never handed out, or on one it has already taken back, is a panic
 * with a name rather than a free of somebody else's memory. */
typedef struct {
    uint64_t magic; /* HERO_HELD_MAGIC, or 0 once released */
    int64_t len;
} HeroHeldHeader;

#define HERO_HELD_MAGIC ((__UINT64_TYPE__)0x4845524f48454c44ULL) /* "HEROHELD" */

/* A literal is a static const block: no allocation, no runtime call, and a
 * negative refcount so decref is a no-op. The emitter writes one of these per
 * distinct literal at file scope and then `s = HERO_STR_LIT(name);`.
 *
 * Its mark says whether the literal holds a NUL (`HERO_STR_MAGIC_NUL`, panel
 * 192): a literal whose length to its first NUL is its whole length holds
 * none. clang folds `__builtin_strlen` of a string literal to a constant, so
 * the test costs nothing at run time and is legal in a static initializer
 * (the ffi-pragmatist's `fold.c`, both values printed, no warning under
 * `-pedantic`); a binding's C writing this macro gets the same answer.
 *
 * EVERY NAME THESE MACROS WRITE IS OF THE RUNTIME'S OWN FORM (`hero_`, `Hero`,
 * `HERO_`) or one C reserves (defect d-lane-macro-members-1, 2026-11-24). A
 * macro is expanded where the unit writes it, after its groups' headers, and a
 * name the program binds from one of them keeps the header's meaning there
 * (`compiler/emit/macro_guard.hero`): the members were `h` and `b`, and a
 * group's `#define b 5` bound as `constant b: i64` made every unit holding a
 * literal an internal error at exit 2. So the members are `hero_header` and
 * `hero_body`, a cast is to `__INT64_TYPE__` or `__UINT64_TYPE__`, clang's
 * own names for the types `int64_t` and `uint64_t` stand for, and the constant's
 * block below takes `__builtin_offsetof` for `offsetof`, each reserved name
 * saved and given back around the groups (`heroes_reserved_open.h`). A
 * parameter's name is no such word: C puts the argument in its place (C11
 * 6.10.3.1). `compiler/emit/guarded_names.hero`'s test holds every macro of
 * the unit's own headers to this. */
#define HERO_STR_STATIC(name, text)                                          \
    static const struct {                                                    \
        HeroStrHeader hero_header;                                           \
        char hero_body[sizeof(text)];                                        \
    } name = {{-1, (__builtin_strlen(text) + 1 == sizeof(text)) ? HERO_STR_MAGIC \
                                                                : HERO_STR_MAGIC_NUL}, \
              text}
#define HERO_STR_LIT(name) \
    ((HeroStr){(name).hero_body, (__INT64_TYPE__)sizeof((name).hero_body) - 1})

HeroStr hero_str_empty(void); /* "" — non-NULL ptr, static block */

void hero_str_incref(HeroStr s);
void hero_str_decref(HeroStr s); /* no-op on the NULL non-value */

/* **A function's exit releases a counted slot through its address** (defect
 * 470, panel 200's R3): a slot read by value is one value per way into the
 * one exit once the optimiser keeps it in a register, which cost clang 3.46 GB
 * at 800 returns (2026-10-09); through an address this unit does not see
 * into, the slot stays in memory. Each is its type's decref of `*slot`. The
 * premise is that this runtime is its own unit: LTO or a unity build would
 * undo it.
 * `hero_slot_escape` returns its argument, for a slot a function of the
 * program's own unit releases. */
void hero_str_release_at(const HeroStr *slot);
void *hero_slot_escape(void *slot);

HeroStr hero_str_concat(HeroStr a, HeroStr b);
bool hero_str_eq(HeroStr a, HeroStr b);
int64_t hero_str_cmp(HeroStr a, HeroStr b); /* <0, 0, >0 — the six comparisons */
int64_t hero_str_len(HeroStr s);
int64_t hero_str_byte(HeroStr s, int64_t i);        /* aborts out of range */

/* A `str` value of a `print` statement, the C this compiler writes for one
 * calling it between the statement's first printer and `hero_print_end`, as
 * it calls `hero_print_int`: the first printer takes stdout's lock and
 * `hero_print_end` gives it back (`parts/panic.c`). No program binds it: one
 * called alone opened that span and nothing closed it (defects 2605 and 2607),
 * so the bytes of a `str` alone go out through `hero_os.h`'s
 * `hero_write_out`. */
void hero_print_str(HeroStr s);

/* Aborts out of range, AND aborts on a cut that lands inside a multi-byte
 * sequence — design.md:809's "slicing that lands mid-sequence is an error",
 * which this runtime did not implement until panel 027 went looking for it.
 * It is the only operation in the language that can break a `str`'s
 * well-formedness, which is why the rule lives here rather than at `chars`. */
HeroStr hero_str_slice(HeroStr s, int64_t from, int64_t to);

/* cstr: the FFI spelling (design.md §4.19). Free because of the NUL. */
const char *hero_str_cstr(HeroStr s);
/* The lend a program writes, `.cstr()` (panel 192's R1): `hero_str_cstr`'s
 * pointer, refused with an abort naming the byte where the str holds a NUL. */
const char *hero_str_lend(HeroStr s);

/* A copy of s's bytes, NUL-terminated, that the program owns and frees. */
const char *hero_str_held(HeroStr s);
void hero_held_release(const char **slot); /* nulls the cell: the second release is caught before any read */
/* The handle pair. Both ends are the binding author's words — `acquires` on the
 * call that hands one over, `consumes` on the one that takes it back — so the
 * compiler places these and chooses neither (panel 148 R2). */
/* The handle set's two ends. They take the ADDRESS since 2026-09-15 (panel
 * 150): a counter could not tell a NULL from a handle, a null release from a
 * real one, or a double release from a part-release, and each of those was a
 * measured defect. `parts/alloc.c` carries what the number cost. */
/* Since ABI 23 (panel 175's route A, panel 176's item 1) the set holds the
 * RELEASERS the acquiring mark named, `a|b` as one C string compared by
 * content. Since ABI 24 (panel 176's items 2 and 4, panel 177's item 6) an
 * entry also carries a COUNT of references, and an end is two calls: the
 * check before C runs — `ending(h, "fclose", NULL)` names the consumer and
 * what its own mark would let it pay, `transferring(h, "json_object_put")`
 * names where the life goes — and `ended(h)` after the call, which a `when`
 * clause guards, or `kept(h)` when the call said it failed, since the check
 * counted the end as pending and one call may not announce more ends than the
 * address holds references (defect 084). `retained(h, "X509_free")` adds a
 * reference to a live handle or begins a life on one the set does not hold.
 *
 * Since ABI 25 (panel 177's items 1 and 2, defects 077 and 088) a handle whose
 * life ended is DEAD in two places at once. `ended` answers whether the life
 * ended, that is the count reached zero and the entry left the set, and the emitted
 * C then overwrites the binding, field or element the argument was read from
 * with `hero_handle_dead()`, an address at the start of 64 KiB mapped with no
 * access, so a read or write through it faults instead of landing in freed
 * memory, and the fault handlers name it (route P). The
 * set also REMEMBERS the address itself until C hands it out again (route T):
 * `acquired`, `retained` on an address the set did not hold, and `lent`, a
 * `borrows` result or cell, or a handle C passes to a callback, clear the
 * mark. `alive` is asked at every crossing of a handle into C, an argument or
 * a callback's result, with `where` naming the crossing for the message: the
 * dead value and a remembered address both abort before C runs. `eq` is what
 * `==` on two handles calls, since a dead value no longer holds its address
 * and may not be compared. `parts/alloc.c` states the dead set's bound.
 *
 * Since ABI 26 (defect 098) an end names the LIFE it was announced for, because
 * an address is not an identity: C can release one inside a call and hand it
 * out again, to another thread or to a callback, before the call returns.
 * `ending` and `transferring` answer the life's number, the emitted C keeps it
 * in the call's own block, and `ended(h, life)` and `kept(h, life)` hand it
 * back, so an end lands on the life it belongs to and never on the one that
 * replaced it. `retained` is told whether its call also ends a handle, since
 * only then can an end in flight on that address be the same call's. */
void hero_handle_acquired(const void *handle, const char *releasers);
uint64_t hero_handle_ending(const void *handle, const char *by, const char *pays);
uint64_t hero_handle_transferring(const void *handle, const char *into);
int hero_handle_ended(const void *handle, uint64_t life);
void hero_handle_kept(const void *handle, uint64_t life);
void hero_handle_retained(const void *handle, const char *releasers, int ends_here);
void hero_handle_lent(const void *handle);
void hero_handle_alive(const void *handle, const char *where);
void *hero_handle_dead(void);
bool hero_handle_eq(const void *a, const void *b);

/* THE MISSING PRIMITIVE (panel 021). §4.19's ladder step 3 is "open a database,
 * run a query, READ A RESULT, close". sqlite3_column_text hands back a borrowed
 * pointer SQLite invalidates on the next step(); every C library that returns a
 * string does the same. Landing one in a Heroes str slot requires an owning
 * COPY, and the emitter must never fabricate a HeroStr from a raw C pointer:
 * decref would compute a header from foreign memory. */
/* Is this byte range well-formed UTF-8?
 *
 * **Exported so a binding can branch instead of dying.** `hero_str_from_bytes`
 * aborts on ill-formed input, which is right for the *program's* own bytes and
 * wrong for the *environment's*: a Latin-1 `PATH`, a PNG, a SQLite TEXT column
 * another program wrote. Without this, a binding author's only alternatives were
 * to let it abort or to copy the validator — two validators that can silently
 * disagree (ffi-pragmatist, panel 035 item 4). One entry point, single-sourced.
 *
 * Adding a *function* to this ABI is self-guarding: an old runtime is an
 * undefined symbol at link. Adding a struct field is not, which is panel 027's
 * own asymmetry. */
bool hero_utf8_valid(const char *p, int64_t len);

HeroStr hero_str_from_bytes(const char *p, int64_t len);
HeroStr hero_str_repeat(HeroStr s, uint64_t n); /* n copies, one allocation */
HeroStr hero_str_from_cstr(const char *p); /* strlen, then from_bytes */

/* `hero_os.h`'s `hero_str_try_from_cstr`, the conversion with a status instead of
   a grave (panel 089), for a run whose end the caller states: to its first zero,
   or whole, its status one of the three codes `hero_os.h` writes beside it. A C
   `char[N]` field is not a `cstr` and need not be terminated (panel 162). */
HeroStr hero_str_try_from_bytes(const char *p, int64_t cap, int64_t *status);
/* The same over a `[u8]` this language owns; declared after HeroArrayHeader,
   below, because it names it (panel 162). */
/* The same guard on the outbound side: a `cstr` handed to a C function, which is
   the path `hero_str_from_cstr` never sees (panel 053, CLAUDE.md §12). */
const char *hero_cstr_nonnull(const char *p);

/* The program's own spellings of the names a walk of its stack finds, handed by
 * its `main` before any thread exists (panel 230's R1, kind 3; `parts/stack.c`). */
void hero_stack_spell(const char *text);

/* THE SHIM IS COMPILED AS WRITTEN (defect 2253, 2026-10-29). Every root unit
 * ends with an `int main` that calls `hero_args_set`, which installs the stack
 * guard (`parts/stack.c`), and then the program's `main` or one test
 * (`compiler/emit/c_main.hero`). At `-O2` clang made the program's `main` part
 * of it, so a frame larger than the stack was the shim's own, probed by its
 * prologue before the guard existed: a program holding a record of 128 MiB in
 * `main` died at 139 with nothing said, where `-O0` said `stack exhausted in
 * <module>.main`. Nothing is inlined into a function marked `optnone`, so every
 * call the shim makes stays a call and the program's first frame is its own
 * function's, entered under the guard (read in clang 21's `-O2` assembly for
 * the four legs' targets, sanitised and not, the same day; without this line
 * Darwin's `main` called `___chkstk_darwin` itself). The shim does nothing
 * worth optimising. Its definition is the program's, and this declaration is
 * what clang holds it to; a program an older compiler wrote defines `main` the
 * same way, so no ABI stamp moves. The attributes are spelled as C reserves
 * them, so no group's header can define either as a macro
 * (`emit/macro_guard.hero`'s list leaves such words out), and `main`, written
 * here, is a name of the runtime's own that no group binds
 * (`cli/runtime_bound.hero`; no tracked program bound it that day). */
int main(int argc, char **argv) __attribute__((__optnone__, __noinline__));

/* -- f64 (proposal point 4) ------------------------------------------------ */
float hero_int_to_f32(int64_t v);
float hero_f64_to_f32(double v);
double hero_f32_to_f64(float v);
void hero_print_f32(float v);
HeroStr hero_f32_to_str(float v);
void hero_print_f64(double v);
HeroStr hero_f64_to_str(double v);
HeroStr hero_int_to_str(int64_t v);
HeroStr hero_uint_to_str(uint64_t v);
HeroStr hero_bool_to_str(bool v);
HeroStr hero_str_identity(HeroStr s);

/* `to_i64` truncates toward zero; out of range or NaN ABORTS, because
 * `(int64_t)v` past int64's range is C11 6.3.1.4p1 undefined behaviour and
 * arm64's `fcvtzs` saturates rather than trapping. `to_f64` cannot fail, and is
 * lossy above 2^53 — defined, silent, and Part 8's to record. */
int64_t hero_f64_to_int(double v);
bool hero_f64_fits_int(double v);
double hero_int_to_f64(int64_t v);

/* `%` of two floats: C's `fmod`, exact, computed by the runtime so a unit
 * calls no maths library (`parts/f64.c`; defect d-lane-macro-members4-2).
 * Added beside the declarations above and changing none of them, so
 * `HERO_RUNTIME_ABI` stands: a runtime without it is a compile error at the
 * first unit that takes a float's `%`. Its parameters are unnamed: every word
 * this header writes is one of the guard's list (`emit/macro_guard.hero`). */
double hero_f64_rem(double, double);

/* -- the failure side of `T?` (design.md §4.6) -------------------------------
 *
 * `fail(code, msg)`, and the two fields the spec names: a stable snake_case code
 * and a human message. Declared here rather than generated because it is the one
 * record every `T?` in every program contains, and because §4.6 fixes its shape —
 * there is no declaration in the source for the compiler to generate it from.
 *
 * Two `HeroStr` is 32 bytes, which is what makes a `T?` 40 bytes while `T` fits in
 * 32 (measured; panel 023 corrected the earlier "40 for every T" — `sizeof(Big?)`
 * is 48 for a 40-byte record, because past 32 the payload wins). */

typedef struct HeroFailure {
    union { HeroStr hero_code; HeroStr code; };
    union { HeroStr hero_msg; HeroStr msg; };
} HeroFailure;
/* **Each member has two names, the program's C writing the first** (defect
 * d-lane-macro-members2-1, 2026-11-25). A failure is a record the program
 * reads, `e.code` written `.code` in the unit's C, after its groups: a group's
 * header that defines `code` and a program that binds it made every program
 * reading or building a failure an internal error at exit 2. So the unit
 * writes `hero_code` and `hero_msg`, the runtime's own form, and builds one by
 * those names (`{.hero_code = ..., .hero_msg = ...}`). `code` and `msg`, the
 * same bytes, stand for the seed's C, emitted before this and compiled with
 * this header, and the runtime's own C, which no group's header reaches; they
 * go once the seed is emitted by a compiler that writes the first names. A
 * failure is built by name, never in order: two names make each member a
 * union, and `-Wall` asks braces of an initialiser in order. */

void hero_failure_retain(const HeroFailure *v);
void hero_failure_release(HeroFailure *v);
bool hero_failure_eq(const HeroFailure *a, const HeroFailure *b);
uint64_t hero_failure_hash(const void *elem);

/* The failure `m[k]` produces when the key is absent (spec § 10 Strings, arrays, maps: code
 * `missing_key`). Both strings are static blocks, so a lookup that misses
 * allocates nothing — which matters because a miss is the common case in a
 * `.default(v)` chain. */
HeroFailure hero_failure_missing_key(void);
HeroFailure hero_failure_does_not_fit(void);
/* Invalid UTF-8 from C, the same `not_text` `read_file` answers (panel 162). */
HeroFailure hero_failure_not_text(void);

/* WHERE A STOP HAPPENED (panel 230's R1; `parts/place.c`). Each entry point writes
 * its stop's line and the place beneath it:
 * `  at <file>:<line>:<column>, in <function>`. The four are literals the emitter
 * writes on the failing branch alone, in this order: the file as the program's
 * modules name it, the function as a caller names it, the line and the column,
 * and they are unnamed here, so no word of these prototypes reaches the guard.
 * They were added beside the old names, never in their place (design.md §4.20),
 * and the eight old `hero_panic_*` names without a place left with task 2237
 * (2026-10-29), `HERO_RUNTIME_ABI` 32: no seed called one since panel 230's
 * refresh, and a name kept for an older program is what the author's rule before
 * 1.0.0 refuses (panel 232's R8). */
_Noreturn void hero_panic_at(const char *msg, const char *, const char *, int64_t, int64_t);

/* WHERE A CHECK THE RUNTIME MAKES STANDS IN THE PROGRAM (panel 230's R1, kind 2).
 * One record per site, `static const` in the program's C, its address handed to
 * the entry point on every call and read only where the check fails, so the path
 * that does not abort pays one pointer argument. The four as `hero_panic_at`'s:
 * the file as the program's modules name it, the function as a caller names it,
 * the line and the column. Each `_at` below writes its stop's words with the place
 * beneath. */
typedef struct {
    const char *path;
    const char *name;
    int64_t line;
    int64_t column;
} HeroPlace;

/* THE RETURN FROM C INTO THE PROGRAM (panel 264's R3; `parts/sigguard.c`):
 * after every call of an `extern` function the emitted C reads
 * `hero_c_watched`, and where it is not 0 calls `hero_c_returned` with the
 * call's place and the C function's name, which stops the program where a
 * signal handler of C's on this thread stands (left by a jump that may bring
 * it back, switched away from, or not seen to end), before the program's next
 * line runs. Its parameters are unnamed here, as every word this header
 * writes is one the guard saves (`compiler/emit/guarded_names.hero`). */
extern _Atomic int hero_c_watched;
void hero_c_returned(const HeroPlace *, const char *);

/* THE PROGRAM'S LAST CALL INTO A PACKAGE, ON THIS THREAD (panel 271's R2,
 * route (T)). The C of the program's own modules saves it, points it at the
 * call's record, makes the call and puts the saved one back, around every call
 * of a package's function, every call through a function value and every call
 * of a library function handed one (`compiler/emit/entered.hero`); a life a
 * mark or a door begins keeps the pointer (`parts/alloc.c`), and the gate at
 * exit names that call beneath the line inside the package. The record is
 * always `static const` in the program's C, so the pointer outlives the call.
 * NULL where no such call stands open; a thread `spawn` starts begins with its
 * spawner's (`parts/spawn.c`). */

/* THE TWO WORDS THE PROGRAM'S C READS OF ITS THREAD, `hero_entered` and
 * `hero_cb_current`, ARE ASKED FOR ANEW EACH TIME, never by the name of a
 * thread-local (defect 3527). Clang takes a thread-local's address once in a
 * function and keeps it over every call, and C may suspend the frames of a call
 * the program made and resume them on another thread: the program went on with
 * the first thread's words, asked of a callback running there whether it was
 * inside one, and opened a door no callback stood behind. So the thread is asked
 * by an `__volatile__` instruction, which clang neither keeps over a call nor
 * merges with the next (a plain one it does).
 *
 * On Linux and Windows the word is a thread-local still, its address worked out
 * from the thread's own by the instructions clang writes for one in the image
 * that is run. ON DARWIN IT IS THE SLOT OF A THREAD KEY (`parts/own.c`): the
 * system gives a thread's thread-locals back while C's destructors still call
 * back on it, where a slot is part of its own record of the thread and stands
 * until the last instruction, whoever started the thread. It is reached as
 * `pthread_getspecific` reaches one, with no call; until the keys are made, at
 * the program's first line, C's constructors find a thread-local, by a call. */
#if defined(__APPLE__)
extern __UINTPTR_TYPE__ hero_cb_current_key; /* 0 until it is made: slot 0 holds the thread itself */
extern __UINTPTR_TYPE__ hero_entered_key;
__attribute__((__cold__)) void **hero_cb_current_early(void);
__attribute__((__cold__)) void **hero_entered_early(void);
#define HERO_OWN_SLOTS                                                                             \
    (__extension__({                                                                               \
        void **hero_slots;                                                                         \
        __asm__ __volatile__("mrs %0, TPIDRRO_EL0\n\tand %0, %0, #-8" : "=r"(hero_slots));         \
        hero_slots;                                                                                \
    }))
#define HERO_OWN_WORD(type, key, from)                                                             \
    (*(type *)(void *)(__extension__({                                                             \
        __UINTPTR_TYPE__ hero_slot = __atomic_load_n(&key, __ATOMIC_RELAXED);                      \
        void **hero_from = __builtin_expect(hero_slot != 0, 1) ? HERO_OWN_SLOTS : from();          \
        &hero_from[hero_slot];                                                                     \
    })))
#define hero_cb_current HERO_OWN_WORD(void *, hero_cb_current_key, hero_cb_current_early)
#define hero_entered HERO_OWN_WORD(const HeroPlace *, hero_entered_key, hero_entered_early)
#elif defined(__linux__) && defined(__aarch64__)
#define HERO_OWN_WORD(type, word)                                                                  \
    (*(type *)(__extension__({                                                                     \
        void *hero_from;                                                                           \
        __asm__ __volatile__("mrs %0, tpidr_el0\n\tadd %0, %0, :tprel_hi12:" #word                 \
                             "\n\tadd %0, %0, :tprel_lo12_nc:" #word                               \
                             : "=r"(hero_from));                                                   \
        hero_from;                                                                                 \
    })))
#elif defined(__linux__) && defined(__x86_64__)
#define HERO_OWN_WORD(type, word)                                                                  \
    (*(type *)(__extension__({                                                                     \
        void *hero_from;                                                                           \
        __asm__ __volatile__("movq %%fs:0, %0\n\tleaq " #word "@tpoff(%0), %0"                     \
                             : "=r"(hero_from));                                                   \
        hero_from;                                                                                 \
    })))
#elif defined(_WIN32) && defined(__x86_64__)
#define HERO_OWN_WORD(type, word)                                                                  \
    (*(type *)(__extension__({                                                                     \
        void *hero_from, *hero_slots;                                                              \
        __asm__ __volatile__("movl _tls_index(%%rip), %k0\n\tmovq %%gs:0x58, %1\n\t"              \
                             "movq (%1,%0,8), %0\n\tleaq " #word "@SECREL32(%0), %0"              \
                             : "=&r"(hero_from), "=&r"(hero_slots));                               \
        hero_from;                                                                                 \
    })))
#endif
#if !defined(HERO_OWN_WORD)
extern _Thread_local void *hero_cb_current;
extern _Thread_local const HeroPlace *hero_entered;
#elif !defined(__APPLE__)
extern _Thread_local void *hero_cb_current_word;
extern _Thread_local const HeroPlace *hero_entered_word;
#define hero_cb_current HERO_OWN_WORD(void *, hero_cb_current_word)
#define hero_entered HERO_OWN_WORD(const HeroPlace *, hero_entered_word)
#endif

/* A RUNTIME STRUCT'S MEMBERS ARE REACHED BY THE PROGRAM'S C THROUGH THEIR
 * OFFSETS, NEVER BY NAME (defect d-lane-macro-members2-1, 2026-11-25). A
 * member's name is a word a group's header may define, and a name the program
 * binds keeps its header's meaning after the groups
 * (compiler/emit/macro_guard.hero), so `#define arg 5` bound as a constant made
 * the unit's `&hero_head->arg` an internal error at exit 2, and so did
 * `answer`, `body`, `run`, `code`, `msg`, `copy`, `eq`, `hash`, `size` and
 * `elem`. So each member the unit reaches has its offset here, an enumeration
 * constant C computes where this header is read, before any group's header,
 * and a macro of the runtime's own form that reads the member at that offset
 * as the type its `_Static_assert` holds it to: the macro writes no member's
 * name, only names of the runtime's and names C reserves, and costs what the
 * member's read did. Not functions: an inlined body in this header is what
 * Part 7.13's narrow refcount boundary keeps out of it (`runtime` suite), and a
 * call not inlined would cost every element read. The members keep their
 * names: the seed's C, written before this, reads them directly. A place's
 * below; a descriptor's, an array's and a thread box's after their types. */
enum {
    HERO_PLACE_PATH_AT = __builtin_offsetof(HeroPlace, path),
    HERO_PLACE_NAME_AT = __builtin_offsetof(HeroPlace, name),
    HERO_PLACE_LINE_AT = __builtin_offsetof(HeroPlace, line),
    HERO_PLACE_COLUMN_AT = __builtin_offsetof(HeroPlace, column)
};
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroPlace *)0)->path), const char *), "HERO_PLACE_PATH reads a const char *");
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroPlace *)0)->name), const char *), "HERO_PLACE_NAME reads a const char *");
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroPlace *)0)->line), __INT64_TYPE__), "HERO_PLACE_LINE reads an int64_t");
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroPlace *)0)->column), __INT64_TYPE__), "HERO_PLACE_COLUMN reads an int64_t");
#define HERO_PLACE_PATH(place) (*(const char *const *)((const char *)(place) + HERO_PLACE_PATH_AT))
#define HERO_PLACE_NAME(place) (*(const char *const *)((const char *)(place) + HERO_PLACE_NAME_AT))
#define HERO_PLACE_LINE(place) (*(const __INT64_TYPE__ *)((const char *)(place) + HERO_PLACE_LINE_AT))
#define HERO_PLACE_COLUMN(place) (*(const __INT64_TYPE__ *)((const char *)(place) + HERO_PLACE_COLUMN_AT))
_Noreturn void hero_panic_overflow_at(const char *, const char *, int64_t, int64_t);
_Noreturn void hero_panic_byte_at(HeroStr s, int64_t index, const char *, const char *, int64_t, int64_t);
/* `.must()` on an error (§4.6). Takes the failure, because the useful half of the
 * message is the `code` and `msg` the author wrote — a panic saying only that a
 * `.must()` failed tells the reader the one thing they already know. */
_Noreturn void hero_panic_must_at(HeroFailure f, const char *, const char *, int64_t, int64_t);
/* A stop the Heroes library's own Heroes makes with a `.must()` on a failure it
 * builds, `exit` with a status outside 0 to 255 and `args()` with an argument
 * that is not text: the failure's message alone, at the program's call
 * (defect 2260), never a `.must()` no file of the program's holds. */
_Noreturn void hero_panic_library_at(HeroFailure f, const char *, const char *, int64_t, int64_t);
/* `assert` (§4.18). Two entry points because C has no optional arguments and the
 * spec asks for both the source expression AND both sides — the second is what a
 * bare "assert failed" loses. The emitter renders each side through the same
 * `to_str` entry points `print` uses, and falls back to the text-only form where
 * a side has no rendering (a record, an array). */
_Noreturn void hero_panic_assert_at(HeroStr text, const char *, const char *, int64_t, int64_t);
_Noreturn void hero_panic_assert_sides_at(HeroStr text, HeroStr left, HeroStr right, const char *, const char *,
                                          int64_t, int64_t);
/* The same where the two sides are `str` values, handed over as they are: the
 * report writes each quoted, in the specification's escapes, so a side's line
 * feed can never pass for a line of the report (panel 230's R3, defect 2225).
 * `hero_panic_assert_sides_at` keeps its shape for every side `print` renders. */
_Noreturn void hero_panic_assert_str_sides_at(HeroStr text, HeroStr left, HeroStr right, const char *,
                                              const char *, int64_t, int64_t);
/* A `match` built with `--permissive` that reached a case no arm names (panel 226):
 * the case's index and the variant's cases joined by `,`, or the value as `print`
 * renders it, a `str` written quoted as a side is (panel 230's R3, defect 2226).
 * The parameters are named with words the guard already keeps, so a group's macro
 * named `tag` reaches no prototype here and no program's guard grows. */
_Noreturn void hero_panic_unmatched_case_at(int64_t index, HeroStr text, const char *, const char *, int64_t,
                                            int64_t);
_Noreturn void hero_panic_unmatched_value_at(HeroStr text, const char *, const char *, int64_t, int64_t);
_Noreturn void hero_panic_unmatched_str_at(HeroStr text, const char *, const char *, int64_t, int64_t);
HeroStr hero_str_slice_at(HeroStr s, int64_t from, int64_t to, const HeroPlace *where);
HeroStr hero_str_repeat_at(HeroStr s, uint64_t n, const HeroPlace *where);
void hero_held_release_at(const char **slot, const HeroPlace *where);
const char *hero_str_lend_at(HeroStr s, const HeroPlace *where);
const char *hero_str_held_at(HeroStr s, const HeroPlace *where);
const char *hero_cstr_nonnull_at(const char *p, const HeroPlace *where);
/* A handle crossing into C, given back or handed on, at the call's place: the
 * record last, unnamed, `where` being the crossing's own words. */
void hero_handle_alive_at(const void *handle, const char *where, const HeroPlace *);
/* `==` on two handles at its place (defect 2258), and the place an `==` of
 * values holding a handle hands for the comparison's length, NULL taking it
 * back: their generated comparison reaches `hero_handle_eq` with none. */
bool hero_handle_eq_at(const void *, const void *, const HeroPlace *);
void hero_handle_eq_from(const HeroPlace *);
uint64_t hero_handle_ending_at(const void *handle, const char *by, const char *pays, const HeroPlace *);
uint64_t hero_handle_transferring_at(const void *handle, const char *into, const HeroPlace *);
/* A life a mark begins keeps the call's place, which the gate at exit names
 * when nothing ended it (M-panic-location step 9). */
void hero_handle_acquired_at(const void *handle, const char *releasers, const HeroPlace *);
void hero_handle_retained_at(const void *handle, const char *releasers, int ends_here, const HeroPlace *);

/* -- an `assert`'s two sides (panel 230's R2, `parts/show.c`) -----------------
 *
 * A failed comparison shows both sides as the specification writes the values,
 * in the lldb formatter's notation and within its bounds. `HeroShow` is a side's
 * text so far, its shape the runtime's own; a `HeroShowFn` writes the value at
 * the address it is handed, the one shape of every renderer, the runtime's below
 * and the ones the emitter writes per type an `assert` compares
 * (`emit/sides.hero`). A renderer writes a value inside another through
 * `hero_show_child`, between `hero_show_open` and `hero_show_close`, which is
 * where the bounds are counted. `hero_show_array` and `hero_show_map` take the
 * address of the slot and the renderers of what it holds; `hero_show_fixed` the
 * first element, the count, the size and the element's renderer. The entry point
 * takes the type's renderer and the two addresses, writes the head line and the
 * place before anything allocates, then the sides; its `int` asks for the line
 * an `==` whose sides are written alike owes. Every parameter is unnamed, so no
 * word of these prototypes reaches the guard but the names themselves. */
typedef struct HeroShow HeroShow;
typedef void (*HeroShowFn)(HeroShow *, const void *);
void hero_show_text(HeroShow *, const char *);
void hero_show_open(HeroShow *);
void hero_show_close(HeroShow *);
void hero_show_child(HeroShow *, HeroShowFn, const void *);
void hero_show_i8(HeroShow *, const void *);
void hero_show_i16(HeroShow *, const void *);
void hero_show_i32(HeroShow *, const void *);
void hero_show_i64(HeroShow *, const void *);
void hero_show_u8(HeroShow *, const void *);
void hero_show_u16(HeroShow *, const void *);
void hero_show_u32(HeroShow *, const void *);
void hero_show_u64(HeroShow *, const void *);
void hero_show_f32(HeroShow *, const void *);
void hero_show_f64(HeroShow *, const void *);
void hero_show_bool(HeroShow *, const void *);
void hero_show_str(HeroShow *, const void *);
void hero_show_pointer(HeroShow *, const void *);
void hero_show_unit(HeroShow *, const void *);
void hero_show_failure(HeroShow *, const void *);
void hero_show_array(HeroShow *, const void *, HeroShowFn);
void hero_show_map(HeroShow *, const void *, HeroShowFn, HeroShowFn);
void hero_show_fixed(HeroShow *, const void *, int64_t, size_t, HeroShowFn);
_Noreturn void hero_panic_assert_shown_at(HeroStr, HeroShowFn, const void *, const void *, int, const char *,
                                          const char *, int64_t, int64_t);

/* -- the descriptor ABI (design.md §4.20, panels 021, 022) -------------------
 *
 * C has no copy constructors, no destructors and no generic comparison, while
 * §4.3 demands structural `==` recursively and §4.10 demands value-semantics
 * copies and drops. So the COMPILER generates them, one small set per reachable
 * type, and the runtime works through a descriptor. The alternative — a
 * type-erased void* runtime that inspects values itself — would void the
 * property this whole backend rests on, that clang type-checks every call.
 *
 * `copy` is SHALLOW plus incref, not deep (panel 022): copy-on-write is what
 * makes a deep copy unnecessary, because sharing is unobservable until somebody
 * mutates and the mutation primitives unshare. Deep copying here would pay for
 * every binding what only a mutation costs.
 *
 * `hash` is generated for EVERY type and is never null, even where no map uses
 * it. A call through a null one is `SEGV on unknown address 0x0, pc 0x0` — no
 * type name, no source line — and Go's cheaper rule (emit it only for map-key
 * types) reintroduces exactly that (panel 022).
 *
 * `eq` and `hash` walk FIELDS, never bytes. `record Flag { n: i64, on: bool }`
 * carries 7 padding bytes, so two `==`-equal records hash differently under
 * memcmp with no warning, no error and no sanitiser report. */

typedef struct HeroDesc HeroDesc;
struct HeroDesc {
    size_t size;                              /* one element, in bytes        */
    void (*copy)(void *dst, const void *src); /* shallow + incref            */
    void (*drop)(void *elem);                 /* release what it owns        */
    bool (*eq)(const void *a, const void *b); /* structural equality (§4.3)  */
    uint64_t (*hash)(const void *elem);       /* never null                  */
};

/* A descriptor's members, for the program's C (`HERO_PLACE_PATH`, above). */
enum {
    HERO_DESC_SIZE_AT = __builtin_offsetof(HeroDesc, size),
    HERO_DESC_COPY_AT = __builtin_offsetof(HeroDesc, copy),
    HERO_DESC_EQ_AT = __builtin_offsetof(HeroDesc, eq),
    HERO_DESC_HASH_AT = __builtin_offsetof(HeroDesc, hash)
};
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroDesc *)0)->size), __SIZE_TYPE__), "HERO_ARRAY_ELEM_SIZE reads a size_t");
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroDesc *)0)->copy), void (*)(void *, const void *)), "HERO_DESC_COPY reads the copy");
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroDesc *)0)->eq), _Bool (*)(const void *, const void *)), "HERO_DESC_EQ reads the eq");
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroDesc *)0)->hash), __UINT64_TYPE__ (*)(const void *)), "HERO_DESC_HASH reads the hash");
#define HERO_DESC_COPY(desc) (*(void (*const *)(void *, const void *))((const char *)(desc) + HERO_DESC_COPY_AT))
#define HERO_DESC_EQ(desc) (*(_Bool (*const *)(const void *, const void *))((const char *)(desc) + HERO_DESC_EQ_AT))
#define HERO_DESC_HASH(desc) (*(__UINT64_TYPE__ (*const *)(const void *))((const char *)(desc) + HERO_DESC_HASH_AT))

/* The `drop` of an element that owns nothing, and the ONE every such descriptor
 * names, the scalars' in `parts/desc.c` and a generated record's or variant's
 * that holds nothing counted (`emit/descriptors.hero`): a container whose
 * elements are dropped by it is let go with no walk (defect 3521,
 * `parts/array.c`), which a function of the program's own doing the same
 * nothing would hide. It may be called, and does nothing. Added beside the
 * declarations above and changing none of them, so `HERO_RUNTIME_ABI` stands. */
void hero_drop_nothing(void *elem);

/* The scalars and `str`, so the compiler never writes a descriptor for a type it
 * did not declare. `str`'s copy increfs; a scalar's is a plain assignment. */
extern const HeroDesc hero_desc_int;
/* The other seven widths. Separate descriptors, never aliases of the one above:
 * each carries its own `size`, and `sort.c` picks a comparison by pointer
 * identity (M-sized-integers, panel 042). */
extern const HeroDesc hero_desc_i8;
extern const HeroDesc hero_desc_i16;
extern const HeroDesc hero_desc_i32;
extern const HeroDesc hero_desc_u8;
extern const HeroDesc hero_desc_u16;
extern const HeroDesc hero_desc_u32;
extern const HeroDesc hero_desc_u64;
extern const HeroDesc hero_desc_f32;
extern const HeroDesc hero_desc_f64;
extern const HeroDesc hero_desc_bool;
extern const HeroDesc hero_desc_str;

/* And ONE for every `[T]`, whatever T is: copy/drop/eq on an array value work
 * through the header's own `elem`, so the descriptor of an array needs to know
 * nothing about what the array holds. `[[i64]]` and `[[str]]` share this. */
extern const HeroDesc hero_desc_array;
extern const HeroDesc hero_desc_failure;

/* And ONE for every function type: a Heroes function value is a bare C function
 * pointer (no closures in v1), so copy is an assignment, drop is nothing, and
 * equality is pointer identity. Shared for the same reason the array's is. */
extern const HeroDesc hero_desc_func;

/* -- the array: `[T]` (design.md §4.20, spike 04) ---------------------------
 *
 * A pointer to a heap header followed by the elements IN-LINE. The array is
 * Heroes' only indirection (§4.10), which is what gives a recursive type a
 * finite size — and being one pointer wide is why an array field imposes no
 * ordering constraint on C.
 *
 * NULL is the one non-value, exactly as for `str`: a zero-initialised slot the
 * exit sweep can release unconditionally. Every entry point rejects it loudly
 * rather than treating it as empty. */

typedef struct HeroArrayHeader {
    HeroRefcount refcount;
    int64_t len;
    int64_t cap;
    const HeroDesc *elem;
    /* elements follow in-line: cap * elem->size bytes */
} HeroArrayHeader;

/* One element's size in bytes, for the program's C (`HERO_PLACE_PATH`): the
 * array's descriptor, then its size. */
enum { HERO_ARRAY_ELEM_AT = __builtin_offsetof(HeroArrayHeader, elem) };
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroArrayHeader *)0)->elem), const HeroDesc *), "HERO_ARRAY_ELEM_SIZE reads the descriptor");
#define HERO_ARRAY_ELEM_SIZE(array) \
    (*(const __SIZE_TYPE__ *)((const char *)*(const HeroDesc *const *)((const char *)(array) + HERO_ARRAY_ELEM_AT) + HERO_DESC_SIZE_AT))

HeroArrayHeader *hero_array_new(const HeroDesc *elem, int64_t cap);
void hero_array_incref(HeroArrayHeader *a);
void hero_array_decref(HeroArrayHeader *a); /* no-op on NULL */
void hero_array_release_at(HeroArrayHeader *const *slot); /* defect 470 */
int64_t hero_array_len(const HeroArrayHeader *a);

/* A CONSTANT'S ARRAY IS A STATIC BLOCK, laid out by clang the way
 * `HERO_STR_STATIC` lays out a literal, and its count is -1 (panel 195, defect
 * 382): a read of a constant is the block's address and builds nothing.
 * `hero_array_incref` and `hero_array_decref` return on that count before they
 * write, and every write to an array copies a block whose count is not 1 first
 * (`parts/cow.c`), so nothing writes it: it is `const`, and a write that got
 * past them would fault rather than change what a constant holds. The elements
 * follow the header because that is where `hero_array_at` reads them, and the
 * assert says so. Declared HERE, under the ABI stamp, for `hero_thread_guard`'s
 * reason: emitted C that hands the runtime such a block needs a runtime that
 * skips it, and a header without these is a compile error, not a fault at the
 * first release. An empty constant takes the header alone, since C11 has no
 * array of no elements. */
#define HERO_ARRAY_STATIC(name, type, elem, n, ...)                          \
    static const struct {                                                    \
        HeroArrayHeader hero_header;                                         \
        type hero_body[n];                                                   \
    } name = {{-1, n, n, elem}, {__VA_ARGS__}};                              \
    _Static_assert(__builtin_offsetof(__typeof__(name), hero_body) ==        \
                       sizeof(HeroArrayHeader),                              \
                   "a constant's elements must follow its header")
#define HERO_ARRAY_STATIC_EMPTY(name, elem) \
    static const struct {                   \
        HeroArrayHeader hero_header;        \
    } name = {{-1, 0, 0, elem}}
#define HERO_ARRAY_LIT(name) ((HeroArrayHeader *)&(name).hero_header)

/* WHETHER A CONSTANT IS ITS STATIC BLOCK, or is built at every read (panel
 * 195's R2): 1, and 0 under AddressSanitizer, which is what `--sanitize` turns
 * on. The emitter writes both routes of such a constant, the block under
 * `#if HERO_STATIC_CONSTANTS` and the function that builds it under its
 * `#else`, so the C is the same whatever the build and the choice is the
 * compiler's own. What the switch buys is the block's one cost: no count moves
 * on it, so a release too many of a constant's value is silent on it, and so
 * is one missing; on a block built at the read ASan names the first,
 * `heap-use-after-free`, and `hero_runtime_check_leaks` the second, so in the
 * build that hunts memory errors nothing the block makes silent stays silent,
 * and a plain build pays nothing. Asked of the compiler as `parts/stack.c` asks
 * it, clang's spelling and GCC's, and fixed HERE as a value, before any header
 * a program's group names is read. */
#if defined(__has_feature)
#  if __has_feature(address_sanitizer)
#    define HERO_STATIC_CONSTANTS 0
#  endif
#endif
#if defined(__SANITIZE_ADDRESS__) && !defined(HERO_STATIC_CONSTANTS)
#  define HERO_STATIC_CONSTANTS 0
#endif
#if !defined(HERO_STATIC_CONSTANTS)
#  define HERO_STATIC_CONSTANTS 1
#endif

/* Read one element. Aborts out of range (spec § 10 Strings, arrays, maps) — never reads
 * arbitrary memory, which is the guarantee §4.9 states. */
const void *hero_array_at(const HeroArrayHeader *a, int64_t index);

/* The same abort with the place the program read or wrote the element at, from
 * the failing branch the emitter writes (panel 230's R1, `parts/place.c`; the
 * four unnamed parameters as `hero_panic_at`'s above). */
_Noreturn void hero_panic_index_at(const HeroArrayHeader *a, int64_t index, const char *, const char *, int64_t,
                                   int64_t);
HeroArrayHeader *hero_array_slice_at(const HeroArrayHeader *a, int64_t from, int64_t to, const HeroPlace *where);
HeroArrayHeader *hero_array_sort_at(const HeroArrayHeader *a, const HeroPlace *where);
/* An element's place over a base that holds a call, where the program's C reads
 * it inside an expression, which can declare no record: the four as
 * `hero_panic_at`'s, unnamed for the same reason. */
void *hero_array_at_mut_at(HeroArrayHeader *a, int64_t index, const char *, const char *, int64_t, int64_t);

HeroStr hero_str_try_from_array(const HeroArrayHeader *a, int64_t *status);

/* `push(xs, v)` — a NEW array, always, and the copy is not an oversight.
 *
 * `xs = [1, 2, 3]` then `push(xs, 4)` leaves `xs` observable, and its slot holds
 * one reference — so a refcount of 1 means "only the slot has it", and appending
 * in place would change what that slot sees. Value semantics has no reading in
 * which the argument can be mutated. The bill is §4.10's declared one: building
 * an array by successive push is O(n^2), the same shape as `s + t`, and
 * performance is a non-goal (Part 2). */
HeroArrayHeader *hero_array_push(const HeroArrayHeader *a, const void *elem);

/* Structural equality, element by element through the descriptor. */
bool hero_array_eq(const HeroArrayHeader *a, const HeroArrayHeader *b);

/* `slice(xs, from:, to:)` — a NEW array, elements copied through the descriptor.
 * ABORTS out of range, with the same three-part test as `hero_str_slice`: a
 * clamping slice hands a shorter array to whatever comes next, and when that is
 * a length passed to C the mismatch is silent (panel 027 R3). */
HeroArrayHeader *hero_array_slice(const HeroArrayHeader *a, int64_t from, int64_t to);

/* `sort(xs)` — a NEW array, STABLE, ascending.
 *
 * Works on every element type with an order — every integer width, both
 * floats, `str` and `bool`, twelve in all; `hero_cmp_for` in `runtime.c` is the
 * census, and this line named three of them until 2026-09-16 (defect 051);
 * the comparison lives inside `runtime.c` and is NOT part of this contract,
 * because panel 027 vetoed putting a `cmp` in `HeroDesc`: C11 6.7.9p21
 * zero-fills a short initialiser list, so every descriptor that forgot the field
 * would carry a NULL and SEGV with no type name — panel 022's null-`hash`
 * argument, one field over. A `sort` on any other element type is refused by the
 * emitter's gate, so reaching here with one is a compiler bug and says so.
 *
 * NOT `qsort`: `qsort` is unstable and platform-dependent, and the M-selfhost-fixpoint fixpoint
 * compares generated C byte for byte. NaN in an `[f64]` aborts rather than being
 * given an invented place. */
HeroArrayHeader *hero_array_sort(const HeroArrayHeader *a);

/* `chars(s) -> [str]` — one `str` per character, TOTAL over every byte string: a
 * byte that starts no well-formed UTF-8 sequence becomes a one-byte `str`. The
 * law that buys, and the reason it is not an abort:
 *     join(chars(s), "") == s   for every s.
 * Well-formedness is enforced at `hero_str_slice`, the one operation that can
 * break it — not here, which is only where the symptom would show. */
HeroArrayHeader *hero_str_chars(HeroStr s);

/* `join(parts, sep)` — one allocation, design.md:1318's answer to O(n^2)
 * concatenation. `parts` must hold `str`; anything else is a compiler bug. */
HeroStr hero_str_join(const HeroArrayHeader *parts, HeroStr sep);

/* -- copy-on-write (panel 022, and the veto that shaped it) ------------------
 *
 * `xs[i] @ v` mutates a place, and the place may be shared. So: make it unique
 * first, and do it ONCE PER ARRAY STEP of the place path, each writing back at
 * its own level. `**` rather than a returned pointer is what makes the write-back
 * unavoidable — a caller cannot forget to store the result if there is no result.
 *
 * WHY PER STEP, measured: with a single unshare at the primitive, `h = g` then
 * `g.rows[0].cells[0] @ 7` changes `h` too — ASan clean, leak counter zero, exit
 * 0. A green harness on a program that violates spec § 3 Types ("No aliasing exists
 * among the values this language owns" — "anywhere" until panel 139 narrowed it
 * on 2026-09-13 for `ptr` alone; a record of arrays is owned, so this stands). It is *necessarily* wrong, not accidentally: unsharing level 1
 * copies its elements, whose `copy` increfs level 2, so level 2 is shared exactly
 * when level 1 was copied.
 *
 * WHY NOT AN IR INSTRUCTION: as a `cow_check` op inserted before every mutation it
 * can be hoisted above the argument, and in that order the unshare is a no-op and
 * `xs` ends up reaching itself — a three-block cycle a judge actually built, with
 * ASan silent and only the block counter catching it. Inside the primitive, C's
 * own rule that every argument is evaluated before the callee's first statement
 * makes the bad order INEXPRESSIBLE, which beats a check because a check can be
 * forgotten. */

void hero_array_unshare(HeroArrayHeader **slot);

/* The address of one element, for descending a place path after unsharing.
 * Aborts out of range. Non-const, unlike `hero_array_at`, because the caller has
 * just made the block its own. */
void *hero_array_at_mut(HeroArrayHeader *a, int64_t index);

/* Replace one element. Unshares first, releases the element that was there, and
 * MOVES the value in — the caller hands over a reference (+1) rather than lending
 * one, which is why the ownership pass increfs before the store and does not
 * decref after. The order is part of the rule: the incref happens BEFORE the
 * outermost unshare, because the value may live inside the very container being
 * copied (`n.children[0] @ n`). */
void hero_array_set(HeroArrayHeader **slot, int64_t index, const void *value);

/* The place store: `p @ p.push(v)` on a bare place, recognised at lowering
 * (panels 037 and 088; landed by author decision 2026-08-24). `**` and not a
 * returned pointer, for hero_array_set's reason — and because the slot is what
 * makes uniqueness knowable: the classic call-and-store shape increfs its
 * arguments, so `hero_array_push` can never see a true count (panel 037: the
 * gate fired on 0 of 100,000 accumulator pushes). Here the emitter passes the
 * place itself; refcount 1 with room appends in place, anything else copies
 * into a geometrically grown block. The value is BORROWED (copied in, like
 * `hero_array_push`), never moved — and the copy is guarded: copying the value
 * may incref this very array (`n.kids @ n.kids.push(n)`), and committing the
 * longer length then would nest the array inside itself, so the refcount is
 * re-read across the copy and a moved count undoes and takes the copying path,
 * which snapshots. */
void hero_array_push_owned(HeroArrayHeader **slot, const void *value);

/* -- the buffer C fills, lent off the stack (panel 196's R4) ----------------
 *
 * `@md: [u8] counted_by 32 lent` hands C a buffer of exactly the extent the
 * declaration states, the array's first elements copied in and zeros after,
 * and replaces the array by the buffer's elements after the call. The buffer
 * lives in a region this runtime maps for the calling thread, ending at a page
 * nothing may touch, so C reaching past the extent stops on that page and the
 * handler of `parts/stack.c` names the call and the parameter. A region per
 * buffer, taken in stack order: a callback into Heroes that lends again takes
 * its own. Since ABI 29 (`parts/lend.c` holds the reasoning).
 *
 * `hero_lend_take` copies in and returns the buffer; `hero_lend_give` gives
 * the region back and returns the array the place now holds, releasing the one
 * it held; `hero_lend_count_u64` is an unsigned extent as the `int64_t` the two
 * take, refused above `INT64_MAX`. The two strings are what a message names. */
void *hero_lend_take(const HeroArrayHeader *from, int64_t, const char *, const char *);
HeroArrayHeader *hero_lend_give(HeroArrayHeader *a, const void *, int64_t);
int64_t hero_lend_count_u64(uint64_t, const char *, const char *);
/* The three with the call's record last, which a refusal the program's count
 * caused, or a give-back C moved, names (panel 230's R1, kind 2). */
void *hero_lend_take_at(const HeroArrayHeader *from, int64_t, const char *, const char *, const HeroPlace *where);
HeroArrayHeader *hero_lend_give_at(HeroArrayHeader *a, const void *, int64_t, const HeroPlace *where);
int64_t hero_lend_count_u64_at(uint64_t, const char *, const char *, const HeroPlace *where);

/* A local lent through `@` to an `extern` call, in place in a region of its
 * own for its function's life (panel 196's R7): taken in the prologue, zeroed,
 * labelled with each call that lends it, given back at the function's exit. */
void *hero_lend_local(size_t, const char *, const char *);
void hero_lend_local_name(void *, const char *, const char *);
void hero_lend_local_give(void *);
/* A large value's room, off its function's frame: taken in the prologue, given
 * back at the function's one exit, the last taken first (defect 2278;
 * `parts/frame.c`, `compiler/emit/large_value.hero`). */
void *hero_frame_take(size_t bytes);
void hero_frame_give(void *p);
void hero_frame_give_at(void *slot); /* the same, as a cleanup: `slot` holds the pointer */
/* A padding table's gaps, found once, and written zero at each lend (panel 215's R1). */
size_t hero_pad_gaps(size_t, const size_t *, size_t, size_t *);
void hero_pad_fill(void *, size_t, size_t, const size_t *, size_t);
/* The bits beside a named bit-field: masks found once from C's own bits, cleared atomically at each lend (panel 223). */
size_t hero_pad_masks(const size_t *, size_t, const void *, size_t, size_t *, size_t);
void hero_pad_clear(void *, size_t, size_t, const size_t *, size_t);
/* The zeroed record those masks are found in, off every stack, and its giving back (defect 2354). */
void *hero_pad_object(size_t);
void hero_pad_object_give(void *);
/* A record's gaps and masks where it holds named bit-fields, the bytes they reach found by C, never written as numbers (defect 2383). */
size_t hero_pad_bits(size_t, const size_t *, size_t, const void *, size_t *, size_t *, size_t, size_t *);

/* -- the map: `{K: V}` (design.md §4.20, panels 006 and 022) -----------------
 *
 * Open addressing with linear probing, and THREE PARALLEL REGIONS in one block —
 * a state byte per bucket, then the keys, then the values. Not one struct per
 * bucket, because key and value sizes come from descriptors at runtime: a
 * per-bucket layout would need padding this code computes, while parallel regions
 * need only each region aligned once. The offsets are in the header so nothing
 * recomputes them.
 *
 * FIXED SEED, and it is not a style choice: iteration order has to be a function
 * of the contents, because the self-hosting fixpoint compares generated C
 * byte-for-byte (panel 006). A seed that varied per run would make the compiler
 * produce two different correct outputs, and the fixpoint would never close.
 *
 * The mutation half landed at M-generics-library step 2 (panel 026), and it is a **place store**
 * rather than a `set(m, k, v)` call: `m[k] @ v` needed no new IR form, where a
 * void builtin would have grown a special case in the checker, the ownership pass
 * and the emitter. Iteration is `keys(m)` composed with the `for` and `sort` that
 * already existed, so the language grew no loop form either. There is still no
 * `hero_map_unshare`: a map is copied, not unshared, because nothing writes
 * through a shared one — `m[k] @ v` goes through `hero_map_set` on the slot. */

typedef struct HeroMapHeader {
    HeroRefcount refcount;
    int64_t len;  /* live entries */
    int64_t cap;  /* buckets, always a power of two, always > len */
    const HeroDesc *key;
    const HeroDesc *val;
    size_t states; /* byte offsets from this header to the three regions */
    size_t keys;
    size_t vals;
} HeroMapHeader;

extern const HeroDesc hero_desc_map;

/* `cap` is rounded up to a power of two with room to spare: linear probing
 * degrades badly at high load, and a literal's size is known exactly, so there is
 * no reason to be tight. */
HeroMapHeader *hero_map_new(const HeroDesc *key, const HeroDesc *val, int64_t entries);
void hero_map_incref(HeroMapHeader *m);
void hero_map_decref(HeroMapHeader *m); /* no-op on NULL */
void hero_map_release_at(HeroMapHeader *const *slot); /* defect 470 */
int64_t hero_map_len(const HeroMapHeader *m);

/* Used only by the literal builder. It COPIES both key and value through their
 * descriptors — the same rule as `hero_array_push`, because every value reaching a
 * constructor is borrowed. A duplicate key replaces the VALUE, since `{"a": 1,
 * "a": 2}` has to mean something and the later entry is what a reader expects. */
void hero_map_put(HeroMapHeader *m, const void *key, const void *value);
/* The same at a literal's place, which a key not equal to itself names (panel
 * 230's R1, kind 2). */
void hero_map_put_at(HeroMapHeader *m, const void *key, const void *value, const HeroPlace *where);

/* `keys(m) -> [K]` — a fresh array of the keys, in an order the spec declines to
 * promise (panel 026). Iteration is this composed with the `for` and `sort` that
 * already exist, which is why the language grew no loop form for a map: two
 * invocations compose to it (CLAUDE.md §10).
 *
 * The keys are COPIED through the key descriptor, so the array owns its own
 * references and outliving the map is safe. */
HeroArrayHeader *hero_map_keys(const HeroMapHeader *m);

/* `m[k] @ v` — insert or replace. Named `set` rather than `put` because `put` is
 * the literal builder's private entry point and this is the language's.
 *
 * Unlike `hero_array_set` this one **grows**: a store may add an entry, so the
 * table can fill, and unlike an array a map has no "index out of range" — spec
 * says `xs[i] @ v` aborts when absent and `m[k] @ v` inserts. It takes `**` for
 * the same reason every mutation primitive does: growth replaces the block, and a
 * caller cannot forget to store a result that does not exist. */
void hero_map_set(HeroMapHeader **slot, const void *key, const void *value);
void hero_map_set_at(HeroMapHeader **slot, const void *key, const void *value, const HeroPlace *where);

/* The value, or NULL when the key is absent. NULL rather than a `T?` because the
 * runtime cannot build one: the option struct is generated per payload type, so
 * wrapping is the emitter's job. */
const void *hero_map_find(const HeroMapHeader *m, const void *key);
const void *hero_map_find_at(const HeroMapHeader *m, const void *key, const HeroPlace *where);

/* Order-independent by construction: same length, and every entry of `a` found in
 * `b` with an equal value. Spec line 58 requires exactly that — "a map's insertion
 * order does not affect it" — and a pairwise walk of two dense entry arrays would
 * have made `{"a":1,"b":2}` and `{"b":2,"a":1}` unequal, which is the shape panel
 * 022 ranked first among the things a cheap implementation gets silently wrong. */
bool hero_map_eq(const HeroMapHeader *a, const HeroMapHeader *b);

/* -- threads and mailboxes: values crossing whole (spec § 3, § 11, § 13) ------
 *
 * `parts/mail.c` says the model (feature 2647; panel 254). Every value crosses
 * a thread in a flat encoding: the sending thread writes it into a
 * `HeroCross`, the runtime's own block, by a `HeroPutFn`, and the receiving
 * thread rebuilds it into blocks of its own by the matching `HeroTakeFn`; the
 * compiler writes one of each per type a program crosses, and the runtime's
 * below serve the `str`, the failure, the array, the map, the mailbox, the
 * thread and the C handle. A `HeroSentFn` hands over every handle a value
 * holds and empties its cell, once a send succeeded. A thread's value is an
 * `int64_t`, the runtime's slot and the generation of its start; a mailbox's
 * is a `HeroMail *`, counted, its copies reaching one queue. Added beside the
 * declarations above and changing none of them, the descriptor keeping its
 * five members, so `HERO_RUNTIME_ABI` stands: a runtime without them is a
 * compile error at the first unit that names one. */
typedef struct HeroCross {
    unsigned char *bytes;
    size_t len;
    size_t cap;
    size_t at;
} HeroCross;
typedef void (*HeroPutFn)(HeroCross *into, const void *value);
typedef void (*HeroTakeFn)(HeroCross *from, void *value);
typedef void (*HeroSentFn)(void *cell);
typedef struct HeroMail HeroMail;

extern const HeroDesc hero_desc_thread;
extern const HeroDesc hero_desc_mailbox;

void hero_cross_put_raw(HeroCross *b, const void *p, int64_t size);
void hero_cross_take_raw(HeroCross *b, void *p, int64_t size);
void hero_cross_put_str(HeroCross *b, const void *p);
void hero_cross_take_str(HeroCross *b, void *p);
void hero_cross_put_failure(HeroCross *b, const void *p);
void hero_cross_take_failure(HeroCross *b, void *p);
void hero_cross_put_array(HeroCross *b, const void *p, HeroPutFn each);
void hero_cross_take_array(HeroCross *b, void *p, const HeroDesc *elem, HeroTakeFn each);
void hero_cross_put_map(HeroCross *b, const void *p, HeroPutFn key, HeroPutFn value);
void hero_cross_take_map(HeroCross *b, void *p, const HeroDesc *kd, const HeroDesc *vd, HeroTakeFn key,
                         HeroTakeFn value);
void hero_cross_put_mail(HeroCross *b, const void *p);
void hero_cross_take_mail(HeroCross *b, void *p);
void hero_cross_put_thread(HeroCross *b, const void *p);
void hero_cross_take_thread(HeroCross *b, void *p);
void hero_cross_put_handle(HeroCross *b, const void *p);
void hero_cross_take_handle(HeroCross *b, void *p);
void hero_cross_free(HeroCross *b);
/* The hand-overs a send makes once it succeeded: a thread's, a C handle's, and
 * an array's or a map's that hold them, `each` handing over one element. */
void hero_thread_sent(void *cell);
void hero_handle_sent(void *cell);
void hero_cross_sent_array(void *cell, HeroSentFn each);
void hero_cross_sent_map(void *cell, HeroSentFn key, HeroSentFn value);

/* A mailbox: begun with the way its values are rebuilt and given back; counted
 * by every value reaching it; a send answers 0, or 2 `closed`, 3 `stopped`,
 * `*value` then untouched; a receive answers 0 with the oldest value rebuilt
 * into `*out`, or 1 `timeout`, 2 `closed`, 3 `stopped`; closing again does
 * nothing. `hero_mail_hear_stop` is the platform layer's word. */
HeroMail *hero_mail_new(HeroTakeFn take, const HeroDesc *desc, const HeroPlace *where);
void hero_mail_incref(HeroMail *m);
void hero_mail_decref(HeroMail *m);
void hero_mail_release_at(HeroMail **slot);
int64_t hero_mail_send(HeroMail *m, HeroPutFn put, HeroSentFn sent, void *value, const HeroPlace *where);
int64_t hero_mail_receive(HeroMail *m, void *out, int64_t within_ms, const HeroPlace *where);
void hero_mail_close(HeroMail *m, const HeroPlace *where);
/* `m.number()`: an `int64_t` above 0, the same for every copy, naming the
 * queue to the platform layer (`platform/hero_layer_mail.h`); it holds no
 * copy, and once the last copy is dropped it names nothing, never another. */
int64_t hero_mail_number(HeroMail *m, const HeroPlace *where);
void hero_mail_hear_stop(void);
HeroFailure hero_failure_timeout(void);
HeroFailure hero_failure_stopped(void);
HeroFailure hero_failure_closed(void);
HeroFailure hero_failure_send_closed(void);
HeroFailure hero_failure_send_stopped(void);
HeroFailure hero_failure_limit(int64_t why);

/* The head of the box a thread's start fills and its wait reads: the program's
 * C lays its function after it, writes the argument into `arg`, and `run`,
 * the program's own, rebuilds it on the new thread and writes the answer into
 * `answer`, which the wait rebuilds on the waiting thread. `body` is the
 * function the program handed `spawn`, kept to name the thread. */
typedef struct HeroThreadBox HeroThreadBox;
struct HeroThreadBox {
    void (*run)(HeroThreadBox *box);
    void (*body)(void);
    HeroCross arg;
    HeroCross answer;
};

/* A thread box's members, for the program's C (`HERO_PLACE_PATH`): its runner
 * and the program's function, set at the start, and the argument's and the
 * answer's places. */
enum {
    HERO_THREAD_BOX_RUN_AT = __builtin_offsetof(HeroThreadBox, run),
    HERO_THREAD_BOX_BODY_AT = __builtin_offsetof(HeroThreadBox, body),
    HERO_THREAD_BOX_ARG_AT = __builtin_offsetof(HeroThreadBox, arg),
    HERO_THREAD_BOX_ANSWER_AT = __builtin_offsetof(HeroThreadBox, answer)
};
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroThreadBox *)0)->run), void (*)(HeroThreadBox *)), "HERO_THREAD_BOX_RUN writes the runner");
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroThreadBox *)0)->body), void (*)(void)), "HERO_THREAD_BOX_BODY writes the function");
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroThreadBox *)0)->arg), HeroCross), "HERO_THREAD_BOX_ARG reaches a HeroCross");
_Static_assert(__builtin_types_compatible_p(__typeof__(((HeroThreadBox *)0)->answer), HeroCross), "HERO_THREAD_BOX_ANSWER reaches a HeroCross");
#define HERO_THREAD_BOX_RUN(box) (*(void (**)(HeroThreadBox *))((char *)(box) + HERO_THREAD_BOX_RUN_AT))
#define HERO_THREAD_BOX_BODY(box) (*(void (**)(void))((char *)(box) + HERO_THREAD_BOX_BODY_AT))
#define HERO_THREAD_BOX_ARG(box) ((HeroCross *)((char *)(box) + HERO_THREAD_BOX_ARG_AT))
#define HERO_THREAD_BOX_ANSWER(box) ((HeroCross *)((char *)(box) + HERO_THREAD_BOX_ANSWER_AT))

void *hero_thread_box_new(int64_t size);
void hero_thread_box_free(HeroThreadBox *box);
/* The thread's number, or -1 where the system or the runtime's table of 256
 * refused it, `*why` saying which (`hero_failure_limit`): the box is then
 * still the caller's. */
int64_t hero_thread_begin(HeroThreadBox *box, int64_t bytes, int64_t *why, const HeroPlace *where);
HeroThreadBox *hero_thread_end(int64_t thread, const HeroPlace *where);

/* -- the leak check ASan cannot do on this platform ------------------------
 * MEASURED (panel 021): AddressSanitizer on Darwin arm64 has NO
 * LeakSanitizer. `ASAN_OPTIONS=detect_leaks=1` aborts with "not supported on
 * this platform" and a 1234-byte unfreed malloc exits 0 in silence. So the
 * runtime counts its own live blocks and the golden harness asserts the
 * balance at exit: portable, deterministic, and it sees a missing decref.
 * hero_runtime_live() is the count; hero_runtime_check_leaks() panics if
 * non-zero and is what the emitted main() calls under --check-leaks. */
int64_t hero_runtime_live(void);
void hero_runtime_check_leaks(void);

#endif /* HEROES_RUNTIME_H */
