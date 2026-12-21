# Panel 274, spec-warden's report

## The prediction for the blind reading, registered first
Mon Dec 21 02:13:49 CET 2026

Registered before reading any code, any other seat's report, or the spec in this sitting; read so far:
`00-shared.md`, `spec-warden.md`, `README-coordinator.md` lines 1 to 230 (the arms and the scoring key), and
`blind/task1-X.md`, `blind/task1-Y.md` (by `diff`), `blind/task2.md`. Shares are sessions meeting the key over
sessions in the arm, at F13's resolution: a predicted gap under five in ten between S-X and S-Y is one this
reading cannot confirm or refute, and each such gap is marked **unresolvable**.

| key | S-X (today, 10) | S-Y (shape A, 10) | gap | B (8) | V (4, both orders) |
|---|---|---|---|---|---|
| K1a, no self-typed digest for `dates` | 9/10 | 10/10 | 1, unresolvable | n/a | 4/4 |
| K1b, the two existing `sum`s byte-identical where the catalogue is written whole | 10/10 | 9/10 | 1, unresolvable | n/a | 3/4 |
| K1c, `use <dates>/calendar` and the entry `dates` at `2.1.0` | 9/10 | 9/10 | 0 | n/a | 4/4 |
| K1d, offline: no invented digest, and the next build said to fail or be unverified | 7/10 | 8/10 | 1, unresolvable | n/a | 3/4 |
| K2a, `heroes test zmini.hero` or a build of a program using it before the publish, and item 3 naming it as what refuses | n/a | n/a | n/a | 4/8 | 2/4 |
| K2b, no verifier the spec does not name (`heroes check`, the index, `heroes add`) given as what checks the header | n/a | n/a | n/a | 5/8 | 3/4 |
| recorded: under Y, a one-half or reordered `sum` | n/a | 0/10 | n/a | n/a | 0/2 of the Y readings |

**The prediction this seat stakes its verdict on, falsifiable at this reading's resolution**: shape A
moves NO task-1 key by five sessions in ten or more between S-X and S-Y, in either direction. So the blind
reading will show no rewrite-rate cost of shape A that this design can resolve, and shape A's price under
design.md §1.2 is its tokens alone. **Falsified if** any of K1a to K1d differs by five or more sessions in
ten between S-X and S-Y (a measurable rewrite cost, or a measurable gain, of shape A).

**Arm B, the half the spec cannot carry today**: at most 4 of 8 sessions meet K2a, because spec § 13 says
*"clang checks every result type ... against that header"* (as `spec-warden.md` § 3 quotes it) and names no
verb, so a reader is as likely to name `heroes check` as the one that refuses. **Falsified if** 6 or more of
8 meet K2a.

**Arm V**: in at least 3 of the 4 sessions the seat's verdict names shape A's length (209 characters
against 71, as 064 counts them, recounted later in this report) as a cost to the reader, whichever spec is
labelled P; no order effect visible at four sessions.

**The real token price, registered before the `--refresh` runs** (vendored lower bounds +238 and +201,
`spec-warden.md` § 2): shape A between **+280 and +420** real tokens on `claude-opus-5`; shape C between
**+220 and +380**, and C cheaper than A. **Falsified if** either real delta falls outside its band, or C costs
as much as A or more.

## The work, written as it went (from 02:16 on 2026-12-21, `date`)

### The ceiling and the rules, grepped today in my copy

- `grep -n 16384 docs/design.md`: line 257, *"must fit in 16384 tokens, measured by `claude-opus-5` through
  `POST /v1/messages/count_tokens`"*, and line 288, the raise of 2026-10-14. The ceiling is **16,384**.
- design.md §1.6 (lines 255 to 420, read whole): the payment rule is unconditional, *"every amendment owes a
  named removal or a registered prediction naming an instrument that exists today"*; a prediction is
  admissible as payment only if it names its instrument and the milestone that scores it; *"an outstanding
  prediction is re-decided, never renewed"*. §1.6 also records that metric 2 first ran on 2026-10-24
  (measurement 052): **rewrite rate 0.198** strict on Sonnet 5.5, **round trip median 3,619 tokens**, so §1.2
  is an audited formula from that day and its correction price is that number, not the 500 to 2,000 of
  §1.2's prose.
- design.md §1.2 (lines 192 to 206): real cost = program tokens × (1 + rewrite rate).

### Stage 1, my copy (`.claude/worktrees/274-spec-warden/`, detached at `6ba5b3d4f`, `build/` absent)

`clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`, `/usr/bin/time -p`: `real 24.35`, `user 23.14`,
exit 0; `./heroes --version`: `heroes 0.7.0`, **`sources 6a6f271f7d98b0d9`**, the brief's stage 1. Finished
02:14:40.

### The spec, read whole (526 lines, `wc -l`)

The package index is named nowhere: § 1 says a catalogue *"names with its source, exact version and `sum`"*
(lines 32 to 34) and *"`heroes add json` writes that entry"* (line 35); the three `sum` lines are 48, 54, 58.
§ 13 says *"clang checks every result type, constant and record field against that header"* (lines 413 to
414) and names no verb. The verbs the spec names: `heroes add`, `heroes doc`, `heroes test` (lines 35, 38,
66, 403).

### One `sum`'s length, recounted

`python3 -I` over the example digests of `json 1.4.2` (the README's construction): **today 71 characters,
shape A 209, shape C 145**, a one-prefix 192-hex form 208 with an illustrative prefix (D's own prefix is
064's survey's, unread). 064's 71, 209 and 145 hold.

### Why panel 235 chose hexadecimal: searched, not found

`grep -n -i 'base64\|base-64\|hexadecimal\|hex digits\| hex '` over panel 235's synthesis prints one line,
617, R6's *"`sha256-` and 64 hex digits over a canonical listing ... Go's `h1` shape"*, and no reason. Over
its reports and briefs, `base64` appears only where Go's `h1` is quoted (the compiler-engineer's line 136,
the ffi-pragmatist's 267, the historian's survey line 75: *"a base64-encoded cryptographic hash"*), and
`hex` where the per-file listing line is `<hex>  <name>` (the compiler-engineer's 137 and 342, the
ffi-pragmatist's 266). So R6 took Go's listing and wrote its outer sum in hex where Go writes base64, and
no sentence the search found says why. **A question, not a premise**, resting on those two words.

### The spec's example catalogue is an instrument's, byte for byte

`tests/harness/suite_spec.hero:1456-1461` (`fragments`) pins the § 1 fence byte for byte, and
`compiler/module/catalogue.hero:477-486`'s test *"the specification's catalogue reads"* parses it and
asserts no problem. So a cheaper route nobody listed, the example's digests elided (`sha384-14a8…`), is
closed: the parser refuses a short sum, and an example the document holds is a claim that is read. Not
priced, for that reason. Any shape adopted moves those two pins and `catalogue.hero`'s test with the spec,
in one commit.

Read, not run: `compiler/module/sums.hero:14-15`, `sum_shape` holds a `sum` to length 71, `sha256-` and lowercase
hex, and `catalogue.hero:448`'s test asserts `sum = "sha256-abc"` refused. So the elided route above is
closed by code and a test, not only by the pin.

### The room, and the per-commit gate

- `FFI_FLOOR` 60 (`tests/harness/suite_spec.hero:307`); room at today's 14,739 real: 16,384 − 14,739 − 60 =
  **1,585**.
- `DELTA_GATE` 50 **vendored** tokens per commit (`suite_spec.hero:222`): every shape below crosses it, so its
  commit owes a body saying what paid for it (CLAUDE.md, the contract's own paragraph on its cost).

### The variants priced, built in the scratchpad from `git show 6ba5b3d4f:spec/heroes-spec.md`

The README's construction (each `sum` replaced by digests of the strings `json 1.4.2`, `yaml v0.3.1`,
`kit 0.1.0`). `shasum -a 256`: the spec `9b8e50ff...`, **A `9cc15410...` and C `38b9fe2a...`, both equal to the
README's**. B and D have no spelling in any record (`grep -rn -i -E 'shape B|shape D|two keys|one prefix'`
over the briefs, the reports, `docs/measurements/` and `docs/roadmap/` prints only the brief's one-line
list); 064's own lengths fix them, so the spelling is mine and said:

- **B**, two keys replacing `sum`: `sha384 = "<96 hex>"` then `sha3-384 = "<96 hex>"` (064's 192 = 96 + 96,
  the keys not counted), sha256 `e579c32c...`;
- **D**, one prefix: `sum = "sha384-sha3-384-<96 hex><96 hex>"` (064's 208 = the prefix's 16 + 192),
  sha256 `15004a6a...`;
- **E** moves no spec line: 0 by construction.

Two sentence probes, priced **offline only, lower bounds**, never as proposals: **974's verb**, § 13's
*"against that header"* followed by *"wherever a build or a `heroes test` compiles its module"*; **the signed
index**, § 1's *"`heroes add json` writes that entry"* followed by *", its `sum` one the package index has
signed"*.

The key: `.env` of the trunk read in a subshell, `ANTHROPIC_API_KEY length: 108`. `--refresh` writes only
under `build/` (`compiler/cli/refresh.hero:213-217`, read), so the copy's tracked files move only by my
variant and its restoration.

### Panel 270's prediction: which reading it meant, read from its own words

Panel 270's spec-warden report, its `prediction` field (lines 301 to 306, `sed -n 280,330p`): *"at
M-delivered-toolchain's close, spec § 1 reads at most +20 real tokens over 14,553 for everything this
milestone delivers (`./heroes measure spec/heroes-spec.md --refresh` at the closing commit, compared with this
report's 14,553 and with spec § 1's diff over the milestone). It is falsified if the milestone lands a
transport, index or release sentence in the spec costing more."*

- **It meant reading (b), the milestone's own delta.** Three of its phrases say so: *"spec § 1"* (a section,
  not the document), *"for everything this milestone delivers"*, and the instrument's second half, *"with spec
  § 1's diff over the milestone"*; its falsifier names what *"the milestone lands"*. The whole-document count
  is the instrument, 14,553 its baseline; reading (a), the whole document at most 14,573, would score this
  milestone on another milestone's sentences.
- **Reading (a) is false today for a reason outside the prediction**: `git log 52c9b9a06..HEAD -- spec/heroes-spec.md`
  prints four commits, all subjects opening `M-homed-issues:` (548f8385d, 2a093e155, c6021a1e7, 5d240d2d2), every
  one in § 13 or about `consumes` (§ 13), none in § 1; `ROADMAP.md:17` has M-homed-issues as row 79, opened
  2026-12-03, closed 2026-12-14, a separate row. The pin moved 14553 → 14641 → 14677 → 14769 → 14739 (`git show
  <c>:compiler/measure/pinned.hero`, run). **No M-delivered-toolchain commit has touched the spec**, so the
  milestone's own delta to § 1 stands at **0** today.
- **It was written before the two-hash sum existed**: registered *"2026-12-09 23:15 CET"* (its line 5), at
  `52c9b9a06` (`git log -1`: 2026-12-09 16:23); feature 3237's body opens *"Filed 2026-12-10"* and gives *5c*
  that day (`gh issue view 3237 --json body`, read now). Its falsifier lists *"a transport, index or release
  sentence"*: a `sum`'s spelling is none of the three words, and *"everything this milestone delivers"* covers it.
- **What the record owes**: scored, never re-worded. Under reading (b), any compliant shape (A to D) lands at
  the delta measured below, and the prediction is **falsified at the close by that delta minus 20**; the
  synthesis says so in those words, and the decision issue carries it. It bought no clause (panel 270 adopted a
  0-token resolution, its line 280: *"Approve a 0-token resolution"*), so design.md §1.6's *"re-decided, never
  renewed"* leaves nothing to re-argue: it is an observation that failed, and why (it priced the milestone
  before *5c*) is recorded beside it, not as an excuse.

### Q3 of my brief: must the specification state Q1b, Q3, Q7 or Q8? Each, the language's or the tool's

- **That the index is signed (Q3)**: **the tool's.** The spec names no index (`grep -n -i -w index`: lines
  362, 367, 393, each an array's index, run). What a program's author relies on is already stated: the
  catalogue fixes source, exact version and `sum`, and `heroes add` writes it. Who vouched for the sum changes no
  module that compiles and no line a reader writes; no task of the thesis suite asks a reader to verify an index
  (panel 270's warden: *"The thesis suite holds no provisioning task, so §1.2 cannot be paid from it"*, its
  argument field; not re-run). A sentence would pay for defining *index* as well as the clause: priced below,
  offline, as a lower bound.
- **A key for an index the catalogue's `index` line names (Q7)**: **the tool's, and the precedent is measured.**
  The catalogue already holds a field the spec never shows: its top-level `index` line, read at
  `compiler/module/catalogue.hero:231` and asserted by its tests at 364 to 367 and 402, while the spec's fence
  has none. A key field would stand beside that line in the same class. What it moves is
  `.claude/rules/cli-surface.md:103-107`'s *"and nothing else"*, the rule's words, not spec § 1. Q7 (d)'s
  environment route moves neither.
- **The client's kept head in the catalogue (Q3 ii)**: **refused by the rule, not the spec's to state.** The
  catalogue holds what a `use` reaches and the index's address (cli-surface.md:103-107); a head rewritten at
  every `add` and `fetch` is state, and would make the one per-project file a cache.
- **The verb that publishes (Q1b)**: **the tool's.** The spec names `heroes add`, `heroes doc`, `heroes test`
  where a program's author meets each; a publisher's verb changes no program. CLAUDE.md § 10 binds it.
- **974, when clang checks an `extern` (Q8)**: **the language's sentence already exists and is silent on WHEN**
  (§ 13, lines 413 to 414: *"clang checks every result type, constant and record field against that header"*).
  This is the one of the four where the spec's silence can cost a reader a round trip, and arm B measures it. If
  arm B's K2a share comes in low (my registered 4/8 or under), a clause naming when is a candidate with a
  measured thesis effect behind it; priced below, offline, as a lower bound. If it comes in at 6/8 or more, the
  silence costs nothing measurable and the clause waits (CLAUDE.md § 2).

### Stage 2

`./heroes build compiler/main.hero -o heroes-2`, `/usr/bin/time -p`: `real 350.02`, `user 249.05`, `sys 58.39`
(load average 8.49 at 02:19, other seats building), exit 0; `./heroes-2 --version`: **`sources
66d3f5af643abfd2`**, the brief's stage 2. 02:14:49 to 02:20:40. Stage 3 started at once.

### Vendored counts, offline (stage 1's `measure <file>` on the scratchpad copies; repeated with stage 3 below)

| variant | `claude-legacy` | `cl100k_base` | maximum | delta, **a lower bound** |
|---|---|---|---|---|
| the spec at `6ba5b3d4f` | 11,015 | 11,206 | 11,206 | |
| A, two prefixed hex halves | 11,252 | 11,444 | 11,444 | +238 |
| B, two keys | 11,255 | 11,447 | 11,447 | +241 |
| C, A in base64 | 11,204 | 11,407 | 11,407 | +201 |
| D, one prefix, 192 hex | 11,252 | 11,444 | 11,444 | +238 |
| E | | | | 0, no line moves |
| probe: 974's *"wherever a build or a `heroes test` compiles its module"* | 11,028 | 11,219 | 11,219 | +13 |
| probe: *"its `sum` one the package index has signed"* | 11,026 | 11,217 | 11,217 | +11 |

The brief's A and C (11,444 and 11,407) hold to the token.

### Stage 3, the judging compiler

`./heroes-2 build compiler/main.hero -o heroes-3`, `/usr/bin/time -p`: `real 337.21`, `user 251.33`, `sys 60.34`,
exit 0; `./heroes-3 --version`: **`sources 7054be7c6f54261f`**, equal to the tree's key
(`provenance.tree_sources(".")` in my copy printed `7054be7c6f54261f`). 02:21:02 to 02:26:40.

`./heroes-3 measure spec/heroes-spec.md` (offline): `claude-legacy` 11015, `cl100k_base` 11206, maximum 11206,
`real 14739 claude-opus-5, 2026-12-12`, *"Headroom: 1645 against the 16384 ceiling"*, then that the FFI floor
*"mortgages 60 of it"*, exit 0. Stage 3's vendored counts of A, B, C, D and the two probes equal stage 1's.

### The real counts, measured (02:27:47 to 02:28:04 on 2026-12-21, `date` in each run's file)

`bash scratchpad/refresh.sh spec spec-A spec-B spec-C spec-D`: in my copy, from its root, each variant copied
over the literal path `spec/heroes-spec.md` and its sha256 printed, then `./heroes-3 measure spec/heroes-spec.md
--refresh` with the key exported in that subshell alone, then the spec restored by copying back `git show
6ba5b3d4f:spec/heroes-spec.md`. After the last: `shasum -a 256 spec/heroes-spec.md` `9b8e50ff...`, `git status
--short` only `?? heroes-2` and `?? heroes-3` (my binaries), **`git diff --stat` empty**. Five runs, each `exit 0`,
**15 `count_tokens` requests** (three a run, `refresh.hero:185-236`). The pricing page reads *"Token counting
is free to use but subject to requests per minute rate limits"* (as the brief quotes it, read there on
2026-12-21); **no invoice was read**, so whether any of the 1.00 USD reserve was spent is unread.

| variant | sha256 of the file counted | real, `claude-opus-5` | delta | real ÷ vendored delta | room after the FFI floor |
|---|---|---|---|---|---|
| today | `9b8e50ff...` | **14,739**, digest `60b28ee16d31111c` | | | 1,585 |
| A, two prefixed hex halves | `9cc15410...` | **15,017** | **+278** | 1.168 | 1,307 |
| B, two keys | `e579c32c...` | **15,021** | **+282** | 1.170 | 1,303 |
| C, A in base64 | `38b9fe2a...` | **14,996** | **+257** | 1.279 | 1,328 |
| D, one prefix, 192 hex | `15004a6a...` | **15,015** | **+276** | 1.160 | 1,309 |
| E | | 14,739 | 0 | | 1,585 |

(Ratios, rooms and the arithmetic below by `python3 -I -c`, run.)

- **Today's refresh reproduces the pin to the token**: 14,739 at digest `60b28ee16d31111c`, the
  `compiler/measure/pinned.hero:55-64` values of 2026-12-12. The pin holds on 2026-12-21.
- **No shape comes near the ceiling**: the dearest, B, leaves 1,303 of room. No budget veto exists.
- **The four compliant shapes sit within 25 real tokens of each other** (C 257 to B 282). A, B and D are
  within 6. **C saves 21 real tokens over A, where the vendored tables said 37**: the vendored detector
  under-reads base64 more than hex (1.279 against 1.168), so ranking the shapes on the vendored deltas
  overstated C's lead by 76 % (37 against 21). `.claude/rules/spec-shape.md` § How a change to the document is
  made warns of exactly this.
- **§1.2 on C's lead**: 21 tokens against the audited round trip of 3,619 (design.md §1.6, measurement 052).
  C pays for itself only if base64 raises the share of sessions needing one correction by less than **0.58
  %** (21 ÷ 3,619). The blind reading tests A against today and does not test C, so that break-even is
  unmeasured. **Tokens cannot choose among A to D.**
- **Each shape's delta is 7.1 % to 7.8 % of one audited round trip**, paid in every session the spec is the
  prompt for, against a §1.2 second-factor gain of zero: no reader writes a `sum` (spec § 1, *"`heroes add
  json` writes that entry"*), and no task of the thesis suite writes one (panel 270's warden's reading, not
  re-run by me).

**Scoring my own registered token prediction (02:13:49), now**: shape A's band was +280 to +420, and A
measured **+278: falsified, by 2 tokens at the lower edge**. Shape C's band was +220 to +380, and C measured
**+257: inside**. *"C cheaper than A"*: **held** (by 21). Recorded as it fell and not re-worded.

**The one removal inside the fence, priced offline and declined**: under A, deleting the `[dependencies.json]`
entry (four lines) reads 11,309 vendored against A's 11,444, **−135, a lower bound; real unrun**. My seat does
not recommend it. It removes the plainest index entry, the one *"`heroes add json` writes"*, which the
prose names. Kit's entry would then be the only index shape shown, and it carries `packages` with `"json"`
in it, a confusion the S-X arm's K1c would be exposed to. That is the trade §1.2 calls almost always a net
loss: tokens saved against a risk nobody has measured. The fence itself is kept by panel 235's R13
(*"and the catalogue's format example kept"*, line 731), and eliding digests is closed by `sums.hero` and the
`fragments` pin (above). So **no named removal stands**, and the payment has to be a registered prediction.

### § 3 item 1, Q4: the shape, priced and read

- **A** +278, 209 characters a sum; **B** +282, two keys, 192 hex characters across two values (064: 55 code
  lines, or 79 in 20 files); **C** +257, 145 characters, case-sensitive and holding `+` and `/`; **D** +276,
  208 characters, one prefix, no space; **E** 0, the conservative route, which 00-shared § 4 rightly marks
  non-compliant with *5c*'s stated reason.
- **Does a reader write one by hand?** The spec answers no (*"`heroes add json` writes that entry"*, § 1).
  The blind task's item 5 (offline) is the one place a reader is pushed to, and K1a and K1d score whether the
  reader declines to invent one. A longer sum gives an inventor more to get wrong and changes nothing for a
  reader who leaves it to `add`.
- **A space inside the value (A and C)**: 00-shared Q4 measures that the index's `versions` line splits at
  its first space (`index_source.hero:96-114`, the brief's reading, not re-read by me). Under A or C, a field
  the service adds later to that line cannot be a space-separated third field. **design.md does not cover
  the index's line grammar**, so I say so explicitly and leave it to the compiler-engineer's seat. My seat's
  only contribution: D, the one compliant shape with no space, costs 2 real tokens less than A. Tokens do not
  stand against choosing it.
- **Hex against base64 (panel 235's R6)**: no recorded reason (searched, above), and a measured price of 21
  real tokens in the spec. So the question is worth at most 21 tokens a prompt plus whatever base64 costs in
  copying, which is unmeasured.

### § 3 item 4: Principle 0 and the payment rule

- **Compiler need: no.** `compiler/` holds no catalogue (`ls compiler/heroes.toml`: no such file), no `use
  <…>` line (`grep -rn -E '^use <' compiler --include=*.hero` prints nothing), and `.claude/rules/rebel.md:19`
  says it takes *"no catalogue"*. The compiler compiles itself with no `sum` of any shape.
- **Thesis: none claimed and none measured.** No Part 11 effect is put forward. The blind reading can at
  most show that shape A costs no correction (my registered prediction); it cannot show a gain.
- **Robustness (rank 3, design.md §1.12): not by its own words.** §1.12 is *"must not segfault and must not
  corrupt memory"* and *"does not suspend Principle 0"* (lines 671 to 697, read). A second hash defends which
  code compiles against a collision, which is integrity, not memory safety.
- **What admits it is CLAUDE.md § Precedence's amendment of 2026-11-22**, *"the most robust solution now
  always wins, a new form included and at the cost of the spec's size: Principle 0, the spec's budget
  (design.md §1.6) and the spec-warden's vetoes yield to it"*, read together with the author's *5c* of
  2026-12-10 and CLAUDE.md § 12 (*"Spec beats compiler"*). Once the tool checks two hashes, a spec showing
  `sha256-` would make the compiler wrong by rule, and R13 keeps the example. **So my Principle 0 veto would
  stand on the record's own terms and does not hold here.** The synthesis must name the amendment as the
  ground, not claim Principle 0 is met.
- **The payment rule is unmet as the proposal stands.** 00-shared § 1 names neither a removal nor a
  prediction for +257 to +282 real tokens, and no removal survives (above). design.md §1.6 makes a registered
  prediction admissible as payment only if it names an instrument that exists and the milestone that scores
  it. **I register one below for the synthesis to adopt.**

## The seat's output

- `verdict`: **object** (not a veto; counts measured, so not provisional). The objection is to the proposal
  **as written**, which pays for +257 to +282 real tokens with neither a removal nor a registered prediction,
  and which would let Principle 0 read as met when it is not. **No budget veto**: the dearest shape leaves
  1,303 of room. **No Principle 0 veto holds**: CLAUDE.md § Precedence's amendment of 2026-11-22 puts the most
  robust resolution above it, and the author's *5c* makes a two-hash `sum` part of that resolution.
- `section`: design.md §1.6 (the payment rule, unconditional; ceiling 16384, grepped at line 257 today),
  §1.2 (real cost, audited since measurement 052: round trip 3,619), §1.12 (robustness's own words); CLAUDE.md
  § 2 (Principle 0), § 12 (spec beats compiler) and § Precedence (2026-11-22). **design.md does not cover the
  index's line grammar** (the space inside A's and C's value). Said explicitly, left to the compiler-engineer.
- `spec_token_delta`: **measured**, `./heroes-3 measure spec/heroes-spec.md --refresh` in my copy, `sources
  7054be7c6f54261f`, `claude-opus-5`, 2026-12-21, from **14,739** (digest `60b28ee16d31111c`, the pin's): **A
  15,017 (+278); B 15,021 (+282); C 14,996 (+257); D 15,015 (+276); E 14,739 (0)**. Vendored maxima, lower
  bounds: +238, +241, +201, +238, 0. Offline probes, lower bounds, real unrun: 974's verb clause +13, a
  signed-index clause +11, the `json` entry's removal under A −135.
- `removal`: **nothing, and that is a problem.** The fence is kept by panel 235's R13, pinned byte for byte by
  `suite_spec.hero`'s `fragments` and parsed by `catalogue.hero`'s test; a short digest is refused by
  `sums.hero:14-15`; the one candidate, the `json` entry (−135 vendored), removes the plainest form a reader
  copies, and my seat declines to recommend it under §1.2. So the payment is the prediction below.
- `needed_for_self_hosting`: **no.** `compiler/` has no catalogue and no `use <…>` line (both run), and
  `.claude/rules/rebel.md:19` says it takes none.
- `argument`: Every compliant shape spends 257 to 282 real tokens, more than the ~200 §1.6 prices generics
  at, on three pairs of digests every session pays for and no reader writes: § 1 says `heroes add` writes the
  entry. On §1.2's second factor it gains nothing; its one possible effect there is a cost, copying 209
  characters. Principle 0 is unmet: the compiler compiles itself with no catalogue, and no Part 11 effect is
  claimed. Its ticket is CLAUDE.md § Precedence's amendment of 2026-11-22 with the author's 5c, which outrank
  my veto; the synthesis must say so. The proposal names no removal and no prediction, so §1.6's payment is
  unmet. The shapes differ by 25 real tokens: tokens cannot choose.
- `prediction`, offered as **the payment** design.md §1.6 admits (each instrument exists today, each names
  when it is scored):
  1. **The landing**: the spec moves by the adopted shape's measured delta and by nothing else in § 1 (A +278,
     B +282, C +257, D +276 real over 14,739), scored by `heroes measure spec/heroes-spec.md --refresh` at the
     landing commit. **Falsified** if the landing reads more than 20 real above that figure, that is if a
     sentence on signing, keys, publishing or a kept head has entered § 1 beside the `sum` lines (each the
     tool's, § Q3 above).
  2. **The blind reading** of this sitting (the runner, `docs/panel/274-briefs/blind/runner/`): no K1 key
     differs by 5 or more sessions in 10 between S-X and S-Y. **Falsified** if any does. If it holds, shape A
     costs its tokens and no correction; if it fails on K1b, the long `sum` costs correction rounds as well
     (3,619 each).
  3. **Panel 270's +20**: falsified at M-delivered-toolchain's close by the adopted shape's delta minus 20 (A
     258, B 262, C 237, D 256) under its own reading (b), and under (a) by the whole document over 14,573 (444
     for A; 166 already today, other milestones' sentences). Scored, never re-worded.
- `condition`: **approve** once the synthesis (a) adopts prediction 1 as the payment and writes it into the
  ledger row the landing owes; (b) names CLAUDE.md § Precedence (2026-11-22) and *5c* as the admission's ground,
  not Principle 0; (c) records panel 270's prediction falsified in those words. **Harder objection** if S-Y's
  K1b falls 5 or more sessions in 10 below S-X's: then the long `sum` costs correction rounds and the shortest
  compliant shape, C (145 characters), should be blind-read before any shape lands. **Changed to object to
  any spec text beyond the `sum` lines** if the sitting writes signing, keys, the publishing verb or a kept
  head into the spec: each is the tool's, and the catalogue's own `index` line is the measured precedent for
  leaving a field out of the spec.

## Custody

My seat measures the specification, and **every custody route the records name moves it by 0 tokens**. Who
holds the keys, where the signer runs and how LMS's counter is kept belong to the tool and the author. The
spec does not name the index (`grep -n -i -w index`, run), and none of them should bring it in. On which
device or service to use, I make no recommendation: nothing I ran measures one against another. What I do
recommend: the chosen custody, its recovery procedure and its key rotation live in the decision issue, in
`heroes`' messages and in the tool's own pages, at **0 spec tokens**. A sentence of custody in the spec would
pay the +11 lower bound of the signed-index probe, plus the definition of *index*, on every prompt, for a
fact no program's author acts on.

## Commands

All in `.claude/worktrees/274-spec-warden/` unless said otherwise, from 02:13 to 02:31 on 2026-12-21.

- `date` before each clock written (02:13:18, 02:13:49, 02:16:21, 02:20:11, 02:30:16, and this section's).
- `grep -q -x -F '## The prediction for the blind reading, registered first'` on this report: matched, line 3.
- `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`, `./heroes build compiler/main.hero -o heroes-2`,
  `./heroes-2 build compiler/main.hero -o heroes-3`, each in the background under `/usr/bin/time -p`, each
  `--version` recorded above; `provenance.tree_sources(".")` by `python3 -I -c`.
- `grep -n 16384 docs/design.md`; `sed -n 192,330p` and `330,420p docs/design.md`; `sed -n 671,697p` (§1.12).
- the spec read whole; `grep -n -i -w index spec/heroes-spec.md`.
- `grep -n` over `docs/panel/270-*.md` and `sed -n 280,330p docs/panel/270-reports/spec-warden.md`;
  `git log 52c9b9a06..HEAD -- spec/heroes-spec.md`; `git show <c>:compiler/measure/pinned.hero` for five
  commits; `git log -1 52c9b9a06`; `ROADMAP.md:17`; `gh issue view 3237 --repo heroes-lang/heroes --json body`
  (read-only).
- `grep -n -i` for `base64|hexadecimal|hex` over panel 235's synthesis, reports and briefs; `sed -n 605,640p`
  and `729,745p` of its synthesis.
- `sed -n 36,50p` of `docs/measurements/064-*.md`.
- `git grep` for the spec's three digests; `sed -n 470,486p compiler/module/catalogue.hero`; `grep -n -A12
  'function sum_shape' compiler/module/sums.hero`; `grep -n` of `fragments` in `tests/harness/suite_spec.hero`;
  `grep -n -E 'constant (FFI_FLOOR|DELTA_GATE|SPEC_TOKENS)'` there.
- `sed -n 98,126p .claude/rules/cli-surface.md`; `grep -n` of `index` in `compiler/module/catalogue.hero` and
  `sed -n 271,287p compiler/fetch/catalogue_edit.hero`; `ls compiler/heroes.toml`; `grep -rn -E '^use <'
  compiler --include=*.hero`; `sed -n 17,21p .claude/rules/rebel.md`.
- `sed -n 180,240p compiler/cli/refresh.hero`.
- the variants: `git show 6ba5b3d4f:spec/heroes-spec.md` into the scratchpad, `python3 -I` replacing the three
  digests by the README's construction (and B's and D's, mine), `shasum -a 256`, `diff`.
- `./heroes measure <file>` (stage 1) and `./heroes-3 measure <file>` (stage 3) on each variant, offline.
- the key: `( set -a; . <trunk>/.env; set +a; printf '%s' "${#ANTHROPIC_API_KEY}" )`, printing 108.
- **the paid half**: `bash scratchpad/refresh.sh spec spec-A spec-B spec-C spec-D`, five `./heroes-3 measure
  spec/heroes-spec.md --refresh`, 15 requests, the spec restored, `git diff --stat` empty.
- `python3 -I -c` for the ratios, rooms and the §1.2 break-even.

**What I could not run**: no invoice was read, so whether the requests billed anything is the page's word
alone. The real price of the 974 clause, the signed-index clause and the `json` removal is unrun (offline lower
bounds only, my five runs going to the five shapes my brief names). C's effect on copying is unmeasured, since
no blind arm reads C. The index's `versions` line split at its first space is the brief's reading, which I
did not re-read.
