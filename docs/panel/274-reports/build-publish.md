# Panel 274, the build-and-measure lane for R1, R3, R5 and R11 (the ffi-pragmatist's seat, second pass)

Written as I went, from 03:22 on 2026-12-21 (`date` read `Mon Dec 21 03:22:37 CET 2026`), in the copy
`.claude/worktrees/274-build-publish/` (detached at `6ba5b3d4f`). Every probe, binary, certificate and log below
lives under that copy's `build/`. No Docker container, no Windows box, no paid run, no API request; GitHub read
only. A Linux or Windows fact below is **unrun** or a **cross-target type-check that says it is one**.

## The compilers

| stage | command | `--version` second line | time (beside other work) |
|---|---|---|---|
| 1 | `clang -I runtime seed/heroes.c runtime/runtime.c -o build/heroes-1` | `sources 6a6f271f7d98b0d9` | `real 18.22`, 03:22:53 to 03:23:12 |
| v0.7.0 | `git archive v0.7.0 seed runtime ...` into `build/v070/`, then the same clang line there, `-o heroes-070` | `heroes 0.7.0`, `sources 6a6f271f7d98b0d9` | `real 19.04`, 03:23:41 to 03:24:00 |
| 2 | `build/heroes-1 build compiler/main.hero -o build/heroes-2` | `sources 66d3f5af643abfd2`, not the tree's | `real 314.24`, `user 234.55`, `sys 60.55`, 03:23:22 to 03:28:37 |
| 3 | `build/heroes-2 build compiler/main.hero -o build/heroes-3` | **`sources 7054be7c6f54261f`**, the tree's: every judgement below is this compiler's | `real 266.03`, `user 198.71`, `sys 47.86`, 03:28:50 to 03:33:16 |

Stage 3 was copied to the copy's root as `heroes` (`cmp` silent), where the write hook looks for the tree's
compiler; `git check-ignore heroes` names it ignored.

**v0.7.0's seed is this tree's seed, byte for byte** (`cmp build/v070/seed/heroes.c seed/heroes.c` silent;
`git rev-parse v0.7.0^{commit}` is `604f28486`, 517 commits before `6ba5b3d4f`), which is why both stage 1s print
one key. The runtime has moved since (`git diff --stat v0.7.0 6ba5b3d4f -- seed/ runtime/`: `runtime/runtime.c`
among 70 files), so `heroes-070` was linked with **v0.7.0's own runtime**, from its tag. macOS and Linux users of
v0.7.0 build exactly this binary (`.claude/rules/records.md` § Release tags: *"macOS and Linux keep building
from the seed"*).

## 1. R3: v0.7.0 against an index that serves shape A

**How v0.7.0 was pointed at loopback, read from its sources.** `build/v070/compiler/fetch/address.hero:79-106`
admits `https://` and `file://` and nothing else, so the server speaks TLS. `transport.hero:13-84` runs `curl`
by PATH, `-q` first (*"so no `.curlrc` adds an option"*), `--proto =https,file`. So: a throwaway CA and a leaf for
`IP:127.0.0.1` and `DNS:index.heroes-lang.org` (`build/p1/tls/`, OpenSSL 3.5.10, two days), a static HTTPS
server of my own (`build/p1/serve.py`, Python's `http.server` wrapped in TLS, one file per address, run under
`timeout 900` with its output to `/dev/null` and its request log bounded at 64 KiB, stopped by PID afterwards,
`lsof` and `pgrep` then empty), and two ways in:

- **the catalogue's `index` line**, `index = "https://127.0.0.1:8443/<folder>"`, with `CURL_CA_BUNDLE` naming the
  CA in the environment. Measured first that curl 8.7.1 honours it under `-q`: without it `curl: (60) SSL
  certificate problem`, with it exit 0. v0.7.0's own `curl` words are untouched;
- **v0.7.0's real default address**, no `index` line (`written_index("")` returns `HEROES_INDEX`,
  `index_source.hero:49-50,64-67`): a `curl` wrapper first on PATH (`build/p1/wrap/curl`, four lines) that keeps
  v0.7.0's `-q` first and adds only `--connect-to index.heroes-lang.org:443:127.0.0.1:8444` and `--cacert`.

The indexes are copies of the critic's (`274-critic-scratch/idx` and `idxA`, copied, never edited there), under
`build/p1/www/`: `today/` (the `sha256-` line, the control); `shapeA/`, whose `versions` line is shape A with the
**true** SHA-384 and SHA3-384 of the unchanged listing (the critic's `idxA` line carries `528d...` and `f0a0...`,
which are not digests of that listing: `python3 -I` `hashlib` reads `f738...` and `a276...`); and `shapeA2/`,
whose listing is rewritten in **one assumed two-hash form**, `<sha384> <sha3-384>  <name>` per file and shape A
over it. R4 leaves that form undefined; `shapeA2` is an assumption, said as one.

| run (v0.7.0's `heroes-070`, 03:24 to 03:26) | exit | v0.7.0's exact words |
|---|---|---|
| `add json`, index `today/` (control) | **0** | `added json 1.4.2` / `wrote heroes.toml` (the entry `sum = "sha256-c5e9...b463"`) |
| `add json`, index `shapeA/` | **1** | ``error[index_refused]: line 1 of the index's `json/versions` is not `<version> <sum>`: `1.4.2 sha384-f738ff53...2558 sha3-384-a2768aa3...87a6` `` (the line quoted whole); `heroes.toml` left as it was |
| `add json`, **no `index` line**, the wrapper routing `index.heroes-lang.org` to `shapeA2/` | **1** | the same message, its own digests; no `heroes.toml` written |
| `fetch`, a catalogue holding the control's `sha256-` entry, index `shapeA/` (only `versions` changed) | **0** | `placed json 1.4.2 heroes.packages/json@1.4.2-fc982a230fbb6a7a`: v0.7.0's `fetch` never reads `versions` |
| `fetch`, the same entry, index `shapeA2/` (the listing's form changed, **every file's bytes the same**) | **1** | ``heroes.toml:5: error[sum_mismatch]: the listing of json 1.4.2 at the index `https://127.0.0.1:8443/shapeA2` sums to `sha256-ade0...2541`, and the catalogue's `sum` for it is `sha256-c5e9...b463`: the package is not the one its entry was written for, and nothing was fetched`` |
| `add json`, **no `index` line, today's real DNS** | **2** | ``error[unreachable]: `curl` exited 6 reading `https://index.heroes-lang.org/json/versions`: curl: (6) Could not resolve host: index.heroes-lang.org`` |

`dig +short index.heroes-lang.org` (A and AAAA, 03:26:02) printed nothing: **the name has no address today**, so
the last row sent no HTTP request to anyone. The server's log shows what v0.7.0 asks for: `GET
/<name>/versions` first, then the listing, then each file; **no `Accept-Encoding` header** on any request
(3218's *4c* gzip is the new compiler's, not v0.7.0's), and no other file. So a file naming the index's format,
read first (the critic's question in R3), is a file **v0.7.0 never asks for**: it could serve only the
releases after the one that adds it.

**What these runs say, each a reading of a row above:**

1. **v0.7.0's `add` from the Heroes index fails at every moment of the plan, with a true message each time**:
   `unreachable` (exit 2) while the domain is unconnected, `index_refused` (exit 1) once it serves shape A. The
   second is true in v0.7.0's own grammar (its `sum` is `sha256-` and 64 digits, `module/sums.hero`) but reads
   as a malformed index: it does not say that a newer `heroes` reads it.
2. **The one FALSE message is `fetch`'s `sum_mismatch`**: *"the package is not the one its entry was written
   for"*, printed over identical file bytes because the listing's form changed. It needs a v0.7.0 catalogue
   entry made against an index that later changes its listing. **That can happen only if the index a v0.7.0
   entry was written against ever served today's form and then changed in place.**
3. **So the order of connecting the domain is what keeps everybody told the truth**:
   (i) the bucket never serves today's `sha256-` form at the address any released compiler defaults to; the
   private trial, if it needs today's form, reads it through a catalogue's `index` line at another address
   (3224's comment puts the connection after the trial, the author's act); (ii) the release that reads shape A,
   the signed head and the new listing is **published first**; (iii) the custom domain is connected after it,
   already serving the final form, so no v0.7.0 entry against `index.heroes-lang.org` can exist and row 5's
   false message cannot arise from it. Reversed (the domain serving today's form first, then switched), every
   v0.7.0 user who added a package meets row 5's accusation at their next `fetch` on a clean checkout.
4. **The sentence to v0.7.0's users**, true at every moment of that order, for the release notes of the release
   that lands shape A (spec § 1 moves, so `Y` moves, `.claude/rules/records.md` § Release tags) and wherever the
   site says how to add a package; v0.7.0's own binary cannot print it:
   *"heroes 0.7.0 cannot read the Heroes index: its sums are SHA-384 and SHA3-384 from heroes 0.8.0 on, and 0.7.0
   reads SHA-256 alone. Under 0.7.0, `heroes add` with no `index` line ends `error[unreachable]` or
   `error[index_refused]`; neither means the index or a package is damaged. Install 0.8.0, then run `heroes add`
   again for each package, since 0.8.0 does not read the sums 0.7.0 wrote."*
   The number `0.8.0` is the release rule's arithmetic, not a decision; the last clause holds only if the new
   compiler refuses a `sha256-` entry (spec § 1's three lines replaced, the proposal's line 3), and the words the
   new compiler prints for that entry are the synthesis's to write, unrun here.

## 3. The publish path: the step after the generator's `write`, built and run

**The input.** `rebel/generators/package_index/` on `dt-index` (`git show dt-index:<path>`, head `724119be5`,
never checked out): `main.hero` says *"which host, and the upload, are the publishing step's, never this
program's"*, and its `write <folder>` leaves `<name>/versions`, `<name>/<version>/list`, `files/` and
`compilers`. I did not run the generator: its `write` builds every release's compiler from its tag
(`compilers.hero`), and its `check` places Rebel through `heroes add`. The step reads only each
`<name>/versions`, so I fed it a folder in that layout (`json` and `zw` copied from Parts 1 and 2, then lines
appended by hand), said so.

**The step, a Heroes program with Rebel** (`build/p3/head/head.hero`, 415 lines as `heroes fmt` leaves
them, `check` 0), Q1 making the service one:

- `head keys <enclave|software>`: an LMS SHA-256/192 key (one tree, `LMS_SHA256_N24_H10` under
  `LMOTS_SHA256_N24_W8`, 1,024 heads, small for the run) and an ML-DSA-87 key;
- `head sign <index> <log>`: every `versions` line becomes a leaf `<name> <line>`; a logged leaf the index no
  longer publishes as it was is **refused before anything is signed**; the new leaves are appended to
  `log/leaves` (written whole beside its place, flushed, renamed, the folder flushed: the runtime's
  `hero_file_stage` and `hero_fs_replace`); the head body is `index.heroes-lang.org/log`, the size, and the
  roots of **two RFC 9162 trees over the same leaves, one SHA-384 and one SHA3-384**, from Rebel's
  `crypto.sha384` and `crypto.sha3_384` (the service may use Rebel; the compiler may not). Then the LMS
  signature, the ML-DSA-87 signature, both verified, and only then the head put in place the same durable
  way. The leaf's text, the two trees and the body are **assumptions** (the critic's R4 leaves all three
  undefined); the C2SP formats are SHA-256 only (historian C1, T2), so none is a standard's.
- **LMS** through hash-sigs' `192` branch (`d711fa7`, copied from my earlier seat's extraction), rebuilt here
  with its portable SHA-256 and threads (`build/p3/hash-sigs-192/mine/libhss192t.a`, 25 units, `clang -O3`),
  bound through my earlier seat's 35-line shim, unchanged.
- **ML-DSA-87** through a Swift `@c` door (`build/p3/head/enclave.swift`, 85 lines, a dylib at macOS 26.0):
  `SecureEnclave.MLDSA87.PrivateKey()` keeps the key in the enclave (its 2,817-byte blob is a handle only this
  Mac's enclave opens), or a software key for a Mac without one, **said as a prototype's: its 32-byte seed
  sits in a file in the clear**.

**Built** by stage 3, `heroes build head.hero --include . --include <hash-sigs> --library .`: `real 170.93`,
`user 129.20` cold (Rebel's packages compiled once), then `user 98.04` and `102.33` for two rebuilds, beside other
work. Header verification held every group: hash-sigs through the shim, the runtime's two doors, and the door.

**Three FFI facts the build taught, each run:**

1. **A Swift door needs no hand-written C header.** The `extern` can name the header swiftc writes
   (`-emit-objc-header-path`): `build/p3/door/main.hero` built against `enclave_generated.h` and ran (`-1`,
   a 3-byte key refused as it should be); with `pk_count: u64` the build exits 1, `error[ffi_parameter_type]:
   pk_count of hero_mldsa87_verify is declared a different sign from the header's long long`. A hand header
   beside it is held too: clang refuses one that disagrees with swiftc's (`conflicting types for
   'hero_mldsa87_verify'` on a count narrowed to `int32_t`). So a Swift member is bound under the same
   compile-time verification as a C library, by design.md §4.19's route.
2. **hash-sigs' update callback is handed a PREFIX, and my earlier seat's two signers truncated the key.**
   The first run's second head was refused; `build/p3/dbg.c` read the kept state: **8 bytes, not 64**, and
   `hss_load_private_key` then failed (`read callback asked 24 bytes (have 8)`). The library hands the
   whole state at key generation and **only the 8-byte counter at each signature** (`hss_reserve.c:85`,
   `update_private_key(w->private_key, PRIVATE_KEY_INDEX_LEN, ...)`), to be written over the start of the kept
   state. A callback that writes what it is handed as the whole file (my earlier seat's `lms_signer.c` and
   `signer.hero`, and my own first version) truncates the key at the first signature: it **fails closed**,
   since the next process loads nothing and signs nothing, so no leaf is reused, **but the key is lost**. The
   earlier seat's runs signed inside one process and never loaded again, so they could not see it; their
   *"a refused write released no signature"* stands, and their signers would have lost the key on the next
   run (a correction of my seat's report of 02:13, written here as its own record). Repaired: the callback lays
   the prefix over the kept state. A key that cannot survive one restart is what SP 800-208 § 9.1's custody
   is there to stop, and this one was a matter of one line of the callback, not of the custody.
3. **The order inside `sign` decides what a failure leaves.** Leaves are durable before the signature, so a
   failed signature or head write leaves the head shorter than the leaves; the first version then answered
   *nothing new* and would have left them unsigned. Repaired: a head is signed whenever its size is not the
   leaves' count.

**Run** (`build/p3/run2/`, the ML-DSA-87 key in the Secure Enclave, every run its own process, 03:43 to 03:46):

| step | what was published | exit | the program's words | counter (kept state) | `log/head` |
|---|---|---|---|---|---|
| keys | | 0 | `keys made: LMS H10/W8 public 52 bytes, counter 0000000000000000; ML-DSA-87 (enclave) public 2592 bytes, blob 2817 bytes` | 0 | none |
| 1 | json 1.4.2, zw 1.0.0 | 0 | `head 2 written: 2 new leaves, LMS 904 bytes (counter ... -> ...1), ML-DSA-87 4627 bytes, both verified` | 1 | 2 leaves |
| 2 | nothing | 0 | `nothing new: no leaf spent` | 1 | 2 |
| 3, 4 | zw 1.0.1, then json 1.4.3 | 0, 0 | `head 3 written`, `head 4 written` | 3 | 4 |
| 5 | zw 1.0.2, **the state's write refused** (its staging path made a folder) | 1 | `refused: LMS made no signature, its state not written (counter ...3 -> ...3); no head released` | **3** | 4, bytes unchanged |
| 6 | json 1.4.4, **the head's write refused** | 1 | `refused: the head could not be written; its two signatures dropped, never released, LMS leaf ...3 spent` | **4** | 4, bytes unchanged |
| 7 | nothing (the head lags) | 0 | `head 6 written: 0 new leaves ... (counter ...4 -> ...5)` | 5 | 6 |
| 8 | nothing | 0 | `nothing new: no leaf spent` | 5 | 6 |
| 9 | json 1.4.2's sum rewritten in place | 1 | ``refused: the log holds `json 1.4.2 sha256-c5e9...b463`, which the index no longer publishes as it was`` | 5 | 6 |

**Held by code that shares none of the program's hashing** (`build/p3/verify_head.c`, OpenSSL 3.5.10 and
hash-sigs): both roots recomputed from `log/leaves` with OpenSSL's SHA-384 and SHA3-384 give the head's
body byte for byte (6 leaves, and 1,001 in `run3/`); hash-sigs verifies the LMS signature (`valid 1`, and `0`
with one bit of the body flipped); **OpenSSL verifies the Secure Enclave's ML-DSA-87 signature** (`valid 1`).
**Cost of one head**: `real 0.04` to `0.08` s over 2 to 6 leaves; over 1,001 leaves (`run3/`, the software key)
`real 0.80`/`user 0.54` and `real 0.77`/`user 0.62`, beside Rebel's build at load 19 to 9. A head of a log
of n leaves recomputes both trees, O(n), and my `holds` is O(n²): a prototype's, not a design.

**A verb, or the program's own word?** `.claude/rules/cli-surface.md` § One command, the stopping rule
(panel 016): *"A capability enters the surface only if the fixpoint invocation, the golden harness or the
design.md Part 11 harness must type it, or it has a measured Part 11 effect."* None types *sign a head*: the
fixpoint builds the compiler, the golden harness judges programs, and no Part 11 effect is a signer's. So
**it is a program's own word**, `heroes run <signer>/main.hero -- sign <index> <log>`, as `package_index`'s
`write` and `check` are (its header: *"no capability of `heroes` is asked for (CLAUDE.md § 10: nothing a user
types)"*). **And not the generator's own word**: `write` builds compilers and line 4 adds strangers' headers
to what that host compiles, while my earlier seat measured a header built as a program's root running its
constructor during the build (`274-ffi-pragmatist` § 3c). The signer is a second program, run where the keys
are and nothing is built; the generator hands it a folder. What a package's AUTHOR types to publish (Q1b) is
another question, which this step does not answer.

## R11: how many heads a height-20 tree gives, and what SP 800-208 then asks

**Measured** (`build/p3/lms_bench.c`, hash-sigs `192` with threads, `LMOTS_SHA256_N24_W8`, the state written
and `fsync`ed, renamed and its folder `fsync`ed before each signature leaves, beside stage 3 and other work):

| tree | keygen | signing | signature |
|---|---|---|---|
| height 10 (1,024 heads) | `wall 0.93 s`, `cpu 3.62 s`, 8 threads | 100 at **5.76 ms** each | 904 bytes |
| height 15 (32,768 heads) | `wall 32.35 s`, `cpu 116.40 s`, 8 threads, load 5.6 to 11.6 | 1,000 at **8.19 ms** each | 1,024 bytes |
| height 20 (1,048,576 heads) | **not run**: height 15 times 32 is about 3,725 s of CPU, about 1,035 s of wall on 8 threads, arithmetic | | **1,144 bytes** (`hss_get_signature_len`, no key made) |

(`lms_bench.c` has the same prefix-truncating callback as point 2 above; it signs in one process, so its
clocks stand: the counter's write and its `fsync` cost the same.)

**Heads a height-20 tree gives at each rate** (`python3 -I`, 2²⁰ heads; no publishing rate exists yet,
00-shared § 6 question 7):

| how heads are signed | heads a day | a height-20 tree lasts |
|---|---|---|
| one a second, R2's ceiling of one write a second to one key (historian Z2) | 86,400 | **12.1 days** |
| one per publish at three publishes a minute (crates.io's rate as the historian's P6 paraphrases it) | 4,320 | **242.7 days** |
| **batched, at most one a minute**, whatever the publish rate | ≤ 1,440 | **at least 728 days (1.99 years)** |
| one per publish at 100 publishes a day | 100 | 28.7 years |
| one an hour (batched, or a freshness head) | 24 | 119.6 years |

So **the tree's life is set by the batching interval, not by the publish rate**: a head per publish ties
the key's life to a rate nobody can promise, and at R2's ceiling one tree lasts twelve days; a head at most
once a minute gives at least two years at any rate. Batching costs a publish up to a minute before its sum
is in a signed head, which `heroes add` must then wait for or retry (R11's stale-head question, unanswered).

**What SP 800-208 then demands of the LMS state**, read through the historian's verified quotes (A1 to A4):
key and signature generation *"in hardware cryptographic modules that do not allow secret keying material to
be exported, even in encrypted form"* (§ 1), validated *"only ... within hardware cryptographic modules"* at
FIPS 140 Level 3 or higher, the incremented leaf index stored *"in nonvolatile storage before exporting a
signature value"* (§ 8.1), a file write *"not sufficient"* (§ 9.1), and, for keys beyond one module, either
several keys on several modules with clients configured *"to accept signatures created using any of these
keys"* or HSS across modules with *"all of the bottom-level keys ... generated up front"* (§ 7). For the
index that reads as: **every LMS key a release of `heroes` will ever accept exists from the first ceremony**,
inside modules, its public key compiled in (Q7 (a)); at one head a minute a height-20 key lasts about two
years, so a release line meant to accept heads for N years carries about N/2 keys made that day, plus spares
on a second module against the loss of the first (a module's leaves cannot be restored, below). A file on the
author's Mac, my earlier seat's route, is the shape § 9.1 calls not sufficient.

**A device that signs LMS SHA-256/192: found, on a vendor's page, not run.** Searched: this Mac's
PKCS#11 headers (p11-kit 0.26.6 defines `CKM_HSS` 0x4033 and `CK_LMS_TYPE` as a plain `unsigned long`,
so the interface admits SHA-256/192's codes), NSS 3.135's token (`libsoftokn3`, `libfreebl3`, `libnss3`:
**no** HSS or LMS string, ML-DSA strings yes), every OpenSSL here (`openssl@3.6` is a link to 3.5.10; 4.1.1
`OPENSSL_NO_LMS`; 3.5.10 has no LMS), Homebrew's cached formula list (`softhsm`, `opensc`, `botan`,
`wolfssl`, `liboqs`, `ykman` named, none installed, none run), Python's `cryptography` 51.0.1 (no LMS); and
five GETs of public documentation at 03:49 (`build/p3/web/`, read as untrusted text):
- **AWS CloudHSM's PKCS#11 mechanism page**: 91 mechanisms, ML-DSA named 20 times, **HSS or LMS none**;
- **Thales Luna Network HSM 7** (pages *"Last Updated: 2026-02-03"*): firmware 7.8.9, *"released in March
  2025"*, *"adds support for post-quantum algorithm HSS/LMS"*, *"LMS is not specified directly, but is
  supported by specifying HSS level 1 only"*; `CKM_HSS` *"Sign | Verify"*, `CKM_HSS_KEY_PAIR_GEN`, both *"FIPS
  approved? Yes"*; its LMS/HSS page lists **`LMS_SHA256_M24_H5` to `H25` as `0x0000000A` to `0x0000000E` and
  `LMOTS_SHA256_N24_W1` to `W8` as `0x00000005` to `0x00000008`, the very numbers hash-sigs' `192` branch
  uses** (`common_defs.h:63-88`), so two independent sources agree on SHA-256/192's identifiers (the shared
  brief's open question 2, by two documents and no run); *"By design (approved by NIST) HSS keys cannot be
  copied/cloned and therefore are not for use in an HA group, and cannot be backed-up or restored"*; *"Key
  generation mechanisms and signing mechanisms may take many minutes"*; and ML-DSA among its key types
  (`[44] ML-DSA`). **Not read**: the module's FIPS 140-3 certificate and its level for that firmware, its price,
  and whether a rented form of it exists. **Not run**: no such device here.
So R2's *"a device that signs LMS SHA-256/192 at Level 3"* has a named candidate whose Level-3 certificate is
unread; the custody routes are no longer all unbuyable.

## Custody

**My recommendation, resting on Part 3's runs and the pages read above, and turning my seat's of 02:13 on the
LMS half: the LMS keys in a hardware module that implements SP 800-208, the ML-DSA-87 key on a second host,
heads batched at most once a minute, and the signer a program of its own on the module's host.**

- **LMS, in a module**: single-tree keys of height 20 under SHA-256/192 (a tree, not HSS, because CNSA 2.0's
  reported refusal of HSS is still unread on NSA's pages, historian A9), several made at one ceremony on two
  modules, every public key compiled into `heroes` (SP 800-208 § 7's *"configure clients to accept
  signatures created using any of these keys"*). Batched at one head a minute, one key lasts at least 728 days
  at any publishing rate (R11 above). A named module that signs exactly these sets: Thales Luna Network HSM 7
  at firmware 7.8.9 or newer, whose HSS keys *"cannot be backed-up or restored"* (the property § 9.1 is
  about); its FIPS 140-3 level for that firmware and its price are unread, and no device was run.
  **Its cost**: one or two appliances (unpriced), a key ceremony, a written procedure for a lost module (its
  keys are gone by design, so the spares on the second module and in every released `heroes` are the plan).
- **ML-DSA-87, on another host**: the Secure Enclave of the author's Mac, measured end to end here from a
  Heroes program (Part 3: a key made, heads signed, OpenSSL verifying FIPS 204's bytes); or the module itself
  (Luna lists ML-DSA), which puts both signatures on one host, the critic's R2 point 4: a single compromised
  host then makes both, and *both required* stops guarding against a host, only against an algorithm. Two
  hosts keep it. **Its cost**: the enclave key cannot be exported or backed up, so a lost Mac is a rotation,
  announced by a head both keys signed or by the next release (Q7 (b)).
- **The signer is its own program and its own host's**: never the generator's process, never a host that
  builds line 4's strangers' headers (Part 3, the verb paragraph). The generator writes the folder; the signer
  reads it, signs and writes `log/`; the upload order is files, leaves, head, then each `versions`, so no
  client meets a sum no head covers (a reading; the upload is unbuilt).
- **If no module is bought**: the LMS state in a file is § 9.1's *"not sufficient"*, and Part 3 measured
  how one line of a callback can lose a file-kept key. The critic's R2 point 4 says what is then lost (the
  LMS half's independence, never the index's integrity while ML-DSA-87 stands); the stateless alternative,
  SLH-DSA (Q6 (d)), turns 3237's *3a* and is the author's alone.

## 2. Line 4 (feature 974): the publish-time build, as a gate and as a record (R5)

**The build, prototyped as my earlier seat's condition (i) asked**: the version added from a `file://` index into a
consumer program that `use`s every module holding an `extern` group, `heroes build`, **nothing run**. What the
compiler made of that, each run with stage 3:

- **An unused `use` is refused** (`error[unused_binding]: use <zw>/crc is never used`), so the consumer must name
  something of each module; **naming the `extern` itself is refused across modules**
  (`error[extern_across_modules]`); **naming a Heroes function as a value, `_ = bound.of`, passes** and calls
  nothing. So the generated consumer is `use <p>/<m>` and `_ = m.<first function>` per module.
- **Every module holding an `extern` group is not always reachable.** Rebel 0.1.0 holds 49 (`grep -l '^extern '`);
  its 24 top faces reached 41 of them (counted from every `#line` of the build's units; a first count of 30 from
  units holding `hero_extern_refs` missed groups of constants alone), seven more sit below sub-faces (`fs/acl`,
  `fs/watch`, `fs/xattr`, `sql/odbc`, `sql/sqlite`, `service/manage`, `crypto/keypairs`), and
  **`threads/internal/lives.hero` is reached by no `use` line in Rebel at all** (`grep -rn '^use .*lives'`: 0).
  **Built, not claimed** (04:05 to 04:21): the consumer took the seven sub-faces too, and a third and fourth run
  from the same cache read `exit 124` at the watchdog (`real 600.05`, `user 497.08`, `sys 90.70`) and then
  **exit 0** (`real 361.95`, `user 330.52`, `sys 25.94`, load 4.94 to 5.01), writing a 22 MB arm64 binary, never
  run. Counted again from every `#line` of the 2,568 units under its `build/`: **48 of the 49 modules compiled**,
  the seven added being `crypto/hero_crypto.hero`, `fs/acl/hero_acl.hero`, `fs/watch/hero_watch.hero`,
  `fs/xattr/hero_xattr.hero`, `service/manage/hero_scm.hero`, `sql/odbc/hero_odbc.hero` and
  `sql/sqlite/hero_sqlite3.hero`, and the one left, `threads/internal/lives.hero`, the module above.
  Spec § 1 (lines 39 to 41) lets no consumer name an `internal` path, so no consumer compiles it, and none can
  meet it either. Line 4's *"every module holding an `extern` group compiled"* is therefore **every such module
  a face reaches**; the rest only a `heroes test` of the package compiles, which runs its code (my earlier
  seat, § 3c).

**The packages, each in a local index under `build/p2/idx/`, each built natively here and then held to the
other data models by the cross-target check below:**

| package | what it binds | `add` | native build here (cold) | Linux x2 (xt) | Windows x3 (xt) | correct where |
|---|---|---|---|---|---|---|
| `zp` | `compressBound(sourceLen: u32) -> u64`, `crc32(crc: u32, buf: ptr, len: u32) -> u64` | `user 0.02` | 0, `user 3.06` | accept | accept | everywhere |
| `zw` | the same at `u64` (my earlier seat's package) | 0 | 0, `user 2.66`; warm `1.25`, `1.28` | accept | **REFUSE** `'uint64_t' ... to 'uLong' ... -Wshorten-64-to-32` | LP64 |
| `zu` | `uncompress(dest: ptr, @destLen: u64, source: ptr, sourceLen: u32) -> i32` | `user 0.01` | 0, `user 2.79` | accept | **REFUSE**, the pointee check's own assert (`sizeof(unsigned long) == sizeof(unsigned long long)`) | LP64; **no shared spelling but `ptr`** |
| `mt` | `mach_absolute_time() -> u64` from `mach/mach_time.h` | `user 0.02` | 0, `user 2.54` | **REFUSE** `'mach/mach_time.h' file not found` | **REFUSE**, same | macOS alone, by design |
| `wb` | `BCryptGenRandom(...)` from `bcrypt.h`, `windows.h` | 0 | **1**, `error[ffi_missing_header]: windows.h is not found where a unit of the fetched package ... looks for a header` (after `add` 0 and `check` 0) | not asked | not asked (no Windows header here) | written to Windows' documented signature; **unrun on Windows** |
| **Rebel 0.1.0** | 49 modules with a group; consumer of 24 faces, then 31 with the seven sub-faces | `real 54.41`, `user 15.83` | **0**, four runs from one cache: `user 445.60` (`real 600.08`, the watchdog's `exit 124`) then `user 318.66` (`real 367.09`) for 41 modules; `user 497.08` (`exit 124`) then `user 330.52` (`real 361.95`) for 48; so **about `user 1592` s, 26.5 CPU minutes, for one cold version**, an upper bound (a run the watchdog stopped redoes the unit it was compiling) | 76 of 104 units accept, the rest refused by the check, not by Rebel (below) | the same | (its pipeline's legs; not run here) |

Every clock above ran beside other work (load 5 to 19 read by `sysctl -n vm.loadavg` around them), so each
is **a price to plan by, never the compiler's speed**. `user` is the CPU a publish would pay on a machine like
this Mac at the compiler's default `-O0`; a CI runner's own number is unrun.

**The cross-target type-check, prototyped** (`build/p2/xt.py`, 90 lines): it takes from the units a real
`heroes build` wrote the compiler's own lines (the headers between its guards, its `HERO_C_*` and `HERO_RET_*`
macros, every `_Static_assert` of a result or a pointee, every `hero_ffi_probe_` call, its error pragmas) and
asks clang `-ffreestanding -fsyntax-only -fsigned-char` under each target. It copies no rule of the compiler.
**Price**: `user 0.13` to `0.14` s for a small version over five targets; `user 5.26` for Rebel's 104 units over
two. **What it can judge is only what the builder holds of the other platform's headers**, measured three ways:

- against **the Mac SDK's own `zlib.h`** (`-idirafter`), every non-macOS target refuses for the header's sake,
  never the binding's (`typedef redefinition with different types ('long long' vs 'long')`, *"Unsupported
  architecture"*);
- against **upstream zlib 1.3.1's headers and a one-line stand-in `sys/types.h`** (my earlier seat's method), the
  verdicts are the binding's: the table above, the Windows column refusing exactly what my earlier seat's
  hand-written probes refused;
- against **Rebel's runtime-bound modules**, 56 of 208 verdicts refuse for the check's sake: the target's libc
  (`'errno.h' file not found`, `'math.h' file not found`) is not on this Mac, and a header the unit includes in its
  prelude (`hero_os.h`) drags that libc in. **No Windows SDK and no MinGW headers are on this Mac**
  (`find /opt/homebrew -name bcrypt.h` empty), so a real Windows header set was never used: **unrun**.

**Gate or record, per instrument, read from the table:**

| | refuses a correct single-platform package? | what it refuses here |
|---|---|---|
| **native build on the publisher's machine, as a gate** | **yes**: a correct package for another platform | `wb` (Windows-only) published from this Mac: `ffi_missing_header` |
| **cross-target check, as a gate** | **yes**: a correct package for this platform alone, and a correct package whose headers the builder lacks | `mt` (macOS-only), `zu` (LP64, no portable spelling), and **Rebel 0.1.0 itself**, refused for libc headers this Mac lacks |
| **CI legs, each a native build, as a gate on every leg** (Q8 (c)) | **yes** | `mt` on Linux and Windows; `zu` and `zw` on Windows (predicted by the check above; the legs unrun here) |
| **any of them, as a record** (Q8 (d)) | **no**: it publishes and says where | `zp` everywhere; `zw` and `zu` macOS and Linux, Windows refused `ffi_parameter_type`; `mt` macOS, others *header absent*; `wb` Windows if a Windows leg builds it |
| **a gate on "builds on at least one leg", the rest recorded** | **no**, given a leg for each platform a package targets | only a binding wrong on every leg (my earlier seat's p3, p4, p5, p7, p8) |

So **every gate refuses a correct single-platform package, and only a record does not.** The record needs one
more field than *built* or *refused*: **why** (*header absent* against *binding refused*, `ffi_missing_header`
against `ffi_parameter_type`), since a consumer reads *header absent* on Windows as *not for Windows* and
*binding refused* as *wrong on Windows*. Whether a version may declare the platforms it targets, so that a gate
holds it to those alone, is a new field and the synthesis's; I measured no such field.

## R1: what this lane built, and what stays unbuilt

**Built and run here**: v0.7.0's own compiler from its tag, and its `add` and `fetch` against shape A over
loopback HTTPS (Part 1); the publish-time build as a fetched consumer, nothing run, for five small packages and
Rebel 0.1.0 (48 of its 49 modules holding a group compiled, the 49th unreachable), and a cross-target type-check made of the compiler's own lines (Part 2); the signing step after the
generator's `write` as a Heroes program with Rebel, an LMS SHA-256/192 tree through hash-sigs and an ML-DSA-87
key in the Secure Enclave through a Swift door, both signatures verified by independent code, both failed writes
and an in-place rewrite refused (Part 3); LMS heights 10 and 15 timed (R11).

**Unbuilt, still owed**: the two-hash Merkle tree as a **definition** (Part 3 assumed two parallel RFC 9162 trees
and a leaf `<name> <versions line>`; R4); **inclusion and consistency proofs, tiles**, and the client's
verification of a head inside `compiler/` (3237's *3a*; the ML-DSA-87 verifier in Heroes was never written by any
seat); the **kept head** (Q3); the **upload** and its order; the **publisher's verb** (Q1b); a height-20 key
(arithmetic only); a run against a hardware module; a real Windows header set for the cross-target check; any
CI leg.

## The seat's output

- `verdict`: **object** (no veto: nothing here breaks the C ABI or makes a binding categorically harder; one
  thing made one easier, a Swift door bound through swiftc's own header with no hand-written C).
- `section`: design.md §4.19, *"Clang verifies the declared signature against the real header"* (line 3122),
  and §1.11, *"the FFI is every package's door to the platform"* (line 495); CLAUDE.md § 2, *"A change that
  refuses a `0.x` program is told"*. **design.md does not cover whether a publish-time build gates or records**:
  `grep -n -i publish docs/design.md` names no rule on publishing a package's build.
- `experiment`: v0.7.0 built from its tag's seed and runtime; its `add` against shape A over a loopback TLS
  server exit 1 (`index_refused`), its `fetch` of a `sha256-` entry exit 1 with a false `sum_mismatch` once the
  listing's form changes; six packages built as fetched consumers and held to five other targets by
  `xt.py`; the signer (`head.hero`, `enclave.swift`, hash-sigs `192`), every group header-verified by stage 3,
  built and run through nine heads and failures, verified by OpenSSL 3.5.10 and hash-sigs. Clang accepted every
  binding it should and refused every wrong one asked of it.
- `argument`: Line 4 read as a gate refuses correct bindings. Of six packages, every gating instrument refused
  a correct single-platform one: `wb` on this Mac's native build, `mt` and `zu` under the cross-target check,
  and that check refused Rebel 0.1.0 itself for headers this Mac lacks. A record that carries *why* (header
  absent, binding refused) refuses none and still tells a consumer before its first build. Line 3 cuts v0.7.0
  off truthfully only if the domain connects after the release; reversed, v0.7.0's `fetch` accuses an unchanged
  package of being another. And hash-sigs' prefix callback lost a key in my seat's own earlier signer: custody
  includes that callback.
- `prediction`: **On the CI's Windows x86_64 leg, `zu` (`uncompress(dest: ptr, @destLen: u64, source: ptr,
  sourceLen: u32) -> i32`) and `zw` fail `heroes build` with `ffi_parameter_type` after an `add` and a `check`
  that exit 0, `zp` builds, and both Linux legs build all three; `mt` fails `ffi_missing_header` on every leg but
  macOS.** A second, about a device: an HSS level-1 `LMS_SHA256_M24_H20`/`LMOTS_SHA256_N24_W8` signature made by a
  Luna Network HSM 7 at firmware 7.8.9 or newer verifies under hash-sigs' `192` branch (`build/p3/verify_head.c`'s
  call) with no change of byte format, the two documents giving the same type codes.
- `condition`: **approve line 4** when it says the version is built as a fetched consumer naming one function of
  every face that reaches a module holding an `extern` group, nothing run, on each of the CI's legs, on a host
  holding no key, **recorded per leg with the refusal's class**, and gated at most on *"builds on at least one
  leg"*; **approve line 3's rollout** when the custom domain is connected only after the release that reads shape
  A is published and its notes carry the sentence of Part 1; and **the signer** lands only with a test that
  makes a key, signs, and loads and signs again **in a second process** before any real key is made.
  **What would turn me the other way**: a Windows leg that builds `zu` or `zw` (the cross-target check misjudging
  the compiler), or a gate rule that refuses none of `mt`, `zu` and `wb` while still refusing a binding wrong on
  every leg.

## Commands

Run in `.claude/worktrees/274-build-publish/` (detached at `6ba5b3d4f`), with stage 3 unless said otherwise; every
file is under `build/`. This list was written at the end from the logs and the files above, and it names a
family of commands where one was run many times.

- `date` before every clock and hour written; `sysctl -n vm.loadavg` around every timed run; `/usr/bin/time -p`
  and `timeout 600` (the watchdog) on every build.
- **The compilers**, each its own background command: the clang line on the seed (`build/stage1.log`),
  `build/heroes-1 build compiler/main.hero -o build/heroes-2` (`stage2.log`), `build/heroes-2 build
  compiler/main.hero -o build/heroes-3` (`stage3.log`), each followed by `--version`; `cp build/heroes-3 heroes`,
  `cmp`, `git check-ignore heroes`.
- **Part 1**: `git archive v0.7.0 seed runtime compiler/fetch compiler/main.hero` unpacked into `build/v070/`, the
  clang line there; `cmp` of the two seeds; `git rev-parse v0.7.0^{commit}`; `git diff --stat v0.7.0 6ba5b3d4f
  -- seed/ runtime/`; reads of v0.7.0's `compiler/fetch/` (`address.hero`, `transport.hero`,
  `index_source.hero`); `openssl` (3.5.10) for the CA and the leaf in `build/p1/tls/`; `python3 -I
  build/p1/serve.py` on 8443 and 8444 under `timeout`, its output to `/dev/null` and its request log bounded,
  stopped by the PID in `server.pid` and `server2.pid`, then `lsof` and `pgrep` both empty; `curl -q` by hand
  against both; `python3 -I` `hashlib` for the shape-A digests; `heroes-070 add json` and `heroes-070 fetch` in
  `build/p1/app-*` and `build/p1/fetch-*`, directly and through `build/p1/wrap/curl` first on `PATH`; `dig
  +short index.heroes-lang.org` (A and AAAA).
- **Part 2**: `heroes add`, `check`, `fmt --in-place` and `build` (cold after `rm -rf build`, then warm) in
  `build/p2/{zw,zp,zu,mt,wb,rebel}-consumer/`, with Rebel's consumer continued from its cache after each watchdog
  stop (`build-cold.log`, `build-cont.log`, `build-subfaces.log`, `build-subfaces2.log`); `python3 -I` writing
  the indexes under `build/p2/idx/`; `cp -R` of the critic's `ridx` and `diff -rq` against
  `rebel/library/0.1.0/files`; `grep -l '^extern '` over Rebel (`rebel-extern-all.txt`); every `#line` path of the
  consumer's units, `sort -u`, `comm` against that list (`rebel-compiled-all*.txt`,
  `rebel-extern-compiled-2.txt`); `grep -rn '^use .*lives'`; spec § 1 lines 39 to 41; `python3 -I
  build/p2/xt.py` per target against the SDK's `zlib.h`, against upstream zlib 1.3.1's headers with
  `build/p2/stand-in/`, and against Rebel's units; `find /opt/homebrew -name bcrypt.h`.
- **Part 3**: `git show dt-index:rebel/generators/package_index/...` and `git ls-tree dt-index` (read only, never
  checked out); `swiftc -O -target arm64-apple-macos26.0 -emit-library` of `enclave.swift`, with its generated
  header, and the install name set; `heroes build` of `build/p3/door/main.hero` (output `-1`) and of
  `door/wrong.hero` (`ffi_parameter_type`); the 25 units of hash-sigs' `192` branch compiled with clang `-O3` and
  archived (`libhss192t.a`); `heroes check`, `fmt --in-place` and `build` of `build/p3/head/head.hero`
  (`build-head-*.log`); `head keys` and `head sign` in `build/p3/run/`, `run2/` and `run3/`, with the state's
  staging path made a folder for step 5's refused write and the head's write refused for step 6's; `build/p3/dbg.c`; `build/p3/verify_head.c`
  against OpenSSL 3.5.10 and hash-sigs; `build/p3/sizes.c`; greps of hash-sigs' sources (`hss_reserve.c:85`).
- **R11**: `build/p3/lms_bench.c`, heights 10 and 15 (`bench-h10`, `bench-h15.log`); `python3 -I` for the
  heads-per-tree arithmetic.
- **The device search**: greps of the PKCS#11 headers on this Mac for `CKM_HSS` and `CK_LMS_TYPE`; `strings` of
  NSS 3.135's libraries; each OpenSSL keg's version and `OPENSSL_NO_LMS`; Homebrew's cached formula names;
  `pip3 list`; five `curl` GETs at 03:49 into `build/p3/web/page1.html` to `page5.html` (AWS CloudHSM's mechanisms;
  Thales Luna 7's `CKM_HSS`, `CKM_HSS_KEY_PAIR_GEN`, the firmware 7.8.9 notes, LMS and HSS), read with
  `python3 -I` only.
- **Reads**: `274-briefs/00-shared.md`; `critic-reports.md`, `ffi-pragmatist.md` and `historian.md` in
  `274-reports/`; `.claude/rules/cli-surface.md`; design.md §1.11 (line 495) and §4.19 (line 3122); `grep -n -i
  publish docs/design.md`.
- **What this lane did not do**: no write to GitHub, no paid run, no API request, no credential read or printed,
  no Docker container, no Windows box, no commit. The harness wrote the capture files of my background commands
  into its own task folder under `/private/tmp/claude-501/`, which holds the whole session's captures, every
  agent's. I left it as it was, since moving files there would disturb other seats; every result above was also
  written by my own command into a log under `build/`.
- At the end: `pgrep -fl 'heroes build|serve.py'` printed nothing.
