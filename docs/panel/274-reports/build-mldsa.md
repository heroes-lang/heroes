# Panel 274, the ML-DSA-87 verifier built in Heroes and held to NIST's vectors

The work began at 03:22:02 on 2026-12-21 (`date` read `Mon Dec 21 03:22:02 CET 2026`). This file was opened
at 03:34:53, when the stage 3 results below had been run, and was filled in as the timing finished. It was
amended at 03:40 after a reread against the code found the mutants narrower than the text said. Widened,
they found one mutant that verifies, explained in § Beyond NIST's cases and confirmed by OpenSSL. It is
the brief's one unbuilt part, named by the critic's second pass (`critic-reports.md` R1: *"What no seat
built: the ML-DSA-87 verifier in Heroes"*), and `.claude/skills/panel/SKILL.md` step 3c is why it was
built before the synthesis. The work was done in the copy `.claude/worktrees/274-build-mldsa/`, detached at `6ba5b3d4f`
(`git log --oneline -1`), with `git status --short` showing only the two stage binaries this work made.
Every file written is under that copy's `build/mldsa/`. Nothing was written to the repository or to any
other copy (the compiler-engineer's copy was read, never edited). There was no paid run and no API request,
and GitHub was read only through `curl` GETs of public raw files. Every duration is labelled as taken beside
other work: other seats and lanes shared the machine, at a one-minute load of 4.3 to 6.6 on 8 cores
(`sysctl -n vm.loadavg`).

## Builds

Each stage ran as its own background command with a 600 s watchdog. The logs are `build/mldsa/stage{1,2,3}.log`.

| stage | command | `real` / `user` / `sys` | `--version` second line |
|---|---|---|---|
| 1 | `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes` (03:22:31 to 03:22:51) | 19.38 / 18.38 / 0.53 | `sources 6a6f271f7d98b0d9` |
| 2 | `./heroes build compiler/main.hero -o heroes-2` (load 4.3) | 312.34 / 234.10 / 59.04 | `sources 66d3f5af643abfd2` |
| 3 | `./heroes-2 build compiler/main.hero -o heroes-3` (03:29:03 to 03:33:29, load 5.3) | 265.91 / 198.91 / 48.52 | **`sources 7054be7c6f54261f`**, the tree's key |

Stage 3 is the judge. I wrote and iterated the code with stage 2. Every result below was then run again
with stage 3, and the two agree on every count.

## What was built

The code was written from FIPS 204 and FIPS 202. The Keccak is the compiler-engineer's (`p274/c/strong2.c`):
its round constants and rho offsets are copied, and its round is recast as loops. The SHA-256 is that seat's
too (`p274/lms/digest.hero`, its `K` and `compress`). Nothing was taken from Rebel. The modules are in
`build/mldsa/src/`:

- **`keccak.hero`** holds Keccak-f[1600], a sponge that absorbs its input whole and then squeezes byte by
  byte, and the SHAKE128, SHAKE256 and SHA-3 digests. A lane is an `i64`. A rotation masks what `>>` brings
  down, because spec § 7 says `>>` copies the sign and `<<` drops the bits it shifts out. The constants past
  2^63 are written `TOP | low`, with `constant TOP: i64` set to `1 << 63`.
- **`mldsa.hero`** verifies ML-DSA-87. It has three entry points, each the one below it plus one step:
  - `verify(key:, message:, signature:, context:)` is Algorithm 3, the pure interface. It refuses a context
    over 255 bytes and frames M' as `0, |ctx|, ctx, M`.
  - `verify_internal(key:, framed:, signature:)` is Algorithm 8 given M'. It computes `tr` and `mu`.
  - `verify_mu(key:, mu:, signature:)` is Algorithm 8 from line 7 on.

  The algorithms behind them: `hints_of` is Algorithm 21 with every rejection it names; `ball` is
  SampleInBall, Algorithm 29, absorbing all 64 bytes of `c~`; `uniform` is RejNTTPoly, Algorithm 30, with
  ExpandA's seed `rho, s, r` (Algorithm 32); the bit unpacking is Algorithms 18 and 19; `use_hint` is
  Algorithm 40 over Decompose, Algorithm 36; `ntt` and `inverse` are Algorithms 41 and 42, with zetas
  computed from 1753 rather than tabled. A row of A is built and consumed one entry at a time, so the 8 by
  7 matrix is never held. Every coefficient stays in `[0, Q)`. A product of two is below 2^46, so no
  Montgomery form is needed and nothing overflows (spec § 7: an overflow aborts).
- **`prehash.hero`** is reached only by the driver. It is HashML-DSA's framing (Algorithm 5,
  `1, |ctx|, ctx, OID, PH(M)`) and its twelve digests: SHA-224 and SHA-256 from `digest.hero`'s code with
  the IV made a parameter; SHA-384, SHA-512, SHA-512/224 and SHA-512/256 over a SHA-512 core whose 64-bit
  sums are carried in 32-bit halves, since an `i64` `+` aborts on overflow; and the SHA-3 family and SHAKE
  from `keccak`. SHA-512's 80 round constants and two IVs were generated from the primes by
  `tools/sha512consts.py`, which asserts the first and last against FIPS 180-4. SHA-224's IV is the low
  halves of SHA-384's, and SHA-512/t's IV is made by SHA-512 itself (FIPS 180-4 § 5.3.6).
- **`main.hero`** is the driver. It reads the vectors flattened one case a line, verifies each case through
  the interface its group names, and counts agreements. It also has three probing modes: `repeat`,
  `mutants` and `digests`.

## The vectors, and the count that agrees

These are NIST's own vectors: `usnistgov/ACVP-Server`, `gen-val/json-files/ML-DSA-sigVer-FIPS204/`, fetched
with `curl` at 03:23:14 from `raw.githubusercontent.com/.../master/` into `build/mldsa/vec/`:

| file | bytes | SHA-256 |
|---|---|---|
| `prompt.json` | 3,233,913 | `c079f98addbde09bb8a577fa37683fa592a32e82ea116f1de21c91eda8c8c9bb` |
| `expectedResults.json` | 13,956 | `09404115e6ae01df4d7da39d26923f5e7d0f4f4aa8337968e06151ec322e4013` |
| `internalProjection.json` | 4,641,144 | `4854f7925098fab1a5d934ad9d18c7173588257fded326749977630d5fe9173a` |

`prompt.json`'s size is the 3,233,913 bytes the compiler-engineer read. The file holds 12 groups of 15
cases. **ML-DSA-87 has 60 cases in four groups**, 12 of them valid and 48 refused. The refused cases carry
a modified message, `z`, hint or commitment.

I checked the inputs before using them (`tools/verdicts.py`):
- `internalProjection.json`'s 60 verdicts agree with `expectedResults.json`'s on all 60.
- Its inputs (key, message, context, mu, signature) are byte-identical to `prompt.json`'s for all 60 cases.
- The two differ only in a `hashAlg` label, which the prompt leaves out where it is `none`.

`tools/flatten.py` changes the format only: JSON in, one line per case out, `build/mldsa/cases87.txt`.

**Result: `60 of 60 agree, 0 not run`.** This holds at `-O0` and at `-O2`, with stage 3 and with stage 2, and
it held on the first stage 3 run. Stage 2's first run read 59 of 60. The one miss was case 90, a valid
SHA3-256 pre-hash, caused by my OID arc arithmetic: it gave SHA3-256 the arc 7 where FIPS 204 names 8. The
same arithmetic was also wrong for SHA3-384 (8 for 9) and SHA3-512 (11 for 10), but NIST's cases for those
two (79 and 76) are cases it expects refused, so they agreed for the wrong reason. I wrote the four arcs
out, and the rerun read 60 of 60. A refused case cannot see a fault on the path it is refused by, which is
why the digests and arcs were then held to an outside oracle (below).

| ACVP group | interface | the proposal's? | agree |
|---|---|---|---|
| 5, external, `pure` | `verify`, Algorithm 3, with a context string (14 of 15 cases non-empty, up to 255 bytes; case 72 empty) | **yes**: the pure interface, no external mu | **15 of 15** |
| 12, internal, `externalMu` false | `verify_internal`, Algorithm 8 over M' | its inner step: the pure interface is this after framing | **15 of 15** |
| 11, internal, `externalMu` true | `verify_mu`, Algorithm 8 given `mu` (64 bytes) | its inner step: an external mu is never accepted from outside by `verify` | **15 of 15** |
| 6, external, `preHash` | HashML-DSA, Algorithm 5, twelve hashes | **no** | **15 of 15** |

**The interfaces the proposal does not use, and whether they matter:**

- **Context strings.** The pure interface takes one, and NIST tests it non-empty in 14 of 15 cases. In the
  verifier this costs two lines: the length check and the two framing bytes. So whether the service signs
  its heads with an empty context or a domain-separating one is a design choice with no code to weigh.
  This report takes no position on which; the sitting has not named one.
- **The internal and external-mu entry points** are the pure interface's own steps, split into functions,
  and they add no code beyond two function heads. A compiler must keep `verify_mu` unreachable from
  outside, and not only for tidiness. Under an external mu, ML-DSA-87 does not bind every byte of the key:
  the mutant below, a key with one bit of t1 flipped, verifies through `verify_mu` in this prototype and
  in OpenSSL 4.1.1 alike, and is refused by both through the pure interface. `verify` never takes a `mu`
  from outside.
- **Pre-hash** (15 cases) is the one interface whose code the proposal would not carry: 384 `code_lines`,
  of which 172 are constant tables. It was built so that every ML-DSA-87 case is run rather than
  set aside. Leaving it out of a compiler removes no case the proposal's interface meets.

## Beyond NIST's cases: the shapes beside them

- **Lengths** (the driver's tail, on case 63, which verifies `true` as NIST says): an empty key, an empty
  signature, a signature one byte short and one byte long, a key one byte short, and a context of 256
  bytes are each `false`, none an abort. My first version of this run used case 61, which NIST already
  refuses, so its `false` could not show the length checks at work; it moved to a valid case at 03:41.
  Every length is checked before a byte is read. With the lengths right, every value of every byte decodes
  in range: `t1` below 2^10 gives `t1 << 13` at most `Q - 1`, a `z` field is any 20 bits, and the hints are
  validated by Algorithm 21's checks. So no input of either length reaches an abort. That last sentence is
  a reading of the code; the mutants below are the run.
- **Mutants** (`verify87 cases87.txt mutants`): one bit flipped in each part a verifier reads, in each of the 12 valid
  cases. The parts: `c~` at its first and last byte; `z` at its first byte, a middle byte and its last; the
  hint area at its first position, its last position, its first count and its last count; the key's seed
  at bytes 0 and 31; `t1` at bytes 32, 1000 and 2591; the message at its first and last byte; the context's
  first byte; `mu` at bytes 0 and 63. Each of message, context and mu was also tried one byte longer.
  **216 mutants, 1 verified, no abort**, at `-O0` and `-O2`.

  My first run read 198 and 0. It had left out the key flips for the three external-mu cases, and the
  longer `mu`, both of which the sentence above claimed. Widening the run found the one that verifies:
  **case 154 (external mu) with bit 0 of key byte 32 flipped**, the lowest bit of t1's first coefficient.
  This is not a fault of the prototype, as an independent implementation shows. OpenSSL 4.1.1
  (`pkeyutl -verify -rawin -pkeyopt mu:1`, the key wrapped as id-ml-dsa-87 SubjectPublicKeyInfo by
  `tools/ossl_inputs.py`) gives `Signature Verified Successfully` for both the original key and the
  flipped one. Its controls: a flipped `mu` gives `Signature Verification Failure`. On the pure interface
  (case 63 with its context, `-pkeyopt hexcontext-string:`), the original key verifies and the same key
  flip fails. In the prototype the same flip was refused in all 9 valid cases whose interface recomputes
  `tr`.

  The reading: under an external mu the key reaches the check only through rho and through t1's rounded
  effect on `w1`. A change of `2^13` in one t1 coefficient moves 60 coefficients of `w'` by 8,192 against
  a high-bits bucket of 523,776, and often moves no high bit. Under the pure interface `tr = H(pk)` sits
  inside `mu`, so every byte of the key is bound. **For the proposal**: it uses the pure interface, so
  nothing changes, but the compiler's `verify_mu` must never take a `mu` it did not compute from the key in
  hand. That is a rule the compiler's module boundary has to hold, and this run is its case.
- **Every digest held to an oracle** (`tools/digests.py`): the twelve pre-hashes and their OID arcs against
  Python's `hashlib`, over 28 message lengths at the padding edges of both SHA-2 block sizes and all four
  Keccak rates (0, 1, 3, 55, 56, 63, 64, 65, 71, 72, 103, 104, 111, 112, 113, 127, 128, 129, 135, 136, 143,
  144, 167, 168, 169, 200, 1000 and 4096 bytes). **336 of 336 identical.** This also checks SHAKE128 and
  SHAKE256, which ML-DSA itself uses, at every rate boundary.
- The modules' own tests (`heroes test main.hero`, stage 3) pass 5 of 5: SHA3-256, SHAKE128 and SHAKE256 of
  the empty input against FIPS 202's published digests; the transform followed by its inverse returning the
  polynomial; and the first zetas against FIPS 204 Appendix B.

## Size, by `suite_layout`'s `code_lines`

The counter is `tests/harness/suite_layout.hero`'s `code_lines` and `starts_indented`, copied verbatim into
`build/mldsa/count/main.hero` with `tests/harness/strings.hero` beside it, and built by stage 3. Before
counting my modules I checked it against the compiler-engineer's published figures: it gives
`p274/lms/lms.hero` **157** and `digest.hero` **146**, both the figures in `compiler-engineer.md` § 4. Every
module is canonical: `heroes fmt --in-place` by stage 3 on a copy, then `cmp` against the original, prints
nothing.

| module | `code_lines` | `wc -l` | code without comments | role |
|---|---|---|---|---|
| `keccak.hero` | **125** | 171 | 101 | Keccak, the sponge, SHAKE; 29 of the lines are the 24 round constants and the rho table, 31 with their comments |
| `mldsa.hero` | **239** | 341 | 205 | ML-DSA-87 verify, all three entry points |
| **the verifier, together** | **364** | 512 | 306 | what the proposal needs; 9 of keccak's lines (`sha3`, `shake128`) only the pre-hash reaches, so 355 is the strict figure |
| `prehash.hero` | 384 | 456 | 356 | HashML-DSA's twelve digests, reached by the driver alone; 172 lines of it are the 64 + 80 + 8 + 8 constants one a line, with their headers and brackets |
| `main.hero` | 210 | 266 | 195 | the driver, never shipped |

**Against the estimates.** The compiler-engineer estimated *"450 to 650 lines of code plus its Keccak"*
for ML-DSA-87 and *"100 to 150 of Heroes"* for SHAKE (`compiler-engineer.md` § 1's table and § 4). The
critic asked that the 450 to 650 be written as an estimate, never as a size (R1). The measured size is
**239** for ML-DSA-87 and **125** for the Keccak, so 364 together. The ML-DSA part came in below the low
end of the estimate, at 0.43 of its midpoint (550). The Keccak came in inside its band.

## Time per verify

**Taken beside other work** (load 4.9 to 6.3 at the start and end of the run, `sysctl -n vm.loadavg`),
from 03:34:44 to 03:35:17, by `build/mldsa/tools/rates.sh`. The binaries are the driver built by stage 3,
`heroes build` at its default `-O0` and with `-O2`. The rounds alternate a run that only parses the
vectors (`repeat <case> 0`) with one that verifies a case 50 times (`repeat <case> 50`), each under
`/usr/bin/time -p`. There were 6 rounds and round 0 is discarded. The time per verify is the difference
between the two runs divided by 50; 0.01 s of resolution over 50 verifies gives 0.2 ms. **No run waited**:
none of the 72 runs read `real` more than 0.1 s above `user`+`sys`, so `real` and `user`+`sys` give the
same figure within that resolution. The table gives the CPU (`user`+`sys`); the `real` column of each
round lay within 1.2 ms of it at `-O0` and within 0.4 ms at `-O2`. The means over rounds 1 to 5 are
29.44, 27.12 and 23.76 ms at `-O0`, and 5.40, 5.08 and 4.48 ms at `-O2`.

| case (what the verify does) | `-O0`, per verify, rounds 1 to 5 | `-O2`, per verify |
|---|---|---|
| 63: the proposal's interface, valid, a 7,096-byte message, a 116-byte context | **28.8 to 30.0 ms** | **5.4 ms** (all five) |
| 72: the proposal's interface, empty context, a 3,637-byte message; the full path, refused at the final comparison | **26.6 to 27.4 ms** | **5.0 to 5.2 ms** |
| 154: `mu` given, so no message is hashed; valid | **23.4 to 24.2 ms** | **4.4 to 4.6 ms** |

The floor is case 154: about 24 ms at `-O0` and 4.5 ms at `-O2`, mostly ExpandA's 56 SHAKE128 streams
and the 24 transforms. What the pure interface adds is hashing, about 0.5 to 0.65 ms per KB at `-O0`.
Cases 63 and 72 differ by 2.32 ms over 3,575 more bytes of M'. Cases 72 and 154 differ by 3.36 ms over
6,295 bytes: `tr` over the 2,592-byte key, and `mu` over 64 plus 3,639. So a signed head of a few hundred
bytes would verify in about 25 to 26 ms at `-O0`: the floor, plus `tr`, plus a short `mu`. That is an
inference from these three rows; no such head was run. `-O0` is the level a user meets: a verifier inside the compiler runs
at the level the compiler was built at, and `heroes build`'s default is `-O0`
(`compiler/cli/verbs.hero:43`), the level all three stages above were built at. The `-O2` column is what
a compiler built at `-O2` (the compiler-engineer's feature 1080 row) would give. So the ML-DSA half of
checking one head per `heroes add` or `heroes fetch` would cost about 25 to 30 ms at `-O0`, an inference
from the rows above. It is a price to plan by, not a claim about the compiler's speed: it was not taken on
a still machine.

## Whether a new language form was needed

**None.** Every construct used is spec'd today:
- `i64` with `& | ^ ~ << >>` (spec § 7);
- constants computed over literals and other constants, `1 << 63` among them (spec § 4);
- records;
- `@` and `lent` parameters (spec § 9);
- `[i64]`, `[[i64]]` and `slice` (spec § 10 and § 11);
- `read_file` and `args` in the driver alone (spec § 11).

Nothing came from C. There is no `extern` and no runtime door: the verifier is plain Heroes that stage 3
checks and builds at either level. The compiler-engineer seat's veto condition, *a new core construct*,
is therefore not met by this part.

**The frictions, each paid in lines rather than in a form:**
- Bitwise operators take `i64` alone. So a byte is an `i64`, a logical right shift is `>> n` masked by
  `~(-1 << 64 - n)`, and a constant past 2^63 is written `TOP | low`.
- In the pre-hash alone, a 64-bit sum is carried in halves (`prehash.sum`, 7 lines), since `+` aborts on
  overflow. ML-DSA-87's own arithmetic never needs this, because `Q < 2^23`.
- Spec § 9's named arguments where two parameters share a type made the rotations read
  `rotl(x: a[i] ^ d, n: RHO[i])`, and made `joined` take a list.

**One question for the integration, not run.** The proposal's signatures arrive in served files. Spec
§ 11's `read_file` fails `not_text` on bytes that are not UTF-8, so a program reading a raw 4,627-byte
signature needs either a text encoding of it (hex or base64, as ACVP's JSON uses) or the compiler's own
byte reader. Which one the compiler has is not something this work checked.

## Not run, and worth running

- **The verifier inside the compiler.** These are scratch modules under `build/`. Placed in
  `compiler/verify/`, they would pass through the compiler's own `layout`, `canonical` and `order` checks
  and its own tests; I ran none of those over them. The two modules the proposal needs are under the
  300-line ceiling by `code_lines` (125 and 239). `prehash.hero`, at 384, is over it, and as written it
  would not ship.
- **ML-DSA-87 signing**, which `made_index.hero`'s tests would need (`compiler-engineer.md` § 4 estimates
  250 to 350 lines), is unwritten.
- **A still-machine timing** under `tests/harness/latency.hero`'s rules, never taken beside other work.
- **The SP 800-208 LMS and HSS half**, the compiler-engineer's, is outside this part.
- **An independent check of all 60 cases through OpenSSL 4.1.1's ML-DSA-87** was not run. OpenSSL was
  asked only about cases 154 and 63, as the mutant's controls (above). NIST's own verdicts are the oracle
  for the 60.

## Commands

All of these ran in `.claude/worktrees/274-build-mldsa/`, with scratch under its `build/mldsa/`. The scripts
in `build/mldsa/tools/` run with `python3 -I` and read the download as data.

```
date; git log --oneline -1; git status --short
clang -I runtime seed/heroes.c runtime/runtime.c -o heroes                       # stage 1, background, watchdog 600 s
./heroes build compiler/main.hero -o heroes-2                                    # stage 2, background
./heroes-2 build compiler/main.hero -o heroes-3                                  # stage 3, background; --version: sources 7054be7c6f54261f
curl -sS -L --max-time 120 -o build/mldsa/vec/<f> https://raw.githubusercontent.com/usnistgov/ACVP-Server/master/gen-val/json-files/ML-DSA-sigVer-FIPS204/<f>   # prompt.json, expectedResults.json, internalProjection.json
shasum -a 256 build/mldsa/vec/*.json
python3 -I build/mldsa/tools/survey.py build/mldsa/vec/internalProjection.json   # groups and fields
python3 -I build/mldsa/tools/list87.py build/mldsa/vec/internalProjection.json   # the 60 ML-DSA-87 cases, verdicts and reasons
python3 -I build/mldsa/tools/verdicts.py build/mldsa/vec/internalProjection.json build/mldsa/vec/expectedResults.json build/mldsa/vec/prompt.json
python3 -I build/mldsa/tools/flatten.py build/mldsa/vec/internalProjection.json build/mldsa/cases87.txt
python3 -I build/mldsa/tools/sha512consts.py > build/mldsa/gen/sha512consts.txt  # SHA-512's K and IVs from the primes
cd build/mldsa/src && ../../../heroes-3 fmt <module> --in-place                  # each module; canonical checked by fmt on a copy and cmp
cd build/mldsa/src && ../../../heroes-3 check main.hero                          # exit 0
cd build/mldsa/src && ../../../heroes-3 test main.hero                           # 5 tests, all passed
cd build/mldsa/src && ../../../heroes-3 build main.hero -o ../verify87-O0        # and -O2 -o ../verify87-O2
./verify87-O0 cases87.txt ; ./verify87-O2 cases87.txt                            # 60 of 60 agree, each
./verify87-O0 cases87.txt mutants ; ./verify87-O2 cases87.txt mutants            # 216 mutants, 1 verified (case 154, key byte 32), each
python3 -I tools/ossl_inputs.py cases87.txt 154 32 ossl ; python3 -I tools/ossl_inputs.py cases87.txt 63 32 ossl63
python3 -I -c "b=bytearray(open('mu.bin','rb').read()); b[0]^=1; open('mu-flipped.bin','wb').write(b)"   # in ossl/
/opt/homebrew/opt/openssl/bin/openssl pkeyutl -verify -pubin -inkey <key.der|flipped.der> -keyform DER -rawin -in mu.bin -sigfile sig.bin -pkeyopt mu:1   # in ossl/: both verify; mu-flipped.bin fails
/opt/homebrew/opt/openssl/bin/openssl pkeyutl -verify -pubin -inkey <key.der|flipped.der> -keyform DER -rawin -in msg.bin -sigfile sig.bin -pkeyopt hexcontext-string:<ctx>   # in ossl63/: key verifies, flipped fails
python3 -I tools/digests.py ./verify87-O0 ; python3 -I tools/digests.py ./verify87-O2   # 336 of 336, each
cd build/mldsa/count && ../../../heroes-3 build main.hero -o counter3 && ./counter3 <modules> <lms.hero> <digest.hero>   # code_lines
awk '/^test "/{t=1;next} t && /^[^ \t#]/{t=0} !t && !/^[[:space:]]*#/ && !/^[[:space:]]*$/' <module> | wc -l   # code without comments
build/mldsa/tools/rates.sh > build/mldsa/rates.txt                               # time per verify, background
sysctl -n vm.loadavg
```
