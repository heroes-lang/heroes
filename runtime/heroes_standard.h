/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * heroes_standard.h: the standard headers a unit reads after its groups, and
 * the ten names its own C takes from them.
 *
 * A SWITCH STANDS BEFORE EVERY HEADER OF THE C LIBRARY (panel 205's R3,
 * defect 568). glibc reads `_GNU_SOURCE` once, at the first header that
 * includes `features.h`, and Darwin `_POSIX_C_SOURCE` at the first that
 * includes `sys/cdefs.h`; a unit read `<stdint.h>` through `heroes_runtime.h`
 * and `<math.h>` as a seed before any group, so a header of the program's own
 * defining the switch did nothing wherever it stood. So `heroes_runtime.h`
 * spells its integer types from clang's builtins and reads no header of the
 * library where the unit says it reads them after its groups
 * (`heroes_unit.h`), and the unit includes this header after its groups'
 * guard (`compiler/emit/decls.hero`), or after the compiler's own headers
 * where it binds no group.
 *
 * WHAT THE GUARD GAVE BACK IS DEFINED HERE AGAIN. The guard saves before the
 * groups, and gives back after them, the ten macros of these headers the
 * unit's own C writes, `INT64_C`, `UINT64_C`, `INT64_MIN` and `HUGE_VAL`,
 * and the six defect 567's division guard writes at an operand's own width,
 * `INT8_MIN`, `INT16_MIN`, `INT32_MIN` and `INT8_C`, `INT16_C`, `INT32_C`
 * (`compiler/emit/guarded_names.hero`, defect 361): a group's
 * `#define INT64_C(c) 0` must not reach a literal of the program. Undefined
 * before the groups, each is undefined after them, whatever a group or the
 * library defined, and the library's include guard keeps the two lines below
 * from defining it again. So each is defined from what clang itself
 * predefines, the same value and type the library gives on every platform
 * this compiler builds for. Every other name of the two headers is left as
 * the headers made it, a group's macro that expands to one among them. The
 * compiler's test holds its emitter to these ten (`emit/macro_guard.hero`).
 *
 * AND WHERE THE COMPILER IS GCC, which predefines no suffix. The runtime's
 * compiler is clang (CLAUDE.md § 7), and gcc 15 builds the seed as the CI's
 * second witness of what it means; a seed that names the platform layer's
 * members (`compiler/cli/layer_carried.hero`) has them read these names after
 * the guard, where until 2026-12-23 gcc met `__UINT64_C_SUFFIX__` as an
 * unknown suffix, 78 errors over the compiler's own C. There a constant of 64
 * bits is given its type by a cast, and one of 8, 16 or 32 is C's `int` as the
 * library's is: right everywhere but in an `#if`, where gcc refuses it aloud
 * and no file of the runtime writes one. gcc's own `__INT64_C(c)` would serve
 * there too, and would add five names to those every program's unit saves
 * (`heroes_reserved_open.h`) for a compiler no program is built with.
 *
 * A HEADER'S EVALUATION METHOD DOES NOT REACH `<math.h>` (defect 590). A
 * group's header writing `#pragma clang fp eval_method(...)` at file scope
 * makes clang refuse every later expansion of the builtin
 * `__FLT_EVAL_METHOD__`, which `<math.h>` expands to choose `float_t`, on
 * Darwin and in glibc alike; the floating-point state the guard gives back
 * (`compiler/emit/header_state.hero`) leaves the program's own arithmetic
 * evaluated as the build says, and clang keeps the pragma's place in its
 * preprocessor for the rest of the unit all the same. So `<math.h>` reads
 * here the unit's own method, as `heroes_runtime.h` read it before the
 * groups, which is what it would read with no such header, and the builtin
 * is given back after it.
 *
 * NO LIBRARY HEADER READ HERE REDEFINES A NAME C RESERVES THAT THE
 * COMPILER'S OWN C WRITES (defect 2333). The two lines below read the C
 * library after the groups, and a group's header can set a switch that makes
 * them reach a file no other unit reads; whatever such a file defines of a
 * builtin, a keyword or a predefined macro the compiler writes is given back
 * by `heroes_reserved_close.h` (the list is `heroes_reserved_open.h`'s).
 *
 * `runtime.c` includes this header, which compiles it with the runtime and
 * puts it under the key every cached object answers to. */
#include "heroes_reserved_open.h"
#if defined(HERO_FLT_EVAL_METHOD)
#  pragma push_macro("__FLT_EVAL_METHOD__")
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wbuiltin-macro-redefined"
#  undef __FLT_EVAL_METHOD__
#  define __FLT_EVAL_METHOD__ HERO_FLT_EVAL_METHOD
#  pragma clang diagnostic pop
#endif
#include <stdint.h>
#include <math.h>
#if defined(HERO_FLT_EVAL_METHOD)
#  pragma pop_macro("__FLT_EVAL_METHOD__")
#endif
#include "heroes_reserved_close.h"

#undef HERO_STANDARD_PASTED
#undef HERO_STANDARD_PASTE
#define HERO_STANDARD_PASTED(c, suffix) c##suffix
#define HERO_STANDARD_PASTE(c, suffix) HERO_STANDARD_PASTED(c, suffix)

#ifndef INT64_C
#  if defined(__INT64_C_SUFFIX__)
#    define INT64_C(c) HERO_STANDARD_PASTE(c, __INT64_C_SUFFIX__)
#  else
#    define INT64_C(c) ((__INT64_TYPE__)c)
#  endif
#endif
#ifndef UINT64_C
#  if defined(__UINT64_C_SUFFIX__)
#    define UINT64_C(c) HERO_STANDARD_PASTE(c, __UINT64_C_SUFFIX__)
#  else
#    define UINT64_C(c) ((__UINT64_TYPE__)c)
#  endif
#endif
#ifndef INT64_MIN
#  define INT64_MIN (-__INT64_MAX__ - 1)
#endif
#ifndef INT8_C
#  if defined(__INT8_C_SUFFIX__)
#    define INT8_C(c) HERO_STANDARD_PASTE(c, __INT8_C_SUFFIX__)
#  else
#    define INT8_C(c) c
#  endif
#endif
#ifndef INT16_C
#  if defined(__INT16_C_SUFFIX__)
#    define INT16_C(c) HERO_STANDARD_PASTE(c, __INT16_C_SUFFIX__)
#  else
#    define INT16_C(c) c
#  endif
#endif
#ifndef INT32_C
#  if defined(__INT32_C_SUFFIX__)
#    define INT32_C(c) HERO_STANDARD_PASTE(c, __INT32_C_SUFFIX__)
#  else
#    define INT32_C(c) c
#  endif
#endif
#ifndef INT8_MIN
#  define INT8_MIN (-__INT8_MAX__ - 1)
#endif
#ifndef INT16_MIN
#  define INT16_MIN (-__INT16_MAX__ - 1)
#endif
#ifndef INT32_MIN
#  define INT32_MIN (-__INT32_MAX__ - 1)
#endif
#ifndef HUGE_VAL
#  define HUGE_VAL (__builtin_huge_val())
#endif
