# Panel 274, compiler-engineer's report

Written as I went, from 02:13 on 2026-12-21 (`date` read `Mon Dec 21 02:13:27 CET 2026`), in my copy
`.claude/worktrees/274-compiler-engineer/`, detached at `6ba5b3d4f`, `git status --short` empty. Every
number below carries the command that produced it in this sitting; a number read from a record and not
re-run says so. Nothing here was timed as a claim about the compiler's speed: other lanes and seats share
this machine, and every duration is labelled as taken beside other work, with `real` against
`user`+`sys`.

## Builds

Each stage its own background command, beside other seats' and lanes' work; the logs are in my copy's
`build/p274-ce/stage{1,2,3}.log` (written first to the session's scratchpad, moved at 02:33:05, § Custody).

| stage | command | `real` / `user` / `sys` | load at start | `--version` second line |
|---|---|---|---|---|
| 1 | `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes` (02:13:33 to 02:13:57) | 23.93 / 22.79 / 0.55 | 5.66 | `sources 6a6f271f7d98b0d9` |
| 2 | `./heroes build compiler/main.hero -o heroes-2` (02:14:04 to 02:19:59) | 354.70 / 251.89 / 59.01 | 5.68 | `sources 66d3f5af643abfd2` |
| 3 | `./heroes-2 build compiler/main.hero -o heroes-3` (02:20:34 to 02:26:13) | 338.72 / 253.48 / 59.39 | 7.16 | **`sources 7054be7c6f54261f`**, the tree's key: every judgement below is stage 3's |

Stage 1 and 2 keys are the coordinator's (00-shared § 5). Stage 2's `real` stands 44 s above `user`+`sys`:
it waited, as a build beside other work does.

## Findings, in the brief's order

### 0. Core or sugar, and the ceiling's scale

Nothing in the proposal is a construct of the language. Line 3 changes the spelling of a string value
in the catalogue (spec § 1's `sum`), which the lexer, the parser, the checker, the lowering and the
emitter never see: the catalogue is read by `compiler/module/catalogue.hero` (486 lines by `wc -l`) and
the sum's shape by `compiler/module/sums.hero` (99, `sum_shape` at line 14). design.md Part 5's seven
core constructs and its sugar table (`sed -n 3651,3788p docs/design.md`) are untouched. So there is no
core construct to veto (§1.7), and the question is the ceiling of §1.1 alone: how many lines, where.

The scale the ceiling is now read against: `compiler/` holds 1,069 `.hero` files and 274,188 lines
(`find compiler -name '*.hero' | wc -l`, then `xargs cat | wc -l`), `compiler/fetch/` 40 files and 9,865
lines, `compiler/module/` 33 and 7,311. Pascal-P4's ~4,000 lines (my seat's own yardstick) was passed
long ago; what still binds is the marginal cost and the file ceiling of `.claude/rules/module-shape.md`
(~300 in `tests/harness/suite_layout.hero`'s `code_lines` unit, a per-file `DECIDED` row above it).

**The files this proposal must grow stand at the ceiling already**, by `code_lines` (non-blank lines
outside `test` blocks, the suite's unit, reproduced with `awk`; none of them has a `DECIDED` row, so each
is held to 300): `compiler/module/packages.hero` **299**, `compiler/module/catalogue.hero` **298**,
`compiler/fetch/staging.hero` **285**, `compiler/fetch/index_source.hero` **284**,
`compiler/module/fingerprint.hero` 248, `compiler/cli/sha256.hero` 235, `index_files.hero` 83,
`placing.hero` 80, `listing_read.hero` 67, `sums.hero` 62, `made_index.hero` 48. So every line of
verification lands in a NEW module, and the sum-shape change to `packages.hero` and `catalogue.hero` must
split them first: a cost no line count of the feature shows.

### 1. Where every line lands, stage 1 and stage 2 apart

*Measured* is a prototype of this sitting; *read* is 064 or a file; the rest is an estimate and says so.
Lines are `code_lines` (the layout suite's unit) for Heroes and `wc -l` for C.

| piece | home | lines | how known |
|---|---|---|---|
| **stage 1: the index's signature** | | | |
| SHA-384 and SHA3-384 over bytes, route (a) | `runtime/parts/` beside `sha256.c` (126) | 136 (loop Keccak) to 189 (straight round) of C | **measured**, `p274/c/strong.c`, `strong2.c` |
| their doors | `runtime/hero_compiler.h` (238) and an `extern` group | about 10 + 4 | estimate |
| the `sum`'s new shape | `module/sums.hero` (62), `module/fingerprint.hero` (248), `fetch/index_source.hero` (284), `module/catalogue.hero` (298), `module/packages.hero` (299), `fetch/catalogue_edit.hero` | 20 to 23 lines in 6 files; plus **two modules split first**, `packages.hero` and `catalogue.hero`, at 299 and 298 of 300 | 064's survey, read; the ceiling **measured** |
| LMS verify | new `compiler/verify/` | 157 (132 of code) | **measured**, `p274/lms/lms.hero`, 8 of 8 NIST |
| HSS levels over it | same | 30 to 50 | estimate |
| SHA-256 over bytes, LMS's hash | beside `cli/sha256.hero` (235), sharing its `compress` | 31 | **measured** |
| ML-DSA-87 verify | `compiler/verify/` | 450 to 650 | estimate, scaled from LMS against 064's C yardsticks (500 C without hash, read) |
| SHAKE128 and SHAKE256 | a C door beside the SHA3-384 Keccak (same permutation, other rate and padding), or Heroes | about 30 of C, or 100 to 150 of Heroes | estimate |
| the signed object, the keys held, the refusals told | `compiler/fetch/`, new modules | 150 to 250 | estimate |
| **stage 1, total** | | **about 850 to 1,350 of Heroes and 180 to 230 of C** | |
| **stage 2: the log** | | | |
| leaf and node hashes, inclusion and consistency proofs (RFC 9162 §§ 2.1.3.2, 2.1.4.2) | `compiler/fetch/` or `compiler/verify/` | 80 to 120 | estimate |
| tiles: which to ask, their addresses, partial tiles, proofs assembled from them | `compiler/fetch/` | 150 to 250 | estimate |
| a door handing a binary file to Heroes as hexadecimal (none exists, § 8) | `runtime/` | about 20 of C | estimate |
| the kept head (Q3) | `compiler/fetch/`, new | 80 to 120 | estimate |
| **stage 2, total** | | **about 300 to 500 of Heroes and 20 of C** | |
| **reached by tests alone**: signers for `made_index.hero` (69), LMS and ML-DSA-87 | `compiler/fetch/` | 310 to 430 | estimate (§ 4) |
| **if a verb publishes** (Q1b, Q8) | `compiler/cli/` (`table.hero` 486) and a module | 290 to 480 | estimate (§ 7, § 9) |

**Against the scale**: the client is about 1,150 to 1,850 lines of Heroes and 200 to 250 of C, 0.4 to
0.7 % of `compiler/`'s 274,188 and **12 to 19 % of `compiler/fetch/`'s 9,865**; about half of a
Pascal-P4 (my seat's ~4,000) in one subsystem. It is a subsystem one person can hold, written in new
modules, and **it needs no form the language lacks**: bytes as `[i64]`, 32-bit words masked inside an
`i64` (`cli/sha256.hero:8-10`), 64-bit words in halves (spec § 7's overflow abort), all measured to work in
the LMS prototype or read in the tree. No core construct (§ 0), so no veto on §1.7; the ceiling of §1.1
is not breached.

### 2. What every build pays, measured (Q5 and Q5')

**The machine was not still and could not be made so**: other seats and lanes built beside me the whole
sitting (`sysctl -n vm.loadavg`, its one-minute figure, 6.2 to 7.7 during these series, on 8 cores;
`pmset -g assertions` read `PreventUserIdleSystemSleep 1`). So every figure below is a price to plan by,
taken by the latency rule's other halves (pairs alternating, the order inside a pair alternating, round
0 discarded, a run whose `real` stands more than 0.1 s above `user`+`sys` discarded), never a claim about
the compiler's speed. Instrument: `build/p274-ce/tools/alternate.sh`, in my copy.

**The index**: Rebel 0.1.0 as a static `file://` index in my copy (`p274/ridx/`), **2,142 files, 52,163,117
bytes** (`find rebel/library/0.1.0/files -type f | wc -l`, `stat -f %z` summed; 0 links), its listing and
sum written by a script reproducing `fingerprint.hero`'s algorithm, `sha256-7866522b...a0`, the critic's
sum; `heroes add rebel -C rapp` by stage 3, exit 0, `real 35.46 user 13.28 sys 11.83` (beside other
work; 2,142 `curl` runs waited on). The same tree named by a `path` entry in `p274/papp`.

| verb, stage 3, warm | placed (`rapp`), best kept | `path` (`papp`), best kept | kept / discarded | the recheck, paired |
|---|---|---|---|---|
| `heroes check main.hero` | `real 2.07`, `user 1.97`, `sys 0.08` | `real 0.74`, `user 0.73`, `sys 0.00` | 7+6 kept, 1 discarded (`papp`, round 1) | **1.24 to 1.48 s of CPU, median 1.32**, over six clean pairs |
| `heroes build main.hero -o prog` | `real 4.94`, `user 4.50`, `sys 0.36` | `real 3.66`, `user 3.38`, `sys 0.24` | 5+5 kept, 2 discarded | **1.28 s of `real`** between the bests |

Both exit 0 on every run. So today's R7 recheck of a Rebel-sized tree costs about **1.3 s of CPU on every
`check` and every build** with the C SHA-256 in a compiler built at `-O0` (the critic read 1.0 to 1.1 at
load 5.9 to 7.3; mine is the same order, the same caveat).

**What a hash pass costs, by route, measured in C and carried for Heroes.** My C prototype's modes over
the same 2,142 files, each mode interleaved inside a round, 6 rounds, round 0 discarded, none discarded
by the ratio (`build/p274-ce/tools/rates.sh`; the binary reads every file with `fread` first, `read` mode
0.00 s of `user`):

| one pass over Rebel 0.1.0, best `user` | at `-O0` | at `-O2` |
|---|---|---|
| SHA-256, a copy of `runtime/parts/sha256.c`'s code (today's) | 0.99 s | 0.17 s |
| SHA-384, mine | 0.71 s | 0.11 s |
| SHA3-384, mine, Keccak written with loops and `%` | 2.79 s | 0.10 s |
| SHA3-384, mine, the round written out straight (`p274/c/strong2.c`, 189 lines, the same digests by `cmp`) | **0.88 s** | (not run) |
| SHA-384 and SHA3-384 together, straight Keccak | **1.62 s** | 0.24 s (loop Keccak) |
| SHA-384 and SHA3-384 in Heroes, Rebel's, 064's `-O0` and `-O2` columns less the reading (read, not re-run) | about 40 s | about 6.2 s |

The `-O0` column is the one a user meets (`compiler/cli/verbs.hero:43`, `default_level: "-O0"`; the
runtime goes into the compiler at the compiler's own level, which 064's table shows: the C SHA-256 0.76 s
at `-O0` against 0.18 s at `-O2`). **So in C both strong hashes cost 1.6 times today's one hash; in Heroes
about 40 times.**

**Both paths measured with route (a) in the compiler, not inferred.** A prototype compiler, never
committed: a copy of the tree in `build/p274-ce/proto/` (`compiler/`, `runtime/`, `seed/`, `vendor/` by
`cp -c -R`), its `runtime/parts/sha256.c` given my SHA-384 and straight SHA3-384 (322 lines after the
change; the runtime's own warning flags refused my first copy, `-Werror,-Wsign-conversion` at one index,
repaired by a cast), both digests computed beside **every** SHA-256 of a file or a listing and kept in a
sink, so every path that hashes today hashes three times, as 064's Heroes prototype did. Built by stage 3
at `-O0` (`real 291.90 user 220.45 sys 54.39`, beside other work), `--version` `sources
5162286554c948b3`, `nm` naming the 4 new symbols. Its `sum` lines and placed trees are today's (the
SHA-256 still decides), so the same programs serve both.

| | stock stage 3 | prototype, + SHA-384 and SHA3-384 in C | paired difference |
|---|---|---|---|
| `heroes check rapp/main.hero`, warm, 8 rounds, round 0 and one run (prototype round 1, ratio) discarded | best `real 2.08`, `user 1.96`, `sys 0.10` | best `real 3.92`, `user 3.80`, `sys 0.10` | **1.74 to 1.91 s of CPU, median 1.83**, six clean pairs |
| `heroes add rebel` into a fresh folder, 4 rounds, round 0 discarded | `real` 26.26, 25.57, **21.84**; `user` 10.96, 10.71, 9.62 | `real` **25.27**, 30.35, 26.90; `user` 13.61, 15.62, 14.13 | `user` +2.65, +4.91, +4.51 (three passes of about 1.6 s each); best `real` **21.84 to 25.27 s, about 1.16 times** |

Every add exit 0, each writing `sha256-7866522b...`. The adds' `real` swings by 4 s between rounds (2,142
`curl` runs waited on at load 5.2 to 6.4), so the `user` column is the one to read. **064's Heroes route
was 15.06 to 135.52 s, about 9 times; route (a) is about 1.16 times**, both with the SHA-256 kept beside.

**Every route on both paths** (Rebel 0.1.0, a compiler built at `-O0`, the user's; *measured* is mine,
this sitting; *arithmetic* is on the measured per-pass costs above and says so):

| route | `add` (three passes today) | every `check`, `build`, `test`, `doc` (the R7 recheck) |
|---|---|---|
| today, SHA-256 in C | 21.84 s best here (064: 15.06 at load 1.7) | about 1.3 s of CPU, **measured** |
| (a) C, SHA-256 kept beside | +2.65 to +4.91 s of CPU, **measured** | +1.83 s, **measured** |
| (a) C, SHA-256 dropped from the fingerprint, the pair replacing it | about +1.9 s (3 × (1.62 − 0.99)), arithmetic | about +0.6 s, so about 1.9 s a `check`, arithmetic |
| (a) and defect 3320's third pass removed | about +0.3 s against today's add, arithmetic (2 × 1.62 − 3 × 0.99) | unchanged |
| (a) at `-O2` (feature 1080) | about 0.7 s of hashing for all three passes, arithmetic | about +0.07 s, arithmetic |
| (b) Heroes, 064's prototype | 15.06 to 135.52 s, read, not re-run | about +40 s, arithmetic on 064's rate |
| (b) at `-O2` | about 3 × 6.2 s, arithmetic | about +6.2 s, arithmetic |
| (c) the system's library | unmeasured | a library loaded at every `check` of a program with a placed package (OpenSSL 3's `libcrypto.so.3` on Linux, `runtime/hero_crypto.h:41`), against acceptance item 3's *loaded at first use* |

**Q5', what the recheck must verify, my reading:**

- **(h), the full two-hash `sum` at every build, in C**: about 0.6 s more a `check` of a Rebel program
  with the SHA-256 dropped, 1.8 s with it kept (measured). It is the only route under which an edited
  placed tree compiles at exit 0 only by an edit that also defeats both strong hashes, which is the
  outcome `fingerprint.hero:16-18` calls the one robustness refuses. **At this price it is affordable**,
  and by CLAUDE.md § Precedence (*the most robust solution now always wins*) it is my recommendation.
- **(f), SHA-256 at the build against a listing written at placement**: about 0.01 s over today
  (the strong pair of a listing of about 0.45 MB, arithmetic). Two forms, and they are not alike.
  **Bound**: the SHA-256 of each file is a column of the listing the strong `sum` covers (each line
  `<sha256> <sha384> <sha3-384>  <name>`, 65 bytes more a line, the service computing SHA-256 too), so
  the build checks the listing by both strong hashes and each file by its SHA-256; what passes is only
  a file replaced by one colliding with it under SHA-256, written into the program's folder after
  placement. **Unbound** (a second local listing beside the strong one, covered by nothing): a file
  edited together with its line in that local listing passes with no collision at all, **weaker than
  today**, where such an edit must also change the catalogue's `sum`; I would refuse it.
- **(g), a stamp of size and time**: the critic's bit flip passes it, measured; refused.

So (h) in C, with (f)-bound recorded as the conservative route and its one hole named. Whether (f)-bound
is still *"the sum"* in R7's and R19's words is the sitting's to say; (h) needs no such reading.

### 3. The hash routes (Q5), what each costs

**Route (a), C in the runtime, prototyped and checked.** I wrote SHA-384 (FIPS 180-4) and SHA3-384 (FIPS
202) in C in the shape of `runtime/parts/sha256.c`, from the standards, in my copy
(`p274/c/strong.c`, **136 lines** by `wc -l`, both functions over bytes; a driver `p274/c/rate.c`). Held
to Python's `hashlib` over Rebel 0.1.0's 2,142 files plus 17 inputs of `a` at the padding's edges (0, 1,
103 to 105, 111 to 113, 127 to 129, 207 to 209, 255 to 257 bytes): **4,318 digests, identical by `cmp`**,
at `-O0` and at `-O2`. Its object, `size -m` of `clang -std=c11 -Wall -Wextra -c`: `-O0` `__text` 3,772
bytes and `__const` 1,024; `-O2` 2,564 and 896; `-Os` 2,052 and 1,000. No warning under `-Wall -Wextra`; the runtime's own
`-Werror,-Wsign-conversion` refused one index when it went into the prototype compiler (§ 2), repaired
by a cast.

**What every program would carry.** Panel 235's R6 asked whether a program that never fetches carries the
runtime's hash. Measured: a two-line `hello` built by stage 2 (`p274/hello`, 572,984 bytes) holds
`_hero_file_sha256`, `_hero_text_sha256`, `_hero_sha256_block`, `_hero_sha256_k` (`nm hello`). A plain
`heroes build` links with no dead-stripping (`git grep -n -E 'dead_strip|gc-sections'` names only
`cli/value_run.hero`, the probe's link, and `cli/clang_jobs.hero`'s table of words); `runtime/runtime.c:405`
includes `parts/sha256.c` unconditionally. **So route (a) puts about 4.8 KB at `-O0` (3.5 KB at `-O2`)
into every Heroes program** (5.8 KB at `-O0` and 3.4 KB at `-O2` for `strong2.c`, the straight Keccak round
whose rates § 2 prices with: `__text` 4,908 and 2,548, `__const` 920 and 896), about 0.8 % of `hello`, unless the compiler's own doors are split into a part
only the compiler links, which no mechanism does today (a question, not run). That is the price of (a),
and it is the same price SHA-256 already pays.

**Routes (b) and (c), and every route on both paths**, are § 2's table. **Whether 3218's *4c* is a
precedent** (00-shared § 2): route (a) does not need one. Its C is written from FIPS 180-4 and FIPS 202,
as `runtime/parts/sha256.c` was from FIPS 180-4 (its header, lines 24 to 27), and copies no Rebel
function, so `.claude/rules/rebel.md:19` is not reached; only route (b) meets the question, since a
compiler's own SHA-384 and SHA3-384 in Heroes, written beside Rebel's `crypto/internal` in the same
language and the same 64-bit-in-halves idiom, is where *a copy of a Rebel function under another name*
would have to be judged.

### 4. The verifier (Q6): LMS written in Heroes, held to NIST's vectors

**Written, run, and agreeing with NIST on every case.** The smaller of the two, LMS (RFC 8554 § 5.4.2,
Algorithm 6 with Algorithm 4b), in Heroes in my copy, from the RFC, nothing taken from Rebel (which holds
no LMS: 00-shared § 5): `p274/lms/lms.hero`, its SHA-256 over bytes `p274/lms/digest.hero`, a driver
`p274/lms/main.hero`. Both type families parametrised: LM-OTS codes 1 to 4 (RFC 8554, `n` 32) and 5 to 8
(SP 800-208's SHA-256/192, `n` 24), LMS codes 5 to 9 and 10 to 14, `p` and `ls` computed by Appendix B's
formulas (a test holds `p` 200, 101, 51, 26 for `n` 24 and 265, 34 for `n` 32).

**The test vectors are NIST's own and they exist**: ACVP-Server's `gen-val/json-files/LMS-sigVer-SP800-208`
(`gh api repos/usnistgov/ACVP-Server/contents/...`, a GET), 2 groups, 8 cases, `LMS_SHA256_M24_H5` with
`LMOTS_SHA256_N24_W1` and `LMS_SHA256_M24_H10` with `LMOTS_SHA256_N24_W2`; 2 valid, 6 refused (a header
modified, the message modified, the signature modified). Built by stage 2 and run: **`8 of 8 agree`**, on
the first run. Its shapes beside (a signature one byte short and one byte long, an empty key, a key one
byte short, an empty signature, a header alone): each `false`, none an abort, since every length is asked
before a byte is read.

**And they settle 00-shared § 6's question 2, in part, from the vectors themselves**: the public keys open
with LMS type `0x0000000A` for `M24_H5` and `0x0000000B` for `M24_H10`, and OTS type `0x00000005` for
`N24_W1` and `0x00000006` for `N24_W2` (the first eight bytes of each `publicKey`, and bytes 4 to 8 of
each signature). The codes `0x0C` to `0x0E` and `0x07`, `0x08` that my prototype assumes for H15 to H25
and W4, W8 follow the same order and are an inference until the historian reads where they were assigned.
ACVP also publishes `LMS-sigVer-1.0` (RFC 8554's sets) and `ML-DSA-sigVer-FIPS204` (`prompt.json`
3,233,913 bytes), so both verifiers have the standards body's vectors to be held to.

**Its size**, canonical (`heroes fmt --in-place`, stage 2): `lms.hero` 215 lines by `wc -l`, **157 by the
layout suite's `code_lines`**, 132 of code with no comment and no blank line; `digest.hero` 174 by `wc
-l`, 146 by `code_lines`, of which 64 are the round constants one a line as `compiler/cli/sha256.hero`
writes them. In the compiler, `digest.hero`'s `compress` and `K` are `cli/sha256.hero`'s (`K` at its line 24,
`compress` at 196 to 242), so the new code is the bytes front: the prototype's `sha256` function is 31
lines of code (`awk` from `function sha256` to `function compress`, comments and blanks left out). Against 064's C yardstick of 305 lines for LMS/HSS without the
hash (read, not re-run), the Heroes verify path of plain LMS is 132 lines of code; HSS (RFC 8554 § 6.3:
`L` levels, each signed key verified by the level above) adds a loop over the levels and the parsing of
each signed key, an estimate of 30 to 50 lines, unwritten.

**One fact for Q6 (c), the system's library, read on this Mac and nowhere else**: Homebrew's `openssl`
4.1.1 (`openssl version`) lists ML-DSA-44, 65 and 87 and the SLH-DSA sets among its signature
algorithms (`openssl list -signature-algorithms`) and no LMS (`openssl list -all-algorithms`, and
`openssl@3.5` and `openssl@3.6`'s `list -public-key-algorithms`, grepped for `lms`: nothing). That is
not the platform layer's library on macOS (CryptoKit), nor Linux's `libcrypto.so.3` of a given
distribution, nor CNG: the ffi-pragmatist's question, which this only narrows.

**ML-DSA-87 I did not write**, and say why: its verify path is FIPS 204's Algorithm 8 with ExpandA's
rejection sampling over SHAKE128, SampleInBall, the NTT and its inverse over `q` = 8,380,417, the hint's
decoding and `UseHint`, about 500 lines of C without the hash by 064's yardstick, well past what a seat
can write and hold to 3 MB of vectors inside a sitting. What I can say from the language: `q` < 2^23, so
the product of two reduced coefficients is below 2^46 and fits an `i64` with no Montgomery form and no
overflow (spec § 7: an overflow aborts); Keccak needs only `^`, `&`, `~` and 64-bit rotations, which
`i64`'s `<<` and a masked `>>` give (`rebel/library/0.1.0/files/crypto/internal/word.hero:21-34` shows the
shape, which the compiler may not copy). So nothing in ML-DSA needs a form the language lacks: a cost in
lines, never a core construct. My estimate for it in Heroes is 450 to 650 lines of code plus its Keccak
(SHAKE128 and SHAKE256 share SHA3-384's permutation), an inference scaled from LMS's ratio (132 Heroes
lines of code against 305 C lines with HSS, so the language does not inflate the C), unwritten.

**Where it lives.** A new folder, `compiler/verify/` (or `compiler/sign/`), since every module of
`compiler/fetch/` it would join is at the ceiling (§ 0) and the verifier reads no file and runs no
process: one module each for LMS (with HSS), ML-DSA-87, Keccak's sponges, and the SHA-256 bytes front
beside `cli/sha256.hero`'s compression; each under 300 by `code_lines`, as the prototype's 157 is. The
module that asks them (the head's two signatures, both required) belongs to `compiler/fetch/`.

**What `compiler/fetch/made_index.hero` (69 lines) would sign with.** It makes an index on the fly for
the tests of `fetch/add.hero`, `fetch/fetch_all.hero` and `fetch/index_source.hero` (`git grep -l 'use
fetch/made_index' -- compiler`), so the heads it serves change with each test's files and no fixed
signature can stand in. Both signatures being required, it needs **a signer for each scheme inside the
compiler's test code**, since the compiler takes nothing of Rebel (`.claude/rules/rebel.md:19`): LMS
signing reuses the verifier's chain and tree hashes (a key generated from a fixed test seed, `H5`, 32
leaves; an estimate of 60 to 80 lines), ML-DSA-87 signing adds ExpandMask, the rejection loop and
MakeHint (an estimate of 250 to 350 lines). Reached by no command, as `made_index.hero` says of itself
today, but code the compiler's tree carries and the author reads. The alternative, the tests that use
`made_index` running against an index the client does not verify, is a mode reached only by tests,
which leaves the path every user takes untested by the compiler's own tests.

### 5. The client's state (Q3): where the last head lives

The code is about the same in every home: read a small text, compare the head it names with the new one
by a consistency proof, write the new one after the add or the fetch succeeded, and say what a missing or
unreadable one means; an estimate of 80 to 120 lines in a new module of `compiler/fetch/` (none of the
modules it would join has room, § 0), plus its told texts and their cases. **What differs is the rule each
meets and what each survives**, read against `.claude/rules/cli-surface.md:100-124` (four input classes,
the falsifier, *"a fifth input class is refused"*):

| home | survives `rm -rf build` | survives a second machine | the rule it meets |
|---|---|---|---|
| none | n/a | n/a | none; **line 2's consistency against a kept head cannot hold** (a route against the proposal) |
| the catalogue `heroes.toml` | yes | yes, where committed | moves spec § 1 and the rule's *"and nothing else"*; the catalogue changes at every `add` and `fetch` that moves the head, so two branches that each ran `add` conflict on one line; the falsifier holds (a head changes which build passes, never which module compiles) |
| `build/` | no | no | none; a clean makes the next `add` trust on first use again |
| a file under the user's home | yes | no | **a fifth class by the rule's list** (it is none of the four); the precedent is Go's checksum database cache under `GOPATH/pkg/sumdb`, the historian's to read |
| `heroes.packages/` | yes | where committed | written and read only by `add` and `fetch`, never by `check` or `build`, so it adds no input to a build: the verbs' own output, as the placed trees are |
| a recent head compiled into each release (00-shared Q3 (vi)) | yes | yes | ages with the binary (3218's *2b*); no file; a floor, not a replacement |

My compiler-engineer's reading: **`heroes.packages/`**, beside the trees it vouches for, is the home that
adds no input class to the build path and survives a clean; it gives up what Go also gives up on a new
machine (the first fetch there trusts the log's first answer) unless (vi) is added as a floor. The user's
home is the stronger home (one head per user, every program sharing it, so a split view shown to two
programs is caught) and needs the four-classes rule amended by a sitting. I record both; the security
seat's judgement outranks mine on which guarantee is owed.

### 6. The goldens (Q7, Q4), and the strict `versions` line under shape A

**What moves under shape A, C or D, counted** (`git grep` at `6ba5b3d4f`, in my copy): every full sum
(`sha256-` and 64 hex digits) is recomputed under any of them, and every listing line (64 hex digits, two
spaces, a name) gains the second hash, since 3237's *5c* names the file listing:

| | lines | files |
|---|---|---|
| full sums, `tests/golden` (`git grep -h -E 'sha256-[0-9a-f]{64}'`) | 375 (383 occurrences) | 342 |
| of them `tests/golden/fetch` | 235 (240 occurrences, 52 distinct sums) | 210 |
| listing lines, `tests/golden` (`git grep -h -E '^[0-9a-f]{64}  '`) | 205 | 102 (`fetch` 99, `check` 2, `run` 1) |
| **the union, lines that move** | **580** | **444** |
| `fetch` cases touched | 82 of 120 | |
| full sums in `compiler/`, `tests/harness/`, `rebel/` | 4, 7, 6 lines | 2, 4, 2 files |
| lines naming `sha256-` in `compiler/` at all (comments included) | 52 | 15 |

A, C and D move **the same 580 lines**; they differ only in each line's width (064: a sum of 71
characters today, 209 under A, 145 under C, 208 under D, read and not re-run). 67 of the files are under
`tests/golden/check/`, where `UPDATE_GOLDEN=1` is forbidden outright (CLAUDE.md § Hard stops), so the
rewrite is a script a lane writes, reads and commits by name, every sum recomputed from its fixture's
tree: a lane's day, not a design cost, and the same for every shape.

**The strict `versions` line, measured rather than read.** A local index `p274/tidx` whose `versions`
line carries a third field: `heroes add tiny` by stage 3 exits 1, `error[index_refused]: line 1 of the
index's \`tiny/versions\` is not \`<version> <sum>\``; the same line without it, exit 0. So **today every
released compiler already refuses any field after the sum**, whatever the shape: under A the line has
three words (`<version> sha384-<96> sha3-384-<96>`), each half fixed in its prefix and its length, so a
reader that splits on every space and judges word 2 and word 3 apart still tells a fourth word from a
half; what shape A changes is only that today's *split at the first space, the rest one sum* stops being
the parse (about 10 lines in `index_source.hero:96-114`, a module at 284 of 300). **This does not weigh
against A**; what weighs is elsewhere: a released compiler asks an index for exactly three addresses,
`<name>/versions`, `<name>/<version>/list` and `<name>/<version>/files/<path>` (`git grep -n
'address.under('` over `compiler/fetch`: `index_source.hero:77`, `:213`, `index_files.hero:66`, and no
other), so **a fact the service adds later belongs at a new address, never on the `versions` line**,
where it reaches no released compiler and breaks none. And since an entry's name is lowercase letters,
digits and `_` starting with a letter (`compiler/module/entry_name.hero`, `shaped`), a log's objects
under a name starting otherwise (`_log/`, say) can never collide with a package's folder, on R2 or in a
`file://` folder alike.

**What a signed `file://` index needs in the goldens.** Both signatures required means every one of the 82
cases that serves a sum, and every test of `fetch/` that uses `made_index.hero`, needs a head signed by a
key the client trusts, or an exemption. Three routes, each priced:

1. **Test keys named by the environment** (Q7 (d)'s environment route): the golden harness sets the key's
   variable per case, the indexes carry heads signed once by a signer outside the compiler (the
   service's, in Rebel, or a tool of the harness), committed as fixtures; LMS state is no concern for a
   test key, a leaf reused in a fixture being harmless where no secret is at stake, but **a client that
   keeps the last head (Q3) must start each case with no state**, or a case's outcome depends on the case
   before it. Cost: a fixture per case (82 heads, two signatures each), the harness's per-case
   environment, `made_index.hero`'s two signers (§ 4). It tests the path every user takes.
2. **`file://` exempt, told on stderr as a `path` is**: no fixture moves but the sums, and nothing in the
   goldens ever exercises a signature, an inclusion proof or a consistency proof; the verifiers are then
   held only by the compiler's own tests (the NIST vectors). What it lets through: any `file://` index,
   a network mount or a folder a tool wrote, is trusted unsigned; the user's own folder is already the
   user's trust, as a `path` entry is (panel 235's R6).
3. **The production keys compiled in, and the goldens signed with them**: refused by construction, since
   no test may hold a production LMS private key or spend its leaves.

My recommendation is (1), the only one where the goldens test what the user runs; (2) is the conservative
route and is recorded as such. **R19's *"the fingerprint's algorithm, as the sum of a fixed tree"***
(panel 235) is honoured by moving every golden sum in the commit that changes the algorithm: the fixed
trees stay, their sums move, and the 52 distinct sums of `tests/golden/fetch` are the vectors the
service's generator must reproduce byte for byte (§ 8).

### 7. Feature 974 (Q8): what a publish-time build runs, and where

**What the compiler already does, measured by the critic and read in the code**: `heroes check` asks clang
nothing (`grep -c -E 'clang|probe' compiler/cli/check.hero` prints **0**, at 454 lines), and every `build`,
`run` or `test` that compiles the module holding an `extern` group refuses a wrong width, reached or not.
**So a publish-time build is a `heroes build` of a program that `use`s every module of the version
holding an `extern` group**, emitted and compiled by clang and never run (nothing of the package runs,
which answers 00-shared § 6's question 5 for the client side: clang compiles the package's headers, as
every consumer's first build already does). In the compiler that is about 40 to 80 lines in the verb
that publishes (enumerate the modules holding a group, write the synthetic root, build it, report each
refusal with its module): an estimate, unwritten, reusing the build path whole.

**`check` keeps panel 237's R4**: 974 moves the moment a refusal lands (before the publish rather than at
a consumer's first build), and putting clang into `check` would move it for every program at panel 237's
measured price (about 4.2 times a two-line program's `check`, its synthesis lines 89 to 94, read).

**Where**: the author's machine judges one platform, the one it runs on, so a binding wrong on Windows
alone publishes from a Mac. Only (c), a CI building each version on its legs, or (b), the service
building on its own platform (one), widens it; (d) records it. **The record is cheap and breaks
nothing**: a file at a new address beside the version, `<name>/<version>/built` say, holding the
platforms where it built, is read by no released compiler (the three addresses above), so it can land
with the service and be read by a later compiler, or by people, in a file no released compiler asks for.

### 8. 3223's home and code (Q1): held to one answer without pulling `compiler/` toward Rebel

The service, outside `compiler/`, must compute exactly as the compiler does: the listing (each file's two
hashes, two spaces, its name, sorted by the names' bytes), the `sum` (both hashes of the listing), and
the log's leaf and node hashes. **Two implementations of SHA-384 and SHA3-384 then live in the project**:
Rebel's in Heroes (`crypto/internal`, 149 + 91 and 247 + 72 lines by 00-shared's `wc -l`), the compiler's
own (route (a): C beside `parts/sha256.c`). Held to one answer by data, never by shared code, so
`.claude/rules/rebel.md:19` stands: (i) both held to FIPS 180-4's and FIPS 202's vectors and to
`hashlib` (my C prototype: 4,318 digests, identical); (ii) **the golden fixtures as the shared vector**:
the service's generator run over every fixture tree of `tests/golden/fetch` must write the same `list`,
`versions` line and `sum` the goldens hold, byte for byte, a check Rebel's pipeline or the net runs;
(iii) a leaf-hash and tile vector set written once from RFC 6962's definitions and asked of both. None of
it makes the compiler use Rebel.

**A cost the proposal does not name**: tiles, signed notes and checkpoints of C2SP (`tlog-tiles`,
`signed-note`, `tlog-checkpoint`) are written for SHA-256 trees, and their tiles are binary (32-byte
hashes back to back; read from the C2SP text, a question for the historian, not re-read here). A tree
whose nodes are SHA-384 and SHA3-384 (*5c*'s *"the log's tree"*) and heads signed by LMS and ML-DSA-87
are read by no existing tool or witness, so the client's proof code is written from the RFCs with no
interoperable implementation to be held to. And the compiler has **no door that hands a file's bytes to
Heroes** (`runtime/hero_compiler.h`'s 22 declared functions, `grep -E '^[A-Za-z].*\bhero_[a-z_0-9]+\('`, lines 37 to 236; the file returns a key, facts, a SHA-256 digest, symbolized text, never a file's bytes): a
binary tile, key or signature needs one (a `hero_file_hex` returning hexadecimal text, about 20 lines of
C) or the service serves them as text.

### 9. The publisher's half (Q1b): a verb, priced

If a version reaches the service by a `heroes` verb (CLAUDE.md § 10), it is an 18th row of
`compiler/cli/table.hero` (17 rows, lines 275 to 375, none publishes; the table at 486 lines) and a module
of its own, an estimate of 250 to 400 lines: refuse a catalogue holding a `path` entry (panel 235's R6, a
reading of `catalogue.entry`), make the listing and the sum (`fingerprint.listing` exists), run 974's
build (§ 7), upload through `curl` as `compiler/fetch/transport.hero` (451 lines) already fetches, and
read the publisher's credential. **The credential from the environment** is an existing input class
(`cli-surface.md:103`); a token file under the user's home is a fifth class (`:124`). One robustness point
the code must keep: a token passed on `curl`'s command line is readable by every process of the machine
(`ps`), so it goes through `curl`'s `--config` on stdin or a header file of mode 0600, never argv.
**R20, *"the index applies C3's refusals at publish"***, belongs to the service, which is the only place a
refusal cannot be skipped; the verb applies the same refusals first so the publisher learns them before an
upload, and the service's are the authority. **No golden can test an upload against a `file://` index**:
a verb that publishes is tested by its packaging against a folder and by its protocol against a service,
which the net does not run today.

### 10. Two design.md sentences the briefs do not name, which the proposal moves

- **design.md §1.11** (`sed -n 590,605p docs/design.md`, line 598): *"The compiler checks every placed
  tree's fingerprint with the runtime's SHA-256 door and never with a package's code, so no package
  verifies itself."* Every route of Q5 moves its *SHA-256*; route (a) keeps *the runtime's door*, route
  (b) makes it the compiler's Heroes, route (c) the system's library. Its second half, *never with a
  package's code*, is what `.claude/rules/rebel.md:19` serves and what § 8 keeps.
- **design.md §3.5** (`sed -n 994,1004p`, lines 996 to 1002): *"`heroes.toml` holds ... the address of the
  index the verbs read, and nothing else"*, and the catalogue's admission rests on its falsifier,
  which *"holds only where ... every source is checked against its fingerprint"*. So 00-shared § 3's
  *"the phrase is the rule's alone"* is true of the spec and not of design.md: a head kept in the
  catalogue (Q3 (ii)) moves design.md §3.5 as well as the rule; and **the build's recheck is
  load-bearing for that falsifier**, which is why Q5' cannot simply be dropped.

## Custody

**The route I would recommend, from the client's code alone: HSS with two levels (RFC 8554 § 6), its top
tree kept offline in a hardware module that keeps the counter (SP 800-208 § 8.1, as 064 quotes it), the
bottom trees generated and signed in reserved batches (§ 7 and `hash-sigs`' reservation, as 064 reads
them), one bottom tree signing the heads.** What it rests on, measured here: plain LMS verification is
132 lines of Heroes code (my prototype, `8 of 8` against NIST's SP 800-208 vectors), and HSS adds a loop
over the levels and one signed key's parsing, an estimate of 30 to 50 lines, so the client pays almost
nothing for a hierarchy that lets a bottom key be replaced by a signature of the top key rather than by
a release of `heroes` (Q7 (c)), and keeps the one counter that must never move backwards in a device
the author touches only when a batch of bottom trees is made. What it costs the author: one device that
keeps a monotonic counter and does not export the key (a purchase, or a rented cloud key service if the
historian finds one that signs LMS, which I did not search), a ceremony each time a batch is made, and a
written recovery procedure for a lost device: a second top key the clients already trust (SP 800-208
§ 7's *several keys the clients accept*), since a copy of the first is forbidden. ML-DSA-87 is
stateless, so its key may live with the signer of the heads, beside the bottom LMS tree. **SLH-DSA
(Q6 (d))** would remove the counter altogether; its verifier is larger than LMS's (FORS, WOTS+ and a
hypertree; not written here, a question), and it turns the author's *3a*, so it is recorded only as what
the author could choose. **A file on a machine of the author's** is refused by SP 800-208 § 9.1 as 064
quotes it, and **a CI runner** keeps no counter between runs that I know of (a question, unsearched).

Housekeeping, as the coordinator asked: my scratch files went first to the session's scratchpad, outside
the repository's root, against CLAUDE.md § Hard stops; **moved with `mv` into my copy's git-ignored
`build/p274-ce/` at 02:33:05 on 2026-12-21** (`date` before and after the move), the scratchpad folder
`ce/` then removed, and every file since written there or under `p274/` in my copy. The timing scripts'
temporary files were made by `mktemp`, in the system's temporary directory, until that move; they write
inside `build/p274-ce/` since.

## The seat's output

- `verdict`: **object**
- `section`: design.md §1.1 (the ceiling) and §1.7 with Part 5 (no core construct: none added, so no
  veto); design.md §1.11, line 598, and §3.5, lines 996 to 1002, are the sentences the proposal moves;
  CLAUDE.md § Precedence for weighing the build path's price (rank 5) under robustness (rank 3). The
  objection to an unpriced build path is not a design.md rule: design.md does not cover a hash route's
  cost, so it rests on CLAUDE.md § Verification's *never slow the compiler down* and the measurements.
- `implementation_cost`: the client, about **1,150 to 1,850 lines of Heroes and 200 to 250 of C**
  (stage 1 about 850 to 1,350 and 180 to 230; stage 2 about 300 to 500 and 20), all in new modules
  (`compiler/verify/` and new modules of `compiler/fetch/`), since `module/packages.hero` (299 of 300),
  `module/catalogue.hero` (298), `fetch/staging.hero` (285) and `fetch/index_source.hero` (284) are at
  the ceiling; plus 310 to 430 lines reached only by tests (signers for `fetch/made_index.hero`, 69) and
  290 to 480 if a verb publishes (`cli/table.hero`, 17 rows). Measured parts: LMS verify **157**
  `code_lines` (`p274/lms/lms.hero`, 8 of 8 NIST SP 800-208 vectors), SHA-256 over bytes **31**, SHA-384
  and SHA3-384 in C **136 to 189** (`p274/c/`, 4,318 digests identical to `hashlib`), object 4.8 to 5.8 KB at
  `-O0` carried by **every** program (`nm` of `hello`: no dead-stripping today). The rest are estimates,
  § 1's table. The goldens: **580 lines in 444 files** move under A, C or D alike (82 of 120 `fetch`
  cases; 67 files under `tests/golden/check/`).
- `needed_for_self_hosting`: **no**. The compiler compiles itself with none of it; it enters by the
  author's decisions of 2026-12-10 on 3237 and panel 270's R3, not by the closure list.
- `argument`: No construct of the language moves; the client fits one person, in new modules. My
  objection is the build path. Line 2's *"sums, listings and the log's tree are SHA-384 and SHA3-384,
  both checked"* names no route, and the one implementation the record holds (064's) is Heroes:
  carried to R7's recheck, about +40 s on every `check` of a program using Rebel at `-O0`. Measured
  here with the hashes in the runtime's C: `add` 1.16 times today's (Heroes: 9 times), the recheck
  +1.83 s, about +0.6 s with SHA-256 dropped. So: route (a) for every file, listing and tree hash, the
  full two-hash recheck (h), defect 3320's pass removed, and the verifiers in new modules.
- `prediction`: at M-delivered-toolchain's tag, the verification code that has landed in `compiler/`
  (signature verifiers, any sponge written in Heroes, the log's proofs, the kept head; not the C hashes,
  not `test` blocks, not test-only signers) measures inside § 1's range for the stages that landed by
  `tests/harness/suite_layout.hero`'s `code_lines`: **stage 1 alone 850 to 1,350, both stages 1,150 to
  1,850**, every line in a module that did not exist at `6ba5b3d4f`. Outside that range, my scaling
  from the LMS prototype was wrong.
- `condition`: I move to **approve** when the resolution writes: (1) every file, listing and tree hash
  in the runtime's C (route (a)), or, if Heroes, a measured `check` of a placed Rebel tree under 1 s
  above today's at the compiler's default level; (2) Q5' answered (h), or (f)-bound with its one hole
  named, and (f)-unbound and (g) refused; (3) defect 3320's third pass removed in the same change; (4)
  the binary objects' route (a bytes door, or text served); (5) `made_index.hero`'s signers, or the
  `file://` exemption with what it leaves untested. I move to **veto** if writing the verifiers is made
  to need a new form of the language (a wrapping operator, a byte-string type, a `u64` that does not
  abort): my LMS prototype needed none, and ML-DSA-87's arithmetic fits an `i64` (`q` < 2^23).

## Commands

All in my copy, `.claude/worktrees/274-compiler-engineer/`, unless named; stage 3 is `heroes-3`.

- `date`; `git log --oneline -1`; `git status --short`; `uptime`; `sysctl -n vm.loadavg`; `pmset -g assertions`
- `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`; `./heroes build compiler/main.hero -o heroes-2`;
  `./heroes-2 build compiler/main.hero -o heroes-3`, each under `/usr/bin/time -p`, in the background, `--version` after each
- `grep -n -E '^#+ ' docs/design.md`; `sed -n 176,192p`, `427,445p`, `3651,3788p`, `3532,3560p`, `590,605p`, `994,1004p docs/design.md`
- `find compiler -name '*.hero' | wc -l`, `xargs cat | wc -l`, per folder; `wc -l` of each file cited
- the layout suite's `code_lines` reproduced with `awk` over each cited module; `grep` of `DECIDED` in `tests/harness/suite_layout.hero`
- `sed -n` of `compiler/module/fingerprint.hero`, `packages.hero`, `placed_beside.hero`, `fetch/index_source.hero`,
  `index_files.hero`, `staging.hero`, `placing.hero`, `made_index.hero`, `entry_name.hero`, `cli/sha256.hero`,
  `runtime/parts/sha256.c`, `runtime/hero_compiler.h`, `runtime/runtime.c`, `cli/clang_jobs.hero`, `cli/value_run.hero`
- `git grep -c 'sha256-' -- compiler`; `git grep -l/-h -E 'sha256-[0-9a-f]{64}'` and `-E '^[0-9a-f]{64}  '` over `tests/golden` and its groups; `find tests/golden/fetch -mindepth 1 -maxdepth 1 -type d | wc -l`
- `git grep -n 'address.under(' -- compiler/fetch`; `git grep -n -E 'dead_strip|gc-sections' -- compiler runtime`; `grep -c -E 'clang|probe' compiler/cli/check.hero`
- `find rebel/library/0.1.0/files -type f | wc -l` (2,142), `-type l` (0), `stat -f %z` summed (52,163,117)
- `cp -c -R rebel/library/0.1.0/files p274/ridx/rebel/0.1.0/files`; `python3 -I build/p274-ce/tools/listing.py` (the sum `sha256-7866522b...a0`)
- `../heroes-3 add rebel -C rapp`; `heroes add tiny` over `p274/tidx` with and without a third field (exit 1 `index_refused`, exit 0)
- `build/p274-ce/tools/alternate.sh ../heroes-3 check 8 ...` and `build 7 ...` (placed against `path`)
- `p274/c/strong.c`, `strong2.c`, `rate.c`, `sha256copy.c` compiled at `-O0`, `-O2`, `-Os`; `size -m`; `cmp` against `hashlib` (`build/p274-ce/tools/strong.py`); `build/p274-ce/tools/rates.sh 6 ...`
- `p274/hello`: `../../heroes-2 build main.hero -o hello`; `nm hello | grep -i sha256`
- `gh api repos/usnistgov/ACVP-Server/contents/gen-val/json-files` and its `LMS-sigVer-SP800-208` files (GET, public)
- `python3 -I build/p274-ce/tools/vectors.py`; `heroes-2` then `heroes-3` `check`, `fmt --in-place`, `build`, `test` of `p274/lms/main.hero`; `./lmsrun3`
- `openssl version`; `openssl list -signature-algorithms`, `-all-algorithms`, `-public-key-algorithms` (also `openssl@3.5`, `@3.6`)
- the prototype compiler: `cp -c -R compiler runtime seed vendor build/p274-ce/proto/`, its `runtime/parts/sha256.c` changed, `./heroes-3 build compiler/main.hero -o heroes-proto` there (twice: the first refused by `-Werror,-Wsign-conversion`), `nm heroes-proto`
- `build/p274-ce/tools/two.sh ../heroes-3 .../heroes-proto check 8 ...`; `build/p274-ce/tools/adds.sh ... 4 ...`
- `mv` of the scratchpad's `ce/` into `build/p274-ce/` (02:33:05)

**Not run, and worth running**, none paid: ML-DSA-87's verify path in Heroes held to ACVP's
`ML-DSA-sigVer-FIPS204` (a lane's day, not a seat's); the recheck and the adds on a still machine by the
latency instrument's `compare`, stock against the route (a) prototype; the prototype rebuilt with the
SHA-256 dropped rather than kept beside, so the *arithmetic* rows of § 2's route table become
measurements. The spec's real price of shape A or C (`measure --refresh`) is the spec-warden's and paid.
