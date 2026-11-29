# Panel 264's R2 as it landed: D narrowed, and the shapes beside it that decided its words

Written 2026-11-29 from 03:16 (`date`) by lane spec, on `coord/spec-brief.md` (panel 264's R2: W0a and W1 as the
spec-warden drafted them, and **D narrowed** to a handler C left by a jump of the `longjmp` family and brought back by a
save the runtime cannot see, held to the critic's runs, `critic-reports.md` § 7; D as drafted the fallback).

## Why the narrowing the sitting named is not the one that landed

The critic's § 7 reads D, *"and where it does so by a save this runtime cannot see, the program may abort when the
handler returns, saying so"*, true on the candidate and wider than it: Boost's own switch back into a handler
(`swback_*`) is such a save, and the candidate runs those programs. Its suggestion, a D keyed on a handler C left by
`longjmp`, `siglongjmp` or `_longjmp`, is true on every run of the critic's. **It is false on two runs beside it**, both
written here, because the candidate's question at the handler's return (`hero_sig_returned`, `hero_rebind_returned`)
asks whether the runtime had judged the handler left by a jump, and the runtime takes a `setcontext` for a jump
(`runtime/parts/sigjump_save.c`, *"any other target is a jump"*) and judges a handler's frames left by a jump of the
family made elsewhere that lands past them.

The programs (`sc.h`, `sc0.hero` to `sc6.hero`, `run.sh`) and both outputs are kept in `spec-landing.tar.xz` beside this
file, at `docs/panel/264-reports/programs/spec-landing/` once unpacked (`tar -xJf docs/panel/264-reports/spec-landing.tar.xz`
from the repository's root), archived for `evidence.md`'s reason. In every mode a handler saves its own point by the
program's assembly (the compiler-engineer's `as_save`), C leaves it, C calls **no** function of the program while it is
away, the save brings it back and it returns through the runtime's wrapper; the program's function is called from C
afterwards, with no handler running.

- archive: 3440 bytes, sha256 `acfc896e8187954fa3d7c9cb1ee24e9e25eaeb90ad165422a49a9ce8529db3fc`, 11 files

**The ground**: stage 2 at `90682b99d` (`sources 02bfc8a6246bf181`, the key every seat's stage 2 names); the runtimes
`90682b99d`'s own (*base*) and *cand*, that copy with `compiler-engineer-a4dx.diff`, `ffi-pragmatist-e.diff` and
`ffi-pragmatist-f.diff` applied by `patch -p1`, `diff -rq` identical to the critic's `rt-cand`. This Mac only, arm64;
each run bounded at 20 s and 64 KiB. Candidate: `-O0` 3 runs a mode, `-O2` 2; base: `-O0` 2.

| mode | the handler | how C leaves it | candidate, `-O0` and `-O2` | base |
|---|---|---|---|---|
| 0 | on the thread's own stack | `siglongjmp` into a coroutine (`as_6`) | R-d's abort at the return, every run | runs |
| 1 | on the thread's own stack | `setcontext` into a coroutine (its `getcontext`) | runs, every run | runs |
| 2 | on a coroutine's stack | `siglongjmp` to the runner | R-d's abort at the return, every run | runs |
| 3 | on a coroutine's stack | **`setcontext` to the runner** (its `getcontext`, the thread's own stack) | **R-d's abort at the return, every run** | runs |
| 4 | on a coroutine's stack | `swapcontext` to the runner | runs, every run | runs |
| 5 | on the thread's own stack | `swapcontext` into a coroutine | runs, every run | runs |
| 6 | on the thread's own stack | **the program's assembly into a coroutine, which then `siglongjmp`s to the runner, past the handler's frames** | **R-d's abort at the return, every run** | runs |

R-d's abort reads, every time, *"panic: a signal handler of C's returned after this runtime had judged it left by a jump
out of it: C brought the handler back by a save point this runtime cannot see ..."*, exit 134.

## The words that landed

**D narrowed**, after *"and C jumping back into its frames starts it again"*: *"**, and where C does so by a save this
runtime cannot see after a `longjmp`, `siglongjmp`, `_longjmp` or `setcontext` left them, the program may abort when the
handler returns, saying so**"*. Held to every run: `as_6`, `as_8`, `q8c`, `q8d` and the no-registers `as_0`, `as_1`,
`as_4`, `as_7` (a `siglongjmp` left them, a save unseen), and modes 0, 2, 3 and 6 here, abort and are permitted to;
`s6m0` and `s6m1` (the save seen) and `swback_own`, `swback_alt`, `swback_alt_lj`, `swback_carve_lj` (Boost's switch out
and back, none of the four functions) run and are not; modes 4 and 5 (`swapcontext`) run and are not. **Mode 1 runs and
is permitted to abort**: a `setcontext` onto a stack `makecontext` was given holds the handler rather than leaving it
(the runtime's rule 6, read in `sigjump_save.c`'s `hero_jmp_set`, not probed further), a distinction the words do not draw, so on mode 1 they are wider than the candidate, as D was on `swback_*`. The one
sanitized `q8c` run the critic saw killed before the return is a crash, which no word makes true.

**Read two ways, said for the blind reading**: *"left them"* (mode 6's jump is made on the coroutine and lands past the
frames; a reader may count only a jump made inside them, as the runtime did before (e)); *"a save this runtime cannot
see"* (no list says which saves it sees; § 13's *"a jump no function of the C library makes"* is the nearest a reader
holds); and *"or `setcontext`"* (a reader may not expect mode 1 to run).

## The price, on the real instrument

`heroes measure spec/heroes-spec.md --refresh`, `claude-opus-5`, 2026-11-29 from 10:18, each text on the real path and
the landed one kept; vendored maximum beside it. Over step 236b's 14,214 real and 10,818 vendored (R1 over `main`, the
spec-warden's own text): W0a and W1, 14,245 (+31) and 10,841 (+23); with D as drafted, 14,278 (+64) and 10,866 (+48),
the spec-warden's counts taken again; **with D narrowed, 14,312 (+98) and 10,888 (+70)**, digest `7eb98866772836a9`.
The narrowing costs 34 real tokens more than D as drafted; inside 16,384, no raise.

## § 13's full stop, which R2 also named, did not land

Step 236a gave the paragraph its full stop after *"gives the count since its last call"*, on the spec-warden's reading
that no check holds that sentence to its copies (a `grep` of the harness). The compiler's own test *"every signal
refusal ends with spec section 13's own sentence, byte for byte (defect 2533)"* (`selfhost/emit/callback_thunk.hero`)
holds it, to its line's end, to `HERO_SIGNAL_REMEDY` in `runtime/parts/sigguard.c`, and failed on 236a's tree (2396
tests, 1 failed); step 236b took the stop back out. It is owed with the runtime's copy and every `run` golden that
prints it, 90 `.expected` files on `main` at `d3deb6292` and 91 on `lane-route` at `672535d9a` (`git grep`), in one step
over the tree that holds them all.

## Not run

Linux arm64 and every other platform; `--sanitize`; a `setcontext` onto an alternate stack or a stack the runtime was
never handed; `_longjmp` and `longjmp` (R1 names them beside `siglongjmp`; this lane ran `siglongjmp` alone); the blind
reading, the coordinator's to run on these words.
