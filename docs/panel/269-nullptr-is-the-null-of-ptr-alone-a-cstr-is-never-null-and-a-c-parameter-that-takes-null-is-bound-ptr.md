# Panel 269: `nullptr` is the null of `ptr` alone, a `cstr` is never null, and a C parameter that takes NULL is bound `ptr`

**Resolution adopted: `retro-record`, whole.** On 2026-12-08, at about 16:55, the author answered the
coordinator's two questions on defect 3182 *4a 5a*: route 4a, and 5a, *decide now, no seats convened; the
sitting's file records the author's call*. So no seat sat, no brief was written and no blind reading was
asked; this file records the decision, the measurements it rested on, the real objections, which are the
reasons two earlier sittings gave, and what the landing found. Written by lane b-null of round 268, which
landed it, on M-homed-issues; the ground is `round-268` at `b06f7417a1098a275b27f9935875d0d39a3aca0a`, the
lane's compiler built from the seed in two stages (`sources 2b41686b482217a1` before the change).

## The decision taken

The defect, filed 2026-12-07 by panel 268's ffi-pragmatist: `sql_quote(text: nullptr)`, `sql_quote` bound
`function sql_quote(text: cstr lent) -> cstr owned sqlite3_free`, was `heroes build` exit 0, and the run
printed *panic: a null `cstr` was passed to a C function*, exit 134, at that call, every time. Lane b-tail
reproduced it and stopped, since a repair needed either a new diagnostic code or a change of what the spec
says `nullptr` is (CLAUDE.md § 4). The coordinator put the routes to the author:

- **4a**, chosen: *`nullptr` becomes the null of `ptr` alone; a `cstr` is never null; a C parameter that
  accepts NULL is bound `ptr`*;
- **4b**: a new code refusing the literal `nullptr` at a `cstr` parameter alone, the spec unchanged;
- **4c**: defect 3182 left open for the next round;
- and **5a**, chosen: decide now, no seats convened, this file recording the author's call.

## What the decision rested on

Lane b-tail's measurements (its report to the round's coordinator, § *3182*, stage 2 at `7fb2458ad`, 2026-12-08), each program checked,
built and run:

| | program | check | build | run |
|---|---|---|---|---|
| `s1` | `len_of(s: nullptr)`, `cstr lent`, a C function whose contract takes NULL | 0 | 0 | 134, the panic |
| `s2` | the same at an unmarked `cstr` | 0 | 0 | 134 |
| `s3` | `c: cstr = nullptr`, then `len_of(s: c)` | 0 | 0 | 134, where only the run can know |
| `s4` | `is_null(p: nullptr)`, a `ptr` parameter | 0 | 0 | 0, prints `1` |
| `s5` | a group record whose `cstr` field is `nullptr`, by value | 0 | 0 | 0, prints `-1`: NULL reached C with no guard |

A literal null handed to a `cstr` could never succeed at a parameter (`s1` to `s3`), whatever C's contract
said, because the runtime refuses a null `cstr` at every call into C (`guard_arguments`, panel 053); and
in a field it reached C unguarded (`s5`). The route for a C function that takes NULL already worked (`s4`).

## The resolution

### R1. The spec

§ 3's row of `ptr` and `cstr` says *"`nullptr` is `ptr`'s null, never a `cstr`'s"*, where it said
*"`nullptr` is the null of both"*; § 13's sentence on where a `cstr` stands gains *", and a parameter or
field C takes NULL at is a `ptr`"*. A handle's null stays `nullptr` (§ 13, unchanged), and `c.validated()`
still fails `null_cstr` for a null `cstr`, which C may hand back. The author's *a `cstr` is never null* is
written as what the program can make: the literal is no `cstr` anywhere, while C's answers are C's. Measured
on the real path, `heroes measure spec/heroes-spec.md --refresh`: **14,517 to 14,553 on `claude-opus-5`,
+36** (§ 3's row +14, § 13's clause +22, each counted alone and put back), **11,041 to 11,066 vendored,
+25**, under `DELTA_GATE`; ledger row 11066. design.md holds no sentence the change falsifies
(`grep -n nullptr docs/design.md`, five lines, each about `ptr` or a handle); `.claude/rules/c-boundary.md`'s
*a null `cstr` reaching a C function is `panic`* stays true of a null C hands back.

### R2. The checker

The literal `nullptr` where a `cstr` is wanted, a parameter (marked `lent` or not, of an `extern` or of a
function of the program), a binding, a cell, a group record's field, an array's element, an `if`'s branch, a
generic's argument the other settles at `cstr`, and either side of `==` or `!=` against a `cstr`, is
**`type_mismatch`**, the code and words the walk already gives a form written where another type is wanted,
*expected `cstr`, found `ptr`*, true once § 3 says whose null `nullptr` is. No new code. It is told at the
literal, and carries one note naming the three mistakes one literal can be: C takes NULL there (bind that
parameter, field or cell `ptr`), a string was meant (`s.cstr()`), or a `cstr` C handed back was being asked
whether it is null (`c.validated()`, failing `null_cstr`). **Its fix is a `guess`**, and only where a
declaration wrote the `cstr`: an `extern` parameter, rebound `ptr` with its `lent` (on a `ptr` that counts
nothing `lent` is `lent_shape`, run), or a group record's field. Whether C takes NULL there is a claim about
C nothing here can check. `compiler/check/null_cstr.hero`, reached from the walk's null branch
(`check/mismatch.hero`) and from the comparison (`check/ops.hero`); `contextual.adopts` no longer offers a
`cstr` to `nullptr`.

**Inside the Heroes library, and only there, a `cstr` still adopts `nullptr`** (`contextual.adopts_in`, keyed
by `source.is_library` as the resolver's and the emitter's library rules are). The landing found it at its
first build: the library's `validated` asks `if c == nullptr`, panel 089's design, the runtime's guard
aborting on a null `cstr` before any C could ask, and every program then failed *a diagnostic landed inside
the Heroes library*. No program reaches that text. The other route, a runtime door reading the `cstr`
through its place, rewrites the library's text, and the library is in every blessed emission: 1,511 of the
1,512 files of `tests/emission/` and 13 of 13 `tests/golden/emit/` expectations name
`hero_str_try_from_cstr` (`git grep -l`, 2026-12-08), so it would move about 1,524 blessed files for no
change any program can see.

**Corrected 2026-12-09, by the author's answer *1b*** (round 269, lane b-null2): *no exception*. The
library's allowance is gone, `contextual.adopts_in` with it, and a `cstr` adopts `nullptr` nowhere, the
library included: a library asking `c == nullptr` is refused at each literal, `type_mismatch`, which
`heroes check` and `build` tell as a diagnostic inside the library (`compiler/checker.hero`'s test naming
this sitting). `validated` takes the route the paragraph above did not: it hands its `cstr` to C in a
cell, `hero_str_try_from_cstr_cell(@cell, @status)`, a door of `hero_os.h` beside
`hero_str_try_from_cstr`, whose own null test it reaches, since an `@` argument is the cell's address,
never null and never guarded (`guard_arguments`), where a `cstr` handed by value is guarded and aborts on
NULL first. Not the spec's `ptr` route: a `cstr` is no `ptr` argument (`expected ptr, found cstr`, run that
day), and Heroes has no conversion between the two. The library's text moved, so every blessed emission
does, owed a blessing at round 269's gate; what a program sees does not (`null_cstr` and `not_text` as
before, the lane's report). The paragraph above stands as the landing of 2026-12-08.

### R3. Two earlier verdicts reversed in their `cstr` half

- **Panel 053** (`docs/panel/053-a-null-from-c.md`, 2026-08-14) made `nullptr` contextual between `ptr` and `cstr`, so that
  `v == nullptr` was writable for a `cstr` (*you had to choose between checking for null and reading it*).
  That half is reversed: the comparison is `type_mismatch` again, and `v.validated()` asks for null and
  reads the string in one step. Its case, until 2026-12-08 `tests/golden/check/ffi-nullptr-is-a-cstr`, is renamed
  `ffi-nullptr-is-no-cstr`, its comparison annotated `type_mismatch`, with a dated paragraph; its other
  half, `nullptr` adopted by a pointer and refused at a `str` or an `i64`, stands, and so does its guard.
  `compiler/check/contextual.hero`'s test flips with a comment naming this sitting.
- **Panel 171** (`docs/panel/171-lent-and-the-pointer-c-hands-back.md`, 2026-09-20) admitted `nullptr` at
  an unmarked `cstr` parameter, *none of them is bytes that die with the call*, and
  `compiler/check/lending.hero`'s test *a lend at a parameter not marked lent is refused, and what is not a
  lend stays quiet* held `n(s: nullptr)` quiet. The lend sweep still says nothing of it, since it is no
  lend; the whole check now refuses it as `type_mismatch`, and the test asserts both, its comment naming
  this sitting.

### R4. The census

`heroes check` of every tracked `.hero`, 10,296 files, before and after, `xargs -P 4` under `nice -n 19`:
before, 4,598 exit 0 and 5,698 exit 1; with the change and the programs unchanged, 36 outputs moved, 33
of them on a `nullptr` handed as a `cstr`, from 21 source files. 19 are changed in the landing's commit, two
are a sitting's archived work, panel 178's two copies of `kinds.hero`, and stay as recorded. The shapes and
their routes:

- **the cell C writes a pointer into through `@`**, `tail: cstr @= nullptr` for SQLite's `pzTail`, eight
  files: rebound `@tail: ptr` with a `ptr` cell where the program only hands it over (`examples/sqlite`,
  `examples/ledger`, three `run/fixedbugs-2291-*`, `run/lease-tail-points-into-the-bytes`); in Rebel's
  `sql/sqlite/hero_sqlite3.hero`, whose `prepare` reads the tail as text, the cell is `ptr` and the text is
  read through `hero_os.h`'s `hero_str_try_from_cstr(p: ptr, @status)`, which answers `HERO_STR_NULL` for
  NULL, so `rest` is `""` where SQLite wrote nothing, as before; `fixedbugs/ffi-out-parameter-guard`, whose
  subject is the `@cstr` slot, keeps its `cstr` cell, first written with `sqlite3_libversion()`;
- **a comparison**, six files: `.validated().is_err()`, or the renamed case above;
- **a field**, three files: values from `getenv` where the case guards a per-field cast, else
  `rest: zero`;
- **a cell given something to refuse**, two `check` cases: a `cstr` from `strerror`.

The counts after the programs were changed are the landing's commit body's and the lane's report's.

## Not adopted

- **4b, the conservative road**: a new code refusing the literal `nullptr` at a `cstr` parameter alone, the
  spec unchanged. It leaves `s3` uncaught, a `cstr` binding given `nullptr` and handed to C, which panics at
  the call where only the run can know, and `s5`, a group record's `cstr` field given `nullptr`, which reaches
  C as NULL with no guard; and a spec that still calls `nullptr` a `cstr`'s null beside a code refusing it at
  one position. The author chose 4a.
- **4c**: the defect left open; a refusal that panics every run is a robustness defect (CLAUDE.md
  § Precedence, rank 3).
- **A runtime door for the library's `validated`**: R2's last paragraph.

## Disagreements, stated plainly

No seat sat, so none was voiced; the objections on record are the two sittings R3 reverses, and the costs
the census measured: a cell C writes through `@` lost its natural first value, and a program reading what C
wrote there reads it through a `ptr` and the runtime's status conversion, or keeps a `cstr` cell first
written with a string C hands back; and a nullable `cstr` C answers is asked for null by `validated`, which
copies it, where `== nullptr` copied nothing.

## The conservative resolution

4b, above.

## Found beside, for the coordinator

- **A non-owned `@x: cstr` out-parameter has no natural first value now.** Its cell must be a `cstr`, and the
  only `cstr`s a program writes are a lease, whose cell nothing else may write, and what C hands back. The
  route 4a's words give is `ptr`, and reading the text then takes `hero_str_try_from_cstr`, a door of
  `hero_os.h` (R4). Whether the language should say this, or refuse `@x: cstr` without `owned`, is a rule of
  the language, a sitting's, and is not filed here.
- **`rest: zero` makes a group record's `cstr` field null** without the literal, the spec's own form, and the
  field reaches C as NULL, `s5`'s outcome. Spec § 13 says the construction zeroes every field it leaves
  out; whether a `cstr` field may be among them is the same question one form over. A question, not filed.
- The library's adoption (R2) is the one place a `cstr` meets `nullptr`; the coordinator may put it to the
  author beside this file.
  **Put, and answered *1b* on 2026-12-09**: no exception, R2's dated correction of that day.

## What is open and unrun

- The census after the programs were changed, the `run` cases' outputs and the gate lines: the lane's report.
- Every blessed emission of a changed program moves and is owed a blessing at the round's gate (the lane's
  report lists them); the Linux and Windows emissions of `fixedbugs/a-header-field-that-is-not-const` are the
  CI's hand-back.
- Rebel's examples over SQLite on Linux and Windows: unrun, the CI's legs.

## Predictions to score

None registered: no seat sat.

## The blind reading

Not convened (5a).

## Author's verdict

**Ratified, the author's own answer *4a 5a*, 2026-12-08 at about 16:55**, given to the coordinator before
this file existed: *4a*, `nullptr` the null of `ptr` alone, a `cstr` never null, a C parameter that accepts
NULL bound `ptr`; *5a*, decided at once, no seats convened, this file recording the call. What the answer
settles: R1 to R4 as the landing wrote them. What it did not see, said once: the library's adoption and the
census's routes, the landing's, each the author's to turn. The decision issue is filed closed with the
landing's commit by the coordinator.

**Corrected underneath, 2026-12-25, by panel 278's R1**, ratified by the author that day on decision 3485: *a parameter or
field C takes NULL at is a `ptr`* holds of a parameter alone. A field, and the cell behind an `@`, is a `ptr` where the
header writes `void *`, and a handle where it names what it points at; a handle holds `nullptr` too.
