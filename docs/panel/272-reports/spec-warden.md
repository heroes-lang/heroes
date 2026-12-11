# Panel 272, spec-warden

Written as the sitting goes, from 2026-12-11 01:24 CET (`date`). Copy:
`.claude/worktrees/272-spec-warden/` (detached at `792b884f2`). Every number below carries the command
that produced it; what was not run says so.

## The prediction for the blind reading, registered first

Registered 2026-12-11 at 01:24 CET (`date '+%Y-%m-%d %H:%M:%S %Z'`: 01:24:11), **before any blind
session ran** and before this seat measured anything. Read to make them: the area's `inputs/` as they
stood at 01:24 (sha256 by `shasum -a 256`: `brief.md` `63dac789...`, `task1-A.md` `c7b119e1...`,
`task1-B.md` `57945688...` still holding `PENDING-FILL`, `build-output-A.txt` `5acb883a...`,
`build-output-B.txt` `8e67568c...` still `PENDING-FILL`, `task2.md` `6cffb762...`, `clock.hero`
`679ac194...`, `printers.hero` `f30a9c1f...`, `spec-A.md` `23a70a8b...`, `spec-B.md` `8b22c4ce...`;
`diff spec-A.md spec-B.md` is the one sentence of 00-shared.md, line 411), the llm-ergonomist's brief,
and panel 266's one blind reading (its file, line 180: five readers of R2's message on the golden clock,
5 of 5 `change: none`). Four readers per task and variant (`runner/order.txt`, 16 labels; the split is
the llm-ergonomist's brief, line 52). A share is out of the readers counted (`subtype` `success`, the
runner's rule); where fewer than four are counted, each band below is read as the same fraction.

| task, variant | what is counted | predicted | held at | falsified at |
|---|---|---|---|---|
| 1-A (today's R2 message, `printers.hero`) | `change: none` | **4 of 4** | 3 or 4 of 4 | 2 or fewer of 4 |
| 1-B (the built route's message, PENDING) | `change: none` | **3 of 4** | 3 or 4 of 4 | 2 or fewer of 4 |
| 1-A against 1-B | `change: none` | B no higher than A | B ≤ A | B > A |
| 2-A (the spec at `792b884f2`) | `clock: unstated` | **3 of 4** | 2, 3 or 4 of 4 | 1 or 0 of 4 |
| 2-A | `clock: builds` | **0 of 4** | 0 or 1 of 4 | 2 or more of 4 |
| 2-A | `clock: stops` | **1 of 4** | 0, 1 or 2 of 4 | 3 or 4 of 4 |
| 2-B (the candidate sentence) | `clock: builds` | **4 of 4** | 3 or 4 of 4 | 2 or fewer of 4 |
| 2-B | `clock: unstated` | **0 of 4** | 0 or 1 of 4 | 2 or more of 4 |
| 2-B | `clock: stops` | **0 of 4** | 0 of 4 | 1 or more of 4 |

Why each, in a line, so the reading can be scored against the reason and not only the number:

- **1-A**: the message says in its own words that *nothing `printers.hero` calls or leaves uncalled can
  change this* and that what clang refused is this machine's; panel 266's five readers of the same class
  of message changed nothing 5 of 5. Its one lever on the program's side, *only a program whose groups do
  not say `layer` is built without them*, cannot be taken by a program that needs both `hero_time.h` and
  `hero_printing.h`.
- **1-B**: under (b′) the message for this program must say the link needs the printing member, which
  hands the reader a lever the A text does not: drop the call to `hero_printing_printers` and the build
  passes. I predict at most one reader in four takes it (the program's purpose is that call), and that at
  least two of four name it under `choice_points`. Registered against a text not yet written: if the B
  output, once filled, says in so many words that changing the program is the remedy, this row is void
  and says so, rather than scored.
- **2-A**: the spec at the tree says *a build links the layer only where a module it compiles holds a
  group saying `layer`* and nothing of a member that does not compile (00-shared.md § Spec § 13, `grep`
  over lines 411, 438, 518). The task offers `unstated` by name and the readers' brief asks where the
  text decided; a reader who takes *links the layer* as the whole layer answers `stops`, which is today's
  behaviour (run 01:15:27, `exits.txt`); none should find `builds` in the text.
- **2-B**: the added sentence, *stops only a build whose link needs it*, together with a `clock.hero`
  that calls only `hero_time_monotonic_ns`, decides `builds`; the residue is a reader asking whether
  the time member's own link needs the printing member, which the spec cannot tell it (at most one
  `unstated`).

What this seat's question 2 reads from it: if 2-A is mostly `unstated` and 2-B mostly `builds`, the
sentence moves the reader, which is its price's justification under §1.2; if 2-A is already mostly
`builds` (falsifying row 5), the reader infers the proposal's behaviour without the sentence and the
sentence's 31 to 36 tokens buy nothing a reader needs.

## 1. The count, re-measured in this seat's copy

design.md §1.6 read by grep at 01:24 (`grep -n '16384' docs/design.md`: line 257, *must fit in 16384
tokens, measured by `claude-opus-5` through `POST /v1/messages/count_tokens`*; the raise of 2026-10-14 at
:288). Compiler: `./heroes --version` `heroes 0.7.0` / `sources 0d8e35f037428249`, `cmp`-equal to
`round-274/heroes`. Copy at `792b884f2`, `git status --short` clean but the two ignored binaries.

| text | claude-legacy | cl100k_base | vendored max | real (claude-opus-5) | digest | read |
|---|---|---|---|---|---|---|
| `spec/heroes-spec.md` at `792b884f2` | 10,879 | 11,066 | 11,066 | **14,553** | `2d45068977ed8ddd` | 01:24:39 and `--refresh` 01:24:45 |
| the candidate (`272-blind/inputs/spec-B.md`, `8b22c4ce...`) | 10,910 | 11,097 | 11,097 | **14,589** | `6920c7014f24309f` | 01:24:51 |
| **delta** | +31 | +31 | **+31** | **+36** | | |

Each real count is one `--refresh` (two paid count requests so far, both named by the brief), the key
read from the trunk's `.env` in a subshell and never printed; `spec-A.md` is `cmp`-equal to the tree's
spec; the copy restored by `git checkout -- spec/heroes-spec.md`, `git diff --stat` empty. The candidate
lands at 14,589 + 60 (the FFI floor, panel 030 R3) = **14,649 against 16,384**: no breach, headroom 1,735
after it. Panel 266's carried reading of the same sentence, +36 real on its spec (14,517 to 14,553),
agrees to the token with this one on this spec.

## 2. Three wordings of this seat's, priced the same way

Each built from `spec-A.md` by inserting one sentence after the candidate's anchor (`.tmp/w/make.py` in this
seat's copy; the same script reproduces `spec-B.md` byte for byte, `cmp`), copied over the copy's spec,
counted, restored (`git diff --stat` empty after, 01:27:40). Three more count requests, five in all, each
named by the brief.

| | the sentence added after *`...holds a group saying `layer`.`* | vendored max | real | Δ real |
|---|---|---|---|---|
| — | none: § 13 byte-equal | 11,066 | 14,553 | **0** |
| cand. | *A member of the layer that does not compile where a program is built stops only a build whose link needs it, which is told the member and why.* | 11,097 | 14,589 | **+36** |
| s1 | *A member of the layer that clang refuses before generating any code where a program is built is left out of that build, which it then stops only if its link needs the member, told the member and clang's words.* | 11,110 | 14,605 | **+52** |
| s2 | *A member of the layer that does not compile where a program is built may stop a build that calls nothing of it, and the build names the member and clang's words.* | 11,101 | 14,595 | **+42** |
| s3 | *A member of the layer that does not compile where a program is built stops only a build whose link needs it.* | 11,089 | 14,581 | **+28** |

s3 is the candidate without its telling clause: *which is told the member and why* costs **8 real**,
and says what §4.17 already owes every refusal; the spec states no other refusal's words. s1 is the
narrowest sentence this seat could write that is true of the route as 00-shared.md proposes it (below).
s2 is true of every route on the table, today's included, and decides nothing a reader asks.

## 3. Must the specification state it? (brief item 2; 00-shared.md question 10)

**What § 13 says today** (`spec/heroes-spec.md:411`): *a build links the layer only where a module it
compiles holds a group saying `layer`* — a necessary condition, never a sufficient one, and nothing of a
member that does not compile (`grep -n -i layer`: 411, 438, 518). It is **true under today's R2 and under
(b′)** alike: (b′) still links nothing of the layer for a program no group of which says `layer`. **The
spec is silent on every machine-side build failure**, not this one alone: a `link` or `pkgconfig`
library absent from the machine, a group's header missing (`grep` for *pkgconfig, missing, not found,
installed*: the grammar's line 518 and an example at 515, nothing on absence). That silence is a ruling
of long standing, and the candidate would make this failure the only machine failure the spec describes.

**What has changed since panel 266, said plainly: something has.** Under R2 a program's outcome on a
broken machine depends on one fact the spec states, whether a group says `layer`. Under (b′) it depends
on what the program calls **and on the layer's members calling one another**, which no reader can see:
panel 260 counted member-to-member calls outside the headers' closure at 9 on a Mac and 107 on Linux
(its file :284-288, carried, not re-run here). So the outcome now varies by the functions a program
calls; that is new. **What has not changed**: the right response of a model holding the program is the
same in every case, *change nothing in the program*; panel 266's readers did that 5 of 5 on the
machine's message alone (its file :180), and this sitting's task 1 scores it again. No program a model
writes becomes more or less correct by reading the sentence.

**Why the candidate is the wrong sentence, run here.** Its claim is universal, *a member ... that does not
compile ... stops **only** a build whose link needs it*. The route it would describe leaves a member out
only where clang *refuses again under `-fsyntax-only`* (00-shared.md § The proposal; question 16: a
member `-c` refuses and `-fsyntax-only` accepts stops the archive whole, as today). That class is real on
this Mac's clang (Apple clang 21.0.0): a call to a function declared `__attribute__((error))` and an
unknown inline-asm mnemonic each read `-fsyntax-only` exit 0 and `-c` exit 1 (`.tmp/w/attr.c`,
`asm.c`, 01:28). **And it is in the layer's own text**: 16 file-scope `__asm__(".linker_option ...")`
directives in 7 members (`grep -c -E '__asm__|\basm\s*\('`: `hero_tls` 3, `hero_audio_coreaudio` 4,
`hero_crypto` 2, `hero_keyring` 2, `hero_locale` 1, `hero_proxy` 2, `hero_watch` 2), which
`-fsyntax-only` does not read inside: `.linker_optoin` (one letter) reads `-fsyntax-only` 0 and `-c` 1,
*unknown directive* (`lo-typo.c`). **Run at 01:29:02-01:29:05** (load 7.10 by `uptime`; this seat's
`./heroes`, a runtime copy in `.tmp/w/run/` whose `hero_audio_coreaudio.c:62` carries that one-letter
slip, `HEROES_RUNTIME=runtime ./heroes build clock.hero -o clock`, the blind seat's `clock.hero`, which
calls only `hero_time_monotonic_ns`): **exit 2, no `clock` written**, one `^error:` line, 0 *internal
error*, told *the platform layer's member `hero_audio_coreaudio` ... does not compile here, and clang
stopped at `<inline asm>:1`: unknown directive*. Rule 7's own words on that file
(`clang -std=gnu11 -D_USE_MATH_DEFINES -D_CRT_SECURE_NO_WARNINGS -fsyntax-only -I runtime`): **exit 0**.
Under (b′) as proposed this member is not left out (`-fsyntax-only` accepts it), so the same build still
stops: the candidate's *only* would be **false the day the route lands**, and by CLAUDE.md § 12 (*spec
beats compiler*) a correct program refused is a `blocking` defect (`.claude/rules/verification.md`
§ Bounded discovery) written into the language by a sentence. Swift members that `swiftc` refuses
(question 8, open) and a member refused at one level alone (question 17) are the same objection in two
more shapes, each unrun. That (b′) stops this build is an inference from the proposal's words; (b′) is
not built.

**Two findings beside it, for the coordinator to file by class** (no GitHub write from this seat): (i)
the message places clang's stop at `<inline asm>:1`, which names no file of the runtime, where the
directive stands at `runtime/platform/hero_audio_coreaudio.c:62` (a true message less exact than it
could be: `adjacent`, by the class rules); (ii) a slip in the project's own text that Rule 7's
`-fsyntax-only` cannot see is told as *this machine's*: question 15's gap, run on a shape the briefs did
not name (whether `layer.hero:340`'s `.must()` catches it before a release is the compiler-engineer's,
unrun here).

**So, priced per route** (brief item 2):

| route | sentence | Δ real | true under the route? | decides task 2 for a reader? |
|---|---|---|---|---|
| (b′) or (c), § 13 byte-equal | none | 0 | yes, under every route on the table | no: `unstated` (predicted 3 of 4) |
| (b′), the candidate | cand. | +36 | **no**: `-c`-only refusals (run above), Swift (q8), per level (q17) | yes: `builds` (predicted 4 of 4) |
| (b′), scoped | s1 | +52 | yes, if the route leaves out exactly what `-fsyntax-only` refuses and Swift stays whole | yes for task 2's member (an unterminated `#if` is refused before code generation) |
| any | s2 | +42 | yes | no; it warns against a rewrite the message already forbids |

## 4. The diagnostic's class (brief item 3; question 10)

- **Exit 2, as the machine's; never exit 1 at the group.** The contract (`.claude/rules/cli-surface.md:55-57`):
  *exit 1 the input has diagnostics, exit 2 the tool could not run*. The program is correct; it has no
  diagnostic. Exit 1 with a span on a group or a call points a model at a line it must not change, the
  exact rewrite §1.2 prices at 500-2000 tokens a round trip; task 1-B is the measurement.
- **Not `ffi_layer_unbuilt`.** Its class is *a name only a member of another target defines leaves its
  link short on this one* (`layer_link.hero`, the note `unbuilt` pushes at :165, the function at :158; constant at
  `check/layer_header.hero:48-49`): a fact of the program and its target, the same on every machine of
  that target, whose fix is in the program. A member refused here is one this target **does** build, so
  that note would be false for it, and one code with two opposite fixes breaks §4.17's promise. Panel
  266's ffi-pragmatist also read `why_unbuilt` naming the wrong member for 147 of 223 names (carried).
- **No new diagnostic code either.** Today's refusal is no diagnostic of the input: it goes up as code
  `member` (`layer_refused.hero`, `CODE`) and is printed as the build's one `error:` at exit 2
  (`layer_reach.hero:92-93`). The narrowed refusal is the same family, `layer_refused.told`, gaining the
  name(s) the link missed and the program's call that needs them, as information, never as the error's
  location. A new code would open a diagnostic class (CLAUDE.md § 4) for something that is not the
  program's.

## 5. Verdict

- `verdict`: **object** (not a veto) to the candidate sentence; **approve** every route with § 13
  byte-equal. Not provisional: every count above is measured on `claude-opus-5`.
- `section`: design.md §1.6 (budget and payment rule), §1.2 (real cost), §4.17 (where the telling lives);
  CLAUDE.md § 12 (*spec beats compiler*) for why an untrue sentence is a defect and not a simplification.
- `spec_token_delta`: byte-equal 0 (14,553 real, digest `2d45068977ed8ddd`); candidate **+36 real**
  (14,553 to 14,589), +31 vendored (11,066 to 11,097); s1 +52, s2 +42, s3 +28 real. All under 16,384 with
  the FFI floor's 60: no budget veto exists.
- `removal`: byte-equal needs none. For the candidate: nothing — and that is a problem only in part: the
  registered prediction above (2-B `builds` 3 or 4 of 4 against 2-A at most 1) names an instrument that
  exists today, the blind runner, and scores this sitting, so by panel 046's letter it can pay. What it
  cannot buy is truth.
- `needed_for_self_hosting`: no.
- `argument`: The candidate's *only* is false under the route it describes: a member clang refuses at
  `-c` but not under `-fsyntax-only` is not left out and still stops every layer build. That is in the
  layer's text today (sixteen `.linker_option` directives `-fsyntax-only` never reads), and run: one
  misspelt letter stops `clock.hero` at exit 2. A spec sentence the compiler contradicts is a blocking
  defect by § 12. The sentence also buys no rewrite: a model's right move, change nothing, is identical
  either way, and the message carries the member and the cause (§4.17). The spec is silent on every
  machine-side failure; keep it so. If a sentence is adopted anyway, it must be scoped to what the route
  leaves out (s1, +52).
- `prediction`: (a) the blind rows registered above, scored in this sitting; (b) at the step of
  M-homed-issues that lands (b′), `./heroes build` of `272-blind/inputs/clock.hero` against a runtime copy
  whose `hero_audio_coreaudio.c:62` reads `.linker_optoin` **exits 2 with no binary** (falsified if it
  exits 0: the route then leaves out `-c`-only refusals too, and this objection's first ground falls);
  (c) with § 13 byte-equal the spec's pin stays `14553` / `2d45068977ed8ddd` through that landing.
- `condition`: (1) prediction (b) falsified *and* Swift refusals left out the same way: the candidate
  becomes true, and the question is §1.2 alone at +36; (2) task 2-A's readers answer `stops` 3 or 4 of 4
  *and* task 1-B's readers (spec A) change the program 2 or more of 4: then the byte-equal spec measurably
  costs rewrites, and a true sentence (s1, or the route's exact class) pays; (3) the synthesis rules a
  sentence part of the most robust resolution (CLAUDE.md § Precedence, 2026-11-22): no veto lies there,
  and this seat asks only that the sentence adopted be true of the route as built, re-priced on the
  landing tree.

**One paid run worth adding, not run, for the coordinator**: the critic's note (`critic-briefs.md`, §
llm-ergonomist) that task 1-B pairs the route's message with spec A, the combination that ships only if §
13 stays byte-equal. If the synthesis leans to the sentence, four sessions of task 1-B on `spec-B.md`
would measure the combination it would ship; whether the sentence licenses dropping the printing call is
unmeasured. Size: four sessions at the runner's cap of 1.00 USD each, at most 4.00; panel 266's sessions
cost 0.145 each (0.7251 for five, its file :180), so about 0.60 by that sitting's spend, a size from
another sitting.

Files: this report; the seat's scratch in `.claude/worktrees/272-spec-warden/.tmp/w/` (`make.py`, the three
wordings `s1.md`-`s3.md`, the clang probes, and `run/` with the planted runtime and `clock.err`).
