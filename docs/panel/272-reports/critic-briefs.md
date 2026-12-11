# Panel 272, completeness critic, FIRST PASS (the briefs, before any seat)

Begun 2026-12-11 at 00:59:47 CET (`date`), in the sitting's worktree
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-272`, HEAD `792b884f2`
(`git rev-parse HEAD` = `origin/main` = `792b884f21444abefe2ea9e2ef0227948e3b8b1b`), its compiler
`./heroes` (`--version`: `heroes 0.7.0`, `sources 0d8e35f037428249`). Read: the skill's § 3c, `00-shared.md`,
the five seat briefs, `blind/`, and the preparer's report `blocking-268/panel-272-prep.md`. No paid run,
no `claude -p`, nothing on GitHub but `gh issue view` reads, no full suite. Written as I go.

Verdicts: **VERIFIED** (the command), **FALSE** (the command and what it printed), **UNVERIFIABLE** (why).

## 1. The tree

- HEAD `792b884f2`, `origin/main`: **VERIFIED** (`git rev-parse HEAD`, `git rev-parse origin/main`, both
  `792b884f21444abefe2ea9e2ef0227948e3b8b1b`).
- Defect 3236's repair `b6da33a13` in the tree: **VERIFIED** (`git merge-base --is-ancestor b6da33a13 HEAD`
  exit 0; its subject names defect 3236).
- `git status --short` empty when begun: **UNVERIFIABLE** now (a past state); at 00:59 it reads only
  `?? docs/panel/272-briefs/`, consistent with it.

## 2. Where it comes from (00-shared.md)

- Feature 3094 open, milestone M-homed-issues, filed 2026-12-04, one comment of 2026-12-07 against
  `7706806e5`: **VERIFIED** (`timeout 60 gh issue view 3094 --json title,state,milestone,createdAt,comments`:
  `OPEN`, `M-homed-issues`, created `2026-12-04T19:55:53Z`, 1 comment `2026-12-07T12:26:11Z`, its body
  opening *Re-checked 2026-12-07 against 7706806e519ce9f3...*).
- The author's *2b* at panel 266's line 178, under § Author's verdict: **VERIFIED** (`grep -n '^#'` puts
  `## Author's verdict` at :169; `grep -n 2b` hits :178 and :182). R1 to R3 ratified at :182, 2026-12-06:
  **VERIFIED**.
- § What a veto compels at :131-133: **VERIFIED** (`sed -n 128,136p`).
- `266-reports/compiler-engineer.md` 465 lines; § 9 at :308; § 10 *stage C*; § 4 holds *defines it
  nowhere* (:86); § 2 the (h) veto (:44): **VERIFIED** (`wc -l`, `grep -n '^#'`, `grep -n 'defines it
  nowhere\|(h)'`). The range *§ 9, lines 308-343* stops inside § 9, which runs to :355; :336-343 is the
  sentence proposing `-fsyntax-only`, so the range is the argument and its answer; acceptable.
- `critic-reports.md` 187 lines, § 1 the table per failure (:25), § 2 routes nobody listed (:42), § 8 the
  questions (:175): **VERIFIED** (`wc -l`, `grep -n '^#'`).
- Panel 260's file 546 lines; R5 at :178; the author's principle at :23-26; :322 *a rule hiding it would be
  a fallback*: **VERIFIED** (`wc -l`; `sed -n 22,27p`, `sed -n 176,180p`, `grep -n 'would be a fallback'`).
- `260-briefs/00-shared.md:595-597`, routes (g) and (i), unbuilt: **VERIFIED** (`sed -n 590,600p`: *the
  clerk's, each a question, none built*). **A hazard, not a falsehood**: those same lines name a **(h)**
  of panel 260 (*a closure seeded by the units' own reach*), while 00-shared.md's (h) is panel 266's
  (*cause read by where clang stopped*). A seat reading :595-597 as the brief asks meets two different
  (h)s; the brief should say whose (h) it means each time.
- Panel 266's line 45, the spec-warden's objection to any § 13 sentence: **VERIFIED** (`grep -n '^| spec-warden'`
  → :45). Line 180, *0.7251* for panel 266's five blind sessions: **VERIFIED** (`grep -n 0.7251`).
- Task 3229 open, M-delivered-toolchain, asks every member compiled at the stated macOS floor: **VERIFIED**
  (`gh issue view 3229 --json title,state,milestone,body`: `OPEN`, `M-delivered-toolchain`, *every member
  compiled with -mmacosx-version-min=<the floor> and -Werror=unguarded-availability-new, the floor one
  number the platforms' step states*).

## 3. What the tree holds (00-shared.md)

- 44 C, 6 Swift, 27 headers under `runtime/platform/`: **VERIFIED** (`ls runtime/platform/*.c | wc -l` 44,
  `*.swift` 6, `*.h` 27; `ls | sed 's/.*\.//' | sort | uniq -c`: nothing else there).
- The six Swift imports: **VERIFIED** (the brief's `grep -hoE ... | sort -u`: AppKit, CryptoKit, Foundation,
  UniformTypeIdentifiers, UserNotifications, WebKit).
- R1 landed: `hero_printing.c` includes `hero_printing_cups.h` (:2134) and no `cups.h`;
  `tests/runtime/hero_printing_cups.c` exists; `suite_runtime.hero:54-56` names it; commits `0b69cfce3`
  and `1070794c0` in HEAD: **VERIFIED** (`grep -n cups ... | grep include`, `ls`, `sed -n 50,58p`,
  `git merge-base --is-ancestor`).
- 0 `__has_include` in the layer: **VERIFIED** (`grep -c` summed: 0; the one left in `runtime/` is
  `runtime/runtime.c:152-153`, outside the layer).
- 129 distinct angle includes in the C members: **VERIFIED** (the brief's command: 129).
- R2's commits `d4efe198d`, `a2f7617e4`, `b6da33a13` in HEAD: **VERIFIED** (`git log -1`, `merge-base
  --is-ancestor`). `layer_refused.hero` 181 lines, `CODE` :50, `of` :57, `told` :70: **VERIFIED** (`wc -l`,
  `grep -n '^function\|^constant'`).
- `layer_reach.for_build` :73, Swift floor :80-86, branch :89-98, *internal error* at :95-97, the whole
  link's test :356, `whole_layer_linked` :296: **VERIFIED** (`sed -n 70,100p`, `grep -n`).
- `clang_asked.hero:149-162`, a clang that died is `crashed`: **VERIFIED** (`sed -n 145,165p`).
- Since panel 266 (`a35d46626`, its file's line 6): `frozen.hero` (3110, 3124), `stood.hero` (3129),
  `swift_floor.hero` (3220): **VERIFIED** (`git log --oneline a35d46626..HEAD -- compiler/cli/layer*.hero
  ... frozen stood swift_floor`; the defect numbers in each file's comments). Not named by the brief but in
  that log: `a80916df4`, defect 3235, *clang compiles for the macOS floor the objects keep*; a seat judging
  the floor should know it.
- **FALSE (a line number): `stood.held` asked at `layer.hero:181`.** `grep -n stood.held
  compiler/cli/layer.hero` (and `git show 792b884f2:compiler/cli/layer.hero | grep -n stood.held`) prints
  **:185** (`held = stood.held(rows.join("\n"), since: since, memo: memo) && stood.held(reach, ...)`);
  :181 is a blank line, the comment above it :182-184. The same `:181` is in 00-shared.md twice (§ Since
  panel 266 sat, question 2) and in compiler-engineer.md § 1. The brief's other `layer.hero` lines hold:
  `archive` :75, key :93-95, `deps.vouched` :99, served :101-102, `compiled` :138, `layer_refused.of` :155,
  `publish` :195 (`sed -n 75,198p`).
- A fact the seats of question 2 need and are not handed: `since = stood.now()` is read at `layer.hero:140`,
  inside `compiled`, **after** the one `-M` (`reached_each.of_members`, :92). `stood.held` asks that a file
  "last changed before ... `since`" and stood still from its keying (`stood.hero:141-150`), so the window
  between :92 and :140 is the one hole 1 lives in. Whether a change there is seen is a question, unrun.

## 3b. Today's behaviour, re-run (01:02:47 to 01:03:43, load 9.70 at 01:02 by `uptime`)

Re-run in a scratch folder inside the repository,
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-critic-scratch/` (`base/`, `cut/`, `projbug/`),
with the sitting's `./heroes` (`cmp` equal to `round-274/heroes`; `--version` `sources 0d8e35f037428249`;
`provenance.tree_sources` of `panel-272` prints `0d8e35f037428249`: **VERIFIED**).

- The prep's `out/exits.txt` records base, `#error` and `termios` for both programs (build 0 run 0; build 2
  four times), **but not the cut-at-65,536 runs nor the project-bug run**: their exit 2 was written in the
  brief and recorded nowhere. Re-run: `cut/` (`mac/runtime` copied; `head -c 65536 runtime/platform/hero_printing.c
  | cmp - .../mac/runtime/platform/hero_printing.c` equal) with `HEROES_RUNTIME=runtime`: `printers` build=2,
  the golden clock build=2; `projbug/` (its `hero_time.c` byte-equal to the plant `layer.hero:643` writes): `printers`
  build=2: **VERIFIED**. `cut/printers.err` is `cmp`-equal to `272-blind/inputs/build-output-A.txt` and to
  `blind/build-output-A.txt`: variant A reproduces byte for byte.
- One error line each, no *no platform layer*, no *internal error*: **VERIFIED** (`grep -c '^error:'` 1,
  `grep -c 'no platform layer'` 0, `grep -c 'internal error'` 0 over the seven `.err` files of `out/`; the
  second `error:` in each is clang's own line quoted beneath). The termios runs name `hero_serial`, clang
  stopped in `foreign/termios.h:1`: **VERIFIED**.
- **A carried fact, now run**: the brief's "today the build stops" for the blind seat's `clock.hero`
  (llm-ergonomist.md, task 2) rested on the *golden* clock program, which is a different file
  (`cmp build/p272-prep/mac/clock.hero docs/panel/272-briefs/blind/clock.hero`: differ at line 1;
  `mac/clock.hero` is `tests/golden/run/the-platform-layer-clock-never-goes-back.hero`). Run on the blind
  `clock.hero` itself: `cut/` build=2, `projbug/` build=2. It holds.
- The blind programs with the tree's runtime: `clock.hero` and `printers.hero` canonical (`heroes fmt <f> |
  cmp - <f>`), `check` 0, `build` 0, run 0 (*sum: 499500*, *the list of printers takes 265 bytes*), sha256
  `printers.hero` `f30a9c1f...`, `clock.hero` `679ac194...`: **VERIFIED**. (`heroes fmt --check` does not exist:
  *`fmt` does not accept `--check`*; the brief does not use it.)
- **A hard stop of mine, repaired**: at about 01:05 a `diff -u ... > /tmp/x` of mine wrote 2,526 bytes outside
  the repository's root; removed at once (`rm -f /tmp/x`, `ls` then *No such file*). Nothing else was written
  outside the root.

## 3c. The rest of 00-shared.md

- `route-c.diff`: sha256 `cfbe2569...c46a`, 348 lines, three files (`layer.hero`, `layer_link.hero`,
  `whose.hero`), `git apply --check` fails at `layer.hero:140` and `layer_link.hero:25`: **VERIFIED**
  (extracted into the scratch folder; `shasum -a 256`, `wc -l`, `grep '^diff --git'`, `git apply --check`).
  The fake `clang` fails only `-c` (`compile=1` only on `-c`) and names
  `.../worktrees/p266-compiler-engineer/...` as its marker: **VERIFIED**; for question 3's second probe it
  must also fail `-fsyntax-only`, which the compiler-engineer brief says.
- Code lines: `layer.hero` 300, `whose.hero` 300, `layer_link` 205, `layer_reach` 291, `layer_refused` 102,
  `layer_swift` 282, `stood` 243: **VERIFIED** twice (the prep's `code_lines.awk`, and the hook's mirror
  `.claude/hooks/ceiling.py`'s `code_lines`, every file at the default ceiling, none in `DECIDED`).
  `suite_layout.hero` `code_lines` at :1263-1278 and the refusal at :991: **VERIFIED**, with one word:
  :991 is `if lines > limit`, `limit = ceiling_for(path)` (:989), 300 (`CEILING`, :49-50) for these files
  because no `DECIDED` row names them; "refuses `lines > 300`" is true of these files only.
  The five `layout` runs' outputs (`out/layout-*.txt`, 4 passed 0 failed): **VERIFIED** as files; not re-run.
- `layer.hero:340`'s test, `:413`'s assert, `if !link_flags.msvc` at `:371`: **VERIFIED**. Note for
  question 4: the test's `linked_program` (:213) calls `archive(...).must()` on every target, MSVC's
  included, so today a refused member turns :340 red on MSVC too; only the *every member stands* assert is
  MSVC-gated. Under (b′) the `.must()` no longer fails, which is the sentence the brief means.
- `layer_reach.hero:356` links every member whole at `-O0`, `-O2`, sanitised: **VERIFIED**; it takes
  `layer.archive(...).must()` (:313), so under (b′) it goes red only where another member calls the
  left-out one.
- **OMITTED, and it answers half of question 4 and of question 1: the `runtime` suite's Rule 7.**
  `tests/harness/suite_runtime.hero:58-66` and `tests/harness/layer_compiles.hero` (218 lines; defect 3130,
  `9f9fc64ba`, 2026-12-05; and defect 3219, `69ef5f688`, 2026-12-10): **every member of the layer is
  compiled alone on every CI leg, Windows' among them**, with `-std=gnu11 -D_USE_MATH_DEFINES
  -D_CRT_SECURE_NO_WARNINGS -fsyntax-only -I runtime` (`WORDS`, :45-51), red on any refusal; and on Darwin
  every member naming `__APPLE__` again at `-mmacosx-version-min=11.0 -Werror=unguarded-availability(-new)`
  (`AVAILABILITY`, :55-60). The brief's § *The project's guards on its own members* lists `layer.hero:340`,
  `layer_reach.hero:356` and task 3229, and not this rule. Read from GitHub (read-only): at `295ffb2a1`
  (an ancestor of HEAD, CI run 48426225437 of 2026-12-09, the newest completed run of ci.yml on `main`, its
  conclusion `failure` on three `run`/`emission` parts), the part holding the other suites read
  **`runtime: 15 passed, 0 failed`** on Darwin arm64, Linux x86-64 and Linux arm64, and **`runtime: 14 passed,
  0 failed`** on Windows x86-64 (`gh run view --job <id> --log | grep '  runtime: '`, jobs 148740667939,
  148740668251, 148740668363, 148740668407). So, at that commit, every member compiled alone on each of the
  CI's four runner images: question 1's class is **empty on the CI's images by the project's own guard**, at
  the dialect words (not the build's `-Werror` and `-O2`/sanitizer words; the gap is a question). That Rule 7
  is among the 14 or 15 is the suite's comment, the log not itemising rules. `runtime/platform/` moved after
  `295ffb2a1` (7 commits, `git log 295ffb2a1..HEAD -- runtime/platform`); the run for `792b884f2`,
  48671805545, read `queued` at 01:06. It also partly discharges task 3229's macOS half (11.0 is compiled; the
  *stated floor* is not), which the brief presents as open.
- Defect 2788 named as *a member whose arm disagrees with its header*: **IMPRECISE**. `gh issue view 2788`:
  *On Windows every program fails to build: `hero_ui_parts_gtk.c` has no platform guard* (closed). Its shape,
  as panel 266's file uses it (:84-89), is *the project's bug told as the machine's*; the planted conflicting
  `hero_time.c` (`layer.hero:643`) is a different instance of that class. And it is exactly the shape Rule 7 was written to
  turn red on every leg.
- Spec § 13 at `spec/heroes-spec.md:411`: **VERIFIED**. **FALSE (a count): `grep -n -i layer
  spec/heroes-spec.md` prints lines 411, 438 and 518**, not 411 and 518. :438's *layer* is *a waiting call of
  that layer* (the net's stop), not the platform layer, so the brief's conclusion stands: the spec says
  nothing of a member that does not compile (also `grep -i` for *member*, *platform layer*, *does not compile*,
  *this machine*: :411 alone).
- `./heroes measure spec/heroes-spec.md` (01:04:50): claude-legacy 10,879, cl100k_base 11,066, maximum
  11,066, real 14,553, headroom 1,831, FFI floor 60, 14,613: **VERIFIED**. `spec-B.md`: 10,910 and 11,097,
  +31 each: **VERIFIED** (`./heroes measure` of the blind area's file). `spec-A.md` `cmp`-equal to the
  tree's spec: **VERIFIED**. `spec-B.diff` is `diff -u` of the two with those labels: **VERIFIED**. sha256 of
  `spec-A.md` `23a70a8b...` and `spec-B.md` `8b22c4ce...`: **VERIFIED**.
- **A carried number the brief does not hand**: panel 266's spec-warden priced **this exact sentence** (its
  *c0*, `266-reports/spec-warden.md:44`) at +31 vendored and **+36 real, measured** (14,517 to 14,553) on
  panel 266's spec. The 272 brief says the real count is unmeasured; it is unmeasured *on this spec*, and the
  spec-warden would want the earlier reading beside its own.
- CI legs `macos-26` 7, `ubuntu-26.04` 6, `ubuntu-26.04-arm` 5, `windows-latest` 5: **VERIFIED**, with the
  word that `ubuntu-26.04` is 6 only when `-arm` is excluded (`grep -oE 'ubuntu-26\.04'` alone prints 11).
- Stage 2 `27306505327f225f`, stage 3 `0d8e35f037428249` (`round-274/heroes-s2`, `-s3 --version`), the tree's
  key; `compiler/library_source.hero` moved by `0baca4205` and `f9241764d` after `604f28486`: **VERIFIED**
  (`--version`; `git log 604f28486..HEAD -- compiler/library_source.hero`).
- `ls .claude/worktrees` (the eleven named): **VERIFIED** at 01:02 (plus, from 01:02, my
  `272-critic-scratch`); `rebel-scratch/locks` absent: **VERIFIED**. The seats' copies `272-<seat>/` not
  made: **VERIFIED**.
- Docker: `heroes-linux-arm64:latest`, `heroes-linux-gtk:arm64`, `debian:trixie-slim`, `debian:sid`,
  `ubuntu:24.04`, `ubuntu:22.04`, `fedora:latest` stand; container `k-scram-2630` up: **VERIFIED**
  (`docker images`, `docker ps -a`). **Not handed**: `ubuntu:26.04` (arm64, 181 MB) stands too, the
  distribution of the CI's two Linux legs, and `alpine:latest` (musl), `debian:bullseye`, `ubuntu:20.04`,
  `heroes-linux:latest` (amd64). The ffi-pragmatist's question 1 lists five images and asks which are the
  CI's: the one nearest the CI's Linux legs is the one left out.
- Load 10.09 at 00:53, Amphetamine at 00:58: **UNVERIFIABLE** (past states); at 01:05 the load read 7.17 and
  `pmset -g assertions` `PreventUserIdleSystemSleep 1` (Amphetamine, pid 700). `claude --version` 2.1.332:
  **VERIFIED**.

## 4. The seat briefs

### compiler-engineer.md

- Line counts and anchors: `layer.hero` 767 / 300; `layer_refused.hero` 181 / 102, `CODE` :50, `of` :57,
  `told` :70; `layer_reach.hero` 533 / 291, :73, :80-86, :89-98, :296, :356; `layer_link.hero` 262 / 205,
  `told` :52, `unbuilt` :158, `why_unbuilt` :173, *defines it nowhere* :188; `whose.hero` 361 / 300,
  `layer_link.told` at :150 inside :143-153, `authors` :272; `reached_each.of_members` :61 (one clang over
  every member, *absent where any member's did not preprocess*); `opening.covers` :253; `deps.vouched` :237;
  `stood.now` :139, `held` :151; `toolchain.run_clang` :184, `asked_of_clang` :202; `layer_swift.compiled`
  :186; `told_failure.hero`, `runtime_refused.hero`, `frozen.hero` exist: **VERIFIED** (`wc -l`, the awk,
  `grep -n '^function'`, `sed -n`).
- `stood.held` :181: **FALSE**, :185 (section 3 above).
- The tests :340, :620, :662 and the stale comment :616-619 (*which a build tells as the compiler's*) against
  `layer_reach.hero:92-93`: **VERIFIED**. The plant's write is :643.
- The tar paths of `route-c.diff` and `transient/bin/clang`: **VERIFIED** (`tar -tJf | grep`).
- Panel 266's condition 3, *about 10 lines*, MSVC: **VERIFIED** (`266-reports/compiler-engineer.md`
  § Verdict, condition 3; its line numbers `:364`/`:406` are of panel 266's tree). **But** item 4 asks
  *which test stays red on which target, the MSVC one included* without naming Rule 7 of the `runtime` suite,
  the guard defect 3130 added on 2026-12-05 for exactly defect 2788's shape on every leg (section 3c).
- Item 8 asks the seat to write `blind-B-printers.err` and `.status` into
  `panel-272/docs/panel/272-reports/`, while 00-shared.md § Rules says *your report ... and nothing else
  written in `panel-272`*: **a contradiction inside the seat's instructions**; the coordinator should
  say which wins.

### ffi-pragmatist.md

- `compile_words` :229, `level_words` (`flags.hero:242`), `macos_floor.hero`, `swift_floor.hero`,
  `link.hero`'s `link_line` (:170, the group `-Wl,--start-group` :208), `supplied.hero`,
  `supplied_paired.hero`, `supplied_names.hero`'s `tied` (:245), `layer_bound.declared_names`
  (`layer_bound.hero:319`), `link_report.hero`, `docs/platforms/windows/power-on.py`: **VERIFIED** (`ls`,
  `grep -n`).
- Constructors `hero_ui.c:665`, `hero_ui_gtk.c:1383`; weak import `hero_tls.c:4717`; `-rdynamic` at
  `link_flags.hero:70-88` (panel 104); the test :554 *one archive byte for byte*: **VERIFIED**.
- **FALSE: *the runtime's weak definitions (`runtime/parts/calls.c`, `sigfiber.c`)*.** `grep -rn 'pragma
  weak\|__weak__\|attribute__((weak' runtime/` prints four lines, every one an `extern` **declaration**, a
  weak reference and no definition: `calls.c:148` (`extern const struct mach_header_64 _mh_execute_header
  __attribute__((weak_import))`), `sigfiber.c:98-101` (`extern void __real___sanitizer_start_switch_fiber(...)
  __attribute__((weak))` and its twin), and `hero_tls.c:4717`. None names a member's function. The seat's
  question changes with the word: a weak *reference* to a left-out member's name would link and be NULL;
  the runtime holds none today.
- Panel 266's 147 of 223 (`266-reports/ffi-pragmatist.md:180-207`): **VERIFIED as carried** from
  `a35d46626`; the brief marks it as panel 266's and asks a recount, which is right.
- `hero_printing_last_error` is a member's name (`runtime/hero_printing.h:387`): **VERIFIED**.
- The images: see section 3c; `ubuntu:26.04` (the CI's Linux distribution) and `alpine:latest` (a second C
  library) stand and are not handed. And **the CI's runner images are not unrun**: Rule 7 read green on all
  four at `295ffb2a1` (section 3c); the seat can read the next run's part logs read-only.
- `compile_words` begins with `frozen.words` (an overlay into a build's `build/`), which a hand compile
  cannot take literally; Rule 7's `WORDS` (`layer_compiles.hero:45-51`) are the hand compile the net
  already makes.

### spec-warden.md

- The measure block, `spec-B.md`'s sha256 and counts: **VERIFIED** (section 3c).
- `compiler/measure/pinned.hero:106-110` refuses `--refresh` of any other path: **VERIFIED**
  (`run_refresh`, :106-111); `--refresh` prints the rows and writes no file (:118-123), so the brief's
  `git diff --stat` empty at the end needs only the spec restored: consistent. `.env` exists at the trunk
  (`ls -la`, its size only).
- Panel 266's line 45 (the warden's objection): **VERIFIED**. `UNBUILT` (`check/layer_header.hero:48`),
  used at `layer_link.hero:160`: **VERIFIED**.
- Not handed: the same sentence's +36 real at panel 266 (`266-reports/spec-warden.md:44`, c0).
- The runner's heading string is the brief's: **VERIFIED** (`run.sh:41`,
  `HEADING='## The prediction for the blind reading, registered first'`; `WARDEN=` the report's path, :40).

### historian.md

- `266-reports/historian.md` 345 lines, P1 to P10 with the titles the brief gives, verified 2026-12-03 and 04:
  **VERIFIED** (`wc -l`, `grep -n '^###'`, § search).
- *Two of the not-searched are this sitting's questions*: **VERIFIED** (§ search, *Not searched*: *a
  precedent for (d)'s "closure first, link as judge" or for a link retried with more members*, and *a silent
  substitution after an omitted archive member*). **But only the second is among the five leads**; the
  first is route (i) of 00-shared.md, and no lead sends the historian to it.

### llm-ergonomist.md and blind/

- Every `blind/` file is `cmp`-equal to `272-blind/inputs/` (brief, A output, both programs, both task 1s,
  task 2); `spec-B.diff` is the two specs' `diff -u`: **VERIFIED**.
- `key.txt` as quoted; `s/preflight` holds task 2 and spec A; samples r02 (spec B), r03 (spec A), r07
  (output A) as the key says: **VERIFIED** (`cmp`).
- `check_area.py`: 17 folders, 0 faults, 10 pending, exit 3: **VERIFIED** (`python3 -I
  tools/check_area.py`, run between the clock readings 01:05 and 01:07:08, read-only by its source).
- `run.sh`: `CAP=1.00`, `MARGIN=0.25`, `CEILING=19.00`, `SESSION_LIMIT=900`, `--bare --restricted
  --safe-mode --strict-mcp-config --model claude-opus-5-5`, tools `Read,Write`: **VERIFIED** (`grep -n`).
- Panel 270's runner, preflight twice clean on 2026-12-09, paid sessions never run: **VERIFIED**
  (`run-preflight-1.log` 22:57:43 and `-2.log` 23:14:02, *cost 0 ... preflight only*; 270's file :398-411,
  *The blind seat that did not sit*). Its scan line also read `cwd-path=seen`, which the 272 brief's
  expected scan line leaves out: the coordinator should know whether that is a fault.
- Panel 266's 0.7251: **VERIFIED** (its file :180).
- *The author's 6a of 2026-12-11, at most 20 USD*: **UNVERIFIABLE** here. The only places it stands are the
  coordinator's `blocking-268/panel-prep-brief.md:49` and the prep report; the author's words are in no file
  I can read. A paid run's authority should cite where the author said it.
- Task 1 B pairs the route's message with **spec A** (r01 and r07 `cmp` equal to `spec-A.md`): that pair ships
  only if § 13 stays byte-equal; if the sitting adopts the sentence, task 1 B measures a combination that
  would not exist. Worth one line in the synthesis.
- Task 2 tells the readers both programs *build and run on most Macs*: run on this Mac only (section 3b);
  an inference handed as a premise, harmless to the measurement.

## 5. Routes nobody listed (each a question, none built by me)

1. **Panel 260's own (h)**, *a closure seeded by the units' own reach and widened by each member's own `-M`
   rows* (`260-briefs/00-shared.md:595-596`), listed by panel 260 among *(g) to (i): unbuilt questions*
   (its file :298) and never judged; its narrower cousin (a), the archive of what the program's headers reach,
   was measured short there (:284-288: 9 member-to-member calls outside the closure on this Mac, 107 on Linux).
   00-shared.md takes (g) and (i) from the same lines and leaves (h) out. Under it the clock program never
   compiles `hero_printing` at all, so nothing is omitted, cached or served: the refusal reaches only a program
   whose closure holds the member, at compile time rather than at the link. What would make it exist: the
   member-to-member edges closed by each member's own `-M` rows, which is (g)'s per-member reach already.
   (g) and 260's (h) share their instrument; the sitting should say why it takes the archive with an omission
   rather than the closure with none.
2. **The member replaced by a stub** whose every exported function aborts at run time, naming the member and
   clang's words: a program that names a left-out function links, and one that calls it stops when it calls.
   Moves the failure from the link to the run, which robustness likely refuses; the sitting should record
   the refusal. A precedent to verify (historian): glibc's stubs for functions a port does not implement,
   which the linker announces as *not implemented and will always fail* (from memory, unverified).
3. **The machine told from the project by the runtime is half built.** 00-shared.md lists it as *unbuilt*;
   its instrument is not: Rule 7 (`layer_compiles.hero`) already compiles every member alone on every CI leg
   and read green on all four at `295ffb2a1`. What is unbuilt is carrying that verdict to a user's build
   (a release's runtime marked *every member compiled on this target's leg*). The route's cost is much
   smaller than the brief implies.

## 6. Questions the sitting should ask and does not

1. **Rule 7 against question 1 and question 4.** With every member compiled alone on each CI image at
   `295ffb2a1`, what supported machine is left in question 1's class but a foreign header and a damaged
   runtime copy; and for question 4, Rule 7 is already red on every leg, Windows included, for a project bug
   the dialect words see: what is left is **the gap between Rule 7's words** (`-std=gnu11`, two defines,
   `-fsyntax-only`) **and the build's** (`compile_words` + `level_words`: the `-Werror=` set of `flags.hero`,
   `-O2`, the sanitizers). A member refused only inside that gap is the one (b′) would hide on MSVC.
2. **A member `-c` refuses and `-fsyntax-only` accepts** (a backend error at `-O2` or under `--sanitize`,
   inline asm, an `error` attribute): (b′) stops the archive whole, as today. Told how, at which exit, and is
   it still *this machine's*? Panel 266's critic left it with *no seat asked whether the layer has such a
   member* (`266-reports/critic-reports.md` § 1, row 7); 272's ten questions do not ask it either.
3. **Per level.** The key holds `build_words(level, sanitize)` (`toolchain.hero:175-176`), and `heroes run`
   builds at `-O2` where `heroes build` defaults to `-O0` (`heroes build --help`). A member refused at one
   level alone gives a program that builds and does not run, or the reverse: told how?
4. **What of the member's compile environment is in its key.** `compile_words` carries the macOS floor read
   from clang's answer (`macos_floor.clang_words`, defect 3235, `a80916df4`); `CPATH` reaches the key through
   the `-M` rows (the foreign `termios.h` is a row). `SDKROOT`, `C_INCLUDE_PATH`, `MACOSX_DEPLOYMENT_TARGET`:
   a refusal they cause, cached under a key that does not hold them, is hole 2's *cause outside the key* in a
   real form; the brief asks only the fake `clang`.
5. **The window of hole 1.** `since = stood.now()` is read at `layer.hero:140`, after the one `-M` at :92;
   does `stood.held` see a header changed and restored between :92 and :140 (section 3)?
6. **Every verb that links**: `heroes run` and `heroes test` as well as `build` (`for_build`'s `links`), and
   the harness's Rebel programs with `layer` groups (`tests/harness/rebel_apps_run.hero`): one route for all,
   or a verb left on today's rule?

## 7. Facts a seat is handed and cannot check

- **The historian** (Read, Write, WebSearch, WebFetch: no shell) is handed commit hashes, line numbers and
  counts it can read but not run; harmless to its work, but it cannot re-verify 00-shared.md.
- **The blind readers** are told the programs *build and run on most Macs*, run here on one Mac; by design.
- **The coordinator** is handed *the author's 6a* through the prep brief alone (section 4).
- **Every seat** is handed the guards list without Rule 7, `layer.hero:181` for `:185`, and (the
  ffi-pragmatist) *weak definitions* that are weak references; each is checkable by a seat with a shell, and
  each would cost that seat its own time, which is what this pass exists to spare (the skill's § 3c).

## 8. Summary

**False**: (1) `stood.held` at `layer.hero:181`, three times (00-shared.md twice, compiler-engineer.md once):
it is :185. (2) *the runtime's weak definitions* in `calls.c` and `sigfiber.c` (ffi-pragmatist.md item 4):
all four `weak` attributes in `runtime/` are on `extern` declarations, weak references. (3) `grep -n -i layer
spec/heroes-spec.md` prints 411, **438** and 518, not two lines (the conclusion survives: :438 is another
sense of *layer*).
**Omitted, load-bearing**: the `runtime` suite's Rule 7 (`tests/harness/layer_compiles.hero`, defects 3130
and 3219), every member compiled alone on every CI leg, Windows included, green on all four at `295ffb2a1`;
it reframes questions 1 and 4 and task 3229. `ubuntu:26.04` and `alpine:latest` stand for the ffi-pragmatist.
Panel 266's +36 real for the identical sentence.
**Imprecise**: defect 2788's shape (a member with no platform guard on Windows, not a header disagreement);
the cut and project-bug exits recorded nowhere by the prep (re-run here: exit 2 each); `ubuntu-26.04`'s 6
counts only with `-arm` excluded; (h) names two different routes in panels 260 and 266.
**Contradiction**: compiler-engineer.md item 8 writes two files into `panel-272`, which § Rules forbids.
**Everything else checked** (sections 1 to 4) holds.

## Repaired by the coordinator's agent

Begun 2026-12-11 at 01:12:41 CET and written at 01:21 (`date` each time), in this worktree at `792b884f2`
(`git rev-parse HEAD` = `origin/main`), its `./heroes` (`sources 0d8e35f037428249`). Every command was
run again by this agent before its sentence went into a brief; scratch in
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-critic-scratch/repair/`. No seat launched, no
paid run, no commit, no GitHub write (`gh issue view`, `gh run view` and `gh run list` reads only).

**False facts corrected**

1. `stood.held` at `layer.hero:181` is **:185** (`grep -n stood.held compiler/cli/layer.hero`): 00-shared.md
   § Since panel 266 sat and question 2, compiler-engineer.md § 1. Added beside it: `since = stood.now()`
   at :140, after the one `-M` at :92 (`grep -n 'stood.now\|of_members' compiler/cli/layer.hero`).
2. *The runtime's weak definitions* are **weak references** (`grep -rn 'pragma weak\|__weak__\|attribute__((weak'
   runtime/`: four `extern` declarations, `parts/calls.c:148`, `parts/sigfiber.c:99` and `:101`,
   `platform/hero_tls.c:4717`): ffi-pragmatist.md item 4, the NULL-at-link sentence marked an inference.
3. `grep -n -i layer spec/heroes-spec.md` prints **411, 438 and 518**: 00-shared.md § Spec § 13. One word
   of this report's own corrected there: :438's *layer* is `hero_net.h`'s waiting calls (`sed -n 438p`),
   whose member `runtime/platform/hero_net.c` is in the layer (`ls`), so the brief says the sentence is
   about a stop asked, not that it is outside the platform layer; and `grep -n -i
   'member\|platform layer\|does not compile\|this machine'` prints 411, 450, 452, 519 and 520, not :411
   alone (450 to 520 a struct's or union's members and the grammar's `Member`).

**Omitted facts added where they frame a question**

4. **Rule 7**: 00-shared.md § The project's guards (a new sub-list), questions 1, 4 and 15;
   compiler-engineer.md item 4; ffi-pragmatist.md item 1. Commands: `wc -l` and `sed -n 1,80p
   tests/harness/layer_compiles.hero`, `sed -n 50,70p` and `585,615p tests/harness/suite_runtime.hero`,
   `ls runtime/platform/hero_*.c | wc -l` (44), `git log --oneline -- tests/harness/layer_compiles.hero`,
   `git merge-base --is-ancestor` of `9f9fc64ba`, `69ef5f688` and `295ffb2a1`; `gh run view 48426225437
   --json jobs` (the four parts `success`) and `gh run view 48426225437 --job <id> --log | grep
   '  runtime: '` (15, 15, 15 and 14 passed, 0 failed; logs kept in the scratch folder as `job-<id>.log`).
   **Two corrections of this report's section 3c**: at `295ffb2a1` Rule 7 held `keep_compiles` alone,
   `69ef5f688` (defect 3219, the macOS 11.0 half) not being its ancestor (`git show
   295ffb2a1:tests/harness/suite_runtime.hero | grep -n 'layer_compiles\.'`: one call), so the CI's green
   says nothing of the 11.0 half, and *partly discharges task 3229's macOS half* holds of the tree, not of
   that run; and `git log --oneline 295ffb2a1..HEAD -- runtime/platform` prints **8** commits (6 with
   `--no-merges`), not 7. `gh run view 48671805545` read `queued` at 01:13:58.
5. **The MSVC `.must()`**: `linked_program`'s `archive(...).must()` stands at `layer.hero:223-228` (:213 is
   the function's header): 00-shared.md, compiler-engineer.md item 4 (`sed -n 209,228p`, `338,375p`,
   `408,415p compiler/cli/layer.hero`; `sed -n 308,316p` and `352,360p compiler/cli/layer_reach.hero`).
6. **The images**: `ubuntu:26.04` (arm64, *Ubuntu 26.04.1 LTS*, no `clang` in it) and `alpine:latest`
   (arm64, Alpine 3.25.0, `/lib/ld-musl-aarch64.so.1`), with `debian:bullseye`, `ubuntu:20.04` and
   `heroes-linux:latest` (amd64): 00-shared.md § Rules and ffi-pragmatist.md (`docker images`; `docker
   image inspect --format '{{.Architecture}}'` of each; `docker run --rm --network none` of the two, reading
   `/etc/os-release`, `command -v clang`, `ls /lib/ld-musl*`, `/etc/alpine-release`, each container removed).
7. **Panel 266's +36 real** for the identical sentence: 00-shared.md § Spec § 13 and spec-warden.md (`sed
   -n 40,48p docs/panel/266-reports/spec-warden.md`, its line 44; base 14,517 and 11,041 at :43).
8. **Defect 2788's shape**: 00-shared.md question 4 (`gh issue view 2788`: *On Windows every program fails
   to build: `hero_ui_parts_gtk.c` has no platform guard*, `CLOSED` 2026-11-24; panel 266's file :84-89;
   the plant at `layer.hero:643` inside the test at :620, `sed -n 612,650p`).
9. **The exit codes**: re-run 01:15:23 to 01:15:45, `272-critic-scratch/repair/run.sh` with this worktree's
   `./heroes`, a runtime copy cut at 65,536 bytes and one with `layer.hero:643`'s plant, each with the blind
   `printers.hero`, the blind `clock.hero` and the golden clock: **build 2, six times**
   (`272-critic-scratch/repair/exits.txt`); `grep -c` over the six stderrs: one `^error:`, 0 *no platform
   layer*, 0 *internal error*; `cmp` of the cut `printers.err` with `272-blind/inputs/build-output-A.txt`
   and of the project-bug one with the prep's `out/projbug-printers.err`: equal. In 00-shared.md § Today's
   behaviour and llm-ergonomist.md task 2 (now run on the blind `clock.hero`, `cmp` different from the
   golden one).
10. **Which (h)**: 00-shared.md § What still stands and § Read whole; a bare *(h)* is panel 266's, panel
    260's is *260's (h)* (`grep -n '(h)'` over `260-briefs/00-shared.md`, panel 266's file and its
    compiler-engineer's report).
11. **The compiler-engineer's item 8** writes its two files in its own copy,
    `272-compiler-engineer/build/p272-ce/blind-B-printers.err` and `.status`; llm-ergonomist.md step 2
    reads them there (`tools/fill.sh` refuses the stderr's text naming `/Users/`, `/home/`, `.claude`,
    `worktree` or `panel`, not the source's path; variant A names none, `grep -c -E` 0).
12. Also from this report, each run: `a80916df4` (defect 3235) in 00-shared.md § Since panel 266 sat (`git
    show -s`; `sed -n 225,231p compiler/cli/toolchain.hero`); the scan's `cwd-path=seen` is informational
    (`tools/scan.py:16-17`, `run.sh:122-123`; panel 270's two preflight logs, extracted from its evidence
    into the scratch folder, read it), in llm-ergonomist.md step 1; the CI legs' `ubuntu-26.04` 11 or 6
    (`grep -oE 'ubuntu-26\.04(-arm)?' .github/workflows/ci.yml | grep -cx 'ubuntu-26.04'`).

**Routes and questions nobody listed**: 00-shared.md § The routes (two added, the machine-told route
marked half built) and questions **11 to 20** (260's (h); the stub, its glibc precedent for the historian,
unverified; the machine-told route priced with Rule 7; route (i)'s unsearched precedent,
`266-reports/historian.md:320-322`; Rule 7's gap against the build's words, `layer_compiles.hero:19-23`;
`-c` refuses and `-fsyntax-only` accepts, `266-reports/critic-reports.md` § 1's seventh row; per level,
`./heroes build --help`; the compile environment in the key; hole 1's window; every verb that links,
`produce.hero:145`, `rebel_apps_run.hero:31`). Each was read where it cites; none was built or run.

**The author's *6a***: 00-shared.md § Rules and llm-ergonomist.md § Budget, cited as the coordinator's
relay (its brief to this agent, and `blocking-268/panel-prep-brief.md:49`); the author's own words stand
in no file found (`grep -rln '20 USD'` over `blocking-268/`, `panel-272/docs/panel/272-*` and
`272-blind/runner`). Not written into `blind/brief.md`: that is the readers' own text, held `cmp`-equal to
`272-blind/inputs/brief.md` by `check_area.py`, and a reader is told no budget.

**The coordinator's two additions** (its message of this session, from panel 271's critic): (1) 00-shared.md
§ Rules, compiler-engineer.md, ffi-pragmatist.md and spec-warden.md name the compiler **stage 3,
`./heroes`**, or a byte copy of `round-274/heroes`, its `--version` reading `sources 0d8e35f037428249`,
never the seed's compiler alone (`--version` at 01:19 of round-274's `heroes-from-seed` `6a6f271f7d98b0d9`,
`heroes-s2` `27306505327f225f`, `heroes-s3` and `heroes` the tree's; `cmp` of `round-274/heroes` and
`panel-272/heroes` equal; `provenance.tree_sources` of this worktree `0d8e35f037428249`; round-274's HEAD
is now `7da4ebd32`, its `compiler/`, `runtime/` and `seed/` equal to `792b884f2`'s by `git diff --stat`).
The stage 3 build itself was not run by this agent. (2) 00-shared.md § Rules names a `.hero` that does not
parse on purpose `<name>.hero.txt` (`docs/panel/186-briefs/blind-3/program.hero.txt` and its probes,
`find`); the briefs' two `.hero` files parse and are canonical (`./heroes fmt` output `cmp`-equal, `./heroes
check` 0, 01:18:56), so none was renamed.

**The blind area**: no task file quotes a fact corrected here (each of `blind/` `cmp`-equal to
`272-blind/inputs/` after the repair, and `blind/runner/run.sh` to the area's); nothing in
`272-blind/` was written.

**Left as they were**, each the critic's own placement: task 1 B pairing the route's message with spec A
(for the synthesis); task 2's *most Macs* (by design); the layout rule's `lines > limit` wording; historian.md
(questions 12 and 14 of 00-shared.md send it to the two precedents).

**Outside the repository**: the harness that ran this agent's one background command wrote its 22-byte
output file, `[exited with code 0]`, under `/private/tmp/claude-501/.../tasks/` (01:15); nothing else of
this agent's was written outside the root.
