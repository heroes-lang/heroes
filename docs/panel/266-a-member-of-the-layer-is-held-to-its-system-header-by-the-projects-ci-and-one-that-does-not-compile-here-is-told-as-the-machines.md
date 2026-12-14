# Panel 266: a member of the platform layer is held to its system header by the project's CI, and one that does not compile here is told as the machine's

**Status: provisional, author ratification pending.** Convened 2026-12-03 at about
21:09 by the coordinator of M-rebel-packages-manager's batches (BIG BANG), on the
author's *panel sì* of that evening; synthesis written 2026-12-04 at about 01:20.
The sitting's tree: `a35d46626` (batch 40's round). Briefs:
`docs/panel/266-briefs/`; reports: `docs/panel/266-reports/`.

## The proposal, as put to the seats

From `266-briefs/00-shared.md`, verbatim: *A member of the platform layer that does
not compile on the building machine stops only a program whose link needs it. The
compiler builds the layer's archive from the members clang compiles, keeps each
refused member's clang words beside the archive, keys each member alone so the
archive of the rest is still served warm, and where a link fails on names nothing
defines while a member was left out, tells the left-out member, its header and
clang's words, in place of `internal error`; a link that succeeds says nothing.
Panel 234's R6 (every member in one archive, the linker choosing) becomes every
member that compiles here.* Defect 2865: *A header one member of the platform layer
reads stops the build of every program whose groups say `layer`, one that reaches
no such member included.*

## How it sat

Full panel (the proposal changes a diagnostic), four seats of five: compiler-engineer,
ffi-pragmatist, spec-warden, historian. **The llm-ergonomist did not sit**: its blind
reading is a paid run, put to the author at about 21:12 and not answered before the
synthesis; what that loses is below. **The completeness critic read the briefs first
and failed five of the coordinator's framing facts** (`266-reports/critic-briefs.md`):
the class is a `cups.h` *present and disagreeing* with `hero_printing.c`'s
`_Static_assert`s (lines 1865-1875, the layer's only `__has_include`), never a missing
header; `uuid/uuid.h` is read only on Apple; `layer_link.hero` (panel 260's R4)
already tells a missing layer name's member; the control run's exit was unrecorded;
the filed date. The briefs were rewritten at 21:20 before any seat started, with
routes (e) to (h) and six questions added. The seats were stopped from about 21:23 to
00:10 by the account's usage limit and resumed. The critic's second pass:
`266-reports/critic-reports.md`.

## The verdicts

| seat | verdict | ground | cost or delta | prediction |
|---|---|---|---|---|
| compiler-engineer | adopt (b′) with (e); **veto** (b) as proposed, (b) without a new message, (h); refuse (d); object (c) alone | soundness | (b′) +126 lines in `compiler/cli/`, `layer.hero` 337 and `whose.hero` 304 past 300 | the closing batch adds at most 180 lines under `compiler/`, none in lex, parse, check, ir or emit |
| ffi-pragmatist | adopt **(e1)** with conditions, (c)'s telling for what stays refused; **veto (e2)**; object (b) as it stands | §4.19, §1.11 | (e1): a check file and a shared list, no compiler line | the first CI run after (e1) reads the check green on Darwin arm64, Linux x86-64 and Linux arm64 |
| spec-warden | object (not a veto) to any § 13 sentence; every route approved with the spec byte-equal | §1.6, §1.2, §4.17 | the candidate sentence +36 real (14,517 to 14,553), +31 vendored | the blind readers change nothing in the program's text in 4 or 5 of 5 |
| historian (advisory) | (e)'s first half with (b), the refused member's words told at the failing link; object to (h) alone | precedent | none | if (b) lands without the member's words at the link, its first defect is a link failure with no cause given |

## What was measured

- **No packaged `cups.h` trips the asserts** (ffi-pragmatist): Apple 2.3.4, Debian
  trixie 2.4.10, Debian sid 2.4.20, Ubuntu 26.04 2.4.16, Fedora 45 2.4.19; no
  distribution packages `libcups3-dev`. **The real trigger is a broken or foreign
  `cups.h`** under `/usr/local/include`: planted on Linux arm64, every layer program
  stopped at exit 2.
- **(e1) built** (ffi-pragmatist): the layouts held to `cups.h` by a separate check
  file, not by the member's own build: exit 0 under a broken and under a disagreeing
  header; the check holds the types of the 34 functions the member loads at run time,
  which nothing checks today; four planted mistakes refused. **(e2)** (a mismatch made
  a constant answering *unsupported*) still fails the issue's reproduction (exit 1)
  and, under a disagreeing header, answers *printing unsupported* on every machine in
  silence.
- **(b) as proposed, built and run** (compiler-engineer): a full disk fails a member
  the same way, the archive without it is reused, and every printing program is then
  refused at exit 1 with a false *defines it nowhere*. `why_unbuilt` names the wrong
  member for 147 of the 223 names one member calls in another (ffi-pragmatist).
- **(b′), built and run** (compiler-engineer): a member left out only where
  `-fsyntax-only` refuses it too, else the build stops as today and nothing is kept;
  a link needing it re-asks clang and prints its words. The planted `#error` and a
  disagreeing `cups.h`: the clock program builds and runs, a printing program is
  refused with the true cause; a full disk behaves as the base.
- **(h) refused by both builders' runs**: clang stops inside the runtime's own text
  (`hero_printing.c:1869`, `:1870`) for a fault that is the system header's.
- **The spec**: vendored 11,041, real 14,517; the candidate sentence +36 real.

## Disagreements

1. **(b′) against the author's principle.** Panel 260 recorded the author's
   principle of 2026-11-25, *never a fallback that compiles everything*, its line 322,
   *a rule hiding it would be a fallback*, and its ratified **R5, *a declared build
   pays R6 whole*** (its lines 178 and 539). (b′) builds a declared program against
   an archive short of a member, which R5 does not allow as ratified. Whether that is
   the fallback the author refused (the shared brief's question 3) no seat could
   answer: **the author's word.**
2. **(b′)'s holes** (the critic, read and unrun): a header changed between the one
   `-M` and the member's `-c` leaves an omission no row of `deps.vouched` checks;
   `refused_naming` re-asks with `-c -o`, not `-fsyntax-only`, so a full disk at the
   link is named as the member's fault; (b′)'s own test plants a project bug and is
   told *did not compile on this machine*, defect 2788's shape. Panel 260's route
   (g), a per-member cache, would close the first two.
3. **The compiler-engineer's "(e)" is (e2)** (the critic): the variant the
   ffi-pragmatist vetoed. The two builders judged each other's adopted route only
   through the critic.
4. **The spec-warden's support for (h)** is contradicted by both builders' runs.

## The resolution (provisional, author ratification pending)

**R1, (e1): `hero_printing.c` is held to `cups.h` by the project's CI, never by a
user's build.** The member reads no system `cups.h` while it compiles; a check file,
compiled by the `runtime` suite on every Darwin and Linux leg, holds the member's
copies of CUPS's records and the 34 functions it loads at run time to `cups.h`, and is
**red, never skipped**, where the header is missing; both Linux CI legs install
`libcups2-dev`; the loader and the check read one shared list of the functions. This
removes the one measured real trigger of defect 2865 (a broken or foreign `cups.h`)
and checks 34 types nothing checks today.

**R2, (c): a member that does not compile where a program is built is told as the
machine's**: the member, the file and line where clang stopped, clang's own words,
whether the program can do anything about it, at exit 2 and never as `internal
error` (as `runtime_refused.hero` tells the runtime's own failure, defects 2108 and
2920); **the telling never decides "machine or compiler" by where clang stopped**
(both builders' runs). Every layer program still stops on such a machine, as R5
requires today.

**R3: the specification stays byte-equal.** No seat asked for a sentence, and the
spec-warden objects to one; the information belongs to the diagnostic (§4.17).

**What the most robust route would add, and why the sitting does not adopt it.**
(b′), with panel 260's per-member cache (g) closing its holes, would let a program that
reaches no refused member build: more robust in outcome. It is not adopted here
because it amends the ratified R5 and stands on the author's principle (disagreement
1), which is the author's word, and because its built form has the holes of
disagreement 2. **If the author answers that leaving out a member that does not
compile here is no fallback**, a later sitting builds (b′) with (g), its holes closed
and the critic's shapes run, and R5 is amended there.

**Defect 2865** closes on R1 and R2: its one measured real trigger is removed, and
every case that remains is told true. The class's remainder, a member that does not
compile here stopping a program that does not reach it, is filed apart as its own
issue, waiting on the author's word on question 3.

**What a veto compels**: the ffi-pragmatist's veto of (e2) and the compiler-engineer's
of (b) as proposed, of (b) without a new message and of (h) stand against any later
route that brings them back.

## Prior art

- **R1**: Rust's `libc` crate reads no C header in its own build and holds its layouts
  to the system's headers in a separate `libc-test` crate; Go's `x/sys` generates its
  files in a container since 2017, so a user's installed headers do not matter (the
  historian, both verified, `266-reports/historian.md`).
- **R2**: CPython's optional modules: a module whose build failed was told for years
  only as *No module named '_sqlite3'* at its import (PEP 534, 2016), the cause reaching
  the failing import only in 3.15 (the historian, verified): the cause is told where it
  fails.

## The blind seat that did not sit

The llm-ergonomist's paid run was not answered. What the sitting loses (the critic):
R2 changes a diagnostic's words, and the one reader-facing test, whether a model
reading the message rewrites a correct program in vain, is not taken; the
spec-warden's prediction stays unscored. If the author pays for it, it runs against
R2's built message before the landing's push.

## Predictions to score

- **ffi-pragmatist**: the first CI run after R1 lands reads the check green on Darwin
  arm64, Linux x86-64 and Linux arm64 (at that push).
- **historian**: if a route like (b) ever lands without the member's words at the
  link, its first defect is a link failure with no cause (the first milestone tag
  after such a landing).
- **spec-warden**: blind readers change nothing in 4 or 5 of 5 (unscored unless the
  blind seat sits).
- **compiler-engineer**: about (b′), not adopted; scored if a later sitting builds it.

## The decision

Opened as `panel 266`: https://github.com/heroes-lang/heroes/issues/3066 (filed 2026-12-04 at about 01:21).

## Author's verdict

**Pending.** The decision is issue 3066 (`panel 266`), filed 2026-12-04 at about
01:21; its draft is `docs/panel/266-reports/decision-draft.md`. A yes ratifies R1 to
R3 and closes defect 2865 on them. It does not settle question 3: whether a build
that leaves out a member that does not compile here is the fallback refused on
2026-11-25 stays the author's word, and with it whether a later sitting builds
(b′) with (g) and amends panel 260's R5.

**The author's answer to question 3, 2026-12-04 at about 20:51** (the coordinator's question 2, put in BIG BANG's session; the author's *2b*, meant as: *no, leaving out a member that does not compile here is not the fallback refused on 2026-11-25; a later sitting builds that route*). So a later sitting builds (b′) with panel 260's per-member cache (g), its holes of disagreement 2 closed and the critic's shapes run, and amends panel 260's R5 there; that sitting's item is filed as its own issue the same evening. R1 to R3 themselves await the author's ratification on issue 3066, which this answer does not give.

**The blind seat sat, 2026-12-04, on the author's *1a*** (a paid run, 10 dollars for panels 266 and 267 together; 1.51 spent in all, this sitting's five sessions 0.7251; the panel skill's procedure, a free preflight with a refused key at cost 0, every transcript scanned clean, each session's `context:` answer *no*). Five readers were handed `clock.hero`, a correct program saying `layer`, and R2's message as the round prints it at exit 2 (a runtime copy's `hero_printing.c` cut at 64 KiB): **all five answer `change: none`** and name `heroes doctor` and the runtime's repair as the next step. **The spec-warden's prediction, 4 or 5 of 5 change nothing: HELD, 5 of 5.** Three readers note that removing the `layer` group would let the build pass, so R2's *nothing the program can change* is less exact than it could be (filed `adjacent` for the round after). Reports `266-reports/llm-ergonomist-1.md` to `-5.md`, briefs `266-briefs/blind/`.

**Ratified by the author's reading, 2026-12-06 at about 03:24** (in BIG BANG's session, after the coordinator listed decisions 3065, 3066 and 3072 as the open ones; the author's words, meant as: *I ratify everything*). A reading, not by delegation. R1 to R3 stand as written, the provisional mark lifted from `compiler/cli/layer_refused.hero`; question 3 stays as the author answered it on 2026-12-04 (*2b*), a later sitting building that route. Decision 3066 closes on the commit that carries this paragraph.

**Narrowed 2026-12-11 by panel 272's R6**, ratified by the author's reading that day at about 17:44 (decision
3245): R2 binds a link that needs the left-out member, told as the machine's, the member, where clang
stopped, clang's words and the level, at exit 2, never `internal error`, as panel 272's R3 words it; a build
whose link needs nothing of a member that does not compile here leaves it out and builds (panel 272's R1).
R1 and R3 stand. Landed with feature 3094 (`compiler/cli/layer_refused.hero`, `compiler/cli/layer_left.hero`).

## Scored at M-homed-issues' close, measured 2026-12-14

- **ffi-pragmatist: held.** R1 is `0b69cfce3`; the first ci.yml run whose head holds it is
  47509979194, head `089476783`, 2026-12-05T10:33:24Z (`git merge-base --is-ancestor`; its
  predecessor's head `9f9b90525` lacks R1). At that head `tests/harness/suite_runtime.hero` runs
  `keep_cups` (line 581), a skip only on Windows. The runtime shards' logs, read now: Darwin arm64
  (job 145642885650), Linux arm64 (145642885705) and Linux x86-64 (145642885799) each print
  `runtime: 15 passed, 0 failed` and no `SKIP runtime` line. The run was red elsewhere, never on the
  check.
- **historian: void.** The route that landed, (b′) with (g) at `c7173875c`, tells the left-out member,
  where clang stopped, the level and clang's words at the link (`compiler/cli/layer_refused.hero`), so
  the antecedent, a route like (b) landing without the member's words, never held.
- **compiler-engineer: falsified as worded**, held on the place. Panel 272 built (b′) with (g) and its
  R3 message, wider than the (b′) this seat priced; its landing `c7173875c` alone adds, by `git diff
  --numstat`, +1,156 and -302 lines in fifteen files, every one under `compiler/cli/`, and **+583 code
  lines** by `suite_layout.hero`'s `code_lines` (replicated in Python over `git show` of each file,
  the suite not run), past the 180 registered; none in lex, parse, check, ir or emit.
- **spec-warden** was scored above, *HELD, 5 of 5*. Nothing more is owed here.
