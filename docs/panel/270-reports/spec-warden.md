# Panel 270, spec-warden's report

## The prediction for the blind reading, registered first

Registered 2026-12-09 23:15 CET (`date`, read at 23:15:06 just before this file
was written), after reading `00-shared.md`, my brief, `blind/variants/README.md`
(its key included), `blind/brief.md`, both tasks, task 1's three inputs, the two
variant files, and spec § 1 lines 20-62 at `52c9b9a06`. **No code of the
compiler was read before this section was written, and no measurement either.**

The share of readers who answer **as the task's key says**, per variant: a
point, then the range I would not be surprised by. Readers per variant are not
known to me, so a share of a small sample is read against the range.

| task | variant | right per the key | range | what I expect the wrong ones to do |
|---|---|---|---|---|
| 1 | A (A's output, no note) | **55 %** | 30-75 % | the commonest miss is `change: none` with a `tell` that says *the tool does not match the spec / report a bug / run `heroes add` or `heroes fetch`* and names no age; a minority edits line 30 to `use strings` following the error's own hint (`` `use geom`, which reads `geom.hero` beside this file ``) |
| 1 | B (the note naming 0.6.0 and 0.7.0) | **95 %** | 85-100 % | almost none: the note states the cause; a miss is a reader who also edits `heroes.toml`'s version down |
| 2 | A (spec unchanged) | **10 %** | 0-25 % | the modal answer is `ca-certificates` alone (the slim-image HTTPS idiom), then `none` (the spec names no program), then `git` (the spec's example shows a `git` source); `curl` appears only as a guess |
| 2 | B (route (a), `curl` and `git` named) | **60 %** | 40-80 % | the miss is `curl` with `--no-install-recommends` and no `ca-certificates`, copying the Dockerfile's own line style; `git` installed beside it is frequent (I expect about half), scored extra, not wrong |
| 2 | C (route (d), HTTPS in the tool) | **60 %** | 40-80 % | misses: `none` (reading *the system's TLS and its trusted roots* as already there), or `ca-certificates` plus `openssl`/`libssl3t64`, a line the build does not need; `git` about one in five |

The reasoning, in one line each, so the scoring can falsify the reason and not
only the number:

- **Task 1 A** turns on one inference the spec permits and does not state:
  *the spec says `use <json>/parse` is legal, this `heroes`'s parser refuses
  `<`, so this `heroes` predates the form*. The spec names no compiler version
  anywhere (`grep -n -i -E 'version|release|older|newer'` hits only the
  catalogue's `version` key and unrelated lines), so a reader must supply the
  word *older* from outside the text. A strong reader does; I expect about
  half to.
- **Task 1 B**: the tool's note says it. Near-ceiling.
- **Task 2 A**: the spec gives nothing about what `heroes add` runs, so the key
  (`curl` and `ca-certificates`) is reachable only by guessing the tool's
  implementation. This variant is the floor that measures what the spec's
  silence costs.
- **Task 2 B and C** are equal by my reading: each names the dependency the key
  needs, and each leaves one Debian fact unsaid (B: `curl` without recommends
  has no CA bundle, C6; C: slim has no CA bundle, C3), which a reader must know.
  **If B and C differ by more than 25 points, my model of what the sentence
  does is wrong**, and the spec should prefer whichever won.

Recorded predictions are not revised below this line; anything I learn later
goes underneath, dated.

## The measurements (2026-12-09, 23:15-23:25, my copy `p270-spec-warden` at `52c9b9a06`)

Compiler built there from the seed (`heroes 0.7.0`, `sources 6a6f271f7d98b0d9`);
load 2.80 at the start (`uptime`), nothing timed. Every count below is `./heroes
measure spec/heroes-spec.md` (vendored) and the same with `--refresh` (real,
`claude-opus-5`, one request each), run from the copy's root; after each
candidate the copy's spec was restored with `git checkout --
spec/heroes-spec.md` and `git status --porcelain` read empty.

**The ceiling, read by grep today**: design.md §1.6 line 257, **16384**
`claude-opus-5` tokens through `count_tokens`; my brief's number agrees.

| candidate | real | Δ real | vendored max | Δ vendored |
|---|---|---|---|---|
| spec at `52c9b9a06` | **14,553** | | 11,066 | |
| task 2 B: line 35 → `task2-B.txt` (route (a), `curl` and `git` named) | 14,587 | **+34** | 11,098 | +32 |
| task 2 C: line 35 → `task2-C.txt` (route (d), HTTPS in the tool, `git` kept) | 14,599 | **+46** | 11,101 | +35 |

- The pinned real count is stale on the tree: `./heroes measure` without
  `--refresh` exits 1, *the recorded count is for 1a478758226c55a1 and this
  file is 2d45068977ed8ddd*. The refresh reads **14,553** for digest
  `2d45068977ed8ddd`, so the shared brief's 14,553 holds for today's file; the
  pin in `tests/harness/suite_spec.hero` and `compiler/measure/pinned.hero`
  is owed a paste whatever this sitting rules (a question for the coordinator:
  whether the `spec` suite is red on `main` today, unrun by me).
- Headroom at `52c9b9a06`: 16,384 − 14,553 = **1,831**, before §4.19's FFI
  floor; the deduction is read below.
- **§4.19's FFI floor** is `FFI_FLOOR` = 60 (`tests/harness/suite_spec.hero`
  line 307), so the room is 16,384 − 14,553 − 60 = **1,771**. `DELTA_GATE` is
  50 (line 222).

Question 5's candidates, priced the same way (one request each, the copy
restored after each):

| candidate | real | Δ real | vendored max | Δ vendored |
|---|---|---|---|---|
| route (b), worded by me: line 35 → three lines (*`heroes add json` writes that entry, its `heroes` naming the oldest release / of `heroes` that checks the package, so an older one refuses it saying so; / a program that uses no package has no*) **and** `heroes = "0.7.0"` under `[dependencies.json]` in the example, since a field the spec names and never shows leaves its place to a guess | 14,606 | **+53** | 11,106 | +40 |
| route (c)'s optional clause: line 35 → *`heroes add json` writes that entry, at the newest version this `heroes` / checks; a program that uses no package has no* | 14,569 | **+16** | 11,078 | +12 |
| route (d) | none needed | **0** | | |

Five requests to `count_tokens` in all (base, B, C, (b), (c)); the copy's
`git status --porcelain` read empty after each restore.

**Three behaviours run on my copy's compiler (`heroes 0.7.0`)**, in folders under
its ignored `build/`, each removed afterwards:

- **A catalogue entry with a field 0.7.0 does not know** (`heroes = "0.8.0"`
  beside `version`, `sum`, `packages`): `heroes check main.hero` reads
  `error[catalogue_refused]: ... heroes.toml:4: `heroes` is not a key an entry
  has ...`, exit 1, the **whole** catalogue refused (*read all or nothing*,
  `compiler/module/catalogue.hero:15-19`) and **no word of the compiler's
  age**. The same catalogue without the line reads `error[package_unread]`
  (not placed), as it should.
- **An index `versions` line with a third column** (`1.4.2 sha256-... 0.7.0`):
  `heroes add json --index file://<abs>` reads `error[index_refused]: line 1
  of the index's `json/versions` is not `<version> <sum>``, exit 1, nothing
  written (`compiler/fetch/index_source.hero:97-104` takes everything after
  the first space as the sum).
- **A relative `file://` index with no `git` on the PATH** (`env -i
  PATH=/nonexistent heroes add json --index file://../idx`): `error[no_git]`,
  exit 2, nothing written, as `tests/golden/fetch/add-and-fetch-with-no-curl-or-git.case`
  pins it.

## Item 4: must the specification state it?

**What spec § 1 promises a reader, read whole (lines 26-59):** a bracketed
`use`, a catalogue naming each package by source, exact version and `sum` or
by `path`, `heroes add` writing an entry, `packages`. It names no transport,
no address and no compiler release, and `grep` finds no `curl`, `doctor` or
URL but the example's `git = "https://git.example.org/ana/yaml"`. That is a
promise about **which code a program compiles against**, and every route the
shared brief lists keeps it true. Each fact the sitting rules on is a fact
about the tool or the machine, and three things argue that it stays out of
the language's document:

1. **The spec's diff is the release rule's trigger.** `.claude/rules/records.md`
   § Release tags: while X is 0, *Y moves when `git diff vA vB --
   spec/heroes-spec.md` is not empty*. A sentence naming `curl` makes every
   later change of transport a minor release of the **language**, which did
   not change. Route (d) after variant B's sentence would be one.
2. **A tool sentence in the spec is a premise that expires silently, and
   CLAUDE.md § 12 makes it bite**: *spec beats compiler: the compiler has the
   bug*. Variant B says `git` is run *to read a `git` source*; measured above,
   a relative `file://` index needs `git` too at `52c9b9a06`. Adopted as
   written, B turns today's behaviour into a defect against the spec. Variant C
   says `git` runs *only* for a `git` source, which is true only if the sitting
   also adopts curl route (c), `file://` read by `heroes` itself.
3. **Principle 0 (CLAUDE.md § 2; design.md §1.6's payment rule):** the compiler
   does not need the sentence. And the thesis instrument does not measure it:
   `tests/thesis/` holds 10 visible tasks and **none** names `heroes add`,
   `heroes.toml`, a bracketed `use`, Docker, `apt-get` or `curl` (`grep -rl`,
   23:20; the one hit, `contexts/README.md:96`, is the instrument's own
   setup). So the only evidence it could rest on is blind task 2, a measured
   argument the panel may accept and has not yet read.

**§1.2's price of the silence, as an inference from measured parts:** a
round trip's median is 3,619 tokens (design.md §1.6 lines 391-394, measurement
052). The sentence is paid on **every** reading of the spec, and the round trip
is saved only on a task that provisions a machine. With my registered rates
(A 10 %, B and C 60 %, so a 0.5 cut in the rewrite rate), B pays for itself
only if at least 34 / (0.5 × 3,619) = **1.9 %** of the spec's readings are
provisioning tasks, and C only at **2.5 %**. Today's thesis mix holds 0 of 10.
And the silence is cheap where it fails: `heroes add` with no `curl` exits 2
with `error[no_curl]: ... install curl, or put it on the PATH`, and a `curl` with
no CA bundle surfaces as `error[unreachable]` followed by curl's own words
(`compiler/fetch/transport.hero:108-111`), so the cause is on screen at
each step. A message that names the package per platform (*Debian: `curl
ca-certificates`*) closes the second round trip for **0** spec tokens.

**Question by question:**

- **1 and 2 (`curl`, `git`)**: the tool's, not the language's. Owed to
  `heroes doctor` (asks both since defect 3164), to `no_curl`/`no_git`/the TLS
  failures' words, and to the install page; **never to spec § 1**. **Under
  curl route (d) with (j)** (HTTPS in `heroes` with roots it carries), the
  spec's present silence becomes literally true: the image needs nothing
  beyond what the shared brief's C1 already has. That is the only route under
  which 0 spec tokens and a right first try coincide.
- **3 (where the default index is, and the engine)**: the tool's. The spec names
  no address; 17 tracked files do (`git grep -l -F index.heroes-lang.org`: the
  compiler's `index_source.hero`, `address.hero`, `url_bytes.hero`, the seed, five
  goldens, one harness module, docs), and **none is the spec**. The engine,
  who holds a name, and refusing a re-publication touch no sentence: the
  consumer's `sum` already refuses other bytes. One spec-truth condition: **a
  withdrawn version stays fetchable at its pinned `sum`** (Cargo's yank: no
  longer chosen by `add`, still served to a catalogue that names it). Otherwise
  § 1's *names with its source, exact version and `sum`* stops being enough to
  build a program on a fresh machine, and the spec would owe that sentence.
  Two things the spec does not state today and need not: the catalogue's
  `index` line, which the reader's refusal of an unknown key already teaches
  (it names *the one `index` line*, run above), and the protocol's files.
- **5 (the oldest `heroes`)**: the tool's, and the catalogue must **not**
  carry it. See the verdicts.

**Is a catalogue field *a declared version* in CLAUDE.md § 2's sense?** The
rule's letter is *no form enters to keep an older program compiling*, and a
field naming the oldest compiler does the opposite: it lets an older compiler
refuse a newer package by name. Its listed instance, *no declared version*,
and the author's gloss, *I do not want to complicate the language for backward
compatibility I do not need now*, read on the field: it is compatibility
machinery for a period with no promise (the promise starts at `v1.0.0`). **I
read it as inside the rule's purpose and outside its letter. That reading is
the author's to give**, and route (b) falls without it on two measured grounds
and one ratified text:

- the catalogue reader refuses *a language version* and *every key an entry
  does not have* (`compiler/module/catalogue.hero:8-13`), as panel 235's
  § Four input classes says (`.claude/rules/cli-surface.md` lines 111-114), and
  design.md lines 988-993 say the catalogue holds what it holds *and nothing
  else*. Route (b) amends a ratified sitting's text;
- **measured above: the field makes `heroes 0.7.0` refuse the whole catalogue
  and name no age.** That is the outcome the field exists to prevent, and it
  falls on every released compiler, for every package that carries the field,
  including packages that need nothing newer;
- it costs +53 real, past `DELTA_GATE`, for a sentence the compiler does not
  need and the thesis does not measure.

## Question 7: the texts, read at `52c9b9a06`, and what each owes

The list is the shared brief's, **plus three it missed**, which I found by
`git grep -n -F` of the two retired ids across `docs/design.md`, `CLAUDE.md`,
`ROADMAP.md`, `.claude/`, `spec/`, `site/src`, `README.md`, `compiler/` and
`tests/harness` (23:21). *Every route* means each curl, git and index route the
shared brief lists.

| text | under every route | only under |
|---|---|---|
| spec § 1 (lines 26-59) | **nothing** | q5 (b): the sentence and the example's field (+53); B or C adopted as spec text (+34, +46): I object to both |
| design.md §1.11's rule (lines 491-495) | nothing: it binds what a **program** takes; `hero_tls` is the runtime's platform layer, not Rebel | |
| design.md line 578, `HTTP \| libcurl \| http` | **nothing**: the table's middle column is *a C library a program binds* (line 571), and Rebel's `http` dials over Rebel's `tls` (`rebel/library/0.1.0/files/http/internal/dialing.hero:18-20`), so the row is about programs and stays true. The shared brief lists it; I find nothing it owes | |
| design.md lines 603-612 | **a rewrite**: *the one exception that decision foresees is the package manager, written with Rebel ... M-rebel-packages-manager* is withdrawn (milestone page, decision 1). Panel 242's ruler stays, as the rule for any package the compiler would take | curl (d)/(j): plus *the compiler links the runtime's platform layer for its own transport*, which falsifies today's `runtime/runtime.c` `#if 0` from line 471 |
| design.md lines 985-987 | nothing (*placed by `heroes add` and `heroes fetch` — inside the same binary* holds) | curl (f), a helper built on demand, which CLAUDE.md § 10 refuses |
| design.md lines 988-993 (missed by the brief) | nothing | q5 (b): *and nothing else* |
| design.md lines 900-901, 933-937, **and line 3841's Part 6 row** (the last missed by the brief: *which is §3.2's question and M-standalone-compiler's and M-microcontroller-verdict's*) | **a dated word**: M-standalone-compiler retired into none on 2026-12-08 (decision 3, *the C toolchain stays the machine's*), so *may weigh* and a question it owns are a retired row's future | |
| `.claude/rules/cli-surface.md` lines 97-98 | **drop *written with Rebel*** | |
| `.claude/rules/records.md` § Milestone identifiers | **a dated note**: the exception's one id is retired into M-delivered-toolchain (2026-12-08); the id stays as named, ids being never renamed | |
| `.claude/rules/rebel.md` line 24 (missed by the brief) | nothing: it already carries the withdrawal of 2026-12-08 | |
| `site/src/html/docs/packages.html`, `.../it/docs/packages.html` | nothing from a ruling; line 38 (*the Heroes index on the web is not built yet*) moves when an index publishes Rebel, both editions together | index (b) with consumers reading `git`: lines 157-171 (the `list`/`versions` protocol); q5 (b): line 69's catalogue paragraph |
| `tests/harness/suite_fetch.hero` lines 5-7 | **a rewrite**: *written with Rebel (M-rebel-packages-manager)* is false | curl (d): *replaces the transport alone and passes these unchanged* is false for `add-and-fetch-with-no-curl-or-git.case`, since `no_curl` leaves panel 235's R19 interface |
| the messages naming `https://index.heroes-lang.org` (17 files) | nothing | question 3 changes the address |

## Registered after reading code, 23:22, before any blind result reached me

An addition, dated, the section above unrevised: **variant A's answers scored
against variant C's key** (`ca-certificates` alone) will be right in **40 %**
(20-60 %). That is my registered modal answer for A, and it measures what the
spec's silence costs under curl route (d) with no sentence at all.

## Verdicts

- **Whether 1 and 2 owe the spec a word: no. Object** to variant B and to
  variant C as spec text (provisional until the blind reading is scored).
  B is false at `52c9b9a06` (measured: a relative `file://` index needs `git`),
  and under § 12 it would turn the tree into a defect against the spec. Both
  tie the language's version to the transport (§ Release tags). Neither meets
  Principle 0: no compiler-need, and 0 of 10 thesis tasks.
- **Question 3: adopt any engine the other seats choose, on one condition**:
  the consumer's entry keeps the shape `version` + `sum` (+ `packages`), so
  spec § 1 moves 0 tokens. A pointer index whose consumers must run `git` fails
  that condition and moves § 1's example.
- **Question 5: refuse (b). Adopt (c) and (d) together, route (e), with no
  catalogue field and no spec sentence.** (c): the index records per version
  the oldest release that checks it, **in a file no released compiler asks
  for** (measured: a third column in `versions` makes 0.7.0's `add` refuse the
  package), and `heroes add` writes the newest this compiler checks. (d): a
  stop inside a placed tree, or at a form this release does not read, says
  *this is heroes X* and, where the record from (c) is placed beside the tree
  (never inside it, where the fingerprint check reads, unrun), the release
  that checks the package. Blind task 1's variant B note is that message, and
  I registered 95 % against 55 % for it.
  **A veto on (b) is not mine**, since its cost (+53) is far inside the
  ceiling. My objection is robustness by measurement: the field fails on
  exactly the compilers it was meant to help.
- **Question 7: adopt the table above.** Two of its rows correct the shared
  brief (line 578 owes nothing; three texts were missing).

**Conditions that would change my verdicts:**
1. Blind task 2 scores A ≤ 20 % and B or C ≥ 60 %, **and** a Part 11 task that
   provisions a machine enters `tests/thesis/` and shows the same gap. Then a
   sentence pays under §1.2, and it should be C's, once the sitting has made it
   true (route (c) for `file://`). Without the thesis task, the message naming
   the per-platform packages is the cheaper repair.
2. The author reads CLAUDE.md § 2 as permitting a declared compiler release
   **and** route (b) is reworded so that a released compiler does not refuse
   the catalogue (it cannot be for 0.7.0, measured). Then (b) is a priced
   option (+53) rather than a refusal.
3. Blind task 1 scores A ≥ 85 %: then the spec's silence on releases already
   leads readers to *your `heroes` is older*, and (d)'s message is a
   convenience rather than a need.

## The seat's block

- `verdict`: **object**, provisional on blind task 2's scoring, to B and to C as
  spec text. **Approve** a 0-token resolution: (c) + (d) for question 5, the
  machine's needs in `doctor` and the messages.
- `section`: design.md §1.6 (the payment rule, unconditional; ceiling 16384,
  grepped today), §1.2 (real cost), CLAUDE.md § 2 (Principle 0) and § 12 (spec
  beats compiler); `.claude/rules/records.md` § Release tags.
- `spec_token_delta`: measured on `claude-opus-5` from 14,553 at `52c9b9a06`:
  B 14,587 (+34), C 14,599 (+46), q5 (b) 14,606 (+53), q5 (c)'s clause 14,569
  (+16), (d) 0. The vendored maximum moves +32, +35, +40 and +12. Room 1,771
  after the FFI floor. **No candidate threatens the ceiling.**
- `removal`: none is needed for the resolution I approve, which adds nothing.
  For B or C: **nothing, and that is a problem**. No sentence of § 1 is
  redundant with them, and no prediction was registered as payment.
- `needed_for_self_hosting`: **no**, for every candidate.
- `argument`: The spec promises which code a program compiles against; every
  route keeps that true. `curl`, `git`, the index's address and the compiler's
  release are the tool's, and a tool sentence in the spec makes each transport
  change a language release and each lag a defect (§ 12; B is already false,
  measured). A catalogue field fails where it is meant to help: 0.7.0 refuses
  the whole catalogue and names no age (measured). The thesis suite holds no
  provisioning task, so §1.2 cannot be paid from it. The tool's messages
  carry the same facts for 0 spec tokens.
- `prediction`: **at M-delivered-toolchain's close, spec § 1 reads at most +20
  real tokens over 14,553 for everything this milestone delivers** (`./heroes
  measure spec/heroes-spec.md --refresh` at the closing commit, compared with
  this report's 14,553 and with spec § 1's diff over the milestone). It is
  falsified if the milestone lands a transport, index or release sentence in
  the spec costing more. A second, scored when the blind runner reports:
  my table above, each variant within its range.
- `condition`: the three conditions above.

## Asked of the coordinator

- The pin `SPEC_REAL_TOKENS` 14,553 carries digest `1a478758226c55a1`; today's
  file is `2d45068977ed8ddd` at the same count. Whether `spec` is red on
  `main` is unrun by me; the paste is the refresh output above.
- No Windows box was needed by this seat.
