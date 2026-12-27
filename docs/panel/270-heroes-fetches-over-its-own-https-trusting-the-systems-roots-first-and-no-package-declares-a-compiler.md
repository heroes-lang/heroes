# Panel 270: heroes fetches over its own HTTPS, trusts the system's roots first, honours a proxy or refuses, and tells the oldest compiler a package needs without a package declaring it

**Status: provisional, author ratification pending.** Convened 2026-12-09 by TOOLCHAIN,
the session opening M-delivered-toolchain, on the author's *sì, adesso* to the question
CLAUDE.md § 4 asks once per milestone. The briefs were first written before 22:50, the
seats ran from about 23:15, the critic's second pass ended at 00:24:24 on 2026-12-10, the
timed measurements ran from 00:25:03 to 00:38:44, and this synthesis was written from
00:46 (`date`). The sitting's tree: `52c9b9a06` (lane `toolchain-open`; `main` moved to
`295ffb2a1` at 00:01, round 271, which touched none of the files the rulings read).
Briefs: `docs/panel/270-briefs/`, with the measurements in `270-briefs/measurements/`;
reports: `docs/panel/270-reports/`.

## The proposal, as put to the seats

Not one proposal but seven questions, each put as a question and not a premise
(`270-briefs/00-shared.md` § The seven questions): (1) `curl`, the author's question of
2026-12-08, meant as *I would still evaluate doing without git and curl, above all
curl*; (2) `git`; (3) the index's engine and publishing, decided before the transport
because it determines what the transport reads; (4) the channels; (5) the oldest
`heroes` a package builds with, against `compiler/module/catalogue.hero:8-13` and
CLAUDE.md § 2; (6) `-O` and what a built program needs where it runs; (7) the texts the
rulings move. Each question's routes are the coordinator's list, `00-shared.md` § The
routes, each seat asked for one nobody listed.

## How it sat

Full panel (a tool surface and architecture: the transport, the trust it reads, the
environment variables it honours), five seats and the completeness critic.

- **The critic read the briefs first** (`270-reports/critic-briefs.md`, 22:50 to 23:10)
  and failed seven framing facts; the briefs were repaired by 23:13, before any seat
  started.
- **Four seats sat**: compiler-engineer, ffi-pragmatist, spec-warden, historian. **Two
  built route (d) and ran it**, independently: the ffi-pragmatist an 857-line client in
  C over `hero_tls`, the compiler-engineer the transport in Heroes inside its copy of
  the compiler (`compiler/fetch/`, three new modules), as `.claude/skills/panel/SKILL.md`
  § 3c asks of a seat with Bash.
- **The llm-ergonomist did not sit**: its blind reading is a paid run, put to the author
  at 23:15 on 2026-12-09 (12 sessions, task 1 A and B three each, task 2 A, B and C two
  each, at most 0.80 USD a session and 9.50 in all) and not answered before this
  synthesis. What that loses, and what is recommended, is § The blind seat below.
- **The critic's second pass** (`270-reports/critic-reports.md`, 13 sections, DONE at
  00:24:24) held every seat's load-bearing claim to a command, and found eight that would
  change a resolution (its § The findings that would change a resolution): the launch
  cost read beside another session's gate and invisible to `compare`; a false NXDOMAIN
  message in `hero_tls.c` that route (d) would make `heroes add`'s; the
  compiler-engineer's `ca-certificates` message false where a store lacks a root; a proxy
  route that does not tunnel as declared; the ffi-pragmatist's F1 and F2 absent from the
  compiler-engineer's conditions; MinGW's header order on Windows; the glibc floor being
  the runtime's 19 symbols, not a member's; and `MACOSX_DEPLOYMENT_TARGET` not reaching
  `swiftc`.

**Faults of the sitting itself, recorded** (`.claude/rules/records.md` § And the record
says whose idea it was):

- **Times written before they came, the coordinator's first.** The coordinator's shared
  brief and five seat briefs gave windows later than the moment each was saved
  (*rewritten 23:20-23:40* on a file saved 23:12:44; *repaired 23:30-23:45* on files
  saved 23:13), the llm-ergonomist's brief said the blind run was asked *at about 23:45*
  where it was asked at 23:15, and four measurement files (C5, C6, V1b, the blind
  variants' README) gave times after their save. The ffi-pragmatist's report and the
  compiler-engineer's section 9 did the same. Every one is corrected in place with a
  dated note, on the coordinator's or the critic's reading of `ls -lT`; the critic held
  every other time of the briefs and the measurements to its file's save time (its § 1
  and § 10).
- **A citation that did not hold its fact**: C6 was cited for a bundle `curl`'s
  recommends bring, a fact the file did not carry; the coordinator ran it again with
  its command kept and appended it to C6, dated 2026-12-10 (222,073 bytes,
  `ii ca-certificates 20250419+deb13u1`).
- **Writes outside the repository's root** (CLAUDE.md § Hard stops): the historian a
  placeholder file in the session's scratchpad (removed by the coordinator at 23:31),
  the compiler-engineer its first logs there (moved into its copy), the ffi-pragmatist
  one build log beside its copy (moved) and clang's temporaries in the system's
  temporary folder (removed by clang), the critic's first pass four copies of the spec
  (removed). The second pass searched four places and found none of the sitting's left
  (its § 12; a negative resting on those four places).
- **The spec-warden asked whether `spec` is red on `main`**, its pin's digest reading
  `1a478758226c55a1`: refuted (`compiler/measure/pinned.hero:64` and
  `tests/harness/suite_spec.hero:233` hold `2d45068977ed8ddd`; round 271's
  `spec: 40 passed, 0 failed`). The critic found the cause: the seat measured with the
  compiler clang made of the seed (stage 1), which carries the seed's pin, the story
  `.claude/rules/verification.md` § The compiler that judges is a build artifact tells
  of 2026-09-18.
- **The compiler-engineer's launch cost was read beside round 271's gate** (load 5.4 to
  7.0); the coordinator measured it again on a still machine (§ What was measured, B),
  and the direction held at a smaller size.

## The verdicts

| seat | verdict | ground | cost or delta | prediction |
|---|---|---|---|---|
| compiler-engineer | **approve (d)** with (c) inside it, eight conditions; refuse (b), (e), (f), (h), (i), (j) as the default; **veto (k)** for `add`'s reads; Q2 (b) and (c); Q3 files a static host serves, one address per file; Q5 (d), refuse (b); Q6 no objection to `build` at `-O2` if design.md 732-733 moves | §1.1, §1.7, Part 5 | 779 lines in three new modules of `compiler/fetch/` (527 of code), `transport.hero` and `index_files.hero` +53 −61, `runtime/` 0 lines as built (an estimated 150 to 250 for frameworks opened at first use); 14,114 lines of platform C newly linked; the seed +243,794 bytes; the compiler +1,351,920 bytes at `-O0` | at the milestone's tag, `git diff --numstat 52c9b9a06 <tag> -- compiler/fetch/` adds under 1,500 lines, and `heroes add rebel` exits 0 on the CI's Linux leg with no `curl` on `PATH` |
| ffi-pragmatist | **approve (d)**, no veto, conditions F1 to F5 (F1 refused turns to a veto); refuse (e) in every form; (j) only as the fallback where the machine has no store; refuse static and musl as a channel's need | §1.11, §1.12, §4.19 | 17 calls, all to the runtime's own headers; 45 hand-declared OpenSSL signatures and 29 numbers, checked by its `abi_check.py` against OpenSSL 3.5.9, 4.1.0 and 3.5.10 (0 differences, 3 planted caught) | under (d), `heroes add rebel` starts 0 `curl` and fewer than 30 TLS connections; on bare Debian slim it ends at exit 0 or with a message naming `ca-certificates`, never with OpenSSL's words alone |
| spec-warden | **approve a 0-token resolution**; object (not a veto) to variants B and C as spec text; Q3 any engine whose consumer entry keeps `version` + `sum`; Q5 refuse (b), adopt (c) and (d) | §1.6, §1.2, CLAUDE.md § 2 and § 12 | B +34, C +46, Q5 (b) +53, (c)'s clause +16 real tokens on `claude-opus-5` from 14,553; none adopted | spec § 1 reads at most +20 real tokens over 14,553 at the milestone's close |
| historian (advisory) | **approve**: every route has a living precedent; three departures to be written down as deliberate or repaired (one address per file; the macOS floor; the oldest compiler undeclared) | precedent | none | under one address per file, a cold `heroes add rebel` over `https://` is at least five times slower than the same files as one archive over one connection |
| llm-ergonomist | **did not sit** (§ The blind seat) | | | the spec-warden's table of registered shares, unscored |

## What was measured

Every number below is its file's, with the command beside it there.

| what | reading | where |
|---|---|---|
| processes `heroes add rebel` starts today | 2,141 `curl`, 1 `git`; for a `git` source 5 + N `git` | `measurements/C2.md`, `G1.md` |
| Rebel 0.1.0 | 2,139 files, 51.9 MB; one face (`rebel/strings`) 34 requests | `E2.md`; the compiler-engineer's run G |
| route (d) built in Heroes, this Mac and Linux arm64 | 0 `curl`, 3 TLS connections, 2,141 requests, the same sum, `diff -r` 0; chunked, redirects, a stall at 30.02 s, a missing package and an untrusted authority each told | `compiler-engineer.md` § 5, § 6, § 9 |
| route (d) built in C, this Mac, Linux arm64, bare Debian slim | six URLs on one connection; with no store `kind 32`; 148 carried roots read `200` | `ffi-pragmatist.md` Q1 steps 1 to 5 |
| **A**: a cold `heroes add rebel`, loopback TLS, still machine | `curl` per file 19.05 s; route (d) 4.12 s; one archive 0.38 s (13,894,633 bytes) | `270-reports/timed.md` § A |
| **A**, the real host | one reused connection to `heroes-lang.org`: 49 to 104 ms a request; 2,141 in sequence about 105 to 223 s (INFERENCE) | `timed.md` § A, `rtt.txt`, `rtt-reuse.txt` |
| **B**: the three frameworks at launch | `--version` +1.0 ms (2.3 to 3.3 ms), a small `check` +1.1 ms, an empty C `main` +0.9 ms | `timed.md` § B |
| **C**: the seed's one line with the five members | 11.78 to 12.01 s, +2 %; +146,032 bytes; one line on this Mac and in Linux arm64, no flag | `timed.md` § C, `C3.md` |
| **D**: `-O0` against `-O2` | the compiler built 163.80 against 223.24 s; `check compiler/main.hero` 12.51 against 3.68 s; three examples built 1.02 to 1.21 against 2.29 to 2.53 s; their run time under the clock's resolution | `timed.md` § D |
| a panic at the two levels | byte-identical with one frame; with callers identical once addresses are masked, no frame lost | `O2.md` |
| `run` then `build -O2` | the same keys, nothing compiled again | `O3.md` |
| a built binary on macOS | `minos 27.2`, the build machine's | `R1.md` |
| `MACOSX_DEPLOYMENT_TARGET` | reaches clang, not `swiftc`; three Swift members refused below 14.0 or 15.0 | `R1.md`; `critic-reports.md` § 2 |
| `hero_tls.c:4467` | a macOS 15.5 function called with no guard on every handshake | `ffi-pragmatist.md` F2; `critic-reports.md` § 2 |
| a host that does not exist | `hero_tls` says *the resolver knows the name* (DNS error -65554); `curl` says it does not | `critic-reports.md` § 9c; the coordinator's run at 00:24 |
| today's proxies | `curl` honours `HTTPS_PROXY`, `https_proxy`, `ALL_PROXY`, `all_proxy` and `NO_PROXY` on both systems; the prototype none | `critic-reports.md` § 6 |
| a TLS session's stream | no descriptor to wait on (`runtime/hero_stream.h:406-414`), so `hero_poll` cannot wait on several | read by the coordinator, 00:42 |
| `runtime/` beside an installed `heroes` | `share/heroes/runtime` and `libexec/` never looked in; the walk to `/` took the main checkout's | `K1.md` |
| a catalogue field naming a compiler | `v0.7.0`'s `add` refuses the whole catalogue and names no age | `V1b.md`; `spec-warden.md` |
| the host's limits | Pages: 20,000 files Free, 25 MiB a file; about nine Rebel versions on Free | `E1.md` |

## Disagreements

Stated as they stood; each resolution below says which way it went.

1. **Carried roots, (j): one letter, two routes** (the critic's § 5). The
   compiler-engineer refuses roots `heroes` carries *as the default*, for a store frozen
   at each tag that no system update reaches; that argument is against **replacing** the
   system's store, which `hero_tls_connect`'s `roots` does where it is not empty
   (`runtime/hero_tls.h:197-199`). The ffi-pragmatist and the historian adopt carried
   roots **only where the machine has no store at all**, Go's `x509roots/fallback`
   shape; against that form the argument does not bite, since there is nothing for an
   update to reach, and the first `apt-get install ca-certificates` turns it off.
2. **The message naming `ca-certificates`.** The compiler-engineer's condition 5 has
   every untrusted authority on Linux name the package; the critic measured it false
   where a store exists and lacks the host's root, a false message being `blocking`.
   The ffi-pragmatist's F3 tells the two apart by OpenSSL's own default paths, true in
   every row.
3. **`SSL_CERT_FILE` means two things.** On Linux OpenSSL reads it itself through
   `SSL_CTX_set_default_verify_paths` (`hero_tls.c:2970`); the prototype reads it and
   passes the file as `roots`, which on macOS replaces the Keychain. Nobody asked
   whether a variable of the command's surface may change trust on one platform and not
   another.
4. **The proxy on macOS.** The compiler-engineer offers `hero_tls_connect_after`; the
   critic read that it takes one `host` for the dial and the check
   (`hero_tls.c:5020`, `:4846-4852`, `:5110-5118`), so as declared it bypasses the proxy
   or checks the wrong name (INFERENCE by reading, unrun). The ffi-pragmatist compiled a
   `CONNECT` through Network.framework's own proxy configuration (macOS 14 and newer).
   The critic named a third route nobody listed: `connect_after` given a dial address
   apart from the name it checks. Every one changes `runtime/`.
5. **`build`'s default level.** The compiler-engineer has no objection to `-O2`; the
   ffi-pragmatist notes a leak through C is judged at `-O0` on every leg, which today's
   default keeps; the historian's precedents keep the debug build the default (Cargo's
   `build` at 0 and `install` at release, Zig's Debug); panel 197 ruled `build` the
   `-O0` build an author debugs.
6. **One address per file.** The historian reads it as a departure from every package
   source read (Go's zip, Cargo's `.crate`, SwiftPM's zip, Zig's archive); the
   compiler-engineer keeps it as the protocol stands, since it lets a face fetch 34
   files of 2,139. Measured since (A): 10.8 times slower than one archive on loopback,
   and on the real host a request costs 49 to 104 ms even on a reused connection.
7. **The glibc floor.** The ffi-pragmatist infers an older build image lowers
   `GLIBC_2.34` with no change; the critic read the 19 symbols at that version as the
   ones glibc 2.34 moved into `libc` (`dlopen`, `pthread_create` and seventeen more), so
   an older image would need `libdl` and `libpthread` on the seed's line (unrun).

## The resolution (provisional, author ratification pending)

**R1. `heroes add` and `heroes fetch` speak HTTPS themselves, route (d), with `file://`
read in-house, route (c)**: an HTTP/1.1 client written in Heroes under
`compiler/fetch/`, over the runtime's platform layer through `extern "hero_tls.h"`, so
the parsing is bounds-checked and only the runtime's own calls cross the boundary (the
ffi-pragmatist's reason, its C client's first stall bound having been wrong). Its
conditions, each owed before it lands, gathered from the two seats that built it and
the critic's corrections:

1. **Curl's bounds, kept**: `https://` only, a redirect to `http://` refused; at most
   five redirects; 30 s to connect; a stall is under one byte a second averaged over
   60 s, so a trickle ends too; a cap on the size; **one connection per host**, kept
   alive and reused, so run E's 4,282 handshakes are at most 2,141.
2. **A version's files fetched over several connections at once**: at most a bounded
   number per host, each on a thread of its own (`spawn` and a mailbox, spec § 11),
   since a TLS session has no descriptor `hero_poll` can wait on. Measured need: on the
   real host a request costs 49 to 104 ms even on a reused connection, so 2,141 in
   sequence would take minutes (INFERENCE). The bound is read at landing against the
   host that serves the index, and stays under the ffi-pragmatist's 30 connections.
3. **The proxy honoured, or refused, never gone around**: `HTTPS_PROXY`,
   `https_proxy`, `ALL_PROXY`, `all_proxy` and `NO_PROXY` read as `curl` reads them
   today, by a `CONNECT` tunnel on every platform. The tunnel on macOS changes
   `runtime/`: the route built is whichever of the critic's (a dial address apart from
   the name checked, inside Network.framework's connection) and the ffi-pragmatist's
   (the framework's own proxy configuration) builds and runs at the stated floor. Until
   one does on a platform, a set variable there makes `heroes add` stop at exit 2 naming
   it. The system's own proxy settings (`hero_proxy.c`) are not read, as `curl` never
   read them; whether they should be is queued below.
4. **The roots**: the system's store, always, where one exists. **Roots `heroes`
   carries only where the machine has no store at all** (the ffi-pragmatist's
   `store_probe`, OpenSSL's default file and directory both absent): the whole bundle
   of the release's build image, refreshed at every release, said on stderr each time
   it is used, never a pin of one root (the host's anchor is a CDN's choice). Carried
   roots never replace a store that exists. **`SSL_CERT_FILE`, where set, names the
   only roots trusted, on every platform**, said on stderr when used: one meaning
   everywhere, curl's `--cacert`, and what a test against a local server and a network
   behind an inspecting proxy both need.
5. **Every message true in every row**: the Linux engine tells no store apart from an
   untrusted authority (F3), so `ca-certificates` is named only where it is the cause;
   defect 3217 repaired first, *no OpenSSL 3* and *could not be opened* told apart from
   *opened, one function missing*; and the NXDOMAIN message repaired (defect filed from
   this sitting, defect 3221).
6. **The ABI nobody checks, checked (F1)**: the 45 OpenSSL signatures and 29 numbers of
   `hero_tls.c:2689-2770`, and `hero_crypto.c`'s table, held by a check in the net run
   where OpenSSL's headers are, red on any difference. **Refused, this condition is the
   ffi-pragmatist's veto.**
7. **The macOS floor stated and compiled (F2)**: `hero_tls.c:4467` guarded (defect
   3219), every member compiled in the net at the stated floor with
   `-Werror=unguarded-availability-new`.
8. **The launch cost repaired**: the macOS engine opens its three frameworks at the
   first call (`dlopen`), through a table typed by `__typeof__` of the real
   declarations so an availability error stays a compile error (the critic's § 9b);
   judged by a launch clock on a still machine (§ What was measured, B, its command),
   since `compare --clock all` cannot see a millisecond (the critic's § 9a).
9. **The seed's line stays one line**: the whole-program emission carries the members
   it reaches; on Windows the members in an order MinGW's headers accept (sockets
   first, or `WIN32_LEAN_AND_MEAN`), MSVC's headers run on the box.
10. **The cases (F5)**: both framings, chunk extensions and trailers, a cap from
    `Content-Length` and mid-body, six redirects, a redirect to `http://`, a host change,
    an idle close then reuse, a stall and a trickle, a proxy tunnel, and a file of
    4.5 MB, Rebel's largest, so a quadratic read is seen (the critic's § 8: spec § 10's
    `x.f @ x.f.push(v)` copies the whole array). They run against a server the harness
    starts on `127.0.0.1`; a loopback server is not *the network* panel 235's R19 keeps
    the `fetch` goldens from, since nothing leaves the machine.
11. **Run on every platform before it lands**: `heroes add` over Schannel on the box,
    which nobody ran (C3-windows ran a probe, not the verb).

**Refused**: (b) `curl` batched, which keeps the program; (e) each platform's HTTP stack
(libcurl's `...` unchecked even with its header, panel 242's veto reaching it;
CFNetwork's stream deprecated since 10.11; `NSURLSession` from C, an unchecked
`objc_msgSend` cast a message); (f) a helper built on demand (CLAUDE.md § 10); (h) the
index through `git`; (i) `wget`; (j) as the default store. **(k), plain HTTP where the
sum is pinned, is vetoed by the compiler-engineer** for `add`'s reads: the network would
write the sum. **(g), today's route with a better message, is the fallback** where a
condition above cannot be met on a platform.

**What it supersedes**: panel 235's R10 (*`git` and `curl` run as programs ... never a
library bound into `heroes`*) for `curl`; panel 242's R5 keeps its refusal of libcurl,
and one of its reasons, *nothing else installed*, is retired by `hero_tls`, which
entered on 2026-11-17, after both sittings. Both sittings are records and are not
rewritten; the decision issue and design.md say it.

**What conservative would have been**: route (g), `curl` kept and `heroes doctor` and
the message naming how to install it per platform; or (d) with no carried roots,
F3's message naming `ca-certificates` (the ffi-pragmatist's recorded alternative), and
no `SSL_CERT_FILE` of its own.

**R2. `git`, where it still runs, runs once; and a consumer of an index needs none.**
Route (b): one `git cat-file --batch` where the compiler asks `git` for bytes, 7 + N
processes to 8, the bytes measured identical to N `cat-file blob` on this Mac and Linux
(G1), Windows read on the box before it lands. Route (c), *pointers in, files out*: an
index entry's `add` reads files over R1's transport and needs `git` for nothing; the
compiler finds the program's root itself (about 25 lines, owing `safe.directory`'s
ownership refusal as `git` makes it). A `git = ...` entry keeps needing `git`, whole,
and the catalogue keeps that key. Refused: (e) a git client in the compiler (an inflate
nobody built), (d) a forge's archive (an unpacker), (f) a forge's raw endpoints (an API,
rate limited); none was built.

**R3. The index is files a static host serves, one address per file, and a published
version's bytes never change.** The static half first, then the service that publishes,
as the author chose on 2026-11-17 (`docs/roadmap/milestones/M-package-index.md:40-46`,
written in Heroes with Rebel, outside `compiler/`). **One address per file is a written
choice** against the single download every registry the historian read uses: it lets a
face fetch its own files (34 of 2,139), keeps `compiler/fetch/index_source.hero:1-24`'s
protocol and its 120 goldens, and brings no unpacker into the compiler; its price, the
requests, is paid by R1's second condition, and the historian's prediction is scored
against the real host at landing. The consumer's entry keeps `version` + `sum`
(+ `packages`), so spec § 1 moves 0 tokens (the spec-warden's condition). **What the
service that publishes holds**, on the historian's verified precedents:

- a version once published is never overwritten and never deleted: the index's
  generator keeps an append-only record of every published version's sum and refuses
  to publish other bytes under it (a program that runs, as Go's checksum database);
- withdrawal is a mark: `heroes add` skips a withdrawn version, and `heroes fetch` of an
  entry already pinned to it still fetches it;
- a name is held by its first publisher and never given to another;
- the index's lines are read strictly (a third field on a `versions` line is
  `index_refused` today), so every file the service adds and its shape are decided
  before the next release;
- the host: Pages holds about nine Rebel versions on its Free plan's 20,000 files; the
  host is chosen at the index's step with its measurements.

Not adopted, queued: whether `heroes add` checks a first add against a record kept
apart from the index (Go's signed checksum database), a cost in the compiler nobody
measured. **The alternative recorded for the author**: one archive per version, 10.8
times faster than route (d) for a whole package on loopback (A), at the price of an
unpacker in the compiler (gzip's inflate and a tar reader, written in Heroes), which no
seat built; a face would then fetch its whole package.

**R4. Every channel builds `heroes` from the seed with the one clang line**, route (a),
as the milestone's page says: first a Homebrew tap, tried in private with `brew
tap-new` and a formula over a local archive (Homebrew is on this Mac; nobody ran it,
the critic's § 13); a Nix flake by path, in a container (flakes are experimental by
Nix's manual); an image built locally; the Claude Code plugin (2084). A channel takes
`seed/` and `runtime/` alone, 10.0 MB, not the whole tag (K2). **An installed `heroes`
finds its runtime in `share/heroes/runtime` beside its prefix**: the walk above the
executable looks in each ancestor's `runtime/` and then its `share/heroes/runtime`,
nearest first (K1: Homebrew's idiomatic place is never looked in today, and the walk
went on to the main checkout's). Whether a walk that reaches `/` is safe for a binary
installed under a home folder holding a checkout is queued. **winget ships a built
artefact only, and Scoop building from source is unverified**, against
`.claude/rules/records.md` § Release tags' *no binary is uploaded*: the author's
question below. Static and musl are refused as a channel's need (a static binary cannot
`dlopen` OpenSSL; the runtime's context calls have no musl definition); task 3158 stays
the runtime's. Building from source, `heroes`' glibc floor is the machine's own, so
disagreement 7 binds only a shipped binary.

**R5. The oldest `heroes` a package needs is told, never declared**: (c) and (d)
together, route (e). The index's generator computes, per version, the oldest release
that checks it and records it in a file no released compiler asks for (a third column
in `versions` makes `v0.7.0` refuse the package, measured); `heroes add` takes the
newest version this compiler checks; and a refusal inside a placed package's file says
the compiler's own release and, where that record is placed beside the tree (never
inside it, where the fingerprint check reads), the release the package needs. No
catalogue field and no spec sentence. **Refused, (b)**: a declared version, which
CLAUDE.md § 2 refuses before `1.0.0`, and which the compilers it was meant to help
cannot read (V1b).

**R6. What a built program needs where it runs, and how fast it runs.**

- **`build` compiles at `-O2` by default**, route (b), `-O0` spelled where an author
  debugs, `--release` still refused: the author's instruction of 2026-09-27, *where
  robustness is not at stake take the one fastest at run time*. Robustness measured
  unmoved: a panic's message byte-identical, no frame lost (O2); the cache shared with
  `run` (O3). What it costs: a cold build about 2.2 times longer (D). The suites and
  legs that judge at `-O0` (`lldb`, the C boundary's leaks) say `-O0` themselves.
  design.md lines 732-733 and panel 197's ruling are superseded in that sentence.
  **Conservative, recorded**: `-O0` as today, with Cargo's and Zig's precedent and
  panel 197's reason.
- **macOS: a floor stated, one number, that does not move with the build machine**, as
  Rust's and Go's: the compiler hands `MACOSX_DEPLOYMENT_TARGET` to `swiftc` as it
  reaches clang (defect 3220), no flag; the number is the oldest macOS the net compiles
  every member at with `-Werror=unguarded-availability-new` (R1's seventh condition),
  read at the platforms' step and not guessed here.
- **glibc**: building from source, the machine's own (R4).

**Answered 2026-12-22, decision 3337** (https://github.com/heroes-lang/heroes/issues/3337), a dated note beneath R6.
The question, put by lane dt-cli on 2026-12-21 as it landed feature 1080: what floor a program's link takes when a
library it links declares a newer `minos` than the stated floor, raylib and SDL2 under Homebrew reading `minos 27.0`
on this Mac that day (`otool -l`) and ld warning at `MACOSX_DEPLOYMENT_TARGET=14.0`. The author's answer to the
coordinator's `/decide` batch of 2026-12-22, at 05:55, in their words *1a 2a 3a 4a 5a*, of which *5a* answers
this: the stated floor binds what Heroes itself compiles, the runtime, the layer's members and Swift members, and a
link raises its floor to the newest `minos` among the dylibs it links, read from each one's `LC_BUILD_VERSION`,
and says so in one line on stderr, option (a)'s reason being that *the binary never states a macOS its libraries
cannot load on*. The macOS bullet above stands as the sitting wrote it; the code that applies the answer is lane
dt-floor's.

**Answered 2026-12-22, defect 3383** (https://github.com/heroes-lang/heroes/issues/3383), a second dated note beneath
R6 (`date` read 19:26:10 as it was applied). The question, put by lane dt-floor-stated: what a program is told that
calls a function newer than the stated floor, `strchrnul` of macOS 15.4 being its case, which ended in exit 2 and
*internal error: compiling the generated C failed* wherever `MACOSX_DEPLOYMENT_TARGET` was set. The author's answer,
meant as *yes to all your recommendations*: where the user set the variable, the program is refused in plain words
naming the call, the macOS it needs and the variable, since the binary would promise a macOS it does not run on;
where the variable is unset, that program's floor is raised to what its calls need and one line says so, as decision
3337 does for a library. The stated floor lands after this repair, never before it.

**R7. The texts**: the spec-warden's table (`spec-warden.md` § Question 7) and the
critic's additions (`critic-reports.md` § 11): design.md 603-612 rewritten (the Rebel
exception withdrawn); 900-901, 933-937 and Part 6's row at 3841 a dated word (the
retired M-standalone-compiler); 732-733 (R6); §3.1's runtime search (R4); and the
sentence that R1 supersedes panel 235's R10. `.claude/rules/cli-surface.md` 97-98 drops
*written with Rebel*; `.claude/rules/records.md` § Milestone identifiers a dated note;
`tests/harness/suite_fetch.hero` 5-7 and `compiler/fetch/transport.hero` 1-6 rewritten
when R1 lands; `compiler/cli/doctor.hero`'s `curl` row and its test (33, 345, 370); the
`curl` layer of `docs/platforms/linux/Dockerfile.arm64` and `.amd64` and
`LINUX-MACHINE.md` 115-134; `docs/roadmap/milestones/M-package-index.md:35` dated. **Spec
§ 1: 0 tokens.**

## Found on the way, filed apart

- **Defect 3219: every TLS handshake on macOS calls a macOS 15.5 function unguarded**
  (`runtime/platform/hero_tls.c:4467`), the ffi-pragmatist's F2, the critic asking 32
  members; `blocking`.
- **Defect 3220: `MACOSX_DEPLOYMENT_TARGET` reaches clang and not `swiftc`**, the critic's
  second pass; `blocking`.
- **Defect 3221: a host that does not exist is told as one the resolver knows**
  (`hero_tls.c:192-197`, DNS error -65554), the critic's § 9c; `blocking`.
- **`.claude/rules/verification.md` § The compiler that judges is a build artifact**
  names stage 2 as the gate's compiler, which the provenance hook refuses where
  `compiler/library_source.hero` has moved since the seed; corrected underneath, dated.

**Questions nobody asked, queued here** (the critic's § Routes and questions nobody
listed): whether `heroes` reads the system's proxy settings on macOS, and what
SystemConfiguration at every launch would cost; whether Network.framework answers
-65554 for every NXDOMAIN or only behind this resolver; what plain HTTP tells the path
about which packages a machine fetches; whether a warning for a push stored back
through a field in a loop serves Part 11 (686 such lines in `compiler/`, never asked
since panel 144).

## Prior art

Only the historian's `verified` precedents each resolution rests on, re-read before
the decision issue quotes them.

- **R1**: Go's `x509roots/fallback`, carried roots only where the system has none
  (taken); Go's client refusing a redirect from `https` to `http` and capping
  redirects (reached first); Node's store fixed at release time, the refresh by release
  (reached first).
- **R3**: Go's module proxy, a version served as files a static host or a `file://`
  URL can hold (reached first); crates.io's *a publish is generally permanent*, names
  first come, a yank a mark (taken); Go's checksum database and `retract` (reached
  first); npm's unpublish after left-pad (what happened when a version could vanish).
- **R5**: Cargo's `rust-version`, an error instead of a less direct diagnostic (reached
  first); Go's `go` line, advisory before 1.21 (reached first).
- **R6**: Rust's and Go's macOS floors independent of the build machine, Rust reading
  `MACOSX_DEPLOYMENT_TARGET` (taken).
- R2, R4 and R7 rest on no precedent of the report.

## The blind seat that did not sit

The paid run was put to the author at 23:15 and is unanswered. What its absence loses:
the spec-warden's registered shares stay unscored, and with them the one measurement of
whether the spec's silence on what `heroes add` runs (task 2) and a note naming the
release (task 1) change what a reader does. **The recommendation: do not run it as
composed.** Task 2's key (`curl` and `ca-certificates`, or the second alone) is the
world R1 retires: with carried roots where no store exists, a bare Debian slim with
clang needs no package at all, so the variant C reader who answers *none* would be
scored wrong for being right. Task 1 still measures R5's message; it is worth its six
sessions (at most 4.80 USD) once step V has written the real message, and task 2 is
worth re-keying once step F has landed. The spec-warden's verdict stands provisional on
that scoring, as its block says.

## Predictions to score

| seat | prediction | checkable |
|---|---|---|
| compiler-engineer | `git diff --numstat 52c9b9a06 <tag> -- compiler/fetch/` adds under 1,500 lines, **and** `heroes add rebel` against the project's index exits 0 on the CI's Linux leg with no `curl` on `PATH` | M-delivered-toolchain's tag |
| ffi-pragmatist | under (d), `heroes add rebel` of Rebel 0.1.0 from an `https://` index starts 0 `curl` and fewer than 30 TLS connections; on bare `debian:trixie-slim` with clang `--no-install-recommends` it ends at exit 0 or with a message naming `ca-certificates`, never OpenSSL's words alone | M-delivered-toolchain's close |
| spec-warden | spec § 1 at most +20 real tokens over 14,553 for everything the milestone delivers (`heroes measure spec/heroes-spec.md --refresh` at the closing commit); and its table of shares per variant | the close; the table when a blind run reports |
| historian | under one address per file, a cold `heroes add rebel` over `https://` at least five times slower than the same files as one archive over one connection | **on loopback, held**: 4.12 s against 0.38 s, 10.8 times (`timed.md` § A); the real host at the index's step |

## The decision

Issue 3218, `Panel 270:`, opened 2026-12-10 at 00:55 by `tests/harness/issues.hero`'s `file`
(https://github.com/heroes-lang/heroes/issues/3218), with the sitting's `## Prior art`, every link
read again that day. The three defects it found are 3219, 3220 and 3221, on M-delivered-toolchain,
each `blocking`.

## Author's verdict

**Pending.** The decision is issue 3218 (`panel 270`), filed 2026-12-10, open until the author reads
the sitting.

**Amended by the author's reading, 2026-12-10 at about 07:31**, in conversation: the answers *1a 2b 3a
4c 5a 6b 7a* to `/decide`'s seven questions on decision 3218, put again at about 07:29 with the
coordinator's recommendations, which were the same seven. A reading, not by delegation. Three of the
seven turn what the synthesis adopted, each after a question of the author's own, and the coordinator's
recommendation moved with all three, each first put as *a*:

- **1a**: R1's route (d) as adopted.
- **2b, R1's fourth condition turned**: `heroes` carries no roots. The system's store, or `SSL_CERT_FILE`'s
  file (3a), is all it trusts; where a machine has no store, `heroes add` stops with a message naming
  `ca-certificates`, told only where that is the cause (F3, R1's fifth condition). The conservative
  resolution recorded above, taken. The author's question, meant as: *are carried roots not a security
  hole, when the few machines without a store can install `ca-certificates`?* The coordinator's reading
  that turned the recommendation: a bundle inside a binary ages with the binary, Go's own package says it
  *"must be kept up to date for security and compatibility reasons"* (the historian's report,
  `270-reports/historian.md` § 3, Go), and it would guard the first `heroes add`, where TLS alone protects
  the sum the index gives; measured, two of the six Linux machines with clang lack a store (Debian slim
  and Ubuntu 24.04 with `--no-install-recommends`, `270-briefs/measurements/C1.md`), macOS and Windows
  none.
- **3a**: `SSL_CERT_FILE`, where set, the only roots trusted on every platform, as adopted; with 2b it is
  also the route for a machine where `ca-certificates` cannot be installed.
- **4c, R3 amended**: one address per file stays, and `heroes add` asks the host for `gzip`
  (`Accept-Encoding`), inflating with Rebel's inflate brought into `compiler/fetch/` as the compiler's
  own code, since the compiler is written with no library (CLAUDE.md § 13), its `limit` kept. Measured
  2026-12-10 by the coordinator: the site's host sends the plain bytes unless asked (`heroes-lang.org`'s
  home 47,616 bytes plain and 13,596 as `gzip`, `spec.md` 38,483 and 15,174, `llms.txt` 9,408 and 3,935,
  `curl -H 'Accept-Encoding: ...'`); Rebel 0.1.0's 2,139 files weigh 51,881,604 bytes plain, 14,476,119
  gzipped one by one (Python's `gzip.compress`, level 6) and 13,894,633 as one archive (A), so asking
  for `gzip` takes 98% of the archive's saving in bytes while a face still fetches its own files. One
  archive per version stays the recorded alternative, scored against the real host at the index's step
  with the historian's prediction; with the inflate in, it costs a tar reader. Unrun: which content type
  the host gives a `.hero`, and whether it compresses it (the site's `_headers` can say).
- **Corrected, a premise of the sitting**: *an unpacker nobody built* (R2's refusal of (e), R3's
  alternative, the decision's draft) was true of the compiler and false of the project. Rebel 0.1.0
  carries DEFLATE and `gzip` written in Heroes from the RFCs, with a `limit` against an input that
  expands without bound (`rebel/library/0.1.0/files/compress.hero`; its reading side in nine modules of
  `compress/internal/`, 1,081 lines without comments or tests, counted by the coordinator, some perhaps
  shared with compression), and a tar reader (`archive/internal/tar_format.hero`, `tar_header.hero`,
  `tar_read.hero`, 448 lines). No seat read them. R2's refusal of a git client in the compiler stands on
  its other grounds; the compiler-engineer's prediction, under 1,500 lines added to `compiler/fetch/`, is
  scored with the inflate counted.
- **5a**: R6's `-O2` default as adopted.
- **6b, R4 amended**: a release's CI builds a Windows binary and attaches it to the release, the
  artefact winget ships; macOS and Linux keep building from the seed. `.claude/rules/records.md`
  § Release tags is amended in the commit that carries this paragraph. The author's question, meant as:
  *why not a binary for Mac and Linux too, which might be faster?* The coordinator's reading: from the
  seed costs one clang run, 11.66 s on this Mac (`docs/measurements/061-the-latency-ledger.md`, the row
  of 2026-12-03); a binary downloads no less (10.0 to 12.2 MB under `gzip -9` for the three compilers in
  this lane, against `seed/` and `runtime/`'s 9.76 MB, K2); clang and `runtime/` are needed either way;
  and a shipped binary carries a floor a build from the seed does not (`minos 27.2` for one built here,
  glibc 2.34, measurements R1 and R2). Recorded for the author to choose: binaries for all three.
- **7a, with a budget the author set at 20.00 USD**, meant as: *on the blind run, number 7, I would do
  20 dollars*. Task 1 once step V has written the real message, task 2 re-keyed once step F has landed;
  at most 0.80 USD a session. The task is https://github.com/heroes-lang/heroes/issues/3233.

R1 to R7 stand as adopted with these amendments, the provisional mark lifted. The issues whose text the
amendments turn are corrected the same morning: 3228 (the roots), 3227 and 3224 (`gzip` and the
inflate), and a comment on 810 (the Windows binary). Decision 3218 closes on the commit that carries
this paragraph.

**The blind reading, run and scored, 2026-12-23 at 03:13** (feature 3233, the author's *7a*; `270-reports/blind.md`, its
tasks re-keyed in `270-briefs/blind/run-3233/`): twenty-four sessions of `claude-opus-5-5`, all counted, 3.890968 USD of
the 20.00. The shares, six sessions an arm:

| task | what the reader had | right | registered by the spec-warden |
|---|---|---|---|
| 1 | a refusal in a placed package, no note | 0 of 6 | 55% (30 to 75), on a task 1 since moved, so not scored |
| 1 | the same, and feature 3225's note | 6 of 6 | 95% (85 to 100): **held** |
| 2 | the specification as it stands, scored against `ca-certificates` alone | 6 of 6 | 40% (20 to 60): **falsified** |
| 2 | the specification saying `heroes add` reads HTTPS itself | 6 of 6 | 60% (40 to 80): above its range |

Task 1's refusal now stands in the package's file, where the message that landed is written, and both outputs are the
compilers' own. Task 2's key was measured, on a bare `debian:trixie-slim` with `clang` and no recommends:
`ca-certificates` alone, no `curl`; its variant B, `curl` named, is retired with the tool it described. **Without the
note every reader sent the user to the package's author; with it every reader named both releases**, so R5's (d) is a need
and not a convenience, and its words need no repair before they ship. **The specification's silence on what `heroes add`
needs changed no answer**, only how sure the reader was (2 of 5 in all six without the sentence; 4 in five and 3 in one
with it), so the spec-warden's objection to a sentence, provisional on this scoring, stands: § 1 owes none. What six
sessions an arm cannot carry, the invented word in task 1's package among it, is in the report.

**Corrected underneath, 2026-12-25, by panel 277**, ratified by the author that day on decision 3480. R1's first condition, the
rate and the 30 seconds and the redirects, is 277's R11. R3, one address for each file, with the author's *4c*, is 277's R2:
a version is one compressed stream a folder. R2 stands: whoever uses an index needs no `git`.
