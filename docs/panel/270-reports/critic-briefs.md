# Panel 270: the completeness critic, first pass, over the briefs

Written 2026-12-09, 22:50 (the folder's `ls -la`) to 23:10 (`date`), by the completeness critic, before any seat is
launched (`.claude/skills/panel/SKILL.md` step 3c). Every check was run in the sitting's tree,
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/toolchain-open` at `52c9b9a06`
(`git rev-parse HEAD` printed `52c9b9a06b1a5bce196e2571251c4bce9d37c099`), read-only, from its
root unless a row says otherwise. The compiler used is the lane's own `./heroes` (`heroes
0.7.0`, `sources 1b82ab8234c78c79`). No Docker container, no network call, no paid run, no build
was made; `docker images`, `gh issue view` and `./heroes doctor` were the only outside reads.
The measurement agents' scratch folder (`.claude/worktrees/toolchain-open-scratch/`) and the
blind seat's area (`.claude/worktrees/p270-blind/`) were read, never written.

**One fault of my own, said here**: at about 23:01 I wrote four temporary copies of the
specification (`spec-at.md`, `spec-A.md`, `spec-B.md`, `spec-C.md`) into the session scratchpad
under `/private/tmp/claude-501/`, outside the repository's root, to compare the blind variants;
they were removed at 23:06 (`rm`, then `ls` showed only a `power-on.log` that was there before).
Nothing else was written outside this file.

Verdicts: **PASS** (the command printed what the brief says), **FAIL** (it did not; what it
printed is given), **UNVERIFIABLE** (no read-only command here settles it; why is given).
Facts resting only on Docker, the Windows box or the network are marked *(Docker)*, *(box)*,
*(network)*: for those I checked that the measurement file says it and that its command could
produce it, and reran nothing.

## 1. The framing facts, brief by brief

### `00-shared.md`

| # | fact (line) | command | printed | verdict |
|---|---|---|---|---|
| 1 | tree `52c9b9a06`, branch `toolchain-open` (4-5) | `git rev-parse HEAD; git branch --show-current` | `52c9b9a06…`, `toolchain-open` | PASS |
| 2 | `main` stands there too (6) | `git rev-parse main` | `52c9b9a06…` | PASS |
| 3 | round 271 not in it (6-7) | `git merge-base --is-ancestor round-271 HEAD`; `git diff --name-only HEAD...round-271` | not an ancestor; one commit, touching only `compiler/cli/replaced_asked.hero`, none of the files the briefs cite | PASS |
| 4 | task 3199, the milestone page, ROADMAP row 80 (16-18) | `gh issue view 3199`; `grep -n delivered-toolchain ROADMAP.md` | 3199 open, `kind:task`, M-delivered-toolchain; `ROADMAP.md:267` row 80 **OPEN** | PASS |
| 5 | the author convened it 2026-12-09, *yes, now* (18-19) | none in the tree | the approved plan (`/Users/joseph/.claude/plans/comincia-a-pianficare-ik-elegant-starfish.md:96-97`) says so; nothing in the tree records it | UNVERIFIABLE (a conversation fact) |
| 6 | the decisions of 2026-12-08, *the milestone page, lines 7-21* (24-28) | `cat -n docs/roadmap/milestones/M-delivered-toolchain.md` | the three decisions stand at lines 8-17; 18-21 are *What it delivers* | PASS (line range loose) |
| 7 | feature 2315 refused, `.claude/rules/rebel.md` (25-26) | `gh issue view 2315`; `grep -n 2315 .claude/rules/rebel.md` | closed 2026-12-08; `rebel.md:23-29` | PASS |
| 8 | the author's choice of 2026-11-17 and variant of 2026-11-23 (Q3) | `grep -n '2026-11-17\|2026-11-23' docs/roadmap/milestones/M-package-index.md` | `:38` and `:54` | PASS |
| 9 | tasks 810 and 2084 (Q4), issue 1080 and task 3158 (Q6) | `gh issue view` each | all open, all on M-delivered-toolchain | PASS |
| 10 | `catalogue.hero:8-13` refuses a language version (Q5) | `sed -n 1,20p compiler/module/catalogue.hero` | lines 10-13: *every key an entry does not have, a compiler flag, a search path, a library, a language version* | PASS |
| 11 | Q7's texts: design.md §1.11 at 484, `HTTP \| libcurl \| http` at 578, 603-612 (*the one exception … written with Rebel*), 985-987; `cli-surface.md:97-98`; `records.md`'s one three-word exception; the two `packages.html`; `suite_fetch.hero`'s comment | `sed -n` each; `grep -n` | every quote stands at the line named (the exception sentence at design.md:605-607) | PASS |
| 12 | `transport.hero` 415 lines; `process.run(program: tools.curl…)` at 87; `no_curl` at 91; exit 2 (63-70) | `wc -l`; `grep -n 'process.run\|no_curl'`; `sed -n 56,70p compiler/fetch/told.hero` | 415; 87; 91; `no_curl` is in `TOOL_CODES`, exit 2 | PASS |
| 13 | the golden `tests/golden/fetch/add-and-fetch-with-no-curl-or-git.case` (67-68) | `cat …/command …/expected` | present; but it ALSO pins that `heroes add json --index file://../idx` with no `git` exits 2 `error[no_git]` (*a `file://` source is read only inside* the program's repository) | PASS (and see M8) |
| 14 | one `curl` per file, *an index on `file://` included* (64-66) | C2's logs recounted: `grep -c '^curl' …/e2-https-count.log`, `wc -l < …/e2-file-curl.log` | 2141; 2142 (2141 curl + 1 git) | PASS |
| 15 | `git_source.hero` 423 lines, `ls-tree` at 103, `cat-file blob` at 108 (71-72) | `wc -l`; `grep -n` | 423; 103; 108 | PASS |
| 16 | `index_source.hero` 509 lines; the protocol; listing `<sha256hex>  <path>` sorted; `sha256-` of the list (73-76) | `wc -l`; `sed -n 1,24p`; `grep -n` in `module/fingerprint.hero` | 509; layout at `:7-9`; line built at `fingerprint.hero:123`, `sort(names)` at `:117`, `"sha256-"` at `:57` | PASS |
| 17 | `HEROES_INDEX` at 49-50 (76-77) | `grep -n HEROES_INDEX` | 49 and 50 | PASS |
| 18 | `host index.heroes-lang.org` answers NXDOMAIN (78-79) | not rerun | M-package-index.md says the same of 2026-12-03 | UNVERIFIABLE *(network)* |
| 19 | `hero_tls.c` 6,008 lines; `ssl_names` at 2798 with `.so.3`, `.so.4` (80-82) | `wc -l`; `grep -n ssl_names` | 6008; 2798 | PASS |
| 20 | entered at `89a33de42` on 2026-11-17, after panels 235 and 242 (82-84) | the brief's `git log --diff-filter=A …`; panel 242's status line | `89a33de42 2026-11-17`; 235 ratified 2026-11-07, 242 sat 2026-11-10 | PASS |
| 21 | `runtime.c` lists `platform/` under `#if 0` from 471 (85-86) | `grep -n '#if 0' runtime/runtime.c` | 471 (five `platform/hero_layer_*.h` headers are included above it, outside the `#if 0`; the members are inside) | PASS |
| 22 | panel 242's R5 at line 169: `git` and `curl` stay programs, libcurl refused by veto without a header and by cost with one (87-91) | `sed -n 160,175p docs/panel/242-*.md`; `:27` | R5 at 169; route (c) at :27 is *a `net/http` package over libcurl* | PASS |
| 23 | *a `heroes` linked with `-lcurl` exits 127 for every verb on a Linux without `libcurl.so.4` (line 247)* (91-92) | `sed -n 240,252p docs/panel/242-*.md`; `grep -n 127 docs/panel/242-reports/ffi-pragmatist.md` | line 247 is the ffi-pragmatist's **prediction** (*Checkable at…*); the measurement is synthesis lines 89-90 and `242-reports/ffi-pragmatist.md:197`, two verbs (`--version`, `check /dev/null`), both exit 127 | FAIL (a prediction cited as a ruling; *every verb* is unmeasured) |
| 24 | `grep -ln hero_tls docs/panel/*.md` names no synthesis (93) | that command | nothing | PASS |
| 25 | `grep -rln hero_tls docs/panel/` names *five briefs and reports of panels 253, 254 and 266* (94-95) | that command, `docs/panel/270-*` left out | **19 files of panels 251, 253, 254, 260 and 266** (251's three briefs, 260's ground files, reports and a route patch) | FAIL |
| 26 | none of them about the package manager's transport, by title (95-97) | titles read; `grep -ci 'curl\|transport\|heroes add\|fetch'` over the 19 | no hit is about the transport (254's *transport* is a mailbox's) | PASS (a title-and-grep reading, as the brief says) |
| 27 | `heroes doctor` asks git and curl since `30b1e6595` (2026-12-08); this Mac's two lines (98-100) | `git show -s 30b1e6595`; `./heroes doctor` | `30b1e6595 2026-12-08 … (defect 3164)`; `ok git git version 2.56.1`, `ok curl curl 8.7.1 …` | PASS |
| 28 | levels: `run_build` `-O0` at 42, `run_run` `-O2` at 73, `run_test` `-O0` at 148 (101-102) | `grep -n level compiler/cli/verbs.hero` | 42, 73, 148 as said | PASS |
| 29 | `--release` refused (103) | `./heroes build --release x.hero` | *`build` does not accept `--release` — it accepts --permissive, …, -O0, -O2* | PASS |
| 30 | `runtime/` sought in every ancestor, `ancestors` at 85, comment at 168, defect 277 (104-106) | `grep -n` | 85; 168; but the comment at 166-169 names **three** places: `$HEROES_RUNTIME`, **`runtime/` under the working directory**, then the ancestors | PASS (incomplete; see row 61) |
| 31 | spec § 1 lines 27-59 hold the bracketed `use`, the catalogue, the entry shapes, `heroes add`, `packages` (107-110) | `sed -n 27,59p spec/heroes-spec.md` | as said; `heroes add json` at 35 | PASS |
| 32 | the spec names no index address, no `curl`, no `git` program, no compiler version (110-111) | `grep -n -i 'curl\|index\b\|heroes-lang\|\bgit\b\|release\|https' spec/heroes-spec.md` over the WHOLE spec | only the catalogue's `git =` key (51), array indexes (362, 367), an unrelated *release* (509) | PASS |
| 33 | 14,553 real, 11,066 vendored, headroom 1,831, FFI 60 (111-113) | `./heroes measure spec/heroes-spec.md` | `real 14553`, `maximum 11066`, `Headroom: 1831 … mortgages 60` | PASS |
| 34 | C1 (120-124) | `measurements/C1.md` read | the file says each clause | PASS *(Docker)* |
| 35 | C1-windows: System32 `curl.exe` 8.16.0 on Schannel, Server 2025 build 26100, no git (125-128) | `C1-windows.md` read | as said | PASS *(box)* |
| 36 | C2: Rebel 0.1.0 2,139 files, 51,881,604 bytes; 2,141 curl; one face 34; `build` starts none (129-133) | `git ls-files rebel/library/0.1.0/files \| wc -l` and the `stat` sum; the logs recounted | 2139; 51881604; 2141; 34 and 34 (`c2-face-a2.log`, `c2-face-b.log`) | PASS |
| 37 | C3: the seed's line links the members with no flag; +146,032 (+0.69%) macOS, +218,616 (+0.99%) Linux, +8.5 MB `bss`; three frameworks; no new `NEEDED`, no newer `GLIBC_`; the probe's rows (134-144) | `C3.md` read; arithmetic; `sed -n` of `hero_tls.c:93-95`, `:2798`, `:3720`, `hero_tls.h:103,124` | the file says each; 146032/21285272 = 0.686%, 218616/22008176 = 0.993%; the cited lines hold what C3 says | PASS *(Docker for Linux)* |
| 38 | C3-windows: 200 OK over Schannel; the compiler's Windows line takes the five, +136,192 (0.41%), five System32 DLLs more (145-148) | `C3-windows.md` read | as said, and the file adds **one warning the shared brief drops**: `hero_tls.c:2079` *`wcscpy` is deprecated* (`sed -n 2079p` shows the `wcscpy` call) | PASS *(box)*, incomplete (see M18) |
| 39 | C4 (149-151) | `C4.md` read | as said; it also records a `308` whose `Location` is **relative** (`/docs/packages/`) | PASS *(network)* |
| 40 | C5: no `curl`, `no_curl`, exit 2, nothing written, `file://` index too (152-153) | `C5.md` read; `transport.hero:91` | as said, **measured with `git` and `clang` linked into its PATH** (`C5.md:9`) | PASS (see M8) |
| 41 | C6 (154-156) | `C6.md` read | as said | PASS *(Docker)* |
| 42 | defect 3217, `blocking`, line 3720 (157-160) | `gh issue view 3217`; `sed -n 3710,3724p` | open, `class:blocking`, M-delivered-toolchain; the words at 3720 (the non-Windows arm) | PASS |
| 43 | 3217 *to be repaired after round 271 merges* (159-160) | none | a plan, not a fact of the tree | UNVERIFIABLE |
| 44 | G1: 7 + N, 12 and 47; `cat-file --batch` byte-identical 5/5, 40/40 (163-166) | `G1.md` read; `sed -n` of `git_source.hero:84,94-97` and `add_wanted.hero:200` | as said; the cited lines hold the calls | PASS |
| 45 | G2: 20 MB `.git`, 55 MB checkout; 165 MB and 27,489 files; no key narrows a git entry to a folder (`catalogue.hero:250-269`) (167-171) | `G2.md` read; `git ls-tree -r v0.7.0 \| wc -l`; `sed -n 245,272p compiler/module/catalogue.hero` | 27489; the keys are `version`, `git`, `tag`, `commit`, `path`, `sum` (and `packages`, read apart, which names packages at the entry's root) | PASS *(network for the clone sizes)* |
| 46 | E1 (174-177) | `E1.md` read; the largest Rebel file by `stat` | as said; 4,571,582 bytes | PASS *(network)* |
| 47 | E2: exit 0 from `file://` and `https://localhost:8443`, one sum equal to `shasum`'s; 35 files differ v0.7.0..52c9b9a06, 6 A 1 D 25 M 3 R (178-183) | `E2.md` read; `git diff --name-status v0.7.0 52c9b9a06 -- rebel/library/0.1.0/files \| cut -f1 \| sort \| uniq -c` | `6 A, 1 D, 25 M, R050, R054, R067`, 35 | PASS |
| 48 | O2, O3 (186-190) | files read | as said | PASS |
| 49 | R1: `minos 27.2`; no flag; `MACOSX_DEPLOYMENT_TARGET` works; *held by no test* (193-196) | `R1.md` read; `git grep -l 'MACOSX_DEPLOYMENT_TARGET\|mmacosx-version-min\|minos' -- tests .github compiler runtime seed rebel` | as said; the grep names one Rebel table file and nothing in `tests/` or `.github/` | PASS |
| 50 | R2: GLIBC_2.34; fails on 2.31, runs on 2.35 (197-198) | `R2.md` read | as said (2.32 to 2.34 untried) | PASS *(Docker)* |
| 51 | R3-windows (199-200) | `R3-windows.md` read | as said | PASS *(box)* |
| 52 | R4: glibc `-static` fails at `siglookup.c:194`; `-static-pie` aborts; musl 8 errors in `sigjump.c` and `siglookup.c` (201-204) | `R4.md` read; `sed -n 147p;194p runtime/parts/siglookup.c`; `sed -n 191p runtime/parts/sigjump.c` | `_DYNAMIC` declared at 147, walked at 194; `dladdr1` at `sigjump.c:191` | PASS *(Docker)* |
| 53 | K1: a `bin/` symlink works; `share/heroes/runtime` **and `libexec/`** never looked in; the main checkout's `runtime/` taken (207-210) | `K1.md` read | as said, except that **`libexec/` was not run**: K1 ran `share/heroes/runtime` only; `libexec/` follows from the code read | PASS (one clause by code reading) |
| 54 | K2: `seed/` and `runtime/` 9.76 MB gzipped, 5.9% of 165.07 MB; with `compiler/` 12.93 MB (211-212) | `git ls-tree -r --name-only v0.7.0 -- seed runtime \| wc -l`; `git archive v0.7.0 seed runtime \| gzip -9 \| wc -c` | 200; 9758817 | PASS |
| 55 | V1: `v0.7.0`'s seed is HEAD's (217-218) | `git diff --quiet v0.7.0 HEAD -- seed/` | identical | PASS |
| 56 | V1b: `v0.6.0` (2026-11-03) refuses at the first `use <rebel>/…` with `expected_module_name`; bracketed `use` entered `301ce606c` on 2026-11-08 (219-223) | `git log -1 --format='%h %ad' --date=short v0.6.0`; `git log -S'use <' --reverse -- spec/heroes-spec.md`; `git tag --contains 301ce606c` | `265e11e7f 2026-11-03`; `301ce606c 2026-11-08`; first tag `m-package-manager` | PASS |
| 57 | the seats' copies `.claude/worktrees/p270-<seat>/`, detached at `52c9b9a06` (255-257) | `git worktree list` | three, each `52c9b9a06 (detached HEAD)`, clean, no compiler built yet | PASS |
| 58 | images `heroes-linux-arm64:latest`, `heroes-linux:latest`, `heroes-linux-gtk:arm64` (273-274) | `docker images` | all three, beside `debian:trixie-slim`, `ubuntu:24.04`, `alpine:latest`, `fedora:latest` and others | PASS |
| 59 | pulling is allowed, the author 2026-12-03 (274-275) | CLAUDE.md § Verification | *pulls the image (author, 2026-11-20 and 2026-12-03)* | PASS |
| 60 | exit 2 is the contract's *the tool could not run* (69-70) | `grep -n 'contract of every invocation' .claude/rules/cli-surface.md` | `:55-56` | PASS |
| 61 | **Beware the runtime search (K1): a binary inside the repository finds the nearest `runtime/` above it; a test of an installed layout sets `HEROES_RUNTIME` or stands outside every checkout under `.claude/worktrees/p270-<seat>/`** (261-264) | `ls -d /Users/joseph/Temp/heroes/heroes-lang/runtime`; `sed -n 160,170p compiler/cli/runtime_places.hero` | the main checkout's `runtime/` is an ancestor of every folder under `.claude/worktrees/`, so no place under `p270-<seat>/` is outside every checkout; and the SECOND place searched is `runtime/` under the **working directory**, before any ancestor of the binary, so a seat running from its worktree's root takes that worktree's `runtime/` whatever binary it runs. With no file allowed outside the root, only `HEROES_RUNTIME` or a container isolates an installed layout on this Mac | FAIL |

### `compiler-engineer.md`

| # | fact (line) | command | printed | verdict |
|---|---|---|---|---|
| 62 | the reading list's line ranges (10-16) | `wc -l` and `sed -n` of each | all in range; but *`index_source.hero` (the protocol, lines 40-70)*: the protocol is the header at 1-24 (layout 7-9); 40-70 hold `HEROES_INDEX`, `TEXT_CAP`, `Listed` and the start of `versions` | FAIL (minor: the protocol's lines) |
| 63 | C3: the seed's line links the members unchanged (17-19) | row 37 | | PASS |
| 64 | a group saying `layer`, panel 260 (21) | `ls docs/panel \| grep ^260-` | panel 260's file names `layer` | PASS |
| 65 | **a `301`/`308` followed only to `https://` on the same host (C4)** (23-24) | `sed -n 60,86p compiler/fetch/transport.hero`; `C4.md` | today's curl is told `--location --max-redirs 5 --proto-redir =https`: it follows up to five redirects to **any** `https://` host. C4 observed only same-host redirects, one of them a `308` with a **relative** `Location`. *Same host* is a new restriction the brief writes as C4's finding | FAIL (framing) |
| 66 | *what is lost: curl's proxies (`HTTPS_PROXY`), `.netrc`, …* (30) | the same `sed -n` | the words hold no `--netrc`, `--netrc-optional` or `--netrc-file`; whether curl reads `.netrc` unasked is curl's documentation, not read here | UNVERIFIABLE (a premise the seat should check, likely false for `.netrc`) |
| 67 | 120 `fetch` goldens, *`.case` files* (31-32) | `ls tests/golden/fetch \| wc -l`; `ls … \| sed 's/.*\.//' \| sort \| uniq -c` | 120, every one a `.case` **directory** | PASS (they are folders) |
| 68 | `clang_floor.identity`, `Toolchain.asked_answer`, `clang_added.hero:20` (52-53) | `sed -n 15,25p compiler/cli/clang_added.hero`; `grep -n` | `:19-20` name both; `identity` at `clang_floor.hero:104`, `asked_answer` at `toolchain.hero:114` | PASS; the question it frames is already answered by `R1.md:81-89` (the cache keyed the 13.0 build apart through `-###`'s triple), which the brief does not cite |

### `ffi-pragmatist.md`

| # | fact (line) | command | printed | verdict |
|---|---|---|---|---|
| 69 | `runtime/hero_tls.h` (8) | `git ls-files \| grep -i hero_tls` | `runtime/hero_tls.h` (405 lines) and `runtime/platform/hero_tls.c` | PASS |
| 70 | the loader at 2790-2860; the refusals around 3720 (9-10) | `sed -n`; defect 3217's body | `hero_tls_load` 2797-2859; 3715-3724 | PASS |
| 71 | C3 measured `HERO_TLS_CERT_UNTRUSTED` and `HERO_TLS_UNSUPPORTED`; C3-windows read `200 OK` (16-20) | rows 37-38 | | PASS |
| 72 | `seed/README.md`'s Windows line and its stack flag (22-23) | `sed -n 24p seed/README.md` | `… -Wl,/STACK:67108864 -o heroes` | PASS; C3-windows' second half already built that line with the five (exit 0, +136,192, one warning), which the brief asks again without citing |
| 73 | panel 242's line 247 (25-26) | row 23 | a prediction; two verbs measured | FAIL (as row 23) |
| 74 | defect 2421 (29) | `gh issue view 2421` | *an `i32` … past a header's `...` … reads a wrong value* | PASS |
| 75 | G1 ran `cat-file --batch` on this Mac only (31) | `G1.md` | as said | PASS |
| 76 | R1-R4 as summarised (34-35) | rows 49-52 | | PASS |

### `spec-warden.md`

| # | fact (line) | command | printed | verdict |
|---|---|---|---|---|
| 77 | CLAUDE.md § Precedence amended 2026-11-22 (4-6) | CLAUDE.md | *Amended by the author 2026-11-22: the most robust solution now always wins …* | PASS |
| 78 | the runner refuses to start until the heading stands, and copies the report (13-15) | `grep -n 'HEADING\|WARDEN' .claude/worktrees/p270-blind/runner/run.sh` | `HEADING='## The prediction for the blind reading, registered first'`, checked by `grep -q -F` (a substring, so a clock after it on the line passes), the report copied and hashed (`run.sh:35,118-122`) | PASS |
| 79 | 11,066 vendored, 14,553 real (16-17) | row 33 | | PASS |
| 80 | `measure --refresh` refuses any other path (`compiler/measure/pinned.hero`) (19-21) | `sed -n 106,148p compiler/measure/pinned.hero` | `run_refresh` refuses a path no ceiling judges; tests at 138-148 | PASS |
| 81 | the variants placed after *`heroes add json` writes that entry* (24-26) | row 84 | | PASS |
| 82 | spec § 1 lines 27-59 name none; `catalogue.hero:8-13` (32-33) | rows 31-32, 10 | | PASS |

### `historian.md`

| # | fact (line) | command | printed | verdict |
|---|---|---|---|---|
| 83 | E1 did not read R2's limits page (10-12) | `E1.md:23-24` | *the R2 limits page was not read* | PASS |
| 84 | the parenthetical premises: Cargo uses libcurl; opam an external `curl` or `wget`; Zig its own HTTP and TLS client; RFC 2495; Go 1.21's toolchain rules; `minimum_zig_version`; npm's unpublish rules after 2016 (18-37) | none here (web) | handed as facts in parentheses; they are the historian's to verify, and the brief should put them as questions | UNVERIFIABLE *(network)* |
| 85 | *no shell and need none* (7-8) | the seat's tools | Read, Write, WebSearch, WebFetch; every task is reading | PASS |

### `llm-ergonomist.md`

| # | fact (line) | command | printed | verdict |
|---|---|---|---|---|
| 86 | never a subagent; SKILL step 2; 2026-09-30 and 2026-11-19 (3-4) | `sed -n 145,230p .claude/skills/panel/SKILL.md` | both instructions stand there | PASS |
| 87 | panel 266's runner, itself panel 253's (6-8) | `sed -n 1,8p docs/panel/266-briefs/blind/runner/run.sh` | *panel 253's run.sh, changed …* | PASS |
| 88 | the 270 runner *changed only in its inputs, its labels and its budget* (8) | `diff` of 266's `run.sh` and `p270-blind/runner/run.sh` | also: no second stage, one warden instead of two, no compiler check; its header says so | PASS (the header is more exact than the brief) |
| 89 | 12 sessions: task 1 A×3, B×3; task 2 A×2, B×2, C×2; labels r01-r12; the map beside the runner (21-24) | `cat p270-blind/runner/key.txt`; `ls` of each `s/rNN` | exactly those counts; `key.txt` in `runner/`; each reader folder holds `brief.md`, `spec.md`, `task.md` and, for task 1, `check-output.txt`, `main.hero`, `heroes.toml` | PASS |
| 90 | 0.80 USD a session, 9.50 USD ceiling, panel 266's figures (26-28) | `run.sh:32-36` (266) and `:29-31` (270) | `CAP=0.80`, `CEILING=9.50`, `MARGIN 0.25` | PASS |
| 91 | **within the plan the author approved on 2026-12-09, which named this seat at up to 3 USD a session** (28-29) | `grep -n -i 'usd\|budget\|tetto\|spesa\|pagamento\|claude -p\|ergonomista'` over the plan file | the plan names **no budget and no paid run**; its one line on this seat (101) says the seat gets a copy of the spec outside the repository. The 3 USD is the skill's `--max-budget-usd 3` | FAIL (the source cited does not say it; a paid run is one of the four kinds that stay the author's every time) |
| 92 | the free preflight (31) | `tail p270-blind/runner/run.log` | 22:57:42, cost 0, `subtype=success is_error=True`, scan `prompt-alone=yes git-status=reader, no commit claude-md-or-memory=no … cwd-path=seen`, stopped before any paid session | PASS |

### `blind/`

| # | fact | command | printed | verdict |
|---|---|---|---|---|
| 93 | spec at `52c9b9a06`, line 35 the one replaced (README 3-11) | `grep -n 'heroes add json' spec/heroes-spec.md`; `git show 52c9b9a06:spec/heroes-spec.md` compared with `p270-blind/inputs/spec-A.md` | 35; identical | PASS |
| 94 | each variant is one line that replaces line 35 | `wc -l variants/task2-*.txt`; line 35 replaced by each file and `cmp` against the runner's `spec-B.md`, `spec-C.md` | 1 line each; identical; `diff` shows line 35 alone | PASS |
| 95 | every reader's folder holds exactly the brief's files, under base names | `cmp` of each `s/rNN/*` with `brief.md`, `task1.md`/`task2.md`, the variant spec, `task1/{main.hero,heroes.toml,<v>/check-output.txt}` | all 12 match | PASS |
| 96 | no reader-facing file leaks the key, a variant letter or a project name beyond the language's (README 21-23) | `grep -n -i -E 'variant\|\bkey\b\|panel\|270\|toolchain\|claude\|anthropic\|heroes-lang\|worktree\|blind\|measure\|hypothet\|route\|\bA\b\|\bB\b\|\bC\b'` over the reader-facing files | no key, no letter, no panel; *Rebel* in `main.hero` and `heroes.toml` (the package the task needs); `main.hero:1-28` is the original example's header, naming `rebel/examples/ini/main.hero` and `examples/ini/`; the reader's working directory, shown by the CLI, names `heroes-lang`, `p270-blind` (the scan's `cwd-path=seen`) | PASS (two soft tells, M13) |
| 97 | task 1 A is what `v0.6.0` printed (README 31-33) | `cat -v -e …/r-run/v1b/ini/check.err` against `task1/A/check-output.txt` | the five diagnostic lines byte-identical (the other three lines of `check.err` are `/usr/bin/time`'s `real`, `user`, `sys`, which V1b calls *nothing else*) | PASS |
| 98 | the same output with THIS `heroes.toml` (a `version` and `sum` entry, no `heroes.packages/`) | V1b ran a `path` entry | a 0.6.0 reads no catalogue, so the same output is the expectation; not run with this catalogue, and the lane's `./heroes` cannot run it | UNVERIFIABLE (`heroes-060` stands in `toolchain-open-scratch/r-run/v1b/`) |
| 99 | the main.hero is the example the scratch checked | `diff …/r-run/v1b/ini/main.hero blind/task1/main.hero` | identical | PASS |
| 100 | task 2 key, A and B: `curl` and `ca-certificates`; C: `ca-certificates` alone; `git` not needed | C1, C3, C5, C6 read; `transport.hero:186-197` read; `grep -n trixie measurements/*.md` | each clause rests on one measurement or on code (*a program reading its index over `https://` needs curl alone*, `transport.hero:192-194`), but **no measurement ran the task's Dockerfile** in any world: nothing ran `heroes add` or `heroes build` in `debian:trixie-slim` with clang installed `--no-install-recommends` | UNVERIFIABLE (an inference from four measurements) |

**Count: 86 PASS, 7 FAIL, 7 UNVERIFIABLE**, over the 100 numbered rows (row 63 repeats 37 and
row 73 repeats 23, each counted again because a different seat is handed it). FAIL: rows 23, 25,
61, 62, 65, 73, 91. UNVERIFIABLE: rows 5, 18, 43, 66, 84, 98, 100. Counted with
`awk -F'|' '/^\| [0-9]+ \|/ { … $(NF-1) … }'` over this file's tables, run about 23:09.
`./heroes doctor`, `./heroes measure` and `./heroes build --release` ran from the tree's root or
the scratchpad and left nothing: the gitignored `build/` here was last changed at 22:40
(`ls -lt build`), before this pass began, and `git status --short` shows only the briefs, this
folder and the untracked `heroes-seed` that stood before.

## 2. The blind seat's inputs

- **The key matches the measurements it cites**, with three gaps (rows 97-100): task 1 A is
  V1b's diagnostic byte for byte; task 2's answers are each grounded in C1, C3, C5 or C6 and in
  the code, but the whole Dockerfile was never run; the `git`-free claim for an `https://` index
  is the code's comment, never a run with `curl` present and `git` absent (C5 had `git`, the
  golden had neither).
- **Scoring rules the key does not state**:
  - task 2: `apt-get install -y curl` *with* recommends (which `C6.md` implies would bring
    `ca-certificates`, unmeasured) builds in A and B while listing only `curl`: right or wrong?
  - task 1: the folder holds no `heroes.packages/`, so a newer `heroes` would still stop until
    `heroes fetch` (an inference from spec § 1, not run); is *upgrade, then `heroes fetch`*
    right, and *run `heroes fetch`* alone wrong? The key names neither.
- **No leak** of the key, a variant letter or the sitting (row 96). Two soft tells, both
  accepted by earlier sittings or realistic: the CLI shows the reader its folder path
  (`…/heroes-lang/.claude/worktrees/p270-blind/s/rNN`, the scan's `cwd-path=seen`, as in panels
  251 to 266), and `main.hero`'s header (lines 1-28) says the file is run as
  `heroes run rebel/examples/ini/main.hero`, a cue that the program is known to work, which
  points toward the key's *no change*.
- **The two variant lines** each replace line 35 whole and read as well-formed English in the
  paragraph (row 94):
  - B: *`heroes add json` writes that entry, running the programs `curl` and, for a `git`
    source, `git`, which the machine must have; a program that uses no package has no*
    (catalogue.)
  - C: *`heroes add json` writes that entry, reading the index over HTTPS itself, through the
    system's TLS and its trusted roots, with no other program; a program that uses no package
    has no* (catalogue.)

  Three remarks. (1) Each line is about 165 characters in a paragraph wrapped near 78, so the
  edited line is visible as the one unwrapped line of § 1 in B and C and in no line of A; and
  the spec-warden's price of an unwrapped line differs from the wrapped sentence's by its line
  breaks. (2) B describes today's tool loosely: a `git` source starts **no** `curl` (G1: `curl
  0`), every `add` starts one `git` (`rev-parse` for the root, C2 and G1), and a `file://`
  index needs `git` (row 13). (3) C says *with no other program*, while route (d) alone leaves
  `git` for a `git` source; for task 2's index entry neither matters, but the sentence the
  spec-warden prices is the one the spec would carry.

## 3. What is missing

### Routes nobody listed, and what would have to be true for each

- **M1. curl: the index read through `git`**, which removes `curl` and keeps `git`. The
  milestone page lists it among the routes (`M-delivered-toolchain.md:38-40`), and the shared
  brief, which says it read the page whole, drops it from its curl list.
- **M2. git: a forge's raw per-file endpoints** (one file per address at a commit, with a tree
  listing), no `git` and no unpacker, over the same per-file client as the index. The approved
  plan names it (*endpoint grezzi delle forge*, plan line 107-108); the brief keeps only the
  archive endpoint, (d). True if the forge serves files by commit and a listing (its API, rate
  limited).
- **M3. curl: `wget` where `curl` is absent.** C1 measured Alpine with clang: no `curl`, a
  BusyBox `wget` with `ssl_client` that read `https://heroes-lang.org/` at exit 0 (`C1.md:95-97`).
  True if the transport speaks two programs' words and their refusals are told apart.
- **M4. HTTPS over `hero_tls` with roots `heroes` carries.** `hero_tls_connect` takes PEM roots
  (`runtime/hero_tls.h:197-206`: *the only authorities trusted where `roots_count` is not 0*);
  C3 passed none, so bare Debian and Ubuntu failed `HERO_TLS_CERT_UNTRUSTED`. Roots shipped
  with a release, or the index's own authority pinned, remove `ca-certificates` from the images
  C1, C3 and C6 found without one. True if a release refreshes them and the sitting accepts
  their staleness; the precedents (runtimes that bundle a root store) are the historian's to
  find, none verified here.
- **M5. Integrity without TLS where the sum is pinned.** Every file is checked against the
  listing, and the listing against the catalogue's `sum`, before anything is placed
  (`index_source.hero:21-24`, E2), so `heroes fetch` of a pinned entry takes its authenticity
  from the sum, not from TLS. Plain HTTP over `hero_net` (no libssl, no roots) would serve
  `fetch`, TLS being needed only for `add`'s `versions`. True only on a host that serves plain
  HTTP (C4: this one answers every `http://` with a `301`) or with a signed `versions` file.
- **M6. Questions 4 and 6 have no route list.** For 6: a shipped `heroes` and its programs built
  against an older glibc lower R2's `GLIBC_2.34` floor without a static link (R2 names the
  symbols: pthread and dl moved into libc at 2.34, `stat` at 2.33); and a channel setting
  `MACOSX_DEPLOYMENT_TARGET` at its build (R1 measured it works) against a flag of `build`.
  Neither is named; the historian is asked how Zig and Go link statically, nobody how others
  lower a glibc floor.
- **M7. Question 3's publishing engine.** The milestone page keeps as this sitting's question
  *the engine, a service that takes uploads or an index of pointers a request amends*
  (`M-delivered-toolchain.md:66-68`); the shared brief's index routes list neither, nor a route
  with no publishing step at all (an index derived from a forge on the first request, a
  checksum database refusing other bytes later; the historian is asked about Go's, no seat
  costs it as a route).

### Questions the sitting should ask and does not

- **M7b. Whether decision 1 leaves the 2026-11-17 choice standing**: that choice wrote the index
  *in Heroes with Rebel* (`M-package-index.md:38-46`), and the milestone page hands the sitting
  *a reading the sitting confirms or turns* (`M-delivered-toolchain.md:44-47`). The shared brief
  carries Q3's files-or-pointers half only, and no seat's brief asks it.
- **M8. A `file://` index needs `git` today**: the golden pins `error[no_git]` for `heroes add
  json --index file://../idx` with no `git` (row 13), and C5 ran with `git` on its PATH. Route
  (c), *`file://` read by `heroes` itself*, therefore removes no program unless the root rule
  changes; the compiler-engineer's item 3 should be told.
- **M9. What route (d) must keep of today's curl words**: `--connect-timeout 30` and
  `--speed-limit 1 --speed-time 60` (`transport.hero:72-77`) and five redirects to any `https://`
  host. Both seats' briefs name only *a bound on bytes* and a same-host redirect (row 65).
- **M10. Windows**: no measurement ran `heroes add` on the box (C1-windows found System32's
  `curl.exe`, nothing ran the transport with it); whether the CI's Windows leg runs the `fetch`
  goldens was not read here and is a question.
- **M16. design.md lines the plan named for question 7 and the brief dropped**: `:900-901` and
  `:933-937`, both citing M-standalone-compiler, retired into none on 2026-12-08 (plan line
  114). Dropped on purpose or by accident, the brief should say.
- **M17. Answers already measured, not cited where a seat is asked again**: R1 answers the
  compiler-engineer's item 7 (`R1.md:81-89`); C3-windows' second half answers the
  ffi-pragmatist's item 2 for Windows. A seat checking costs less than a seat redoing.
- **M18. The Windows line gains a warning**: C3-windows' `hero_tls.c:2079` *`wcscpy` is
  deprecated*, which the shared brief's C3-windows line drops; route (d) would make the
  compiler's own Windows build warn.

### Seats and their tools

Every task fits its seat's tools: the historian's are reading and web; the compiler-engineer and
the ffi-pragmatist have Bash for builds, Docker and E2's local HTTPS server (Python and OpenSSL,
used by E2); the spec-warden has Bash for `measure` and `--refresh`. Two notes: the spec-warden
is asked for `--refresh` (an API call to `count_tokens`, `compiler/measure/judged.hero:55`) with
*one count each* as its bound, and no line says whether that call is billed; and both Bash seats
are asked to write an HTTP/1.1 client over `hero_tls` (one in Heroes, one in C), which is two
views of one route by design, not a duplicate to remove.

## 4. Repairs owed before the seats launch, most serious first

1. **Row 91**: the blind seat's paid run cites *the plan the author approved … up to 3 USD a
   session*, and the plan names no paid run and no budget. Find where the author approved it,
   or ask (a paid run stays the author's every time), and cite that.
2. **Row 61**: the runtime-search rule is impossible as written (every place under
   `.claude/worktrees/` has the main checkout's `runtime/` above it, and the working directory's
   `runtime/` is searched before the binary's ancestors). Write: set `HEROES_RUNTIME`, or test
   in a container.
3. **M7, M7b**: put the publishing engine (upload service, request-amended pointer index, no
   publishing step) and *does decision 1 leave the index written in Heroes with Rebel
   standing* into Q3, and give them to a seat.
4. **M1 to M6**: add the routes nobody listed: the index through `git` (the milestone page's
   own), a forge's raw per-file endpoints (the plan's own), `wget` (C1's Alpine), roots carried
   by `heroes` over `hero_tls`'s `roots`, plain HTTP for sum-pinned fetches, and a route list for
   question 6 (an older-glibc build, the deployment target set at a channel's build).
5. **Row 65 and M9**: say that today's curl follows up to five redirects to any `https://` host,
   that *same host* is a proposal and not C4's finding (C4 also shows a relative `Location`),
   and that route (d) owes today's two timeouts.
6. **M8**: say that a `file://` index needs `git` today (the golden), and that C5 ran with `git`.
7. **Row 100 and § 2**: run task 2's Dockerfile once for A and B (clang, `curl`,
   `ca-certificates` on `debian:trixie-slim`, a local HTTPS index with its CA installed), and
   write the key's scoring of *`curl` with recommends* and of *`heroes fetch`* in task 1.
8. **Row 25**: `grep -rln hero_tls docs/panel/` names 19 files of panels 251, 253, 254, 260 and
   266, not five of three.
9. **Rows 23 and 73**: panel 242's line 247 is a prediction; cite lines 89-90 and
   `242-reports/ffi-pragmatist.md:197`, two verbs measured.
10. **§ 2, the variant lines**: wrap each as the paragraph is wrapped, or say why not; and make
    B and C say what the tool does (B: no `curl` for a `git` source, `git` for a `file://` one;
    C: what a `git` source needs under route (d)).
11. **Row 66**: `.netrc` is not passed to curl today; put it as a question.
12. **M18**: add C3-windows' warning to the shared brief.
13. Minor: row 62 (the protocol's lines are 1-24), row 6 (the decisions at 8-17), row 67 (the
    `.case` entries are folders), row 53 (`libexec/` by code reading), M16 (design.md `:900-901`,
    `:933-937`), M17 (cite R1 and C3-windows where a seat is asked again), row 84 (the
    historian's parentheticals as questions).
