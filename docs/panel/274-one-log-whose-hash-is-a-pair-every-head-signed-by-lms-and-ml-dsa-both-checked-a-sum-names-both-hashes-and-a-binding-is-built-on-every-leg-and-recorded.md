# Panel 274: one log whose hash is a pair, every head signed by LMS and ML-DSA and both checked, a sum names both hashes, and a binding is built on every leg and recorded

**Status: provisional, author ratification pending.** Part retro-record, part provisional (the skill's step 5,
defect 3186): § 2 of the shared brief is the author's, taken before the sitting, and the rest is this file's. Convened
by the coordinator of M-delivered-toolchain as its **step U**, a **full panel** (spec § 1 moves, a tool surface and an
architecture are ruled): the compiler-engineer, the ffi-pragmatist, the historian, the spec-warden and the
llm-ergonomist as a blind reading, the completeness critic twice, on the briefs (`274-reports/critic-briefs.md`, F1
to F27) and on the reports (`274-reports/critic-reports.md`, R1 to R18), and three builders after the critic's
second pass (`build-mldsa.md`, `build-log.md`, `build-publish.md`), since the skill's step 3c says *"a route that does
not build is not adopted"*. The shared brief was written on 2026-12-21 from 00:56 and repaired from 01:32 on the
critic's first pass (`274-reports/briefs-repairs.md`); the seats began at about 02:13 (the compiler-engineer's `date`
02:13:27, the ffi-pragmatist's 02:13:35, the spec-warden's registered prediction 02:13:49; the historian ran no
clock); the 32 paid sessions of the blind reading ran from 02:14:28 to 02:54:26 and were scored from 02:54:58 to
03:04:14; the critic's second pass ran from 03:17; the builders began at 03:22, build-publish finishing at about
04:26; this synthesis was written by a subagent of the coordinator from 04:26 (`date` read 04:26:53), stopped by the
five-hour limit of the API and resumed at 07:25 (`date` read 07:25:32), the times the files themselves give. The
sitting's tree is `6ba5b3d4f`; its branch holds the briefs at `feb448497`. Briefs: `docs/panel/274-briefs/`; reports:
`docs/panel/274-reports/`; evidence: `274-reports/evidence.tar.xz` and `evidence.md`. **No duration below is a
measurement of the compiler's speed**: every clock ran beside other work and is a price to plan by.

**The paid run, authorised and spent.** The author's words, *"ok a pagamento finbo a 50 dollari"* (meant as: ok to
pay, up to 50 dollars), read at 00:52:54 on 2026-12-21. Spent: **7.599924 USD** (`blind/runner/run.log`, its line
*spent 7.599924 USD in all*), 32 sessions of `claude-opus-5-5` from 02:14:28 to 02:54:26, plus a free preflight; by
arm, S-X 1.789987, S-Y 1.870024, B 2.550351, V 0.697456 and 0.692105 (the llm-ergonomist's sum of the 32 `cost=`
fields, `python3 -I`). The spec-warden's `count_tokens` requests are free by Anthropic's pricing page. So the whole
spend stood inside the blind arm's 30.00 of `README-coordinator.md`'s budget (30.00, 1.00 and 19.00 held back).

## The proposal, as put to the seats

From `274-briefs/00-shared.md` § 1, in ten lines, verbatim:

```
1. 3223: the service that publishes is a Heroes program with Rebel, in 3224's generator's home; it keeps an
   append-only log (a Merkle tree) of every published version's name, version and sum, each withdrawal mark
   and each name's first publisher, served as static files of the bucket `heroes-index` beside the index's files.
2. 3237: every head of that log is signed by LMS SHA-256/192 and by ML-DSA-87, both required; `heroes add` and
   `heroes fetch` verify both signatures, the sum's inclusion in the head and the head's consistency with the
   last head they kept, before they trust a sum; sums, listings and the log's tree are SHA-384 and SHA3-384, both checked.
3. spec § 1, each of its three `sum` lines (48, 54, 58), shape A:
   - sum = "sha256-<64 hex digits>"
   + sum = "sha384-<96 hex digits> sha3-384-<96 hex digits>"
4. 974: a version whose package holds an `extern` group is built against its headers, every module holding an `extern` group compiled, before it is published.
```

**The retro-record half** (00-shared § 2, read, not re-run, each from the place it names): the author's answers of
2026-12-10 on feature 3237, *1a* a signed append-only log in two stages, the index's signature first, *2a* in this
milestone, *3a* the verifier in Heroes inside the compiler, LMS SHA-256/192 (SP 800-208) and ML-DSA-87 (FIPS 204),
both required, *4a* taken to this sitting, *5c* SHA-384 and SHA3-384 both computed and both checked for the sums, the
listing and the log's tree, and *"the compiler does not take them from Rebel"*; panel 270's R3 as decision 3218
amended it (*1a 2b 3a 4c 5a 6b 7a*): a static host, a published version's bytes never change, a withdrawal is a
mark, a name is its first publisher's, `heroes` carries no roots (*2b*); the host, the R2 bucket `heroes-index` behind
`https://index.heroes-lang.org`, the domain connected after the private trial, the author's act; the order, the
static half first and then the service in Heroes with Rebel (2026-11-17); and `.claude/rules/rebel.md:19`, the
compiler takes nothing of Rebel. The routes were 00-shared § 4's: Q1 (a) to (d), Q2 (a) to (c), Q3's six homes,
Q4's shapes A to E, Q5 (a) to (c), Q5' (f) to (h), Q6 (a) to (d), Q7 (a) to (d), Q8 (a) to (e).

## How it sat

- **The critic read the briefs first** and the coordinator repaired them from 01:32 (F1 to F27,
  `briefs-repairs.md`).
- **The compiler-engineer** built SHA-384 and SHA3-384 in C (route (a): `strong.c`, 136 lines, a loop Keccak;
  `strong2.c`, 189, a straight round; 4,318 digests identical to `hashlib`), a prototype compiler with them in the
  runtime (its one changed file, `runtime/parts/sha256.c`, kept as `p274-synth/ce-proto-against-tree.diff`), and
  priced `add` and every `check` with it; LMS verification in Heroes (`lms.hero`, 157 `code_lines`, 8 of 8 NIST SP
  800-208 vectors); the strict `versions` line refusing a third field; the goldens counted.
- **The ffi-pragmatist** built the two hashes as a runtime part (`q5/sums.c`, 246 lines, through the seed's one clang
  line, bound by a Heroes `extern`), probed CryptoKit, OpenSSL 3.5.10 and 4.1.1 and the Secure Enclave, ran zlib
  binding probes p1 to p13 here and their compiler checks under six targets (a cross-target type-check, never a
  platform build), built an LMS SHA-256/192 signer through `hash-sigs`' `192` branch in C and as a Heroes program, and
  a key held as a Heroes constant.
- **The historian** read every precedent through WebFetch on 2026-12-21 and marked each `verified`, `unverified` or
  `not found`.
- **The spec-warden** priced shapes A to E by `measure --refresh` in its copy and registered its blind-reading
  prediction before the first paid session (byte-identical to the runner's copy, `warden-at-20261221-021427.md`).
- **The llm-ergonomist** seat is the blind reading: 32 sessions over four arms (S-X 10, S-Y 10, B 8, V 4), scored
  blind in two passes against `README-coordinator.md`'s keys K1a to K1d and K2a, K2b.
- **The critic's second pass** read the five reports and ran read-only probes in `274-critic-scratch/`.
- **The three builders**, each in its own copy at `6ba5b3d4f`, built what R1 named unbuilt: **build-mldsa** the
  ML-DSA-87 verifier in Heroes; **build-log** the two-hash tree, the two-hash fingerprint, the signed head and the kept
  head; **build-publish** v0.7.0 against shape A, the signer after the generator's `write`, LMS heights 10 and 15 timed,
  and line 4's publish-time build as a fetched consumer.
- **The blind seat's tools**: every session got `['Read']` only, the free preflight included, so every answer came
  from `run.json`'s `result` field; the likely cause is the runner's `--disallowedTools` naming `Edit`, which Claude
  Code applies to every built-in file-editing tool (critic R15, an inference, **unrun** as a cause). Validity is
  untouched: every arm had the same tools and every answer is the whole report. **The scorer's blinding was weaker**:
  `README-coordinator.md` line 80 prints the arm order the scorer read first; no score moved, every session meeting
  every item that applies (critic R16). **Every transcript scanned clean**: `run.log`'s last line, *33 transcripts
  read*, every count 0.
- **Faults of the sitting, recorded** (CLAUDE.md § Hard stops: no file outside the repository's root):
  - the coordinator wrote its own preparation files to the session scratchpad and moved them at about 01:05 into
    `panel-274/build/p274-scratch/` (`README-coordinator.md`);
  - the brief-repair agent wrote `/tmp/x` at 02:01 and deleted it in the same command (`briefs-repairs.md`, line 229);
  - the spec-warden wrote its variants and refresh outputs to the session scratchpad; the coordinator moved them at
    02:32:36 into its copy, `.claude/worktrees/274-spec-warden/build/p274-warden/`; the warden's report omits it
    (critic R18, which also read `refresh.sh` as holding no key);
  - the compiler-engineer wrote to `scratchpad/ce` and, told by the coordinator, moved its files at 02:33:05 into
    `.claude/worktrees/274-compiler-engineer/build/p274-ce/`; its timing scripts' `mktemp` files went to the system's
    temporary folder until then (its § Custody);
  - the ffi-pragmatist, told the same, moved its scratch at 02:33:03 from its copy's `build/ffi/` to `build/p274-ffi/`,
    and four harness capture files from `/private/tmp` into it at 02:33:13 and about 02:35 (its § Custody: it used no
    session scratchpad);
  - the historian's WebFetch saved two NIST PDFs (SP 800-208 and FIPS 205) under the harness's own store,
    `~/.claude/projects/.../tool-results/`, outside the root;
  - build-publish, as its `## Commands` says: the harness wrote its background commands' capture files into the
    harness's own task folder under `/private/tmp/claude-501/`, and the lane left them as they were, every result
    also logged under its own `build/`; its five `curl` GETs of vendor pages went into `build/p3/web/`; its ML-DSA-87
    key lives in the Secure Enclave, and the 2,817-byte blob only that enclave opens is a file under its `build/`; the
    software key's 32-byte seed is a file in the clear under `build/`, which the report calls a prototype's;
  - build-mldsa, as its report says: every file it wrote is under its copy's `build/mldsa/`, no paid run, no API
    request, GitHub read only through `curl` GETs of public raw files;
  - **the coordinator's checks**: the session scratchpad read empty at every check from 02:34 to 04:04; at 04:01:19
    `/private/tmp` held no file younger than 45 minutes outside the harness's own folders, and build-log had written
    nothing outside the root by that check; at 04:26:27 the scratchpad was empty and `/private/tmp` held no file
    younger than 70 minutes outside the harness's own folders;
  - this synthesis wrote under `panel-274/` and `.claude/worktrees/m-dt-plan/274-drafts/` alone, and fetched HTML
    pages alone with WebFetch, no PDF.

## The verdicts

| seat | verdict | section | cost or delta | prediction | condition |
|---|---|---|---|---|---|
| compiler-engineer | **object**; no veto, nothing is core | design.md §1.1, §1.7, Part 5; §1.11 line 598 and §3.5 lines 996 to 1002 move; CLAUDE.md § Precedence, rank 5 under rank 3 | the client **1,150 to 1,850** `code_lines` of Heroes and **200 to 250** of C, estimates around one measured piece (LMS, 157); `add` **21.84 to 25.27 s** best, about 1.16 times, and the recheck **+1.83 s** median, both with SHA-256 kept beside, measured; about +0.6 s with it dropped, arithmetic; 4.8 to 5.8 KB in every program; **580 golden lines in 444 files** move under A, C or D | at M-delivered-toolchain's tag, the verification code landed in `compiler/` reads **850 to 1,350** `code_lines` for stage 1 alone, **1,150 to 1,850** for both, every line in a module new since `6ba5b3d4f` | approve on (1) route (a), or a Heroes route under 1 s; (2) Q5' (h), or (f)-bound with its hole named, (f)-unbound and (g) refused; (3) defect 3320's third pass removed in the same change; (4) a bytes door; (5) `made_index.hero`'s signers, or the `file://` exemption with what it leaves untested. Veto if the verifiers need a new form |
| ffi-pragmatist | **object**; no veto, no ABI moves | design.md §4.19, §1.11; spec § 13 (418 to 419); design.md Part 7 item 10 contradicted (line 4253) | route (a) in C, 246 lines, about 6 KB in every program; line 4 unpriced in CI minutes; no bound on a clang job's time or memory | at the close, `zw` (`compressBound(u64)`, `crc32(crc: u64, ...)`), whose `add`, `check`, `build` exit 0 here, is refused `ffi_parameter_type` on both declarations at its first Windows x86-64 build, where `uncompress`'s `@destLen: u32` builds and `u64` is refused; weaker: its Heroes signer refused on Linux x86-64 at `@lm_type: u32` | approve line 4 when it says (i) built as a fetched package in a consumer that uses every module holding an `extern` group, nothing run; (ii) on at least one LP64 and one LLP64 platform; (iii) on a host holding no key; (iv) the index records the platforms where it built |
| historian | **approve**, advisory | the historical appendix; every row marked | none | none | the reading turns if NSA's own text refuses HSS or admits SLH-DSA; if a system requiring a lattice and a hash-based signature together is found; if a client shipping a checkpoint is found; if a rented service signing LMS is found; if Go withdraws its two-key rule before Go 1.28 ships. Three departures to be written as deliberate |
| spec-warden | **object**; no budget veto, no Principle 0 veto holds | design.md §1.6, §1.2, §1.12; CLAUDE.md § 2, § 12, § Precedence (2026-11-22) | measured real, from **14,739**: **A 15,017 (+278)**, B +282, C +257, D +276, E 0; no removal survives | 1: the landing moves the spec by the adopted shape's delta and nothing else in § 1, falsified above +20 of it; 2: no K1 gap of 5 or more in 10 between S-X and S-Y; 3: panel 270's +20 falsified at the close by the delta minus 20 | approve once the synthesis (a) adopts prediction 1 as the payment, written into the ledger row the landing owes; (b) names § Precedence (2026-11-22) and *5c* as the ground, not Principle 0; (c) records panel 270's prediction falsified. Objects to any spec text beyond the `sum` lines |
| llm-ergonomist | the experiment, no seat verdict; no veto (no non-local construct) | design.md Part 11 | 7.599924 USD | none of its own; scored the warden's | the readers' verdicts: task 1 object 20 of 20 (S-X, S-Y), task 2 object 8 of 8 (B) and 4 of 4 (V), V's task 1 `either` 4 of 4 |
| build-log | **object** | design.md §1.1, §1.7 | **720** `code_lines` (tree 136, fingerprint 119, note 152, head 136, base64 56, kept 84, door 37); no lexer, checker or emitter line | at the close, the tree, note, head, kept head, fingerprint and door land under **1,500** `code_lines` together, ML-DSA-87 and the C hashes apart, changing no file under `compiler/lex/`, `parse/`, `check/` or `emit/` | withdraws when the resolution states (1) size from the signed head only; (2) the old key's last head is `until` and it signs nothing after; (3) the two type identifiers chosen. Veto if ML-DSA-87 needs a form, or a client accepts a size from anywhere but the signed note |
| build-mldsa | a builder, no verdict | FIPS 204, FIPS 202 | **364** `code_lines` (keccak 125, mldsa 239; 355 strict); prehash 384 never shipped; 24 to 30 ms a verify at `-O0`, 4.5 to 5.4 at `-O2`, beside other work | none | the compiler's `verify_mu` never takes a `mu` it did not compute from the key in hand (case 154) |
| build-publish | **object**; no veto | design.md §4.19 (line 3122), §1.11 (line 495); CLAUDE.md § 2 | the signer 415 lines; one head 0.04 to 0.80 s; LMS height 15 keygen 116 s of CPU; one cold Rebel publish build about 1,592 s of CPU, an upper bound | on the CI's Windows x86-64 leg `zu` and `zw` fail `ffi_parameter_type` after `add` and `check` exit 0, `zp` builds, both Linux legs build all three, `mt` fails `ffi_missing_header` everywhere but macOS; a Luna HSM 7 HSS level-1 signature at the SHA-256/192 sets verifies under `hash-sigs`' `192` with no byte change | approve line 4 as a record per leg with the refusal's class, gated at most on *builds on at least one leg*; line 3's rollout with the domain connected after the release and the sentence in its notes; the signer lands only with a second-process test |
| completeness critic | no verdict; R1 to R18, each answered in § The critic's findings, answered | | | | |

## What was measured

- **The hashes in C** (route (a)): two seats' implementations agree with `hashlib`, CommonCrypto and OpenSSL (4,318
  and 1,001 lengths); built through the seed's one clang line. **Their ratio**: SHA-384 plus SHA3-384 over SHA-256 is
  **1.55 to 1.62** at `-O0` with the straight round and **2.02 to 2.14** with the other Keccak, 1.30 to 1.36 against
  2.35 to 2.52 at `-O2` (critic R13, six and four alternating rounds over one 54,000,000-byte buffer, digests identical):
  two Keccaks, not a disagreement about C. **On the build path** (compiler-engineer § 2, beside other work): `add` of
  Rebel 21.84 to 25.27 s best, about 1.16 times today's; route (b), Heroes, 064's 15.06 to 135.52 s, about 9 times
  (read, not re-run); the R7 recheck of a placed Rebel tree **+1.83 s median** of CPU with SHA-256 kept beside, about
  +0.6 s with it dropped (arithmetic), about +0.07 s at `-O2` (arithmetic).
- **Today's recheck** (the critic's, in the brief): one bit flipped in a placed file, size and time kept, refuses the
  next warm `build`, `check`, `test` and `doc` (`package_unread`): no size-or-time shortcut stands before the hash;
  about 1.0 to 1.1 s of CPU on every `check` of a program using Rebel.
- **The log's tree** (build-log Part 1): one RFC 9162 tree with `HASH(x) = SHA-384(x) || SHA3-384(x)`; against an
  independent reference built from the RFC's recursive definitions, over 44 tree sizes, **24,613 verdicts agree, 0
  differ**; **751 mutated proofs the reference accepts** (467 inclusion proofs read at a size one up or down, 249
  consistency proofs at a second size one up, 35 true statements), because an RFC 6962 root does not commit to its
  size; three broken copies caught (243, 243 and **15,972** differing, the last a node made of SHA-384 alone).
- **The fingerprint under two hashes** (build-log Part 2): 86 index trees and 5 made trees, 0 differ from the
  reference; the placed partial tree sums as its whole version; one mutant caught.
- **The signed head** (build-log Part 3): 12 tests over real LMS signatures by two keys and an ML-DSA **stub**
  (`mldsa_stub.hero`, said so in its first line); one signature alone, a wrong signature, an unknown key's line in
  place of a known one, another origin, an extension line each refused; a witness's unknown line beside both good ones
  accepted; 5 mutants caught.
- **The kept head and rotation** (build-log Part 4): 15 tests; older refused, inconsistent refused, `split_view`,
  rotation with a retired key and `until` (LMS's alone tested); 3 mutants caught. **The bytes door** exists and runs:
  `hero_stream_read` read a 24,576-byte tile and a 1,024-byte file exact at `6ba5b3d4f`, `read_file` refusing them
  `not_text`.
- **ML-DSA-87 in Heroes** (build-mldsa): **60 of 60** NIST ACVP cases agree (groups 5, 12, 11, 6) at both levels and
  both stages; 336 of 336 digests against `hashlib`; **216 mutants, 1 verified, no abort**: case 154 (external mu) with
  bit 0 of key byte 32 flipped verifies through `verify_mu` here and in OpenSSL 4.1.1 alike, and is refused by both
  through the pure interface. No new form; no `extern`.
- **v0.7.0 against shape A** (build-publish Part 1, v0.7.0 built from its tag's seed and runtime, over loopback
  HTTPS): `add` exits 1 `index_refused` on a shape A `versions` line, at a catalogue's `index` line and at its real
  default address alike; `fetch` of a `sha256-` entry exits 1 with **`sum_mismatch`, a false accusation**, when the
  listing's form changes over identical file bytes; today's DNS has no address for `index.heroes-lang.org`
  (`unreachable`, exit 2). **The tree's compiler says the same**: `heroes fetch` by stage 3 (`sources
  7054be7c6f54261f`) over a `file://` copy of build-publish's `shapeA2` index exits 1 with the same `sum_mismatch`
  (this synthesis' run, `274-drafts/tmp/p-shapeA2/`), the listing summed before its lines are read
  (`compiler/fetch/index_source.hero:243-250`).
- **The signer** (build-publish Part 3): a Heroes program with Rebel, an LMS SHA-256/192 tree through `hash-sigs`'
  `192` and an ML-DSA-87 key in the Secure Enclave through a Swift door bound by swiftc's own header; nine heads and
  failures; both signatures verified by OpenSSL 3.5.10 and `hash-sigs`; a refused state write releases no signature;
  an in-place rewrite of a published line refused. **`hash-sigs` hands its update callback only the 8-byte counter
  at each signature**, and the ffi-pragmatist's two signers wrote it as the whole state: the key is lost at the next
  process (fails closed, no leaf reused).
- **Line 4's build** (build-publish Part 2): a consumer naming `_ = m.<first function>` per module compiles a module
  with nothing run; Rebel 0.1.0's 49 modules holding a group, **48 compiled**, `threads/internal/lives.hero` reached by
  no `use` line; about 1,592 s of CPU cold for one version. **Every gate refuses a correct single-platform package**
  (`wb`, Windows-only, on this Mac; `mt` and `zu` under the cross-target check), **a record carrying why refuses
  none**.
- **Heads and tree heights** (R11): height 10 signs at 5.76 ms, height 15 at 8.19 ms with a 116 s keygen of CPU;
  height 20 by arithmetic; at most one head a minute, a height-20 key lasts at least 728 days at any rate, 12.1 days
  at one a second.
- **The spec** (spec-warden): A +278 real; the shapes within 25; the room 1,585 under `FFI_FLOOR`; every shape crosses
  `DELTA_GATE` (50 vendored), so its commit names what paid for it.
- **The blind reading** (llm-ergonomist): S-X and S-Y **10/10** on K1a, K1c, K1d and **7/7** on K1b (three of each
  arm not writing the catalogue whole), **a gap of 0 on every key**, under the design's resolution of five in ten; B
  **8/8** on K2a and K2b; V `either` 4 of 4 in both orders, each calling the two-digest form *less* tempting to
  forge; 24 of 24 say the spec names no build command; 12 of 12 inferred `heroes test` as what runs § 13's check;
  12 of 12 wrote `u64` for `uLong` and noted it is 32 bits on Windows.
- **What the client may keep where** (critic R17): a foreign file and a folder `_log/` beside a placed package in
  `heroes.packages/`: `fetch`, `check`, `build`, `fetch` all 0, both left.
- **A released compiler asks for three addresses only** (compiler-engineer § 6: `<name>/versions`,
  `<name>/<version>/list`, `<name>/<version>/files/<path>`), so a fact the service adds later goes at a new address;
  an entry's name opens with a letter, so `_log/` can never be a package's folder.

## Disagreements, stated plainly

1. **Custody.** Three seats recommended HSS, placed three ways: the compiler-engineer's top tree in a module and the
   bottom trees with the signer of the heads, in no module; the ffi-pragmatist's top key on a machine never networked
   and the bottom state in a file on the author's Mac; the historian's two levels on two modules at one ceremony.
   build-publish then turned its own seat's route: single-tree LMS keys in a module that implements SP 800-208 (Thales
   Luna Network HSM 7 at firmware 7.8.9, a vendor's page read, not run), ML-DSA-87 on a second host. Only the
   historian's and build-publish's read as SP 800-208's § 1, § 8.1 and § 9.1 as the historian quotes them; and two
   seats put both signing keys on one host, which the critic's R2 point 4 says spends what *both required* buys
   against a host. Put to the author, § The questions put to the author (b).
2. **One tree or two.** build-publish's signer assumed two parallel RFC 9162 trees, one per hash, their two roots in
   the head; build-log built one tree whose node is the pair, on four facts (a half skipped is a bug that cannot be
   written, measured 15,972 differing; the checkpoint keeps one root line; one proof; agility refused by *5c*). R4
   takes build-log's; the signer is rewritten to it before it lands.
3. **(h) or (f)-bound.** The compiler-engineer recommends the full two-hash sum at every build; the critic says no
   seat named the threat (h) answers beyond (f)-bound, and the ffi-pragmatist prices (f) at today's 1.0 s. R3 names it.
4. **Line 4, gate or record.** The ffi-pragmatist's condition asks a build on at least one LP64 and one LLP64
   platform and a record per version; build-publish measured that every gate refuses a correct single-platform
   package and asks a record per leg with the refusal's class, gated at most on one leg. The two agree once read
   together; R10 writes both.
5. **The kept head's home.** The compiler-engineer: `heroes.packages/`, the home that adds no input class to the
   build path; the user's home is stronger (one head per user) and is a fifth class by
   `.claude/rules/cli-surface.md:124`. R8 takes the first and records the second.
6. **The spec's price.** The spec-warden objects to paying +257 to +282 real tokens with no removal and no
   prediction, and predicted the long `sum` would be read as a cost (arm V); the blind readers met every key at the
   ceiling and called the long form less tempting to forge, and the warden's V prediction is falsified. Nothing
   measured chooses among A, B, C and D (critic R8).
7. **The ML-DSA-87 estimate.** The compiler-engineer's 450 to 650 lines for ML-DSA-87; build-mldsa measured 239, and
   125 for its Keccak, 364 together. The estimate is superseded by the size; the band it fed is calibrated below.
8. **Corrections, each a report's own sentence false as cited, said before anyone quotes it**: the compiler-engineer's
   § 8 *"the compiler has no door that hands a file's bytes to Heroes"* (critic R9 read `hero_stream_read` at
   `hero_stream.h:190`, build-log ran it); the ffi-pragmatist's *"a refused write released no signature"* stands, but
   its signers would have lost the key at the next process (build-publish Part 3, point 2); the critic's `idxA`
   line carries `528d...` and `f0a0...`, which are not digests of that listing (`hashlib` reads `f738...` and
   `a276...`, build-publish Part 1); and the warden's own token band for A, falsified by 2 at its lower edge, as it
   scores itself.

## The critic's findings, answered

| finding | answered by |
|---|---|
| R1 unbuilt parts | the builders built the ML-DSA-87 verifier, the tree, the fingerprint, the signed head, the kept head and line 4's consumer; R13's table names what each adopted item rests on and what stays unbuilt, the unbuilt ones under § What is open and unrun; the 450 to 650 is an estimate, superseded by 364 measured |
| R2 custody | § The questions put to the author (a) and (b), with its four facts, HSS conditional on NSA's text, a device named and unrun, and the two-host question |
| R3 v0.7.0 cut off | R11, and question (c); the format file at a first address is a question under § What is open and unrun |
| R4 two definitions | R2 (the fingerprint) and R5 (the tree), both built by build-log |
| R5 gate or record | R10: a record per leg with its class, gated at most on one leg; a declared target set is open; the cost measured for Rebel on this Mac, unmeasured in CI minutes; clang's bound open |
| R6 the threat behind (h) | R3 names it and argues rank 3 from it |
| R7 the band's calibration | § Predictions to score writes it beside the band, and panel 270's compiler-engineer prediction falsified at a lane head, scored at the tag as written |
| R8 nothing chooses A to D | R4 names its discriminator and marks it unmeasured; the reading-cost arm is open |
| R9 two framing facts | R1: the amendment of `.claude/rules/rebel.md` on lane dt-fetch at `958fb10da` answers 00-shared § 2's question for SHA-384, SHA3-384, LMS and ML-DSA, awaiting that round's gate; the compiler-engineer's condition (4) is met by `hero_stream_read` |
| R10 design.md item 10, the callback spelling | R14's filings |
| R11 unanswered questions | where 3223 runs and Rebel's `s3` against R2: open; R2's one write a second to one key and the cached domain: R8's rule 4 and R12's single writer, the cache setting the author's act on the host; question 6: R9; question 7: question (b)'s batching and open; Q7's tension *2b*: R9; question 9: R14 |
| R12 SHA3-384 and the profile | R1's sentence |
| R13 1.6 against 2.2 | R1 and § What was measured: two Keccaks, the straight round chosen |
| R14 the 12 of 12 on `uLong` | recorded in R10 and in R14's filings; it moves no key |
| R15 Read only | § How it sat, and R14's task for the runner |
| R16 the scorer's blinding | § How it sat, and the same task: the order in `key.txt` alone |
| R17 `heroes.packages/` | R8 |
| R18 the warden's housekeeping | § How it sat, the faults recorded |

## The resolution (provisional, author ratification pending)

### R1. SHA-384 and SHA3-384 are the runtime's C, written from the standards, for every file, listing and tree hash

Route (a) of Q5: SHA-384 (FIPS 180-4) and SHA3-384 (FIPS 202) in `runtime/parts/` beside `sha256.c`, behind doors the
compiler binds, the Keccak with the straight round (`strong2.c`'s shape: 1.55 to 1.62 times SHA-256 at `-O0`, against
2.02 to 2.14 for the other), held to the FIPS vectors and to `hashlib`. **Never Rebel's code**: `.claude/rules/rebel.md:19`,
and the amendment on lane dt-fetch at `958fb10da`, *"The sentence above, no copy of a Rebel function under another
name, holds for every other function"*, answers 00-shared § 2's question for these four algorithms, awaiting that
round's gate (critic R9). Built by both seats; the price reported, not argued: `add` about 1.16 times today's with
SHA-256 kept, and every program carries 4.8 to 6 KB more while nothing is stripped. **Not adopted**: route (b), the
hashes in Heroes on the build path, about +40 s a `check` at `-O0` by 064's arithmetic (the compiler-engineer's
condition 1); route (c), the system's library on the build path, which puts CryptoKit and a Swift runtime under every
`check` on macOS and loads `libcrypto.so.3` at every `check` on Linux. **SHA3-384 and the profile** (critic R12): the
NSA author's draft the historian read (A8) says other hashing *"MUST use either SHA-384 or SHA-512"*, and 3237's own
quote of PP-26-4956 allows SHA3-384 *"for internal hardware functionality only"*; both being required, the sums meet
the profile through SHA-384, and SHA3-384 is the author's addition under *5c*, a deliberate departure, not a claim of
compliance for both. design.md §1.11's *"with the runtime's SHA-256 door"* (line 598) moves with the landing, in its
own commit citing this file.

### R2. A package's sum is two hashes of one listing that names both

build-log's definition, built and held to a reference: the listing is one line per regular file under the package's
root, `<sha384 hex> <sha3-384 hex>  <name>\n`, sorted by the names' bytes, the name relative to the root with `/`
between its parts, so a name opens at byte 195; **the sum** is `sha384-<hex(SHA-384(listing))> sha3-384-<hex(SHA3-384(listing))>`,
both halves over the same listing bytes, SHA-384's first, 209 characters. A tree placed by a `packages` line keeps that
listing as `heroes.list`, and `held_to` is today's rule word for word with this sum. Panel 235's R19 (*"the
fingerprint's algorithm, as the sum of a fixed tree"*) is honoured by moving every golden sum in the commit that
changes the algorithm, every sum recomputed from its fixture's tree by a script a lane writes and reads (67 of the 444
files under `tests/golden/check/`, where `UPDATE_GOLDEN=1` is forbidden outright); the 52 distinct sums of
`tests/golden/fetch` are then the vectors the service's generator must reproduce byte for byte (compiler-engineer § 8).

### R3. Every build that reads a placed tree checks its full two-hash sum, and SHA-256 leaves the fingerprint

Q5' (h). **The threat it answers beyond (f)-bound** (critic R6): a writer of the placed tree who does not write
`heroes.toml`, holding a SHA-256 collision one half of which the publisher put in the published tree; under (f)-bound
the build checks each file by its SHA-256 and passes the swap, under (h) it passes only an edit that defeats both
SHA-384 and SHA3-384. That is *5c*'s own reason applied to the build, and a writer who also rewrites the catalogue's
`sum` passes both routes alike. **Its price, reported under rank 5**: +1.83 s median of CPU a `check` of a Rebel
program with SHA-256 kept beside (measured in the prototype); about +0.6 s with SHA-256 dropped, the pair replacing it
(arithmetic, unmeasured), about +0.07 s at `-O2` (arithmetic); the landing measures it with `tests/harness/latency.hero
-- compare` on a still machine and the commit says the number. Robustness ranks above speed (CLAUDE.md § Precedence,
rank 3 over rank 5, and the author's amendment of 2026-11-22). **Defect 3320's third pass leaves in the same change**
(the compiler-engineer's condition 3), so an `add` hashes twice, not three times (about +0.3 s against today's add,
arithmetic). **Recorded as the conservative route**: (f)-bound, a SHA-256 column in each listing line the strong sum
covers, about 0.01 s over today, with its one hole named above. **Refused**: (f)-unbound, weaker than today (a file
edited with its line in an uncovered local listing passes with no collision); (g), a size-and-time stamp, which the
critic's bit flip passes.

### R4. Spec § 1's three `sum` lines take shape A, and nothing else enters the spec

`sum = "sha384-<96 hex digits> sha3-384-<96 hex digits>"` in place of each `sha256-` line (48, 54, 58), each example a
real sum of its fixture under R2, measured **+278 real tokens** (14,739 to 15,017, the spec-warden's
`--refresh`). **The ground is CLAUDE.md § Precedence as the author amended it on 2026-11-22 and the author's *5c***,
not Principle 0, which is unmet: the compiler compiles itself with no catalogue and no Part 11 effect is claimed (the
spec-warden's condition (b)). **The payment is the spec-warden's prediction 1** (design.md §1.6): the landing moves
the spec by A's measured delta and by nothing else in § 1, scored by `heroes measure spec/heroes-spec.md --refresh` at
the landing commit and written into the ledger row the landing owes (`docs/measurements/010-spec-budget-ledger.md`),
falsified above +298 real (condition (a)). **Panel 270's spec-warden prediction, *"spec § 1 at most +20 real tokens
over 14,553 for everything the milestone delivers"*, is falsified** (condition (c)), under its reading (b) by 258 (A's
delta minus 20) and under (a) by the whole document over 14,573, scored at M-delivered-toolchain's close as written.
**Nothing about signing, keys, publishing or a kept head enters the spec**: each is the tool's, as the catalogue's own
`index` line is (the warden's objection to any text beyond the `sum` lines, adopted). The landing moves the two pins of
the spec's example catalogue (`tests/harness/suite_spec.hero`'s `fragments`, `compiler/module/catalogue.hero`'s
test), and `sums.hero`'s `sum_shape` with them, in one commit whose body says what paid for crossing `DELTA_GATE`.
**Why A among the compliant four** (critic R8): nothing measured chooses; the discriminators, each unmeasured as a
reading cost, are that A is the one compliant shape a blind reader met (S-Y, gap 0), that it names each half by its
algorithm so a later change of one half is told (A, B and C keep it, D loses it), and that it is hexadecimal as every
listing line is. **C is recorded as the alternative**: 145 characters, 21 real tokens cheaper, never blind-read.

### R5. The log is one RFC 9162 tree whose hash is the pair, and a client takes a tree's size only from the signed head

`HASH(x) = SHA-384(x) || SHA3-384(x)`, 96 bytes, SHA-384's half first; a leaf `HASH(0x00 || record)`, a node
`HASH(0x01 || left || right)`, the empty tree `HASH()`, and the root, the inclusion proof and the consistency proof
RFC 9162's (§ 2.1.3.2, § 2.1.4.2) unchanged with 96-byte nodes. Built: `tree.hero`, 136 `code_lines`, 24,613 verdicts
agreeing with a reference made by other methods. **A client takes a tree's size only from the signed head**: an RFC
6962 root does not commit to its size, and **751 mutated proofs verify at a size one off** (build-log's condition 1).
The service computes this tree; build-publish's two-tree head is rewritten to it before the signer lands. **Recorded,
so the author can choose it**: two parallel trees, one per hash, which halve the hashing per node and let one half be
dropped later without a new log; *5c* refuses the second, and the first is not robustness. Neither tree is RFC 6962's
SHA-256 tree, so no existing C2SP witness, monitor or tile client reads it.

### R6. A head is a C2SP checkpoint in a signed note, both signatures over its text, and the two type identifiers are chosen byte for byte

The checkpoint is exactly three lines, origin, decimal size, base64 of the 96-byte root; an extension line, a size
with a leading zero or over 18 digits, a root of another length, and an origin not the index's, compared whole, are
refused. The note is read strictly (at most 262,144 bytes and 32 lines, the U+2014 checked as its three bytes,
canonical base64 alone, two lines sharing a key name and a key ID refused). **Both signatures sign the same note text,
independently** (00-shared § 6's question 6), so their order is nothing. **A line of an unknown key is ignored**,
so a witness's cosignature may stand beside the two; **a known key's line that fails refuses the head**
(signed-note's SHOULD made a refusal); a head with no verified line of either family is refused. **The type
identifiers, chosen** (build-log's condition 3): neither algorithm has an assigned type byte in signed-note, so each
is `0xff` followed by the ASCII bytes `lms-sha256-192` and `ml-dsa-87`, and a key's ID is
`SHA-256(key name || 0x0A || 0xff || identifier || public key)[:4]`; a client and the signer agree on those bytes, and
the fixtures pin them. Built: `note.hero` 152, `head.hero` 136, `base64.hero` 56, 12 tests and 5 mutants caught,
**with ML-DSA-87 a stub there**; the real verifier (R7) replaces it in one field of `Schemes`, a join unrun.

### R7. The verifiers are Heroes inside the compiler, and the external-mu interface stays private

3237's *3a*, both built with no new form: LMS SHA-256/192 verification (the compiler-engineer's `lms.hero`, 157
`code_lines`, 8 of 8 SP 800-208 vectors) and ML-DSA-87 verification (build-mldsa's `keccak.hero` 125 and `mldsa.hero`
239, 60 of 60 ACVP cases, 336 of 336 digests). **The compiler calls only `verify`, FIPS 204's Algorithm 3, the pure
interface, with the key in hand; `verify_mu` and `verify_internal` are reached by nothing outside the verifier's
module, and a `mu` the compiler did not compute from that key is never taken**: under an external mu ML-DSA-87 does
not bind every byte of the key, and **case 154 with bit 0 of key byte 32 flipped verifies through `verify_mu`** in
the prototype and in OpenSSL 4.1.1 alike, refused by both through the pure interface (build-mldsa). Heroes holds no
visibility inside one program (`grep -n -i -E 'private|pub|export|internal' spec/heroes-spec.md` finds only § 1's
`internal` path, line 39, which binds a package's consumers), so the landing folds the two steps into `verify` or
holds their callers by a test, and case 154's flipped key is a case of `verify`. HashML-DSA (`prehash.hero`, 384
`code_lines`) is not shipped. The compiler-engineer's veto condition (a new form) is not met.

### R8. The client keeps the last head it trusted in `heroes.packages/`, verified again whenever it is read

build-log's rules, built (`kept.hero`, 84 `code_lines`, 9 tests and 3 mutants caught): a fresh head is verified
before it is compared; with no kept head, first use keeps it; the kept head is stored as the whole signed note and
verified again whenever read, one that does not verify told `kept_unverified`, naming the file and that deleting it
trusts the log afresh, the user's act; **a fresh head older than the kept one is refused, `older_head`**, the message
naming a stale cache as the likely cause and a retry in a minute (R2's cached domain, historian Z3); the same size
with another root is `split_view`; a newer head is kept only over a consistency proof, else `inconsistent_head`; the
store writes `<path>.new`, flushes it and renames it. **Its home is `heroes.packages/`**, under a name opening with
`_` that no package's folder can take, written and read only by `add` and `fetch` and never by `check` or `build`, so
it adds no input class to the build path (critic R17, measured). **Recorded as stronger**: a file under the user's
home, one head per user, which the four-classes rule refuses today (`cli-surface.md:124`, panel 056's three
conditions its one path). **Not adopted**: a recent head compiled into each release (Q3 (vi)), unbuilt, and no
client doing so was found (historian K11).

### R9. The keys are compiled in, both families required, and a retired key signs nothing past its `until` size

Q7 (a): the index's public keys are compiled into `compiler/` beside `HEROES_INDEX`, a keyring of one current key per
family, both required for every fresh head, and **retired keys, each with `until`, the size of the last head it
signed**, which vouch for a kept head no larger than `until` and for nothing fresh. **A retired key signs nothing past
its `until` size** (build-log's condition 2): the log's bridge head is signed at `until` by the old key, the new one
and the other family's, and nothing after it by the old; a log that breaks the rule makes a client that kept such a
head see `kept_unverified` and fall back to first use, loudly. Built and tested for LMS (`keys_test.hero`,
`kept_tests.hero`); ML-DSA-87's rotation goes through the same per-family code, untested. **What *both required*
means under a rotation of one key** (00-shared § 6, question 6; historian G2): every fresh head carries both families'
current signatures, whichever key a release replaced. **3218's *2b*, *"a bundle inside a binary ages with the
binary"*** (critic R11): a key ring ages with the binary as a roots bundle does; what differs, measured by the
rotation test, is that an old release refuses the honest head signed by a key it does not know (`missing_signature`),
so the release carrying a new key comes before the log uses it, and a user is told to update rather than trusted on
something stale; the cost *2b* names stays for an old release whose retired keys of both families were stolen.

### R10. Line 4: a version is built as a fetched package on each of the CI's legs, nothing run, and each leg's outcome is recorded with its class

Feature 974, rewritten: **a version whose package holds an `extern` group is built, before it is published, as a
fetched package inside a consumer program that names one function of every face reaching a module that holds an
`extern` group (`use <p>/<m>` and `_ = m.<first function>`), nothing of it run, on each of the CI's legs, LP64 and
LLP64 among them, on a host that holds no signing key; each leg's outcome is recorded per version, at an address no
released compiler asks for, with its class (built; header absent, `ffi_missing_header`; binding refused,
`ffi_parameter_type` and its kin); and the publish is refused only where no leg builds it.** *"Every module holding an
`extern` group compiled"* becomes **every such module a face reaches**: spec § 1 (lines 39 to 41) lets no consumer
name an `internal` path, and Rebel's `threads/internal/lives.hero` is reached by none (R14). Built: the consumer's
shape (an unused `use` and a named `extern` across modules are refused, a function named as a value calls nothing),
48 of Rebel's 49 modules compiled with nothing run, six packages, and the gate-or-record table on them (build-publish
Part 2). **Why a record**: every gate measured refuses a correct single-platform package, and a record carrying *why*
refuses none and still tells a consumer before its first build; the 12 of 12 blind readers who wrote `u64` for
`uLong` and passed `heroes test` where they would publish are the thesis side of the same gap (critic R14). The
ffi-pragmatist's conditions (i) to (iv) are each in that sentence. **Recorded as the conservative route**: a build on
the publisher's machine alone, as a gate (Q8 (a)), which proves one platform and refuses a correct package for
another (`wb`, measured).

### R11. v0.7.0 is told the truth at every moment: the release that reads shape A comes first, the domain after

The bucket never serves today's `sha256-` form at `https://index.heroes-lang.org`; a private trial that needs it reads
it through a catalogue's `index` line at another address. **The release that reads shape A, the signed head and the
two-hash listing is published first, and the custom domain is connected after it**, already serving the final form,
so no v0.7.0 entry against the default address can exist and v0.7.0's false `sum_mismatch` cannot arise from it
(build-publish Part 1); reversed, every v0.7.0 user who added a package meets it at their next `fetch` on a clean
checkout. The domain's connection stays the author's act. **The release notes, and the site wherever it says how to
add a package, carry build-publish's sentence**: *"heroes 0.7.0 cannot read the Heroes index: its sums are SHA-384
and SHA3-384 from heroes 0.8.0 on, and 0.7.0 reads SHA-256 alone. Under 0.7.0, `heroes add` with no `index` line ends
`error[unreachable]` or `error[index_refused]`; neither means the index or a package is damaged. Install 0.8.0, then
run `heroes add` again for each package, since 0.8.0 does not read the sums 0.7.0 wrote."* (`0.8.0` is the release
rule's arithmetic, spec § 1 moving.) **The new compiler tells a `sha256-` entry as the form an older `heroes` wrote**,
with `heroes add` named as the way on, never as `sum_mismatch` (CLAUDE.md § 2: a change that refuses a `0.x`
program is told); its words and case are owed, unrun. No form keeps the old `sum` readable (CLAUDE.md § 2, before
`1.0.0`).

**Corrected 2026-12-22** (lane dt-fetch, panel 274's client half, after its item 4,
86143f9a7d9f13521c024681c8dbf75028578392): the release-notes sentence above, *Install 0.8.0, then run `heroes add`
again for each package*, is not what the tool does. A catalogue holding an entry an older `heroes` wrote is refused,
`error[catalogue_refused]`, by `add` as by `fetch`, before any index is asked, and by a `check` whose `use` reaches it
(`tests/golden/fetch/fixedbugs-3343-an-entry-an-older-heroes-wrote-is-told-so-before-the-index-is-asked.case`, which
runs both verbs, and
`tests/golden/check/fixedbugs-3343-a-use-through-entries-an-older-heroes-wrote-is-told-each-and-its-way-on.case`), so
`add` alone writes nothing. The way on is to take the entry out of the catalogue, then `heroes add` it, which the
refusal names entry by entry: *Take `[dependencies.json]` out of `<folder>/heroes.toml` by hand, then write it again:
`heroes add json@1.4.2 -C <folder>`*. Its last sentence, as the release notes and the site carry it, reads so:
*"Install 0.8.0, then, for each package 0.7.0 added, take its `[dependencies.<name>]` entry out of `heroes.toml` and
run `heroes add` again, since 0.8.0 does not read the sums 0.7.0 wrote: it refuses a catalogue holding one and names
each such entry with the command that writes it again."* No verb learns a new behaviour for it (the coordinator's
answer, 2026-12-22); whether `add` should write such an entry again itself is a `feature` drafted for the coordinator
to file. And *its words and case are owed, unrun* above is spent: they landed at
86143f9a7d9f13521c024681c8dbf75028578392, gated by their cases.

### R12. The signer is a program of its own, on its own host, and lands only with a second-process test

The step after the generator's `write` is a Heroes program with Rebel, its own word (`heroes run <signer>/main.hero --
sign <index> <log>`), never a verb of `heroes` (`.claude/rules/cli-surface.md` § One command's stopping rule: nothing
the fixpoint, the golden harness or Part 11 types) and never the generator's process: it runs where the keys are and
nothing is built, so no stranger's header (R10) is compiled on a host that holds a key. Built (`head.hero`, 415
lines): leaves made durable before any signature; a head signed whenever its size is not the leaves' count; a logged
leaf the index no longer publishes as it was refuses the signing before anything is signed; both signatures verified
before the head is put in place by one rename. **It lands only with a test that makes a key, signs, and loads and
signs again in a second process** before any real key is made: `hash-sigs`' update callback is handed the 8-byte
counter alone at each signature, and a callback that writes it as the whole state loses the key at the next process
(build-publish's condition). The R2 limit of one write a second to one key (historian Z2) makes the head and each
`versions` object one writer's, which this program is.

### R13. What each item rests on: built, and what stays owed

| item | built and run, where | owed before it lands |
|---|---|---|
| R1 | both seats' C, the prototype compiler, `sums.c` through the seed | the doors in `compiler/`, the still-machine `compare` |
| R2 | `fingerprint_two.hero`, 86 + 5 trees | the goldens' rewrite, the two modules split first (`packages.hero` 299, `catalogue.hero` 298) |
| R3 | the prototype's recheck, +1.83 s | the SHA-256 column dropped and measured, defect 3320's pass removed |
| R4 | the five shapes priced | the three examples' real sums, the pins |
| R5 | `tree.hero`, 24,613 verdicts | tiles over the network (open) |
| R6 | `note.hero`, `head.hero`, 12 tests | the real ML-DSA-87 joined in place of the stub |
| R7 | `lms.hero` 8 of 8, `mldsa.hero` 60 of 60 | the verifiers in `compiler/verify/` under `layout`, `canonical`, `order` and the compiler's tests |
| R8 | `kept.hero`, 15 tests, R17's home | the home's path, its told texts and cases |
| R9 | the keyring, LMS rotation tested | ML-DSA-87's rotation tested; the production keys (custody) |
| R10 | the consumer, 48 of 49, the table | the CI legs, the record's file, the verb or step that runs it |
| R11 | v0.7.0 from its tag over loopback | the new compiler's words for a `sha256-` entry, the notes |
| R12 | `head.hero`, nine heads | the second-process test, R5's tree, the upload |

### R14. What the sitting found beside its question, filed by class, and what the records owe

| issue | kind, class | what |
|---|---|---|
| [3344](https://github.com/heroes-lang/heroes/issues/3344) | defect, adjacent | design.md Part 7 item 10's *"a parameter has a spelling every leg shares"* (line 4253) against `uncompress`'s `@destLen`: `u64` refused under LLP64, `u32` under LP64, by the compiler's own check under six targets |
| [3345](https://github.com/heroes-lang/heroes/issues/3345) | defect, adjacent | a callback whose header parameter is `unsigned char *` has no Heroes spelling, so `hash-sigs`' update callback needed a 35-line shim |
| [3343](https://github.com/heroes-lang/heroes/issues/3343) | defect, blocking | `heroes fetch` over a listing in a form it does not read says `sum_mismatch`, *"the package is not the one its entry was written for"*, over identical file bytes, in v0.7.0 and in the tree |
| [3346](https://github.com/heroes-lang/heroes/issues/3346) | defect, adjacent | the spec names no command that runs § 13's clang check and no build command (12 of 12 and 24 of 24 readers) |
| [3347](https://github.com/heroes-lang/heroes/issues/3347) | defect, adjacent | spec § 13 says nothing of a C type whose width differs by platform nor of a result's sign at equal width (12 of 12 wrote `u64` for `uLong`) |
| [3348](https://github.com/heroes-lang/heroes/issues/3348) | defect, improvement | Rebel's `threads/internal/lives.hero` holds an `extern` group and is reached by no `use` line |
| [3349](https://github.com/heroes-lang/heroes/issues/3349) | feature, M-delivered-toolchain | what a package's author types to publish, and the credential's route (Q1b), which no seat built and 3223's body does not name |
| [3350](https://github.com/heroes-lang/heroes/issues/3350) | task, M-delivered-toolchain | the skill's blind runner asks `Read,Write` and denies `Edit`, likely removing Write, and the order of the arms stands where the scorer reads |

Drafted by this synthesis, each read by `draft`, and filed by the coordinator at 07:52 on 2026-12-21, as the
numbers in the first column. **The records owe**: panel 235's R20, *"no signing at first"*, is superseded by the author's *1a* of 2026-12-10
(00-shared § 6, question 9); panel 270's compiler-engineer prediction (*"`git diff --numstat 52c9b9a06 <tag> --
compiler/fetch/` adds under 1,500 lines"*) reads 7,301 inserted at lane dt-fetch's `958fb10da`, falsified at a lane
head, scored at the tag as written (critic R7); design.md §1.11 line 598 moves with R1 and spec § 1 with R4, each in
its own commit citing this file.

## Not adopted

- **Route (b) and route (c) of Q5 on the build path** (R1), **(f)-unbound and (g)** (R3).
- **Two parallel trees** (R5): recorded so the author can choose it.
- **Shapes B, C and D** (R4), C recorded as the alternative; **shape E**, today's `sha256-` sum kept in the catalogue
  with the strong hashes elsewhere, which *5c* refuses for the sums.
- **Q2 (b), a hash chain**, which gives no logarithmic inclusion proof, and **Q2 (c), the `versions` files signed with
  no tree**, as the end state: *1a* asks a transparency log. Whether stage 1 signs the `versions` files before the
  tree is served is open.
- **HSS** (Q7 (c)): unbuilt, and conditional on NSA's own text, question (a).
- **SLH-DSA** (Q6 (d)): it would remove the counter and turns *3a*; the author's alone.
- **Q6 (b) and (c), verifiers in C or the system's library**: *3a* is the author's, and both verifiers built in
  Heroes with no form.
- **Another index's key** (Q7 (d)) and **test keys named by the environment**: unbuilt; open.
- **A recent head compiled into each release** (Q3 (vi)) and **the user's home** (R8).
- **A gate on every leg, or on the publisher's machine** (R10).
- **The signer as a verb of `heroes`, or as the generator's own word** (R12).

## What a veto would compel

No seat vetoed. **The compiler-engineer** would veto if writing the verifiers were made to need a new form (a
wrapping operator, a byte string, a `u64` that does not abort): LMS, ML-DSA-87, the tree, the note and the kept head
were all written in today's language, so none is compelled. **build-log** would veto if ML-DSA-87 needed a form, or if
a measured run showed a client accepting a size from anywhere but the signed note; R5's sentence is the rule that
keeps it so, and the landing's cases are the 751 mutants. **The spec-warden** would veto a budget breach: the dearest
shape leaves 1,303 of room; its Principle 0 veto yields to the author's 2026-11-22 amendment and *5c*, which R4 names
as the ground. **The ffi-pragmatist and build-publish** hold no ABI veto: nothing moves how a Heroes value crosses C.
**The llm-ergonomist's** veto is for a non-local construct; shape A is none.

## The alternative recorded, so the author can choose it

CLAUDE.md § 4 records what conservative would have been. **Conservative, item by item**: (f)-bound in place of (h),
about 0.01 s over today at the price of a SHA-256 collision passing a placed tree (R3); shape C in place of A, 21 real
tokens cheaper and never blind-read (R4); two parallel trees in place of one pair-valued tree (R5); a build on the
publisher's machine as the publish gate in place of the CI's legs recorded (R10); the `file://` indexes exempt from
signatures in the goldens in place of test keys, so the goldens never exercise a signature or a proof (open, the
compiler-engineer's route (2)); and, for custody, **the LMS state in a file on the author's machine**, which SP
800-208 § 9.1 calls *"not sufficient"*, costing the LMS half's independence and never the index's integrity while
ML-DSA-87 stands (critic R2, point 4). Choosing the robust set costs the measured +0.6 to +1.83 s a `check` of a Rebel
program, 278 real tokens, a CI build per published version and, for custody, a hardware module and a second host.

## What is open and unrun

- **The join of R6 and R7**: the real ML-DSA-87 verifier in place of build-log's stub, a field of `Schemes`, unrun.
  **Built, 2026-12-22, not yet on `main`**: the real ML-DSA-87 verifier now verifies inside the head, both families
  required (`compiler/verify/head.hero` over `verify/mldsa.hero`), in lane dt-verify's `4adc532ef`, merged into the
  round branch `r-dt` at `809ed5607` (`git -C .claude/worktrees/r-dt log --oneline | grep 4adc532ef`, read at 06:12
  that day); its commit's body reports the 39 heads of `signed-heads.txt`, their ML-DSA-87 half signed by OpenSSL,
  every verdict the reference's (not run again for this note). The sentence above stands as the sitting wrote it.
- **What stage 1 signs before the log is served** (*1a*'s order): each `versions` file as a signed note under the same
  keys, or the checkpoint first with proofs at stage 2? Unbuilt.
- **How a client obtains its proofs**: C2SP tiles over 96-byte hashes (a full tile 24,576 bytes, arithmetic) at new
  addresses, or proof files? Unbuilt, as is fetching them over the network.
- **The log's leaf record**: what one leaf holds for a version, a withdrawal mark and a name's first publisher
  (build-publish assumed `<name> <versions line>`). Undefined.
- **The origin line**, chosen byte for byte like the identifiers (build-publish's prototype wrote
  `index.heroes-lang.org/log`; build-log's fixtures a test origin). Unchosen.
- **ML-DSA-87's context string**: empty, or one that names the index's heads? Two lines either way (build-mldsa);
  the Secure Enclave signer's support for a context unread.
- **The goldens' signed indexes**: test keys named by the environment (the compiler-engineer's route (1),
  recommended), or `file://` exempt (route (2), conservative)? The compiler-engineer's condition (5) waits on it, with
  `made_index.hero`'s signers (ML-DSA-87 signing unwritten, 250 to 350 lines estimated).
- **The client's retry on `older_head`**, automatic or the user's: unbuilt, a policy.
- **The cache setting on the host** (C2SP tlog-tiles: the checkpoint *"SHOULD prevent caching beyond a few
  seconds"*): the author's act, unrun.
- **Where 3223 runs** (compute beside R2 that runs a native Heroes binary, or another host), **Rebel's `s3` against
  R2's interface**, and **the upload and its order** (files, leaves, head, then each `versions`, a reading): unrun.
- **How often heads are signed**: at most one a minute is question (b)'s recommendation; no publishing rate exists.
- **A file at a first address naming the index's format**, so a later change is told *"this index needs a newer
  heroes"*: v0.7.0 asks for three addresses only, so it could serve only releases after the one adding it; whether it
  is the *declared version* CLAUDE.md § 2 refuses or a message it allows is a question.
- **A declared set of target platforms per version**, so a gate holds it to those alone: a new field, unmeasured.
- **A bound on a clang job's time and memory** on the builder's host, and the CI minutes a publish costs.
- **Every Linux and Windows fact of R10**: the cross-target check is a type-check; the legs are unrun; no Windows SDK
  header set was on this Mac.
- **Still-machine timings**: the recheck with SHA-256 dropped, the verifiers inside the compiler.
- **The reading cost of a long `sum`**: an arm where a reader must compare a `sum` against a published one, sized at
  this run's S cost, 0.179 and 0.187 USD a session (critic R8).
- **HSS's verifier** (an estimate of 30 to 50 lines over LMS), **a run against a hardware module**, and **a height-20
  key** (arithmetic only).

## The questions put to the author

Each with a recommendation and its reason; the decision stays the author's.

- **(a) HSS and PP-26-4956.** CNSA 2.0's refusal of HSS stands only in search snippets (historian A9, `unverified`),
  and NSA's May 2025 advisory read 403 to the critic's `curl` at about 03:12; 3237's body says PP-26-4956 was *"read
  whole on 2026-12-10"* (critic R2), so whoever read it can say whether it admits HSS. **Recommendation: single-tree
  LMS keys until that text is read again and admits HSS**, because single trees on several modules are SP 800-208 § 7's
  other route (*"configure clients to accept signatures created using any of these keys"*, as the historian quotes it)
  and stand whatever the profile says of HSS, which nobody here could read.
- **(b) The LMS signing custody.** SP 800-208 asks key and signature generation in hardware modules that export no
  secret, the counter stored before a signature leaves, a file *"not sufficient"* (historian A1 to A4); the seats'
  routes split as § Disagreements 1 says. **Recommendation: build-publish's**: single-tree `LMS_SHA256_M24_H20` keys
  under `LMOTS_SHA256_N24_W8` made at one ceremony on two modules, every public key compiled into `heroes`; ML-DSA-87
  on a second host (the Secure Enclave of the author's Mac, measured end to end, or another); heads batched at most once
  a minute; the signer its own program on the module's host. **Why**: it is the one route measured against the
  standard's words and the only one that keeps two hosts, so *both required* guards against a host as well as an
  algorithm; at one head a minute a height-20 key lasts at least 728 days at any rate. **What it costs**: one or two
  appliances, unpriced; a named candidate, Thales Luna Network HSM 7 at firmware 7.8.9, whose pages list `CKM_HSS` and
  the SHA-256/192 codes and say its HSS keys *"cannot be backed-up or restored"*, its FIPS 140-3 level and price unread
  and no device run; a written procedure for a lost module, whose keys are gone by design. **If no module is bought**,
  the conservative route above, the LMS half's independence lost while ML-DSA-87 stands.
- **(c) The v0.7.0 transition.** v0.7.0 reads `index_refused` on a shape A `versions` line (critic R3,
  build-publish's measurement) and would accuse an unchanged package if the default address ever changed its listing
  in place. **Recommendation: R11's order**, the release first, the domain connected after, never today's form at the
  default address, the sentence in the release notes, because it is the one order under which every message v0.7.0
  prints stays true (`unreachable`, then `index_refused`), measured over loopback with v0.7.0's own binary.

## Predictions to score

- **compiler-engineer**, as written: *at M-delivered-toolchain's tag, the verification code landed in `compiler/`
  (signature verifiers, any sponge in Heroes, the log's proofs, the kept head; not the C hashes, not `test` blocks,
  not test-only signers) measures by `tests/harness/suite_layout.hero`'s `code_lines` stage 1 alone 850 to 1,350,
  both stages 1,150 to 1,850, every line in a module that did not exist at `6ba5b3d4f`.* **Calibration, said beside
  it** (critic R7): the same method's last band in the same subsystem, panel 270's, reads 7,301 inserted against
  *"under 1,500"* at a lane head; and the prototypes of this sitting in its scope (tree 136, note 152, head 136,
  base64 56, kept 84, LMS 157, ML-DSA-87 364) sum to 1,085 `code_lines` before diagnostics and the fetch wiring
  (arithmetic on the reports' counts). Checkable at the tag.
- **ffi-pragmatist**, as written: `zw` refused `ffi_parameter_type` on both declarations at its first Windows x86-64
  build after `add` and `check` exit 0, `@destLen: u32` building and `u64` refused there; weaker, the Heroes signer
  refused on Linux x86-64 at `@lm_type: u32`. Checkable at M-delivered-toolchain's close (the box or the CI leg).
- **spec-warden**: 1, the landing moves the spec by +278 real and by nothing else in § 1, falsified above +298,
  checkable at the landing commit; 2, the blind reading, **held** (gaps 0, 0, 0, 0), scored by the llm-ergonomist; its
  arm B prediction (at most 4 of 8 on K2a) **falsified**, 8 of 8; its arm V prediction (3 of 4 naming A's length as a
  cost) **falsified**, 0 of 4, its no-order-effect half held; its token band for A **falsified by 2**, C inside,
  C cheaper than A held by 21, scored by itself; 3, panel 270's +20 falsified at the close by 258 under reading (b),
  scored there.
- **build-log**, as written: the tree, note, head, kept head, fingerprint and door land under 1,500 `code_lines`
  together, ML-DSA-87 and the C hashes apart, and their commits change no file under `compiler/lex/`, `parse/`,
  `check/` or `emit/`. Checkable at the close.
- **build-publish**, as written: on the CI's Windows x86-64 leg `zu` and `zw` fail `heroes build` with
  `ffi_parameter_type` after an `add` and a `check` that exit 0, `zp` builds, both Linux legs build all three, `mt`
  fails `ffi_missing_header` on every leg but macOS; second, a Luna Network HSM 7 HSS level-1
  `LMS_SHA256_M24_H20`/`LMOTS_SHA256_N24_W8` signature verifies under `hash-sigs`' `192` with no change of byte
  format. The first checkable once R10's legs run; the second only with a device.
- **The historian's** conditions are not predictions: what would turn its reading, listed in § The verdicts.

## The decision

Drafted by this synthesis, open, its first field `**panel 274**`, kind `decision`, area `fetch`, milestone
M-delivered-toolchain, its `## Prior art` re-read on 2026-12-21, filed by the coordinator at 07:51 that day:
https://github.com/heroes-lang/heroes/issues/3342. Its recommendation is R1 to R14 and questions (a) to (c) as written above;
its *What the author may turn* is § The alternative recorded, item by item, and the classes of R14.

## Author's verdict

**Pending.** A yes ratifies R1 to R14 and the three recommendations of § The questions put to the author: SHA-384 and
SHA3-384 in the runtime's C (R1); the two-hash listing and sum (R2); the full sum at every build, SHA-256 leaving the
fingerprint (R3); spec § 1 in shape A, paid by the spec-warden's prediction 1, on the ground of the 2026-11-22
amendment and *5c* (R4); one pair-valued tree, the size taken only from the signed head (R5); the checkpoint in a
signed note with both signatures and the identifiers `lms-sha256-192` and `ml-dsa-87` (R6); the verifiers in Heroes,
`verify_mu` private (R7); the kept head in `heroes.packages/` (R8); the keys compiled in, a retired key signing nothing
past `until` (R9); line 4 as a record per leg (R10); v0.7.0's order (R11); the signer as its own program with its
second-process test (R12); the filings by class (R14). What the author may turn: any item of § The alternative
recorded, single-tree LMS against HSS, the custody route, and any class of R14.

**The retro-record half, beneath the stub**: the author's answers of 2026-12-10 on feature 3237 (*1a 2a 3a 4a 5c*),
panel 270's R3 as decision 3218 amended it (*1a 2b 3a 4c 5a 6b 7a*), the host `heroes-index` behind
`https://index.heroes-lang.org` with the domain connected after the private trial (2026-12-20), the order of
2026-11-17 (the static half first, then the service in Heroes with Rebel), and `.claude/rules/rebel.md:19`: taken
before this sitting and recorded here, not put again; no seat's objection asks that one of them be turned.

**Ratified by the author's reading, 2026-12-22 at 05:55** (the coordinator's agent's `date` read 06:12:53 as the
answer was applied), to the coordinator's `/decide` batch of 2026-12-22 on decision 3342, in the author's words:
*4a*. So R1 to R14 are adopted as § The resolution writes them, and the three questions take their recommendations:
(a) single-tree LMS keys, no HSS; (b) the custody route as written, build-publish's; (c) R11's order, the release
first and the domain connected after. Ratified with them, the three provisional choices R7's verifiers made on lane
dt-verify, posted on decision 3342 at
https://github.com/heroes-lang/heroes/issues/3342#issuecomment-7933797815: a head's LMS key and signature are RFC
8554's own LMS bytes, not HSS of one level; ML-DSA-87's context string is empty; a consistency proof from a tree of
size 0 is the empty path, over the empty tree's root. Nothing of § The alternative recorded is taken. A reading, not
by delegation. Decision 3342 is closed on this reading.

**The author's second word, 2026-12-22** (`date` read 15:58:15 as it was written down), to the coordinator's five
questions of that afternoon, each put with its recommendation, meant as *yes to your recommendations*. Three are this
sitting's:

- **The custody, question (b), turns to the conservative route** § What a veto would compel records: no hardware module
  is bought. The index's first LMS key is a software key, its state in a file on the author's Mac, and its ML-DSA-87 key
  is made in that Mac's Secure Enclave. What the coordinator put to the author: one maker's modules were found whose
  FIPS 140-3 certificate names the parameter set for signing (Crypto4A's, certificate 5497, no price published), and two
  Thales Luna PCIe modules cost 18,220 to 19,166 euros before tax, their certificate covering no firmware that signs LMS
  (makers' and NIST's pages, read that day). SP 800-208 § 9.1 still calls a file *"not sufficient"*, and this route does
  not claim it. Three things hold in its place: the signer puts the spent count on the storage before a signature leaves
  (`signer/lms.hero`, `F_FULLFSYNC` on macOS); a head needs both signatures, and the second key does not leave the
  Enclave; and a module's key can follow by R9's rotation. What stays: a state file restored from an older copy signs
  twice with one leaf, so the file stays out of every backup, which the written procedure says.
- **The log's leaf record**, one line `version <name> <version> <sum>`, and **the log's origin**,
  `index.heroes-lang.org/_log`, both chosen as provisional by 36fc94f49 after decision 3342 had closed: ratified.
- **Whose packages**: this milestone's index publishes the project's own alone; another publisher's are feature 3349's.

So the sentence above that nothing of § The alternative recorded is taken holds for the reading of 05:55 and not for the
custody since. A reading, not by delegation.

**The author's third word, 2026-12-22** (`date` read 19:26:10 as it was applied), to the coordinator's seven questions
of that evening, each put with its recommendation, meant as *yes to all your recommendations*. Three are this
sitting's:

- **R9 is amended: a spare key of each family is compiled in from the first real release.** R9 wrote a keyring of one
  current key per family, so a release that is out refuses every head signed by a key made after it, and a change of
  key, planned or forced by a loss, ends `heroes add` for every older release. A spare is made with the first keys and
  named in the first ring, so a head it signs is read by a release already out. Both families stay required on every
  fresh head, and a retired key still signs nothing past its `until` size. What it costs, as lane dt-keys put it and
  not measured here: about 3.6 KB of constants, and two more objects to guard. A spare kept beside the key it stands
  for is lost with it, so the written procedure says where each one stands.
- **The Secure Enclave asks who is there at every signature**: the ML-DSA-87 key is made with Touch ID or the
  account's password required at each use, which can be set only as the key is made. Without it any program of the
  account may ask the Enclave to sign.
- **Which indexes a release judges by the test keys**, the question § What is open leaves on the goldens' signed
  indexes: only an index on the same machine, a `file://` address or `https://127.0.0.1` with a port, whose head names
  the test log. Neither of the two routes named there: no variable of the environment reaches a released compiler, and
  no index is exempt from its signatures. A remote index that names the test log is refused.

A reading, not by delegation. Unbuilt as this is written: the spare, and the Enclave's question at each signature. The
rule on the test keys is built on lane dt-keys and not merged.

**Corrected underneath, 2026-12-25, by panel 277**, ratified by the author that day on decision 3480. R2's line of the listing
takes the stream a folder is served as (277's R2). R5 keeps its rule, a version placed only where the log holds it, and reads
every record of the log where it asked for one at a time (277's R8). R8's *a fresh head older than the kept one is refused* is
turned: an older head goes on and is told, and two heads that disagree are refused (277's R8). The three kinds of record of
decision 3394 are read under 277's R9 and R12.
