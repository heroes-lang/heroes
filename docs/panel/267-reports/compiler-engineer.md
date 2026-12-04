# Panel 267, compiler-engineer (2026-12-04, started 05:19, written as it goes)

Seat: compiler-engineer, veto on soundness. Copy:
`.claude/worktrees/p267-compiler-engineer/` at `9f63593425c3`
(`git rev-parse HEAD`), clean but for this seat's logs and binaries.

## What was read

`compiler/cli/argv.hero` (576 lines by `wc -l`) and `compiler/cli/argv_told.hero`
(193) whole; `compiler/cli/table.hero` (486), its flag constructors and rows;
`compiler/cli/help.hero` (177) whole; Rebel's `flags.hero` header (lines 1-32)
and its scanner's `take`, `read_long`, `read_shorts` and tests
(`rebel/library/0.1.0/files/flags/internal/scan.hero:140-290`, `:600-630`);
panel 016 lines 40-70; design.md §1.1, §1.7, §1.12, §3.5.

## Build

- Seed: `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`, 12.54 s
  user, 13.0 s wall (zsh `time`), `--version` says `sources 6b0849574984312f`.
- Stage 2 under the lock: `lockf -k .../locks/stage2-b ./heroes build
  compiler/main.hero -o heroes-base`, exit 0, `real 178.76 user 132.97 sys
  34.86` (`/usr/bin/time -p`; real above user+sys, a second seat's stage 2
  waited on the lock beside it, so not a duration anyone should quote).
  `--version`: `sources 76f409401d7507d7`, not the sitting's `0b0f88160f2fa982`
  at the same commit: the key's `library` row is the COMPILING compiler's text
  (`compiler/emit/provenance.hero:10-12`), so a stage 2 built by the seed and
  one built by another stage differ by that row. Every behaviour below is the
  parser's, and the parser's modules are the commit's either way: the brief's
  script run with the sitting's `../lane-p267/heroes-base` printed the same
  commands and the same exits (`diff` of the two outputs' `$` and `exit` lines
  empty, `build/p267/brief-sitting.txt`).

## Baseline: the brief's commands and their neighbours, on `heroes-base`

`build/p267/brief.sh ./heroes-base` (a script in the copy's `build/`, kept with
its output `build/p267/brief-base.txt`). Exits:

| command | exit | what it says |
|---|---|---|
| `test t.hero --only "--help is the help"` | 2 | `--only` needs a text |
| `test t.hero --only=--help` | 2 | `test` does not accept `--only=--help` |
| `test t.hero --only -` / `--only=-` / `--only=` | 2 / 2 / 2 | needs a text / does not accept / does not accept |
| `test t.hero --only "help is the help"` | 0 | selects both titles |
| `build t.hero -o --emit-c` | 2 | `-o` needs a path; no file `--emit-c` written (`[ -e ./--emit-c ]`) |
| `build t.hero -o build/p267/-x` | 0 | `wrote build/p267/-x`: a dash inside a path is no dash at its start |
| `build t.hero -o=build/p267/-x` | 2 | does not accept `-o=...` |
| `build t.hero --emit-c=x` / `--include=<dir>` | 2 / 2 | does not accept |
| `build t.hero -o2` (a typo of `-O2`) | 2 | does not accept `-o2` |
| `run t.hero -- --only=-x -o --emit-c` | 0 | prints `1`: after `--` every word is the program's |

Two more, run by hand: `heroes test t.hero --only zzz` exits 2, *no test of
build/p267/t.hero has `zzz` in its title*, so a text that selects nothing is
already refused; and clang reads `-o=x` as getopt does: `clang -c c.c -o=y.o`
exit 0 wrote a file named `=y.o` and no `y.o` (`ls`).

## The `--tag` case is closed by a rule the brief did not cite

`heroes add file://../git/yaml --tag <t> -C .` on a fixture made in
`build/p267/fx/` (a repository holding `load.hero` from
`tests/golden/fetch/add-a-git-source.case`, tagged `v0.3.1`; output kept in
`build/p267/add-base.txt`):

- `git tag -- -x` exits **128**, *fatal: '-x' is not a valid tag name*
  (git 2.56.1): `git check-ref-format refs/tags/-x` says yes, `git tag` says
  no. The ref was made with `git update-ref refs/tags/-x HEAD`, exit 0, and
  `git ls-remote -- . refs/tags/-x` lists it.
- `--tag v0.3.1`: exit 0, `added yaml v0.3.1`. `--tag -x`: exit 2, *`--tag`
  needs a tag*. `--tag=-x`: exit 2, does not accept. `--tag ./-x`: exit **1**,
  `error[tag_refused]: ./-x has a part opening with . or -, which git reads as
  no tag or as an option`.

That refusal is `compiler/fetch/git_words.hero:7-13` and `:23-49`
(`tag_said`), panel 235's R9: *no part opening with `.` or `-`*. So **no route
makes `--tag -x` reachable**: under (a) `--tag=-x` reaches `tag_said` and is
refused at exit 1, and (g)'s `--tag refs/tags/-x` has the part `-x` and is
refused the same way. The brief's safety fact (the tag after `--`) is true and
is the second wall; the first is the tag rule.

## Which of the 16 spellings can need a value that opens with `-`

Read from each value's consumer (the `value_of`/`values_of` call sites, `grep
-rn 'value_of(inv\|values_of(inv' compiler`):

| spellings | value | can it open with `-`? | dash-free spelling today |
|---|---|---|---|
| `-o` ×3, `-C` ×3, `--path`, `--include` ×3, `--library` ×3, `--compare`, `--cut`, `--compiler` | a path or a folder | yes, a file named `-x` | `./-x` (`-o build/p267/-x` wrote it, above) |
| `--tag` | a tag | refused by `git_words.tag_said` | none needed |
| `--as` | an entry's name | no: `compiler/module/entry_name.hero` `shaped`, a lowercase letter first | none needed |
| `--index` | an address | no: `https://` or `file://` (`compiler/fetch/address_form.hero:39-68`) | none needed |
| `--family` | one of seven names | no (`table.hero`'s `what`) | none needed |
| `--stride`, `--offset` | a count | no: `compiler/probe/judge.hero:180-190` `counted` reads digits only, `-1` refused | none needed |
| `--operator` | an operator id | no: the 18 ids (`grep -o 'id: "[^"]*"' compiler/mutate/*.hero`) open with a letter | none needed |
| `--only` | a substring of a test's title | **yes** | **none**: `--only "help is the help"` selects both titles |

**One spelling of sixteen, `--only`, has a value that can open with `-` and no
dash-free way to write it.** Every path flag has `./`. That is the measured
size of defect 2575.

Every consumer that hands a value to another program hands it where the
program cannot read it as an option: `-I`, dir and `-L`, dir as two words
(`compiler/cli/compiling.hero:106-109`, `compiler/cli/link.hero:176-177`, so
clang takes the next word whatever it is), `-o`, path likewise, git and curl
after `--` (`compiler/fetch/transport.hero:8-11`, `:84-85`, `:231`;
`git_source.hero:93`), mutate's `--compiler` as a program's path. So dropping
the dash guard for a value opens no option injection that I found; the search
was those call sites, not every `process.run`.

## Route (a), built in the copy

Where it lands: `compiler/cli/` alone, three modules. No lexer, parser,
checker, IR or emitter line moves; it is no construct of the language, so
design.md §1.7's core/sugar question does not reach it (Part 5's table lists
language constructs, and the command line is §3.5's).

What was written (`git diff` in the copy, kept as it stands there):

- `argv.hero`: a record `Written` and `written(arg)`, the word split at its
  first `=`; the flag looked up by the part before it; a value after `=`
  refused where the flag takes none or is short; the dash guard kept on the
  next word, its refusal split from the missing-word one; the empty check
  (defect 349) moved below both, so `--only=` is refused as `-o ""` is; the
  directory refusal names `wanted.spelling` (it printed the word as written
  plus the value, which for `--include=/x` would read `--include=/x /x`); and
  `unheld`, the non-UTF-8 teller, reads the value of `--only=<bytes>` as a
  value. Without that last change it would fall through to *the name of
  `--only=caf<0xE9>` is not UTF-8 ... rename it*, a false message (read from
  `argv.hero:279-290` at base: the value branch asks only `given[at - 1]`; an
  inference from the code, not a run).
- `argv_told.hero`: `value_dashed` (the next word opens with `-`: names the
  `=` form for a long flag, `./` for a short flag's path or folder),
  `attached_refused` (`--emit-c=x`, and `-o=x`), `long`.
- `help.hero`: two rows after `--version · --help`, the form and `./-x`.
- Tests (not counted by the ceiling): one asked of every flag of the table,
  each long value flag given `=-x`, `=a=b`, `=` and `-x` as the next word, each
  other flag given `=x`, with the counts asserted (18 long rows and 6 short
  rows of value flags); the defect's own words; `-o --emit-c`; `-o=x`;
  `--emit-c=x`; `--include=/ghost`; `--only=a --only b` refused as repeated;
  `fmt --write=x` told as retired; `run x -- --only=-x -o=y` passing both words
  on; and two `unheld` cases.

**Lines, by the instrument the ceiling is judged with** (`.claude/hooks/ceiling.py`'s
`code_lines`, the mirror of `suite_layout.hero`'s, run on the base copies and
the edited files, `build/p267/codelines.py`):

| module | base | route (a) | added | ceiling |
|---|---|---|---|---|
| `compiler/cli/argv.hero` | 272 | **305** | +33 | 300 (`CEILING`, no `DECIDED` row) |
| `compiler/cli/argv_told.hero` | 110 | 129 | +19 | 300 |
| `compiler/cli/help.hero` | 111 | 115 | +4 | 300 |
| total | 493 | 549 | **+56** | |

`git diff --numstat`: argv.hero +158 -24 (most of it the test), argv_told.hero
+24, help.hero +4. **`argv.hero` crosses its ceiling by 5 lines.** A landing
moves something out along a seam the file already has: `unheld` and `unasked`
(the non-UTF-8 teller, `argv.hero:243-297` at base) are self-contained and
read the parser only through `parse` and `value_of`.

**Found beside it, not caused by it**: `compiler/cli/argv.hero` at
`9f6359342` is not canonical by its own tree's formatter. `heroes fmt
--in-place` on an untouched copy reflows the `refusals` list of the feature
2441 test (line 544 on), with my stage 2 and with the sitting's
`../lane-p267/heroes-base` alike (`cmp` differs at line 544 both times);
`table.hero`, `verbs.hero`, `argv_told.hero` and `help.hero` are canonical. The
formatter moved at `406e477e3` (defect 2881, an argument whose own line passes
the width) after `argv.hero` was last written at `a84c1cd84`. Whoever lands
any route here pays that reflow in the same diff, and the `canonical` suite
should read it red on this round: **unrun**, the suite was not run.

### Route (a), run

Stage 2 of the edited tree under the lock: `./heroes-base build
compiler/main.hero -o heroes-a`, exit 0, `sources 740a53937ab8b395`
(`build/p267/stage2-a.log`). `./heroes-base check compiler/main.hero` on the
edited tree: no diagnostic, `real 17.38` beside other seats' builds.

The brief's script on `heroes-a` (`build/p267/brief-a.txt`):

| command | base | (a) |
|---|---|---|
| `test --only "--help is the help"` | 2 | 2, now naming `--only=--help is the help` |
| `test --only=--help` | 2 | **0**, `ok "--help is the help"`, 1 test |
| `test "--only=--help is the help"` | 2 | **0**, the one title |
| `test --only -` / `--only=-` | 2 / 2 | 2 / **0** (the title holding `-`) |
| `test --only=` | 2 | 2, *needs a text, and was given an empty one* (defect 349's words) |
| `test --only "help is the help"` | 0, both | 0, both |
| `build -o --emit-c` | 2 | 2, no file `--emit-c` (`[ -e ]`), now naming `-o ./--emit-c` |
| `build -o=build/p267/-x` | 2 | 2, *`-o` takes its path as the next word, never after `=`* |
| `build --emit-c=x` | 2 | 2, *`--emit-c` takes no value, and `--emit-c=x` gives one* |
| `build --include=<no dir>` | 2 | 2, *`--include build/p267/no-such-dir` names no directory* |
| `build --include=build/p267/-dir` | 2 | **0**, `wrote build/p267/t2.bin` |
| `build -o2` | 2 | 2 (unchanged) |
| `run t.hero -- --only=-x -o --emit-c` | 0, prints `1` | 0, prints `1`: `run`'s `--` unchanged |

Non-UTF-8 (`build/p267/nonutf8.txt`, the byte `0xE9` from zsh's `$'\xe9'`):
`test --only=caf<E9>` was *`test` does not accept* on base and is *the value
of `--only`, `caf<0xE9>`, is not UTF-8* on (a), the same words the two-word
form gets on both.

`heroes add` on the fixture (`build/p267/add-a.txt`):

- `--tag=-x`: exit **1**, `error[tag_refused]` (the tag rule, above);
  `--tag=v0.3.1`: exit 0, the catalogue written with the commit
  `b8fc554d...`.
- `--tag -x`: exit 2, and **the message now offers `--tag=-x` for a tag that
  opens with `-`, which the next run refuses at exit 1.** A refusal that names
  a form its own consumer refuses is a false lead: design.md §4.17 asks a
  message to be fixed *in one turn, without opening anything*, and this one
  costs two. The same is true of 6 of the 14 long spellings: `--tag`, `--as`,
  `--index`, `--family`, `--stride`, `--offset` (the table above), and of
  `--operator`, whose placeholder is wrong (below).
- `--index=-x` and `--index=--upload-pack=touch_pwned`: exit 1,
  `error[source_refused]: ... is a path and no address`, naming `file://./`;
  nothing reaches git or curl, and no file `touch_pwned` was made (`ls`).
- `--as=-x`: exit 2, *the entry of `file://../git/yaml` has no name a `use`
  writes ... give one with `--as`*, when `--as` was given. **That message is
  wrong on base too**: `--as 9x` and `--as Bad` with a git address print the
  same words at exit 2 (`compiler/fetch/add_wanted.hero:166-171`), where
  `--path ../git/yaml --as 9x` names `9x` correctly. An adjacent defect,
  unfiled (no GitHub write from this seat).

**Found beside it**: `--operator` takes an operator's id and the help shows
`--operator <path>` (`heroes --help`; `table.hero`'s mutate row uses
`valued`, whose placeholder is `path`), the misdescription panel 179 made
`named` for (`table.hero:63-66`). Any per-placeholder rule, (a)'s hint
included, reads it as a path. Adjacent, unfiled.

## The other routes, against the dash guard and `run`'s `--`

**What the dash guard is for.** `argv.hero:171-173` at base refuses the word
after a value flag where it opens with `-`. Read with the table, it catches
one mistake: **the value forgotten**, the next word a flag. That mistake is
the one a model makes (`heroes build x.hero -o --emit-c`, or cargo's habit,
`-o --release`). Every route that weakens the guard turns that refusal into a
file written under a flag's name at exit 0, which is the shape panel 016's
guess ledger counted as the worst there is (*`fmt --write` read as "write the
output somewhere", which destroys a file while exiting 0*,
`docs/panel/016-command-surface.md:38-42`). The guard is also STRICT, the first
of the three properties `argv.hero:6-10` exists to guarantee.

- **(c), the next word whatever it opens with** (Rebel's `flags`): drops that
  refusal for all 24 rows. `-o --emit-c` writes a file named `--emit-c`.
  Nothing it buys is out of (a)'s reach. **Veto** (soundness of the tool's
  contract: a plausible mistake made silent).
- **(e), the next word unless it is a flag of this command**: keeps
  `-o --emit-c` refused and lets through every flag of another command or of
  another tool: `-o --release`, `-o --only`, `-o --emti-c`. Its reading of a
  word rests on the table, a premise about the world in the sense of
  `.claude/rules/module-shape.md` § A narrowing asks the value: a flag added
  later changes what an old line meant. Built and run below. **Veto**, for
  the same reason as (c), on a narrower set.
- **(h), an attached short value, `-ofile`**: `-o2`, the plausible typo of
  `-O2`, refused today at exit 2 (measured above), would write the artifact to
  a file named `2`; `-Capp` and `-C=app` would split two ways. And `-o=x` is
  read two ways in this project's own world: clang wrote `=y.o` for `-o=y.o`
  (measured), Rebel reads `y.o` (`scan.hero:270-273`). **Veto** on `-ox`;
  `-o=x` refused with a message naming `-o x` (built as such in (a)).
- **(b), `--` ends the flags**: does not reach defect 2575 at all, which is
  about values: under (b) a value still has to stand before `--`. It reaches
  operands, and every operand found has a dash-free spelling or cannot open
  with `-`: `heroes check ./build/p267/-x.hero` exit 0 where `check -x.hero` is
  refused (measured), `add`'s package is an entry's name or an address, and
  `doc`'s module the same. The one operand left is `heroes new`'s folder:
  `new My-App` makes a folder (exit 0) and `new ./-y` is refused, *a name
  holding `/` or `\` names a folder inside another* (measured), so a program
  folder named `-y` cannot be made by `heroes new` at all. Not 2575, and not
  worth a second meaning of `--` beside `run`'s, which the CI, the hooks and
  every run of the net rest on. **`--` stays refused on a command that runs
  nothing**, its message unchanged (`argv.hero:130-134`).
- **(g), dash-free spellings, no new form**: complete for every path flag
  (`./`, measured on `-o`, `--include`, `-C`); moot for `--tag`, `--as`,
  `--index`, `--family`, the counts and `--operator`, whose consumers refuse a
  leading `-` anyway; and **impossible for `--only`** under its substring
  rule, which is the defect: no dash-free text selects `--help is the help`
  and not `the help is the help`. (g) needs a second matching rule for
  `--only` (anchored or exact), a new form in that flag's value language,
  which is no cheaper than (a) and serves one flag.
- **(d), the message alone**: leaves `--only`'s case unreachable; (a)
  contains it.

### The compiler's own tests on route (a), and a red that is not (a)'s

`./heroes-a test compiler/main.hero` on the (a) tree: **2435 tests, 1
failed**, exit 1, `real 516.55 user 375.05 sys 123.82` beside other seats'
builds (`build/p267/owntests-a.txt`). Every argv, argv_told and help test
passed, the new one included (`ok "a long flag takes its value after =, ..."`).
The one failure is `compiler/module/reading.hero:567`, *a file the system
refuses to read is told with the read's own reason (defect 2586)*, a module
route (a) does not touch. Run alone, `--only "refuses to read is told"`, it
fails the same way on the (a) tree (`real 105.41`) **and on the base tree**
(the three modules put back, `./heroes-base test ... --only ...`, 3 tests, 1
failed, `real 194.56`). So it is red at `9f6359342` on this Mac, before any
route: adjacent, unfiled, for the coordinator.

### Route (e), built and run

`build/p267/argv.e.hero`: the guard's `starts_with_dash(given[at + 1])`
becomes `flag_word(command, word: ...)`, true for a flag of this command,
`--`, `--help` and `-h`. **+9 code lines** (272 to 281), no message changed.
Built under the lock as `heroes-e` (`sources 1ba6d3493a7f05e5`,
`build/p267/stage2-e.log`) and run in `build/p267/e-run/`
(`build/p267/e-run.txt`):

| command | base | (e) |
|---|---|---|
| `build t.hero -o --release` | 2, needs a path | **0, `wrote --release`** |
| `build t.hero -o -O3` | 2, needs a path | **0, `wrote -O3`** |
| `build t.hero -o --emit-c` | 2 | 2 |
| `build t.hero -o --` | 2 | 2 (`--` kept in the exclusions by hand) |
| `test t.hero --only --sanitise` | 2, needs a text | 2, *no test of ../t.hero has `--sanitise` in its title* (the right exit, the wrong mistake named) |
| `test t.hero --only "--help is the help"` | 2 | 0, the one title |

`ls -A` after the (e) runs: `--release -O3 build`. **Two plausible mistakes,
a cargo habit and a typo of `-O2`, each a file written under a flag's name at
exit 0.** (c) is (e) with the exclusions removed, so it writes those two and
`--emit-c` as well; that is read from the code, (c) was not built.

**No test pins what (e) and (c) give up**: a search of the harness's rows
and of every word list in `compiler/` and `tests/harness/` for a value flag
followed by a word opening with `-` finds only `argv.hero:368` (after `run`'s
`--`) and the harness's own generator (`grep -rnE '"(-o|--only|...)", "-'`);
the two harness pins of the missing value are the flag at the end of the line
(`suite_surface.hero:499`, `:691`). The full run of the compiler's own tests on
the (e) tree is below.

### Route (f), priced by what it would break (not built)

Rebel's `flags` declares POSIX's and GNU's rules (`flags.hero:11-16`). Set
against `heroes`'s table and its pins, rule by rule:

| Rebel's rule | what it does to `heroes` | pinned at |
|---|---|---|
| `--name=value` | route (a); no refusal lost | the new test |
| `--output=` reads `""` (`scan.hero:605`) | undoes defect 349 for the `=` form: an empty value reaches the writer | `argv.hero:416-461`, `tests/harness/shell.hero:2129-2141` |
| an option's value is the next word whatever it is (`scan.hero:616`) | route (c): `-o --release`, `-o -O3`, `-o --emit-c` write files at exit 0 | none (above) |
| `-nvalue`, `-n=value` (`scan.hero:270-273`) | route (h): `-o2` writes `2`; `-o=x` reads `x` where clang reads `=x` | none; `-o2` refused today, measured |
| short options are one character, `-O0` is `-O` and `0` | the six `-O0`/`-O2` rows (`build`, `run`, `test`) become one `-O <level>` flag, or stay an exception to the one rule | `suite_surface.hero:506-510` |
| `--` ends the options | route (b): a second meaning beside `run`'s, or `run`'s kept and the rule not one | `argv.hero:112-141`, `:367-373`, `:409-414`, `:552`; `suite_surface.hero:504-505` |

So "one rule for both" is (a) plus three refusals given up and the `-O`
spellings rewritten. The only rule the two can share without losing a refusal
is the `=` form. **The differences are deliberate and have a reason**: Rebel's
`flags` reads a program's command line for users who expect getopt, while
`heroes` is the command a model types, and its parser exists to be STRICT
(`argv.hero:6-10`). Where to write it: `argv.hero`'s header, beside the three
properties, naming Rebel's reading and the three refusals it keeps; the
compiler takes nothing of Rebel's code either way (`.claude/rules/rebel.md`
§ The compiler does not use the library to write itself), so *one rule* could
only ever be two implementations agreeing.

The full run on the (e) tree (`build/p267/owntests-e.txt`): **2434 tests, 1
failed**, the same `reading.hero:567` and nothing else; every argv test passed
with the guard narrowed to the table. **So the refusal of `-o --release` is
held by no test in the tree today**: a later edit could make (e) by accident
and every gate would stay green.

### Route (a), refined: the hint only where it is true, and the missing pin

Put in the tree as `a2` (`build/p267/argv.a2.hero`, `argv_told.a2.hero`,
`table.a2.hero`):

- `value_dashed` names the `=` form only where the flag's placeholder is one a
  value opening with `-` can be (`DASH_TAKEN`: `path`, `folder`, `text`), so
  `--tag -x`, `--index -C`, `--as -x` and the rest are told what they were told
  at base, never a form the next run refuses;
- `--operator`'s row becomes `named(..., placeholder: "id")`, and `id` joins
  `READ_PLACEHOLDERS` (`with_article` gives *an id*): `table.hero` stays at
  **413**, its `DECIDED` ceiling, the row fitting one line;
- the test now also refuses `-o --release`, `-o -O3`, `-o --emit-c`, `-o --`,
  the pin (e) showed missing.

Lines by `code_lines`: `argv.hero` **305** (+33), `argv_told.hero` **143**
(+33), `help.hero` **115** (+4), `table.hero` 413 (+0); **+70** over the four
modules. The seam that brings `argv.hero` back under 300: `unheld` and
`unasked` with their comments count **56** (`awk` of the block between its
first comment and `## Tests`, then `code_lines`), so a module of their own
leaves `argv.hero` at about 249 and adds a header of a few lines; that split
was counted, not built.

Built under the lock as `heroes-a2` (`sources 4af30d12149e5ee9`,
`build/p267/stage2-a2.log`): `heroes --help` shows `--operator <id>` and the
two `values:` rows; `add ... --tag -x`, `--as -x`, `--index -C .` are told
with no form named (`build/p267/add-a2.txt`).

### And a third pass: a flag of the command after a value flag is the value forgotten

On `heroes-a2`, `-o --emit-c` was told *or `-o ./--emit-c` for a path that
opens with `-`*: a hint that writes a file under a flag's name, the very
mistake the guard is for. The lane's stop file had asked for the form only
*where the next word is no flag of the command*
(`.claude/worktrees/rebel-scratch/logs/b41/cli/2575-stopped.md`). So in `a3`
the **wording** asks the table and the **reading** never does: the next word
opening with `-` is refused either way, and where it is a flag of this command
(its spelling, or its spelling and `=`) the message says *is a flag of
`build`* and names no form. Built as `heroes-a3` (`sources
0200ab422d790b05`, `build/p267/stage2-a3.log`); the brief's script reads the
same exits as on `a2` (`diff` of `$` and `exit` lines empty):

- `-o --emit-c`: *`-o` needs a path, and the word after it, `--emit-c`, is a
  flag of `build`: `heroes build <file.hero> -o <path>`*, exit 2;
- `-o --include=foo`: the same, *is a flag of `build`*, exit 2;
- `-o -x`: *... opens with `-` and is read as a flag: ..., or `-o ./-x` for a
  path that opens with `-`*, exit 2;
- `-o --release`: exit 2, told as `-o -x` is, and no file written (`ls -A` in
  `build/p267/e-run/`: `build` alone).

**Final cost of route (a), by `code_lines`**: `argv.hero` 272 → **305**,
`argv_told.hero` 110 → **149**, `help.hero` 111 → **115**, `table.hero` 413 →
413: **+76 code lines** in four modules of `compiler/cli/`, `argv.hero` 5 over
its ceiling until the 56-line `unheld` seam moves out. `git diff --numstat`:
+174 -23, +50 -1, +4, +1 -1 (the rest is the test). Pins that move: **one**,
`argv.hero:445-448` (in the module); **none** in the harness
(`suite_surface.hero:482`, `:499`, `:536`, `:691` and `shell.hero:2140` are an
unknown flag, a value missing at the end of the line, the help's substrings
and an empty value, each told as at base).

### The final route (a) against the judges that read it

- The compiler's own tests, `./heroes-a3 test compiler/main.hero`: **2435
  tests, 1 failed**, `real 549.95`, the failure the base's own
  (`reading.hero:567`); the new test passed (`build/p267/owntests-a3.txt`).
- The `surface` suite, `./heroes-a3 run tests/harness/main.hero -- ./heroes-a3
  surface`: **476 passed, 0 failed**, exit 0, `real 253.89`
  (`build/p267/surface-a3.txt`). So the harness's pins of the parser's words
  hold as they stand, a run and not a reading.
- The net's own defect 349 test, `HEROES_COMPILER=./heroes-a3 ./heroes-a3 test
  tests/harness/main.hero --only 'an empty `-o` is refused'`: 1 test, passed
  (`build/p267/net349-a3.txt`).

Not run: the whole net, `records`, `canonical` and the census; nothing here
changes what the checker refuses.

## The sitting's five questions, from this seat

1. **One rule with Rebel's `flags`?** The `=` form only. The other three of its
   rules each give up a refusal `heroes` holds (table under (f)), and the
   `-O0`/`-O2` spellings would have to become `-O <level>`. The difference is
   deliberate and should be written in `argv.hero`'s header beside STRICT.
2. **`--` on a command that runs nothing**: refused, as today, with today's
   message. It reaches no value, and no operand found needs it but a program
   folder named `-y` that `heroes new` cannot make by any route.
3. **Under (a)**: `-o=x` is refused, naming `-o <path>` (built: *takes its
   path as the next word, never after `=`, which getopt and clang read as part
   of it*); its value is neither `x` nor `=x`, because clang reads `=x`
   (measured) and Rebel reads `x`; `-ox` does not exist and must not, since
   `-o2` is a typo of `-O2`. A short flag's path or folder is written `./-x`,
   complete for all six short rows (every one is `-o` or `-C`).
4. **Scope**: flag values only. Every operand found has `./` or a reader that
   refuses a leading `-`.
5. **Does the refusal name the `=` form?** Only where the flag's reader takes
   such a value (`path`, `folder`, `text`), and never where the next word is a
   flag of the command. Pins that move: one, inside `argv.hero`; the harness's
   none (`surface` 476 and 0 on the final build).

## Verdict

- `verdict`: **approve route (a), with conditions** (adopt with conditions).
  **Veto (c), (e) and (h)**, and (f) taken whole. (b) refused as unneeded;
  (d) and (g) are contained in (a) and cannot reach `--only`.
- `section`: design.md §1.1 (simplicity sets the ceiling; comprehension
  decides), §3.5 (the tool is one command), §4.17 (a message is fixed in one
  turn); `.claude/rules/cli-surface.md` § One command (one argv table).
  **design.md does not cover how a command line spells a value, nor the
  parser's strictness**: the vetoes stand on `argv.hero:6-10`'s STRICT
  property (panels 016, 020, 055, 056) and on panel 016's guess ledger
  (`016-command-surface.md:38-42`), the measurable thesis (design.md Part 0)
  carried from programs to the tool by those panels, not by the document.
- `implementation_cost`: +76 code lines by `code_lines`, all in
  `compiler/cli/`: `argv.hero` 272→305 (over 300 by 5 until `unheld`'s 56
  lines move to a module of their own), `argv_told.hero` 110→149, `help.hero`
  111→115, `table.hero` 413→413. No lexer, checker, IR, ownership or emitter
  line. Pins moved: one in-module test.
- `needed_for_self_hosting`: **no**. The compiler builds itself with no value
  opening with `-`.
- `argument`: (a) is tool surface, not language: four modules of
  `compiler/cli/`, +76 lines measured, no refusal lost (`surface` 476/0, own
  tests green but a base-red test). The strongest case against it is its
  reach: of 16 value spellings only `--only` has a value that can open with
  `-` and no dash-free spelling; paths take `./`, and `--tag`, `--as`,
  `--index`, counts, families and ids are refused by their own readers
  (`--tag=-x` reaches `tag_refused`). It survives because every other route
  either needs a new matching rule for `--only` (g) or gives up a refusal:
  (e), built, wrote `--release` and `-O3` at exit 0 where base refused both;
  (c) does more; (h) makes `-o2` a file. Those I veto.
- `prediction`: if route (a) lands under the conditions below, then at
  **M-rebel-packages-manager's tag** the four modules plus the one `unheld`
  moves into total **at most 1,000 code lines** by `suite_layout.hero`'s count
  (906 at `9f6359342`, 982 measured here), every one at or under its ceiling,
  and **no row of `tests/harness/suite_surface.hero` and no line of
  `tests/harness/shell.hero` is edited by the landing's commits** (`git log
  -p` of the landing, filtered to those two files, empty). Falsified by either.
- `condition` (what would change this verdict): toward refusing (a), the
  ergonomist's blind reading, unrun here, showing models writing `-o=x`, or
  making more first-try mistakes with the `values:` rows in the help than
  without; or a consumer found that hands a value after `=` to another
  program where it can be read as an option (searched: the `value_of` and
  `values_of` call sites, not every `process.run`). Toward lifting a veto: a
  correct command line the guard refuses that has no other spelling once (a)
  stands; none is known.

## Conditions on adopting (a)

1. The guard on the next word stays for all 24 rows, reading the word alone
   (opens with `-`), never the table; and a test pins it with words that are
   no flag of the command (`--release`, `-O3`), which no test does today
   ((e)'s full run passed every test but the base's red one).
2. `=` is read on long flags only. `-o=x` and `-C=x` are refused naming the
   next-word form; `-ox` stays an unknown flag.
3. The refusal names `--flag=<value>` or `./` only where the flag's reader
   takes a value opening with `-` (`path`, `folder`, `text`), with a test that
   fails on a placeholder nobody classified (the article test's mechanism,
   `argv_told.hero:151-178`), and never where the next word is a flag of the
   command; `--operator`'s placeholder becomes `id`.
4. Defect 349 holds for the `=` form: `--only=` is refused as `-o ""` is.
5. `unheld` reads `--flag=<bytes>` as a value; the directory refusal names
   the flag, not the word.
6. `run`'s `--` unchanged, and `--` refused elsewhere as today.
7. `argv.hero` back under 300 by moving `unheld` and `unasked` out, not by a
   `DECIDED` row; and its header states the three deliberate differences from
   Rebel's `flags`.
8. The help shows the form (two rows, built).

## Found beside the question, for the coordinator (unfiled: no GitHub write here)

- `compiler/cli/argv.hero` is not canonical at `9f6359342` under its own
  tree's formatter (reflow from line 544, after `406e477e3`); the `canonical`
  suite unrun.
- `compiler/module/reading.hero:567`'s test (defect 2586) fails on the base
  tree on this Mac, alone and in the full run.
- `compiler/fetch/add_wanted.hero:166-171`: a git address with `--as 9x`
  is told *has no name a `use` writes ... give one with `--as`*, the given
  name never named.
- `--operator <path>` in the help for an operator's id (`table.hero`'s
  mutate row, `valued`).
- The brief's premise that a tag opening with `-` is a value someone needs:
  `git tag -- -x` refuses it (exit 128, git 2.56.1), and panel 235's R9 tag
  rule refuses it in `heroes` whatever the parser does.

The copy `.claude/worktrees/p267-compiler-engineer/` holds the final route
(a) in its tree (uncommitted), the base and variant files under
`build/p267/`, and the binaries `heroes-base`, `heroes-a`, `heroes-a2`,
`heroes-a3`, `heroes-e`.
