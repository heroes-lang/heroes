/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/f64.c — canonical `f64` rendering, and the numeric conversions.
 *
 * Rendering is locale-independent by construction (`uselocale` with a C locale,
 * not `setlocale`), because a program that prints `1,5` in one environment and
 * `1.5` in another cannot be a golden test — and the M-selfhost-fixpoint fixpoint compares
 * generated C byte for byte.
 *
 * `to_i64`'s range check is the one piece of arithmetic in this runtime that
 * was arrived at by testing thirteen values rather than by reasoning; the
 * comment on it says which two plausible spellings are wrong.
 *
 * design.md §4.9, spec lines 150 and 155, panels 021 and 027.
 */

/* -- f64 rendering (design.md §4.9, panel 021) -----------------------------
 *
 * ROUND-TRIP-EXACT is the promise, and "shortest" is not promised: %.*g at
 * increasing precision until strtod() reads back the same bits. The promise
 * is the one a program may rely on; where the ladder also happens to give the
 * shortest decimal, that is an outcome and not a guarantee. Java shipped
 * 1.9999999999999998E23 for eighteen years before Schubfach; this printer
 * renders it 2e+23 (measured 2026-09-03, compiled directly).
 *
 * This comment said for a month that 5e-324 renders 4.94065645841247e-324.
 * It has rendered 5e-324 since the subnormal branch below landed
 * (https://github.com/heroes-lang/heroes/issues/115, 2026-08-05), and 1e-323 renders 1e-323 — both measured
 * 2026-09-03. A dead example in a comment reads as a live one (CLAUDE.md §11).
 *
 * The subnormal branch is gnulib's, whose ftoastr is the widely-shipped
 * implementation of this technique (coreutils, Emacs): below DBL_MIN the loop
 * starts at precision 1, because %.15g of 1e-323 is
 * 9.88131291682493e-324 — fifteen significant digits for a value Python
 * renders 1e-323.
 *
 * LOCALE IS REMOVED STRUCTURALLY, not promised away. Under de_DE.UTF-8 the
 * ladder emits the malformed `0,1.0` — the decimal-point rider finds no `.` and
 * appends one — and the round-trip check CANNOT SEE IT, because strtod reads
 * the same locale and is wrong consistently. `setlocale` is process-wide and
 * §1.11 guarantees every real program links C libraries: gettext, glib and
 * ncurses all call it, and `extern function setlocale(...)` is one line of
 * Heroes. So the render runs inside a "C" locale window, which covers snprintf
 * AND strtod at once. PEP 331 is the shape of the hazard: CPython never called
 * setlocale, GTK+ did, CPython broke anyway. */

/* Created once, never destroyed: the process needs exactly one.
 *
 * A failure here is not survivable and must not be silent. The caller's guard
 * was `if (c != 0) previous = uselocale(c);` — so if `newlocale` ever returned
 * zero the render would run in the ambient locale and emit `3,5`, which is the
 * exact defect this file exists to prevent and which its own comment says the
 * round-trip check cannot catch. Aborting is the honest answer: the alternative
 * is a number that is not a number in any locale (2026-08-12, sweep 001 S9). */
/* **Windows spells this better than POSIX does, and the port uses that.**
 *
 * POSIX 2008 gives `uselocale`, which *switches* the calling thread's locale and
 * must be switched back — so every early return between the two calls is a bug
 * waiting to be written. The Microsoft CRT instead takes the locale as an
 * argument to the conversion itself (`_snprintf_l`, `_strtod_l`), which removes
 * the window entirely rather than making it narrow. Both are wrapped below so
 * the rendering code reads the same on every platform.
 *
 * mingw has no `<xlocale.h>`, no `locale_t`, no `newlocale` — this is the whole
 * of what stopped the runtime compiling for Windows (18 errors, all in this
 * file, measured at panel 049). */
#if defined(_WIN32)
typedef _locale_t hero_locale;
#define HERO_NO_LOCALE ((_locale_t)0)
static hero_locale hero_make_c_locale(void) { return _create_locale(LC_ALL, "C"); }
static void hero_free_c_locale(hero_locale l) { _free_locale(l); }
#define hero_snprintf_c(buf, cap, loc, prec, v) _snprintf_s_l((buf), (cap), _TRUNCATE, "%.*g", (loc), (prec), (v))
#define hero_strtod_c(s, loc) _strtod_l((s), NULL, (loc))
#define hero_strtof_c(s, loc) _strtof_l((s), NULL, (loc))
#else
typedef locale_t hero_locale;
#define HERO_NO_LOCALE ((locale_t)0)
static hero_locale hero_make_c_locale(void) { return newlocale(LC_ALL_MASK, "C", (locale_t)0); }
static void hero_free_c_locale(hero_locale l) { freelocale(l); }
#define hero_snprintf_c(buf, cap, loc, prec, v) snprintf((buf), (cap), "%.*g", (prec), (v))
#define hero_strtod_c(s, loc) strtod((s), NULL)
#define hero_strtof_c(s, loc) strtof((s), NULL)
#endif

/* THE ONE THE SWEEP FOUND, and it is why `suite_runtime.hero`'s rule 3 reads
 * function bodies and not only the top of a file.
 *
 * This was `static hero_locale cached` INSIDE the function below — shared
 * mutable state by every definition, and invisible to every count this project
 * had made, because panel 111 counted 22 objects at FILE SCOPE and there are 28
 * once a body is opened. What made it worth repairing rather than listing is
 * where it is reached from: `hero_f64_render` and `hero_f32_render` both call
 * it, so any Heroes program that prints a number with a point arrives here.
 *
 * WHAT THE RACE COSTS, and it is not corruption. Two threads that both find it
 * empty both build a locale and both write a valid pointer, so nobody reads
 * rubbish — but `newlocale` ALLOCATES, and the loser's handle is then held by
 * nobody. That leak is invisible to both instruments this project owns: the leak
 * gate counts blocks this runtime allocated and this one is the libc's, and ASan
 * has no leak detector on Darwin arm64 (panel 021). The Linux leg under
 * `--sanitize` is the only place it could ever have been seen.
 *
 * WHY A COMPARE-AND-EXCHANGE AND NOT A `_Thread_local`. Thread-local is the
 * shorter edit and it is the wrong one: it trades one leaked locale per RACE for
 * one leaked locale per THREAD, which is `hero_eq_queue`'s trap one file over
 * and worse, because nothing here could give it back. First one wins, the loser
 * frees what it made, and every thread afterwards reads a pointer that is
 * already there. */
static _Atomic hero_locale hero_locale_cache = HERO_NO_LOCALE;

static hero_locale hero_c_locale(void) {
    hero_locale found = atomic_load_explicit(&hero_locale_cache, memory_order_acquire);
    if (found != HERO_NO_LOCALE) return found;

    hero_locale made = hero_make_c_locale();
    if (made == HERO_NO_LOCALE) hero_panic("cannot create the C locale for rendering");

    hero_locale empty = HERO_NO_LOCALE;
    if (atomic_compare_exchange_strong_explicit(&hero_locale_cache, &empty, made,
                                                memory_order_acq_rel, memory_order_acquire)) {
        return made;
    }
    /* Another thread got there first, and `empty` now holds what it put in. Give
     * ours back rather than keep it: that release is the whole point. */
    hero_free_c_locale(made);
    return empty;
}

static int hero_f64_render(char *buf, size_t cap, double v) {
    if (v != v) return snprintf(buf, cap, "nan");
    if (v == (double)INFINITY) return snprintf(buf, cap, "inf");
    if (v == -(double)INFINITY) return snprintf(buf, cap, "-inf");

    hero_locale c = hero_c_locale();
#if !defined(_WIN32)
    /* POSIX: switch the thread's locale for the window below, and switch back.
     * On Windows nothing is switched — the locale travels as an argument. */
    locale_t previous = uselocale(c);
#endif

    double magnitude = v < 0 ? -v : v;
    int first = magnitude != 0.0 && magnitude < DBL_MIN ? 1 : DBL_DIG;
    int n = 0;
    for (int prec = first; prec <= 17; prec++) {
        n = hero_snprintf_c(buf, cap, c, prec, v);
        if (n < 0 || (size_t)n >= cap) hero_panic("f64 render overflow");
        if (hero_strtod_c(buf, c) == v) break;
    }
    /* The rider: a value with no fractional part still shows a point, so
     * print(1.0) is not indistinguishable from print(1). Under `1`, the
     * programs `print(price * to_f64(count))` and `print(5 * 2)` would emit
     * identical bytes and an accidental int->f64 drift would stay green in
     * every golden — which is what §4.3's no-implicit-conversions rule exists
     * to prevent. */
    if (strpbrk(buf, ".eE") == NULL) {
        int m = snprintf(buf + n, cap - (size_t)n, ".0");
        if (m < 0 || (size_t)(n + m) >= cap) hero_panic("f64 render overflow");
        n += m;
    }
#if !defined(_WIN32)
    if (previous != (locale_t)0) uselocale(previous);
#endif
    return n;
}

/* The `f32` mirror, and the two differences from the loop above are both facts
 * about binary32 rather than choices.
 *
 * `FLT_DIG` (6) starts the search and 9 ends it: 9 significant decimal digits
 * round-trip every binary32, as 17 do every binary64. And the round trip is
 * read by `strtof`, binary32's own reader, as the loop above reads it by
 * `strtod`: one rounding, the one the comparison asks about.
 *
 * **It was read through a cast, `(float)strtod(...)`, until 2026-10-29**, on the
 * premise that every 9-digit decimal is exact in binary64, which is false (`0.1`
 * is not), and the cast rounds twice (defect 2271). A binary32 midpoint has 25
 * significant bits, so it is a double: `strtod` cannot carry a decimal across
 * one, but it can land a decimal just off one exactly on it, and the cast's
 * tie-to-even then takes the neighbour the decimal is farther from. That is the
 * only place the two readers can part. Over every decimal of at most 8
 * significant digits from 1e-46 to 2^128, 7,584,028,237 of them, checked exactly
 * on 2026-10-29, they part at nine, on this Mac and on glibc alike; a 9-digit
 * spelling of a value cannot meet a midpoint, being within 5e-9 of the value,
 * relative, where the midpoint is 2.98e-8 away. The ladder met one of the nine:
 * the binary32 0x15ae43fe printed `7.038531e-26`, which is 0x15ae43fd's (it is
 * 2.2e-42 below their midpoint), and now prints `7.0385313e-26`, while
 * 0x15ae43fd, whose spelling the cast refused, now prints `7.038531e-26`.
 *
 * The subnormal branch and the trailing `.0` rider are the `f64` loop's own,
 * for the reasons its comments give. */
static int hero_f32_render(char *buf, size_t cap, float v) {
    if (v != v) return snprintf(buf, cap, "nan");
    if (v == (float)INFINITY) return snprintf(buf, cap, "inf");
    if (v == -(float)INFINITY) return snprintf(buf, cap, "-inf");

    hero_locale c = hero_c_locale();
#if !defined(_WIN32)
    locale_t previous = uselocale(c);
#endif

    float magnitude = v < 0 ? -v : v;
    int first = magnitude != 0.0f && magnitude < FLT_MIN ? 1 : FLT_DIG;
    int n = 0;
    for (int prec = first; prec <= 9; prec++) {
        n = hero_snprintf_c(buf, cap, c, prec, (double)v);
        if (n < 0 || (size_t)n >= cap) hero_panic("f32 render overflow");
        if (hero_strtof_c(buf, c) == v) break;
    }
    if (strpbrk(buf, ".eE") == NULL) {
        int m = snprintf(buf + n, cap - (size_t)n, ".0");
        if (m < 0 || (size_t)(n + m) >= cap) hero_panic("f32 render overflow");
        n += m;
    }
#if !defined(_WIN32)
    if (previous != (locale_t)0) uselocale(previous);
#endif
    return n;
}

void hero_print_f32(float v) {
    char buf[40];
    hero_library_enter();
    (void)hero_f32_render(buf, sizeof buf, v);
    hero_print_begin();
    fputs(buf, stdout);
    hero_library_leave();
}

HeroStr hero_f32_to_str(float v) {
    char buf[40];
    hero_library_enter();
    int n = hero_f32_render(buf, sizeof buf, v);
    hero_library_leave();
    HeroStr r = hero_str_alloc(n);
    memcpy((char *)(void *)(uintptr_t)r.ptr, buf, (size_t)n);
    return r;
}

void hero_print_f64(double v) {
    char buf[40];
    hero_library_enter();
    (void)hero_f64_render(buf, sizeof buf, v);
    hero_print_begin();
    fputs(buf, stdout);
    hero_library_leave();
}

HeroStr hero_f64_to_str(double v) {
    char buf[40];
    hero_library_enter();
    int n = hero_f64_render(buf, sizeof buf, v);
    hero_library_leave();
    HeroStr r = hero_str_alloc(n);
    memcpy((char *)(void *)(uintptr_t)r.ptr, buf, (size_t)n);
    return r;
}

/* The four float conversions the two widths need, all of them one cast.
 *
 * They exist as named entry points rather than as casts the emitter writes for
 * the reason every other primitive here does: `heroes_runtime.h` declares them,
 * so clang type-checks the call (CLAUDE.md §7). An emitted `(float)x` would be
 * unchecked text, and the one that matters — `hero_f64_to_f32` — is the only
 * conversion in this language that loses precision without failing. It is worth
 * having a name so a reader of the generated C can see it happen. */
float hero_int_to_f32(int64_t v) { return (float)v; }
float hero_f64_to_f32(double v) { return (float)v; }
double hero_f32_to_f64(float v) { return (double)v; }

HeroStr hero_int_to_str(int64_t v) {
    char buf[24];
    hero_library_enter();
    int n = snprintf(buf, sizeof buf, "%lld", (long long)v);
    hero_library_leave();
    HeroStr r = hero_str_alloc(n);
    memcpy((char *)(void *)(uintptr_t)r.ptr, buf, (size_t)n);
    return r;
}

/* `u64` is the one width that does not widen into an `int64_t` without losing a
 * value: 18446744073709551615 read as signed is -1, which is exactly what
 * `print(SIZE_MAX)` produced before this existed (panel 042, measured). The other
 * six narrow widths widen losslessly and go on using `hero_int_to_str`. */
HeroStr hero_uint_to_str(uint64_t v) {
    char buf[24];
    hero_library_enter();
    int n = snprintf(buf, sizeof buf, "%llu", (unsigned long long)v);
    hero_library_leave();
    HeroStr r = hero_str_alloc(n);
    memcpy((char *)(void *)(uintptr_t)r.ptr, buf, (size_t)n);
    return r;
}

HeroStr hero_bool_to_str(bool v) {
    /* static blocks: to_str of a bool allocates nothing; sized by their
     * literals, as every static text of the runtime is (defect 275) */
    HERO_STR_STATIC(t, "true");
    HERO_STR_STATIC(f, "false");
    return v ? HERO_STR_LIT(t) : HERO_STR_LIT(f);
}

/* `to_str` of a `str` is the identity, and it must still hand back a reference so
 * that the caller's uniform "a call returns +1" rule holds. */
HeroStr hero_str_identity(HeroStr s) {
    hero_str_require(s);
    hero_str_incref(s);
    return s;
}

/* -- the numeric conversions (spec § 11 Built-ins) --------------------------------
 *
 * `(int64_t)v` where the truncated `v` is outside int64's range is UNDEFINED
 * BEHAVIOUR (C11 6.3.1.4p1), which CLAUDE.md §7 forbids reaching — so this check
 * is not a courtesy, it is the difference between an abort and whatever the
 * hardware felt like. On arm64 `fcvtzs` SATURATES, so the unchecked version
 * returns INT64_MAX for `inf` and 0 for NaN with no sanitiser saying a word.
 *
 * Three details, each of which a plausible rewrite gets wrong (panel 027 R7
 * tested thirteen values rather than reasoning about them):
 *
 *   - NEGATED, so NaN needs no clause of its own: NaN compares false against
 *     everything, so `!(...)` is true and it aborts.
 *   - HEX FLOAT bounds, because they are exact. `(double)INT64_MAX` rounds UP to
 *     2^63 and then reads as if it had not, so `v <= (double)INT64_MAX` ACCEPTS
 *     2^63 and is UB.
 *   - HALF-OPEN on the right, because 2^63-1 is not representable as a double:
 *     the largest acceptable value is the double just below 2^63. */
/* **Was an aborting conversion until 2026-08-13; now a question.** `to_i64` took
 * the `to_` scheme with the seven other widths and became fallible with them, so
 * the range check that used to end the program now decides a tag: the emitter
 * asks this, then builds an `ok` or a `fail`.
 *
 * The test is `v >= -0x1p63 && v < 0x1p63` and it is written that way because two
 * plausible spellings are WRONG: `v <= (double)INT64_MAX` accepts 2^63, since
 * that cast rounds UP, and `v > -9223372036854775809.0` rejects INT64_MIN. On
 * arm64 an unchecked cast does not trap — `fcvtzs` saturates — so this predicate
 * is the only thing between a caller and a silent INT64_MAX. */
bool hero_f64_fits_int(double v) { return v >= -0x1p63 && v < 0x1p63; }

int64_t hero_f64_to_int(double v) {
    return (int64_t)v; /* truncates toward zero, as the spec requires */
}

/* No range to check: every int64_t converts. It is lossy above 2^53 — round to
 * nearest, which is defined behaviour rather than UB — and that loss is silent.
 * Every language with these two types has it; Part 8 is where it belongs, and an
 * abort is not, because the value that loses precision is a legitimate `i64`. */
double hero_int_to_f64(int64_t v) { return (double)v; }

/* -- `%` of two floats (spec § 7: `/` and `%` truncate toward zero) ---------
 *
 * C's `fmod`, computed here, so a program's unit calls the runtime and no
 * maths library (defect d-lane-macro-members4-2, 2026-11-25). The unit wrote
 * `__builtin_fmod`, which clang lowers to a call to `fmod`, and glibc keeps
 * `fmod` in libm, which no program's link carries unless it says `link "m"`:
 * `print(qd % 2.0)` stopped at exit 2, *undefined reference to `fmod'*, in
 * the Linux arm64 image at `-O0` and `-O2`. Libm on every link line was not
 * taken: a program binding `sqrt` without `link "m"`, refused on Linux, would
 * build (`platform/hero_layer_maths.h` says the same of the layer's members).
 *
 * EXACT, so the answer is C's bit for bit. `x - n * y`, `n` the quotient
 * truncated, is a double whatever `x` and `y` are, so every correct `fmod`
 * gives the same bits: the significands are integers below 2^53, and the
 * remainder of `mx * 2^(ex - ey)` by `my` is taken a few bits of the exponent
 * at a time, each step `(r << k) % my` with `r < my`, so nothing passes 64
 * bits. Its sign is `x`'s, a zero's too.
 *
 * WHERE C GIVES A NaN, the one Darwin's libm gives on arm64, on every target:
 * a NaN operand gives `x` where `x` is one, else `y`, a signalling one
 * before a quiet one and made quiet (the order arm64's own arithmetic takes);
 * an infinite `x` or a zero `y` gives the default NaN, `0x7ff8000000000000`.
 * A float's `%` is this of the two doubles, which is `fmodf`'s answer, as
 * `__builtin_fmod` gave it. Held to this machine's C library by the
 * compiler's test (`cli/layer_reach.hero`), and on every leg at every level by
 * `run/fixedbugs-a-float-remainder-is-the-c-library-s-fmod-bit-for-bit` and,
 * linked with no maths library,
 * `run/fixedbugs-a-float-remainder-links-with-no-maths-library-at-every-level`. */
double hero_f64_rem(double x, double y) {
    const uint64_t sign = UINT64_C(0x8000000000000000);
    const uint64_t infinity = UINT64_C(0x7ff0000000000000);
    const uint64_t quiet = UINT64_C(0x0008000000000000);
    const uint64_t fraction = UINT64_C(0x000fffffffffffff);
    uint64_t ux;
    uint64_t uy;
    uint64_t bits;
    double out;

    memcpy(&ux, &x, sizeof ux);
    memcpy(&uy, &y, sizeof uy);
    uint64_t ax = ux & ~sign;
    uint64_t ay = uy & ~sign;

    if (ax > infinity || ay > infinity) {
        if (ax > infinity && (ux & quiet) == 0) {
            bits = ux | quiet;
        } else if (ay > infinity && (uy & quiet) == 0) {
            bits = uy | quiet;
        } else if (ax > infinity) {
            bits = ux;
        } else {
            bits = uy;
        }
        memcpy(&out, &bits, sizeof out);
        return out;
    }
    if (ax == infinity || ay == 0) {
        bits = infinity | quiet;
        memcpy(&out, &bits, sizeof out);
        return out;
    }
    if (ax < ay) {
        return x;
    }
    bits = ux & sign;
    if (ax == ay) {
        memcpy(&out, &bits, sizeof out);
        return out;
    }

    /* Each operand `m * 2^(e - 1075)`, a subnormal's exponent field read
     * as 1 and its significand without the implicit bit. */
    int ex = (int)(ax >> 52);
    int ey = (int)(ay >> 52);
    uint64_t mx = ax & fraction;
    uint64_t my = ay & fraction;

    if (ex != 0) {
        mx |= fraction + 1;
    } else {
        ex = 1;
    }
    if (ey != 0) {
        my |= fraction + 1;
    } else {
        ey = 1;
    }

    /* `ax > ay`, so `ex >= ey`. A step shifts `r` by as many bits as `my`
     * leaves free at the top, at least eleven. */
    uint64_t r = mx % my;
    int left = ex - ey;
    int room = __builtin_clzll(my);

    while (left > 0 && r != 0) {
        int step = left < room ? left : room;
        r = (r << step) % my;
        left -= step;
    }
    if (r != 0) {
        /* `r * 2^(ey - 1075)`, normalised down to the least exponent, where
         * a value too small for it is the subnormal it is. */
        int shift = __builtin_clzll(r) - 11;
        if (shift > ey - 1) {
            shift = ey - 1;
        }
        r <<= shift;
        ey -= shift;
        if (r > fraction) {
            bits |= ((uint64_t)ey << 52) | (r & fraction);
        } else {
            bits |= r;
        }
    }
    memcpy(&out, &bits, sizeof out);
    return out;
}
