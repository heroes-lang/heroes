# Panel 274, the log's builder: the two-hash tree, the two-hash fingerprint, the signed head, the kept head

Written as I went, from 03:22 on 2026-12-21 (`date` read `Mon Dec 21 03:22:18 CET 2026`), in my copy
`.claude/worktrees/274-build-log/`, detached at `6ba5b3d4f`, `git status` clean, `build/` absent at the
start. Asked by the coordinator after the critic's second pass (R1, R4, R6, R11, R17): build the parts of
the resolution no seat built, each with its tests, so that `.claude/skills/panel/SKILL.md` step 3c's
*"a route that does not build is not adopted"* can be applied to them. Nothing here was timed as a claim
about the compiler's speed; every duration is labelled as taken beside other work.

## Builds

Each stage its own background command, logs in my copy's `build/stage{0,2,3}.log`.

| stage | command | `real` / `user` / `sys` | load at start | `--version` second line |
|---|---|---|---|---|
| 1 | `clang -I runtime seed/heroes.c runtime/runtime.c -o build/heroes0` (03:22:26 to 03:22:44) | 18.77 total, 17.69 user, 0.44 sys (zsh `time`) | not read | `sources 6a6f271f7d98b0d9` |
| 2 | `./build/heroes0 build compiler/main.hero -o build/heroes2` (03:22:55 to 03:28:01) | 305.18 / 230.23 / 54.92 | 4.93 | `sources 66d3f5af643abfd2` |
| 3 | `./build/heroes2 build compiler/main.hero -o build/heroes3` (03:30:23 to 03:34:47) | 263.54 / 194.78 / 47.11 | 5.27 | **`sources 7054be7c6f54261f`**, the tree's key: every judgement below is stage 3's, copied to `./heroes` in my copy (git-ignored) so the write hook judges my files with it |

Everything I wrote is in my copy: the Heroes modules and the Python references in `p274log/`
(untracked, so the sweep keeps the copy), every output, case file and scratch binary under `build/`.
Line counts are `tests/harness/suite_layout.hero:1286-1301`'s `code_lines`, reproduced in
`build/code_lines.awk`; the `awk` gives `compiler/module/fingerprint.hero` 248 and the
compiler-engineer's `lms.hero` 157, the two counts that seat's report states, so it is the suite's rule.

## Part 1. The log's "both hashes" tree, defined and built (R4)

### The shape chosen: one RFC 9162 tree whose hash is the pair

**Definition.** `HASH(x) = SHA-384(x) || SHA3-384(x)`, 96 bytes, SHA-384's half first (shape A's order).
The tree is RFC 9162's § 2.1 with that one `HASH`: a leaf is `HASH(0x00 || record)`, a node
`HASH(0x01 || left || right)` where `left` and `right` are 96-byte pairs, the empty tree `HASH()`,
and the root, the inclusion proof (§ 2.1.3) and the consistency proof (§ 2.1.4) are RFC 9162's,
unchanged, with 96-byte nodes. One root, one proof, one tile series.

**Against the alternative, two independent RFC 9162 trees (one SHA-384, one SHA3-384) whose two roots the
head carries.** Both are collision resistant if either hash is (the concatenation combiner, Boneh and
Boyen, historian H6, for the pair; for two trees, the surviving hash's tree still binds every leaf). So
the difference is not the cryptography, and I chose on four facts:

1. **The mistake that makes "both required" silent cannot be written.** With two trees, a client that
   checks the SHA-384 tree and forgets the SHA3-384 one still answers `true`, and nothing in its
   output says a half was skipped. With one pair-valued tree no 48-byte value is ever a node: code that
   computes one half alone cannot produce a value to compare with the root. Measured, not argued: the
   third deliberate mutant below (a node hash computed from SHA-384 alone, written twice to make 96
   bytes) disagrees with the reference on **15,972 of 24,613** verdicts.
2. **The checkpoint keeps C2SP's three-line body.** `tlog-checkpoint` (read from `C2SP/C2SP`'s
   `tlog-checkpoint.md`, saved in my copy's `build/ref-dl/`) gives the root ONE line; a second root
   would go into an extension line, which the same text calls *"NOT RECOMMENDED, as they are neither
   auditable by log monitors, nor signed in all signature algorithms"* and which its ML-DSA-44
   cosignatures *"don't sign"*. So with two trees a future witness would cosign one root and not the
   other. One 96-byte root is one base64 line of 128 characters.
3. **One proof, one index arithmetic.** Two trees are two proofs whose node indices must agree; a
   client that takes the two proofs at different sizes or indices is a bug class the single tree does
   not have.
4. **What two trees would buy, recorded so the author can choose it**: half the hashing per node (each
   half hashes 97 bytes, one block of SHA-384 and one of SHA3-384's 104-byte rate, where the pair hashes
   193 bytes, two blocks of each), and agility: one half can be dropped later without rebuilding the
   log, which the single tree cannot do (dropping a half means a new log). Neither is robustness: the
   hashing is a client's 2 × log2(n) nodes per proof, and dropping a half is the change 3237's *5c*
   refuses.

What both shapes share and what this definition leaves open: neither is RFC 6962's SHA-256 tree, so no
existing C2SP witness, monitor or tile client reads it (C2SP's tiles are *"8,192 bytes"*, 256 hashes
of 32 bytes; ours would be 256 × 96 = 24,576 bytes a full tile, an arithmetic, unbuilt).

### Built and tested

| file | what | `wc -l` | `code_lines` |
|---|---|---|---|
| `p274log/strong.hero` | SHA-384 and SHA3-384 in Heroes, from FIPS 180-4 and FIPS 202, and `pair` | 439 | 355, of which 137 are the four constant tables, one value a line |
| `p274log/tree.hero` | leaf and node hash, the root, inclusion and consistency verification | 200 | **136** |
| `p274log/text.hero` | splitting, decimal and hexadecimal for the drivers | 74 | 55 |
| `p274log/tree_main.hero` | the driver judging the reference's cases | 127 | 106 (a test instrument, not client code) |
| `p274log/py/constants.py`, `py/fill.py` | the tables from their definitions (cube and square roots of primes, the LFSR, the ρ walk) | | Python |
| `p274log/py/ref_tree.py` | the independent reference | | Python |

`strong.hero` stands in for route (a)'s C (the compiler-engineer's recommendation for every file,
listing and tree hash), so that the tree above it is built and held to `hashlib` today; at 355 it is over
the 300 ceiling and would land as C or split in two. The tree's own code is 136.

**The hashes against `hashlib`**: `strong_main.hero` digests 23 inputs at every padding edge (0, 1, 3,
55, 56, 103 to 105, 111 to 113, 127 to 129, 207 to 209, 239, 240, 255 to 257 and 1,000 bytes);
`py/strong_check.py`: **23 of 23 agree** (SHA-384 and SHA3-384). The first run read 20 of 23: my padding
had reserved 8 bytes for SHA-384's length, which is 16; the three lengths that cross byte 112 of a block
found it.

**The reference** (`py/ref_tree.py`, `python3 -I`) makes proofs by RFC 9162's recursive DEFINITIONS (MTH
§ 2.1.1, PATH § 2.1.3.1, SUBPROOF § 2.1.4.1) and verifies them by recursions over those definitions,
while `tree.hero` runs the ITERATIVE algorithms of § 2.1.3.2 and § 2.1.4.2: two methods, so agreement
is evidence and not a copy. Trees of **44 sizes**: 1 to 24, 31 to 33, 63 to 65, 127 to 129, 255 to 257,
511 to 513, 1,000, and four drawn from 300 to 999 (447, 678, 728, 769), records of 0 to 64 random bytes,
an empty record in each tree over 2. For each size: **every** inclusion proof (one per leaf) and
**every** consistency proof (from each size 0 to n), and for 8 sampled proofs of each kind, the
mutations: a bit flipped in a node, the first or the last node dropped, a node cut to 48 bytes (one half),
a random node appended, two nodes swapped, the proof read at another index, another leaf's path, a
wrong or foreign leaf, the size one up and one down, a flipped root, the index at the size and at -1;
for consistency, the path emptied, the first size one up and down, the sizes reversed, the second size
one up and down, a flipped old or new root. **The reference decides each mutant's verdict**; the
driver only compares.

`build/tree_main` (built at `-O2` by stage 3) over `build/tree_cases.txt` (42,521,061 bytes, 36,886
lines), from 03:37:33, load 5.28: `real 13.52 user 13.05 sys 0.06`, exit 0:

| verdicts | agree | differ |
|---|---|---|
| tree roots (Heroes `root_of` against the reference's MTH) | 44 | 0 |
| prefix roots (sizes up to 64, powers of two, n − 1) | 1,567 | 0 |
| good inclusion proofs, all accepted | 6,898 | 0 |
| good consistency proofs, all accepted | 6,942 | 0 |
| mutated proofs (9,162; the reference refuses 8,411 and accepts 751) | 9,162 | 0 |
| **all** | **24,613** | **0** |

**The 751 mutants the reference accepts are a finding, not noise**: 467 inclusion proofs read at a size
one up or one down, and 249 consistency proofs read at a second size one up, still verify, because an
RFC 6962 root does not commit to the tree's size (a proof for a leaf in a left subtree is the same path
in the next tree when the last node is a whole subtree). So a head must sign the size and the root
together, which the checkpoint does; a client never takes a size from anywhere else. The other 35: 34 are
consistency from the empty tree (a first size moved to 0, or a second size or new root changed while the
first is 0), which both verifiers define as consistent with every tree on an empty path, and 1 is a first
size moved up to equal the second (1 and 1, empty path, equal roots), a true statement. The Heroes verdict agrees on every one.

**The instrument can fail, measured**: three deliberately broken copies of `tree.hero` in
`build/mut-tree/` (the module in `p274log/` untouched), each built and run over the same cases: inclusion
with no root comparison, **243 differ**; consistency that never checks the old root, **243 differ**, every
one a `wrong_old` case; the node hash made of SHA-384 alone, **15,972 differ**.

**Its own tests**: `heroes test tree.hero` (with `strong.hero`'s), **3 tests, all passed**: a tree of
one leaf, a proof holding one half of a pair refused before it is read, the FIPS examples for `abc`.

### Part 1's files and sizes

| file in `p274log/` | what | `code_lines` | own tests |
|---|---|---|---|
| `strong.hero` | SHA-384 (FIPS 180-4) and SHA3-384 (FIPS 202), written from the standards, and `pair` | 355 (137 of them the constant tables `py/constants.py` derives and asserts) | 1 |
| `tree.hero` | leaf, node, root, inclusion and consistency verification | **136** | 2 |
| `text.hero` | splitting, decimal, hex, a proof's nodes (shared by every driver) | 55 | 0 |
| `tree_main.hero` | the case driver | 106 | |
| `py/ref_tree.py` | the reference, `hashlib` only, the RFC's recursive definitions (MTH, PATH, SUBPROOF) | 262 lines of Python | |

`strong.hero` against `hashlib` (`py/strong_check.py`) over 23 lengths around every padding boundary of
both hashes: **23 of 23 agree**. Its first run read 20 of 23 (lengths 112, 113 and 240 differ): I had
padded to 120 and reserved 8 length bytes where FIPS 180-4 reserves 16 for SHA-384; repaired before any
tree case ran.

## Part 2. The fingerprint under two hashes (R4, panel 235's R19), defined and built beside today's

### The definition

Today's (`compiler/module/fingerprint.hero`, 248 `code_lines`, read and not changed): one line per
regular file, `<sha256 hex>  <name>\n`, sorted by the names' bytes, the sum `sha256-<hex>` of that
listing, the name opening at byte 66.

**The two-hash listing**: one line per regular file under the package's root,
`<sha384 hex> <sha3-384 hex>  <name>\n`, sorted by the names' bytes, the name relative to the root with
`/` between its parts; so a name opens at byte **195** (`NAME_AT`: 96 digits, a space, 96 digits, two
spaces). **The sum**: `sha384-<hex(SHA-384(listing))> sha3-384-<hex(SHA3-384(listing))>`, both halves
over the SAME listing bytes, shape A, **209 characters** (asserted by the module's test). Each half covers
both columns of every line, so a file changed under one hash alone changes the listing and so the other
half.

**A tree placed by a `packages` line** keeps the version's listing at its root, `heroes.list`, as today:
that text is now this listing, and `held_to` is today's rule word for word with this sum (the kept
listing's sum where every other line of the tree is one of its lines; the tree's own otherwise, which no
entry's `sum` is). This is route (h)'s input: the build recomputes both columns of every file and holds
each line to the kept listing. **(f)-bound, R6's conservative route, is one more column**: each line
`<sha256> <sha384> <sha3-384>  <name>`, `NAME_AT` 260, the build reading only the first column of each
file; in this module that is the line format, `NAME_AT` and one more hash call. Not built; the sitting's
R6 question (which threat each answers) is not one a build settles.

### Built and tested

| file in `p274log/` | what | `code_lines` | own tests |
|---|---|---|---|
| `fingerprint_two.hero` | the walk (`hero_dir_scan`, as `compiler/cli/process.hero:275` walks), the two-hash listing and sum, `held_to`, and `today`, the same walk with the runtime's SHA-256 door, as the yardstick | **119** | 2 |
| `fingerprint_main.hero` | the driver | 61 | |
| `py/ref_fingerprint.py` | the reference (`hashlib`, `os.walk`), and the made trees under `build/fp/made/` | 130 lines of Python | |

The reference walks **every version tree any `tests/golden/fetch` case's index serves** (86 trees, 32
distinct golden sums, enumerated by the script from `idx/<name>/versions`, not listed by hand) and makes
five trees: `odd` (an empty file, a 300,001-byte random file, a binary file, a name with a space, a
non-ASCII name, `a.hero` beside `a/b.hero` and `a-b/x.hero` and `B.hero`, which byte order sorts apart),
and four trees placed as a `packages` line places them, from `kit/1.0.0` of the case
`fetch-a-packages-line-places-what-it-lists-and-the-modules-those-use`: 2 of its 5 files and the full
two-hash listing as `heroes.list`; the same plus an added file; the same with one bit of a kept file
flipped; the same with the kept listing's last line removed.

`build/fingerprint_main` (`-O2`, stage 3; built 03:52:51, `real 41.17`) over `build/fp/fingerprints.txt`,
from 03:53:36, `real 0.34 user 0.15`:

| comparison | agree | differ |
|---|---|---|
| today's algorithm by this module's walk, against the reference's | 86 | 0 |
| today's algorithm against the golden `versions` sum | 83 | 3 |
| the two-hash sum against the reference's | 86 | 0 |
| made trees: the two-hash sum against the reference's | 5 | 0 |
| the placed partial tree sums as its whole version | **true** | |

**The 3 golden differences are the fixtures', not the module's**: `add-a-hostile-listing` (`evil`),
`add-a-listing-refused` (`mismatch`) and `fixedbugs-2434-a-write-cut-short-takes-back-what-was-placed`
(`cut`), each a case whose `expected` is a refusal (`name_refused`, `index_refused`, `absent`) reached
before the sum matters; the reference's own algorithm reads the same 83 and 3, so the yardstick agrees
with the golden sums on every honest tree.

**The instrument can fail, measured**: a copy of `fingerprint_two.hero` in `build/mut-fp/` whose
`held_to` no longer leaves `heroes.list`'s own line out: `made: two = reference` reads **3 agree, 2
differ**, and *the placed partial tree sums as its whole version* reads **false**. Its own tests
(`heroes test fingerprint_two.hero -O2`, 03:55:12): **3 tests, all passed** (with `strong.hero`'s):
the empty listing's sum is `hashlib`'s, 209 characters; `held_to` over a held tree, a changed line and
an added line.

**Not measured here**: the hashing cost in the compiler. Every byte here is hashed in Heroes; the
compiler-engineer's route (a) puts the two hashes in C and his table prices it. The walk, the order, the
lines and `held_to` do not change with the route.

## Part 3. The signed head: a C2SP `tlog-checkpoint` inside a C2SP `signed-note`, both signatures required

### The rules, each from the text read

Read in my copy's `build/ref-dl/` (`gh api repos/C2SP/C2SP/contents/...`, raw GET):

- **The note** (`signed-note.md`): text, a blank line, then lines `U+2014, space, key name, space,
  base64(4-byte key ID || signature)`; the text is everything before the LAST blank line and ends with
  its newline. `note.hero` reads it strictly: at most 262,144 bytes (signed-note asks a verifier to
  accept 16 signatures, about 99 KiB in base64 at ML-DSA-87's 4,627 bytes) and 32 lines; no control
  byte but the newline; the U+2014 checked as its three bytes 226 128 148; a key name of printable
  ASCII with no `+`; canonical base64 only (`base64.hero`: a length that is a multiple of 4, `=` only
  at the end, the leftover bits zero); and two lines with one key name AND one key ID refused
  (tlog-checkpoint's *MUST NOT*).
- **A line of an unknown key is ignored** (signed-note's *MUST ignore*), so a witness's cosignature may
  stand beside the two; **a line of a known key that fails refuses the head** (signed-note's SHOULD,
  made a refusal); **a head with no verified line of either family is refused** whatever else it
  carries. Both are checked over the same text, independently, so the order of the lines is nothing.
- **The key ID** is signed-note's recommendation, `SHA-256(name || 0x0A || type || public key)[:4]`;
  neither LMS nor ML-DSA-87 has an assigned type byte there, so the type is `0xff` followed by an
  identifier, `lms-sha256-192` and `ml-dsa-87` (signed-note's rule for unassigned types). **These two
  identifiers are mine, a choice the sitting owns**: whatever it picks, a client and the signer must
  agree byte for byte, and the fixtures pin these.
- **The checkpoint** (`tlog-checkpoint.md`): exactly three lines, origin, decimal size, base64 root.
  `note.hero` refuses an extension line (the client knows none, and a signed line it ignored is one
  whose meaning it never checked), a size with a leading zero or over 18 digits, a root that is not 96
  bytes (the Part 1 tree's), and `head.hero` an origin not the index's, compared whole.

### Built and tested

| file in `p274log/` | what | `code_lines` | own tests |
|---|---|---|---|
| `base64.hero` | strict, canonical decoding (`compiler/` holds an encoder in `measure/bpe.hero:164` and no decoder) | 56 | 1 (11 assertions) |
| `note.hero` | the signed note and the checkpoint | **152** | |
| `head.hero` | keys, the keyring, `verify_fresh`, `verify_kept`, key IDs; the two verifiers behind `Schemes`, a record of two function values | **136** | |
| `lms.hero`, `digest.hero` | **the compiler-engineer's**, copied byte for byte from `274-compiler-engineer/p274/` (shasum equal to the originals), never edited | 157, 146 | 1, 1 |
| `mldsa_stub.hero` | **A STUB, NOT ML-DSA-87**: FIPS 204's sizes (public key 2,592 bytes, signature 4,627), and it accepts exactly `SHA-256(key || message)` followed by zeros. It proves nothing about a signature; the real verifier replaces it in one field of `Schemes` | 25 | |
| `head_tests.hero`, `keys_test.hero`, `fixtures.hero` | the tests, their helpers, and 30 notes and 7 proofs `py/ref_head.py` wrote | 5, 45, 85 | **9 (35 assertions)** |
| `py/ref_head.py` | an independent LMS signer (RFC 8554 and SP 800-208, `LMS_SHA256_M24_H5`, `LMOTS_SHA256_N24_W4`), its own verifier, the stub's signer, the notes, the tree's proofs | 299 lines of Python | |

The fixtures are real LMS signatures by two keys, A (key ID `71d5a42a`) and B (`086b8740`), 1,380 bytes
each, 14 leaves of A and 3 of B used; the good note is 8,256 bytes. `heroes test head_tests.hero -O2`
(03:55:12): **12 tests, all passed**, `real 4.24` (9 of them `head_tests`'s, the other three the copied
modules' and `base64`'s). What the 9 assert:

| the head | verdict |
|---|---|
| both good, and both good in the reverse order | accepted, its size and root read |
| **one signature alone**, LMS only and ML-DSA only | refused, `missing_signature` |
| **a wrong signature**: a bad LMS, a bad ML-DSA, the LMS signature of another head, the size altered after signing | refused, `bad_signature` |
| **an unknown key name** in place of the LMS key; another LMS key not in the ring | refused, `missing_signature` (the line is ignored, so the family is missing) |
| an unknown witness's line beside both good ones | accepted |
| a duplicate line, bad base64, non-canonical base64, no blank line, no signature, a control byte, an empty string, 262,145 bytes | refused, `note` |
| another origin, signed by both keys | refused, `wrong_origin` |
| an extension line, a 32-byte root, a size with a leading zero | refused, `checkpoint` |
| rotation and retirement | below, Part 4 |

**The tests can fail, measured** (`build/mutate_head.py`, each rule removed in a copy under
`build/mut-head/<name>/`, `p274log/` untouched; run again 03:57:15): ML-DSA not required, a known
key's bad signature skipped, retired keys allowed for fresh heads, `until` ignored, the origin not
compared: each **exit 1, 12 tests, 1 failed**.

## Part 4. The kept head (R17), and both required under a rotation (R11)

### The rules

`kept.hero`'s `advance(kept, written:, proof:, ring:, schemes:)`:

1. the fresh head is verified first, both current keys (Part 3); a refused head is never compared;
2. no kept head: **first** use, the head kept;
3. the kept head is **verified again** whenever it is read (it is stored as the whole signed note, never
   as a size and a root), as a kept head (below); one that does not verify is `kept_unverified`, naming
   the file and that deleting it trusts the log afresh, which is the user's act;
4. a fresh head **older** than the kept one: refused, `older_head`, the message naming a stale cache as
   the likely cause and a retry in a minute. A log only grows, so the floor never moves down; the
   client does not retry by itself (unbuilt, and a policy the sitting owns);
5. the **same size**: the same root is `same`, another root is `split_view`, two signed versions of one
   log;
6. a **newer** head: kept only over a consistency proof from the kept size to the fresh one
   (`tree.verify_consistency`, Part 1), otherwise `inconsistent_head`; then `advanced`.

`load` reads the kept note (`file_not_found` is no head; any other failure, a binary file included, is
`kept_unreadable`); `store` writes `<path>.new`, flushes it (`hero_fs_flush`) and puts it in place by one
rename (`hero_fs_replace`), so no reader meets half a head. Where it lives is the sitting's (R17 measured
`heroes.packages/` safe for a foreign entry; a name opening with `_` is no package's).

### Rotation: both required, under a key replaced

**Go's written answer** (`src/cmd/go/internal/modfetch/key.go`, read 2026-12-21, saved in
`build/ref-dl/key.go`), for a key ADDED: *"We only accept SumDB records that contain signatures for ALL
keys"*; keys are verified newest first; *"For signature verification of cached /lookup/ and /latest, the
oldest key must treat failure as a hard failure. However, any other key treats a missing signature as a
cache miss"*; and the cache is updated only by the oldest key after it has verified the cached head and
its consistency with the fresh one, so the floor survives the release that adds a key. Of rotating, it
says only that the setup *"would also work reasonably well"*.

**Built here, for a key REPLACED**: a `Keyring` holds one current key per family, both required for every
fresh head, and **retired** keys, each with `until`, the size of the last head it signed, written into the
release beside it. A retired key vouches for a KEPT head no larger than `until` and for nothing fresh. So
the floor a client reached under the old key survives the release that replaces it (Go's property), and
a retired key, stolen, signs nothing a client accepts as fresh. The log's side: a bridge head signed by
the old LMS key, the new one and ML-DSA, its size `until`, and the old key signs nothing after it. **If
the log breaks that rule** (the old key signs a head past `until`), a client that kept such a head is told
`kept_unverified` and must delete it: a loud refusal, never a silent acceptance, and it falls back to
trust on first use. Only the LMS key's rotation is tested; ML-DSA's goes through the same code
(`Keyring` is per family), untested.

### Built and tested

| file in `p274log/` | what | `code_lines` | own tests |
|---|---|---|---|
| `kept.hero` | `advance`, `load`, `store` | **84** | |
| `kept_tests.hero` | the tests | 28 | **9 (21 assertions)** |

`heroes test kept_tests.hero -O2` (03:55:12): **15 tests, all passed**, `real 7.48` (9 of them
`kept_tests`'s). What the 9 assert: first use, and a refused first head; the same head; advanced 9 to 20,
5 to 9 and 20 to 40; **older refused** twice; **inconsistent refused** with a wrong proof, an empty proof
and a proof from a fork; `split_view`; the fork's limit (a fork at 20 that extends the kept 9 is
advanced, then the real 40 is `inconsistent_head` against it, so a fork is caught at the first honest
head after it); `kept_unverified` for a kept head with its size altered and one with ML-DSA alone;
**rotation**: the new ring advances a kept 9 (signed by the retired key A) to 40; the old ring advances
9 to the bridge 20; the new ring advances the bridge to 40; the old ring refuses the 40 signed by B
(`missing_signature`, the release must come first); the new ring refuses as kept a 40 signed by the
retired key alone (`kept_unverified`); and in Part 3's tests, the retired key's 9 and 20 accepted as
kept and refused as fresh, its 40 refused both ways.

**The tests can fail, measured** (same script, 03:57:15): an older head accepted, **1 of 15 failed**; the
consistency check skipped, **2 of 15**; a same-size root not compared, **1 of 15**. All 8 mutants exit 1.

**The cache, R11's second bullet, answered as far as a client can**: a cached checkpoint served past a
newer one reaches rule 4 and is refused with a retry advised, never accepted; C2SP's own text for the
checkpoint endpoint is *"its headers SHOULD prevent caching beyond a few seconds"* (`tlog-tiles.md:64`,
not `tlog-checkpoint.md`), which is the author's setting on the host, unrun here. A fresh head with a
stale `versions` object is not this part's question (no `versions` is read here).

## The bytes door: R9's claim confirmed by running it

R9 says `hero_stream_read` is a door that hands a file's bytes to Heroes. **Confirmed at `6ba5b3d4f`, in a
program, today**: `door.hero` binds `runtime/hero_stream.h` in an `extern "hero_stream.h" layer` group
(`Stream` tagged `hero_stream`, `hero_stream_open` acquiring `hero_stream_close`, and
`hero_stream_read(s: Stream, @buffer: [u8] counted_by n lent, n: u64) -> i64`), and `bytes_of(path)`
reads in chunks of 65,536 bytes into `[i64]`: 37 `code_lines`. `build/door_main build/door` (03:56:06,
`_head` removed first), exit 0:

- a tile of 256 leaf hashes, **24,576 bytes**, read whole, and the root of its 256 hashes equals the
  reference's: **true**;
- a file holding every byte value 0 to 255 four times: **1,024 bytes, exact**;
- the same tile through `read_file`: refused, `not_text` (the text door refuses bytes, as it should);
- a missing file: refused, `unread`;
- the kept head: none before any store; **8,256 bytes** after storing head 9; **8,257 bytes** after
  advancing to and storing head 20, read back each time; a binary file read as the kept head refused,
  `kept_unreadable`; no `_head.new` left behind.

So keys, signatures and tiles reach Heroes as `[i64]` through `hero_stream_read`, and text (notes,
listings) through `read_file`. The compiler itself would bind the same function in its own module, as
R9 reads lane dt-fetch's `compiler/fetch/byte_stream.hero` doing (not read by me).

## Was a new language form needed?

**No.** Every module above was written in the language as stage 3 of `6ba5b3d4f` accepts it and checked
clean by it: `extern` groups (one `layer`), records, variants, a record of two function values
(`Schemes`), cells, `?`, `match`. What the language made longer, measured in lines: 64-bit additions with
no wrapping operator are done in 32-bit halves (`sum4`, `sum5`, 12 `code_lines` of `strong.hero`), since
`+` aborts on overflow and `<<` drops bits; bytes are `[i64]`, eight bytes held per byte. Neither is a
request for a form; in the compiler the hashes would be route (a)'s C.

## Totals

| part | modules that would land (`code_lines`) | test-only and drivers | built | tests |
|---|---|---|---|---|
| 1. the tree | `tree` 136 (+ `strong` 355 if the hashes are Heroes, route (b); 0 in route (a)) | `tree_main` 106, `text` 55 | yes | 24,613 verdicts agree, 0 differ; 3 tree mutants caught; 3 module tests |
| 2. the fingerprint | `fingerprint_two` 119 (beside today's 248, replacing most of it) | `fingerprint_main` 61 | yes | 91 trees by 3 comparisons, 0 differ but the 3 refusing fixtures; 1 mutant caught; 3 module tests |
| 3. the signed head | `note` 152, `head` 136, `base64` 56; `lms` 157 and `digest` 146 the compiler-engineer's | `mldsa_stub` 25 (a stub), `head_tests` 5, `keys_test` 45, `fixtures` 85 | yes, **with ML-DSA-87 a stub** | 9 tests, 35 assertions; 5 mutants caught |
| 4. the kept head | `kept` 84 | `kept_tests` 28 | yes | 9 tests, 21 assertions; 3 mutants caught |
| the door | `door` 37 | `door_main` 69 | yes | 6 observations, all as expected |

Mine, written here and landing in route (a): 136 + 119 + 152 + 136 + 56 + 84 + 37 = **720 `code_lines`**,
plus the compiler-engineer's LMS (157) and the other builder's ML-DSA-87 (unknown here). For scale,
`compiler/` at `6ba5b3d4f` holds 1,069 modules and 185,079 `code_lines` by the same `awk`, and
`compiler/module` with `compiler/fetch` 73 modules and 10,469.

**Not built**: the ML-DSA-87 verifier (another builder's; a stub here, said so in its first line); HSS
(a second LMS level for more signatures than one tree); fetching tiles or proofs over the network; the
client's automatic retry on `older_head`; ML-DSA key rotation's own test; (f)-bound's three-column
listing; the hashes in C (route (a)).

## The seat's output

- `verdict`: object
- `section`: design.md §1.1 (simplicity sets the ceiling) and §1.7 (core plus elaboration), for the
  cost; CLAUDE.md § Precedence rank 3 for what the objection does not touch
- `implementation_cost`: no lexer, checker, descriptor, ownership or emitter line: nothing here is core.
  About 720 `code_lines` of tool code, all in `compiler/module/` or `compiler/fetch/`-shaped modules:
  tree 136, fingerprint 119 (beside `compiler/module/fingerprint.hero`'s 248, read), note 152, head 136,
  base64 56 (`compiler/measure/bpe.hero:164` encodes and nothing decodes), kept 84, door 37; plus LMS
  157 (the compiler-engineer's `lms.hero`), ML-DSA-87 unmeasured here, and two hashes in
  `runtime/` C under route (a), or 355 lines of Heroes (`strong.hero`) under route (b)
- `needed_for_self_hosting`: no
- `argument`: Everything builds without a new form, and verdicts agree with independent references
  (24,613 tree, 91 fingerprint). My objection is narrower: three things the resolution must state or the
  build is wrong in use. A root does not commit to its size (751 mutated proofs verify at the wrong
  size), so a client must take size only from the signed head. Rotation holds only if the old key signs
  nothing past `until`; otherwise clients fall back to trust on first use. And the signing type
  identifiers are a byte-for-byte contract nobody has chosen. Each is one sentence. The ML-DSA-87
  verifier remains the unbuilt, unpriced piece.
- `prediction`: at M-delivered-toolchain's close, the modules that land the tree, the note, the head,
  the kept head, the two-hash fingerprint and the bytes door read under 1,500 `code_lines` together by
  `tests/harness/suite_layout.hero`'s count (720 here, so about twice this prototype at most once
  diagnostics and the fetch wiring are added), ML-DSA-87 and the hashes' C counted apart; and the commits
  that land them change no file under `compiler/lex/`, `compiler/parse/`, `compiler/check/` or
  `compiler/emit/`
- `condition`: the objection withdraws when the resolution states the three sentences (size from the
  signed head only; the old key's last head is `until` and it signs nothing after; the two type
  identifiers chosen); it becomes a veto if the ML-DSA-87 verifier needs a language form, or if a
  measured run shows a client accepting a head whose size came from anywhere but the signed note

## Commands

Every command run for this report, in my copy `.claude/worktrees/274-build-log/` unless it says
otherwise (the `p274log/` commands run from `p274log/`, so `../` is the copy's root).

```
clang -I runtime seed/heroes.c runtime/runtime.c -o build/heroes0              # stage 1, background
./build/heroes0 build compiler/main.hero -o build/heroes2                       # stage 2, background
./build/heroes2 build compiler/main.hero -o build/heroes3                       # stage 3, background
./build/heroes3 --version ; cp build/heroes3 heroes
gh api repos/C2SP/C2SP/contents/signed-note.md       (and tlog-checkpoint.md, tlog-tiles.md; raw GETs into build/ref-dl/)
gh api repos/golang/go/contents/src/cmd/go/internal/modfetch/key.go            # raw GET into build/ref-dl/
python3 -I py/constants.py ; python3 -I py/fill.py
../heroes check <module>.hero ; ../heroes fmt <module>.hero --in-place          # every module
../heroes build strong_main.hero -O2 -o ../build/strong_main ; python3 -I py/strong_check.py
python3 -I py/ref_tree.py ../build/tree_cases.txt
../heroes build tree_main.hero -O2 -o ../build/tree_main
/usr/bin/time -p ../build/tree_main ../build/tree_cases.txt
(the three tree mutants built from build/mut-tree/ and run over the same cases)
python3 -I py/ref_head.py                                                        # writes fixtures.hero
../heroes test head_tests.hero -O2 ; ../heroes test kept_tests.hero -O2
../heroes test tree.hero -O2 ; ../heroes test fingerprint_two.hero -O2
python3 -I ../build/mutate_head.py
python3 -I py/door_files.py ; ../heroes build door_main.hero -O2 -o ../build/door_main
rm -f build/door/_head build/door/_head.new ; timeout 120 build/door_main build/door
python3 -I py/ref_fingerprint.py .. ../build/fp
../heroes build fingerprint_main.hero -O2 -o ../build/fingerprint_main
/usr/bin/time -p timeout 300 ../build/fingerprint_main ../build/fp/fingerprints.txt
(the fingerprint mutant built from build/mut-fp/ and run over the same manifest)
awk -f build/code_lines.awk <file>                                               # every count above
find compiler -name '*.hero' -exec awk -f build/code_lines.awk {} \; | awk '{s+=$1} END {print s}'
grep -rl base64 compiler ; grep -n 'hero_dir_scan' runtime/hero_os.h compiler/cli/process.hero
date                                                                              # before every hour written
```
