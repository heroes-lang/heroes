# Panel 274, the completeness critic's first pass, over the briefs

Started 01:07 on 2026-12-21 (`date` read `Mon Dec 21 01:07:16 CET 2026`), in the worktree
`.claude/worktrees/panel-274` at `6ba5b3d4f` (`git log --oneline -1`), `git status --short` printing only
`?? docs/panel/274-briefs/` before this folder was made. Read-only on the briefs; no paid run, no API
request, no `claude -p`. Every finding below carries the command that settles it. Written as it goes, so a
stop leaves what it had. Kinds: **false** (the brief's value is wrong, the true one given), **unverifiable**
(no command here can settle it, said why), **missing route**, **missing input** (a seat lacks what the skill
says it must have), and **verified** where a load-bearing claim was checked and holds.

## Findings

### F1. Verified by a run: every `check`, `build`, `test` and `doc` re-hashes every byte of a placed tree, warm cache or not (00-shared § 5's row *read and not run*; README-coordinator item 2; compiler-engineer item 2)

The brief's row is TRUE, and it is now a measurement rather than a reading. In
`.claude/worktrees/274-critic-scratch/` (a plain folder, the coordinator's stage 3 copied in, `--version`
`sources 7054be7c6f54261f`): `heroes add json --index file://$PWD/idx -C app` from a copy of
`tests/golden/fetch/add-from-the-index.case/idx`, a `main.hero` that reads `<json>/parse`, `heroes build`
twice (exit 0, 0). Then:

- one byte appended to `logo.png`, a file of the placed tree no module reads: the next warm `heroes build`
  exits 1, `error[package_unread]: ... a file of it was changed, added or taken out since it was placed`;
- the file restored (build exit 0), then ONE BIT flipped with the size kept and the modification time put
  back by `touch -r` (`stat -f '%z %m'` printed `11 1797811828` for both): `heroes build` exits 1 again. So
  no size-or-time shortcut stands in front of the hash; every byte is read;
- with that tree, `heroes check`, `heroes test` and `heroes doc` each exit 1 with the same error;
  `heroes fmt` exits 0 (it reads no package). The committed golden
  `tests/golden/fetch/fixedbugs-2493-a-fetch-over-an-edited-placed-tree-is-refused-and-keeps-it.case`
  already shows `heroes check` refusing an edited tree.

The cost today, indicative and not a latency reading: a local index of Rebel 0.1.0 built in the scratch
folder (`find rebel/library/0.1.0/files -type f | wc -l` 2142, `du -sh` 54M; its sum computed by a script
whose algorithm reproduced the golden's `sha256-c5e93750...` first), `heroes add rebel` (`real 35.22 user
13.32 sys 12.12`), then `heroes check` of a two-line program reading `<rebel>/semver`, four runs
alternating with the same program whose catalogue names the same tree as a `path` entry (unverified, no
fingerprint): placed `user` 1.70, 1.70, 1.69, 1.78 s; path 0.66, 0.67, 0.69, 0.65 s; `real` within 0.11 s
of `user + sys` in every run; load average 5.9 to 7.3 on 8 cores (`uptime`), so the machine was NOT still
and the number is a price to plan by, never the compiler's speed. **The R7 recheck of a Rebel-sized tree
costs about 1.0 to 1.1 s of CPU on every `check` and every build today**, with the C SHA-256.

**Repair**: change the row from *read and not run* to *measured by the critic* with the above; delete the
conditional *"if a build reaches this function, which no command here ran"*; in README-coordinator item 2
and compiler-engineer item 2 drop *confirm first that a build reaches it, by a run* and say the seat starts
from this reading and measures the two-hash price on a still machine. Add the consequence the brief does
not draw: at 064's per-pass figures (40 s at `-O0`, 6.2 s at `-O2`, carried, not re-run) a two-hash `sum`
checked the same way would add tens of seconds to EVERY `heroes check` of a program using Rebel, not only
to `add`; so the question *may the recheck be cheaper than the `sum`* (compiler-engineer item 2's last
sentence) is the central one of Q5, and belongs in 00-shared § 3 as its own question (F5).

### F2. Verified by a run, and stronger than the key says: `heroes test` refuses a wrong `extern` width with no `test` block and no call reaching it; a build checks every declaration of every module it compiles, reached or not (README-coordinator K2a, *"Its premise is unrun"*; 00-shared § 1 line 4 and Q8 (a); ffi-pragmatist item 3)

Run in `.claude/worktrees/274-critic-scratch/k2a/` with the stage 3 copy, on this Mac (one platform; the
Windows `uLong` question stays the ffi-pragmatist's):

- `badbind.hero`, `extern "string.h"` declaring `function strlen(s: cstr lent) -> f64`, a wrapper and a
  `test` block calling it: `heroes check` exit 0; `heroes test` exit 1, *error[ffi_return_type]:
  strlen returns unsigned long in string.h, not f64*, the message then saying clang read the header;
- `notest.hero`, the same with no `test` block: `heroes test` exit 1, the same error;
- `unreached.hero`, the group with no function calling `strlen` at all, one unrelated `test`: exit 1;
- `bare.hero`, the group alone: exit 1;
- `b/main.hero` using `b/lib.hero`, which holds the bad group and a function `one()` that never calls
  `strlen`; `main` calls only `lib.one()`: `heroes build` exit 1, the same error at `b/lib.hero:2:5`.

So K2a's premise is TRUE (panel 237's R4 already says `test` is among the verbs that compile C, its lines
89-90), and *"with a call reaching each bound function"* is not what the tools need: what refuses is any
`build`, `run` or `test` whose program compiles the MODULE holding the group. **Repair**: K2a passes
`heroes test zmini.hero`, or a `build`/`run`/`test` of any program that `use`s `zmini`, before the
publish; it fails `check` alone. In 00-shared § 1 line 4, Q8 (a) and ffi-pragmatist item 3, replace
*"every function reached"* / *"a program reaching every `extern`"* by *"every module holding an `extern`
group compiled"*, and give the seats this reading so none re-derives it. Unrun and left as questions:
whether a PARAMETER of the wrong width is refused the same way unreached (only results were run here),
and whether a module of a package that no consumer `use`s is ever compiled by a consumer's build (it is
not, by construction, which is the gap a publish-time build closes).

### F3. Panel 270's prediction: its baseline is the WHOLE spec's pinned count, and the brief leaves the two readings more open than the record does; *"passes either reading"* reads backwards (00-shared § 5 last paragraph; spec-warden item 2; README item 3)

Measured: `git show <c>:compiler/measure/pinned.hero` for each commit that moved the pin read
`SPEC_REAL_TOKENS` 14553 taken `2026-12-08` at `548f8385d~1`, then 14641 (`548f8385d`, 2026-12-11),
14677 (`2a093e155`), 14769 (`c6021a1e7`), 14739 (`5d240d2d2`, 2026-12-12), every one an
**M-homed-issues** commit (`git log --since=2026-12-08 -- spec/heroes-spec.md`). So 14,553 is the
real count of the whole document as pinned on 2026-12-08, and panel 270's own table names the instrument
as *"`heroes measure spec/heroes-spec.md --refresh` at the closing commit"* (`grep -n 14,553
docs/panel/270-*.md`, line 418), a whole-document count; § 1 alone was never 14,553 tokens. The live
reading is therefore not *whole spec or § 1 alone* but *the whole document at the close, ≤ 14,573*
(already false today by 166, other milestones' sentences, before this sitting adds a token) or *the
milestone's own delta ≤ +20* (which shape A's +238 vendored lower bound breaks). **Repair**: give the
spec-warden this pin history as a measured fact and reword the question to those two readings; replace
*"shape A's +238 vendored passes either reading"* by *"exceeds +20 under either reading"*, since
*passes* reads as *satisfies*. The prediction is scored, never re-worded (the brief already says so).

### F4. Verified, all as written

Each run here at `6ba5b3d4f`; listed so the coordinator knows which framing facts need no repair:
spec lines 48, 54, 58 (`git grep -n 'sha256-' -- spec/heroes-spec.md`); `measure`'s 11,015 / 11,206 /
real 14,739 / headroom 1,645, and the variants' 11,252 / 11,444 and 11,204 / 11,407 (`measure` on
`build/p274-scratch/variants/spec-{today,A,C}.md`, whose sha256 match README-coordinator's), so +238
and +201 vendored; the variant digests in `llm-ergonomist.md` equal `variants/digests.txt`; sum lengths
71, 209, 145 (`awk` on `digests.txt`); `git grep -l 'sha256-'` 635, `compiler` 15,
`tests/golden/fetch` 211; 120 `fetch` cases; 17 `Command(` rows and their names; every `wc -l` of
00-shared § 5's row of files and `compiler/fetch/` 40 files 9,865 lines; Rebel's 149 + 91 and 247 + 72;
`runtime/platform/hero_crypto.c` 4,063; `hero_crypto.h` SHA384 at 128, 130, 133 and 26 exported
functions; `hero_compiler.h:80-89`; `runtime.c:405`; `sha256.c` 126; `HEROES_INDEX` at
`index_source.hero:49` (value on 50); `index_refused` at `listing_read.hero:35,45,56` and
`index_source.hero:93,102` (also 109, a version listed twice); the three hash passes at
`index_files.hero:68`, `staging.hero:139`, `placing.hero:49`; `verbs.hero:43` `-O0`;
`grep -c -E 'clang|probe' compiler/cli/check.hero` 0; panel 237's R4 at lines 89-94 and 4.2 times;
panel 235's *"trusts on first use"* (line 628), R19's *"fixed tree"* (791), R20's *"no signing at first"*
(801), C5 (685), `count_tokens` at 876, 27 requests / 0.40 USD (225-226); panel 270's 4c and 2b quotes
(lines 454 and 445-446), the shared brief's engines at 295-299, `grep -n -i engine` lines 18 and 94;
`M-package-index.md`'s *Decided 2026-11-17* (38-46) and the variant of 2026-11-23 (54); the eleven Rebel
packages all folders; `.claude/rules/rebel.md` (the sentence spans 18-19); `cli-surface.md` § Four input
classes (100-126); the `HOME` grep's two lines; 3237's body (1a 2a 3a 4a 5c, the *"does not take them
from Rebel"* sentence, the 5c reason, the PP-26-4956 quote), read with `gh issue view 3237`; 3224's
comment 7894709817 and 974's comment 7637863359, read with `gh api .../issues/comments/<id>`;
acceptance item 9 (`M-delivered-toolchain.md:96`); panels 260 (lines 435, 522), 261 (626), 263 (523)
costs; `docs/panel/266-briefs/blind/runner/` holds `run.sh` and `tools/{make_sessions.sh,scan.py,
check_area.py,spent.py}` (and `after.py`, `second.py`, `try.py`, see F9); `claude --version`
`2.1.352`; both `random.seed` outputs; the arithmetic 28.4 and 186; the five briefs' sha256 prefixes;
the tree key `7054be7c6f54261f` (`provenance.tree_sources`) and the three compilers' `--version`; the
`.env` key present (`${#ANTHROPIC_API_KEY}` 108, length only).

### F5. Missing route (Q5, Q3): the every-build recheck is a question of its own, and Q5's routes are priced only on `add`

F1 makes the R7 recheck the hash every user pays on every `check`, `build`, `test` and `doc`, while 064
priced only `add` (`grep -n -i -E 'R7|every build|packages\.hero'` over 064 prints nothing). 00-shared
§ 3 has no question for it; compiler-engineer item 2's last sentence (*"whether the build's recheck may
keep a cheaper check than `add`'s"*) is the only trace. **What would have to be true for a route nobody
listed**: that the recheck's purpose (R7, `fingerprint.hero:16-18`, *"a tree inside the program is a
folder anything can edit"*) is to detect an edit after placement rather than to decide trust against an
index, which `add` and `fetch` already decided under both signatures. Then: **(f)** the build checks the
placed tree against a per-file listing written at placement, after the two strong hashes verified it
(the mechanism already exists for a `packages`-placed tree, `heroes.list`, `fingerprint.hero:20-29`),
keeping the C SHA-256 on the build path; **(g)** a size-and-time stamp written at placement: F1's probe
kept the size and the time and flipped one bit, which today's full hash refused and a stamp would let
through, so (g) is the conservative route with a measured hole. Each is a question, never a premise: whether (f) is still
*"the sum"* in R7's and R19's words is the sitting's. **Repair**: add a Q5' *"what the build's recheck
checks"* with (f), (g) and *"the full two-hash `sum`"*, and ask every Q5 route priced on BOTH paths
(`add` and every build). For route (c) on that path, name what panel 270's acceptance 3 already holds:
*"the frameworks loaded at first use, a launch costing no more than before they were linked"*
(`M-delivered-toolchain.md:77-80`); a system-library hash on the build path would load them on every
`check`.

### F6. Missing question (Q1): the publisher's half, how a version reaches the service, and whether it is a `heroes` verb

00-shared § 5 measures *"no verb publishes"* (verified, F4) and draws no consequence. Nothing in § 3 or
§ 4 asks how a package's author hands a version to the service: a `heroes` verb (CLAUDE.md § 10, *"Any
new capability is a `heroes` subcommand or flag"*; `.claude/rules/cli-surface.md`'s stopping rule), a
web upload, or a pointer request; nor where the publisher's credential lives (a token file under the
user's home is a new input the four-class rule must judge; the environment is an existing class). The
record already presumes such a verb: panel 235's R6, *"the verb that publishes or records a release
refuses a catalogue holding one"* (a `path` entry; `grep -n 'verb that' docs/panel/235-*.md`,
lines 631-632), and R20, *"the index applies C3's refusals at publish, so it never serves a
tree a consumer's fetch refuses"* (line 801). Neither is cited, and Q8 (a), *"the author's machine builds
... before it uploads"*, presupposes an uploading client. **Repair**: add Q1b (the client: verb, web,
pointer; its credential's home; R6's and R20's constraints), name it in the compiler-engineer's brief
(tool surface) and the spec-warden's (whether the spec names the verb, as it names `heroes add`).

### F7. Missing routes (Q7, Q3): the environment as the home of another index's key; a head compiled into each release

- **Q7 (d)** lists, for an index other than the default, *refused unsigned*, *told on stderr* or *a
  catalogue field (spec § 1 moves)*. The environment is one of the four input classes
  (`cli-surface.md:102-104`), and Go names another checksum database's key there (`GOSUMDB`, which the
  historian is already asked to read). That route moves neither spec § 1 nor the catalogue's
  *"and nothing else"*; it costs a machine-dependent trust the falsifier (`cli-surface.md:116-122`)
  must be read against. **Repair**: add it to Q7 (d), as a question.
- **Q3**'s homes (i) to (v) omit **(vi) a recent signed head compiled into each release of `heroes`**,
  which gives a client with no file a floor against a rollback past its release; it ages with the
  binary, which is *2b*'s objection, and that tension is already put for keys. **Repair**: add (vi).

### F8. Missing routes (Q6, § 7): SLH-DSA, the stateless hash-based signature; a rented cloud HSM or KMS

- 3237's *3a* chose LMS SHA-256/192 and ML-DSA-87 after PP-26-4956, and the brief rightly keeps it as the
  author's. But § 7's whole custody question exists because LMS is **stateful**; FIPS 205's SLH-DSA is
  hash-based and stateless. `grep -c -i -E 'slh|sphincs|205'` over 3237's body as saved
  (`build/p274-scratch/issue-3237.txt`) prints 0, and its quote of Table I names ML-DSA-87, LMS and XMSS.
  Whether PP-26-4956 or CNSA 2.0 admits SLH-DSA is a question for the historian; listed so the option set
  is complete and recorded, if the page refuses it, as refused by the profile, never adopted by a seat.
- **§ 7's custody routes** omit a rented cloud HSM or KMS (no device bought, the counter kept by the
  provider, a monthly cost and a provider trusted); the historian's brief asks *whether cloud key
  services or hardware modules sign LMS or ML-DSA*, but § 7 does not list the route. **Repair**: add both
  to § 4 Q6 and § 7 as routes to judge, and SLH-DSA to the historian's Q6/Q9 candidates.

### F9. The blind runner needs far more change than *"changed only in its inputs, its labels, its caps, CEILING, MARGIN, and the warden's report path"* (README-coordinator § The blind seat)

Read in `docs/panel/266-briefs/blind/runner/` (`wc -l`: `run.sh` 205, `tools/` 340 lines in 8 files):

- `tools/scan.py`'s `NAMES` are 266/267's (`panel 266`, `panel 267`, `decision 3066`, `decision 3072`,
  `defect 2865`, `defect 2575`, `M-rebel`, ...): a 274 scan with them reads `names=0` while a transcript
  could hold `panel 274`, `3237` or `Cloudflare`. It must carry 274's names and none the spec itself holds
  (`grep -c -F` in `spec/heroes-spec.md` read 0 for `Rebel`, `Cloudflare`, `LMS`, `ML-DSA`, `panel`,
  `heroes-lang`, `index.heroes-lang.org`, `design.md`, `ROADMAP`);
- `tools/check_area.py` accepts only sittings `266` and `267`, wants `brief-<sitting>.md`,
  `task-<sitting>.md`, `spec.md` and per-sitting inputs (`clock.hero`, `args.hero`), and sets
  `key['preflight'] = '266-0'`: arm V's folders hold `brief.md`, `spec-P.md`, `spec-Q.md` and no `task.md`,
  arm S-Y's `spec.md` is variant Y, so it must be rewritten per arm;
- `tools/make_sessions.sh` alternates two sittings over `k01`..`k10`; 274 needs 32 labels in the seeded
  order and four file sets;
- `run.sh` picks the cap by sitting from `key.txt`'s second field, runs panel 267's second stage
  (`tools/try.py`, `tools/second.py`, `CAP_SECOND`), refuses to start without `$AREA/tree/heroes`
  (`[ -x "$COMPILER" ]`), and greps two wardens, one with `grep -q -x -F` against panel 267's whole
  heading line including its clock (see F10).

**Repair**: list every changed line in the README, and have the adapted runner diffed against 266's by a
second reader before the free preflight. Expected spend is unchanged; this is a correctness repair.

### F10. The warden's heading and the runner's grep must be one string (spec-warden.md § 1; README-coordinator)

spec-warden.md says *"headed exactly `## The prediction for the blind reading, registered first`, with
the clock (`date`)"*. 266's runner checked panel 267's warden with `grep -q -x -F '## The prediction for
the blind reading, registered first (05:19, before any code, grep or measurement of this sitting was read
by this seat)'`, the clock inside the heading line. If the 274 warden puts the clock in the heading, an
`-x` grep for the bare heading refuses to start; if it puts it below, a copied grep does. **Repair**: the
brief says the heading line is exactly the bare string and the clock is the first line under it; the
runner greps that line with `-x -F`.

### F11. Under the runner's flags no session writes `report.md`, and the preflight cannot answer the model question (README-coordinator § The blind seat, *What the synthesis reads*, and its *question, unrun*)

- `grep -o 'report.md=[a-z]*' docs/panel/266-briefs/blind/runner/run.log | sort | uniq -c` prints
  `11 report.md=no`, every session that counted included; panel 266's reports say why
  (`docs/panel/266-reports/llm-ergonomist-1.md:14-15`: the session *"was offered `Read` alone ... as
  panels 262 and 264 found), so it could not write `report.md`"*). The briefs' last line (*"give the whole
  report as your final answer instead"*) carries it, but README's *"each `report.md`, copied to ..."*
  should read the final answer from `out/<label>/run.json` (`result`), and the report should say so.
- 266's preflight read `terminal_reason=api_error cost=0 models=none` (run.log line 6), so a refused
  key never reaches model selection; 266's first paid sessions read `models=claude-opus-5-5` under
  `2.1.326` (lines 4, 19). With `2.1.352` here, the first paid session is the first answer. **Repair**:
  the runner stops after `r01` unless `tools/after.py` prints `models=claude-opus-5-5` and `counts`, so
  at most one cap (0.80 USD) is spent learning it.

### F12. Arm V's order is fixed in all four sessions, a confound that costs nothing to remove

README-coordinator fixes *P is today* in all four V sessions and asks the synthesis to name the order
effect. Two sessions with P = today and two with P = the proposal (a second `key.txt` column) remove it
at no cost and keep the four sessions; the seeded draw can still choose which two. **Repair**:
counterbalance two and two.

### F13. What 10 against 10 can resolve, so the registered predictions and the synthesis read it rightly

Computed (`python3 -I`, a two-sided Fisher exact test written in the command): 10/10 against 5/10 reads
p = 0.033; 10/10 against 6/10, 0.087; 9/10 against 4/10, 0.057; 8/10 against 3/10, 0.070. So arms S-X
and S-Y resolve a gap of about five sessions on one key and nothing smaller. Not an error; **repair**:
one sentence in README § The blind seat and in spec-warden.md § 1 saying it, so a registered share and
its scoring are written at a resolution the arm has.

### F14. The seats' builds take minutes, which 00-shared § 8 does not say, and the skill's 600 s watchdog applies

`build/p274-scratch/stage2.log` and `stage3.log` read `real 214.66` (00:46:01 to 00:49:36) and
`real 258.28` (00:49:46 to 00:54:05), beside other work. A seat running stage 2 and stage 3 in one
foreground command passes 600 s (the watchdog the skill's step 3c names) at those times. **Repair**:
00-shared § 8 gives the two times, says *run each stage as its own command, or in the background*, and
drops nothing else; the skill's *"31 to 61 s to rebuild"* is a figure of 2026-09-24, not this tree's.

### F15. A framing fact cited from a git-ignored file no clone holds (00-shared § 3 Q1 and § 7)

`.claude/worktrees/m-dt-plan/plan.md` is ignored (`git check-ignore -v` names `.gitignore:43`), stands
in the main checkout only, and would read nowhere on the author's other machines. Its line 49 (3224's
row, *"its home is not decided"*) and its § 5 sentence on custody (line 142) are verified, but a
committed brief citing them carries a fact no later reader can open, the very finding of panel 140's
critic that made briefs files. **Repair**: quote the two sentences inline with their date, and cite the
issue (3224) for the home, whose body decides none (read with `gh issue view 3224`).

### F16. Two lists of the author's answers share their labels in one section (00-shared § 2)

3237's answers (*1a 2a 3a 4a 5c*) and decision 3218's (*1a 2b 3a 4c 5a 6b 7a*) stand in adjacent bullets,
and later lines cite *3a* (Q6, 3237's: the verifier in Heroes) and *2b* (Q7, 3218's: no carried roots)
bare; 3218's *3a* is `SSL_CERT_FILE`. **Repair**: write *3237's 3a*, *3218's 2b* and so on everywhere
outside the two bullets.

### F17. Q8's framing: a consumer's own build already refuses a wrong width on its platform, so Q8 is WHEN and WHERE, not WHETHER

Run here (`.claude/worktrees/274-critic-scratch/zapp`): a package `zb` from a `file://` index whose
module holds the bad `strlen` group and a function `one()`; a program that calls only `zb.one()`.
`heroes add zb` exit 0, `heroes check` exit 0, `heroes build` exit 1, `error[ffi_return_type]` at
`zapp/heroes.packages/zb@1.0.0-2446b22894ee763e/zb.hero:2:5`. 974's comment of 2026-12-11 shows the same
through a `path` entry. So on the platform that builds, robustness (rank 3) already holds: a wrong
result width never links; what a publish-time build moves is the moment (before the publish, not at a
consumer's first build after an `add` that exited 0) and, with several legs, the platforms. **Repair**:
say so in 00-shared Q8 as a measured reading, so seats weigh Q8's routes under ergonomics and the
publish's promise rather than under memory safety, and keep *whether a check that clang does not make
(spec § 13's `ptr` exemption) changes this* as the question.

### F18. False attribution: spec § 1 holds no *"and nothing else"* and never names the index (00-shared Q3 (ii); spec-warden item 3)

00-shared says the catalogue is what *"spec § 1 and `.claude/rules/cli-surface.md` § Four input
classes say holds the dependencies, their sources, versions and sums, and the index's address, *"and
nothing else"*"*. `grep -n -i 'nothing else' spec/heroes-spec.md` matches only lines 186, 351 and 482,
none about the catalogue; `grep -n -i -w index spec/heroes-spec.md` matches only array indexes (362,
367, 393). The spec names neither the package index nor the catalogue's `index` line; *"and nothing
else"* is `cli-surface.md:106`'s, citing spec § 1. **Repair**: attribute the phrase to the rule alone, and
tell the spec-warden that stating *"the index is signed"* (item 3) would bring the index into the spec
for the first time, which its price must include. The blind tasks also say *"published to the same
index"* / *"published to an index"*, a word the reader's spec never defines; harmless for the keys, worth
one line in the synthesis.

### F19. Unverifiable here, each said why

- **The author's 50 USD** (README § The budget): a relay of the coordinator's conversation, read
  nowhere in the tree or on GitHub; the synthesis should quote the author's own words with the clock.
- **Stage 1's 14.93 s** (README, last section): no log of it stands in `build/p274-scratch/` (`ls`);
  stages 2 and 3 do (F14).
- **064's numbers** (135.52 s, 15.06 s, 40 s and 6.2 s a pass, the C yardsticks): the record and 3237's
  comment of 2026-12-16 agree word for word (read both); the prototype is gone (064 line 3), so no
  command re-reads them. F1 re-measured the one number this sitting turns on that 064 lacked.
- **Whether `count_tokens` bills**: unread here; Anthropic's pricing page settles it without a request.
  Each `measure --refresh` makes **three** requests, two probes and the document
  (`compiler/cli/refresh.hero:185-236`), so README's *"3 to 5 `measure --refresh` requests"* is 9 to 15
  requests, as panel 235's *"27 `count_tokens` requests over nine runs"* was 3 a run; the 1.00 USD
  reserve still covers it at panel 235's reckoning (0.40 for 27).
- **The real token count of A and C**: an API request, the spec-warden's, as the brief says.

### F20. Missing inputs: pointers each seat should have and does not

- **compiler-engineer** (Q5 (b), Q6): the compiler already holds hashes written in Heroes,
  `compiler/cli/sha256.hero` (292 lines, used by `check --json` and by `module/placed.hero:130,135`'s key;
  its header records *"1,686, 1,692 and 1,695"* instructions a byte at `-O0`, defect 383, and the trick
  that keeps 32-bit words inside an `i64` because overflow aborts) and `compiler/mutate/sha1.hero`. They
  are the in-tree template and cost for route (b); SHA-384's 64-bit words do not fit the 32-in-64 trick,
  which is why Rebel carries `crypto/internal/word` (named in `rounds512.hero`'s header). Also
  `compiler/fetch/made_index.hero`, the test-only index maker (`git grep -l 'use fetch/made_index' -- compiler` names 3 modules): a signed index
  reaches it (item 6), and `module/placed_beside.hero:135`, a second tree hash on the build path where another tree of the same package stands beside the entry's (`packages.hero:131`, `placed_beside.said` asked before `problem_of`).
- **ffi-pragmatist** (Q5 (c)): `runtime/hero_crypto_pbkdf2.h` (107 lines) already binds HMAC-SHA-384
  through the system on every platform (*"the four every platform's library offers (CNG has no
  SHA-224)"*, its lines 65-70), so SHA-384 from the system is bound today and SHA3-384 is the open
  half; and the platform layer loads OpenSSL 3 at first use on Linux (`hero_crypto.h:41`), a floor
  route (c) would put under every build (F5).
- **spec-warden**: F3's pin history and F18's fact.

### F21. Two questions the routes raise that no brief asks

- **Q2, mutable objects on the host**: the signed head (a checkpoint) and each `versions` file change
  at every publish, while R3's *"a published version's bytes never change"* and 3224's comment
  (*"Publishing adds objects and never replaces the whole"*) describe the immutable files. Which objects
  are mutable, how a cache in front of the bucket is kept from serving an old head (a false rollback or
  a stale consistency failure), and what a client does with one, is a question for Q2 and Q3.
- **Q4, shape A's inner space and the strict `versions` line**: `index_source.hero:98-114` splits a
  `versions` line at its first space and judges the rest as one sum; under shape A the rest holds a
  space, so any field the service later adds to that line (R3: *"every file the service adds and its
  shape decided before the next release"*) can no longer be a space-separated third field. A question
  for the compiler-engineer and Q2.

### F22. Small corrections

- README item 1's paraphrase *"that `heroes` reads `HOME` only for git's configuration"* is wider than
  its grep: `compiler/cli/doctor_asks.hero:52` reads `USERPROFILE`, the Windows home, as a temporary
  folder for `doctor`. 00-shared's own sentence (the grep and its two lines) is exact.
- Proposal line 2 already asks *"the head's consistency with the last head they kept"*, so Q3's home (i)
  *nowhere* is a route against the proposal, not beside it; say so where Q3 lists it.
- `index_refused` also stands at `index_source.hero:109` (a version listed twice), beside 93 and 102.

### F23. False paraphrase handed to the historian: 064 did not say *"none does"* (historian.md, Q4 and Q5)

The historian's brief asks *"whether any system requires two hashes of different constructions both to
match, and why (064's survey said none does ...)"*. 064's sentence (`docs/measurements/064-*.md`, line
44) reads: *"SRI and npm check the strongest algorithm and any of its digests, pip any, Portage all it
supports (GLEP 74 any subset), apt all that both sides know; Nix, Cargo and Go hold one. None of them
makes a second hash mandatory for 5c's reason."* So 064 found two systems that check **every** hash
they know (Portage, apt), and denied only a mandatory second hash *for 5c's reason*. A historian told
*"none does"* is steered away from exactly the two precedents nearest the proposal. **Repair**: quote
064's sentence whole in place of the paraphrase.

### F24. Q1's route (c) stands against the author's choice of 2026-11-17 and is not marked so, as (d) is

00-shared § 2 quotes the choice: *"then the service that publishes (uploads, who holds a name, what a
withdrawn version does)"* (`M-package-index.md:44-45`, the sentence opening on 44). Route (c), *"no publishing step, the index
derived from a forge on the first request"*, has no service taking uploads. (d) is listed *"so the
refusal is visible"*; (c) is not. **Repair**: say beside (c) which words of 2026-11-17 it would have to
answer, as is done for (d) and for the unlisted route.

### F25. Missing route (Q1, where the program runs): compute beside the bucket

*"Where the program runs is open"* lists *a machine of the author's, a rented server, a CI runner on a
schedule*. **What would have to be true for another**: a service on the same provider account as the
bucket that runs a native Linux binary or a container, so the publishing program stands beside R2 with
no machine of the author's kept; whether the provider offers one that runs a Heroes binary, and at
what price, is a question, unread here. **Repair**: list it with the three, as a question.

### F26. The sweep can remove the blind area, and the readings in it, before the synthesis copies them

`.claude/hooks/sweep.py:44-48` removes a folder under `.claude/worktrees/` that is no worktree once
nothing in it changed for 6 hours, no process names it, it holds no `.git` at its top, and *"no tracked
file names it (`git grep -F <name>` over every local branch's head, `origin/main` and the main
checkout's tracked files)"*. The briefs that name `274-llm-ergonomist` are untracked in
`.claude/worktrees/panel-274` (`git status --short` prints `?? docs/panel/274-briefs/`), and the area
holds every reading in `out/<label>/run.json` until the synthesis copies it. The skill's step 3c records
sittings of 135 to 947 minutes lost to rate limits and sleep; one such stall past 6 hours, after the
runner exits, meets every condition. **Repair**: the runner copies each session's `run.json` and final
answer into `docs/panel/274-reports/` as it lands, or the coordinator commits the briefs on branch
`panel-274` before the runner starts (a local branch's head then names the area). The seats' copies
are worktrees and fall under the first rule (clean, idle 6 hours, HEAD reachable from `main`): a copy
holding only `build/` output can go the same way.

### F27. Each seat's brief against the skill's step 2: verified, with F20's additions

- **compiler-engineer**: pointers into `compiler/` and `runtime/` with line counts (every count
  verified, F4), no `crates/`, the copy and the three-stage build named, a prediction asked; F14's times
  and F20's pointers missing.
- **llm-ergonomist**: `llm-ergonomist.md` and `blind/` hold only the spec copies' diff, the tasks and
  the method; `grep -n -i -E` for panel, milestone, `M-`, Rebel, Cloudflare, R2, GitHub, issue numbers,
  LMS, ML-DSA, NSA, signature, author, coordinator, sitting, Claude, `.claude`, `docs/`, `compiler/`
  matched only the task's date and the 120-word limit; `context` and `choice_points` asked as the skill
  words them; S and B folders hold one variant each, by README's table. F12 for V.
- **spec-warden**: the measured vendored counts before and after and the pinned real count, the paid
  real count named with its budget and the path rule (`pinned.hero:107-111` refuses every other path,
  verified); F3 and F18 missing.
- **ffi-pragmatist**: the C to write and compile on three platforms, the Windows box's own start, the
  probes of the systems' cryptography; F2's wording for item 3, F20's `hero_crypto_pbkdf2.h`.
- **historian**: candidates per question, each to verify, `verified`/`unverified`, the `search` field,
  prior-art lines from the page alone; F23's paraphrase, F8's SLH-DSA.
- **Every brief**: no credential printed, no paid run but the warden's, GitHub read-only, the bounded
  run rule, a copy per seat. The 50 USD bound adds to 50.00 (verified arithmetic, F4); the author's word
  itself is a relay (F19).

## Count, and the five that matter most

Closed at 01:30 on 2026-12-21 (`date` read `Mon Dec 21 01:29:59 CET 2026`).

| kind | findings | items |
|---|---|---|
| **false** | F2 (*every function reached*), F3 (*passes either reading*; the two readings), F9 (*changed only in ...*), F11 (*each `report.md`*), F18 (spec § 1's *"and nothing else"*), F22 (the `HOME` paraphrase), F23 (064's *"none does"*) | 7 |
| **unverifiable** | F19 (the 50 USD relay, stage 1's time, 064's numbers, whether `count_tokens` bills, the real counts), F15 (a citation no clone holds) | 6 |
| **missing route** | F5 (the build's recheck: (f), (g)), F6 (the publisher's half), F7 (the key in the environment; a head in each release), F8 (SLH-DSA; a rented HSM or KMS), F12 (V counterbalanced), F21 (mutable objects; shape A's inner space), F25 (compute beside the bucket) | 10 |
| **missing input** | F10 (heading against grep), F13 (what 10 against 10 resolves), F14 (build times, the watchdog), F16 (two label sets), F17 (the consumer's build already refuses), F20 (compiler-engineer, ffi-pragmatist, spec-warden), F24 ((c) against 2026-11-17), F26 (the sweep) | 10 |
| **verified** | F1 and F2 by runs, F4 (about sixty facts), F27 (each seat against the skill) | |

**The five that matter most**

1. **F1 with F5**: the every-build re-hash is real, measured: a one-bit edit with size and time kept is
   refused by the next warm `build`, `check`, `test` and `doc`, and today's recheck of Rebel 0.1.0 costs
   about 1.0 to 1.1 s of CPU per `check` (placed 1.69 to 1.78 s against 0.65 to 0.69 s as a `path`).
   A two-hash `sum` checked the same way puts 064's per-pass cost on every build, not only on `add`, and
   no question in 00-shared asks what the build's recheck should check. Add Q5' before any seat starts.
2. **F9, F10, F11, F26**: the blind runner needs a real port, not a relabel: `scan.py`'s `NAMES` are
   266/267's (a 274 leak would read `names=0`), `check_area.py`, `make_sessions.sh` and `run.sh` know
   two sittings and one file set, the warden's heading must match the grep byte for byte, no session
   writes `report.md` under these flags (11 of 11 at 266), the first paid session must prove the model,
   and the sweep may remove the area with the readings in it after a 6-hour stall.
3. **F6**: how a package's author hands a version to the service is asked nowhere; a `heroes` verb is
   CLAUDE.md § 10's default and panel 235's R6 already names *"the verb that publishes"*; its credential's
   home meets the four-class rule. A tool-surface question the full panel must rule.
4. **F2 with F17**: K2a's premise holds and more: `heroes test` and any `build` refuse a wrong width in
   every module they compile, reached or not, and a consumer's build of a fetched package refuses it on
   its own platform after an `add` that exits 0. So Q8 decides when and on which platforms a refusal
   lands, not whether a wrong binding runs; *"every function reached"* should go from the proposal and
   from the scoring key.
5. **F3 with F18 and F23**: three framings would mislead the seats that judge them: panel 270's 14,553
   is the whole spec's pin of 2026-12-08 (so the whole-document reading is already 166 over before this
   sitting, and the milestone-delta reading is what shape A breaks; *"passes"* reads backwards); spec
   § 1 never names the index and holds no *"and nothing else"*; and 064 found Portage and apt checking
   every hash they know, not *"none"*.

## Commands (the critic's own, every one read-only on the tree but the scratch folder and this file)

`date`; `git status --short`; `git log --oneline -1`; `./build/heroes-stage{,2,3}` and
`heroes-from-seed --version`; `python3 -I -c` of `provenance.tree_sources('.')`; `git grep -n|-l`
over `spec`, `compiler`, `runtime`, `rebel`, `seed`, `tests/golden/fetch`; `find ... | wc -l`; `wc -l`;
`sed -n` and `grep -n` over every file cited above; `./build/heroes-stage3 measure` on the spec and
the three variants; `shasum -a 256` of the variants and the five blind files; the two `random.seed`
lines and the arithmetic; `gh issue view` (3237, 974, 1080, 3320, 3223, 3224, 3225, 2460, 3227) and
`gh api repos/heroes-lang/heroes/issues/comments/{7894709817,7637863359}` (GETs); `git show
<commit>:compiler/measure/pinned.hero` for five commits; `uptime`; `pmset -g assertions`; `claude
--version`; the key's length from `.env` in a subshell. In `.claude/worktrees/274-critic-scratch/`
(a plain folder, the stage 3 binary copied in): `heroes add`, `build`, `check`, `test`, `doc`, `fmt`
on probe programs, a byte appended and a bit flipped under `touch -r`, a local index of Rebel 0.1.0
made by `tools/listing.py` (checked first against a golden's sum), four timed `check` pairs under
`/usr/bin/time -p`, the `extern` probes of F2 and F17. No `claude -p`, no API request, no commit, no
brief edited. The scratch folder is left for the coordinator to remove; it holds a copy of Rebel 0.1.0
(54M) and no credential.
