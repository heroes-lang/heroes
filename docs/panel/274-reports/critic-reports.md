# Panel 274, the completeness critic's second pass, over the five reports

Written from 03:17 on 2026-12-21 (`date` read `Mon Dec 21 03:17:03 CET 2026`), after reading the six
briefs, the critic's first pass and its repairs, and the five reports whole. The critic gives no verdict.
Every command below ran read-only on the repository and on the seats' copies; every probe and build ran
in `.claude/worktrees/274-critic-scratch/` with the stage 3 compiler the first pass built there
(`./heroes --version`: `sources 7054be7c6f54261f`, the tree's key). No paid run, no API request, no
`claude -p` session, GitHub read as GETs, one web fetch (R2). The findings are ordered by what they can
change in the synthesis, most first.

## R1. Most of what the synthesis would adopt was never built, and the skill says a route that does not build is not adopted

**Missing.** `.claude/skills/panel/SKILL.md` step 3c: *"a seat with Bash builds the adopted route in its
own copy and runs the cases the sitting named, before the synthesis is written ... A route that does not
build is not adopted"*. What a seat built and ran in this sitting:

- route (a)'s SHA-384 and SHA3-384 in C, inside a prototype compiler, priced on `add` and on every
  `check` (compiler-engineer § 2), and as a runtime door through the seed's one clang line and a Heroes
  `extern` (ffi-pragmatist § 1b);
- LMS verification in Heroes, 8 of 8 against NIST's SP 800-208 vectors (compiler-engineer § 4);
- the strict `versions` line refusing a third field (compiler-engineer § 6);
- an LMS SHA-256/192 signer through `hash-sigs`' `192` branch, in C and as a Heroes program
  (ffi-pragmatist § 4, § 4b); a parameter-width probe set (§ 3a).

What no seat built: the **ML-DSA-87 verifier in Heroes** (3237's *3a*, the larger of the two, the
compiler-engineer's *"I did not write"*); the **two-hash Merkle tree**, its inclusion and consistency
proofs and its tiles; the **signed head** as a file and its parse; the **kept head** (Q3); **line 4's
publish-time build** as a synthetic consumer (ffi-pragmatist's condition (i) and the
compiler-engineer's 40 to 80 lines are both unwritten); the **publishing verb** (Q1b); and the
**fingerprint's definition under two hashes** (R4).

**Checked**: a reading of the five reports' commands sections and their *Not run* lists; no command.

**The synthesis owes**: two lists, *adopted and built* and *adopted and unbuilt*, the second marked as
owed to a lane with the cases named; ML-DSA-87's 450 to 650 lines written as an estimate, never as a
size; and, for each unbuilt part, either the case a lane runs before it lands or the reason the skill's
rule is waived, said once.

## R2. Custody: no recommended route meets the document 3237 cites, all three lean on HSS which nobody could read admitted, and no seat found a device that signs LMS

**Missing, a contradiction between seats with one side checkable, and a question nobody asked.**

1. **SP 800-208, read by the historian (A1, A2, A4, `verified`)**: LMS key and signature generation
   *"in hardware cryptographic modules that do not allow secret keying material to be exported"* (§ 1),
   validated *"only ... within hardware cryptographic modules"* at FIPS 140 Level 3, the leaf index
   stored before a signature leaves (§ 8.1); for HSS, both levels on modules and *"all of the bottom-level
   keys ... generated up front"* (§ 7). Against it: the **ffi-pragmatist** keeps the top LMS key on *"a
   machine never networked"* and the bottom tree's 64-byte state in a file on the author's Mac (§ 9.1
   calls a file *"not sufficient"*); the **compiler-engineer** puts the top tree in a module and the
   bottom trees *"with the signer of the heads"*, in no module. Only the historian's route (two modules,
   one ceremony) reads as SP 800-208's. 3237's *3a* names SP 800-208 by number.
2. **HSS**: all three recommend it. CNSA 2.0's refusal of HSS and XMSS^MT stands only in search snippets
   (historian A9). **Re-checked**: `curl -sS -L -A 'Mozilla/5.0'` of the May 2025 advisory the historian
   names (`https://media.defense.gov/2025/May/30/2003728741/-1/-1/0/CSA_CNSA_2.0_ALGORITHMS.PDF`), at
   about 03:12, read **403**, `text/html`, 483 bytes, as the historian's fetches did. The 403 is the
   host's to automated clients, not the record's: 3237's body says PP-26-4956 was *"read whole on
   2026-12-10"* (`gh issue view 3237 --json body`, as the first pass saved it in
   `.claude/worktrees/274-critic-scratch/i3237.md`, line 17), so the
   session or the person who read it can open it again and say whether it admits HSS.
3. **A device or service that signs LMS, any parameter set**: the ffi-pragmatist found PKCS#11 3.2's
   `CKM_HSS` in two headers and no token implementing it; AWS KMS and Google Cloud KMS name no LMS
   (historian A13, A14; ffi-pragmatist § 4); hardware vendors were not searched (historian § Search,
   *"Azure and the hardware vendors were not searched"*). So **whether any SP 800-208 custody route can be
   bought or rented today is unanswered**, and it decides whether *3a*'s LMS half can be kept as the
   standard asks.
4. **Two things no seat weighed.** The author's own reason for *both required* (3237's body: *"so that a
   stateful signer's mistake or a defect in the younger lattice scheme or its verifier leaves the other
   standing"*) means a leaf reused under a file-kept state forges no head while ML-DSA-87 stands: a
   custody short of SP 800-208 costs the LMS half's independence, not the index's integrity, and that is
   the trade to put to the author, not compliance alone. And **both the compiler-engineer and the
   ffi-pragmatist put both signing capabilities on one host** (*"ML-DSA-87 ... may live with the signer
   of the heads, beside the bottom LMS tree"*; the enclave key and the bottom LMS state both on the
   author's Mac): one compromised host then makes both signatures, so the independence *both required*
   buys against an algorithm's failure does not reach a host's. Whether the two keys sit on two hosts is
   the question the sitting did not ask.

**The synthesis owes**: the custody question put with these four facts; HSS written as conditional on
NSA's text, read by whoever holds PP-26-4956; *"a device that signs LMS SHA-256/192 at Level 3"* named as
the unanswered fact; and the two-host question beside the recommendation.

## R3. Every released compiler is cut off from the index the moment it serves a two-hash `sum`, and no seat asked

**Missing.** v0.7.0, the public release, already points at the index: `git show
v0.7.0:compiler/fetch/index_source.hero` holds `constant HEROES_INDEX: str` at line 49 and
`"https://index.heroes-lang.org"` at line 50. **Measured** with the tree's compiler, a `file://` copy of
the first pass's index with `json/versions` rewritten to shape A (`idxA/`, `appA/`): `heroes add json`
exits 1, *"error[index_refused]: line 1 of the index's `json/versions` is not `<version> <sum>`:
`1.4.2 sha384-528d... sha3-384-f0a0...`"*. Shapes B, C and D meet the same `sum_shape`
(`compiler/module/sums.hero:14-15`, length 71 and `sha256-`, the spec-warden's reading), an inference
for those three, unrun. So the day the domain serves any compliant shape, every v0.7.0 user's `add`
fails with a message that calls the line malformed and says nothing of a newer index. Before `1.0.0`
that is allowed if it is told (CLAUDE.md § 2, *"A change that refuses a `0.x` program is told"*);
whether v0.7.0's own binary prints the same words is unrun (no v0.7.0 binary built here).

**The synthesis owes**: the sentence that tells v0.7.0's users; an order (the custom domain connected
only after the signed head and the new `sum` land, or the releases between told too); and, as a
question, whether a file at an address the client reads first, naming the index's format so the next
change is told *"this index needs a newer heroes"*, is the *"declared version"* CLAUDE.md § 2 refuses
or a message it allows.

## R4. The fingerprint and the log's tree are undefined under two hashes, and R19 makes the first an interface

**Missing.** Today's algorithm is `compiler/module/fingerprint.hero:1-9` (each listing line a file's
SHA-256 in hex, two spaces, its name, sorted by bytes; the `sum` the SHA-256 of the listing) and panel
235's R19 holds it as *"the sum of a fixed tree"*. No seat wrote its two-hash form: what one listing line
holds (the compiler-engineer sketches `<sha256> <sha384> <sha3-384>  <name>` for Q5' (f)-bound only,
and (h) needs no SHA-256 column), whether both hashes cover the same listing bytes, the half order, and
what `heroes.list` of a tree placed by a `packages` line becomes (`fingerprint.hero:20-29`). Nor did any
seat define *"the log's tree is SHA-384 and SHA3-384, both checked"*: two parallel trees with two roots
both signed, or one tree whose node hashes are the pair, give different proofs, tiles and head bodies,
and C2SP's formats and RFC 9162's registry are SHA-256 alone (historian C1, T2; compiler-engineer § 8).

**Checked**: `sed -n 1,30p compiler/module/fingerprint.hero`; a reading of the reports.

**The synthesis owes**: both definitions, or the step that writes them named, before any golden moves;
the 52 distinct sums of `tests/golden/fetch` (compiler-engineer § 6) depend on the first.

## R5. Line 4 (974): a refusal on a leg is a gate or a record, and a gate refuses correct platform-specific packages

**Missing.** Three seats converge on Q8 (c) with (d), and the ffi-pragmatist's condition (ii) reads *"on
at least one LP64 and one LLP64 platform"*. No seat said whether a leg's refusal refuses the publish or is
recorded. As a gate it refuses every package correct on one data model with no portable spelling: the
ffi-pragmatist measured `uncompress`'s `@destLen` has none (§ 3b, `u64` refused under LLP64, `u32` under
LP64); a binding of an Apple framework never builds on Windows. Unpriced as well: CI minutes per publish,
how long a publish waits on the slowest leg, and clang on a stranger's header with no time or memory
bound (ffi-pragmatist § 3c: *"I found no bound on a clang job's time or memory"*).

**Checked**: a reading of the three reports; the ffi-pragmatist's measurements as written.

**The synthesis owes**: gate or record per leg; what a version declares when it targets some platforms;
and the cost, or that it is unmeasured.

## R6. Q5': (h) is recommended as more robust than (f)-bound against a threat nobody named

**Missing.** The compiler-engineer recommends (h), the full two-hash `sum` at every build, at +0.6 s
(SHA-256 dropped, arithmetic) to +1.83 s (kept, measured) a `check` of a Rebel program, as *"the only
route under which an edited placed tree compiles at exit 0 only by an edit that also defeats both strong
hashes"*. But under (h) a writer of the program's folder passes by also rewriting the catalogue's `sum`,
which sits in the same folder; under (f)-bound the same writer needs a SHA-256 second preimage of that
file, or edits the listing, whose strong sum is the catalogue's. The recheck's stated purpose
(`fingerprint.hero:16-18`, *"a folder anything can edit"*) is an edit after placement, which both catch.
What would have to be true for (h) to be the more robust: an attacker who writes the placed tree and not
`heroes.toml`, holding a SHA-256 collision one half of which the publisher put in the published tree.
Unrun, a question. The ffi-pragmatist prices (f) at today's 1.0 s.

**The synthesis owes**: the threat each route answers, named, and the robustness difference argued from
it before rank 3 is invoked over rank 5's *never slow the compiler down*; and whether (f)-bound, which
checks the listing against the catalogue's two-hash `sum` at every build, is *"the sum"* in R7's words.

## R7. The compiler-engineer's line band, read against the same method's last prediction in the same subsystem

**Missing, coordinator's point (3).** Panel 270's compiler-engineer predicted *"`git diff --numstat
52c9b9a06 <tag> -- compiler/fetch/` adds under 1,500 lines"* (its line 92 and its report's line 623).
**Measured** at lane dt-fetch's `958fb10da` (feature 3227, committed at 02:32 during this sitting): that
command reads **7,301 inserted**, of which **3,150** are the inflate copy (the author's *4c*) and 4,151
the rest; it can fall only if lines leave `compiler/fetch/` before the tag. The eight new transport
modules of 3227 (`byte_stream`, `fetch_pool`, `http_body`, `http_head`, `https_get`, `https_place`,
`tls_conn`, `loopback`) read **1,835** by the layout suite's `code_lines` (1,549 without the test-only
`loopback`; 998 lines with no comment), against the 527 lines of code panel 270's row gave its
prototype. The coordinator's *about 2,576* is not reproduced in either unit here, and `progress.md`
names no count. The new band, 1,150 to 1,850 `code_lines`, is built the same way: one measured piece (LMS,
157 in a prototype with no refusal texts) and estimates, ML-DSA-87's scaled by a ratio of plain LMS in
Heroes (132) to LMS with HSS in C (305), two different scopes.

**Commands**: `git diff --numstat 52c9b9a06 958fb10da -- compiler/fetch/` summed; the same over the
inflate paths; `code_lines` reproduced with `awk` from `tests/harness/suite_layout.hero:1286-1301` over
`git show 958fb10da:<file>`.

**The synthesis owes**: the band adopted only with that calibration said beside it, or widened; and panel
270's prediction recorded as falsified at a lane head, scored at the tag as written.

## R8. The blind reading sat at its ceiling, so nothing measured chooses among shapes A to D

**Missing.** Every S session met every key (S-X and S-Y 10/10 on K1a, K1c, K1d, 7/7 on K1b), because the
spec's *"`heroes add json` writes that entry"* leads every reader away from typing a `sum`; the staked
prediction *"held"* by a gap of 0 that the design could not have broken. The one measure of handling a
209-character `sum` is K1b's copying, 7/7 and 1/1. No arm read C or D. Tokens put the four compliant
shapes within 25 real tokens (spec-warden), and the compiler-engineer measured that shape A's space does
not weigh against it. So nothing measured in the sitting chooses among A, B, C and D.

**The synthesis owes**: the discriminator it uses named and marked unmeasured (for instance halves named
per algorithm, so a later change of one half is told, which A, B and C keep and D loses); and, for a
later sitting, the arm that would measure a reading cost: a task where a reader must read or compare a
`sum` (a catalogue's against a published one, a one-half `sum` in a review), sized at this run's S cost,
0.179 and 0.187 USD a session (`run.log`, as the llm-ergonomist summed it).

## R9. Two framing facts moved during the sitting

**Missing.**

1. **`.claude/rules/rebel.md` was amended on lane dt-fetch at `958fb10da`** (`git show 958fb10da --
   .claude/rules/rebel.md`): the inflate copy named as the one exception, and *"The sentence above, no
   copy of a Rebel function under another name, holds for every other function"*. That answers
   00-shared § 2's open question for SHA-384, SHA3-384, LMS and ML-DSA: written from the standards,
   never copied. On the lane, not on `main` (`git branch --contains 958fb10da` lists `dt-fetch` only).
2. **The compiler-engineer's § 8, *"the compiler has no door that hands a file's bytes to Heroes"*, and
   its condition (4)**: `runtime/hero_stream.h` at `6ba5b3d4f` declares `int64_t
   hero_stream_read(hero_stream *s, void *buffer, uint64_t count)` (`git show
   6ba5b3d4f:runtime/hero_stream.h`, line 190), bound at that commit by Rebel's `fs.hero` and `io.hero`,
   and on dt-fetch by the compiler's own `compiler/fetch/byte_stream.hero` as `hero_stream_read(s:
   Stream, @buffer: [u8] counted_by count lent, count: u64)`. The door exists; the 20 lines of C are not
   needed once 3227 merges.

**The synthesis owes**: 00-shared § 2's question answered by the lane's amendment, said as awaiting the
round's gate; condition (4) read as met by `byte_stream.hero`.

## R10. design.md Part 7 item 10 states a fact the ffi-pragmatist's probe contradicts, and nobody owns the filing

**Missing.** `docs/design.md:4253`: *"a parameter has a spelling every leg shares"*. The
ffi-pragmatist's cross-target probe (§ 3b, p10 and p11) finds an `@` parameter pointing at `unsigned
long` with none: `@destLen: u64` refused under the three Windows targets, `@destLen: u32` under macOS and
Linux. A type-check against six targets, calibrated against 13 real builds, not a platform build; its
own prediction (`zw` and `uncompress` on Windows) is the platform run. The blind arm's 12 of 12 readers
wrote `u64` for `uLong` (R14), which is the thesis side of the same gap. The ffi-pragmatist also asks the
coordinator to file the missing Heroes spelling of an `unsigned char *` callback parameter (§ 4b).

**Checked**: `grep -n` and `sed -n 4244,4262p docs/design.md`.

**The synthesis owes**: an issue for each (a seat files nothing), the first naming the box's run as what
settles it.

## R11. Questions the briefs asked that no report answers, each to be marked owed, never dropped

- **Q1, where 3223 runs**: whether the provider's compute beside R2 runs a native Heroes binary (the
  critic's first-pass F25, asked of the historian and the ffi-pragmatist). Unanswered; the historian's
  Azul (Z1) is Rust on Workers. **Rebel's `s3` against R2** (00-shared § 6, question 3): unrun by all.
- **R2's limits on the mutable objects** (historian Z2, Z3, `verified`): one write a second to one key, so
  the head and each `versions` object need a single writer (Azul's Durable Object, Z1); and a cached
  domain serves an overwritten object until its TTL, so a client meets a stale head, or a fresh head with
  a stale `versions`. No seat wrote what the client does with a head older than the one it kept
  (rollback refused, or a retry), nor named the cache setting C1 asks (*"SHOULD prevent caching beyond a
  few seconds"*) as the author's act on the host.
- **00-shared § 6, question 6** (both required under a rotation of one key): Go's rule (historian G2) is
  the verified precedent; no seat adopted or refused it.
- **Question 7** (how often heads are signed): unanswered, and it sets the trees' heights. Arithmetic
  (`python3 -I`): a tree of height 20 signs 1,048,576 heads, about 12 days at one a second (R2's per-key
  ceiling) and about 243 days at three a minute (crates.io's rate as the historian's P6 paraphrases it).
- **Q7's tension**: 3218's *2b* (*"a bundle inside a binary ages with the binary"*) against a key
  compiled into `heroes`. The ffi-pragmatist says a rotation is a release, the compiler-engineer
  compiles an HSS top key in; neither answers *2b*'s reason.
- **Question 9** (panel 235's R20, *"no signing at first"*, superseded by *1a*?): no seat said.

## R12. Coordinator's point (6): SHA3-384 and the profile, and the one precedent the proposal leans on, checked

- **SHA3-384**: the NSA author's draft the historian read (A8, `verified`) says *"Any other hashing
  outside of ML-DSA or ML-KEM MUST use either SHA-384 or SHA-512"*, and 3237's own quote of PP-26-4956
  says SHA3-384 is *"allowed for internal hardware functionality only"*. Two readings that SHA3-384 sums
  stand outside the profile. Both hashes being required, the sums meet the profile through SHA-384, and
  SHA3-384 is the author's addition under *5c*. **The synthesis owes** that sentence, not a claim of
  profile compliance for both, as far as 00-shared § 6's question 1 can be answered from pages read.
- **Go's two keys, both required** (historian G1 to G3, read through WebFetch's model): **re-read by a
  command**, `gh api -H 'Accept: application/vnd.github.raw'
  repos/golang/go/contents/src/cmd/go/internal/modfetch/key.go` (83 lines, in `dl-go/`): line 58 *"We
  only accept SumDB records that contain signatures for ALL keys."*, lines 70 and 71 *"ML-DSA-44 key,
  required alongside Ed25519 for post-quantum security. In use since Go 1.28, and backported to Go 1.27.5
  and Go 1.26.12."*, line 73, lines 44 and 45 (the cache-miss rule), line 79 (the FIPS exception). The
  historian's quotes hold word for word.

## R13. Coordinator's point (4): the two seats' C numbers agree; the gap is one Keccak

**Measured.** Both seats' C, copied into `r2-hash/` and built side by side (`ce_strong2.c`, the
compiler-engineer's straight round, and `ffi_sums.c` with its `sha256_core.c`), each binary hashing the
same 54,000,000-byte buffer and printing CPU time; six alternating rounds at `-O0`, four at `-O2`, from
03:11, load average 2.38 to 3.82. Digests identical in every run (`59fbbe84...`, `5e6f2273...`).

| `-O0` | SHA-256 | SHA-384 | SHA3-384 | both ÷ SHA-256 |
|---|---|---|---|---|
| compiler-engineer's | 0.858 to 0.888 s | 0.588 to 0.628 | **0.744 to 0.790** | **1.55 to 1.62** |
| ffi-pragmatist's | 0.828 to 0.895 s | 0.567 to 0.603 | **1.128 to 1.208** | **2.02 to 2.14** |

At `-O2`: 1.30 to 1.36 against 2.35 to 2.52. So *1.6 times* and *2.2 times* are two Keccak
implementations, not a disagreement about C; the straight round (189 lines) is the one that gives 1.6.
The compiler-engineer's *about 40 s a check* for route (b) stays 064's arithmetic, re-run by no one; route
(a)'s lead survives a fourfold error in it. **The synthesis owes**: the range and its cause.

## R14. Coordinator's point (5): the 12 of 12 on `uLong`, and the readers' sign question answered

All 12 task-2 readers chose `u64` for `uLong` and noted it is 32 bits on Windows; r13, r22, r27 and r29
add a Windows test step of their own. With the ffi-pragmatist's probe, that is a measured rate: a binding
these readers write passes `heroes test` where they publish and is refused under LLP64. Five readers
asked whether a result of equal width and the other sign (`-> i32` against a 32-bit `unsigned long`) is
refused, since spec § 13 speaks only of *"wider"*. **Ran** in `r-xt/`: the ffi-pragmatist's p1 probe with
the stage 3 emission's `HERO_RET_I32` asked of `compressBound((uint32_t)0)` against zlib 1.3.1's header,
`clang -target <t> -ffreestanding -fsyntax-only -fsigned-char`: *static assertion failed* on
`arm64-apple-macos`, `x86_64-unknown-linux-gnu`, `aarch64-unknown-linux-gnu`, `x86_64-pc-windows-msvc`,
`aarch64-pc-windows-msvc` and `x86_64-w64-windows-gnu`. So K2a's premise also holds under Windows' model
(a type-check, not a platform build). **The synthesis owes**: the 12 of 12 recorded beside R5 and R10; it
moves no key.

## R15. Coordinator's point (1): why no session had Write, and the reading's validity

**Checked.** Each transcript's `api-request-shape` (`homes/<label>/.claude/projects/*/*.jsonl` in the
blind area, read by `python3 -I`) lists the tools sent: `['Read']` for `r01`, `r07`, `r19` **and the free
preflight**, so the preflight already showed it before any paid session; 262, 264 and 266 met the same
(the first pass's F11). `claude --help` (2.1.352) gives `--restricted` and `--safe-mode` no word on Write.
The likely cause is the runner's `--disallowedTools` naming `Edit`, which Claude Code applies to every
built-in file-editing tool, Write among them: an inference from that documented rule, **unrun**, since
testing it takes a `claude -p` session even with a refused key. **Validity is untouched**: every arm had
the same tools, every answer is the whole report in `result` (`turns=4` on all 32; the scorer found
every section, `context` included, in all 32), and R16's mechanical checks agree with the scores. **The
synthesis owes** one line, and the runner either Edit off its deny list or the README's *"Read,Write"*
corrected; `check_area.py` could read the preflight's tool list.

## R16. Coordinator's point (2): the scorer's blinding was weaker and moved no score

All 32 sessions met every item that applies, so an unblinded scorer had no borderline item to lean on.
**Mechanical re-checks** over `blind-runs/r*/answer.md`: every B and V answer contains `heroes test` (3 to
8 times); `heroes check` appears once each in r09, r15 and r22, which the scorer read as predictions of
other models; runs of 24 or more lowercase hex digits number 2 in each X answer that wrote the catalogue,
4 in each Y one (the task's two sums, two halves each), 0 elsewhere. **The synthesis owes**: one line;
and for later sittings, the order kept in `key.txt` alone, out of the README the scorer reads.

## R17. Q3's home: the compiler-engineer's claim about `heroes.packages/` holds

**Measured**, `apphead/`: a file `heroes.packages/head` and a folder `heroes.packages/_log/latest`
beside a freshly placed `json`: `heroes fetch` 0 (*"placed"*), `check` 0, `build` 0 and the program runs,
a second `fetch` 0 (*"kept"*); both foreign entries left. So that home adds no input to today's build
path, as § 5 says. One unevenness: § 5's table charges the catalogue with a conflict at every `add` on two
branches and not `heroes.packages/` *"where committed"*, which conflicts the same way.

## R18. Housekeeping the spec-warden's report does not say

The spec-warden writes that its variants and refresh script were built *"in the scratchpad"*; they stand
now in its copy's `build/p274-warden/` with group `wheel`, the system temporary folder's, and the
folder's time 02:32 (`ls -la`): written outside the repository's root first and moved, as the
compiler-engineer and the ffi-pragmatist report of themselves. `refresh.sh` sources the trunk's `.env`
and holds no key (`grep` for key lines, value never printed). **The synthesis owes** the line beside the
other two.

## Commands (all read-only on the repository; probes in `.claude/worktrees/274-critic-scratch/`)

- `date` (03:05:05, 03:11:24, 03:17:03, 03:18:37); `git log --oneline -5`, `git status --short` in `panel-274`
- reads of the six briefs, `critic-briefs.md`, `briefs-repairs.md`, the five reports; `grep` of SKILL.md step 3b and 3c
- the runner: `grep` of `run.sh`'s flags; `claude --help`; `python3 -I` over `api-request-shape` of four transcripts
- `sed`, `cat` of `dt-fetch/build/f3227/progress.md`, `comment.md`; `git log`, `git diff --numstat`, `git show` on `dt-fetch`; `code_lines` by `awk`; `grep -n` of panel 270's synthesis and its compiler-engineer report
- `r2-hash/`: the two seats' C copied, `clang -std=c11 [-O2] -w`, six and four alternating runs, `sysctl -n vm.loadavg`
- `r-xt/`: the ffi-pragmatist's probe with `HERO_RET_I32`, `clang -target <six> -ffreestanding -fsyntax-only -fsigned-char`
- `git show v0.7.0:compiler/fetch/index_source.hero`; `idxA/`, `appA/`: `heroes add json` over a shape A line
- `apphead/`: `heroes fetch`, `check`, `build`, `fetch` with foreign entries in `heroes.packages/`
- `git show 958fb10da -- .claude/rules/rebel.md`; `git branch --contains`; `git show 6ba5b3d4f:runtime/hero_stream.h`; `git grep -l hero_stream.h 6ba5b3d4f`
- `gh api` (GET, raw) of Go's `key.go`; `curl` of NSA's May 2025 advisory (403)
- `grep`, `sed -n 4244,4262p docs/design.md`; `sed -n 1,30p compiler/module/fingerprint.hero`
- `python3 -I` over `blind-runs/r*/answer.md` (hex runs), `grep -c` per answer; `ls -la` and `grep` of `274-spec-warden/build/p274-warden/`
