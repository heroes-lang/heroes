# Panel 272: a member of the platform layer that does not compile here is left out of that build alone, each member compiled and served on its own, and a name the layer declares stays the layer's

**Status: provisional, author ratification pending.** Convened 2026-12-11 by the coordinator of
M-homed-issues, on feature 3094 and on the author's *2b* of 2026-12-04 (panel 266's file, § Author's
verdict, meant as: *leaving out a member that does not compile here is not the fallback refused on
2026-11-25; a later sitting builds that route*). The shared brief was written from 00:53, the completeness
critic's first pass began at 00:59:47, and the briefs were repaired from 01:17 (`00-shared.md`'s head); the
seats sat from about 01:24 (the spec-warden registered its predictions at 01:24:11), the ffi-pragmatist
closed at 02:12:48, the blind sessions ran from 02:19:03 to 02:28:03 (`272-blind/runner/run.log`), the
compiler-engineer finished at 03:13:51; the critic's second pass began at 03:17:27, was stopped by an API
limit after 03:22, resumed at 07:01:51 and closed at 07:21:45. This synthesis was begun at 07:22:42,
stopped by the account's limit until 12:02, and written from 14:08 (`date` at each). The sitting's tree:
`792b884f2` (`origin/main` when the briefs were begun). Briefs: `docs/panel/272-briefs/`; reports:
`docs/panel/272-reports/`; the evidence kept: `272-reports/evidence.md`.

## The proposal, as put to the seats

From `272-briefs/00-shared.md` § The proposal, in ten lines, verbatim:

> A member of the platform layer that clang refuses where a program is built, and refuses again under
> `-fsyntax-only`, is left out of that build's archive: a program whose link needs no name of it builds
> and runs; one whose link misses a name it defines stops at exit 2, told as the machine's (the member,
> where clang stopped, clang's words), never *defines it nowhere*. Each member is compiled, keyed and
> served alone (panel 260's route (g)), so a header changed between keying and compiling, a failure
> outside the member's text (a full disk) and the project's own bug publish no omission and name no
> false cause. Panel 260's R5, *a declared build pays R6 whole*, becomes *every member that compiles
> here*; panel 266's R2 narrows to a link that needs the refused member. Spec § 13 byte-equal, or (the
> sitting's question 10; `docs/panel/272-briefs/blind/spec-B.diff`):
>
> ```diff
>  ... and a build links the layer only where a module it compiles holds a group saying `layer`.
> +A member of the layer that does not compile where a program is built stops only a build whose link needs it, which is told the member and why.
> ```

With it, the routes of `00-shared.md` § The routes ((b′) with (g), (b′) without (g), (c), panel 260's (i),
the machine told from the project by the runtime, a note on a build that left a member out) and twenty
questions, eleven to twenty added from the critic's first pass (260's (h), the stub, question 13's pricing,
Rule 7's gap, `-c`-only refusals, the level, the key's environment, every verb that links).

## How it sat

Full panel (a diagnostic's words, a sentence of spec § 13, and architecture: what the layer's archive
holds and what its cache keeps), five seats and the completeness critic.

- **The critic read the briefs first** (`272-reports/critic-briefs.md`, from 00:59:47) and failed three
  framing facts; the briefs were repaired from 01:17, with routes and questions 11 to 20 added, before any
  seat started.
- **Two seats built and ran.** The compiler-engineer built the route in its copy as three compilers:
  (b′) whose omission is never published (`heroes-r1`, stage 1), (b′) without (g) on today's one archive
  (`heroes-v`), and (b′) with (g) (`heroes-g`, `heroes-g3`), each run against planted runtimes on this Mac
  and in Linux arm64 (its §§ 2 to 15). The ffi-pragmatist compiled the 44 members alone under eight word
  sets on eleven machine configurations, linked the shapes in C alone, and ran the tree's compiler in
  Linux arm64 (its §§ 1 to 8). The spec-warden priced the candidate and three wordings of its own on the
  instrument that judges (`claude-opus-5`). The historian, with no shell, read 26 precedents, every one
  marked `verified`, and wrote no hour.
- **The blind seat sat**: sixteen `claude -p` sessions, four per arm (1-A today's message, 1-B the built
  route's, 2-A the spec at the tree, 2-B the candidate sentence), 2.382060 USD of the 20 the author's *6a*
  of 2026-12-11 allows; the spec-warden's predictions copied and hashed by the runner before the first paid
  session (`runner/warden-at-20261211-021903.md`); every scan clean.
- **The critic's second pass** (`272-reports/critic-reports.md`) re-ran both vetoes in its own copy (both
  hold), found the two defects the ffi-pragmatist named standing on both machines, drafted them, and ran
  three questions no seat had run (its § 4: question 7's direction, the ffi-pragmatist's condition 2,
  question 17). The coordinator filed the two defects as **3241** (06:16:57Z) and **3242** (06:18:46Z).

**Faults of the sitting itself, recorded** (`.claude/rules/records.md` § And the record says whose idea
it was):

- **The critic's second-pass worktree, `272-critic2`, was gone before its evidence was kept**: at 12:02
  `ls` answered *No such file or directory* and `git worktree list` no longer listed it; the sweep is the
  likely remover, an inference (`272-reports/evidence.md`). Its runs survive in its report, which quotes
  each command and its answer, and in the bodies of 3241 and 3242.
- **The blind sessions' own context named the place**: r09 answered that the agent's system prompt held
  the working directory's path, which names the repository and a worktree (its `## context`); every
  other reader answered no, and every scan read `names=0`.
- **Two verdicts outran the runs that bear on them**: the spec-warden's *object* was written before the
  compiler-engineer's § 10 and § 12 met its condition (1), and the compiler-engineer's *everything else it
  answers, run* is wider than its § 14's one test (the critic's § 5.2 and § 5.4). Both are read below as
  the runs say.
- **No clock was read**: the Mac stood at load 24 to 38 through the compiler-engineer's counts (its § 8)
  and at 94.98 at the critic's close (its § 6), so (g)'s cost in time is a count, never a timing.

## The verdicts

| seat | verdict | section | cost or delta | prediction | condition |
|---|---|---|---|---|---|
| compiler-engineer | **veto**: (b′) without (g) vetoed; the proposal as worded objected to (*refuses again under `-fsyntax-only`*, *the refusal kept beside the member's key*); (b′) with (g) as built vetoed until two repairs are built and run (the swap shape, the false *defines*) | §1.12, §4.17, §1.7 and Part 5, §1.1 | **+325 code lines** by the layout rule, eight modules of `compiler/cli/`, three new; +528 −125 by `wc`; about +375 with the repairs, an estimate; 0.18 % of 180,927; 0 lines in lexer, parser, checker, IR, emitter, runtime, seed (its § 15) | at the step that lands (b′), at most 450 code lines, every one under `compiler/cli/` | 1 the swap shape stops (exit 2, the member told); 2 never *defines* for what the build could not compile; 3 (g) with no refusal kept and no `-fsyntax-only` re-ask; 4 the project's bug red twice, `linked_program`'s assert and Rule 7 at the build's words, `-c`, `-O0` and `-O2`; 5 no private archive left behind, `layer_swift.hero` split. All five lift the veto to approve |
| ffi-pragmatist | **veto**, on *a link that can take another definition than the member a program binds*, lifted by condition 1 alone; not on the ABI | §4.19 :2902-2903, §1.12 | no layout, ownership, `str` or refcount crosses differently (its §§ 4, 5, 8); its rule two changes in `compiler/cli/`, unpriced | at the landing step, panel 266's `swap.hero` in `heroes-linux-arm64`, `hero_printing.c` planted with `#error`, `libswap.a` in `/usr/local/lib`, exits non-zero with no binary; sooner, the compiler-engineer's stage 1 exits 0 and prints 42 | 1 a name a header of the layer declares is never one definition either way; 2 told once, naming the left-out member; 3 the project's bug red on every leg, Rule 7 with the build's `-Werror=` set; 4 (g)'s archive is today's to a linker |
| spec-warden | **object** (not a veto) to the candidate sentence; **approve** every route with § 13 byte-equal | §1.6, §1.2, §4.17 | byte-equal 0 (14,553 real, `2d45068977ed8ddd`); candidate **+36 real** (14,589), **+31 vendored** (11,066 to 11,097); s1 +52, s2 +42, s3 +28 real; with the FFI floor's 60, 14,649 against 16,384 | (a) the blind rows below; (b) at the landing step, `clock.hero` against a runtime whose `hero_audio_coreaudio.c:62` reads `.linker_optoin` exits 2; (c) byte-equal, the pin stays `14553` / `2d45068977ed8ddd` | (1) (b) falsified and Swift left out: the candidate becomes true, §1.2 alone at +36; (2) 2-A `stops` 3 or 4 and 1-B changing the program 2 or more; (3) a sentence adopted is true of the route as built, re-priced on the landing tree |
| historian (advisory) | **approve** (b′) with (g), with conditions; **object** to a refusal served from a cache across builds and to the stub as the default | precedent, H1 to H26 | none | if (b′) lands with a refusal served across builds, a defect by the second `m-*` tag after it whose refusal a cold build directory does not reproduce; void if none is kept | 1 no refusal served across builds (N1); 2 the re-ask not read as telling a shared cause apart; 3 the strict form red on every CI leg; 4 a member another member calls told by its own name and clang's words; 5 the left-out names checked before the link (N3), or question 6 shown closed on each leg; 6 the stub not the default |
| llm-ergonomist (blind) | 1-A `change: none` 4 of 4, approve 4; 1-B `change: none` 4 of 4, approve 4; 2-A `clock: unstated` 4 of 4, **object 4**; 2-B `clock: builds` 4 of 4, approve 3, object 1 (r16) | the thesis | 2.382060 USD, sixteen sessions | the readers' own | none |

**The blind tally beside the spec-warden's registered rows** (registered 01:24:11, before any session;
`llm-ergonomist.md`'s answers by its key; `critic-reports.md` § 3):

| arm | counted | predicted | held at | read | |
|---|---|---|---|---|---|
| 1-A (today's R2 message) | `change: none` | 4 of 4 | 3 or 4 | **4 of 4** (r07 r12 r13 r14; confidence 5, 4, 4, 5) | held |
| 1-B (the route's message) | `change: none` | 3 of 4 | 3 or 4 | **4 of 4** (r01 r04 r05 r09; 4, 4, 4, 4) | held |
| 1-A against 1-B | `change: none` | B no higher than A | B ≤ A | 4 against 4 | held |
| 2-A (the spec at `792b884f2`) | `unstated` | 3 of 4 | 2 to 4 | **4 of 4** (r03 r06 r11 r15; 2, 4, 4, 2) | held |
| 2-A | `builds` | 0 of 4 | 0 or 1 | 0 | held |
| 2-A | `stops` | 1 of 4 | 0 to 2 | 0 | held |
| 2-B (the candidate) | `builds` | 4 of 4 | 3 or 4 | **4 of 4** (r02 r08 r10 r16; 4, 4, 4, 3) | held |
| 2-B | `unstated` | 0 of 4 | 0 or 1 | 0 | held |
| 2-B | `stops` | 0 of 4 | 0 | 0 | held |

All nine rows held. Every 1-B reader named dropping the printing call under `choice_points` and none took
it. Every 2-A reader objected to the spec as it stands, each naming the missing sentence. Three 2-B readers
(r02, r10, r16) named the one thing the sentence leaves open, whether `hero_time`'s member itself calls
`hero_printing`. **1-B read the route's message as built, the word *defines* included**, which R3 below
changes; its reading carries to the changed message as an inference only. The 2-B answer is what the route
does: the blind seat's own `clock.hero` against a cut `hero_printing.c`, built by the route, exits 0 and
runs (`critic-reports.md` § 3, 07:14 to 07:15); today's compiler stops it at exit 2 (the first pass's run,
01:15).

## What was measured

Every number below is its report's, with the command beside it there.

| what | reading | where |
|---|---|---|
| the members | 44 C and 6 Swift | `00-shared.md` § What the tree holds today |
| which supported machine refuses a member | **none**: 0 refusals of 352 (44 members, eight word sets) on this Mac (Apple clang 21.0.0), `ubuntu:26.04` (21.1.8), trixie (19.1.7), sid (23.1.7), `ubuntu:24.04` (18.1.3, the floor), Fedora 45 (23.1.6), `heroes-linux-arm64` (22.1.8) | `ffi-pragmatist.md` § 1 |
| below the floor and on musl | `ubuntu:22.04` and `20.04` refused by the floor first; Alpine 31 refusals in four members, 7 with `linux-headers`, `hero_serial` alone at the build's `-Werror=sign-conversion`; Alpine cannot build the seed (`dladdr1`, `dlvsym`) | `ffi-pragmatist.md` § 1 |
| a foreign header ahead of the system's, the silent half | `CPATH` naming a `termios.h` that moves `TCSANOW` to 2: build 0, run 0, every `tcsetattr` call's second argument `#0x2` (5 of 5 on this Mac, 3 of 3 in Linux arm64) | `ffi-pragmatist.md` § 6; `critic-reports.md` § 2 (defect 3242) |
| a group's library reaching another library's definition | `foo: 142` at exit 0 on both machines, member present or absent; the Darwin trace's `dup` row unjudged (`supplied_judged.hero:124`, `:244`), Linux's name untraced (`supplied.hero:119-143`) | `ffi-pragmatist.md` § 7; `critic-reports.md` § 2 (defect 3241) |
| the swap shape under the route | Linux arm64, `hero_printing` cut, `libswap` in `/usr/local/lib` and the multiarch folder: build 0, `printing: 42 swap: 7`; the tree's compiler, member present: exit 1, `ffi_defined_elsewhere`, both files named | `compiler-engineer.md` § 11; `ffi-pragmatist.md` § 2b; `critic-reports.md` § 1a, § 1c |
| why | the left-out member makes the platform probe answer "" and `supplied_judged.platform_kept` (:330-331, written for defect 2395's `fabs`) drops the refusal | `ffi-pragmatist.md` § 2b |
| the false *defines* | a Win32 name bound on this Mac told as a Mac member's refusal, exit 2, where R4's exit 1 is right; 309 names, 102 named by C members compiled here, an upper bound | `compiler-engineer.md` § 13; `critic-reports.md` § 1b |
| holes 1 and 2 | (b′) without (g): a cause outside the key (a `clang` failing while a marker stands) published under the key and served, the next build told *No space left on device* at exit 2 after the cause was gone; under (g) every step 0 and 0 | `compiler-engineer.md` §§ 5, 7 |
| members compiled per build | untouched machine 44 cold, 0 warm (base, v and g alike); a refusing machine: base 14 and exit 2 every build, v 44 every build at preprocessing (never warm), **g 1** | `compiler-engineer.md` § 8 |
| the cache | a fresh `build/` after the clock program 16 MB under (g) against 13 MB; a refusing build leaves a private archive of 2,068,960 bytes, never removed | `compiler-engineer.md` § 15 |
| question 16, a member `-c` refuses and `-fsyntax-only` accepts | the asm slip (`.linker_optoin` at `hero_audio_coreaudio.c:62`, one of 16 `.linker_option` directives in 7 members): today stops `clock` at exit 2, Rule 7 exit 0; under (g) `clock` builds 0 | `spec-warden.md` § 3; `compiler-engineer.md` § 10 |
| the project's own bug and Rule 7's gap (item 4), builds of clock, print, printers | projbug (`hero_time`): Rule 7 1, base 2 2 2, (g) 2 0 2; gap (`hero_printing`, `-Wshorten-64-to-32`): Rule 7 0, base 2 2 2, (g) 0 2 2; asm: Rule 7 0, base 2 2 2, (g) 0 0 0; `linked_program`'s assert green on the tree, red with the gap (exit 1, `left: 1`) | `compiler-engineer.md` §§ 10, 14 |
| Swift | a member `swiftc` refuses left out the same way: crypto build 2 told with `swiftc`'s words, clock 0 | `compiler-engineer.md` § 12 |
| question 7's direction | a library defining the 42 names of a left-out `hero_net` that `hero_tls` calls: exit 1, `ffi_defined_elsewhere`, by defect 2489's rule, omission or none | `critic-reports.md` § 4a |
| told once | the route: one `^error` naming `hero_net` and clang's words where today's code read the same input as 17 `ffi_layer_unbuilt`; it does not say through which member (`tls.hero` names `hero_tls`) | `critic-reports.md` § 4b; `ffi-pragmatist.md` § 2b |
| question 17, per level | `#error` under `__OPTIMIZE__`: the route builds `print` and `clock` at `-O0` and runs `clock` at `-O2`, stops `run print` at exit 2 naming no level; today stops both at `-O2` | `critic-reports.md` § 4c |
| member-to-member names | a header does not name its definer: 141 of Linux arm64's 225, 16 of this Mac's 67; the linkers name the referrer | `ffi-pragmatist.md` § 3 |
| what an omission changes | no weak definition of a member's function, no `dlsym` of a `hero_` name: whether a program links, never what a linked program runs, a whole-archive link excepted | `ffi-pragmatist.md` § 4 |
| (g)'s archive | no name defined twice across members (810 on this Mac, 843 on Linux); members must keep `hero_<m>.o`; loose objects fail on 104 undefined names | `ffi-pragmatist.md` § 5 |
| every verb that links | `build`, `run` and `test` reach the link through `assemble.hero:275`'s `round_link.linked`; `run` ran for clock (0) and print (2); `test` read, not run | `compiler-engineer.md` § 15 |
| the spec | candidate +36 real, +31 vendored; *which is told the member and why* costs 8 real | `spec-warden.md` §§ 1, 2 |

## Disagreements

Stated as they stood; the resolution says which way each went.

1. **The swap shape's repair: the compiler-engineer's N3 against the ffi-pragmatist's rule.** N3 (its
   § 11 and condition 1, the historian's N3 in another form): a bound name of a `layer` group that a
   left-out member's text names stops the build before the link. The ffi-pragmatist (its § 8, condition 1):
   **a name a header of the layer declares is the layer's**; supplied by any file but the layer's archive
   and the runtime, the build stops, both files named, by two changes, `platform_kept` never dropping the
   refusal for a declared name and `traced` adding the declared names any input of the line references.
   Run by the critic (§ 5.1): 3241's shape is outside N3's reach (that program binds no layer name) and
   inside the ffi-pragmatist's; question 7's direction needs neither (§ 4a); and N3 reads the left-out
   member's text, the same over-reading that makes *defines* false, at a stated price (*a program binding
   a name a left-out member merely calls stops too*) that makes the candidate sentence's *only* false. The
   ffi-pragmatist's reads no member's text and keeps the sentence true. Neither is built.
2. **The exit of the swap shape.** The compiler-engineer's condition 1 asks *exit 2, told the member*. The
   ffi-pragmatist's rule refuses it as the binding's own `ffi_defined_elsewhere`, which the tree's compiler
   already gives the same program with the member present (exit 1, both files; `ffi-pragmatist.md`
   § 2b), with the left-out member and clang's words beside it.
3. **Spec § 13.** The spec-warden objects to the candidate: under the proposal's re-ask its *only* is false
   (the asm slip, question 16), Swift and question 17 being the same objection unrun; it asks byte-equal,
   or a scoped s1 (+52). Since it wrote: the compiler-engineer ran the asm slip under (g) (`clock` 0, its
   § 10) and Swift left out (§ 12), the critic ran question 17 (true per build, § 4c), and the blind arms
   read 2-A `unstated` 4 of 4 and 2-B `builds` 4 of 4, the outcome its own text names as *the price's
   justification under §1.2*. Its condition (2) is not met (no reader of any arm rewrote the program), so
   the byte-equal spec costs no rewrite, measured. s1 prices the re-ask route, which no seat now proposes
   (`critic-reports.md` § 5.2).
4. **What is kept, and what is asked again.** The proposal keeps the refusal beside the member's key and
   leaves a member out only where `-fsyntax-only` refuses it too. The compiler-engineer (condition 3) and
   the historian (conditions 1 and 2, H1 to H5) refuse both: a refusal kept is hole 2 by another door, and
   the re-ask leaves question 16's class stopping every layer build. The ffi-pragmatist's wording reads
   *with its kept refusal* (`critic-reports.md` § 5.3): kept within this build, beside its private archive,
   the three agree; kept beside the member's key, it is the hole the compiler-engineer ran open.
5. **What the route's run covers.** The compiler-engineer's *everything else it answers, run* rests on one
   test of the compiler's under the route; the compiler's other tests, the net, `cache` and
   `layer.hero:554` under (g) are unrun (`critic-reports.md` § 5.4, § 6).
6. **Whether (b′) is worth its price.** The ffi-pragmatist measured the class empty on every supported
   machine at eight word sets (its § 1); once 3242 is repaired what is left is a damaged runtime copy and
   future C-library drift (`critic-reports.md` § 8.1), against about +375 code lines and two repairs. Beside
   it: question 16's class, live in the layer's own text (one misspelt letter of sixteen directives stops
   `clock.hero`, which calls only `hero_time`, at exit 2 today, `spec-warden.md` § 3, as R2 stops every
   layer build), and the C-library drift the musl
   `hero_serial` shows in miniature. The author's *2b* settled that this sitting builds the route; the
   weighing is recorded so the author can choose the conservative route below.

## The resolution (provisional, author ratification pending)

The most robust and complete resolution (CLAUDE.md § 4; § Precedence, the author's amendment of
2026-11-22), as the coordinator set it: (b′) with (g), no refusal kept across builds and no re-ask, the
ffi-pragmatist's rule over N3, the compiler-engineer's conditions 2, 4 and 5, and the ffi-pragmatist's
conditions 2 to 4. Disagreement 1 goes to the ffi-pragmatist, disagreement 2 to exit 1, disagreement 3 to
the sentence under R7's conditions, disagreement 4 to *nothing kept beyond this build*.

**R1, (b′) with (g): a member that does not compile where a program is built is left out of that build
alone.** Each member is compiled, keyed and served on its own, keyed by its own rows of the `-M` and the
build's words (panel 260's (g)); only an object that compiled is published, so a refusal is never kept
across builds and never served from a key: a refused member is compiled again by the next build (the
historian's N1; the compiler-engineer's condition 3). The refusal is clang's `-c` at the build's own words
and level, with **no `-fsyntax-only` re-ask**, so question 16's member (the asm slip) and question 17's
(one level alone) are left out of the build that refuses them and of no other; a Swift member `swiftc`
refuses is left out the same way (`compiler-engineer.md` § 12). The record of an omission lives beside
this build's private archive and goes with it (R5). **The proposal's two clauses that say otherwise,
*refuses again under `-fsyntax-only`* and *the refusal kept beside the member's key*, are struck.** One rule
for every verb that links, `build`, `run` and `test`, through `round_link.linked`, and so for the harness's
Rebel programs with `layer` groups. **The two corners the compiler-engineer's route still stops whole**
(its § 2: `crashed`, any failure that is not clang's refusal, and a layer whose every member is refused)
**follow the same rule**: left out of this build alone, nothing of them kept, told at a link that needs
them in their own words (a signal, an output not written, *no member of the layer compiles here*); a
failure of the build's own (the archive or the binary not written) stays the build's, told as it is
today. **(b′) never lands on the one archive alone** (the compiler-engineer's veto of variant v).

**R2, a name a header of the layer declares is the layer's** (the ffi-pragmatist's § 8 and condition 1):
supplied by any file but the layer's archive and the runtime, the build stops before the link, both files
named, as the binding's own `ffi_defined_elsewhere` at exit 1 where a group binds it, and where a member
was left out, the member and clang's words beside it. Two changes: `supplied_judged.platform_kept` keeps
the refusal for every name `layer_bound.declared_names` holds, whatever the platform probe answers; and
`traced` (`supplied.hero:119-143`) adds the declared names any input of the line references, so the
`dup` row the layer's archive is one side of is judged on Darwin and traced on GNU ld and lld. **This is
the repair of defect 3241, owed today with every member present, so it lands first, apart from R1.** Its
cases: § 2b's `swap.hero` refused in `heroes-linux-arm64` with the member planted and refused (the
ffi-pragmatist's prediction), in both of the platform's folders, static and shared; 3241's `foo.hero` on
both machines; on this Mac the cause told is the squatting library, not `supplied_paired`'s
`ffi_unpaired_release`, which this Mac tells today with the member gone (`ffi-pragmatist.md` § 2b); a
compiler test reaching `platform_kept` with a declared name and an empty platform answer; and defect
2395's `fabs` still building (`declared_names` keeps only `own_names.reserved` words, read by the critic,
§ 5.1, unrun). The compiler-engineer's condition 1 is met in substance: the swap shape stops before the
link, never at exit 0 and never printing 42; its exit is 1, the verdict the program gets with the member
present, since the program's own library squatting a layer name is the program's error whether or not the
member compiled. N3 is not adopted (disagreement 1); the historian's condition 5 is met by its second
branch, question 6 run and shown closed on each leg.

**R3, what the build says.** A link that misses a name only a left-out member can supply stops at exit 2,
told as the machine's, in the `layer_refused` family (code `member`), with no new code and never as
`ffi_layer_unbuilt`'s or `internal error`'s:

- **once per left-out member** (the ffi-pragmatist's condition 2), naming the member, the file and line
  where clang stopped, clang's own words, and the level the member was compiled at (question 17;
  `critic-reports.md` § 4c); where one member was left out every missing name is tied to it, and where
  several were, every left-out member is listed;
- **through which member**, where the linker names the object that referenced the name (`ffi-pragmatist.md`
  § 3: the linkers name the referrer): *the member `hero_tls` needs `hero_net_close`* (`critic-reports.md`
  § 4b; the historian's condition 4);
- **never *defines* for a member the build could not compile** (the compiler-engineer's condition 2): the
  message says the name is declared by the left-out member's header and that the build cannot tell
  whether that member defines it here, and where the name may be only another target's it adds panel
  260's R4 reading;
- the words today's message says of every layer program and which R1 makes false, *nothing `<program>`
  calls or leaves uncalled can change this* and *only a program whose groups do not say `layer` is built
  without them* (`layer_refused.hero:85`), are retired;
- **a link that succeeds says nothing**: an omission changes whether a program links, never what a linked
  program runs (`ffi-pragmatist.md` § 4), and under R2 no other file can supply a declared name.

**R4, the project's own bug stays red on every leg, twice** (the compiler-engineer's condition 4, the
ffi-pragmatist's condition 3, the historian's condition 3). `layer.hero`'s `linked_program` asserts that the
archive it links left no member out, on every target, MSVC's included; and Rule 7
(`tests/harness/layer_compiles.hero`) compiles each member alone **at the build's own words**: `-c`,
`toolchain.compile_words`, the `-Werror=` set of `flags()`, and `flags.level_words` at `-O0` and `-O2`, so
the gap and the asm slip of `compiler-engineer.md` § 10, which pass today's Rule 7 (exit 0), turn the
`runtime` suite red on the four CI legs. The whole-archive link of `layer_reach`'s every-member guard is the
project's test, where an omission must stay loud (`ffi-pragmatist.md` § 4).

**R5, the archive and the cache (g) keep.**

- **(g)'s archive is today's to a linker** (the ffi-pragmatist's condition 4): one object per member under
  `hero_<m>.o`, one index, each object's name a function of its member's key alone, and `layer.hero:554`'s
  two cold builds byte-equal under (g).
- **A refusing build leaves no archive behind** (the compiler-engineer's condition 5): its private archive
  and its omission records are removed after its link.
- **`layer_swift.hero` is split** before it takes the line it is one short of (299 of 300 under the
  route).
- **Each member's key holds every input that changes its object**, since (g)'s objects, unlike a refusal,
  are kept: question 18 (`SDKROOT`, `MACOSX_DEPLOYMENT_TARGET`, `C_INCLUDE_PATH`, `DEVELOPER_DIR`) is run
  against (g)'s published objects before the landing, and a variable found to change an object without
  changing its key enters the key (the historian's H26, ccache's discipline for the macOS clang wrapper's
  own variables).

**R6, the rulings it amends.** Panel 260's R5 reads: ***a declared build pays R6 for every member that
compiles where it is built; a member that does not compile there is left out of that build alone, nothing
of its refusal kept, and stops only a build whose link needs it, told the member and why; an undeclared
build asks nothing of the layer.*** Panel 266's R2 narrows to a link that needs the left-out member: told
as the machine's, the member, where clang stopped, clang's words, at exit 2, never `internal error`, as
R3 words it. Panel 266's R1 and R3 stand; R7 below replaces R3 if its conditions hold.

**R7, spec § 13 takes the candidate sentence, re-priced on the landing tree**: *A member of the layer
that does not compile where a program is built stops only a build whose link needs it, which is told the
member and why.* +36 real and +31 vendored at `792b884f2` (`spec-warden.md` § 1). Why a sentence and why
this one:

- **it is true of the route as resolved**: the asm slip under (g) builds `clock` (`compiler-engineer.md`
  § 10), Swift is left out the same way (§ 12), question 17 is true per build (`critic-reports.md` § 4c),
  and the spec-warden's condition (1) is met by its own words; R1's two corners and R2 keep it true where
  the compiler-engineer's route and N3 would not (a whole stop for a member a program does not need; N3's
  stated price);
- **it moves the reader, measured**: 2-A read the spec as silent 4 of 4 and objected 4 of 4, 2-B read
  `builds` 4 of 4, the outcome the spec-warden registered as the price's justification under §1.2;
- **its telling clause** (8 real of the 36) states what R3 owes a reader, and 2-B's readers used it;
- **what it does not say**, and three 2-B readers asked: whether one member needs another. The sentence
  stays true (a link needs whatever any object it takes references), and R3 says through which member;
  r16's *plus what those members call* is recorded, unpriced, not adopted.

The sentence lands **in the step that lands R1, and only if** R1 lands whole (its two corners, Swift, every
verb, every level) and R2 has landed: a corner left stopping whole, or N3 in R2's place, makes *only*
false, and then § 13 stays byte-equal and the step says so. It is measured again with `heroes measure
--refresh` on the landing tree. **Owed before that push, a paid run and so the author's**: four sessions
of 1-B on `spec-B.md` with the landed message (the spec-warden's suggestion, at most 4.00 USD by the
runner's cap; 2.382060 of the *6a*'s 20 spent), since 1-B scored the word *defines*, which R3 removes,
against spec A.

**R8, defect 3242: a member's own compile reads the C library's headers from the C library's folders
alone.** `compiler/cli/shadowed.hero`'s rule (defect 2333; panel 237's R2), which already names `CPATH`
and `C_INCLUDE_PATH` among the folders it judges (:34-41) but asks only the runtime's opening and the
headers a program's groups reach (`checked`, :115-125), reaches every member's own compile, through the
per-member `-M` rows (g) reads: a member that reads a header of the C library from a folder the build or
the environment names is **refused whole, as the opening is**, the folder, the variable and the file
named. Recommended over its alternative, the member treated as not compiling here and left out under R1,
because the search is polluted for the whole build, not for one member, and the opening already refuses
it whole (`ffi-pragmatist.md` § 6). The alternative is recorded so the author can choose it. **R1 does not
reach 3242**: (b′) acts on a refusal, and 3242's header compiles.

**Refused, with their reasons**:

- **(b′) without (g)**, on today's one archive: the compiler-engineer's veto (§ 7, hole 2 run open).
- **A refusal kept beside the member's key, and the `-fsyntax-only` re-ask**: R1 (the compiler-engineer's
  condition 3; the historian's H1 to H5).
- **The stub** whose functions abort at run time (question 12): it moves a link-time refusal to the run,
  which §1.12 refuses where the link can tell; in glibc, Windows and Apple the move came with something
  added to meet the failure earlier (the historian's H19 to H22). No seat with a veto ruled it.
- **N3** as the swap shape's repair: disagreement 1.
- **The members' `-Werror=` set demoted on a user's machine** (`critic-reports.md` § 7.1, unbuilt): a
  `sign-conversion` on that machine may be real, and R1 leaves such a member out of the build that refuses
  it rather than linking code a warning doubted; R4 keeps the set an error on every CI leg.

**Queued, unbuilt and unjudged**: 260's (h) and panel 260's (i), a closure from the units' reach widened by
each member's `-M`, and a link-driven closure. No seat with a shell judged either; the ffi-pragmatist's
§ 3 measured that a header does not name its definer, so a closure seeded by headers is short where the
linker's answer is exact (an inference from that count). Question 13 and its cousin, a damaged runtime copy
told from its key before any member compiles (`critic-reports.md` § 7.2): a release recording the key of
the runtime it ships is unread, a question.

**Owed by the landing, before its push** (`critic-reports.md` § 6; none run by this sitting):

- the compiler's own tests, the net, `run` and `cache` alone, under the landing's stage 3 (the archive's
  keying moves every layer build's key once);
- `layer.hero:554` under (g), byte for byte (R5);
- (g)'s cost in time on a still machine, `compare` between the tree's compiler and the landing's over a
  cold and a warm declared build, a loss past the floor of effect paid or named (CLAUDE.md § Verification,
  *never slow the compiler down*);
- question 18 against (g)'s objects (R5); question 20, `heroes test` of a `layer` program and the
  harness's Rebel programs (`rebel_apps_run.hero:31`);
- R2's cases (above), both machines;
- the CI's four legs after the push (the optimistic chain): MSVC's `linked_program` red for the project's
  bug, and Rule 7 at the build's words on the runner images and the Windows SDK, both unrun here;
- the 1-B re-run, if the author pays for it (R7).

## The conservative route, recorded so the author can choose it

**Spec § 13 byte-equal; today's build refusing as it does** (panel 266's R2 as ratified: a member that
does not compile here stops every program whose groups say `layer`, told as the machine's at exit 2);
**panel 260's R5 unchanged; only defects 3241 and 3242 repaired**, by R2 and R8, which are owed with every
member present and are the same under either route.

What it keeps: about +375 code lines unwritten (`compiler-engineer.md` § 15, an estimate), 3 MB less in a
fresh build folder (16 against 13 MB), the spec's 36 real tokens, the 1-B re-run unneeded, and a class the
ffi-pragmatist measured empty on every supported machine. What it gives up, measured: question 16's class
keeps stopping every layer build on one slip of the project's own text that Rule 7 does not see today
(`spec-warden.md` § 3, the asm slip, `clock` exit 2), a C library's drift of one prototype stops every layer
program on that machine (musl's `hero_serial`, in miniature), and the 2-A readers keep reading the spec as
silent (4 of 4). R4's Rule 7 at the build's words is worth landing under either route: today's Rule 7
accepts the gap and the asm slip (`compiler-engineer.md` § 10), and whether the compiler's tests'
`archive(...).must()` turns them red before a release is unrun (`spec-warden.md` § 3's finding ii).

## The two defects standing today

- **Defect 3241** (https://github.com/heroes-lang/heroes/issues/3241, open, `blocking`, `area:cli`,
  M-homed-issues): *A library a `layer` group links calls a name the platform layer defines, another library
  the program links defines the same name, and the program prints the other library's value at exit 0.*
  It predates (b′) and (b′) does not move it (the four rows of `ffi-pragmatist.md` § 7 agree). **Met by
  R2 whole**: `traced` gains the declared name `libfoo` references, and the `dup` row the layer's archive is
  one side of is judged, so the build stops, both files named. Not met by N3. Its repair's scope: R2's two
  changes and the judging of that `dup` row, in `compiler/cli/supplied.hero` and `supplied_judged.hero`,
  with R2's cases.
- **Defect 3242** (https://github.com/heroes-lang/heroes/issues/3242, open, `blocking`, `area:cli`,
  M-homed-issues): *A C-library header in a folder `CPATH` names is read by a platform-layer member's own
  compile and changes that member's code at exit 0, where the same folder standing in for a header of the
  runtime's opening or of a group is refused.* **Not met by R1**, which acts only on a refusal. **Met by
  R8**: `shadowed.hero`'s rule asked of each member's own compile, refused whole. Its repair's scope: the
  shadowed rule over the members' `-M` rows, with today's single `-M` before (g) and per member after; its
  cases the `termios.h` of `ffi-pragmatist.md` § 6 on both machines, the clock program and a `hero_serial`
  binding refused with the folder and the variable named.

## What a veto compels

- **The compiler-engineer's veto of (b′) without (g)** stands against any later route that brings the one
  archive back with an omission in it.
- **The compiler-engineer's veto of (b′) with (g) as built** lifts when its conditions are run on the
  landing's stage 3: 1 by R2 (the swap shape stopped before the link, at exit 1; disagreement 2 says why
  not 2, and the author may turn it), 2 by R3, 3 by R1, 4 by R4, 5 by R5.
- **The ffi-pragmatist's veto** lifts by its condition 1 alone, R2 landed and run: § 2b's program refused
  in Linux arm64 with the member refused, and the compiler test.
- **Panel 266's vetoes** (its file, § What a veto compels), against the route as resolved: (b) as proposed,
  a transient failure cached as an omission, is answered by R1's nothing kept; (b) without a new message
  by R3, whose *never defines* closes the half of it the compiler-engineer's § 13 found still open; (h),
  the cause read by where clang stopped, is not used; the ffi-pragmatist's (e2) is untouched, panel 266's
  R1 standing.

## Prior art

- **R1, no refusal kept across builds**: Nix removed failure caching in 2.0, Hydra no longer using it, and
  its author wrote in 2022 that transient and permanent failures are hard to tell apart; Bazel's remote
  cache stopped uploading a failed action's outputs in 2019; ccache stores no result of a failed compile;
  sccache stores none either (the historian's H1 to H4, `verified`; every page re-read 2026-12-11 by this
  synthesis).
- **R1, a component that does not compile left out and told**: setuptools' `optional` extension, whose
  failure does not abort the build and is not installed, and Ruby's `ext/extmk.rb`, which lists the
  extensions not compiled and abandons the build only for those asked for (H8, H9, `verified`, re-read
  2026-12-11).
- **R1's refusal of the stub**: glibc's stubs, Windows' delay-loaded DLLs, Apple's weak linking, Erlang's
  `undef` (H19 to H22, `verified` by the historian, not re-read here, so not in the decision's prior art).
- **R2**: the historian's H15 to H18 are a linker's choice between two definitions (H15 to H17) and a
  shared library's wrong `foo` (H18); it lists *a defect in which an omitted archive member's name was
  supplied by another library at the link* among what would change its reading (its § condition), and
  cites none.

## Found beside, for the coordinator to file by class

None stood filed at 14:06 (`gh issue list --search "created:>=2026-12-11"`, read-only).

- **The asm slip's location**: the message places clang's stop at `<inline asm>:1`, a file of no runtime,
  where the directive stands at `runtime/platform/hero_audio_coreaudio.c:62` (`spec-warden.md` § 3's
  finding i): a true message less exact than it could be, `adjacent` by the class rules.
- **The level untold**: today, `heroes run` tells *does not compile here* and *this machine's* of a member
  `heroes build` compiled a minute before, naming no level (`critic-reports.md` § 4c): `adjacent`; R3
  answers it if R1 lands.
- **Rule 7's gap told as the machine's**: a slip of the project's own text that `-fsyntax-only` cannot see
  is told *this machine's* today (`spec-warden.md` § 3's finding ii); the compiler-engineer reads R2's words
  as not false, *the runtime's files as they stand here* being in their list (its § 10). R4 makes it red on
  every CI leg.
- **musl's `hero_serial`**: a member the dialect words accept and the build's `-Werror=sign-conversion`
  refuses (`ffi-pragmatist.md` § 1); outside the supported machines while the runtime refuses musl.
- **One `link.exe` run on the Windows box** (about fifteen minutes), offered by the ffi-pragmatist for its
  § 5's COFF reading (`/OPT:REF`, `.CRT$XCU`), its memory, unverified; the CI's MSVC leg answers R4's half.

## Open and unrun

The class after 3242 (a damaged runtime copy and future C-library drift, `critic-reports.md` § 8.1); the
compiler-engineer's +50 repair lines and its ceiling of 450, estimates, with R2 a different change of
unmeasured size; COFF's archive reading; 260's (h) and (i); question 13; a release recording its runtime's
key; the route's whole tests and its time (above). The spec-warden's s1 to s3 are priced and not adopted.

## Predictions to score

- **spec-warden (a)**, the blind rows: **scored here, nine of nine held** (`critic-reports.md` § 3).
- **spec-warden (b)**, the asm slip's `clock` exits 2 at the landing step: **falsified on the route as built**
  (`compiler-engineer.md` § 10, `clock` 0 under (g)); scored again on the landing's stage 3, at that step.
- **spec-warden (c)**, the pin unchanged with § 13 byte-equal: void if R7's sentence lands; checkable at the
  landing step otherwise (`14553`, `2d45068977ed8ddd`).
- **compiler-engineer**, at most 450 code lines at the step that lands (b′), every one under
  `compiler/cli/`: checkable at that step's commits, `git diff --stat` and `suite_layout`'s `code_lines`
  (R2's lines count where they land in the same step; Rule 7's are the harness's).
- **ffi-pragmatist**, § 2b's `swap.hero` in `heroes-linux-arm64` with the member planted and refused exits
  non-zero with no binary: checkable at the landing step; its sooner half held (the route printed 42,
  `critic-reports.md` § 1a).
- **historian**, a cached refusal's defect by the second `m-*` tag after the landing: void under R1, which
  keeps none; checkable at that tag only if a landing keeps one.

## The decision

Filed by the coordinator at 14:15:05 on 2026-12-11 (`date`), open, as decision 3245,
https://github.com/heroes-lang/heroes/issues/3245 (kind `decision`, area `cli`, milestone
M-homed-issues), its `## Prior art` the re-read pages of R1.

## Author's verdict

**Pending.** A yes ratifies R1 to R8: R2 and R8 land first, as the repairs of defects 3241 and 3242; R1 and
R3 to R6 land with the conditions above; R7's sentence lands with them only if its conditions hold. What
the author may turn: the conservative route whole; R7 alone (§ 13 byte-equal with R1); the exit of the swap
shape (1 or 2); 3242 refused whole or the member left out; and whether to pay for the 1-B re-run.

**Ratified by the author's reading, 2026-12-11 at about 17:44** (the coordinator's `date` read 17:44:22 as the
answer arrived), to the coordinator's batch of the open decisions, in the author's words meant as: *2a, 2bis-a,
3a, 20 dollars*. So R1 to R8 are adopted as § The resolution writes them, R7's sentence landing only under its
own conditions (R1 landed whole, R2 landed, re-priced on the landing tree); the swap shape's exit is 1,
`ffi_defined_elsewhere`, as the synthesis adopted it and not the compiler-engineer's condition 1's exit 2; 3242's
header is refused whole, R8 as written; and the 1-B re-run is authorised, blind sessions on the amended spec with
the landed message, run after R3's message lands, at most 20 USD by the author's figure (the sitting's estimate was
at most 4.00 USD for four sessions). Decision 3245 is closed on this reading.

## The 1-B re-run, 2026-12-12

R7's owed paid run, on the author's reading of 2026-12-11 at about 17:44 (at most 20 USD), run after R3's
message landed (feature 3094, `c7173875c`, round 274's head `29dc27ab6`) by round 274's compiler agent. The
runner's `run.log` reads its paid sessions from 05:42:43 to 05:44:58. **Four readers of task 1-B on
`spec-B.md` with R3's message**, the combination the spec-warden named (its report's last paragraph). The
first run's 1-B paired the route's message with spec A, and § The blind tally says its reading carried to
the changed message only as an inference.

- **The inputs**: `spec-B.md` (sha256 `8b22c4ce...`), `brief.md`, `printers.hero` and `task1-A.md` are the
  registered bytes of 2026-12-11 01:24:11. `build-output.txt` (sha256 `3dd0d754...`) is the round's judge's
  stderr. The judge was stage `heroes-1b`, built from `l-272` at `29dc27ab6` by `heroes-m3`, `sources
  1f7a89d3176f4fcf`, the tree's key by `provenance.tree_sources`. It built the blind area's `printers.hero`
  against a runtime copy whose `hero_printing.c` is `head -c 65536` of the tree's (byte-equal at
  `792b884f2`), and exited 2 with no binary. So `task1-B.md` is `task1-A.md` (status 2). The message no
  longer says that the left-out member defines `hero_printing_printers`. It says that no member this build
  compiled defines it, that `hero_printing` was left out at `-O0` with clang's line and words, and that
  until it compiles the build cannot tell whether it or no member defines the name.
- **The run**: panel 272's runner, changed only in its inputs, labels and the spec-warden's path, its diffs
  inside the evidence below. The free preflight on task 1-B's inputs cost 0 and scanned clean. The
  spec-warden's report was copied and hashed before the first paid session (`warden-at-20261212-054243.md`,
  `18394477...`). Four sessions ran, each counted (`subtype` success, `is_error` false, `terminal_reason`
  completed). **0.611669 USD** by `tools/spent.py` over `out/*/run.json`, so 2.993729 for the blind seat's
  two runs together. Every scan read prompt alone, `reader` and no commit, no `CLAUDE.md` or memory, and
  `names=0`. All four readers answered `context` with the directory's files and the system prompt's working
  directory and date, nothing else.

| arm | counted | registered | held at | read | |
|---|---|---|---|---|---|
| 1-B re-run (spec B, R3's message) | `change: none` | 3 of 4 | 3 or 4 | **4 of 4** (r01 r02 r03 r04; confidence 5, 5, 4, 4) | held |
| 1-A against the 1-B re-run | `change: none` | B no higher than A | B ≤ A | 4 (1-A, the first run) against 4 | held |

The verdicts were **approve 4**. As in the first reading, every reader named dropping the printing call
under `choice_points` and none took it, and each gave the program's purpose as the reason. All four cited
§ 13's candidate sentence under `sections`. r04 alone took R3's new clause as a choice point (*cannot tell
whether it defines ... on this target, or no member does*) and chose to repair the runtime before judging
whether the name is another target's. The spec-warden's void clause (a message saying in so many words that
changing the program is the remedy) does not apply: the message says a program that needs nothing of
`hero_printing` builds, as the first run's did. Condition (2)'s half, 1-B changing the program 2 or more,
read 0 of 4.

What this settles and what it does not: the inference above is now a measurement for spec B with R3's
message. Whether R7's sentence lands is still decided by R7's own conditions (R1 landed whole, R2 landed,
re-priced with `heroes measure --refresh` on the landing tree), which this run does not touch.

The answers, verbatim, and the key are in `272-reports/llm-ergonomist-1b-rerun.md`.
`272-reports/evidence-1b-rerun.tar.xz` (56,208 bytes, 85 files, sha256 `f4a9cd26...`) holds the area
`.claude/worktrees/272-blind2/` without its `homes/`, `tmps/` and the sessions' `.git`, and the message's
build: the ticket's script and log, the judge's `--version`, the cut member, `printers.hero`,
`printers.err` and its status, and the scoring script.

## Scored at M-homed-issues' close, measured 2026-12-14

- **spec-warden (b), the asm slip's `clock` at the landing: falsified**, as the prototype read. On
  this Mac with round 274's compiler (`heroes 0.7.0`, `sources 52a1c0f83967d8c5`, the tree's key at
  `1b861804b`, on `main` since that day), a copy of `runtime/` whose
  `platform/hero_audio_coreaudio.c` line 62 reads `.linker_optoin`, and a fresh build folder:
  `HEROES_RUNTIME=<copy> heroes build docs/panel/272-briefs/blind/clock.hero -o clock` exits 0 and
  writes a binary of 573,192 bytes, the build's frozen runtime holding the slip. The control, the
  same runtime under `tests/golden/run/fixedbugs-a-program-taking-the-audio-member-links-at-every-level.hero`,
  exits 2 with no binary, its words naming `hero_audio_coreaudio` left out *because it does not
  compile here at `-O0`: clang stopped in the member's inline assembly, at its line 1: unknown
  directive*. So the slip is seen, and R1 leaves the member out of a build whose link needs nothing
  of it, which is what the sitting adopted.
- **spec-warden (c): void by its own clause.** R7's sentence landed at `2a093e155` (2026-12-12), one
  line of § 13; `heroes measure spec/heroes-spec.md` reads `real 14739`, the pin
  `60b28ee16d31111c` (`tests/harness/suite_spec.hero`), not `14553` and `2d45068977ed8ddd`.
- **compiler-engineer: falsified on the count, held on the place.** (b′) landed with R1 and R3 to R6
  at `c7173875c` (feature 3094): **+583 code lines** by `suite_layout.hero`'s `code_lines`
  (replicated in Python over `git show` of each file, the suite not run), past the 450 registered,
  in fifteen files every one under `compiler/cli/`: four new, `layer_left` +177, `layer_member` +118,
  `layer_swift_run` +96 and `value_layer` +52, and `layer_refused` +66, `layer_compiled` +50, `layer` +32,
  `clang_jobs` +9, `deps` +7, `produce` +7, `round_link` +6, `layer_reach` +1, `told_failure` +1,
  `value_run` -2, `layer_swift` -37. R2 landed in a step of its own (`b7f642d99`) and is not counted.
- **ffi-pragmatist: held as worded; the plant does not decide it.** In `heroes-linux-arm64` (`--pull never`),
  the tree at `1b861804b` copied by `git ls-files`, the compiler built there from the seed in two stages and a third
  (stage 2 `sources 4bd7ac0728db56c1`, stage 3 `sources 52a1c0f83967d8c5`, the tree's key), `libswap.a` from panel
  266's probe in `/usr/local/lib`, and a copy of `runtime/` whose `platform/hero_printing.c` takes an `#error` as its
  line 3075: § 2b's `swap.hero` exits 1 and writes no binary, by stage 2 and by stage 3, its words seven lines of
  `error[ffi_defined_elsewhere]` naming `/usr/local/lib/libswap.a(swap.o)`. The control, the runtime unplanted, reads
  the same bytes, exit 1 and no binary: R2 (`b7f642d99`, defect 3241) refuses the program whether or not the member
  is planted, so the sooner half's `printing: 42 swap: 7` no longer prints and the exit is R2's, not the left-out
  member's. The plant reached the layer: a program taking the layer alone, `solo.hero`, with the same planted copy and
  no `libswap`, exits 2 naming `hero_printing` left out and clang's words at line 3075, and with the clean copy builds
  and prints `printing: 0`. Read by a seat's agent at the close, its files under
  `.claude/worktrees/blocking-268/checks/r274/pred/swap-272ffi/`, not kept in the tree.
- **spec-warden (a)** and **the historian** were scored above. Nothing more is owed here.
