# Panel 266, completeness critic, second pass: the four reports

Read 2026-12-04, about 01:00 to 01:17, against the frozen tree `a35d46626`
and the seats' copies under `.claude/worktrees/p266-*/`. Reading only: no
compiler built, no program built or run, no container, no paid run, no GitHub
write, no credential read. The one GitHub read was `gh issue view 2788`
(title, state, labels). No verdict. Every line says the command or the file
and line it rests on; what I did not run says so.

## 0. What I re-ran, and it held

| claim | seat | command | result |
|---|---|---|---|
| stage C's diff is the one reported | CE | `shasum -a 256 build/p266-ce/route-c.diff` | `cfbe2569...432c46a`, 348 lines: same |
| a killed clang stops the archive, never an omission | CE | read `clang_asked.hero:131-149` | a signal, or the driver's *failed due to signal*, is code `crashed`; `refusal_of` passes only code `clang`: held |
| one `-M` over all members; one member that does not preprocess leaves `reaches` absent, so nothing is served warm | CE, ffi | read `reached_each.hero:38-50`, `layer.hero:83-96` in CE's copy | held |
| `:406` sits under `if !link_flags.msvc(t.target)` | CE | `sed -n 360,366p; 400,408p compiler/cli/layer.hero` | `:364`: held |
| the disagreeing `cups.h` stops clang inside the runtime's text | CE, ffi | `grep -o 'hero_printing.c:[0-9]*:[0-9]*' out/c-cups-print.txt` | `1869:16` (CE); ffi's `1870:16` is another assert of the same block: held |
| stage C: clock 0/0 and print 1 on `#error`; transient exit 2 then 0 | CE | `out/c-error-*.txt`, `out/transient-c.txt`, `out/q2-c.txt` | held, exit codes written in the files |
| 223 names, 76 to the definer, 147 to another member | ffi | `cut -f1-3 build/p266/joined.tsv \| sort \| uniq -c` | 147 / 76: held (98 of them `hero_ui_gtk` names told as `hero_ui.c`'s) |
| `cups/cups.h` is the only `__has_include` in the layer | brief, ffi | `grep -n __has_include runtime/platform/*` | held (one more is in `runtime/runtime.c:153`, `xlocale.h`, outside the layer) |
| the CI's Linux legs are Ubuntu 26.04; no workflow installs CUPS | ffi | `grep -n 'runs-on\|ubuntu-' ci.yml`; `grep -in cups .github/workflows/*.yml` | `ubuntu-26.04`, `-arm`; no CUPS line: held |
| defect 2788 was a Windows case of the project's own bug | CE | `gh issue view 2788` | *On Windows every program fails to build: `hero_ui_parts_gtk.c` has no platform guard*, `blocking`, closed: held |

## 1. The `-fsyntax-only` rule (route (b′)), one row per way a member fails

The rule is `layer.hero` (CE's copy) `compiled`: a member whose `-c` returns
code `clang` is asked again `clang <words> -fsyntax-only <member> -I <runtime>`,
and left out only where that answers code `clang` too.

| failure | what (b′) does | status |
|---|---|---|
| a header that disagrees (`_Static_assert`) | left out, served warm under a key that holds the header | run by CE |
| `#error` in a member or in a header; a header missing | left out; `-M` fails, so **every** layer build on that machine compiles all 43 members cold | run by CE; its cost **never admitted** (load over 10 twice: 6.79 to 8.06 s against 2.53 to 2.73 s) |
| a full disk at `-c` | `-fsyntax-only` writes nothing, compiles, the archive stops | run with a fake `clang` that failed `-c` only; a real full disk unrun. `flags.hero` has no `-fmodules` (grep), so no module cache is written |
| a killed clang | code `crashed`, the archive stops (stage A on) | read, not run |
| **a cause outside the key that lasts across both runs** | **left out and cached as a text refusal** | **unprobed**: the probe is the transient one with a `clang` that fails BOTH `-c` and `-fsyntax-only` while a marker stands |
| **a header changed between the one `-M` and the member's `-c`** | **the omission is published under the key of the bytes `-M` read**. The refused member puts no row into `built.covered` (`continue` before `rows.push`), and `deps.vouched` checks only the compiled members' rows. Once the header is back to those bytes, the omission is served warm. `refused_naming` then finds the member compiles and falls back to *"defines it nowhere"* | **an inference from the code, unrun**; the base publishes nothing on a refusal, so the hole is (b′)'s own |
| a refusal only `-c` sees (a backend `-Werror`, inline asm, an `error` attribute) | the archive stops whole, as today | CE says so; no seat asked whether the layer has such a member |
| a broken member's telling at the link | `refused_naming` (diff, `layer_link.hero`) asks again with **`-c ... -o`, not `-fsyntax-only`**. A full disk then would be told *"did not compile on this machine"* with the disk's words, including for R4's case of another target's member | read, unrun |

## 2. Routes nobody listed

- **Panel 260's own (g)**: the member is the cached unit, each object keyed
  on its own reach (`260-briefs/00-shared.md:595`, an unbuilt question there).
  It answers both of (b′)'s holes above, the 43-member cold rebuild and the
  unvouched omission. The ffi-pragmatist names *"a per-member reach, which does
  not exist"* without seeing that it is a recorded route.
- **Panel 260's (i)**, a link-driven closure that adds the members defining
  the missing names until nothing more is missing, *"never the whole archive"*
  (`:597`). The CE and the spec-warden refuse 266's (d) as the refused
  fallback. Panel 260's line 287-288 refuses only *"retries the link with the
  whole archive"*, and it lists its (i) as unbuilt, not refused. So (d) in its
  fixed-point form was never judged.
- **Telling the machine from the project by the runtime, not by where clang
  stopped.** Where the runtime's key is a release's, and that release's CI
  compiled every member for this target, a refusal is the machine's.
  Otherwise it is the project's. Unbuilt, and no seat weighed it.
- **(e1) with (h).** (e1) takes the cups asserts out of the member, so (h)'s
  measured counterexample goes. But
  `grep -c _Static_assert runtime/platform/*` shows **74 asserts in 22
  files**, some about system types (`hero_disk.c:1013`, `uid_t` unsigned;
  `sizeof(void *) == 8` in several). So (h) still misreads a machine fact
  stopped in the runtime's text.
- The historian's (i), a member graph declared and checked, was weighed by no
  seat that builds.

## 3. Claims asserted, not measured, and load-bearing

1. **ffi: "on both Linux legs the asserts are evaluated nowhere the project
   runs."** It rests on `ci.yml` installing no CUPS package. The GitHub runner
   image (not the `ubuntu:26.04` Docker image the seat pulled) may already
   carry `libcups2-dev`. Unread. Condition 1 of (e1) and its prediction rest
   on it.
2. **That the class has a trigger left after (e1).** The ffi-pragmatist
   enumerated Linux distributions only. **No seat enumerated the macOS SDK or
   the Windows SDK/MinGW versions.** The layer includes `<afunix.h>`
   (`hero_ipc.c:116`, *"Windows 10 1803 and later"*, its own comment at :79),
   `<Network/Network.h>` (`hero_tls.c:80`), `<uiautomation.h>` and
   `<documenttarget.h>`, and Swift imports `UniformTypeIdentifiers`,
   `CryptoKit`, `UserNotifications` and `WebKit`
   (`grep -hoE '#include <...>'`, `grep ^import`). Whether a supported SDK
   lacks one is unrun. It decides whether (b′) answers any real machine after
   (e1).
3. **(b′) on any platform but this Mac.** It is unrun on Linux (GNU ld with
   283 member-to-member references, ffi's `edges-linux.tsv`) and on Windows
   (`lld-link`, `link.exe`). CE's condition 4, the swap shape that may print
   42, is also unrun. A platform fact, so an inference
   (`.claude/rules/platforms.md`).
4. **The never-warm cost**, above. It is the issue's own reproduction (a
   `cups.h` holding `#error`) wherever (e1) has not landed, and it is the
   number question 3 needs.
5. **CE's condition 2** (told as the machine's, exit 2) and **condition 3**
   (an assertion on every leg, MSVC included) are unbuilt. (b′) as built
   prints `error[ffi_layer_unbuilt]` at exit 1 on the program's group, which is
   CE's own strongest objection. SKILL.md 3c says *"a route that does not build
   is not adopted"*.

## 4. Contradictions between seats, and which side is checkable

- **(e) beside (b′) means (e2) for CE, and the ffi-pragmatist vetoes (e2).**
  CE's `rt-e` (§ 8: `HERO_CUPS_AGREES`, `HERO_PRINTING_UNSUPPORTED`) is the
  ffi-pragmatist's (e2), vetoed as fail-open on the project's own bug. CE
  measured that it does not repair a broken `cups.h`; the ffi-pragmatist
  measured (e1) repairing it (Linux arm64, tree exit 2, (e1) exit 0). Both
  sides are checkable, and they agree on the facts. **Neither veto seat judged
  the other's route**: CE marks (e1) *"unrun here"*, and the ffi-pragmatist
  objected to (b) before (b′) existed. The sitting needs the ffi-pragmatist's
  word on (b′), its conditions 3 and 4 against `refused_naming`, and CE's
  word on (e1).
- **The definer.** The ffi-pragmatist's condition 4 asks for the definer
  from the objects' symbols (`nm`). CE's `refused_naming` still finds members
  by `c_words.used` and keeps `why_unbuilt` as its fallback, which names the
  wrong member for 147 of 223 names (recounted). Checkable with ffi's
  `probe-all.tsv` re-run under stage C.
- **(h).** The spec-warden's condition 2 and its § 6 Q4 offer (h)'s
  distinction as *"a robust edge"* for (b). CE and the ffi-pragmatist ran the
  issue's own shape and found clang stopping at `hero_printing.c:1869` and
  `:1870`, so under that edge the defect stays. The run side is checkable and
  it holds (§ 0).
- **The verdicts on the class.** The ffi-pragmatist adopts (e1) plus (c) for
  what remains: every layer program stops, told as the machine's. CE adopts
  (b′) and objects to (c) alone. What would settle it is § 3 item 2, a
  remaining trigger on a supported SDK, and nobody measured it.
- **(b′)'s own test plants a project bug** (`hero_time.c`, *conflicting
  types*) and the message says *"did not compile on this machine"*. Under
  condition 2 that becomes the machine's, at exit 2: a false cause for
  question 4's shape, the shape defect 2788 had. No route on the table tells
  the project's bug from the machine's.

## 5. Do (b′) and (e1) answer the six questions?

| Q | answered? |
|---|---|
| 1 | yes, run by the ffi-pragmatist: no packaged header trips the asserts (five of them); `libcups3-dev` is packaged nowhere it looked |
| 2 | yes for a refusal at compile time (CE, run). For a refusal at preprocessing the answer is "never warm", at a cost never admitted. The window between `-M` and `-c` was never probed |
| 3 | **no**: two seats' readings; see § 6 |
| 4 | partly: (e1) moves the cups half into the CI. For every other member, condition 3 is unbuilt and the message misnames the project's bug (§ 4) |
| 5 | no: (b′) does not cover Swift. The ffi-pragmatist ran a Swift refusal: *internal error*, true for a planted type error. Whether it is false for a machine's older SDK is unrun |
| 6 | yes, a false cause (both seats ran it). (b′) repairs it for a member refused now, and leaves the 147/223 fallback |

## 6. Question 3, read in panel 260

- The author's words (260, lines 23-26) refuse *"a fallback that compiles
  everything"* for **an undeclared library**. R5, **ratified 2026-11-26**
  (`:178`, `:539`), says *"a declared build pays R6 whole"*. So the grain at
  which the clock program "uses" the layer is its declaration. Panel 260's
  item 5 (`:324-325`) already put the grain of *"use"* to the author. The
  sitting should cite that answer, not re-derive it.
- Unread by every seat: panel 260's **line 322**, the compiler-engineer's own
  word there, *"a rule hiding it would be a fallback"*, said of an error
  inside a package. (b′) hides a member's refusal from every program whose
  link does not need it. That sentence is the nearest record of what
  "fallback" meant in that sitting.
- The **never-warm** cost (§ 1) is a declared program paying, on every build,
  for a member it does not use. That is the second clause of the author's
  sentence. It is unmeasured.
- (d) is not the whole-archive retry unless it adds the whole archive (§ 2).

## 7. What the sitting loses without the llm-ergonomist

- **The lane.** (b′) changes `ffi_layer_unbuilt`'s message and notes, and
  CE's condition 2 would move it from exit 1 (the program's) to exit 2 (the
  machine's). SKILL.md's soundness lane is for *"no surface, no diagnostic
  and no spec token"*, so this is the full panel's question. The synthesis
  must record which lane ran and what it gave up.
- **The one reader-facing measurement.** Would a model that sees *"did not
  compile on this machine"* at its `layer` group, exit 1, rewrite a correct
  program in vain (drop the group, drop the call)? CE's own strongest
  objection is that claim, and only the blind seat tests it.
- **The spec-warden's registered prediction**, `today` 4-5 of 5 right and
  `c0` at most 1 better, stays unscored. With it goes the only evidence
  either way for the zero-token recommendation.

## 8. The questions the sitting should have asked

1. After (e1), which supported machine still refuses a member? Enumerate the
   macOS and Windows SDK floors, and the GitHub runner image's packages.
2. Does (b′) still answer when the runtime's own member is wrong, as in
   defect 2788, without telling it as the machine's? And who is red, on which
   leg?
3. Does the omission survive a header changed between `-M` and `-c`, and a
   cause outside the key that lasts across both runs? Both probes are small,
   in CE's copy with its `heroes-c`.
4. Is panel 260's (g), the per-member cache, the vehicle (b′) needs?
5. What does the never-warm shape cost at a load under 10?
6. Each veto seat's verdict on the other's adopted route.
