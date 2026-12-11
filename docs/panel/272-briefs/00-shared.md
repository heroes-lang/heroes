# Panel 272: shared brief (prepared 2026-12-11, written from 00:53 CET by `date`, for the coordinator of M-homed-issues)

Every seat reads this first, then its own brief. **The sitting's tree is `792b884f2`**
(`git rev-parse HEAD` in `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-272`:
`792b884f21444abefe2ea9e2ef0227948e3b8b1b`, `origin/main`, `git status --short` empty when these
briefs were begun), frozen from the moment the briefs go out until the synthesis. It holds defect
3236's repair (`git merge-base --is-ancestor b6da33a13 HEAD`: yes), which rewrote how this refusal is
told. Every number below carries the command that produced it; a fact not run here says so, and a
negative sentence that was not run goes out as a question. Paths are from the repository's root.
**Repaired 2026-12-11 from 01:17 (`date`)** by the coordinator's agent, from the completeness critic's first
pass (`docs/panel/272-reports/critic-briefs.md`; each repair and its command under its § Repaired by the
coordinator's agent): three false facts corrected, the omitted facts added where they frame a question, the
routes and questions nobody listed added as questions 11 to 20, and the author's *6a* under § Rules.

## The proposal, in ten lines

A member of the platform layer that clang refuses where a program is built, and refuses again under
`-fsyntax-only`, is left out of that build's archive: a program whose link needs no name of it builds
and runs; one whose link misses a name it defines stops at exit 2, told as the machine's (the member,
where clang stopped, clang's words), never *defines it nowhere*. Each member is compiled, keyed and
served alone (panel 260's route (g)), so a header changed between keying and compiling, a failure
outside the member's text (a full disk) and the project's own bug publish no omission and name no
false cause. Panel 260's R5, *a declared build pays R6 whole*, becomes *every member that compiles
here*; panel 266's R2 narrows to a link that needs the refused member. Spec § 13 byte-equal, or (the
sitting's question 10; `docs/panel/272-briefs/blind/spec-B.diff`):

```diff
 ... and a build links the layer only where a module it compiles holds a group saying `layer`.
+A member of the layer that does not compile where a program is built stops only a build whose link needs it, which is told the member and why.
```

## Where it comes from

- **Feature 3094** (`timeout 60 gh issue view 3094 --repo heroes-lang/heroes --json title,body,comments`,
  read 00:38): open, milestone M-homed-issues, filed 2026-12-04; one comment, 2026-12-07, re-checking
  R2's exit 2 against `7706806e5`.
- **The author's *2b*, 2026-12-04 at about 20:51** (panel 266's file, § Author's verdict, line 178,
  `grep -n 2b docs/panel/266-*.md`), meant as: *no, leaving out a member that does not compile here is
  not the fallback refused on 2026-11-25; a later sitting builds that route*. So question 3 of panel 266
  is answered, and this sitting builds (b′) with panel 260's (g), closes the holes of panel 266's
  disagreement 2, runs its critic's shapes, and amends panel 260's R5. **Panel 266's R1 to R3 were
  ratified by the author's reading of 2026-12-06** (line 182).
- **What still stands against it**: the compiler-engineer's vetoes of panel 266 (its file, § What a veto
  compels, lines 131-133), of (b) as proposed (a transient failure cached as an omission, then a false
  cause; `266-reports/compiler-engineer.md` § 9, lines 308-343), of (b) without a new message (§ 4,
  *defines it nowhere*), and of panel 266's (h) (the cause read by where clang stopped; § 2); the
  ffi-pragmatist's veto of (e2) (a mismatch made a constant). **Two panels name a different (h)**: in this
  sitting a bare *(h)* is always panel 266's, and panel 260's is written *260's (h)* (below, and question 11).
- **Read whole before judging**: panel 266's file (182 lines, `wc -l`), its
  `266-reports/compiler-engineer.md` (465 lines; (b′) is its § 10, *stage C*), `critic-reports.md`
  (187 lines; § 1's table of how (b′) behaves per failure, § 2's routes nobody listed, § 8's questions);
  panel 260's file (546 lines), its R5 at line 178, the author's principle at lines 23-26 and line 322's
  *a rule hiding it would be a fallback*; `260-briefs/00-shared.md:595-597`, routes (g) and (i), both
  unbuilt there. Those same lines name a third route, **260's (h)**, *a closure seeded by the units' own
  reach and widened by each member's own `-M` rows* (:596), which is not panel 266's (h) above (`grep -n
  '(h)'` over both sittings' files): question 11.

## What the tree holds today (read and run at `792b884f2`)

- **The members**: 44 C and 6 Swift (`ls runtime/platform/*.c | wc -l`; `*.swift`), beside 27 headers
  (`*.h`). The Swift members import AppKit, CryptoKit, Foundation, UniformTypeIdentifiers,
  UserNotifications and WebKit (`grep -hoE '^\s*import\s+[A-Za-z]+' runtime/platform/*.swift | sort -u`).
- **R1 landed**: `hero_printing.c` reads no `cups.h`; its copies of CUPS's records are
  `runtime/platform/hero_printing_cups.h`, held to CUPS's header by the `runtime` suite
  (`tests/runtime/hero_printing_cups.c`, `tests/harness/suite_runtime.hero:54-56`; commits `0b69cfce3`,
  `1070794c0`). The layer holds **0** `__has_include` (`grep -c __has_include runtime/platform/*`, summed),
  where panel 266 read one. 129 distinct angle includes stand in the C members
  (`grep -hoE '#\s*include\s*<[^>]+>' runtime/platform/*.c | sort -u | wc -l`).
- **R2 landed** (`d4efe198d`; worded again by defect 3097, `a2f7617e4`, and told once by defect 3236,
  `b6da33a13`): `compiler/cli/layer_refused.hero` (181 lines by `wc -l`). Clang's refusal of a member's
  compile goes up as code `member` (`layer_refused.of`, :57), and `layer_reach.for_build` (:73, the branch
  at :89-98) tells it once, at exit 2, as the machine's (`layer_refused.told`, :70). A clang that died is
  code `crashed` and never a refusal (`clang_asked.hero:149-162`). A clang refusal no member carries is
  still *internal error: the platform layer did not compile* (`layer_reach.hero:95-97`).
- **Since panel 266 sat** (its tree `a35d46626`; `git log a35d46626..HEAD -- compiler/cli/layer*.hero ...`):
  the runtime a build compiles is a frozen copy keyed once (`compiler/cli/frozen.hero`, defects 3110 and
  3124); nothing is published under a key unless every file it names stood still from its keying to the
  publishing (`compiler/cli/stood.hero`, defect 3129; `stood.held` asked at `layer.hero:185` of the
  members' rows and of the reach, `grep -n stood.held compiler/cli/layer.hero`); a Swift member that needs
  a newer macOS than the build's is refused before any member compiles (`compiler/cli/swift_floor.hero`,
  defect 3220, `layer_reach.hero:80-86`); and clang compiles for the macOS floor the objects keep
  (`a80916df4`, defect 3235: `toolchain.compile_words`, `toolchain.hero:229-231`, adds
  `macos_floor.clang_words`), in the same `git log`. **The window `stood.held` judges**: its `since` is
  `stood.now()`, read at `layer.hero:140` inside `compiled`, **after** the one `-M` (`reached_each.of_members`,
  :92), and it asks that every file a row names last changed before `since` and stood still from its keying
  (`stood.hero:141-150`); so the span between :92 and :140 is where hole 1 lives (question 19).
  Whether these close any of panel 266's three holes for an omitted member is **unrun**: question 2.
- **Today's behaviour, run 00:41:44-00:42:05 and 00:48:14** (this worktree's `./heroes`, copied from
  `.claude/worktrees/round-274/heroes`, `--version` `sources 0d8e35f037428249`, the tree's key by
  `.claude/hooks/provenance.py`'s `tree_sources`; script and outputs in
  `panel-272/build/p272-prep/repro.sh` and `out/`): the clock program
  (`tests/golden/run/the-platform-layer-clock-never-goes-back.hero`, one group, `extern "hero_time.h" layer`)
  and the printing program (`tests/golden/run/a-program-taking-the-printing-member-links-at-every-level.hero`)
  build 0 and run 0 with the tree's runtime; with a copy of `runtime/` whose `hero_printing.c` ends in a
  planted `#error` (`HEROES_RUNTIME=<copy>`), **both build 2**; with a `termios.h` holding `#error` in a
  folder on `CPATH`, **both build 2**, the member named `hero_serial`, clang stopped in the foreign header;
  with a copy whose `hero_printing.c` is cut at 65,536 bytes (`head -c 65536`), run from
  `build/p272-prep/mac/` with `HEROES_RUNTIME=runtime`, the clock program (copied there as `clock.hero`)
  and `printers.hero` (the blind seat's program) **both build 2**, clang stopped at
  `runtime/platform/hero_printing.c:454`, *unterminated conditional directive*. Each stderr holds one
  `error:` and no *no platform layer* (defect 3236). **The exits of the cut and the project-bug runs**,
  which the prep's `out/exits.txt` does not record (it holds the base, `#error` and `termios` runs alone),
  re-run 01:15:23 to 01:15:45 with this worktree's `./heroes` in
  `.claude/worktrees/272-critic-scratch/repair/` (`run.sh`; `exits.txt`, one line per build), each from a
  folder holding a copy of `runtime/` and the programs, `HEROES_RUNTIME=runtime`: with `hero_printing.c` cut
  at 65,536 bytes (`head -c 65536`), the blind seat's `printers.hero`, the blind seat's own `clock.hero`
  (`272-blind/inputs/clock.hero`, not the golden clock, whose text differs) and the golden clock **each
  build 2**; with `hero_time.c` replaced by `layer.hero:643`'s plant (below, question 4), the same three
  **each build 2**. Each of the six stderrs holds one `^error:` line, 0 *no platform layer* and 0 *internal
  error* (`grep -c`); the cut `printers.err` is `cmp`-equal to `272-blind/inputs/build-output-A.txt`, and
  the project-bug `printers.err` to the prep's `out/projbug-printers.err`.
- **Panel 266's (b′) as built does not apply here**: its compiler-engineer's `route-c.diff` (in
  `docs/panel/266-reports/evidence.tar.xz` under `p266-compiler-engineer/build/p266-ce/`; sha256
  `cfbe256942e2752bc310fb67ea44128b1a46fcf0f9315070e3c44851d432c46a`, 348 lines, three files) fails
  `git apply --check` at `compiler/cli/layer.hero:140` and `compiler/cli/layer_link.hero:25`. It is a
  guide, not a patch.
- **The ceiling**: `compiler/cli/layer.hero` and `compiler/cli/whose.hero` stand at **300** lines of code
  each by `tests/harness/suite_layout.hero`'s `code_lines` (:1263-1278, reproduced as
  `panel-272/build/p272-prep/code_lines.awk`; the suite refuses `lines > 300`, :991), so neither may
  grow; `layer_link.hero` 205, `layer_reach.hero` 291, `layer_refused.hero` 102, `layer_swift.hero` 282,
  `stood.hero` 243. `./heroes run tests/harness/main.hero -- ./heroes layout <file>` read 4 passed, 0
  failed for the first five (00:43:37-00:45:51).
- **The project's guards on its own members**:
  - **The `runtime` suite's Rule 7** (`tests/harness/suite_runtime.hero:58-66`, called at :597-612; carried
    by `tests/harness/layer_compiles.hero`, 218 lines by `wc -l`; defect 3130, `9f9fc64ba`, 2026-12-05):
    every member (a `hero_*.c` directly under `runtime/platform/`, 44 by `ls runtime/platform/hero_*.c |
    wc -l`) compiled alone, `clang -std=gnu11 -D_USE_MATH_DEFINES -D_CRT_SECURE_NO_WARNINGS -fsyntax-only
    -I runtime <member>` (`WORDS`, `layer_compiles.hero:45-51`; `keep_compiles`), on every leg, Windows'
    among them, red on any refusal and never a skip; and since defect 3219 (`69ef5f688`, 2026-12-10), on
    Darwin each member whose text names `__APPLE__` again at `-mmacosx-version-min=11.0
    -Werror=unguarded-availability-new -Werror=unguarded-availability` (`AVAILABILITY`, :55-60;
    `keep_available`, a skip off Darwin). Its own comment (:19-23) leaves *the warnings a build turns into
    errors* to *the compiler's tests ... (`cli/layer.hero`'s archives)*, the next bullet's `.must()`.
    **Read on GitHub, read-only, 01:13:58 to 01:15**: at `295ffb2a1`, an ancestor of this tree that holds
    `keep_compiles` and not yet `keep_available` (`git merge-base --is-ancestor`: `9f9fc64ba` yes,
    `69ef5f688` no), CI run 48426225437 (2026-12-09, concluded `failure` on other parts) read
    `runtime: 15 passed, 0 failed` on Darwin arm64, Linux x86-64 and Linux arm64 and `runtime: 14 passed,
    0 failed` on Windows x86-64 (`gh run view 48426225437 --job <id> --log | grep '  runtime: '`, jobs
    148740667939, 148740668251, 148740668363 and 148740668407, each concluded `success`). The log does not
    itemise rules, so that Rule 7 is among those passes is the suite's code, not the log. So, at that
    commit and at the dialect words, every member compiled alone on each of the CI's four runner images.
    `runtime/platform/` moved after it (`git log --oneline 295ffb2a1..HEAD -- runtime/platform`: 8 commits,
    6 of them not merges), and the run for `792b884f2`, 48671805545, read `queued` at 01:13:58.
  - `layer.hero:340` (*a link carrying the layer takes only the members a program calls*): its
    every-member assert (`:413`, `assert sort(names) == sort(layered)`) stands inside `if
    !link_flags.msvc(t.target)` (`:371`), but each `linked_program` it builds calls `archive(...).must()`
    (`:223-228`) on every target, MSVC's included, so **today a member that does not compile turns :340
    red on the MSVC leg too**; under (b′) that `.must()` would no longer fail, and only the MSVC-gated
    assert would see the omission. `layer_reach.hero:356` links the runtime and every member whole at
    `-O0`, `-O2` and sanitised, through `layer.archive(...).must()` (:313); under (b′) it would go red only
    where another member calls the left-out one (the critic's reading, unrun).
  - **Task 3229** (open, M-delivered-toolchain, `gh issue view 3229`) asks the net to compile every
    member at the stated macOS floor; Rule 7's `keep_available` compiles the Apple arms at 11.0 since
    `69ef5f688`, not at a stated floor.
  Whether any of these stays red on every CI leg when the tree's own member does not compile, once a
  refused member is left out, is question 4; what lies between Rule 7's words and the build's is question 15.
- **Spec § 13** (`spec/heroes-spec.md:411`) says *a build links the layer only where a module it
  compiles holds a group saying `layer`* and nothing of a member that does not compile (`grep -n -i layer
  spec/heroes-spec.md`: lines 411, 438 and 518, where :438's *layer* is *a waiting call of that layer*,
  `hero_net.h`'s calls that wait, in a sentence about a stop asked (Ctrl-C, SIGTERM) and not about a
  member that does not compile, and :518 the grammar's `Extern`; `grep -n -i
  'member\|platform layer\|does not compile\|this machine'` adds 450, 452, 519 and 520, a struct's or
  union's members and the grammar's `Member`, none of the layer). The spec measures **11,066** vendored (maximum) and
  **14,553** real (claude-opus-5, pinned 2026-12-08), headroom 1,831 against 16,384 (`./heroes measure
  spec/heroes-spec.md`, 00:40:38). The candidate sentence above measures **11,097** vendored, +31
  (`./heroes measure` of the blind area's `spec-B.md`); its real count on this spec is the spec-warden's.
  **The same sentence was priced at panel 266**, as its spec-warden's *c0*: **+36 real, measured** (14,517
  to 14,553, digest `5c4b46a857bca2ef`, taken 2026-12-04) and +31 vendored, on panel 266's spec
  (`docs/panel/266-reports/spec-warden.md:44`); a reading of another spec, carried, not this one's.
- **The CI's legs**: `macos-26`, `ubuntu-26.04`, `ubuntu-26.04-arm`, `windows-latest`
  (`grep -oE` over `.github/workflows/ci.yml`: `macos-26` 7, `ubuntu-26.04-arm` 5, `windows-latest` 5;
  `ubuntu-26.04` 11 with its `-arm` mentions and 6 without them, `grep -oE 'ubuntu-26\.04(-arm)?' | grep
  -cx 'ubuntu-26.04'`).

## The routes (ask what would make one nobody listed exist)

- **(b′) with (g)**, the proposal: per-member objects, each keyed on its own text and reach, sealed and
  served alone; a member left out only where `-fsyntax-only` refuses it too; the refusal kept beside the
  member's key and told at a link that needs it.
- **(b′) without (g)**, panel 266's stage C on today's one archive and one `-M`, with its holes closed
  some other way (today's `stood.held`, a record of the refusal in the key).
- **(c)**, today's R2 kept whole: every layer program stops, told as the machine's.
- **Panel 260's (i)**, a link-driven closure, members added for the names the linker reports missing to a
  fixed point, never the whole archive: listed there as unbuilt, never judged (266's critic, § 2).
- **The machine told from the project by the runtime**, not by where clang stopped: where the runtime's
  key is a release's whose CI compiled every member for this target, a refusal is the machine's, else
  the project's (266's critic, § 2). **Half built**: its instrument stands, Rule 7 compiling every member
  alone on each CI leg (above); what is unbuilt is carrying that verdict to a user's build (question 13).
- **A note on a build that left a member out and linked**: silent, as (b′) was built, or told once.
- **Added from the critic's first pass** (`272-reports/critic-briefs.md` § 5; each unbuilt, a question):
  **260's (h)**, a closure seeded by the units' own reach and widened by each member's own `-M` rows
  (question 11); **the left-out member replaced by a stub** whose every exported function aborts at run
  time naming the member and clang's words (question 12).

## The questions the sitting must answer

1. **What still refuses a member after R1?** Which supported machine (the CI's runner images, the macOS
   SDK at the stated floor, the Windows SDK, the Linux distributions, and which of them the project
   supports is part of the question) refuses a member
   today, beside a foreign header found ahead of the system's (`CPATH`, `/usr/local/include`) and a
   damaged runtime copy, both run above? The size of the class decides what (b′) buys. The CI's four
   runner images are not unrun at the dialect words: Rule 7 compiled every member alone on each at
   `295ffb2a1` (above); what is left for them is question 15's gap.
2. **Panel 266's hole 1**: a header changed between the one `-M` and a member's `-c` leaves an omission
   no row of `deps.vouched` checks (the refused member pushes no row). Does `stood.held`
   (`layer.hero:185`, its `since` read at :140, after the `-M` at :92) now refuse to publish it, does (g)
   close it by construction, or neither? Run it.
3. **Hole 2**: panel 266's telling re-asked a refused member with `-c -o`, so a full disk at the link is
   named as the member's fault. Re-ask with `-fsyntax-only`, read the refusal kept with the member's key,
   or what else? And a cause outside the key that lasts across both of (b′)'s runs (a `clang` failing
   both `-c` and `-fsyntax-only` while a marker stands): cached as the member's text?
4. **Hole 3, the project's own bug**: a member the project's own text keeps from compiling, told as the
   machine's. Defect 2788 is the class as panel 266's file uses it (:84-89, a project bug *told "did not
   compile on this machine", defect 2788's shape*); the defect itself (`gh issue view 2788`: closed
   2026-11-24) was *On Windows every program fails to build: `hero_ui_parts_gtk.c` has no platform
   guard*, a member with no platform guard, the shape Rule 7 now turns red on every leg. The instance run
   here is another: `layer.hero:620`'s test plants, at :643, a `hero_time.c` whose definition conflicts
   with its header (`conflicting types for 'hero_time_monotonic_ns'`). It is told *does not compile here
   ... what clang refused is this machine's* at exit 2 today (run 00:58:00, a runtime copy with that
   `hero_time.c`, `printers.hero`: `build/p272-prep/out/projbug-printers.err`; exits re-run above). Under
   (b′) it is also silent for every program that does not link it. Who is red, on which leg, MSVC's
   included, before a release carries it, with Rule 7 and `layer.hero:340`'s `.must()` in hand (above)?
5. **(g) itself**: what is each member's key (its own `-M`, or the shared one split per member), what
   does a warm and a cold declared build cost against today's one `-M` and one archive (on a still
   machine, the ratio read), and does (g) end the *never warm* cost of a refusal at preprocessing (266's
   critic, § 1: every layer build compiled all members cold, its cost never admitted, the load over 10
   at both of its compiler-engineer's tries)?
6. **The name only the left-out member defined**, supplied by a library in a folder the platform searches
   by itself (panel 266's compiler-engineer, § 5 and condition 4, unrun): does the link take it and print
   a wrong value at exit 0?
7. **A member another member calls**: left out, its names are missed by a member that links; who is told
   (`layer_link.why_unbuilt` names the wrong member for 147 of 223 such names by panel 266's
   ffi-pragmatist, `c_words.used` over the text)?
8. **Swift**: a member `swiftc` refuses (beside defect 3220's floor, told before any compile): left out
   the same way, or still stopping the build whole?
9. **R5's amendment, worded**, with the author's principle of 2026-11-25 and *2b* in hand; and whether a
   build that left a member out and linked says so.
10. **The spec and the message**: § 13 byte-equal or the sentence above (panel 266's R3 kept it
    byte-equal); exit 2 as the machine's or exit 1 at the group; a new diagnostic code or
    `ffi_layer_unbuilt`'s, and its words.

**Added from the critic's first pass** (`272-reports/critic-briefs.md` §§ 5 and 6): routes and questions
nobody listed, each a question the sitting must answer, none built or run by the critic or by this repair.

11. **260's (h)**: *a closure seeded by the units' own reach and widened by each member's own `-M` rows*
    (`260-briefs/00-shared.md:596`), listed by panel 260 among *(g) to (i): unbuilt questions* (its file,
    :298) and never judged; its narrower cousin (a), the archive of what a program's headers reach, was
    measured short there (:284-288: 9 member-to-member calls outside that closure on that Mac, 107 on
    Linux). Under it a program whose closure does not hold a member never compiles it, so nothing is
    omitted, cached or served for it, and the refusal reaches only a program whose closure holds the
    member, at compile time rather than at the link. (g) and 260's (h) share their instrument, each
    member's own `-M`. Why the archive with an omission rather than the closure with none, or the closure?
12. **The left-out member replaced by a stub** whose every exported function aborts at run time naming the
    member and clang's words: a program that names a left-out function links, and one that calls it stops
    when it calls. It moves the failure from the link to the run, which robustness (design.md §1.12) may
    refuse: the sitting records the stub adopted or refused, and why. The historian verifies its
    precedent: glibc's stubs for the functions a port does not implement, said to be announced by the
    linker as *not implemented and will always fail* (the critic's memory, unverified).
13. **The machine told from the project, priced with Rule 7 in hand**: Rule 7 already compiles every member
    alone on every CI leg; carrying that verdict to a user's build (a release's runtime marked *every
    member compiled on this target's leg*) is what is unbuilt. Its cost against (b′)'s, and which of
    question 4's reds it would answer.
14. **Panel 260's (i) has no precedent searched**: panel 266's historian listed *a precedent for (d)'s
    "closure first, link as judge" or for a link retried with more members* as not searched
    (`266-reports/historian.md:320-322`), and no lead of this sitting's historian sends to it. The
    historian searches it beside its five leads.
15. **Rule 7 against questions 1 and 4**: with every member compiled alone on each CI image at the dialect
    words (`WORDS`), which supported machine is left in question 1's class but a foreign header and a
    damaged runtime copy? And for question 4, what is left is **the gap between Rule 7's words** (`-std=gnu11`,
    two definitions, `-fsyntax-only`) **and the build's** (`toolchain.compile_words` and
    `flags.level_words`: `flags()`'s `-Werror=` set, the level, the debug and sanitizer words; and `-c`).
    That gap's guard is the compiler's tests' `archive(...).must()` (`layer_compiles.hero:19-23`), which
    (b′) makes pass: a member refused only inside the gap is the one (b′) would hide on every leg. Who
    turns red for it?
16. **A member `-c` refuses and `-fsyntax-only` accepts** (a backend error at `-O2` or under `--sanitize`,
    inline asm, an `error` attribute): (b′) stops the archive whole, as today. Told how, at which exit, and
    is it still *this machine's*? Panel 266's critic left it with *no seat asked whether the layer has such
    a member* (`266-reports/critic-reports.md` § 1, its table's seventh row).
17. **Per level**: the key holds `toolchain.build_words(level, sanitize)` (`toolchain.hero:175-176`), and
    `heroes run` compiles at `-O2` where `heroes build` and `heroes test` default to `-O0` (`./heroes build
    --help`). A member refused at one level alone gives a program that builds and does not run, or the
    reverse: told how?
18. **What of a member's compile environment its key holds**: `compile_words` carries the macOS floor read
    from clang's answer (`macos_floor.clang_words`, defect 3235); `CPATH` reaches the key through the `-M`
    rows (the foreign `termios.h` is a row). `SDKROOT`, `C_INCLUDE_PATH`, `MACOSX_DEPLOYMENT_TARGET`: is a
    refusal they cause cached under a key that does not hold them, hole 2's *cause outside the key* in a
    real form beside question 3's fake `clang`? Unrun.
19. **The window of hole 1**: does `stood.held` (`layer.hero:185`) see a header changed and restored between
    the one `-M` (:92) and the reading of its `since` (:140)? Part of question 2's run.
20. **Every verb that links**: `heroes run` and `heroes test` as well as `heroes build`
    (`layer_reach.for_build`, `links`, asked from `produce.hero:145`), and the harness's Rebel programs with
    `layer` groups (`tests/harness/rebel_apps_run.hero:31`, `extern "hero_time.h" layer`): one route for
    all, or a verb left on today's rule?

## Rules for every seat

- **Your copy**: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-<seat>/`, a detached
  worktree of `792b884f2`, not yet made when these briefs were written. If it is missing when you start,
  make it, `git -C /Users/joseph/Temp/heroes/heroes-lang worktree add --detach
  .claude/worktrees/272-<seat> 792b884f2`, and read `git -C <copy> log -1 --format=%h` and `git status
  --short` before anything else. Build and run only there; never in another seat's folder, never in the
  sitting's worktree `panel-272` but your report.
- **Your compiler is stage 3, never the seed's compiler alone** (the coordinator's addition of
  2026-12-11, from panel 271's critic): in your copy, `clang -I runtime seed/heroes.c runtime/runtime.c -o
  heroes-from-seed && ./heroes-from-seed build compiler/main.hero -o heroes-s2 && ./heroes-s2 build
  compiler/main.hero -o heroes`, or a byte copy of `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/round-274/heroes`;
  then `./heroes --version`, whose second line must read **`sources 0d8e35f037428249`**, the tree's key
  (`.claude/hooks/provenance.py`'s `tree_sources` of `panel-272` prints it, 01:19). Every command below
  and in your brief names that binary `./heroes`. Read at 01:19 in lane round-274 (HEAD `7da4ebd32`,
  whose `compiler/`, `runtime/` and `seed/` equal `792b884f2`'s: `git diff --stat 792b884f2 HEAD --
  compiler runtime seed` prints nothing): its `heroes-from-seed --version` reads `sources
  6a6f271f7d98b0d9`, its `heroes-s2` `sources 27306505327f225f`, its `heroes-s3` and `heroes` the tree's
  `0d8e35f037428249`, and `round-274/heroes` is `cmp`-equal to `panel-272/heroes`. It is the case
  `.claude/rules/verification.md` § The compiler that judges is a build artifact names (corrected
  2026-12-10): `compiler/library_source.hero` moved after the seed's refresh `604f28486` (`git log --
  compiler/library_source.hero`: `0baca4205`, `f9241764d`), so a compiler compiling its own library from
  the seed's carries a key that is not the tree's. Other work shares this Mac (`ls .claude/worktrees` at 00:58:
  271-blind, 272-blind, blocking-268, e-server, g-golden, h-cards, k-scram, panel-271, panel-272,
  round-274, toolchain-open-scratch); no shared build lock exists (`ls
  .claude/worktrees/rebel-scratch/locks`: absent).
- **Your report**, written as you go and not only at the end:
  `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-272/docs/panel/272-reports/<seat>.md`,
  and nothing else written in `panel-272`.
- **A `.hero` file that does not parse on purpose**, kept as evidence beside a report or a brief, is
  named `<name>.hero.txt` (panel 186's precedent: `docs/panel/186-briefs/blind-3/program.hero.txt` and its
  probes), and is cited by that name: the commit guard refuses a `.hero` in the index that does not
  parse or is not canonical (`.claude/rules/verification.md` § A suite is the last judge, layer 1). The
  briefs' own two, `blind/clock.hero` and `blind/printers.hero`, parse and are canonical (`./heroes fmt
  <f> | cmp - <f>` equal, `./heroes check <f>` exit 0, 01:18:56).
- **Never print a credential** (`gh auth status`, never `gh auth token`; a key's length, never its value).
  **No paid run** but what your brief names, with its size; one worth running goes in your report for the
  coordinator. No GitHub write. No file outside the repository's root, the session's scratchpad (under
  `/private/tmp`) included: scratch goes in your copy. Stop a process by its PID only.
- **The sitting's one paid run of model sessions is the blind seat's**: the author's *6a* of 2026-12-11,
  the llm-ergonomist's readers, **at most 20 USD in all**. Where it stands: the coordinator relays it, in
  its brief for this repair and in `.claude/worktrees/blocking-268/panel-prep-brief.md:49` (*the author's
  6a of 2026-12-11, at most 20 USD for the whole seat*); the author's own words stand in no file this
  repair found (`grep -rln '20 USD'` over `blocking-268/`, `panel-272/docs/panel/272-*` and
  `272-blind/runner`: only that brief, `llm-ergonomist.md`, `run.sh` and the critic's report, beside
  older sittings' copies under `blocking-268/linux-*`). The runner holds it below 20 by its caps
  (`272-blind/runner/run.sh`: `CAP=1.00`, `MARGIN=0.25`, `CEILING=19.00`; 16 sessions). The coordinator
  starts it; no seat does.
- **A program that may not end** is built and its binary run under `timeout`, its output bounded
  (`.claude/rules/verification.md` § A run that may not end).
- **A clock** is read only with the load and the ratio written beside it (`uptime`; `/usr/bin/time -p`,
  best of N, the first discarded); at 00:53 the load read 10.09 (`uptime`), so a duration taken beside
  other lanes is a count, never a timing.
- **A Linux container**: `heroes-linux-arm64:latest` and `heroes-linux-gtk:arm64` stand
  (`docker images`, 00:46); one container of yours at a time, removed when done. Also standing (`docker
  images` and `docker image inspect --format '{{.Architecture}}'`, 01:14:39): **`ubuntu:26.04`** (arm64,
  181 MB, *Ubuntu 26.04.1 LTS* by its `/etc/os-release`, no `clang` packaged in it), the distribution of
  the CI's two Linux legs though not their runner image; **`alpine:latest`** (arm64, 13.6 MB, Alpine
  3.25.0, musl: `/lib/ld-musl-aarch64.so.1`), a second C library; `debian:trixie-slim`, `debian:sid`,
  `debian:bullseye`, `ubuntu:24.04`, `ubuntu:22.04`, `ubuntu:20.04`, `fedora:latest` (arm64), and
  `heroes-linux:latest` (amd64, emulated on this Mac). The container `k-scram-2630` is another lane's.
- End with a verdict (adopt, adopt with conditions, refuse; a veto only where your seat has one), your
  conditions, and one falsifiable prediction with the milestone at which it becomes checkable.
