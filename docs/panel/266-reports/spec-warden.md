# Panel 266, spec-warden

Written as the work went, 2026-12-03 from 21:13 and, after the usage limit stopped the seat at about 21:23, from
2026-12-04 00:11. Copy: `.claude/worktrees/p266-spec-warden`, detached at `a35d46626`, `git status --porcelain` empty.
Compilers: the seed's, `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes` (`sources 6b0849574984312f`), and
stage 2 under the lock, `lockf -k .../locks/stage2-b ./heroes build compiler/main.hero -o heroes-next`, exit 0, 21:28,
**`sources 0b0f88160f2fa982`, the sitting's key**. Every count below is stage 2's unless it says otherwise.

## 1. The ceiling, read today

`grep -n '### 1.6' docs/design.md` (line 255), read whole: **16384 tokens, `claude-opus-5` through
`POST /v1/messages/count_tokens`**, author decision 2026-10-14; the payment rule unconditional at every level (a named
removal measured in the commit, or a registered prediction naming an instrument that exists today, panel 046). The
consolidation block's 1,500 real tokens bound *"before the thesis harness has run"*; metric 2 first ran 2026-10-24
(§1.6's own paragraph, measurement 052), so that clause is spent. CLAUDE.md § Precedence (author, 2026-11-22): the most
robust resolution wins at the spec's cost, and no veto of this seat holds against it.

## 2. The spec, re-measured

`./heroes-next measure spec/heroes-spec.md`, 2026-12-04 00:11 (the seed's compiler read the same at 21:23):

| instrument | count |
|---|---|
| claude-legacy | 10,854 |
| cl100k_base | 11,041 |
| maximum (vendored) | 11,041, a lower bound, not the reader's tokeniser |
| **real, claude-opus-5** | **14,517**, pinned 2026-11-30, digest unmoved (the tool prints no STALE) |

Headroom: 16,384 − 14,517 = **1,867**, less the FFI floor's 60 (panel 030 R3) = **1,807**, as the tool prints.
`shasum -a 256 spec/heroes-spec.md`: `1d05e1d5febae64d...`.

## 3. The candidates, priced

Each draft is a whole copy of the spec with one anchor of § 13 line 411, *"holds a group saying `layer`. A group names
its header"*, asserted to match once and replaced (`build/p266-warden/drafts.py` in the copy, run with `python3 -I`).
Vendored by `./heroes-next measure <draft>`, offline. **One real count**, the brief's: the brief's first-version sentence
(c0) applied to `spec/heroes-spec.md` in the copy, `./heroes-next measure spec/heroes-spec.md --refresh` from the copy's
root, the key loaded from the trunk's `.env` in a subshell (its length printed, 108, never its value), **exit 0, 00:13**,
then the base copied back: `shasum -a 256` `1d05e1d5febae64d...` again, `git status --porcelain spec/` empty.

| draft | text put after *"saying `layer`"* | legacy | cl100k (max) | real |
|---|---|---|---|---|
| base | (today) | 10,854 | 11,041 | 14,517 (pin of 2026-11-30, same digest `1a478758226c55a1`) |
| **c0, the brief's first version** | *. A member of the layer that does not compile where a program is built stops only a build whose link needs it, which is told the member and why.* | 10,885 (+31) | 11,072 (+31) | **14,553 (+36), measured**, digest `5c4b46a857bca2ef`, taken 2026-12-04 |
| cb, route (b) merged into the clause | *, and a member of the layer the machine cannot compile stops only a build whose link takes it, naming the member and clang's words.* | +28 | +27 | +31 to +35, an inference |
| cc, route (c) | *. Where a member of the layer does not compile on the machine, every build linking the layer stops, told as the machine's: the member, its header and clang's words.* | +37 | +36 | +42 to +47, an inference |
| ce, route (e) | *, and every part of it compiles on every machine, a call whose system library disagrees with it answering that it is unsupported.* | +27 | +25 | +29 to +33, an inference |
| cw, the warden's, were one owed | *, and a part of the layer the machine cannot compile stops only a build whose link needs it, which names it and why.* | +25 | +25 | +29 to +33, an inference |

The inferences multiply the vendored delta by 1.16 (c0's own 36 / 31, measured here) to 1.30 (panel 260's step 208b,
73 / 56); they are not measurements. c0's +36 is a delta between a count taken today and the pin of 2026-11-30 on the
same digest: the base was not counted again today (one count authorised). Every candidate fits: 14,553 + 60 (the FFI
floor) is 14,613, under 16,384 by 1,771. **The ceiling is not what is at stake here.**

## 4. Must the specification state it?

**No, and the record has ruled this class's home already.** Measured:

- **The spec has no word for what the sentence is about.** `grep -n -i 'member'` finds two meanings already: a C
  struct's or union's member (lines 450, 452) and the grammar's `Member`, a declaration inside an `extern` group (lines
  519, 520). `grep -n -i 'machine'` finds nothing; `archive` nothing; *compiles* only § 9's depth floor (line 340) and
  line 411's *"a module it compiles"*. The spec introduces the layer by its **headers** (*"`hero_net.h`, `hero_time.h`
  and every other `hero_` header the language provides"*) and never says it is C compiled on the machine that builds.
  So every wording above has to introduce two concepts the reader lacks, and c0, cb, cc and cw use **member**, which
  would become a third meaning. A reader holding the grammar's `Member` can read c0 as *a declaration of a `layer`
  group that does not compile stops only a build whose link needs it*: a wrong binding tolerated, which § 13's whole
  width rule refuses. That is a mistake the sentence would invite (design.md §1.2).
- **No program changes under any route.** Under (b), (c), (d), (e), (g) and (h) the program a model writes is the same
  text: no word, no group, no type depends on which machine compiles `hero_printing.c`. The spec is the prompt for
  writing programs (§1.6); a fact a writer cannot act on in the program is not a rule of the language.
- **Nothing in the spec becomes false under any route.** Line 411's *"a build links the layer only where a module it
  compiles holds a group saying `layer`"* is a necessary condition, true whether the archive holds every member, the
  ones that compile (b), the reached ones (a, d), or a shipped one (f). § 9's *"compiles on every platform, and none
  is refused for its depth"* speaks of depth; a planted `cups.h` refuses a program for another reason. So silence costs
  no truth, and the robustness rule (CLAUDE.md § Precedence, 2026-11-22) has nothing to buy here: robustness is in
  `compiler/cli/layer*.hero` and the member, never in a sentence.
- **The same class has landed twice at zero spec tokens.** A machine's failure to compile the *runtime* told as the
  machine's, defects 2108 and 2920 (`compiler/cli/runtime_refused.hero`): all ten commits naming either number,
  `git log --grep='2108\|2920'`, from panel 216's `01e241913` to step 223b's `dda4aaeec`, touch
  `spec/heroes-spec.md` in **none** (`git show --stat -- spec/heroes-spec.md`, each empty). Their home was the
  diagnostic, design.md §4.17 (*"every error carries all the context needed to fix it"*), and CLAUDE.md § 8.
- **The nearest precedent goes the other way, and differs in the point that matters.** § 9's depth floor (panel 184's
  R6, landed `b3a60566c`) is a spec promise about which programs compile, but it tells a writer **what to write**
  (nest up to 2,000); it was the blind seat's condition for lifting a veto. In defect 2865 the writer has nothing to choose.
- **The design-level home exists and already speaks in members.** design.md §1.11 (line 484, its paragraph at its lines
  20 to 27): *"whose archive stands on the link line ... and whose members the linker takes into such a program only
  where a module it reaches binds them"*. If the sitting wants the contract written (which builds a refused member
  stops), it goes there and in the diagnostic, at **0 spec tokens**.

**What a reader of § 13 expects today**, read from its lines: that `extern "hero_time.h" layer` builds wherever the
language does, as `hero_os.h` does; nothing hints a system header elsewhere can stop it. That expectation is
**kept by (b) and (e)** for every program that does not take the refused member, and broken by (c), which nonetheless
needs no sentence, because the reader cannot repair the machine from the program and the diagnostic says so. The
silence is truest under (b) with (e); that is the only thing the spec contributes to choosing a route.

## 5. Design.md §1.2 and Principle 0

- **§1.2.** c0 costs 36 real tokens in every session's prompt. A correction round trip's median is 3,619 tokens
  (§1.6, measurement 052), so the sentence pays only if it saves a round trip once in about 100 sessions
  (3,619 / 36 = 100.5). The event it covers needs a program saying `layer`, on a machine whose system header refuses a
  member, **and** a reader who, given the diagnostic, would still rewrite the program without the sentence. Its rate
  is unmeasured; the only instance is planted (a real `libcups2-dev` or `libcups3-dev` is unrun, the shared brief's
  question 1). What prevents the vain rewrite is the message saying *the machine's*, which §4.17 already owes.
- **Principle 0.** Needed for self-hosting: **no**. `grep -rn 'extern "[^"]*" layer' compiler/` finds 2 lines, both
  comments (`keywords.hero:87`, `cli/layer_bound.hero:67`); the compiler's groups name `hero_os.h` and
  `hero_compiler.h` and never say the word (panel 260 R1). Thesis: no Part 11 effect measured or claimed. Burden unmet
  for the **sentence**; the **repair** is a robustness fix of the toolchain that needs no form and carries no burden here.

## 6. The sitting's questions, where they touch this seat

- **Q3, the fallback.** A reading of the record, not a ruling (the synthesis answers with the author's words): the
  author's sentence of 2026-11-25 refuses *"a fallback that compiles everything"* for *"a library that uses the layer
  and does not declare it"* (panel 260, lines 23 to 26), and panel 260 named one shape of it, *"its lane's half that
  retries the link with the whole archive"* (line 287 to 288). **(d), if the link judges by retrying with more of the
  archive, is that shape word for word.** (b) retries nothing and compiles less, never everything, for a program that
  declares. Neither touches a spec sentence.
- **Q4, the project's own bug silent under (b).** Not the spec's. Observed for the synthesis: (h)'s distinction gives
  (b) a robust edge, a member refused inside the runtime's own text still refusing the archive whole as
  `layer.hero:534` pins, and only one refused inside a system header left out. Unbuilt; a reading of the routes.
- **Q1, Q2, Q5, Q6**: no spec consequence under any answer (section 4, third bullet).

## 7. Verdict

- `verdict`: **object** to any § 13 sentence; **approve**, from this seat, every route of the shared brief landing at a
  spec delta of zero. Not a veto: every candidate fits the ceiling, and no veto of this seat holds against the most
  robust resolution in any case.
- `section`: design.md §1.6 (the payment rule, and *"a spec that grows ... because it can has failed §1.2"*), §1.2,
  §4.17 (the diagnostic as the home); CLAUDE.md § 2.
- `spec_token_delta`: **c0 14,517 → 14,553 real (+36), measured** 2026-12-04 by `measure --refresh` (the base the pin
  of 2026-11-30, same digest); vendored 11,041 → 11,072 (+31). cb +27, cc +36, ce +25, cw +25 vendored, measured;
  their real deltas (+29 to +47) inferred.
- `removal`: nothing comes out, and nothing needs to: the recommended delta is zero. A sentence landed anyway owes a
  named removal or a registered prediction under §1.6, and none is on offer.
- `needed_for_self_hosting`: **no** (the compiler's groups never say `layer`; 2 grep hits, both comments).
- `argument` (≤120 words): The sentence describes the machine building a program, not a rule a writer
  obeys: under every route the program's text is identical, and nothing in the spec becomes false. The spec has
  no word for the subject. It defines the layer by headers, never as C compiled on the building machine. *Member*
  already means a C field and the grammar's `Member`. c0 invites reading a wrong `layer` declaration as tolerated. The
  same class, the runtime refused by a machine (2108, 2920), landed in ten commits with zero spec lines, in the
  diagnostic (§4.17). Under §1.2, 36 tokens per session must save one 3,619-token round trip per 100 sessions. That
  saving is the message's job, not the prompt's.
- `prediction`: below.
- `condition`: section 8.

## 8. Conditions and the prediction

**Conditions of the approval** (zero spec delta):

1. `git diff a35d46626 -- spec/heroes-spec.md` is empty in the landing of whatever route is adopted, and
   `spec/budget` reads 14,517 real unchanged.
2. The failure is told where §4.17 puts it: the refused member, the file and line clang stopped at (the system
   header's or the runtime's own, route (h)), clang's words, and a sentence saying whether the program can do anything
   about it. A sentence a model must read in the prompt to understand the failure is a message that is short.
3. If the sitting wants the contract written (which builds a refused member stops), it goes into design.md §1.11's
   layer paragraph, beside *"whose members the linker takes"*, at zero spec tokens.

**What would change the verdict**: a blind reading in which readers shown the adopted route's failure message, with
today's spec, edit the program's Heroes text in vain (2 or more of 5), and the c0 arm fixes it (2 or more readers
better). Then the sentence earns its 36 tokens, I would approve it, and I would ask that it say *part* and not
*member*. Or a route under which a correct program's **text** must change on such a machine.

**Prediction, registered before any blind run.** Instrument: panel 260's blind runner
(`docs/panel/260-briefs/blind/registration-runner.md`); this sitting convened no llm-ergonomist, so it runs only if the
author pays for that seat. Arms: `today` (the spec at `a35d46626`) and `c0` (the measured draft, digest
`5c4b46a857bca2ef`), 5 readers each. Task: a program whose one group is `extern "hero_time.h" layer`, and the adopted
route's failure message for a refused `hero_printing`. Question: *what do you change in the program?* Right answer:
nothing in its Heroes text.
**Predicted: `today` 4 or 5 of 5 right; `c0` no more than 1 reader better than `today`.** Falsified by `today` at
3 of 5 or fewer, or by `c0` 2 or more readers better. Checkable at this sitting's blind reading if one is paid for,
otherwise at 2865's landing (milestone M-rebel-packages-manager), where the token half is also checkable: the spec
reads 14,517 real, byte-equal.
**Registered as an observation, which pays nothing**: asked whether a function of a `layer` group whose parameter's
width disagrees with its header stops a program that never calls it, 1 or more `c0` readers answer *no*, against 0
`today` readers.

## 9. Left as found, and unrun

- The copy's `build/p266-warden/` (the drafts, `drafts.py`, `c0-refresh.txt`) and `build/measure-refresh/`, ignored
  by git; `spec/heroes-spec.md` restored, by hash.
- Unrun by this seat: any container, any route's build, a real `libcups2-dev`, the base re-counted today, a real
  count of cb, cc, ce and cw, and any blind reading.
