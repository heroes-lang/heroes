# Panel 272, completeness critic, SECOND PASS (the five reports)

Begun 2026-12-11 at 03:17:27 CET (`date`), stopped by an API limit after 03:22, resumed 07:01:51 (`date`;
`uptime` load 1.38). Read: `.claude/skills/panel/SKILL.md` § 3b and § 3c; the briefs (`272-briefs/00-shared.md`,
the five seats', `blind/`); my first pass (`critic-briefs.md`) with its repairs; the five reports whole
(`compiler-engineer.md` 575 lines, `ffi-pragmatist.md` 477, `spec-warden.md` 227, `historian.md` 615,
`llm-ergonomist.md` 767, `wc -l`). My copy: `.claude/worktrees/272-critic2`, a detached worktree of
`792b884f2` (`git log -1 --format=%h`, `git status --short` empty when made), its `./heroes` a byte copy of
`h-cards/heroes`, `cmp`-equal to `round-274/heroes`, `--version` `sources 0d8e35f037428249`, the tree's key.
Every run below is in that copy (`build/c2/`), TMPDIR `.claude/worktrees/272-critic-scratch/`; my Linux
container `p272-critic2-linux` (`heroes-linux-arm64:latest`, my copy mounted at `/src`). No paid run, no
credential printed, nothing written on GitHub (read-only `gh issue list --search` and `gh issue view` to look
for duplicates of the two defects), no commit, nothing outside the repository's root. Written as I go.

## 0. The compilers this pass judges with

- **This Mac, the tree**: `./heroes`, above.
- **This Mac, the route**: the compiler-engineer's `compiler/` copied file by file from its copy (eight files
  of `compiler/cli/`: five modified, three new) onto `git archive 792b884f2`, `diff -r` against its copy's
  `compiler/` and against its `build/p272-ce/linux/route/compiler`: no difference. Built by my `./heroes`
  (`build/c2/mac/route-build.log`, 03:19:35 to 03:30:35): `heroes-route`, **`sources 423ba5005dfb1973`**, the
  key the compiler-engineer reports for `heroes-g` and `heroes-g3`. One build from the tree's stage 3, as its
  `heroes-g` was.
- **Linux arm64**: the compiler-engineer's own `linux/build.sh`, its paths moved to `build/c2/linux/`, run in
  my container (`build/c2/linux/out/build.txt`, container clock UTC): clang on the seed, stage 2, stage 3
  **`sources 0d8e35f037428249`**, then the route by that stage 3, **`sources 423ba5005dfb1973`**; Debian
  clang 22.1.8, GNU ld 2.44.

## 1. The two vetoes, re-run

### 1a. The compiler-engineer's § 11, the swap shape in Linux arm64: HOLDS

Its `swap.sh`, paths moved, run 07:02 in my container with the two compilers of § 0 and its `swap.hero`,
`swap.c`, `swap.h` (copied from its `linux/swap/`; `swap.hero` `cmp`-equal to the ffi-pragmatist's
`q2/prog/swap.hero`). `build/c2/linux/out/swap/results.txt`, **the same eight rows as its own**:

| library in | compiler | runtime | build | run |
|---|---|---|---|---|
| `/usr/local/lib` | tree | tree | 1, `error[ffi_defined_elsewhere]` | |
| `/usr/local/lib` | tree | cut | 2 (R2) | |
| `/usr/local/lib` | route | tree | 1, `error[ffi_defined_elsewhere]` | |
| `/usr/local/lib` | **route** | **cut** | **0** | **0, `printing: 42 swap: 7`** |
| multiarch | tree | tree | 1 | |
| multiarch | tree | cut | 2 | |
| multiarch | route | tree | 1 | |
| multiarch | **route** | **cut** | **0** | **0, `printing: 42 swap: 7`** |

The route's stderr is `wrote swap` alone. **The mechanism, read in the route's own record**: the build folder
holds `layer-<key>.<pid>-<n>.tmp.a.left-0.txt` (the omission, private) and its `supplied-*.txt` holds the row
`platform	hero_printing_last_error	` with an **empty** answer, which is the case
`supplied_judged.platform_kept` (`compiler/cli/supplied_judged.hero:318-334`, its comment at :306-317, defect
2395's `fabs`) reads as *one definition either way* and drops. So the ffi-pragmatist's reading of which reader
drops it (its § 2b) is the one the route's own trace shows; the compiler-engineer's § 11 *the trace sees one
definition* says the same in fewer words.

### 1b. The compiler-engineer's § 13, the false *defines* on this Mac: HOLDS

No script in its `xtarget/run/`; reproduced from its report and its `planted/` (whose only difference from the
tree's runtime is two lines appended to `platform/hero_ui_parts_win32.c`, a blank and an `#error`, `diff`):
its `offered.hero` (`extern "hero_ui_parts_win32.h" layer` binding `hero_ui_parts_win32_offered`), the tree's
runtime and a copy with my own `#error` appended to that member (`build/c2/xtarget/`, 07:04 to 07:08):

| compiler | runtime | build | told |
|---|---|---|---|
| tree | tree | 1 | `error[ffi_layer_unbuilt]` at `offered.hero:1:8`, *... defines it nowhere* (R4) |
| tree | planted | 2 | R2 |
| route | tree | 1 | R4, the same |
| **route** | **planted** | **2** | ***its link needs `hero_ui_parts_win32_offered`, which the platform layer's member `hero_ui_parts_win32` ... defines, and that member does not compile here*** |

And `nm` of the route's archive built from the tree's runtime on this Mac lists **0** defined
`_hero_ui_parts_win32*` names (`nm build/layer-*.a | grep -c 'T _hero_ui_parts_win32'`): the member compiles
here and defines nothing, so *defines* is false, and the program's own error (exit 1, R4) is told as the
machine's (exit 2). Its ground 2 holds as written.

### 1c. The ffi-pragmatist's § 2b, the tree's compiler with the member's definition absent: HOLDS

Its `linux_compiler.sh` and `q7/linux.sh` folded into one script, `build/c2/ffi/run.sh`, run 07:03 in my
container with the tree's stage 3 of § 0 (`/work/tree/heroes`), its `swap.c`, `swap.h`, `swap.hero` copied
from its `.tmp/q2/`, `libswap` compiled there (`build/c2/ffi/out/results.txt`):

| `libswap` where | runtime | build | run |
|---|---|---|---|
| `/usr/local/lib/libswap.a`, header `/usr/local/include` | tree | 1, `ffi_defined_elsewhere` | |
| the same | `hero_printing.c` **empty** | **0** | **0, `printing: 42 swap: 7`** |
| `/usr/local/lib/libswap.so` (`ldconfig`) | tree | 1, `ffi_defined_elsewhere` | |
| the same | **empty** | **0** | **0, `printing: 42 swap: 7`** |

Its stand-in (an empty member, *what a link reads of a left-out member*) is an inference about (b′); § 1a's
run of the route itself, on a member refused rather than emptied, gives the same 42, so the stand-in is
**confirmed by the route as built**. Its *checkable sooner* prediction (*the compiler-engineer's stage 1
route exits 0 and prints 42*) is **held**, by § 1a (stage 2 of the route; its stage 1 `heroes-r1` was not
re-run here).

**Both vetoes stand on what they say they stand on.**

## 2. The two defects the ffi-pragmatist names standing today: BOTH HOLD at `792b884f2`, drafted, filed

**§ 7, a group's own library reaching another library's definition of a layer name.** Its `foo.c`, `swap.c`,
`foo.h`, `swap.h`, `foo.hero` copied, the two libraries compiled again in my copy (`build/c2/q7/`). This Mac,
the tree's `./heroes`, the tree's runtime, `--include inc --library lib`: **build 0, `foo: 142 swap: 7`, run 0**
(03:19); the control, `libfoo` alone and a program binding `foo_answer` alone (`build/c2/q7/ctl/`): `foo: 100`
at exit 0 (07:09), so 142 is `libswap`'s 42, not the layer's 0. The build's own trace holds
`dup	hero_printing_last_error	.../lib/libswap.a[2](swap.o)|.../build/layer-<key>.a[15](hero_printing.o)`,
unjudged (`supplied_judged.hero:124` and `:244`, `libraries.len() < 2`, read). Linux arm64, the tree's stage 3
(§ 1c's script): **`foo: 142 swap: 7` at exit 0 with the runtime whole and with `hero_printing.c` emptied**, and
`grep` of the build's trace for `hero_printing_last_error`: 0 rows (`traced`, `supplied.hero:119-143`, read).

**§ 6, a foreign C-library header on `CPATH` changing a member in silence.** Its `foreign/termios.h`
(`#include_next`, then `TCSANOW` redefined as 2) and `serial.hero` copied (`build/c2/q6/`). This Mac (03:21):
without `CPATH` build 0, `serial: 0`; with `CPATH=foreign` **build 0 (stderr `wrote serial.bin` alone), run 0**,
and the golden clock build 0, run 0, the archive's record naming `foreign/termios.h` twice. **What it changes,
measured in the object** (`ar x` of `hero_serial.o` from each archive, `objdump -d -r`): every `tcsetattr`
call's second argument is `#0x0` without and **`#0x2` with**, 5 calls of 5; `clang -E` shows `tcsetattr(fd, 0`
against `tcsetattr(fd, 2`. Linux arm64 (07:16, `build/c2/q6/linux.sh`): the same exits, 3 calls of 3, `wzr`
against `#0x2`. `compiler/cli/shadowed.hero`'s `checked` (:115-125) asks the opening's headers and the groups',
never a member's own includes (read), while its comment (:34-41) names `CPATH` among the folders it judges.

**Drafts** (the card's shape, `.claude/rules/records.md` § The issues, milestone M-homed-issues, class
`blocking`): `blocking-268/drafts/d-272-group-library-layer-name.md` and `d-272-cpath-member-header.md`, the
second checked by `heroes run tests/harness/issues.hero -- draft` (exit 0; the first had already left the
folder when I ran it). **Both were filed by the coordinator while this pass went on**: GitHub's list, read at
07:19 (`gh issue list`, read-only), holds **3241** (*Defect 3241: A library a `layer` group links calls a name
the platform layer defines ...*, 06:16:57Z) and **3242** (the `CPATH` one, 06:18:46Z). Searched first for a
duplicate (`gh issue list --search`): defect 2489 is a library defining a name a member *calls*, refused since
batch 34; 2333 and 2344 are the opening's and a group's headers; neither is either shape.

## 3. The blind seat, tallied by arm against the spec-warden's registered predictions

The key at the end of `llm-ergonomist.md`: 1-A r07 r12 r13 r14; 1-B r01 r04 r05 r09; 2-A r03 r06 r11 r15; 2-B
r02 r08 r10 r16. Each answer read in its `## answer` (16 of 16 *completed*, 2.382060 USD of the 20 the
author's *6a* allows).

| arm | answers | verdicts | confidence | spec-warden predicted | band held | result |
|---|---|---|---|---|---|---|
| 1-A | `change: none` **4 of 4** | approve 4 | 5, 4, 4, 5 | 4 of 4 | 3 or 4 | **held** |
| 1-B | `change: none` **4 of 4** | approve 4 | 4, 4, 4, 4 | 3 of 4 | 3 or 4 | **held** |
| 1-A against 1-B | 4 against 4 | | | B no higher than A | B ≤ A | **held** |
| 2-A | `unstated` **4 of 4**, `builds` 0, `stops` 0 | **object 4** | 2, 4, 4, 2 | 3 / 0 / 1 | 2-4 / 0-1 / 0-2 | **held**, all three rows |
| 2-B | `builds` **4 of 4**, `unstated` 0, `stops` 0 | approve 3, object 1 (r16) | 4, 4, 4, 3 | 4 / 0 / 0 | 3-4 / 0-1 / 0 | **held**, all three rows |

**All nine registered rows held.** The spec-warden's reason for 1-B (*at least two of four name the lever under
`choice_points`*): **4 of 4** name it (r01, r04, r05, r09, each its choice point 1) and none takes it. The B
message was the route's (the compiler-engineer's `heroes-g`, `blind-B-printers.err`), so **this arm scored the
word *defines***, which its § 13 and its condition 2 now change; the reading carries to the changed sentence
as an inference only (its own words).

**Scored against the tool, not only the prediction** (07:14:28 to 07:15:00, `build/c2/blindclock/`): the blind
seat's own `clock.hero` (sha256 `679ac1947f867edb...`, the area's), against a runtime copy whose
`hero_printing.c` is cut at 65,536 bytes, built by my `heroes-route`: **build 0, run 0** (*the clock went
forward: true*). So the four 2-B answers, `builds`, are what the route does on this Mac; the four 2-A answers,
`unstated`, stand against today's tool, which stops it (exit 2, the first pass's run at 01:15).

**What the tally decides, by the spec-warden's own words, and what nobody joined**: its report says *if 2-A
is mostly `unstated` and 2-B mostly `builds`, the sentence moves the reader, which is its price's justification
under §1.2* (§ The prediction); that is the outcome, 4 of 4 each. Its condition (2) (*2-A `stops` 3 or 4 and
1-B changing the program 2 or more*) is not met (0 and 0): no reader of any arm rewrites the program, so the
byte-equal spec costs no rewrite, measured. **And every 2-A reader objected to the spec as it stands** (4 of 4
`object`, each naming the missing sentence). Three of four 2-B readers (r02, r10, r16, each its choice point
2) named the one thing the candidate sentence leaves open, **whether `hero_time`'s own member calls
`hero_printing`**: the member-to-member call of question 7, which the sentence cannot tell a reader and which
decides the build (`hero_tls` stopping for `hero_net`, § 4b). r16 asks for *plus what those members call*.
Four readers per arm: a band of 3 or 4 cannot tell 75 % from 100 %.

## 4. Three questions no seat ran, run here on the route as built

### 4a. Question 7's direction, which the compiler-engineer's § 11 leaves *unrun*: already refused

`build/c2/q7dir/run.sh` in my container (07:09 to 07:10): `tlsfake.hero` binds `hero_tls_last_error` through
`extern "hero_tls.h" layer` and `netfake_answer` through `extern "netfake.h" link "netfake"`; `libnetfake.a`
defines every one of the 42 functions `hero_net.o` defines (`nm -g --defined-only`, type `T`), each a stub
returning 0. So a member the link takes (`hero_tls`, `hero_stream_net`) needs names of a member left out.

| compiler | runtime | build |
|---|---|---|
| tree | tree | 1, `error[ffi_defined_elsewhere]` |
| tree | `hero_net.c` empty | 1, `ffi_defined_elsewhere` |
| route | tree | 1, `ffi_defined_elsewhere` |
| **route** | **`hero_net.c` refused (`#error`), left out** | **1, `ffi_defined_elsewhere`**: *library `netfake` ... defines `hero_net_close`, ... which the platform layer's `hero_stream_net` calls ...* (two errors, one per calling member) |

Defect 2489's rule (design.md §4.19, *a name a member of the platform layer calls is the runtime's*) already
refuses it, omission or none. **So the repair the swap shape owes need not reach question 7's direction**; what
it must reach is a *bound* name (§ 1a) and, for 3241, a name a group's library calls.

### 4b. The ffi-pragmatist's condition 2 against the route: MET on Linux arm64

The same container, the route, `hero_net.c` refused, its `tls.hero` (no `netfake`): **build 2, one `^error`
line**: *its link needs `hero_net_close`, which the platform layer's member `hero_net` ... defines, and that
member does not compile here: clang stopped at `.../hero_net.c:5660`*, clang's words beneath. Today's code
read the same input (an emptied member) as 17 `ffi_layer_unbuilt` naming the callers (its § 2b, which it said
was *today's code reading (b′)'s input, not the compiler-engineer's route*). The route names `hero_net` once.
*Defines* is true here (Linux, `hero_net` defines it when it compiles). What it does not say is **through
which member** the program needs it: `tls.hero` names only `hero_tls`, and is told a member it never named
with *a program that needs nothing of `hero_net` builds* beside it. Whether a reader follows that is unmeasured
(no blind task asks it).

### 4c. Question 17, a member refused at one level alone (unrun by every seat)

`build/c2/q17/run.sh`, my container (07:11 to 07:14): `hero_printing.c` ends in `#if defined(__OPTIMIZE__)` /
`#error` / `#endif`, so `-O2` refuses it and `-O0` compiles it; each verb, each program, a fresh folder.

| compiler | `build print` (-O0) | `build clock` | `run print` (-O2) | `run clock` (-O2) |
|---|---|---|---|---|
| tree | 0, binary runs 0 | 0, runs 0 | **2**, R2 *does not compile here* | **2**, R2 |
| route | 0, runs 0 | 0, runs 0 | **2**, *its link needs `hero_printing_last_error` ... does not compile here* | **0** |

So the candidate sentence (*stops only a build whose link needs it*) is **true per build at each level** under
the route; the spec-warden's question-17 ground against it falls, run. What both compilers do is tell
`heroes run` *does not compile here* on a machine where `heroes build` compiled the same member a minute
before, naming no level, and call it *this machine's*: a refusal at one level alone is more likely the
project's or clang's than the machine's. A true message less exact than it could be (`adjacent` by the class
rules), today's and the route's alike; not drafted, the coordinator's to file.

## 5. Contradictions between seats, and which side a command settles

1. **The repair of the swap shape: the compiler-engineer's N3 against the ffi-pragmatist's condition 1.**
   N3 (CE § 11): *a bound name of a group saying `layer` that a left-out member's text names stops the build*.
   ffi condition 1: `platform_kept` keeps the refusal for **every name `layer_bound.declared_names` holds**, and
   `traced` adds the declared names any input of the line references. Three runs decide between them:
   (a) **3241's shape is out of N3's reach** (§ 2: the program binds no layer name, so N3 sees nothing; `foo:
   142` with the member present and absent), and inside ffi's (`traced` gaining the declared names `libfoo`
   references); (b) **question 7's direction needs neither** (§ 4a, refused already); (c) N3 reads the
   left-out member's *text* (`c_words.used`), the same over-approximation that makes § 1b's *defines* false,
   and its stated price, *a program binding a name a left-out member merely calls stops too*, makes the
   candidate sentence's *only* false again (that program's link does not need the member). ffi's rule reads no
   member's text and keeps the sentence true. **ffi's is the more robust and the one consistent with the
   candidate sentence**; neither is built. One risk ffi's carries, checked by reading: `declared_names`
   (`layer_bound.hero:319-341`) keeps only `own_names.reserved` words (`h_`, `hero_`, `Hero`, `HERO_`,
   `HEROES_`, `main`, `own_names.hero:205-211`), so defect 2395's `fabs` stays one definition either way;
   unrun.
2. **The spec-warden's objection against the route as built.** Its objection rests on the proposal's
   `-fsyntax-only` re-ask (its § 3) and its condition (1) lifts it to *§1.2 alone at +36* once prediction (b)
   is falsified and Swift is left out the same way. **Both are run, by the compiler-engineer** (§ 10: the asm
   slip, `clock` build 0; § 12: Swift left out), and question 17, its third shape, **run here (§ 4c), true per
   build**. So by its own condition the objection falls to price, and the blind outcome is the one its own text
   names as the price's justification (§ 3). Its verdict still reads *object* because it was written before
   those runs; the synthesis must re-read it, and it holds **only under ffi's repair**: under N3 the sentence's
   *only* is false by N3's own price (item 1). Its s1 (+52) is scoped to the re-ask route, which no seat now
   proposes (CE § 2, the historian's condition 2): s1 prices a route nobody will build.
3. **ffi's condition 2 says *with its kept refusal*.** The compiler-engineer's route keeps no refusal across
   builds (its condition 3) and the historian objects to any kept (its condition 1, H1 to H4). Read as *kept
   within this build* (the route's `.left-<n>.txt` beside its private archive), the three agree; read as
   kept beside the member's key, it is the hole CE § 7 ran open (`heroes-v`, *No space left on device* told
   after the cause had gone). The synthesis must say which.
4. **The compiler-engineer's *everything else it answers, run*** (§ 16) against its § 14: under the route's
   stage 3 one test of the compiler's ran (`--only "a link carrying the layer takes only the members"`), green
   on the tree and red with the *gap*; the compiler's other tests, the net, `cache` and ffi's condition 4
   (`layer.hero:554`, two cold builds one archive byte for byte, under (g)) are unrun. The claim is wider than
   its run.

## 6. Claims asserted and not measured, with the command that would settle each

- **(g)'s cost in time** (CE § 8: counted, not timed): a cold layer build and a warm untouched one, the tree's
  compiler against the route's, alternated, on a still machine (`/usr/bin/time -p`, best of N, the first
  discarded). Not run here either: the load read **94.98** at 07:18 (`uptime`), a VM process at 254 % CPU.
- **The route's whole test suites**: `heroes-g3 test compiler/main.hero`, `heroes-g3 run tests/harness/main.hero
  -- ./heroes-g3 cache` (the archive's keying moved) and `run`; and `layer.hero:554` under (g). Unrun by any seat.
- **The MSVC leg's red for the project's bug** (CE § 14, ffi condition 3): read (the assert outside `:371`'s
  gate), unrun; the CI's.
- ***No supported machine refuses any member*** (ffi § 1): run on this Mac and six Linux images at eight word
  sets; the CI's four runner images at the **build's** words, and the Windows SDK at any, are unrun (Rule 7's
  green at `295ffb2a1` is the dialect words alone). Command: Rule 7 at the build's words, CE's condition 4,
  on the CI.
- **CE's +50 repair lines and its 450 ceiling**: estimates; its N3 is unbuilt and ffi's condition 1 is a
  different change of a different size.
- **The 1-B arm on spec B**, the combination that ships if the sentence lands: unrun (the spec-warden's paid
  run, four sessions, at most 4.00 USD by the runner's cap), and 1-B scored *defines*, which the route must
  change (§ 3).
- **ffi § 5's COFF `/OPT:REF` and `.CRT$XCU`**: its memory, marked unverified by itself.
- **Question 18** (what of a member's compile environment (g)'s per-member key holds: `SDKROOT`,
  `MACOSX_DEPLOYMENT_TARGET`, `C_INCLUDE_PATH`): nobody ran it against (g)'s published objects, which, unlike a
  refusal, *are* kept. Command: build the clock under (g), then again with `SDKROOT` pointing at another SDK
  folder, and ask whether the member's object was served from the first key.
- **Question 20**: `heroes test` of a `layer` program and the harness's Rebel programs (`rebel_apps_run.hero:31`)
  under the route: read, unrun.

## 7. Routes nobody listed

1. **The members' `-Werror=` set kept where the project judges them, demoted where a user builds them.** The one
   machine-side refusal the sitting found on a member is ffi's musl `hero_serial`: the C library's own
   prototype (`ioctl`'s `int` request) refused by the build's `-Werror=sign-conversion`, which Rule 7's words
   accept (its § 1). A newer glibc or SDK changing a prototype's type is the likeliest future member of (b′)'s
   class, and it lives entirely in the nine `-Werror=` words of `flags.hero:147-161` (read; `-Wall` beside them stays a
   warning). Compiling the
   members with those warnings as warnings on a user's machine, while Rule 7 at the build's words keeps them
   errors on every CI leg (CE condition 4), removes that class without leaving anything out. Robustness
   (design.md §1.12) may refuse it, a `sign-conversion` on that machine being possibly real; the sitting should
   record which way and why. Unbuilt.
2. **A damaged runtime copy told as damaged, from its key, before any member compiles.** Once 3242's repair
   refuses a C-library header found in a folder `CPATH` names for a member as for the opening (ffi's § 6 closure),
   the measured class is a damaged runtime copy alone (ffi § 1, § 6). The runtime is already keyed
   (`frozen.hero`, `runtime_key`); a release that records the key of the runtime it ships could tell *the
   runtime's file `hero_printing.c` is not the release's* at exit 2, naming the file, with no omission, no
   link-time telling and none of § 1's two vetoes. It is question 13's route by a digest rather than a CI
   verdict. Whether a release records such a key is unread here: a question.
3. **260's (h)** is still unjudged by any seat with a shell (only the historian's Zig precedent, its § Lead 3);
   under it the swap shape cannot arise for a bound name whose header seeds the closure, but ffi § 3 measured
   that a header does not name its definer (141 of Linux arm64's 225 member-to-member names declared by a
   shared arm header). Why the archive with an omission and not the closure, the first pass's question 11,
   has no answer in the five reports.

## 8. Questions the sitting should ask and did not

1. **What is (b′)'s class once 3242 is repaired?** Measured: no supported machine refuses a member at eight
   word sets (ffi § 1); the CPATH half leaves the class under 3242's repair; left: a damaged runtime copy and
   future C-library drift. The route costs about +375 code lines and two repairs (CE § 15). The author's *2b*
   rules that a sitting builds it; what the sitting owes is the cost weighed against that class, which no
   seat wrote.
2. **The member named through which member** (§ 4b): the route tells `hero_net` for a program that names
   `hero_tls` alone.
3. **The level** (§ 4c): a refusal at one level alone is told as the machine's at every verb.
4. **Question 9, R5's amendment worded**: no seat wrote it. **Question 12, the stub**: the historian objects
   (advisory); no seat with a veto ruled. **Question 13**: unpriced (CE § 13 declines it).

## 9. Summary

- **Both vetoes hold, re-run in my own copy**: the route links `libswap`'s `hero_printing_last_error` and
  prints 42 at exit 0 in Linux arm64, both folders (§ 1a); it tells *defines* of a Win32 member that defines
  nothing on this Mac, exit 2 where the program's own error is exit 1 (§ 1b); the ffi-pragmatist's
  stand-in gives the same 42 with the tree's compiler, static and shared (§ 1c), and the route confirms it.
- **Both defects of today hold** on this Mac and Linux arm64 (`foo: 142`; `tcsetattr` passed 2 for 0), drafted
  and filed by the coordinator as **3241** and **3242** (§ 2).
- **The blind seat: nine of nine registered rows held**; 2-B's `builds` is what the route does; by the
  spec-warden's own words the outcome justifies the sentence's +36, and by its condition (1), now met (CE §§
  10, 12 and § 4c here), its objection falls to price, **under ffi's repair, not CE's N3** (§ 5.1, 5.2).
- **New runs**: question 7's direction already refused (§ 4a); ffi's condition 2 met by the route (§ 4b);
  question 17 true per build, told without its level (§ 4c).
- **Missing**: the route's whole tests and `cache`; (g)'s time (load 95 here); the runner images and Windows at
  the build's words; 1-B on spec B; questions 9, 11, 13, 18, 20; two routes (§ 7.1, 7.2).

**Closed 07:21:45** (`date`): `p272-critic2-linux` had already exited (its `sleep 14400` ended about 07:19; the
libraries it held in its system folders went with it) and was removed (`docker rm`; `docker ps -a` lists none
of mine); no process of this pass runs (`pgrep -f 272-critic2`: none). My copy's tracked files are untouched
(`git status --short` empty; the scratch is under its ignored `build/c2/`). No paid run, nothing written on
GitHub, no commit.
