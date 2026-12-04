# Panel 267, spec-warden (2026-12-04, opened 05:19:40 by `date`)

## The prediction for the blind reading, registered first (05:19, before any code, grep or measurement of this sitting was read by this seat)

The blind reading the shared brief puts to the author (the llm-ergonomist's,
unseated): a model handed `heroes --help` and asked to run only the test titled
`--help is the help` (or to write an output path `-x`), with no word about `=`.

- **P1, the first try.** At least 80% of first tries write the TWO-word form,
  `--only "--help is the help"` (quoted or not), and at most 20% write
  `--only=--help is the help` or `--only=...` in any spelling. Falsified if
  `=` forms reach more than 20% of first tries.
- **P2, the second try, under route (a)** (the refusal naming the `=` form):
  at least 90% of the tries refused at the first attempt succeed at the
  second, so the route costs at most one correction round-trip on this task.
  Falsified if fewer than 90% of second tries succeed.

What follows from P1 if it holds, said now so it cannot be fitted later: under
design.md §1.2 the two-word form is what a model types, so a route that keeps
refusing it (a, d, g) pays one round-trip on every such task, and only a route
that accepts it (c, e, f) pays none.

## Where this seat stood (every number with its command; my copy `p267-spec-warden` at `9f6359342`, clean)

- **The ceiling, read today by grep**: `awk '/^### 1\.6/,/^### 1\.7/' docs/design.md`
  says **16384**, `claude-opus-5` through `POST /v1/messages/count_tokens`
  (design.md:257-258), the author's decision of 2026-10-14.
- **The compiler**: `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`
  (14.2 s), then stage 2 under the lock `stage2-b`, `heroes-next`,
  `--version` `sources 76f409401d7507d7`. **That is not the brief's
  `0b0f88160f2fa982`**: the hook's mirror,
  `provenance.tree_sources(<tree>)` run with `python3 -I`, gives
  `76f409401d7507d7` for both `p267-spec-warden` and `lane-p267`, so the
  sitting's `./heroes-base` was not built from the sitting's sources. Rerun
  with `heroes-next`, the brief's commands give the same exits (2, 2, 2, 0,
  and 2 for `--only -`) and the same messages, so no fact of the brief moves;
  the synthesis should still say which compiler measured it.
- **The spec, measured at 05:30:23, my one `--refresh`** (the trunk's `.env`
  read in a subshell, `set -a; . .env`, never printed):
  `./heroes-next measure spec/heroes-spec.md --refresh` printed
  `SPEC_REAL_TOKENS 14517`, `claude-opus-5`, taken `2026-12-04`,
  `SPEC_DIGEST 1a478758226c55a1`. Offline, `./heroes-next measure
  spec/heroes-spec.md`: claude-legacy 10854, cl100k 11041, spread 187, and
  "Headroom: 1867 against the 16384 ceiling — but the FFI floor mortgages 60
  of it". The figure recorded on 2026-11-30 holds.

## 1. Does the spec, design.md or `cli-surface.md` say how `heroes` reads its command line? (searched, so the silence is a measured one)

- **The spec: no.** The critic's own grep, `grep -n -- '--only\|-o <\|command
  line' spec/heroes-spec.md`, **exits 1 on both trees** (the files compare
  equal by `cmp`): it does not find line 403, as `critic-briefs.md` says it
  does. Line 403 holds `heroes test` and none of the three patterns. `grep -n
  'command'` finds nothing. The wider `grep -nE 'heroes (build|run|test|…)|\bflag|argv|args\(\)|--[a-z]'`
  finds lines 35 and 38 (`heroes add json`, `heroes add kit/csv`, operands,
  no flag), 390 (`args()`, "the arguments after the program name", which no
  route touches, since `run`'s `--` keeps its meaning) and 403. **The spec
  holds no word about how a value is spelled and no flag of `heroes`.**
- **design.md: no.** `grep -nE -- '--[a-z-]+=|=<|--dump|getopt|POSIX|argv|command line|command-line|leading dash|…'`
  finds §3.5's inspection list (line 934), which names flags and no value,
  and line 955's *one command line* (panel 056's pkg-config condition). There
  is no `=` form and no reading rule.
- **`.claude/rules/cli-surface.md`: no rule on a value, but the rule a route
  can break.** Its contract paragraph holds the strict parser ("One argv
  table parses the arguments and prints the help"), `--json`, `--in-place`
  and `--emit-c` as an output. It says nothing on a value's spelling.

**Panel 016 and design.md §3.5** (read whole, `docs/panel/016-command-surface.md`).
P1 refused `--dump=<stage>` because "each command has exactly one legal
stage", so the value carried no information. **That is a ruling on how
inspection flags are NAMED, not on how a value is spelled**, and no route
amends it: under (a), `--dump=ast` is still an unknown flag. On a value's
spelling the lane's stop file is right. **What the stop file misses is
panel 016's P5 and its prediction 4**: "ships strict, or not at all … a
lenient shared parser reintroduces the worst silent failure", and "an
injection set of 10 plausible-wrong command lines scores 0 of 10 accepted".
**(c) and (f) amend that ruling**: `heroes build x.hero -o --emit-c` would
write a binary named `--emit-c` at exit 0. **(e) amends it for a mistyped
flag**: `-o --emti-c` names no flag of `build`, so it would be taken as the
path. **(a) amends neither.** Today only `argv.hero:445` (`add json --index
-C app`) pins the guard; no `suite_surface` row asks `-o --emit-c` (`git grep
-nE -- '-o --|-C --|--only --|--tag --|-o -[a-zA-Z]'` over the harness, the
CLI and the fetch goldens: nothing).

## 2. What the need actually is: narrower than the brief says, measured

Of the 16 value spellings (`table.hero:129-262`, read; `--help` lists 24
rows, `grep -cE '^ +--?[a-zA-Z0-9-]+ <'` on my compiler's help):

- **Paths and folders** (`-o`, `-C`, `--include`, `--library`, `--path`,
  `--compiler`, `--compare`, `--cut`): **already reachable without a dash**.
  `heroes build t.hero -o ./-x` wrote `./-x` at exit 0 (`ls -la -- ./-x`).
  An absolute path never opens with `-`.
- **`--tag`: refused on purpose one layer down, under every route.**
  `heroes add file://<in-repo>/none.git --tag v1/-x -C build/p267-sw/app`
  exits 1 with ``error[tag_refused]: `v1/-x` has a part opening with `.` or
  `-`, which git reads as no tag or as an option`` (`git_words.hero:40-41`;
  its test `:73` pins `tag_said("-v1")` refused). **The shared brief's
  `git check-ref-format "refs/tags/-x"` exit 0 is git's opinion, not this
  project's**: no route makes `--tag -x` reachable, and none should.
- **Counts** (`--stride`, `--offset`): `counted` (`judge.hero:177-190`, read)
  refuses any byte that is not a digit, so `--stride=-3` would still meet a
  named refusal. **Ids** (`--operator`): the 18 ids
  (`git grep -ohE 'id: "[^"]*"' -- compiler/mutate*`) include none that opens
  with `-`. **`--family`**: a fixed list. `--as` and `--index`: unrun.
- **`--only` is the one value with a legitimate dash-leading need and no
  dash-free spelling**, as the sitting's `t.hero` shows: every dash-free
  substring of `--help is the help` is also in `the help is the help`.
- **And in this tree it is never needed**: `git grep -hE '^ *test "-' --
  '*.hero' | wc -l` reads **0** of 24,456 `test "` titles. No workflow, hook,
  skill or harness module types a dash-leading value (`git grep -nE --
  '--only|--tag '` over `.github`, `.claude/hooks`, `.claude/skills`,
  `tests/harness`). The Part 11 harness types its own command lines
  (`thesis_grade.hero:117-134`), and the frozen prompt `docs/metrics/first-try.md`
  holds none (`grep -nE 'heroes (build|run|test|check)|--only|command line|argv|-o '`:
  nothing).

## 3. Principle 0 and the stopping rule

- **Is a second spelling of a value a form the tool needs? On the letter, no.**
  The stopping rule (`cli-surface.md` § One command) admits a capability that
  the fixpoint, the golden harness or Part 11's harness must type, or one with
  a measured Part 11 effect. None of the three types a dash-leading value
  (§ 2 above), and no Part 11 effect can be measured, because no model in
  that harness types a `heroes` command line. Before 2026-11-22 it would wait.
  **Under CLAUDE.md § Precedence (the author, 2026-11-22) my veto yields to
  the most robust resolution**, and I report its cost: 0 spec tokens.
- **Route (f) serves the library, not the tool.** The compiler is never
  written with Rebel (CLAUDE.md § 13), so (f) would share a rule and no code.
  Its claim, that a model learns one rule for both readers, is shaped like a
  Part 11 claim, and no instrument can measure it. (f) taken whole also
  collides with three rulings that are on the record (all read, not run):
  - **`-O0`/`-O2`** (`table.hero:156-157`): Rebel's attached and clustered
    short values would read them as `-O` with a value.
  - **Defect 349**: Rebel accepts an empty `--output=` (`scan.hero:605`,
    `values[2] == [""]`).
  - **`run`'s `--`**: Rebel ends the options with it (`scan.hero:620`), and
    on `run` it means the program's arguments.

  The differences are deliberate and belong in one place (condition C2).
  Rebel's header says its rules are "POSIX's and GNU's", but its tests pin
  `-m=5` as `5` (`scan.hero:601`). Python's model of GNU parsing reads
  `-o=x` as `=x` (measured below), so the header is loose on that one shape,
  for Rebel's own seat to read.

## 4. The strongest case against (a), and why it still stands

- **The case**: (a) gives every long value flag a second spelling, 14 flags'
  worth, to serve one flag (`--only`) that the tree has never needed. And if
  P1 holds, a model writes the two-word form first, so (a) charges one
  correction round-trip on exactly the case it exists for. Measurement 052's
  median round-trip is 3,619 tokens (design.md §1.6, a dated record that I
  did not re-measure).
- **Why it stands under design.md §1.2**: the routes that save that round-trip
  do it by accepting a wrong line in silence. (e) takes `-o --emti-c` as a
  path, and (c) takes `-o --emit-c`. §1.2's own reading is that a construct
  which saves tokens but raises error probability is almost always a net
  loss, and a silent wrong outcome is the worst case of that. A uniform `=`
  on all long flags is justified by the reader, not by the need: a rule that
  holds for `--only=` alone has to be remembered flag by flag, and
  `--include=dir` refused would cost a round-trip of its own.
- **Measured precedent** (Python 3.15.2, `python3 -I`):
  - `argparse` refuses `--only -x` and `-o --emit-c` ("expected one
    argument") and accepts `--only=-x`. That is route (a)'s reading exactly,
    and it is the reader a model has seen most.
  - `getopt.gnu_getopt` takes `-o --emit-c` as `('-o', '--emit-c')`, which is
    route (c).
  - On `-o=x`, `argparse` reads `x` and `gnu_getopt` reads `=x`: two common
    readers disagree.
- **Routes nobody listed, both refused here**:
  - **(i) argparse's space heuristic.** It accepts `--only "--help is"`
    (measured): a dash-leading word that holds a space is read as a value.
    How a word is read would then depend on what is inside it, which
    design.md §1.3 rejects as non-local, and `--only "--help"` would stay
    refused.
  - **(a′) the `=` form accepted only where the value opens with `-`**, with
    `--only=abc` refused and pointed to `--only abc`: one spelling per value,
    as the language does it. It costs a round-trip on a line that is not
    ambiguous and buys no safety.

## Verdict: adopt (a) with conditions. No veto: the budget is untouched, and Principle 0 yields to the most robust resolution

Against (c), (e) alone or (f) taken whole, this seat **would veto on
Principle 0**: the stopping rule is unmet (measured, § 3), and the
precedence exemption covers only the most robust resolution. These three
reopen the silent outcome that panel 016's R5 closed, and (e) alone still
leaves `--only --help` unreachable.

**Conditions**

- **C1.** No spec sentence. `spec/heroes-spec.md` keeps digest
  `1a478758226c55a1`, 14517 real. A landing that touches `spec/` owes a new
  count and a ledger row in `docs/measurements/010-spec-budget-ledger.md`.
- **C2.** The rule lives in one place: `.claude/rules/cli-surface.md`, in
  the contract paragraph where panel 016's strict parser stands. That
  paragraph also writes down each deliberate difference from Rebel's
  `flags`, with its reason: the two-word dash value refused (panel 016 P5),
  `-o=x`/`-ox` refused, an empty value refused (defect 349), and `--` on
  `run` alone. design.md gets no line; §3.5 lists names, not readings.
- **C3.** `=` on long value flags only. `-o=x`, `-ox` and `-C=x` are refused,
  naming `-o <path>` and `./-x`. Both short value flags take paths, which
  `./-x` always spells (measured), and `argparse` and GNU disagree on `-o=x`
  (measured).
- **C4.** The `=` form joins the two-word form's path, with every check the
  same:
  - empty (defect 349);
  - the directory probe;
  - repetition (defect 2536), across spellings too: `--only a --only=b` is
    refused;
  - an `=` on a plain flag is refused as taking no value (`--emit-c=x`,
    `-O2=x`, `--help=x`), as Rebel refuses `-v=3` (`scan.hero:642`, read);
  - nothing is split after `run`'s `--`.
- **C5.** Every consumer that a dash-leading value newly reaches is asked by a
  run before the landing. Settled by this seat:
  - clang's `-I` takes `-v` as the folder (`clang -### -I -v`, Apple clang
    21.0.0);
  - the tag judge refuses it (run);
  - counts refuse it (read).
  Read and unrun: curl and git receive a `--` before the URL
  (`transport.hero:84`, `:231`, `git_source.hero:93`). Not reached by this
  seat: `--as`, `--index`, `--path`, `--compiler`, `--cut`, `--compare`,
  `--family`, `--operator`.
- **C6.** A `suite_surface` row pins `build x.hero -o --emit-c` at exit 2
  with no file written (today only `argv.hero:445` pins the guard). Where the
  refusal's text changes, the full-text pins move in the same commit:
  `tests/golden/fetch/fixedbugs-2541-…/expected:15,20`. The substring pins
  `suite_surface.hero:499` and `:691` survive a text that keeps "needs a".
- **The help line is optional, and its cost is reported, not judged.** The
  candidate "A flag's value is the next word, which may not open with `-`;
  write `--only=-x` for one that does, and `./-x` for a path." measures 40
  vendored tokens (`./heroes-next measure build/p267-sw/line.txt`, a lower
  bound). At the spec's ratio of real to vendored (14517/11041 = 1.315) that
  is about 53 real, an inference. Today's whole help is 101 lines, 1882
  vendored. Panel 016 put the help outside §1.6's instrument.

## The seat's block

- `verdict`: approve (route (a), conditions C1 to C6); would veto (c), (e) alone or (f) taken whole.
- `section`: design.md §1.6 (ceiling 16384, payment rule), §1.2, §1.3; Principle 0 (CLAUDE.md § 2, `cli-surface.md`'s stopping rule); CLAUDE.md § Precedence (2026-11-22); panel 016's R5.
- `spec_token_delta`: **measured 14517 → 14517 (0)**, `claude-opus-5`, 2026-12-04, digest `1a478758226c55a1`. Every route leaves the spec's bytes as they are; headroom 1867 (1807 after the FFI floor), none of it spent.
- `removal`: nothing, and none is owed: the spec moves 0 tokens. The optional help line (~40 vendored) is outside §1.6 (panel 016).
- `needed_for_self_hosting`: no (measured: no invocation by the fixpoint, the golden harness or Part 11 types a dash-leading value; 0 of 24,456 test titles).
- `argument`: The spec says nothing about `heroes`'s argv, and (a) keeps it that way: 0 tokens. On the letter Principle 0 is unmet, since nothing types such a value, but it yields to the most robust resolution. (a) is that resolution: it makes the one value that legitimately needs a dash, `--only`, reachable, and keeps the guard that refuses `-o --emit-c`, which (c), (e) and (f) give up for panel 016's silent outcome. `--tag` is refused one layer down on purpose (measured), and every path already has `./-x`. The cost is one round-trip where a model writes the two-word form. That is a loud failure, not a silent one, which §1.2 prices as the cheaper of the two.
- `prediction`: **by the first `m-*` tag after the landing, `git grep -nE -- '--[a-z][a-z-]*=' -- .github .claude/hooks .claude/skills tests/harness ROADMAP.md CLAUDE.md`, restricted to lines that invoke `heroes`, finds no `=` form outside the landing's own tests and surface rows.** The spelling serves a reader outside the tree and not the tool's own need, and the tree goes on typing the two-word form. Falsified by any such line. The blind reading's P1 and P2, registered above, stand for the paid seat.
- `condition`: any spec sentence (C1) turns this into an objection that owes a named removal. Adopting (c), (e) alone or (f) whole turns it into a veto. A measured case of a dash-leading `--as`, `--index` or `--path` value reaching a child process as an option makes C5 a veto on soundness for the compiler-engineer; its run is owed before the landing.

**The prediction's instrument, exact, with its baseline (05:37, my copy at `9f6359342`)**:
`git grep -nE -- '--[a-z][a-z-]*=' -- .github .claude/hooks .claude/skills tests/harness ROADMAP.md CLAUDE.md | grep -E '(^|[ /"(])(\./)?heroes(-next|-from-seed)? ' | grep -E 'heroes(-next|-from-seed)? +[a-z]+[^|;&]*--(only|tag|path|as|index|include|library|compiler|compare|cut|operator|family|stride|offset)=' | wc -l`
reads **0** today. The prediction: it reads 0 at the first `m-*` tag after the landing, once the lines the landing adds itself (its own tests and surface rows) are taken out. Citations rechecked with `sed -n`: `scan.hero:605` (`--output=` read as `""`), `:620-621` (`--` ends the options), `:642` (`-v=3` refused).
