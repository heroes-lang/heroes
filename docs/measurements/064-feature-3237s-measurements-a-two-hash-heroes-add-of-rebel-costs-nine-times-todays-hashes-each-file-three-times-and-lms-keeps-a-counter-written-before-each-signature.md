# 064: feature 3237's measurements: a two-hash `heroes add` of Rebel costs nine times today's, hashes each file three times, and LMS keeps a counter written before each signature

Measured 2026-12-15 and 2026-12-16 by the TOOLCHAIN sessions, M-delivered-toolchain step 4, for the sitting that will rule feature 3237 (https://github.com/heroes-lang/heroes/issues/3237), whose origin, the author's *4a* of 2026-12-10, takes the feature to that sitting *its measurements first*. The results were posted first as the issue's first comment, on 2026-12-16 at 14:17 (https://github.com/heroes-lang/heroes/issues/3237#issuecomment-7772018102); this file is that comment, its sections below as posted, with the provenance the comment left out, so that the record stands in the tree. **The working files are gone**: the scripts, the timing logs and the prototype stood in `.claude/worktrees/m3237-scratch/` and `.claude/worktrees/m3237-proto/`, which git ignores, and were removed on the author's word on 2026-12-16 at 19:15; every number below keeps the command that produced it, and none can be read again from a log.

## Provenance

| what | value |
|---|---|
| the machine | this Mac: Apple M3, 4 performance and 4 efficiency cores, fanless; macOS 27.2.1; Apple clang 21.0.0 |
| M1 to M3 | 2026-12-15, at a99310e6b, from 05:14 to 05:18 |
| the rest | 2026-12-16, at 8a1507c92: its compiler built from the seed in three stages from 12:43:00 to 12:49:25 (stage 1 `sources 6a6f271f7d98b0d9`, stage 2 `3ad2fb9a77a2b73a`, stage 3 `4453c46702bc1d88`, the tree's key by `.claude/hooks/provenance.py`'s `tree_sources`), stage 3 the compiler of every number |
| the hash rate at `-O2` | `hashrate`, a program of four modes over the 2,142 files, built by that stage 3 with `-O2` (3,766,312 bytes); the series from 12:53:09 to 12:55:21, load 3.04 at its start and 2.87 at its end, sleep held off (`pmset -g assertions`: `PreventUserIdleSystemSleep 1`), nothing but the editor and WindowServer above 3 % of a core |
| the hash rate at `-O0` | the same program built with no `-O`; the series from 13:28:02 to 13:33:53, right after the adds' |
| the adds | the series from 13:12:53 to 13:28:02, load 1.69 at its start and 1.96 at its end, nothing else running |
| the prototype | a worktree at 8a1507c92, never committed (`.claude/rules/rebel.md`: the compiler takes nothing of Rebel), built by the stock stage 3 at `-O0` as `sources 16608a515ce79358`: Rebel 0.1.0's `crypto/internal` SHA-384 and SHA3-384 copied in as `compiler/module/proto_*.hero` and called beside every SHA-256 call of `fingerprint.hero`, `index_files.hero` and `index_source.hero`, each answer held to 193 characters; checked at 13:00 to print SHA-384 and SHA3-384 identical by `cmp` to Python's `hashlib` over the 2,142 files and 15 inputs of `a` at the lengths where the padding changes case (0, 1, 103 to 105, 111 to 113, 127 to 129, 207, 208, 255 and 256 bytes), 2,157 lines each |
| the hash passes counted | from 13:42 to 13:49: a variant of the prototype printing one line to stderr per call, naming its caller; one add, exit 0 |

The sections below are the comment's, in the order of the issue's questions for the sitting.

## Whether a SHA3-384 sum beside the SHA-384 one leaves the NSA's profile

Not measured, and not read again: still the sitting's question.

## Whether the file hashes are the runtime's C or Heroes

The hash rate over Rebel 0.1.0's files at a99310e6b, 2,142 files and 52,163,117 bytes (2,139 at c58b034d4, the issue's reading). A program reads each file and hashes it, `/usr/bin/time -p ./hashrate <mode> files.txt`; a noise floor of `read` alone first; then rounds of the five modes interleaved, so a drift of the machine reaches every mode alike, round 0 discarded, and a run whose `real` stands more than 0.1 s above `user` plus `sys` discarded as waiting (`tests/harness/latency_clock.hero`'s rule): none was.

| mode | best `real`, program at `-O2` | best `real`, program at `-O0` |
|---|---|---|
| read only, nothing hashed | 0.75 s | 1.51 s |
| SHA-256, the runtime's C, today's (`hero_file_sha256`) | **0.18 s** | **0.76 s** |
| SHA-256, Rebel 0.1.0's `crypto`, Heroes | 2.10 s | 11.32 s |
| SHA-384, Rebel 0.1.0's `crypto`, Heroes | 1.82 s | 15.79 s |
| SHA3-384, Rebel 0.1.0's `crypto`, Heroes | 5.84 s | **27.10 s** |

At `-O2` the best of 10 kept runs each, the floor's spread 0.03 s; at `-O0` the best of 5, the floor's spread 0.37 s. **The `-O0` column is the one a user meets**: README.md builds the compiler with clang and no `-O`, then `heroes build compiler/main.hero`, whose default is `-O0`, and the GitHub Release attaches no binary. Arithmetic on these: with the reading taken away, SHA-384 and SHA3-384 in Heroes cost about **40 s a pass** over Rebel at `-O0` (about 6.2 s at `-O2`), against 0.76 s for today's C hash with the reading included. Not measured: SHA-384 and SHA3-384 written in C, since no such implementation is in the tree or in `ext/`.

## The shape of a `sum` holding two hashes, spec § 1's change, and what it moves

**Where today's sums stand.** At a99310e6b, `git grep -l 'sha256-'`: 350 files under `tests/golden`, 211 of them under `tests/golden/fetch`; 243 under `docs/panel` (records, never rewritten); `compiler/fetch` 8, `compiler/module` 7, `tests/harness` 5, `tests/emission` 3, `seed/heroes.c` 1, `rebel/examples` 6, `rebel/library` 5, `site/src` 2, `docs/roadmap` 2, `docs/measurements` 1, and the spec 1, its three `sum = "sha256-..."` lines (48, 54, 58). At 8a1507c92, the sealed held-out suite left out: 144 distinct full sums (`sha256-` and 64 hex digits) in the tree; under `tests/golden/fetch`, 242 occurrences in 211 files, 240 of them full sums, in **82 of the 120 cases** (90 in `versions`, 69 in `expected`, 40 in `before.toml`, 10 in `heroes.toml`, 2 in `ledger`); full sums in the other goldens, `check` 69 in 67 files, `run` 36 in 32, `full` 4 in 3. **Listing lines** (64 hex digits, two spaces, a name), which a grep for `sha256-` cannot see: 632 lines in 127 files, 99 of them under `tests/golden/fetch` (98 `list` files); 4 more files are in the sealed suite and were not opened. Rebel's 74 catalogues name every package by `path` and none holds a `sum`, so a two-hash sum moves none of them; 140 catalogues in the tree hold `sum =`; 2 goldens quote the words of `catalogue.hero:335`.

**The spec's price**, `heroes measure` on the spec with each shape written in, the maximum of the vendored tables (`cl100k_base`): unchanged 11,206; shape A, `sum = "sha384-<96 hex> sha3-384-<96 hex>"`, 11,446, **+240**; shape C, the same pair in base64, 11,395, **+189**. **A lower bound**: the reader's own tokeniser needs an API key the session did not have, so the binding count is unrun.

**A survey by an agent, read and not re-run**: shape B, two keys, +235 to +260; shape D, one prefix and 192 hex digits, +231 to +255. The length of one sum and of one listing line: today 71 and 66, A 209 and 195, B 192 and 195, C 145 and 131, D 208 and 194. The code lines that move: A, C and D 20 to 23 lines in 6 files, B 55 (or 79 in 20 files). The precedents: SRI and npm check the strongest algorithm and any of its digests, pip any, Portage all it supports (GLEP 74 any subset), apt all that both sides know; Nix, Cargo and Go hold one. None of them makes a second hash mandatory for 5c's reason. The agent's recommendation, a recommendation: **A**, both halves required and in that order, keeping the `sum` key (panel 270's R3), hexadecimal (panel 235's R6) and the index's parse at the first space; C if the reader's tokeniser prices hex much higher or a listing's size matters. Why panel 235 chose hexadecimal over base64 it found no record of: a question.

## Where the signer runs and how it keeps LMS's state (read, not run)

Read on 2026-12-16: NIST SP 800-208 (October 2020; pages 1, 2, 13, 22, 23, 28 to 30); RFC 8554; cisco `hash-sigs` at `77688282`, its `read.me`.

- **The state is a counter.** RFC 8554 § 5.4.1: *"Before releasing the signature, the leaf number q in the LMS private key MUST be incremented ... If the LMS private key is maintained in nonvolatile memory, then the implementation MUST ensure that the incremented value has been stored before releasing the signature."* In `hash-sigs` the part kept in secure storage is 48 bytes, *"an 8 byte count of the number of signatures generated so far, 8 bytes of a compressed version of the parameter set, and 32 bytes of 'seed'"*, only the count updated; the tree is rebuilt in memory at each load.
- **Written before the signature exists.** `hash-sigs`: *"the signature is not released to the application (actually, not even generated) unless that function claims success"*, the function being the application's writer of the new state; a reservation advances the counter by N in one write, and the leaves not used *"will still be considered used"*.
- **Where the signer runs, by the standard.** SP 800-208 § 1: *"key and signature generation be performed in hardware cryptographic modules that do not allow secret keying material to be exported, even in encrypted form."* § 8.1: modules validated to FIPS 140-2 or 140-3 Level 3 or higher, and *"the cryptographic module shall increment the leaf index of the private key ... and shall store the incremented leaf index value in nonvolatile storage before exporting a signature value or accepting another request to sign a message."*
- **A file is not enough.** SP 800-208 § 9.1: *"With many operating systems, simply writing the update to a file is not sufficient because the write operation will be cached"*; hardware monotonic counters *"may be very helpful"*. RFC 8554 § 9.2 says the same of the file system's and the disk's caches.
- **No copy as a backup.** SP 800-208 § 7: copying the private key *"would create a risk of OTS key reuse"* and exporting it is prohibited; instead, several keys the clients accept, or HSS with its top tree in one module signing the bottom trees of several.
- **SHA-256/192's identifiers**: SP 800-208 § 4.2 lists `LMOTS_SHA256_N24_W1` to `W8` and `LMS_SHA256_M24_H5` to `H25` with their numeric identifiers **"TBD"** in that text; where they were assigned since is a question, unread.
- **Whether the log's record of spent leaves holds it: a reading, for the sitting.** `q` is the first field of every LMS signature, in clear (RFC 8554 § 3.3), so an append-only log of signed heads is a public record of every `q` spent, and a client that keeps the last `q` it saw can refuse one that does not grow: it **detects** a reuse, or a signer restored from an old copy. It does not **prevent** one, since a signature exists before the log holds it; the counter in the module, written before the signature leaves it, stays the state.

## The time of `heroes add` over Rebel with one hash and with two

**The index**: Rebel 0.1.0 as a static index on disk, in the layout `compiler/fetch/index_source.hero` reads, served by `file://`; `heroes add rebel --index file://<folder> -C <a fresh folder>`. **The two-hash compiler is a prototype, never committed** (the compiler takes nothing of Rebel): today's compiler with Rebel 0.1.0's SHA-384 and SHA3-384 copied in, computed beside each SHA-256 call on the fetch path (the listing as written, each file as it lands, a tree's fingerprint), checked first to print the same digests as Python's `hashlib` over the 2,142 files and over 15 inputs at the lengths where the padding changes case. Both compilers are built at `-O0`: the stock one is the stage 3 itself, and the prototype was built by it. Both adds exit 0, write the same `sum` line, and place trees identical by `diff`.

**The series**: rounds 0 to 5, each a stock add and a prototype add into fresh folders, the order inside a pair alternating, round 0 discarded. The waiting rule was fixed before any kept run: an add starts 2,142 `curl` processes and waits on them (round 0's stock add: `real` 15.24, `user` 6.41, `sys` 5.44), so the 0.1 s rule above would discard every add; a run is discarded instead where its gap, `real` less `user` and `sys`, stands more than 0.5 s above its compiler's median gap.

| compiler | kept `real` | discarded | **best** |
|---|---|---|---|
| stock, SHA-256 in C | 15.06, 15.25, 15.08, 15.25, 15.40 | none | **15.06 s** |
| prototype, + SHA-384 and SHA3-384 in Heroes | 135.52, 135.73, 135.58 | rounds 4 and 5 (gaps 4.47 and 4.44, median 3.52) | **135.52 s** |

**One add of the whole of Rebel goes from 15.06 s to 135.52 s, about 9 times.** The prototype keeps the C SHA-256 beside the two, so it overstates a two-hash add by at most three passes of 0.76 s (arithmetic).

**Why 120 s and not 80, counted**: a variant of the prototype printed one line per hash call, naming its caller, and one add printed **6,426 file hashes, three times 2,142**, and 3 of the listing. The passes, read in the code: each file as it lands (`index_files.hero:68`), the staged tree whole (`staging.hero:139`), and the placed tree whole again (`build_list.hero:90`, then `placing.hero:49`), a tree the same run has just staged, checked and moved. 3 × 40 s ≈ 120 s, arithmetic, against the 120.46 s measured. Today's compiler pays the same three passes of its C hash, which is why nobody saw the third: filed as defect 3320, an `improvement`. Without the third pass a two-hash add would cost about 80 s more than today's rather than 120: arithmetic, unmeasured.

## The size of an ML-DSA-87 verifier in Heroes

Not measured in Heroes. **A yardstick in C** (2026-12-15): the verify path alone of each reference implementation, a `main` that calls only the verify function, dead-stripped at `-O0`, the functions `nm` lists as kept and their lines holding code.

- **ML-DSA-87**, pq-crystals `dilithium` `ref/` (mode 5, FIPS 204 per its README), commit `d35ba3fe5449bee3e6d43e1f296c3ca818bd36be`: 62 functions, **891 lines**, of them 391 the Keccak and SHAKE of `fips202.c`, so **500 without the hash**; `__text` 7,332 bytes and `__const` 1,296 at `-Os`.
- **LMS/HSS**, cisco `hash-sigs` `77688282cbfc0070f5355efeae8d2ea2f57b9168` with its portable SHA-256: 28 functions, **398 lines**, of them 93 the SHA-256, so **305 without the hash**; `__text` 3,752 bytes and `__const` 672 at `-Os`. `hash-sigs` names no SHA-256/192 parameter set; that verify path differs by the output length `n` = 24 and its parameter codes, a reading of the standard and not a measurement.

Rebel already holds SHA-256, SHA3 and SHAKE256 in Heroes, so the hash halves are written; the compiler takes nothing of Rebel, so whether it gets its own copy is the sitting's.

## How `heroes` holds the trusted public keys and how a key is rotated

Not measured: still the sitting's question.

## Since

The third pass M5 counted, `placing.hero:49` hashing a tree the same run has just staged, checked and moved, is defect 3320 (https://github.com/heroes-lang/heroes/issues/3320), filed 2026-12-16 as an `improvement`: today it costs about 0.76 s of a 15.06 s add, and with two hashes written in Heroes about 40 s of 135.52 s, both arithmetic on the numbers above.
