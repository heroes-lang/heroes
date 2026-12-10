# Panel 270, completeness critic, second pass: the reports

Started: `date` printed `Wed Dec  9 23:55:23 CET 2026`.

Tree: `.claude/worktrees/toolchain-open` at `52c9b9a06`. No verdict is given
here; this file names what is missing, what was asserted and not measured, and
which side of a contradiction a command settles. Verdict shape per finding:
PASS, FAIL, UNVERIFIABLE, MISSING. Every number carries the command that printed
it; an inference says INFERENCE. Nothing in this pass was timed. Scratch files
live in `.claude/worktrees/toolchain-open-scratch/critic2/`.

The llm-ergonomist's blind reading has not run (it waits for the author's yes on
a paid run); nothing below is scored against it.

(Written as it goes; sections below are appended in the order they were checked.)

## 1. Times written before they came (the coordinator's message of 23:58)

**The coordinator's own fault, recorded as the coordinator asked**: the shared
brief and the five seat briefs carried windows later than the moment each file
was saved. `00-shared.md`, saved 23:12:44, said *rewritten 23:20-23:40*; the
seat briefs, saved about 23:13, said *repaired 23:30-23:45*; `llm-ergonomist.md`
said the blind run was asked of the author *at about 23:45*, where it was asked
at 23:15. Corrected by the coordinator at 23:58 with a dated note under each
heading (`stat` reads every brief saved 23:58:39 now, so the old save times
cannot be re-read from the files; they are the coordinator's reading).
**Independent check, PASS**: the seats read the REPAIRED briefs before 23:30.
`compiler-engineer.md` (report, born 23:14:59 by `stat -f %SB`) settles `.netrc`
and cites *the critic's M8*, both added by the repair; `ffi-pragmatist.md`
(born 23:15:35) checks C3-windows' second half *rather than redid it*, the
repair's wording. So the repair stood before 23:15, and *23:20-23:40* and
*23:30-23:45* could not have been readings.

**Every other time in the briefs and the measurement files, held to the file's
save time** (`stat -f '%SB %Sm'` and `grep -oE` of every `HH:MM`, run 23:59:11;
the originals in `toolchain-open-scratch/measure/` by `ls -lT`):

| file | saved | time it writes | verdict |
|---|---|---|---|
| `measurements/C5.md` (original `measure/C5.md`) | 22:49:05 | *Measured 2026-12-09 **about 22:58*** (line 3) | **FAIL**: nine minutes after the file was saved |
| `measurements/C6.md` (original `measure/C6.md`) | 22:54:44 | *Measured 2026-12-09 **about 23:02*** (line 3) | **FAIL**: eight minutes after |
| `blind/variants/README.md` | 23:13:13 | *(**rewritten 23:30** after the critic's first pass ...)* (lines 5-6) | **FAIL**: seventeen minutes after |
| `00-shared.md` | 23:58:39 now | *NXDOMAIN (run 22:55)*, *`measure` run 22:50* | not later than the save of 23:12:44; PASS |
| `measurements/V1b.md` (original `measure/V1b.md`, byte-identical by `cmp`) | 22:46:51 | *Measured 2026-12-09, **about 22:45-22:50*** (line 3) | **FAIL**: the window's end is three minutes after the save |
| `measurements/C1-windows`, `C3-windows`, `C3`, `C4` (21:33 UTC), `E2`, `G2`, `R3-windows` | copies 22:50:21 to 22:50:28, each byte-identical to its original (`cmp`, every file of `measure/`); originals 22:36:09 to 22:50:28 | 22:27 to 22:38 | each at or before its original's save; PASS |
| `K2.md` `02:30:53`, `O2.md` `10:12`, `R1.md`/`R2.md` `20:00` | | a tag's date, a `file:line:col`, a program's output | not clock readings |

**And one citation the time check exposed, FAIL**: the shared brief's C6 line
says *With its recommends (`apt-get install -y curl`), `ca-certificates` comes
with it and the same request reads `200`. `C6.md`.* `C6.md` (saved 22:54:44)
holds only the `--no-install-recommends` run. The with-recommends reading is
`toolchain-open-scratch/k-blind/curl-rec.txt`, born 23:11:29, whose 4 lines are
the output's tail (`ii ca-certificates 20250419+deb13u1`, `200`, `curl exit 0`,
`docker exit 0`) with no command. The fact is likely true; its file is not the
one cited, and the command that produced it is written nowhere.

## 2. F2 and the shapes beside it: every Apple member of `runtime/platform/`

**F2 itself, PASS.** `clang -fsyntax-only -mmacosx-version-min=<t> -I runtime
-Werror=unguarded-availability-new -Werror=unguarded-availability
runtime/platform/hero_tls.c` exits 1 at 11.0, 13.0, 14.0 and 15.0 with one
error, *`'sec_protocol_metadata_copy_negotiated_protocol' is only available on
macOS 15.5 or newer`*, and 0 at 15.5 (Apple clang 21.0.0, SDK 27.2,
`xcrun --show-sdk-version`). The SDK's `SecProtocolMetadata.h:93-95` reads
`API_AVAILABLE(macos(15.5), ...)` over it, and `:77` marks the `get_` form
`API_DEPRECATED_WITH_REPLACEMENT(..., macos(10.14, 15.5), ...)`: the
coordinator's draft (`toolchain-open-scratch/drafts/d-tls-macos-155.md`)
quotes both lines right.

**The C members, all 32** that name `__APPLE__` (`grep -l __APPLE__
runtime/platform/*.c`), each compiled the same way at 11.0, 13.0, 14.0, 15.0
and 15.5 (arm64), and at x86_64 10.13 and 10.15
(`toolchain-open-scratch/critic2/avail.txt`, `avail-x86.txt`):

| member | refused at | what |
|---|---|---|
| `hero_tls.c` | every arm64 target below 15.5; x86_64 10.15 | the one call above |
| `hero_tls.c` | x86_64 10.13 | **19** errors as clang printed them: 16 of Network.framework at 10.14 (`nw_release`, `nw_connection_copy_protocol_metadata`, `nw_path_copy_effective_*_endpoint`, ...), `tls_protocol_version_t` and `sec_protocol_metadata_get_negotiated_tls_protocol_version` at 10.15, and the 15.5 one |
| the other 31 (`hero_crypto`, `hero_keyring`, `hero_proxy`, `hero_watch`, `hero_locale`, `hero_audio_coreaudio`, `hero_net`, `hero_stream`, `hero_time`, ...) | none | clean at every target, 10.13 included |

So in C the class is **one file, one call** at any target a channel would
state on Apple silicon (arm64 has no target below 11.0), and the Network
calls a 10.13 x86_64 target would add. PASS for the draft's depth-one claim
once it says *32 members asked, one refused*.

**MISSING, the Swift members, a different shape the seat could not see by
compiling C.** `runtime/platform/` holds six `.swift` members. `swiftc
-typecheck -target arm64-apple-macos<t>` of each alone (module cache in my
scratch folder): `hero_crypto_cryptokit`, `hero_ui_appkit_dialogs`,
`hero_ui_appkit_system` clean at 11.0 and 13.0; **`hero_ui_appkit.swift`
refused below 14.0** (`activate()`, `inactiveSchedulingPolicy`; at 11.0, 12
errors naming 11.3, 12.0, 13 and 14.0), **`hero_ui_appkit_windows.swift` below
14.0** (`activate()`, line 118), **`hero_ui_appkit_print.swift` below 15.0**
(`init(validating:as:)`, line 459, still refused at 14.0). And the deployment
variable does not reach them: `MACOSX_DEPLOYMENT_TARGET=13.0 xcrun swiftc
-typecheck -parse-as-library hero_ui_appkit_print.swift` prints **0**
availability errors where `-target arm64-apple-macos13.0` prints 2, and
`heroes` gives `swiftc` no `-target` (`compiler/cli/layer_swift.hero:93-208`
and `frozen.swift_words`, `compiler/cli/frozen.hero:308-314`: `-parse-as-library`,
the level's words, `-sdk`, `-vfsoverlay`, `-emit-object`, the module's name).
So under R1's route (b), a channel or a user setting
`MACOSX_DEPLOYMENT_TARGET`, a UI program's C objects say 13.0 and its Swift
objects are compiled for the build machine's 27.2 with no availability asked.
What that binary does on macOS 13 (a missing `String(validating:as:)` symbol
at load, an unrecognised `activate` selector at the call) is **INFERENCE,
unrun**, no older macOS being here. It is the same question as F2 (a floor
nobody states, reached by the variable R1 measured) one layer over, and it
binds question 6's macOS route (b), which both Bash seats and the historian
adopt: **the floor a channel states must be asked of the Swift members too,
and the variable alone does not carry it to them.** Not in the draft defect,
not in any report.

## 3. Is `spec` red on `main`? (the spec-warden's question, lines 65-71 and 312-314)

**The coordinator's refutation holds, PASS**, and the cause is the seat's
compiler, not the tree. `grep -n` prints `"2d45068977ed8ddd"` at
`compiler/measure/pinned.hero:64` and `tests/harness/suite_spec.hero:233`
(pinned since `559637217`, 2026-12-08 19:03, `git log -S`); round 271's
`blocking-268/checks/r271/net-spec.log` (saved 23:22:40) reads `spec: 40
passed, 0 failed`, on a tree whose one commit past `main` touches neither file
(my first pass, row 3). **What the seat read was the seed's pin**: `grep -c`
finds `1a478758226c55a1` once in `seed/heroes.c` (last changed `604f28486`,
2026-12-06, the `v0.7.0` seed) and `2d45068977ed8ddd` zero times. The
spec-warden's compiler is the seed's own (`sources 6a6f271f7d98b0d9`, the key
`seed/heroes.c:394352` carries). Run here: `../p270-spec-warden/heroes measure
spec/heroes-spec.md` exits **1**, *STALE: the recorded count is for
1a478758226c55a1 and this file is 2d45068977ed8ddd*; the sitting tree's stage
2, `./heroes measure spec/heroes-spec.md`, exits **0**, `real 14553`. This is
`.claude/rules/verification.md` § The compiler that judges is a build
artifact's own story (*the OLD binary carrying the OLD pin and correctly
concluding that the DOCUMENT had moved*), met because the shared brief's
rules say *your compiler built there from the seed ... and stage 2 where you
need it*. The seat's real counts stand (`--refresh` asks the API, and the
digest it printed is today's file's); its *the pin is owed a paste* is
**FAIL**: nothing is owed.

The ffi-pragmatist's copy is the seed's compiler too (`sources
6a6f271f7d98b0d9`, its report line 5). Its Q2 table measures the compiler a
channel builds from the seed, which is the right one for that row; no other
reading of its rests on the compiler's own Heroes code.

## 4. Stage 2's key, and whether § The compiler that judges misleads

**The coordinator's reading holds, PASS, and the hook already knows it.**
Read here: `toolchain-open/heroes --version` and
`p270-compiler-engineer/heroes-next --version` print `sources
1b82ab8234c78c79` (stage 2); stage 2's own emission of HEAD's compiler
(`toolchain-open-scratch/prov/main.c`, byte-identical by `cmp` to the
compiler-engineer's `seed-base.c`) defines `hero_program_sources` as
`"6f13ec240e42ecc0"` at line 406,693; the hook's mirror, `python3 -I` calling
`provenance.tree_sources` on the sitting's tree, prints `6f13ec240e42ecc0`.
Why: a key holds *the library compiled into* the program
(`.claude/hooks/provenance.py:26-31`), so stage 2 carries stage 1's library,
the seed's, and `compiler/library_source.hero` has moved since the seed
(`git diff --stat 604f28486 HEAD`: 17 insertions, 14 deletions; `f9241764d`
and `0baca4205` among them). The hook's docstring says so in as many words:
*a compiler built by one older than its library reads one stage behind, as it
is* (`provenance.py:30-31`).

**Would a reader of `.claude/rules/verification.md` be misled? Yes, by one
sentence.** § The compiler that judges is a build artifact ends: *the compiler
a gate judges with is stage 2, `./heroes build compiler/main.hero -o
heroes-next` from the compiler clang built*. On today's tree that compiler is
refused by the hook that section describes two sentences earlier, and ISSUES's
round gates with stage 3 (`round-271/heroes` and `heroes-s3`, both 30,040,504
bytes, saved 17:59 and 17:55). The sentence is true only while
`library_source.hero` equals the seed's. § The batch's step 1 already builds
stage 3 for the fixpoint, so the practice is right and the sentence is stale:
**MISSING**, a correction underneath it, dated, naming stage 3 where the
library moved since the seed (a text for the records, not for this sitting's
resolution). It touched this sitting twice: the shared brief's *stage 2 where
you need it*, and the spec-warden's stage-1 reading (section 3).

## 5. Roots carried by `heroes` (route (j)): the three seats, case by case

The three readings are of **two different routes under one letter**. The brief's
(j) is *roots `heroes` carries through `hero_tls_connect`'s `roots`*, and that
parameter **replaces** the system's store where it is not empty
(`runtime/hero_tls.h:197-199`, read). The compiler-engineer refuses (j) *as the
default*, for *a trust store frozen at each tag that no system update reaches*
(its § 8, line 373-381): an argument against **replacement**. The
ffi-pragmatist adopts (j) **only where the machine has no store at all**
(`store_probe`'s `NONE`, its line 464-472), and the historian reads Go's
`x509roots/fallback` the same way (*carried roots only where the system has
none*, its line 227-229). Against the fallback form the compiler-engineer's
argument does not bite: where no store exists there is nothing for a system
update to reach, and the first `apt-get install ca-certificates` turns the
fallback off by itself.

What each would do, from the seats' own runs and C1's table (`C1.md:76-83`):

| machine | ffi-pragmatist (fallback, whole bundle, said on stderr) | historian (Go's fallback) | compiler-engineer (system store, `SSL_CERT_FILE`, message naming `ca-certificates`) | today's `curl` |
|---|---|---|---|---|
| Debian slim or Ubuntu 24.04 with clang `--no-install-recommends` (no store) | `200` (measured: bare slim with the 148 roots, ffi line 200; bare Ubuntu 22.04, line 365-370) | `200`, the same rule | exit 2, `kind 32` (measured, ffi line 199) and a message naming `ca-certificates`, true here | no `curl` at all: `no_curl`; with `curl` `--no-install-recommends`, exit 77 (C6) |
| Debian or Ubuntu with clang **with** recommends; Fedora 45 (store present) | the system's store, `200` | the same | the same | `curl` absent on Debian and Ubuntu (C1); Fedora `200` |
| Alpine | no `heroes`: the runtime does not compile on musl (R4) | | | |
| **a store present that lacks the host's root** (an old `ca-certificates`, a private authority, an inspecting proxy) | the system's store, refused, `kind 32, os 20 ... unable to get local issuer certificate`: **measured** by the seat in the CI image with `localhost` and no roots (`ffi270/linux1.out:20`), the same words as the empty store | the same | refused, the same words; **and its condition 5's message, naming `ca-certificates`, is FALSE here**, the package being installed | refused, exit 60 |

So: **all three fail alike on the machine whose store exists and lacks a root,
and differ only where no store exists**. The real disagreement is whether a
machine with no store fetches over roots fixed at the release (the fallback,
`200` at once) or is told to install `ca-certificates`. **Finding that would
change a resolution**: the compiler-engineer's condition 5 (*the
`CERT_UNTRUSTED` message on Linux names `ca-certificates`*, line 568) is a
false message in the last row unless it rests on the ffi-pragmatist's F3, the
store told apart from the authority by OpenSSL's own defaults
(`store_probe.c`); a false message is `blocking` by
`.claude/rules/verification.md` § Bounded discovery. The two conditions are
one condition, and only F3's form is true in every row.

**And `SSL_CERT_FILE` is not the same thing on the two platforms.** The Linux
engine calls `SSL_CTX_set_default_verify_paths` where no roots are given
(`hero_tls.c:2970`), so OpenSSL already reads `SSL_CERT_FILE` and
`SSL_CERT_DIR` itself (OpenSSL's documented default; the seat's own
`store_probe` printed `cert.pem (SSL_CERT_FILE)` and `certs (SSL_CERT_DIR)` as
OpenSSL's names, ffi line 226-228). The prototype instead reads the variable
and passes its file as `roots` (`p270-compiler-engineer/compiler/fetch/transport.hero:75-82`),
which on macOS **replaces the Keychain's trust** with that file's, a
different rule from curl's and from OpenSSL's on Linux. Nobody asked whether a
variable of the command's surface may change what is trusted on one platform
and not on the other. **MISSING.**

## 6. `HTTPS_PROXY`: today's `curl`, the prototype, and the two seats on macOS

**Today's `curl`, both systems, measured** (`toolchain-open-scratch/critic2/proxy.sh`:
`transport.hero`'s words, a proxy at `http://127.0.0.1:9` that refuses at
once, the address `https://heroes-lang.org/robots.txt`):

| variable | macOS `/usr/bin/curl` 8.7.1 (SecureTransport) | `heroes-linux-arm64:latest` `curl` 8.14.1 (OpenSSL 3.5.10) |
|---|---|---|
| `HTTPS_PROXY`, `https_proxy`, `ALL_PROXY`, `all_proxy`, each alone | exit 7, *Failed to connect to 127.0.0.1 port 9* | exit 7, the same |
| `HTTPS_PROXY` with `NO_PROXY=heroes-lang.org` | exit 0, `200` (went direct) | exit 0, `200` |

So the compiler-engineer's section 2 (three variables, macOS) **PASS**, and the
same holds on Linux, with `NO_PROXY` read too: **today `heroes add` honours
five variables nobody wrote into Heroes.** `NO_PROXY` is named by no seat.

**Does the prototype read `HTTPS_PROXY`? No, and it says so**:
`p270-compiler-engineer/compiler/fetch/https_get.hero:10-12`, *What it does
not do ...: no proxy*; `grep -n -i proxy` over its five changed modules finds
that line alone. Under the prototype a set `HTTPS_PROXY` is ignored and the
connection goes around the proxy, which its own condition 2 forbids (*never a
connection made around the proxy the environment names*). PASS for the
report's *conditions ... my prototype does not do yet*.

**The contradiction, settled by reading the runtime: neither seat's route
speaks a `CONNECT` tunnel on macOS as `runtime/` stands.**
- The ffi-pragmatist measured `hero_tls_client` over a held stream: refused on
  macOS, `kind 11` (its line 146), as Rebel's `http.hero:17-21` says. PASS.
- The compiler-engineer's condition 2 offers `hero_tls_connect_after`, *whose
  steps exist for exactly this* (line 555-557), and asks *whether that step
  reads a proxy's answer carrying header lines*. The header does name *a
  proxy's CONNECT* among the exchanges it runs, *on macOS inside the one
  Network.framework connection (a framer between TCP and TLS)*
  (`runtime/hero_tls.h:138-148`). **But it takes one `host`**: the macOS arm
  dials `nw_endpoint_create_host(host, port)` (`hero_tls.c:5020`) and names the
  same `a->host` for SNI and the certificate's check (`:4846-4852`);
  `hero_tls_connect_after` passes its `host` to `hero_tls_connect_with` whole
  (`:5110-5118`). Through a proxy the dialled host is the proxy's and the
  checked host must be the origin's, so as declared it either bypasses the
  proxy or checks the wrong name. **FAIL as a route that exists today**;
  INFERENCE by reading, unrun.
- **A route nobody listed**, what would have to be true: `connect_after` given
  a dial address apart from the name it checks. The framer already runs the
  exchange inside Network.framework's connection, so it would need neither
  `nw_proxy_config_create_http_connect` (macOS 14 and newer, the
  ffi-pragmatist's `nwproxy.c`) nor TLS over a held stream. Its floor is
  whatever the framer's calls need (not read here), and it is a runtime
  change, which the compiler-engineer's *0 lines in `runtime/`* (§ 11, line
  526) would then no longer be. Unbuilt by anyone.
- **What `git` does meanwhile**: the prototype keeps `git` for the root and for
  `git` entries, and git reads `https_proxy` and `http.proxy` on its own (git's
  documentation, not read here: INFERENCE). A `heroes fetch` of a catalogue
  holding a `git` entry and an index entry would then reach the first through
  the proxy and the second around it. Nobody asked.

## 7. 2,139 files, 2,141 requests: reconciled, PASS

`git ls-files rebel/library/0.1.0/files | wc -l` prints **2139** at
`52c9b9a06` (and `git ls-tree -r v0.7.0 -- rebel/library/0.1.0/files | wc -l`
**2134**, E2's 6 added and 1 deleted). The compiler-engineer's served index,
`build/p270-scratch/prog/idx`, holds 2139 files and a `list` of 2139 lines
(`find ... -type f | wc -l`, `wc -l`). Its baseline server log
(`logs/server.log`, 2,143 requests): `/rebel/versions` 3, `/rebel/0.1.0/list`
1, files 2,139; two of the three `versions` requests are section 2's `.netrc`
tests (the log's `AUTH` lines: one `Basic`, 2,142 `None`). So one `add` is
**1 `versions` + 1 `list` + 2,139 files = 2,141**, and C2's `count-base.log`
reads 2,141 `curl` and 1 `git`. The prototype runs' log (`logs/server2.log`)
holds 4,301 connections and 15,203 requests, consistent with the report's
rows A, C, D, E, G and the seed-built run (4,296 and 15,021 between them) plus
the slow first run's 180 requests and run I it mentions; not further split.

## 8. `c.pending @ c.pending.push(b)`: a known trap, ruled a wart, never a refusal

**What the language says, PASS for the report's citation.** Spec § 10
(`spec/heroes-spec.md:360-363`): *`xs @ xs.push(4)` grows in place when `xs`
is a plain name; reached through a field or an index it copies the whole
array, so lend the array itself to an `@` parameter or hoist it into a name*.
In since `ddf2b92e7` (2026-09-13), drafted and measured by panel 144
(`docs/panel/144-...md:195-210`: *500x slower*), checked on emitted C by panel
159's critic (`docs/panel/159-...md:85-95`: true for `push`, false for
`xs[i] @ v`).

**Is there a defect or a panel? Yes, both, and the ruling is to make it fast,
not to refuse it.** `gh issue list -R heroes-lang/heroes --state all --search`
for *copies the whole array*: **defect 409** (issue 1748, closed 2026-10-08,
`improvement`: *a push onto a record's array field copies the whole array*,
repaired by lending twelve hot arrays in `selfhost/`), defect 381 (a branching
element, `blocking`, closed), defect 530, defect 2334; searches for *push
through a field*, *quadratic push*, *hoist it into a name* and *push in a loop
field* add panel 088 (issue 647) and nothing newer. design.md Part 8, *Known
warts* (`docs/design.md:4570-4606`), keeps it **a wart** (panel 144) with a
**return condition**: *`ir_place_store` firing on `x.f @ x.f.push(v)` directly,
or 100 000 in-field pushes under 0.1 s user*. The only executor that holds
the spelling back is `tests/harness/suite_layout.hero`'s `SLOW_APPENDS`
(line 832 on), defect 502's list of the twelve repaired holders by name.

**Measured today**: `git grep -E` of a line storing `<place>.<field> @
<same place>.<field>.push(` over `compiler/*.hero` at `52c9b9a06`, the two
places held equal by `awk`: **686 lines** (the first in
`compiler/cell_errors.hero:37`), each a whole copy per push by the spec's own
sentence; how many sit in a loop is unread. The prototype holds none now
(`grep` over its three new modules: 0).

**For this sitting**: not a question it can rule (a language change, Part 8's
wart, design.md Part 11's thesis), and no seat's resolution rests on it. What
it shows is the cost of writing the transport in Heroes the ffi-pragmatist
recommends (its line 452-456): the bounds-checked parsing it wants comes
with this trap, which no check refuses and which a 130-second run found.
**MISSING**: the transport's tests should hold a size at which a quadratic
read is visible (a 4.5 MB file, E1's largest Rebel file at 4,571,582 bytes),
or `SLOW_APPENDS` should name the transport's buffers; and whether a warning
for a push stored back through a field in a loop serves Part 11 is a question
for its own sitting, never asked since panel 144.

## 9. The compiler-engineer's late claims (checked between `date` 00:12:39 and 00:21:29)

### 9a. The launch cost (its § 10, lines 471-512; condition 1, lines 548-553)

**What it rests on**: `launch.sh` in the seat's copy, two binaries alternated,
100 launches a block, 7 pairs, the first discarded, between `date` 23:47:46
and 23:52:36, load 3.04 at the start. **It ran beside another session's
gate.** Round 271's `probe` suite: `blocking-268/checks/r271/net-probe.err`
reads `real 1809.12 user 1585.64 sys 22.22`, the file saved 23:51:58
(`stat`), so it ran from about 23:21:49 (INFERENCE, the save time less
`real`) to 23:51:58, about 0.9 of a core throughout (`user` over `real`).
That covers 4 min 12 s of the seat's 4 min 50 s; round 271's hand-back
checks wrote their first log at 23:52:28 (`ls -lT`,
`handback-examples_ctime.log`), inside the last 8 s. The shared brief
(`00-shared.md` lines 340-342) says *nothing is timed while another
session's gate runs*; its load clause (above 4) did not fire at 3.04. The
seat knew a gate was running at 23:34 (its line 251, *load 5.4 to 7.0 ...
another session's gate*). And the cleanness test it applied, `real` within
0.11 s of `user` plus `sys` per block (line 481), admits 1.1 ms of waiting a
launch, the size of the effect it reports (1.2 and 1.7 ms).
**UNVERIFIABLE as a timing.** The direction is plausible (alternated pairs
cancel a slow drift; the empty-`main` row, +0.9 ms, isolates the frameworks
from the new code), and panel 242's R5 refused libcurl for exactly this shape,
*a library every verb loads* (`00-shared.md` lines 110-114), which no seat
tied to this finding. What settles it: the same `launch.sh` on a still
machine.

**Condition 1's judge cannot see the loss it guards. FAIL as written.** It
asks that `compare --clock all` read no loss past its floor, a median 0.5 %
(`.claude/rules/verification.md` § The latency ceiling's instrument). The
`check` clock is one launch of `heroes check compiler/main.hero`
(`tests/harness/latency_runs.hero:27-28`): 1.7 ms is 0.015 % of the newest
ledger row's 11.23 s (`docs/measurements/061-the-latency-ledger.md`, the
2026-12-03 row), so `compare` passes with the frameworks loaded eagerly. The
`seed` clock is clang on the tree's `seed/heroes.c` (`latency_runs.hero:30-44`),
the same file for both compilers, so `compare` cannot see the seed's
+243,794 bytes at all; and both compilers `check` the same tree, so the 771
added lines (779 new, +53 -61; against 266,725 lines of tracked
`compiler/*.hero` by `wc -l`, +0.29 %) are on both sides of every pair. Only
the level sees growth: `tests/harness/suite_latency.hero` pins 12.3 s for
`seed`, and the newest row reads 11.66 s, 5.5 % of room against +0.5 % of
bytes (INFERENCE that it fits; unrun). **What condition 1 needs instead**: a
launch clock, the seat's own alternation made an instrument or a fourth clock
of `latency.hero` over a small `check`, judged on a still machine.

### 9b. The lazy `dlopen` route, held against `hero_tls.c`

- **87 framework names, PASS**: `nm -u heroes-tls` in the seat's copy lists
  315 undefined symbols, 87 of them `nw_`, `sec_`, `Sec`, `CF`, `kSec`, `kCF`
  and `_nw_`. **12 are data**: `__nw_content_context_default_message`,
  `__nw_content_context_final_send`,
  `__nw_parameters_configure_protocol_default_configuration`,
  `__nw_parameters_configure_protocol_disable`, three `kCFType...CallBacks`
  and five `kSecAttrKey...`. `dlsym` gives their addresses and each is read
  through a pointer, as the seat says (line 508). PASS.
- **No constant strings, PASS**: `grep -c CFSTR runtime/platform/hero_tls.c`
  0, and `nm -u heroes-tls | grep -c -i constantstring` 0. A `CFSTR` would
  have imported `___CFConstantStringClassReference` and loaded CoreFoundation
  at launch whatever the table did.
- **Availability (F2's class) survives only if the table is typed from the
  declarations. Measured**: `critic2/lazyavail.c` declares
  `static __typeof__(sec_protocol_metadata_copy_negotiated_protocol) *` and
  calls it unguarded under `-Werror=unguarded-availability-new`: an error at
  `-mmacosx-version-min=13.0` (*only available on macOS 15.5*), exit 0 at
  15.5. A table of hand-written `void *` casts would erase that check in
  silence. **MISSING from condition 1**: the table typed by `__typeof__`, so
  F2's guard stays a compile error.
- **The once**: the Linux engine opens OpenSSL under `pthread_once`
  (`hero_tls.c:2776`, `hero_tls_once`); the macOS table has its shape to copy.
- **The other members the compiler would link name no framework**:
  `grep -n linker_option` over `hero_net.c`, `hero_stream.c`, `hero_time.c`
  and `hero_stream_net.c` finds none; `hero_tls.c:93-95` alone. So the lazy
  route removes all three frameworks from the compiler's launch. **But**
  `hero_proxy.c:57-58` links SystemConfiguration and CoreFoundation the same
  way, and any route that reads the system's proxy settings through it (the
  ffi-pragmatist's line 307-308, for Windows) brings two frameworks back at
  every launch on macOS. Nobody named that conflict.
- **What it changes on an old macOS**: a framework opened at the first TLS
  call turns a launch failure of every verb (§ 2's x86_64 10.13 row, 16
  Network.framework calls at 10.14) into a refusal of TLS alone. INFERENCE by
  reading, in robustness's favour.

The route is sound in shape; the rewrite is unbuilt, as the seat says.

### 9c. The `fetch` golden that moves

- **Which golden, PASS**: `git grep -l -F no_curl -- tests/golden` names one
  file, `tests/golden/fetch/add-and-fetch-with-no-curl-or-git.case/expected`;
  `git grep -l -i -w curl -- tests/golden` names 48, of which the same case's
  `before.toml` and `expected` alone are under `fetch/`, the rest bindings of
  libcurl (`examples/curl`, the HSTS entry) that no route touches.
  `ls tests/golden/fetch | grep -c '\.case$'` 120; the form counts 121 on
  rounds 269, 270 and 271 (`blocking-268/checks/r27x/net-fetch.log`,
  `fetch: 121 passed, 0 failed`), so the seat's *120 passed, 1 failed* is
  the whole form.
- **The message that case now prints is false, and not only for `.invalid`.
  New, measured.** The prototype, `heroes-tls add json --index https://<host>
  -C critic2/dns/app` (the case's `before.toml`), for
  `index.example.invalid`, `p270-critic-nohost-8f3k2.com` and
  `p270-critic-nohost.heroes-lang.org`: each exit 2, *the resolver knows the
  name, and it holds no address of the kind asked (DNS error -65554)*. `dig`
  against this Mac's resolver (`100.100.100.100`) reads `status: NXDOMAIN`
  for both names under real domains; `/usr/bin/curl` says *Could not resolve
  host*, exit 6; today's `./heroes` (`sources 1b82ab8234c78c79`) passes curl's
  words on, *curl: (6) Could not resolve host*. So **on this Mac route (d)
  trades a true message for a false one on the commonest mistake, a mistyped
  index host.** The row is `hero_tls.c:196-197` (`kDNSServiceErr_NoSuchRecord`),
  written on 2026-12-04 by `502a5da22`, and it is live today for every Heroes
  program that dials TLS on macOS (Rebel's `http`). `gh search issues` for
  *knows the name*, *65554* and *NoSuchRecord*: none. The seat saw it for
  `.invalid` alone and left it (*reads oddly ... not filed here*, lines 338-339).
  A false message is `blocking` (`.claude/rules/verification.md` § Bounded
  discovery). Whether Network.framework answers -65554 for every NXDOMAIN or
  only behind this resolver is unrun.
- **The case's rewrite, PASS with one more reason**: the seat proposes
  `127.0.0.1:1` so that no case reaches the network (panel 235's R19). The
  message above carries the resolver's own code, so a golden that asks DNS
  would hold bytes that vary by machine.

### 9d. Route (k) and its veto (lines 382-389 and 578-579)

The brief's (k) (`00-shared.md` lines 278-283) already reads *TLS needed only
for `add`'s `versions` and `list`*. **The veto refuses a reading nobody
proposed: consistent, and vacuous.** The seat's own reading for `fetch`,
*sound ... and worthless on this host* (C4: every `http://` a `301`), agrees
with the historian's apt page (`historian.md` lines 355-366: integrity from
the signature and the hash chain, the transport unstated). *Worthless on this
host* holds for `heroes-lang.org`; an index served elsewhere is unmeasured.
**Nobody named what plain HTTP gives away**: which packages and versions a
machine fetches, to anyone on the path. A question, not a ruling.

### 9e. The eight conditions against the other seats

| the compiler-engineer's condition | the other seats | verdict |
|---|---|---|
| 1, the launch cost | no other seat measured a launch | FAIL as judged (9a); the lazy route sound in shape, owing the `__typeof__` table (9b) |
| 2, proxies | the ffi-pragmatist's F4: `nwproxy.c` (macOS 14) or said in the message | agree on *said, never silent*. `connect_after` does not tunnel as declared (§ 6); either tunnel is a runtime change, so *0 lines in `runtime/`* (line 526) would not hold; `nwproxy` adds a 14.0 guard beside F2's 15.5 |
| 3, one connection per host | the ffi-pragmatist's prediction, fewer than 30 TLS connections | consistent |
| 4, the stall bound as curl's | the ffi-pragmatist's Q1 step 5, measured and repaired in its client | consistent |
| 5, the roots and the `CERT_UNTRUSTED` words | F3: tell *no store* apart from *untrusted authority* | contradiction, settled in § 5: condition 5's message is false where a store exists and lacks the root; F3's is the robust one |
| 6, defect 3217 first | F3's second half | consistent |
| 7, the seed's one line, members carried by the emission | nobody else; Windows unrun by the seat | **measured here, MISSING**: the five members as one unit in the prototype's order (`seed-tls-unity.c`'s tail: time, stream, net, stream_net, tls) compiled `zig cc -target x86_64-windows-gnu -std=c11 -I runtime -c` (zig 0.15.2, MinGW-w64 headers): exit 0, **1 warning**, *Please include winsock2.h before windows.h* (`hero_time.c:40` includes `<windows.h>` with no `WIN32_LEAN_AND_MEAN` before `hero_net.c:158`'s `<winsock2.h>`); the same unit with `hero_net.c` first: 0 warnings. The CI's and the box's target is MSVC's (`-Wl,/STACK`), whose SDK headers are unrun here. So the emitter's ~20 lines owe an order, or each member its own `WIN32_LEAN_AND_MEAN` |
| 8, Windows before it lands | nobody ran `heroes add` on the box; C3-windows is a probe, not the verb (the seat's own lines 575-576) | consistent |
| (none) | **F1**, the 45 OpenSSL signatures and 29 numbers held by the net; the ffi-pragmatist *would turn this to a veto* without it (lines 499-506) | **MISSING from the compiler-engineer's conditions**; it is the one condition a seat makes a veto of |
| (none) | **F2**, `hero_tls.c:4467` guarded, or the floor stated at 15.5 | **MISSING** from the compiler-engineer's conditions; 9b says the lazy rewrite must keep it |
| (none) | **F5**, the transport's cases from `server.py` | half covered by conditions 3 and 4. **Where the server lives, nobody asked**: `grep -l '"python3"' tests/harness/*.hero` finds no module of the net that runs Python, and none serves TLS; `hero_tls_listen` exists (`runtime/hero_tls.h:216`), so the cases need a server written in Heroes and a fixture authority, and a reading of R19 that a loopback server is not the network |

**The (j) refusal against the others**: § 5 holds it. One gap beside it:
condition 5 says `SSL_CERT_FILE` is *a variable of the command's surface ...
the sitting or the spec-warden admits*. The spec-warden's report names
neither it nor `HTTPS_PROXY` (`grep -n -E 'SSL_CERT_FILE|HTTPS_PROXY'`: 0
lines), the spec names no environment variable at all (`grep -n -E
'HEROES_[A-Z_]+|MACOSX_DEPLOYMENT_TARGET|CPATH|PKG_CONFIG'
spec/heroes-spec.md`: 0 lines), and the class exists
(`.claude/rules/cli-surface.md:103`, *the machine's environment*). **MISSING**:
which seat rules whether `heroes` names the variables it reads, now that it
would read them itself rather than through curl (§ 6: five today).

**A suspicion of mine, checked and withdrawn**: `hero_tls.c:2079`'s `wcscpy`
does not warn in a seed carrying the members, since
`runtime/heroes_runtime.h:45-48` defines `_CRT_SECURE_NO_WARNINGS` before its
first system include and the seed's first line reaches it
(`runtime/heroes_unit.h:26`). Nothing to file.

## 10. Times in the reports that are not readings (checked between `date` 00:17:49 and 00:21:15)

Every `HH:MM` of each report held to the report's last write (`stat -f
'%SB %Sm'`; `grep -n -oE` of every time, compared by `awk`), and each
window that names a run held to the run's own logs (`stat` of the logs in the
seat's `build/p270-scratch/logs/`):

| report or heading | what it writes | what the files say | verdict |
|---|---|---|---|
| `spec-warden.md`, saved 23:23:42 (born the same second) | line 47, *The measurements (2026-12-09, **23:15-23:25**)* | the file's last write is 23:23:42; its `measure-refresh/` files 23:19:22 to 23:19:23 | **FAIL**: the window ends 78 s after the file was last written |
| `compiler-engineer.md` line 247, *run between `uptime` **23:34 and 23:36*** | its table's first row, the baseline | `add-base.out` born 23:28:33, saved 23:29:28; `count-base.log` 23:28:33 to 23:29:25 | **FAIL** for that row: five minutes before the window |
| `compiler-engineer.md` line 438, *run between `date` **23:43:51** and 23:46:03* | the Linux table, logs `linux.log` and `linux45.log` | `linux.log` born 23:42:28, saved 23:43:24; `linux45.log` 23:44:13 to 23:45:52 | **FAIL** for `linux.log`: written before the window opened |
| `compiler-engineer.md` § 10, 23:47:46 to 23:52:36 | a timing | inside its window, beside round 271's gate (9a) | UNVERIFIABLE as a timing |
| `compiler-engineer.md` line 251, *every wall below is a reading, never a timing* | H's `real 30.02` | load 5.4 to 7.0, said | PASS: honest |
| `historian.md` (saved 23:31:12), `ffi-pragmatist.md` (saved 23:36:19), `compiler-engineer.md` (saved 23:54:32) | every other time | none later than its file's last write | PASS |

None of these moves a resolution; each is CLAUDE.md § RUN IT's *a number is
measured in the session that writes it* met by a heading written from a plan.

## 11. Question 7's texts: what the brief and the seats did not list

**design.md 988-993 and line 3841, PASS**: the spec-warden added both
(`spec-warden.md` lines 219-220), with `.claude/rules/rebel.md:24`.

**More, found by `git grep -n -w curl` and `grep -n 'written with Rebel'` over
`compiler/`, `docs/platforms/`, `docs/roadmap/`, `README.md`, `site/src/` and
`.claude/`** (the `examples/curl` binding, the spec page's `curl -L` line and
dated history paragraphs read and left out):

- **`compiler/fetch/transport.hero:1-6`**, the module's header: *`git` and
  `curl` run as programs ... (panel 235's R10) ... never a library bound into
  `heroes`: ... libcurl would put a TLS client in every `heroes`*. Under (d)
  it is false whichever library; **the prototype keeps it word for word while
  running no curl** (`sed -n 1,8p` of the seat's copy).
- **Panel 235's R10** (its file, line 693) and **panel 242's R5** (line 169):
  sittings are records and are never rewritten, so a ruling for (d) owes a
  sentence in its decision issue and design.md saying it supersedes them.
  The brief names R5 (`00-shared.md` lines 110-118); **no report names R10**
  (`grep -c R10`: 0 in each of the four).
- **`compiler/cli/doctor.hero` lines 33, 345 and 370**: `heroes doctor`'s
  `curl` row and the test that asserts it (`got[7 + swift].name == "curl"`).
- **`docs/platforms/linux/Dockerfile.arm64` lines 64-86 and
  `Dockerfile.amd64` lines 62-79, and `docs/platforms/linux/LINUX-MACHINE.md`
  lines 115-134**: `curl`'s own image layer, added 2026-12-01 because 14
  `fetch` cases failed without it; its reason goes under (d).
- **`docs/roadmap/milestones/M-package-index.md:35`**: *the parts it would
  replace (`git` and `curl` launched, the index read over HTTP)*.
- `docs/platforms/windows/WINDOWS-MACHINE.md:442` names `curl` among Git for
  Windows' tools: unmoved by any route.

## 12. Writes outside the repository's root (checked between `date` 00:17:49 and 00:21:15)

`find <dir> -maxdepth 3 -newermt '2026-12-09 22:40'` over `/private/tmp`
(the Claude folders aside), `/private/var/tmp`, `~/.cache` and the session's
scratchpad:
- `/private/tmp/omarchy-qemu-gpu.JXSXZW` (00:00:01), another project's by its
  name, and `/private/tmp/node-compile-cache/...` (00:00:00), Node's own
  cache (round 271's site build ran at 23:29, `colour-site.log`; INFERENCE
  that it or a later Node run wrote it). Neither is a seat's.
- the scratchpad holds `power-on.log` alone, 22:29, before the sitting.
- `/private/var/tmp`, `~/.cache` (where zig keeps its cache by default):
  nothing written tonight.
- the compiler-engineer's slip (its lines 30-35), logs first written under
  `/private/tmp` and moved by the seat: recorded by the seat, PASS for the
  record. The seat's containers mounted `runtime/` read-only (its line 440).
- this pass's own: swift's module cache, zig's caches and every temporary in
  `toolchain-open-scratch/critic2/`.

So **no write outside the root remains from this sitting**; the negative rests
on the four places searched.

## 13. Other things missing

- **Channels (question 4) were tried in private by nobody with a shell.**
  Homebrew 7.0.19 is on this Mac (`brew --version`), Docker too; `nix` is not
  (`which nix`: not found). The historian sourced the pages (its lines 55-70,
  100-125) and has no shell; neither Bash seat ran `brew tap-new` with a
  formula over a local tarball, the trial the brief names.
- **Where an installed `heroes` finds `runtime/`: ruled by nobody.** K1
  (`00-shared.md` lines 241-245): `share/heroes/runtime` is never looked in,
  `libexec/` read and not run, and a binary inside the repository silently
  took the main checkout's `runtime/` by walking to `/`. The historian notes
  Homebrew's own example installs to `libexec` (its line 66). Every channel
  rests on this, and whether the upward walk is itself safe for an installed
  binary under a home folder holding a checkout is a question nobody asked.
- **The glibc floor is the runtime's, not the member's: measured.** The
  ffi-pragmatist infers that a `heroes` built in an older image *lowers
  `GLIBC_2.34` with no change in this member* (its lines 371-373).
  `objdump -T` of the compiler-engineer's two Linux compilers
  (`p270-compiler-engineer/build/p270-scratch/linux/h1` and `h2`, in
  `heroes-linux-arm64:latest`, `--network none`): **19 symbols at
  `GLIBC_2.34`**, every one of them a symbol glibc 2.34 moved into `libc`:
  `__libc_start_main`, `dlopen`, `dlclose`, `dladdr`, `dladdr1`,
  `pthread_create`, `pthread_once`, `pthread_join`, `pthread_key_create` and
  ten more `pthread`. Built in an image older than 2.34, those live in
  `libdl` and `libpthread`, and the seed's one line names neither
  (`grep` over `compiler/cli/*.hero`: `-pthread` only in pkg-config's tests).
  Whether clang links it there is **unrun** (INFERENCE that it fails);
  `debian:bullseye` (glibc 2.31) is on this Mac (`docker images`) but not
  among the images this pass may use. So route (b) for glibc touches the
  seed's line, which condition 7 wants kept.
- **The Windows unity order** (9e, condition 7) and **the resolver's false
  message** (9c) are the two new measured findings of this pass that touch a
  condition.

## The findings that would change a resolution

1. **Compiler-engineer, condition 1 (lines 548-553) and § 10 (lines 471-512).**
   `compare --clock all` cannot see a launch cost (0.015 % of `check`) or the
   seed's growth (both compilers read one seed), and the 1.2 and 1.7 ms were
   read beside round 271's gate. The condition needs a launch clock on a
   still machine, and the lazy table typed by `__typeof__` so F2's guard stays
   a compile error (9a, 9b).
2. **Compiler-engineer, lines 338-339 and its adoption of (d) (lines
   524-545); the ffi-pragmatist's adoption of (d).** `hero_tls.c:196-197`
   tells an NXDOMAIN as *the resolver knows the name*, measured on three
   hosts; under (d) that is `heroes add`'s message for a mistyped index host,
   where today's is curl's true one. A `blocking` defect, unfiled, owed before
   (d) lands, as condition 6 owes defect 3217 (9c).
3. **Compiler-engineer, condition 5 (lines 565-569), against the
   ffi-pragmatist's F3 (lines 513-518).** Condition 5's message is false where
   a store exists and lacks the root; F3's form is true in every row. And the
   prototype's `SSL_CERT_FILE` replaces the Keychain on macOS where OpenSSL
   adds to nothing on Linux (§ 5).
4. **Compiler-engineer, condition 2 (lines 554-560) and line 526.**
   `hero_tls_connect_after` takes one host, so it does not tunnel as declared;
   either tunnel, it or the ffi-pragmatist's F4 (lines 519-522), changes
   `runtime/` (§ 6).
5. **Compiler-engineer, conditions (lines 546-576).** F1 and F2 are absent;
   the ffi-pragmatist turns F1 refused into a veto (lines 499-506, 528) (9e).
6. **Compiler-engineer, condition 7 and § 9 (lines 410-419).** On Windows the
   members in the prototype's order warn under MinGW's headers (*include
   winsock2.h before windows.h*); `hero_net.c` first, 0 warnings; MSVC's
   headers unrun (9e).
7. **Ffi-pragmatist, lines 371-373 (glibc route (b)).** The `GLIBC_2.34`
   floor is 19 `dl` and `pthread` symbols glibc 2.34 moved into `libc`, so an
   older image touches the seed's one line (§ 13).
8. **Every seat adopting macOS route (b) (the ffi-pragmatist's lines
   483-486).** `MACOSX_DEPLOYMENT_TARGET` does not reach the Swift members,
   three of which are refused below 14.0 or 15.0 (§ 2).

## Routes and questions nobody listed

- **Routes**: `hero_tls_connect_after` given a dial address apart from the
  name it checks, a `CONNECT` inside Network.framework's own connection with
  no macOS 14 floor (§ 6); a launch clock in the latency instrument (9a);
  members appended sockets first, or each member defining
  `WIN32_LEAN_AND_MEAN` (9e).
- **Questions**: whether `heroes` honours the system's proxy settings on
  macOS (`hero_proxy.c`, which curl never read), and what SystemConfiguration
  at every launch would cost (9b); `NO_PROXY`, honoured today through curl
  (§ 6); a `git` entry through the proxy and an index entry around it (§ 6);
  which seat rules whether `heroes` names the environment variables it reads
  (9e); what plain HTTP tells the path about which packages a machine fetches
  (9d); where F5's server lives, a Heroes server over `hero_tls_listen`, and
  whether a loopback server is *the network* under R19 (9e); where an
  installed `heroes` finds `runtime/`, and whether the upward walk is safe
  (§ 13); whether Network.framework answers -65554 for every NXDOMAIN or only
  behind this resolver (9c); a quadratic push in the transport's buffers,
  tested at 4.5 MB or named in `SLOW_APPENDS` (§ 8); a dated correction of
  verification.md's stage-2 sentence naming stage 3 (§ 4); a private
  Homebrew tap trial, Homebrew being on this Mac (§ 13).

Status: DONE. `date` printed the line below at the end of this pass.
Thu Dec 10 00:24:24 CET 2026
