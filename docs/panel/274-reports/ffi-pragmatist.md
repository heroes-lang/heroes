# Panel 274, ffi-pragmatist's report

Written as I went, from 02:13 on 2026-12-21 (`date` read `Mon Dec 21 02:13:35 CET 2026`), in my copy
`.claude/worktrees/274-ffi-pragmatist/` (detached at `6ba5b3d4f`, `build/` removed by the coordinator). Every
probe, header and binary below lives under that copy's `build/p274-ffi/`. No Docker container and no Windows box
were used, by the coordinator's instruction (other lanes hold them): every Linux and Windows fact below is
**unrun**, a question, or a cross-target type-check that says it is one.

## The compilers

| stage | command | `--version` | time |
|---|---|---|---|
| 1 | `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes` | `heroes 0.7.0`, `sources 6a6f271f7d98b0d9` | `real 23.15`, 02:13:40 to 02:14:04 |
| 2 | `./heroes build compiler/main.hero -o heroes-2` | `heroes 0.7.0`, `sources 66d3f5af643abfd2` | `real 381.16`, `user 257.59`, 02:15:58 to 02:22:20, beside other seats' work |
| 3 | `./heroes-2 build compiler/main.hero -o heroes-3` | `heroes 0.7.0`, **`sources 7054be7c6f54261f`, the tree's**: every run below is this compiler's | `real 325.12`, `user 243.52`, 02:22:49 to 02:28:15 |

## 1. The hashes in C (Q5, route a)

**Written**: `build/p274-ffi/q5/sums.c`, 246 lines (`wc -l`), in `runtime/parts/sha256.c`'s shape and words: SHA-384
(FIPS 180-4 § 6.5, SHA-512's compression, its own initial value, six words out) and SHA3-384 (FIPS 202,
Keccak-f[1600], rate 104, domain bits `01` then pad10*1), each as init, update, final, so one read of a file
feeds both; and two doors in `hero_file_sha256`'s exact form, `HeroStr hero_file_sum_a(const char *path,
int64_t *status)` and `HeroStr hero_text_sum_a(HeroStr text)`, which write shape A's 209 bytes, `sha384-<96>
sha3-384-<96>` (7 + 96 + 10 + 96).

**The known-answer set, named, and its run** (`build/p274-ffi/q5/kat.c`, clang `-std=c11 -Wall -Wextra -Werror -O2`,
then again `-fsanitize=address,undefined -fno-sanitize-recover=all`, both exit 0):

- NIST's vectors: `"abc"`, `""`, the 896-bit message and one million `a` for SHA-384 (FIPS 180-2 appendix
  D's messages), and the same plus the 448-bit message for SHA3-384 (FIPS 202's examples): **all ok**;
- every length from 0 to 1,000 bytes of a fixed pattern (so every padding boundary of both rates, 128 and
  104) against **two independent oracles on this Mac**, CommonCrypto's `CC_SHA384` and OpenSSL 3.5.10's
  `EVP_sha384` / `EVP_sha3_384`: **1,001 of 1,001 agree**;
- one million `a` fed in uneven pieces equals one call: ok. `PASS, 0 bad`.

**Compiled with the seed's one clang line on this Mac**: below, § 1b, once stage 3 is built and the part is
placed in my copy's runtime. **On Linux: unrun** (no container, the coordinator's instruction); the C uses
only `<stdint.h>`, `memcpy`, `memset` and unsigned 64-bit arithmetic, so a Linux refusal would be a surprise,
which is an inference and stays one.

### 1b. In the runtime, through the seed's line, bound from Heroes, and what every program pays

Placed in a copy of the runtime, `build/p274-ffi/rt-a/runtime/` (never my copy's own `runtime/`): `parts/sums.c`,
one `#include` after `parts/sha256.c` in `runtime.c`, two declarations after `hero_text_sha256` in
`hero_compiler.h`. `HERO_RUNTIME_ABI` (32) does not move: additions beside the declarations change none of
them, the rule `heroes_runtime.h:19` and its two precedents at lines 679 and 1049 state.

- **The seed's one clang line** with that runtime, `clang -I <copy> seed/heroes.c <copy>/runtime.c -o
  heroes-seed-a`: **exit 0**, `real 21.09`, and the binary answers `sources 6a6f271f7d98b0d9`.
- **Bound from Heroes as `compiler/module/fingerprint.hero:37-39` binds today's door** (`rt-a/door/main.hero`,
  formatted by `heroes-3 fmt`): `function hero_file_sum_a(path: cstr lent, @status: i64) -> str` and
  `function hero_text_sum_a(text: str) -> str`. Stage 3 with `HEROES_RUNTIME` naming the copy builds it, exit
  0, and it prints shape A of `sums.c`'s own bytes **identical to Python's `hashlib.sha384` and
  `hashlib.sha3_384`** of the same file, shape A of `"abc"` with both NIST answers, and for a missing file an
  empty sum with a status that is not `HERO_OS_OK`. **Header verification holds on the new door**: the same
  program against the stock runtime is `error[ffi_unknown_name]: hero_compiler.h declares no
  hero_file_sum_a ... clang read the header`, and `hero_text_sum_a` declared `-> i64` is
  `error[ffi_return_type]: hero_text_sum_a returns HeroStr in hero_compiler.h, not i64`.
- **What every program pays.** Today's compiler-only door is in every program: a two-line `print("hello")`
  built by stage 3 carries `_hero_file_sha256` and `_hero_sha256_block` (`nm`), 572,936 bytes. The runtime
  object (`clang -c runtime.c`, `size`): `__TEXT` 350,146 to **356,333 bytes at `-O0` (+6,187)**, 260,052 to
  265,279 at `-O2` (+5,227); `__DATA` +416 and +192. The two-line program under the copy's runtime: **574,696
  bytes, +1,760**, the new symbols in it. So route (a) puts about 6 KB of code no program but the compiler
  calls into every program, as `sha256.c` already does; whether `hero_compiler.h`'s parts should be the
  compiler's alone and kept out of a program's runtime is a question the record does not answer today, and
  is not this sitting's.
- **Its price, throughput** (`build/p274-ffi/q5/bench.c`, CPU time over 54,000,000 bytes, best of three runs,
  load average 5.2 to 7.6 on 8 cores beside other seats' work, so a price to plan by and **never the
  compiler's speed**):

| | `-O0` (the seed's line builds `heroes` with no `-O`) | `-O2` |
|---|---|---|
| today's SHA-256 C (`sha256.c`'s core, copied) | 1.00 s | 0.19 s |
| SHA-384 (`sums.c`) | 0.68 s | 0.13 s |
| SHA3-384 (`sums.c`, whole lanes) | 1.45 s | 0.31 s (0.22 s with the plain round, `sums_naive.c`) |
| **shape A, both, one buffer** | **2.21 s, 2.2 times today's** | 0.49 s (0.34 s plain round), 1.7 to 2.6 times |
| CommonCrypto `CC_SHA384`, OpenSSL `EVP_sha3_384` (yardsticks) | 0.04 s, 0.09 s | the same |

  My first SHA3-384, a byte at a time, read 3.54 s at `-O0` (shape A 3.94 times today's); one pass of
  whole-lane absorption and a round with no modulo in its loops took it to 1.45 s, and the known answers
  passed again at `-O0`, `-O2` and under both sanitizers. Against 064's carried figure for the hashes in
  Heroes, about 40 s a pass at `-O0` and 6.2 s at `-O2` (not re-run), **route (a) is about eighteen times
  cheaper per pass at `-O0`**: arithmetic on two measurements of different days and machines' loads, so an
  inference. On the build path: if the R7 recheck stays the full two-hash `sum` (Q5' (h)), a `check` of a
  program using Rebel pays about 2.2 s of hashing at `-O0` where it pays about 1.0 s today (the critic's
  1.0 to 1.1 s, which my 1.00 s matches); under Q5' (f) it keeps today's 1.0 s.

## 2. The system's cryptography (Q5 route c, Q6 route c), every row compiled or said unrun

What is on this Mac (`xcrun --show-sdk-version` 27.2, Apple clang 21.0.0, Swift 6.4.2, macOS 27.2.1; Homebrew's
OpenSSL 3.5.10 and 4.1.1, read by `opensslv.h` and `openssl version`; every other `openssl@3.x` keg here is a
link to 3.5.10).

| platform library | SHA-384 | SHA3-384 | ML-DSA-87 verify | LMS verify | how settled |
|---|---|---|---|---|---|
| CommonCrypto (macOS) | **yes**, `CC_SHA384`, compiled and run in `kat.c` (its `len` is `CC_LONG`, 32 bits: a file past 4 GiB needs the `Update` form) | **no**: `grep -E 'SHA3_\|SHA3[^8]'` over `usr/include/CommonCrypto/` counts 0 | no | no | the SDK's headers, and a run |
| CryptoKit (macOS, Swift only) | yes | **yes, `SHA3_384`, `@available(macOS 26.0)`** | **yes, `MLDSA87`, `@available(macOS 26.0)`**, and `SecureEnclave.MLDSA87` | **no**: `LMS\|HSS\|XMSS\|LMOTS\|SLH` counts 0 in its `.swiftinterface`; Security's headers name none either (one composite OID aside) | `build/p274-ffi/q6/pq_cryptokit.swift`, four `@c` doors in the layer's own form, compiled with `swiftc` at `-target arm64-apple-macos26.0`, linked into a C caller (`pq_main.c`) that includes both swiftc's generated header and a hand header, and run: SHA3-384(`abc`) matches FIPS 202; an ML-DSA-87 round trip verifies 1, a flipped bit 0, a short key -1. At `-target arm64-apple-macos15.0` swiftc refuses: *"'SHA3_384' is only available in macOS 26.0 or newer"* |
| OpenSSL 3.5.10 (Linux's API, run on this Mac) | yes | yes, `EVP_sha3_384` | **yes**: `ML-DSA-87` keygen, `EVP_PKEY_sign_message_init`, sign (4,627 bytes), verify 1, flipped bit 0, raw public key 2,592 bytes | **no**: `EVP_SIGNATURE_fetch` and `EVP_KEYMGMT_fetch` of `LMS`, `HSS`, `XMSS` all NULL; `SLH-DSA-SHA2-256s` fetches | `build/p274-ffi/q6/ossl_probe.c`, compiled `-Wall -Werror` and run |
| OpenSSL 4.1.1 (Homebrew) | yes | yes | yes, same run | **no**: fetches NULL; this build's `configuration.h:110-111` defines `OPENSSL_NO_LMS` | the same probe; the header |
| OpenSSL, by its own `CHANGES.md` (4.1.1's, read here) | | | *"Add ML-DSA as specified in FIPS 204"* under *Changes between 3.4 and 3.5.0 [8 Apr 2025]* (line 3481) | *"Added LMS signature verification support as per [SP 800-208]"* under *Changes between 3.5 and 3.6.0 [1 Oct 2025]* (line 3149): **verification only, from 3.6.0, and a distributor may build without it** (Homebrew's 4.1.1 does) | a page read, not a run of 3.0 to 3.4, which I have no copy of |
| CNG (Windows) | bound today (`hero_crypto_pbkdf2.h:65-70`, read) | **unrun** | **unrun** | **unrun** | no Windows SDK header on this Mac (`find /opt/homebrew -name bcrypt.h` prints nothing) and no box: a question, settled by grepping the box's `bcrypt.h` for a SHA3-384 and an ML-DSA algorithm identifier and opening each with `BCryptOpenAlgorithmProvider` on the box's Windows |
| Linux distributions' OpenSSL | | | **unrun** which ship 3.5 or later | **unrun** which ship 3.6 or later with LMS enabled | no container, by instruction |

**And one interop run that matters for custody**: an ML-DSA-87 key made **inside this Mac's Secure Enclave**
(`SecureEnclave.MLDSA87.PrivateKey()`, from a plain command-line binary, no entitlement, `enclave_dump.swift`)
signed one head; **OpenSSL 3.5.10 verified that signature: 1** (`ossl_verify.c`, `EVP_PKEY_new_raw_public_key_ex`
of the 2,592-byte raw key, 4,627-byte signature). The enclave's key blob is 2,817 bytes, encrypted to that
enclave. So CryptoKit's ML-DSA-87 writes FIPS 204's bytes, unlike its Ed25519, which `hero_crypto.h` says
*"signs differently every time, never RFC 8032's bytes"*.

**What this means for route (c)**, a reading of the table, not a ruling:

- **LMS verification is in no system library on macOS at all**, and on Linux only from OpenSSL 3.6.0 and only
  where the distributor left it in. So route (c) cannot be the whole verifier on any platform this Mac can
  run: the LMS half stays code of the project's own (C or Heroes) whatever is chosen for ML-DSA. Route (c)
  for the verifier is therefore never *instead of* route (a) or 3237's *3a*, only *beside* it.
- **The floors route (c) would put under `heroes add`**: macOS 26.0 for SHA3-384 and ML-DSA-87 (a `heroes`
  built where `MACOSX_DEPLOYMENT_TARGET` names an older one cannot compile the door, measured at 15.0);
  OpenSSL 3.5.0 for ML-DSA on Linux (3.0's `libcrypto.so.3` is what `hero_crypto.h:41` loads today, so the
  same file name answers ML-DSA on some machines and `UNSUPPORTED` on others); Windows unread.
- **And the floor on every build**: the brief's own reading (`hero_crypto.h:41`) holds, and I add the Darwin
  half. On macOS the SHA3-384 is CryptoKit's alone and CryptoKit is Swift's alone, so route (c) on the
  build path (the R7 recheck) would put a Swift member and the Swift runtime under every `check` of a
  program with packages. That is a cost the C of § 1 does not have: 246 lines, no library, no floor.

## 3. Feature 974 (Q8): a binding judged on the platform that builds it

**The header chosen**: zlib's, because its widths differ by data model in the three shapes a binding can
take: `compressBound(uLong) -> uLong` (a value parameter and a result), `crc32(uLong, const Bytef *, uInt)`
(two parameters of different widths), and `uncompress(Bytef *, uLongf *destLen, const Bytef *, uLong)` (an
out-parameter, the `@` form). `uLong` is `unsigned long`: 8 bytes on macOS and Linux, 4 on Windows.

### 3a. A wrong PARAMETER width on this Mac, reached and unreached (stage 3, real builds)

`build/p274-ffi/q8/params/`, each declaration once in a program that calls it and once in a file where
nothing reaches it, `heroes check` then `heroes build` (`verdicts.log`, 02:34:55 to 02:35:21):

| declaration | `check` | `build`, reached | `build`, unreached | stage 3's words |
|---|---|---|---|---|
| p1 `compressBound(sourceLen: u64) -> u64` | 0 | 0, runs (`113`) | 0 | |
| p2 `compressBound(sourceLen: u32) -> u64` | 0 | 0 | 0 | (spec § 13's exemption: C converts a `u32` exactly) |
| p3 `compressBound(sourceLen: u64) -> u32` | 0 | **1** | **1** | `ffi_return_type: compressBound returns uLong (unsigned long) in zlib.h, not u32` |
| p4 `compressBound(sourceLen: i64) -> u64` | 0 | **1** | **1** | `ffi_parameter_type: sourceLen of compressBound is declared a different sign from the header's unsigned long` |
| p5 `crc32(crc: u64, buf: ptr, len: u64) -> u64` | 0 | **1** | **1** | `ffi_parameter_type: len of crc32 is declared wider than the header's unsigned int` |
| p6 `crc32(crc: u64, buf: ptr, len: u16) -> u64` | 0 | 0, runs (`0`) | 0 | (exemption) |
| p7 `crc32(crc: i32, buf: ptr, len: u32) -> u64` | 0 | **1** | **1** | `ffi_parameter_type: crc of crc32 is declared a different sign` |
| p8 `uncompress(dest: ptr, @destLen: u32, source: ptr, sourceLen: u64) -> i32` | 0 | **1** | **1** | `ffi_parameter_type: destLen of uncompress is declared u32, and the header's uLongf * points at a different width or sign` |
| p9 `uncompress(dest: ptr, destLen: ptr, source: ptr, sourceLen: u64) -> i32` | 0 | 0; called with `nullptr`, **`panic: a null pointer was read through ... called from ...wrapped`** | 0 | (exemption: what a `ptr` points at) |
| p10 `uncompress(dest: ptr, @destLen: u64, source: ptr, sourceLen: u32) -> i32` | | 0 | | |
| p11 `uncompress(dest: ptr, @destLen: u32, source: ptr, sourceLen: u32) -> i32` | | **1** | | `ffi_parameter_type: destLen ... points at a different width or sign` |
| p12 `uncompress(dest: ptr, destLen: ptr, source: ptr, sourceLen: u32) -> i32` | | 0 | | |
| p13 `crc32(crc: u32, buf: ptr, len: u32) -> u64` | | 0 | | |

**So a wrong parameter width or sign is refused unreached exactly as a wrong result width is** (p4, p5, p7,
p8 in both forms), **and `check` passes every one**, as the critic measured for results. What spec § 13's
exemption leaves unchecked, by these runs: a value parameter declared **narrower and of the same sign**
(p2, p6: safe, C widens it; it only means values past the declared width cannot be passed), and **what a
`ptr` points at** (p9, p12): a `ptr` handed where C writes 8 bytes is never measured against anything, and
the one guard standing there is the runtime's null check, which turned p9's call into a clean panic, not a
fault.

### 3b. The same judgement under the other data models (cross-target type-check, NOT a platform build)

The compiler judges a binding with plain C: a `_Static_assert` on the result through its `HERO_RET_*`
`_Generic` macros, a probe call per function under `-Wshorten-64-to-32`, `-Wsign-conversion` and
`-Wimplicit-int-conversion` as errors (stage 3's `--emit-c` of p1, lines 100 to 143 and 206), and for an `@`
parameter two asserts on `sizeof` and the sign of `(T)-1` (`compiler/cli/pointee.hero:17-35`). I wrote that
C per declaration (`build/p274-ffi/q8/xt/p*.c`), against **upstream zlib 1.3.1's** `zlib.h` and `zconf.h`
(fetched read-only with `gh api repos/madler/zlib/contents/...?ref=v1.3.1`, the header a Windows consumer
builds against; the SDK's is Apple's, it includes `<Availability.h>`), with a one-line `sys/types.h`
stand-in (`typedef long off_t;`, which no probed function uses), and asked clang `-ffreestanding
-fsyntax-only -fsigned-char` under six targets. **Calibration: the native column agrees with all thirteen
real stage 3 verdicts above.**

| declaration | macOS arm64 | Linux x86_64 | Linux arm64 | Windows x86_64 (MSVC) | Windows arm64 | Windows x86_64 (MinGW) |
|---|---|---|---|---|---|---|
| p1 `compressBound(u64) -> u64` | accept | accept | accept | **REFUSE** | **REFUSE** | **REFUSE** |
| p2 `compressBound(u32) -> u64` | accept | accept | accept | accept | accept | accept |
| p6 `crc32(crc: u64, ptr, len: u16)` | accept | accept | accept | **REFUSE** | **REFUSE** | **REFUSE** |
| p13 `crc32(crc: u32, ptr, len: u32) -> u64` | accept | accept | accept | accept | accept | accept |
| p10 `uncompress(ptr, @destLen: u64, ptr, u32)` | accept | accept | accept | **REFUSE** | **REFUSE** | **REFUSE** |
| p11 `uncompress(ptr, @destLen: u32, ptr, u32)` | **REFUSE** | **REFUSE** | **REFUSE** | accept | accept | accept |
| p12 `uncompress(ptr, destLen: ptr, ptr, u32)` | accept | accept | accept | accept | accept | accept |
| p3, p4, p5, p7, p8 | refuse everywhere | | | | | |

The Windows refusals read, from clang: *"implicit conversion loses integer precision: 'uint64_t' (aka
'unsigned long long') to 'uLong' (aka 'unsigned long') [-Werror,-Wshorten-64-to-32]"*.

**Three things follow, each a reading of these runs:**

1. **A value parameter has a portable declaration** (the narrower one, p2, p13), because the exemption
   lets C widen it. **An out-parameter of a `long` type has none**: `@destLen: u64` and `@destLen: u32`
   are each refused by one data model, so a package binding `uncompress` portably must use `ptr` (p12,
   whose pointee nothing checks) or ship a shim header of its own (design.md §4.19, *"A shim is a header
   of the program's own"*) converting to `uint64_t *`. That cost exists today and is not this proposal's.
2. **So a publish-time build on one platform proves nothing about a consumer on another data model.** The
   package `zw` (`build/p274-ffi/q8/idx/`, two modules, `bound.hero` with p1's declaration and
   `crc.hero` with `crc32(crc: u64, buf: ptr, len: u32)`): on this Mac `heroes add zw` 0, `check` 0,
   `build` 0, it runs (`113`, `0`); both declarations are REFUSED under the three Windows targets by the
   probe. A Mac author's publish-time build passes it; a Windows consumer's first `heroes build` refuses it,
   after an `add` and a `check` that exit 0, which is today's behaviour moved nowhere. Only a build on each
   data model moves it: Q8 (c), legs per platform, or (d), the index recording where it built.
3. **macOS and Linux agreed on every zlib row, but they are not one model**: clang's predefined macros
   (`clang -target <t> -dM -E`) give Linux arm64 an **unsigned `char` and an unsigned `wchar_t`**, where every
   macOS target gives signed ones. `char` the compiler already closes, `-fsigned-char` on Linux arm64 (panel
   161, `compiler/cli/flags.hero:53`; my probe refused `char` as `i8` on that target without the flag and
   accepted it with it). **`wchar_t` stays unsigned with that flag**, so a `wchar_t` parameter declared
   `i32` on a Mac would be refused on Linux arm64 by the same `-Wsign-conversion`: an inference from the
   model, no such binding built there (no container).

### 3c. Who should build, and whether building a stranger's headers is panel 235's C5

Measured with stage 3, a header defining a constant that needs evaluating (`#define PK_LIMIT ((1LL << 40) +
3)`) and a constructor appending a line to a file (`build/p274-ffi/q8/c5/`):

- **Built as the program's own root** (`heroes build main.hero` beside `pk.h`), nothing run: **the file held
  2 lines after the build**, before the binary ever ran. Panel 216's yes covers a program's own headers,
  so this is the language as ratified; it is also exactly what a service would do to a stranger's package
  if it built or tested it as a root.
- **Built as a fetched package** (`heroes add pk` from a `file://` index, then `build`), from nothing, its
  `build/` and `heroes.packages/` removed: **0 lines after `add` and the cold build**, and the program
  printed `1099511627779`, the constant read without running anything (panel 235's R9 C5, now with an
  executor). Each binary, when run, appended one line, as it should.
- **A fetched header including a file outside its tree** (an absolute `#include` of a dummy credential I
  wrote): `add` 0, `check` 0, **`build` 1, `error[package_reads_outside]`**, naming the path and quoting none
  of the file's text in any log (`grep -c` 0 in all three). C1 and C2 hold.

**My reading, stated as one**: a publish-time build that compiles the version **as a fetched package inside
a consumer program, and never runs it**, is under C5 and runs no code of the package (measured, cold). A
`heroes test` of the package, or a build of it as a root, runs its code on the builder's machine (measured,
twice), which is code execution, not C5's question. What stays is **clang itself on hostile input**: a
crash or a cost the header chooses. I found no bound on a clang job's time or memory (`grep -i -E
'timeout|deadline|rlimit'` over `compiler/cli/clang_jobs.hero` and `process.hero` prints none that bounds
one): a question, and a macro bomb I did not run beside other seats.

**Who builds** (Q8's routes): (a) the author's machine alone proves one data model (3b). (b) the service
building on its own platform proves one data model too, and puts clang-on-hostile-input on the service.
(c) **a CI building each version on its legs** is the only route that proves what a consumer on another
platform needs, and it can build as a fetched consumer, never run, with no state of the service at risk.
(d) recording, per version, the platforms where it built, is what makes (c)'s result readable to a
consumer before its first build. I recommend **(c) with (d)**, the build done as a fetched consumer whose
every module holding an `extern` group is compiled (`use`d) and nothing run; (e) leaves today's behaviour,
which is already safe on the building platform (rank 3 holds there) and only late everywhere else.

## 4. The signer's C (Q9), whatever host runs it

**LMS, SHA-256/192, with its state written before each signature: compiled and run.** 064 read cisco
`hash-sigs` at `77688282` and found no SHA-256/192 parameter set. That is true of `master`; the repository's
**`192` branch** (head `d711fa7`, 2026-05-13, `git log -1 origin/192`) has them, as
`LMS_SHA256_N24_H5..H25` = `0x0a..0x0e` and `LMOTS_SHA256_N24_W1..W8` = `0x05..0x08` (`common_defs.h:63-88`
of that branch). Whether those are the numbers IANA assigned since SP 800-208's *"TBD"* is the shared brief's
open question 2 and the historian's; I report only what that code uses. Cloned read-only into
`build/p274-ffi/dl/hash-sigs`, the branch extracted to `build/p274-ffi/dl/hash-sigs-192`, its 25 units compiled with
clang against OpenSSL 3.5.10's SHA-256 (its default, `sha256.h:8`) into `libhss192.a` (78,816 bytes).

`build/p274-ffi/q9/lms_signer.c` (clang `-Wall -Wextra -Werror`): one level, `LMS_SHA256_N24_H5` under
`LMOTS_SHA256_N24_W8` (32 signatures, for the probe). Measured: **public key 52 bytes, signature 784 bytes,
private state 64 bytes**. The update callback writes the state to a new file, `fsync`s it, renames it over the
old one and `fsync`s the folder, and only then answers true. Run:

```
sign 0: made 1, valid 1, state written 1 time(s), counter in the file 0 -> 1
sign 1: made 1, valid 1, state written 1 time(s), counter in the file 1 -> 2
sign 2: made 1, valid 1, state written 1 time(s), counter in the file 2 -> 3
sign with the state write refused: made 0, signature bytes written none, counter 3 -> 3
```

So the property RFC 8554 § 5.4.1 asks is the library's, not the caller's discipline: **a signer whose state
write fails gets no signature**. What it cannot give is the property SP 800-208 § 9.1 is about (as 064
quotes it, *"not sufficient"*): a file can be **copied**, and a restored backup or a second machine holding
the same file signs a leaf twice. No code on this Mac can close that; only custody can.

**PKCS#11 3.2: compiled against two real headers, run against no token.** p11-kit 0.26.6's `pkcs11.h`
(`CRYPTOKI_VERSION_MAJOR 3`, `MINOR 2`) and NSS 3.135's `pkcs11t.h` (3.2) both define `CKM_HSS` (0x4033),
`CKM_HSS_KEY_PAIR_GEN`, `CKK_HSS`, **`CKA_HSS_KEYS_REMAINING` (0x61c)**, `CKM_ML_DSA` (0x1d) with
`CKP_ML_DSA_87` (3), `CKM_HASH_ML_DSA_SHA384`, `CKM_SLH_DSA` and `CKM_XMSS`. `build/p274-ffi/q9/p11_signer.c` finds
a private key by label, reads `CKA_HSS_KEYS_REMAINING` (the token telling how many leaves are left, which is
how a module that keeps the counter says so), and signs a head with `CKM_HSS` and with `CKM_ML_DSA`: clang
`-Wall -Wextra -Werror` accepts it against both headers, links it against `p11-kit-proxy.dylib`, and the run
finds **0 slots with a token**. No module on this Mac implements either mechanism (Homebrew holds no
SoftHSM, OpenSC or ykcs11, `ls /opt/homebrew/opt`). So: **the interface exists in the standard's newest
header; whether a device the author can buy implements `CKM_HSS` with SHA-256/192 and `CKM_ML_DSA` is
unrun**, a question for the historian with a vendor's data sheet, and for a run with the device.
`CK_ULONG` is `unsigned long`, measured 8 bytes here and, by the LLP64 model, 4 on Windows (unrun): a
binding of it is exactly § 3's width question.

**A rented key service, read from the clients installed here**:

- **Google Cloud KMS**: the generated client of Google Cloud SDK 546.0.0
  (`googlecloudsdk/generated_clients/apis/cloudkms/v1/cloudkms_v1_messages.py:1936-1950`) names
  `PQ_SIGN_ML_DSA_44`, `_65`, **`PQ_SIGN_ML_DSA_87`** (*"security level 5. Randomized version"*),
  `PQ_SIGN_SLH_DSA_SHA2_128S` and its SHA-256 pre-hash form; `grep -i -E 'stateful|lms|hss|xmss'` over the
  file prints nothing. So **ML-DSA-87 yes, LMS/HSS no**, by that client. A signer calls it over HTTPS
  (`asymmetricSign`), which a Heroes program with Rebel's `http` and `oauth2` could do with no C of its own;
  unrun (a paid account).
- **AWS KMS**: the only model on this Mac is botocore 1.34.22, vendored inside the Google SDK; its `KeySpec`
  and `SigningAlgorithmSpec` name no ML-DSA and no LMS. That copy is old and **does not settle AWS today**: a
  question.
- **Azure**: no client here; unrun.

So no service I could read keeps an LMS counter for the signer. The one hardware module on this Mac that
signs ML-DSA-87, the Secure Enclave, keeps no LMS either (§ 2: CryptoKit names no LMS).

### 4b. The same signer as a Heroes program: built and run, with one shim

Whatever host runs the signer, Q1 makes the publishing service a Heroes program, so I asked whether a Heroes
program can be the LMS signer through the FFI (design.md §1.11: crypto *"comes from a package the program
carries or from a C library through the FFI"*). `build/p274-ffi/q9/hero-signer/signer.hero` (164 lines,
formatted by `heroes-3 fmt`) binds `hss.h` and `hss_verify.h` with `extern` groups, writes both callbacks in
Heroes (the state copied out of C's buffer by a `memcpy` whose destination is `@dest: [u8] counted_by n
lent`, hex-encoded since a `str` is UTF-8, then `hero_file_stage` and `hero_fs_replace`, which flush the file
and its folder), and is built by stage 3 with `--include` and `--library`. Run:

```
public key 52 bytes, signature 784
key made: true, counter 0000000000000000
sign 0: made true, valid true, counter 0000000000000000 -> 0000000000000001
sign 1: made true, valid true, counter 0000000000000001 -> 0000000000000002
sign 2: made true, valid true, counter 0000000000000002 -> 0000000000000003
state write refused: made false, signature all zeros true, counter 0000000000000003 -> 0000000000000003
```

**What it cost, measured**: the direct binding is refused, correctly, by header verification:
`error[ffi_callback_type]: update_private_key of hss_generate_private_key is not the callback the header
declares ... clang read the header, and it says bool (*)(unsigned char *, unsigned long, void *)`. Inside a
function-pointer type only an integer's spelling may move (`compiler/emit/callback_variant.hero:27-28`), and
**no Heroes type spells `unsigned char *` there**: `ptr` is `void *`, and `cstr` was refused the same way.
So the binding needs a 35-line shim header of the program's own (`hss_shim.h`, design.md §4.19's route): a
trampoline of the header's exact type that calls the program's `bool (*)(void *, size_t, void *)` carried in
the context. Two more frictions, both the program's to fix and both told precisely by the compiler: the two
parameter-set constants are `int` in `hss.h`, not `u32` (`ffi_constant_type`), and `hash-sigs` reads the
state as a 24-byte prefix before the whole 64, which my first read callback refused. And the library first
linked OpenSSL's SHA-256, told `ffi_missing_link: the library hss192 needs SHA256_Final, SHA256_Init and
SHA256_Update`; I rebuilt it with its portable SHA-256 (`USE_OPENSSL 0`, as 064 measured it) and the C signer
gave the same four lines again. **A byte pointer as a callback's parameter having no Heroes spelling** is a
gap of the FFI that predates this sitting; `gh issue list --search 'callback "unsigned char"'` and
`'ffi_callback_type pointer'` found defect 3014 (the `long long` integer case, closed) and nothing on a
pointer, which is a statement about my search words. The coordinator may want it filed; a seat files
nothing.

**And a platform question the signer carries**: `hash-sigs`' `param_set_t` is `uint_fast32_t`, which this
Mac's SDK makes `uint32_t` (`stdint.h:46`, and a `_Static_assert` of `sizeof == 4` compiles). My binding holds
`@lm_type: u32` to that. glibc's width for `uint_fast32_t` on 64-bit Linux I have not read on a Linux machine
(no container): if it is 8 bytes, the same source is refused there, the § 3 shape again. That is my second
prediction below.

## 5. Q7's keys at the boundary

**Held as a constant in Heroes, beside `HEROES_INDEX`, nothing crosses into C**: `build/p274-ffi/q7/main.hero`
holds the Secure Enclave's real ML-DSA-87 public key (§ 2's, 2,592 bytes) as `constant INDEX_KEY_MLDSA87:
str`, 5,184 hexadecimal digits on one line, in `HEROES_INDEX`'s exact form
(`compiler/fetch/index_source.hero:49-50`). `heroes-3 fmt --in-place` leaves that 5,190-column line as it is
(it changed only two blank lines elsewhere), the program builds, and decodes it in Heroes to 2,592 bytes whose
first and last are 141 and 192, what `xxd` reads of the key file. A line past the formatter's 120 columns has
a precedent inside `compiler/`: `compiler/cli/value_judged.hero` holds one of 4,730 (`awk` over `git ls-files
'compiler/*.hero'`). The LMS public key is 52 bytes (§ 4's run), 104 digits. Under 3237's *3a* the verifier
is Heroes, so the key is read by Heroes and **a rotation is a new literal in `compiler/` and a new release:
no header, no runtime part, no `HERO_RUNTIME_ABI`** moves.

**What would touch the runtime**: a key held as bytes in a runtime part (route (b) or (c) of Q6 with the key
in C) would sit in **every program**, as § 1b measured of today's compiler-only SHA-256, and a rotation would
move the runtime's sources key, so every program's runtime object is rebuilt once, without moving the ABI
number (data changes no declaration, `heroes_runtime.h:19`). A verifier in C taking the key as `const uint8_t
*pk, int64_t pk_count` from Heroes (as my CryptoKit door does) keeps the key in Heroes and its door's ABI
unchanged by a rotation. So: **the key lives in `compiler/`, never in `runtime/`**, whichever verifier route
is chosen.

## The seat's output

- `verdict`: **object** (no veto: nothing measured here breaks the C ABI or makes a binding categorically
  harder).
- `section`: design.md §4.19 (*"a wrong type in an `extern` is a compile error"*, verified by clang against
  the header the build reads) and §1.11; spec § 13's exemption (`spec/heroes-spec.md:418-419`); design.md
  Part 7 item 10 (*Sized integers*), whose correction of 2026-11-06 (panel 234's R10) says *"a parameter has
  a spelling every leg shares"* and *"What has no shared spelling is a **field**"*: my `uncompress` probes
  (§ 3b) find an **`@` parameter pointing at a C `long`** with no shared spelling either, `u64` refused under
  LLP64 and `u32` under LP64, `ptr` alone passing. **What a publish-time build proves across platforms
  design.md does not cover**: I found no sentence on it (`grep -n -i -E
  'publish|974|built against|per platform|each platform' docs/design.md`; line 2603 names 974 only as *"its
  own question of a bindings module"*).
- `experiment`: SHA-384 and SHA3-384 as a runtime part (`build/p274-ffi/q5/sums.c`): clang accepted it, the
  seed's one line built `heroes` with it, NIST vectors and 1,001 lengths agreed with CommonCrypto and
  OpenSSL, and a Heroes `extern` of the new door built and matched `hashlib`. CryptoKit doors in Swift
  (accepted at macOS 26.0, refused at 15.0); OpenSSL 3.5.10 and 4.1.1 probes (ML-DSA-87 yes, LMS no); a
  Secure Enclave ML-DSA-87 signature verified by OpenSSL. PKCS#11 3.2 signer accepted against p11-kit's and
  NSS's headers (no token). LMS SHA-256/192 signer through `hash-sigs`' `192` branch, in C and as a Heroes
  program (one 35-line shim). zlib bindings: 13 declarations built by stage 3 here, then the compiler's own
  judgement asked under six targets, calibrated against those 13.
- `argument`: Nothing here changes how a Heroes value crosses C: shape A is text, the verifier is Heroes,
  and a key held in `compiler/` moves no header and no ABI. My objection is line 4. A build proves a binding
  against the header of the platform that builds it, nothing more: zlib's `compressBound(u64)` and
  `crc32(crc: u64, ...)` pass `add`, `check` and `build` here and are refused under Windows' data model by
  the compiler's own probe, and `uncompress`'s `@destLen` has no declaration both models accept. And a
  stranger's package built as a root ran its header's code twice; built as a fetched consumer, none. Line 4
  promises more than one build gives, and says neither where nor how.
- `prediction`: **At M-delivered-toolchain's close, the package `zw` (`build/p274-ffi/q8/idx/`: zlib's
  `compressBound(sourceLen: u64) -> u64` and `crc32(crc: u64, buf: ptr, len: u32) -> u64`), whose `add`,
  `check` and `build` exit 0 on this Mac, has its first `heroes build` on Windows x86_64 (the box or the CI
  leg) refused `ffi_parameter_type` on both declarations, after an `add` and a `check` that exit 0; and there
  `uncompress(dest: ptr, @destLen: u32, source: ptr, sourceLen: u32) -> i32` builds while `@destLen: u64` is
  refused, the reverse of this Mac.** A second, weaker, resting on glibc's header which I have not read on
  Linux: `build/p274-ffi/q9/hero-signer/signer.hero`, which builds and signs here, is refused on Linux x86_64
  at `@lm_type: u32`, `uint_fast32_t` being 8 bytes there.
- `condition`: **approve** when line 4 says (i) the version is built **as a fetched package inside a consumer
  program that `use`s every module holding an `extern` group, and nothing of it is run** (C5's ground,
  measured to run no header code cold); (ii) **on at least one LP64 and one LLP64 platform** (Q8 (c), the
  CI's legs), never on one machine alone; (iii) **on a host that holds no signing key**; and (iv) the index
  records, per version, the platforms where it built (Q8 (d)). Separately, not a condition of this verdict:
  route (c) of Q5 on the **build path** puts CryptoKit, hence a Swift member and its runtime, under every
  `check` on macOS, and OpenSSL 3.5's file under Linux; route (a), 246 lines of C and about 6 KB in every
  program, or Q5' (f) avoids both. **What would change the verdict the other way**: a Windows run of `zw`
  that **builds**, which would mean my cross-target probe misjudges the compiler, and § 3b would be withdrawn.

## Custody

**My recommendation, resting on § 2 and § 4's runs: split the two keys by what each needs, and keep the
signer off the builder.**

- **ML-DSA-87 in the Secure Enclave of the author's Mac.** Measured: CryptoKit's `SecureEnclave.MLDSA87`
  (macOS 26.0 and later) made a key from a plain command-line binary, signed a head, and OpenSSL 3.5.10
  verified that signature (FIPS 204's bytes). Nothing bought. **Its cost**: the enclave's key cannot be
  exported or backed up (its 2,817-byte blob is encrypted to that enclave), so losing the Mac is a key
  rotation, which must be prepared before it is needed: the next ML-DSA public key announced in a head
  signed by the current keys, or compiled into the next release (Q7 (b)). A rented alternative read here:
  Google Cloud KMS's client 546.0.0 names `PQ_SIGN_ML_DSA_87`, at a monthly price and a provider trusted
  (unrun, a paid account).
- **LMS as HSS with two levels, the top tree offline.** No system library, enclave or key service I could
  read keeps an LMS counter: CryptoKit names no LMS, Google Cloud KMS names none, OpenSSL verifies only (from
  3.6.0, and Homebrew's 4.1.1 is built without it), AWS and Azure unread, and PKCS#11 3.2 defines `CKM_HSS`
  and `CKA_HSS_KEYS_REMAINING` but no token here implements them (whether a device the author can buy does,
  with SHA-256/192, is the historian's question and a run with the device). So: the top LMS key generated on
  a machine never networked and kept there, used only to sign bottom trees; a bottom tree's 64-byte state on
  the author's Mac, written and flushed before each signature, which `hash-sigs` enforces itself (measured:
  a refused write released no signature, in C and in Heroes), with reservations so a crash loses leaves and
  never reuses one. **Never restored from a backup**: SP 800-208 § 9.1's *"not sufficient"* is about exactly
  a copyable file. A doubtful bottom state is answered by retiring that bottom tree and signing a new one
  with the offline top. **Its cost**: one offline machine or medium, a written procedure for a lost Mac and a
  doubtful state, and heads signed only when the author's Mac is on, which ties open question 7 (how often
  the log signs) to the author's hours.
- **The signer never runs where strangers' packages are built.** Measured (§ 3c): a header built as the
  program's own root ran its constructor twice during the build; a host that does that and holds the keys
  is the one outcome no counter repairs.
- **If Q6 (d) is weighed**: SLH-DSA keeps no state, so this whole paragraph's counter disappears. OpenSSL
  3.5.10 fetches `SLH-DSA-SHA2-256s` (measured); CryptoKit names none; Google Cloud KMS names only the
  128s set. Whether the profile admits it is the historian's.

**Files, as the coordinator asked (02:33 on 2026-12-21)**: everything I wrote was already inside my copy, under
`build/ffi/`, which is inside the repository root and git-ignored (`.gitignore:7:/build`); at 02:33:03 I moved
it with `mv` to `build/p274-ffi/`, the coordinator's path, and rewrote this report's paths. The harness
itself had written four capture files of my background commands outside the root, in its own folder
`/private/tmp/claude-501/.../tasks/` (`b11huckpg`, `bcqjhp2pr`, `btpfeyvld`, each 22 bytes, `[exited with
code 0]`, and later `buhr3o56l`); I moved those four with `mv` into `build/p274-ffi/harness-task-logs/`
at 02:33:13 and about 02:35. I used no session scratchpad.

## What I could not run

Linux and Windows builds (no container, no box, by the coordinator's instruction): every Linux and Windows
column in § 3b is a cross-target type-check of the compiler's probe shape, calibrated against 13 real builds
here, never a platform build. CNG's SHA3-384 and ML-DSA (no Windows header here). Which Linux
distributions ship OpenSSL 3.5 or 3.6 with LMS. An LMS signature verified by OpenSSL (no LMS-enabled build
here). The PKCS#11 signer against a token. Any cloud key service (paid). AWS's current KMS model (the only
copy here is botocore 1.34.22). A clang macro bomb against a build (not beside other seats). glibc's
`uint_fast32_t` width. `measure --refresh` and every paid run.

## Commands

All in `.claude/worktrees/274-ffi-pragmatist/`, stage 3 unless said.

- the three stages, each in the background, logs `build/p274-ffi/stage{1,2,3}.log`;
- `xcrun --show-sdk-path`, `--show-sdk-version`; `clang --version`; `swiftc --version`; `sw_vers`; `ls
  /opt/homebrew/opt`; `grep` of each OpenSSL keg's `opensslv.h`, `core_names.h`, `configuration.h`; `openssl
  list -signature-algorithms` and `-digest-algorithms` for 3.5.10 and 4.1.1; `grep` of OpenSSL 4.1.1's
  `CHANGES.md` and `NEWS.md`;
- `find` for `pkcs11*.h`, `bcrypt.h`, botocore's KMS model; `grep` of p11-kit's and NSS's PKCS#11 headers;
  `python3 -I` over botocore's `service-2.json`; `grep` and `sed` of Google Cloud SDK 546.0.0's
  `cloudkms_v1_messages.py`;
- `grep` of the SDK's CommonCrypto, Security and CryptoKit `.swiftinterface`;
- `build/p274-ffi/q5/`: `kat.c` at `-O2`, `-O0` and under ASan and UBSan; `bench.c` and `bench_naive.c` at
  `-O0` and `-O2`, three runs each, `uptime` before and after;
- `build/p274-ffi/rt-a/`: the runtime copy, the seed's one line with it, `clang -c` and `size -m` of
  `runtime.c` both ways at `-O0` and `-O2`, `heroes-3 build` of `door/main.hero` and `door/wrong.hero` with
  `HEROES_RUNTIME`, and of the two-line program both ways, `nm`, `python3 -I` `hashlib`;
- `build/p274-ffi/q6/`: `swiftc -typecheck` at macOS 15.0, `swiftc -emit-library -static` at 26.0,
  `pq_main.c` linked and run, `enclave_dump.swift` and `ossl_verify.c`, `ossl_probe.c` against 3.5.10 and
  4.1.1;
- `build/p274-ffi/q8/params/`: `heroes-3 check` and `build` of 18 programs, then 4 more, `verdicts.log`;
  `heroes-3 build --emit-c` of p1; `build/p274-ffi/q8/xt/`: `gh api` (GET) of zlib 1.3.1's two headers, 13
  probe files and `char_probe.c` under `clang -target <six targets> -ffreestanding -fsyntax-only`, `clang
  -target <t> -dM -E`; `build/p274-ffi/q8/app/`: `heroes-3 add zw`, `check`, `build`, run;
  `build/p274-ffi/q8/c5/`: the root build, the fetched `add`/`check`/`build` twice (the second from nothing),
  both binaries run, `wc -l ran.txt`; the outside-include package, `grep -c` of its logs;
- `build/p274-ffi/dl/`: `git clone` (read-only) of `cisco/hash-sigs`, `git branch -r`, `git grep` per branch,
  `git archive origin/192`, its 25 units built twice (OpenSSL's SHA-256, then its portable one);
  `build/p274-ffi/q9/`: `lms_signer.c` both ways, `p11_signer.c` against p11-kit (linked, run) and NSS
  (`-fsyntax-only`), `hero-signer/signer.hero` built with `--include` and `--library` and run;
- `build/p274-ffi/q7/main.hero`: `heroes-3 fmt --in-place`, build, run, `xxd`; `awk` over `git ls-files
  'compiler/*.hero'` for the longest line;
- reads: `grep`/`sed` of design.md §1.11, §4.19 and Part 7 item 10, spec § 13, `runtime/hero_compiler.h`,
  `runtime.c`, `parts/sha256.c`, `hero_crypto.h`, `hero_crypto_pbkdf2.h`, `hero_crypto_cryptokit.{h,swift}`,
  `hero_os.h`, `heroes_runtime.h`, `compiler/module/fingerprint.hero`, `compiler/cli/macos_floor.hero`,
  `compiler/cli/pointee.hero`, `compiler/emit/callback_variant.hero`, `compiler/cli/compiling.hero`,
  `compiler/cli/flags.hero`, docs/panel/235's C5 and R9, docs/measurements/064, the critic's `idx2` and `zapp`
  (read, never run there);
- GitHub, read-only: `gh issue list --search` twice, `gh api` GET of zlib's headers.
