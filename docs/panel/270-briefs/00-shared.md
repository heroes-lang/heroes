# Panel 270: shared brief (TOOLCHAIN, 2026-12-09, first written before 22:50, rewritten by 23:12:44 after the critic's first pass, `docs/panel/270-reports/critic-briefs.md`, whose seven failed facts the first version carried)

*Corrected 2026-12-09 at 23:58 by the coordinator, from the file's modification time (`ls -lT`, saved 23:12:44): this heading said `first written 22:50-23:00, rewritten 23:20-23:40`, a window written before it had come; panel 270's synthesis records it.*

Every seat reads this first, then its own brief. The sitting's tree is
`52c9b9a06` (branch `toolchain-open`,
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/toolchain-open`),
frozen until the synthesis: `main` stands there too, and round 271 (ISSUES's
round of defect repairs, gated tonight) is not in it. Every number below
carries the command that produced it or names the file under
`docs/panel/270-briefs/measurements/` where the command and its output stand,
each run on 2026-12-09 by this session or an agent it briefed
(`measurements/BRIEF.md` is those agents' rules). A fact not run says so.
Paths are from the repository's root unless they say otherwise.

## The sitting

**M-delivered-toolchain's opening sitting, task 3199**
(`docs/roadmap/milestones/M-delivered-toolchain.md`, read whole; ROADMAP row
80). The author convened it on 2026-12-09, answering *yes, now* to the
question of whether to sit in parallel with M-homed-issues' close; it is the
milestone's one ask (CLAUDE.md § 4), so later sittings of this milestone
convene without asking. Full panel: it can touch design.md §1.11, the command
surface and the catalogue, which spec § 1 states.

What was decided before it opened, the author's, 2026-12-08 (the milestone
page, lines 8-17): **Rebel never enters the compiler, the package manager
included** (feature 2315 refused, `.claude/rules/rebel.md`); **no second
binary**, `heroes add` and `heroes fetch` stay verbs (CLAUDE.md § 10); **the
C toolchain stays the machine's**. These are not reopened.

## The seven questions, each a question and not a premise

1. **`curl`**: the author's question of 2026-12-08, meant as *I would still
   evaluate doing without git and curl, above all curl*.
2. **`git`**: for a git source, and for whoever consumes one.
3. **The index's engine and publishing**: files a site serves (the author's
   choice of 2026-11-17), an index of pointers (the author's variant of
   2026-11-23), or both; who holds a name, what a withdrawn version does, and
   what refuses a version re-published with other bytes. Decided before the
   transport, since it determines what the transport must read. **And
   whether decision 1 leaves the 2026-11-17 choice standing**: that choice
   also wrote the index *in Heroes with Rebel*
   (`docs/roadmap/milestones/M-package-index.md`, lines 38-46), and the
   milestone page hands the sitting *a reading the sitting confirms or turns*
   (`M-delivered-toolchain.md`, lines 44-47): a program that serves an index
   is not the compiler. The engine's alternatives the milestone page keeps
   (lines 66-68): *a service that takes uploads or an index of pointers a
   request amends*.
4. **The channels**: which, in what order, each tried how in private
   (Homebrew tap, winget or scoop, Nix flake, Docker image, an agent's plugin:
   tasks 810 and 2084); the archive's weight.
5. **The oldest `heroes` a package builds with**: whether a package names it,
   against `compiler/module/catalogue.hero:8-13` (a catalogue refuses *a
   language version*) and CLAUDE.md § 2 (no declared version before `1.0.0`).
6. **`-O`, and what a built program needs where it runs**: `build`'s default
   level (issue 1080), the macOS floor, the glibc floor, static and musl
   (task 3158).
7. **The texts the rulings move**: design.md §1.11 (line 484) and its table
   row `HTTP | libcurl | http` (line 578); design.md lines 603-612 (*the one
   exception that decision foresees is the package manager, written with
   Rebel*, withdrawn 2026-12-08) and line 985-987; `.claude/rules/cli-surface.md`
   lines 97-98 (*the package manager's verbs, written with Rebel*);
   `.claude/rules/records.md` § Milestone identifiers (its one three-word
   exception, `M-rebel-packages-manager`, retired into this row);
   `site/src/html/docs/packages.html` and `site/src/html/it/docs/packages.html`
   (the page that says *a package is read from an index*); the comment of
   `tests/harness/suite_fetch.hero`; and design.md lines 900-901 and 933-937,
   which cite M-standalone-compiler, retired into none on 2026-12-08 (the
   milestone page's decision 3), so they may owe a word under any ruling.
   Read each with `sed -n`; the line numbers are this brief's reading at
   `52c9b9a06`.

## What the tree does today

- **Transport.** `compiler/fetch/transport.hero` (415 lines, `wc -l`) runs
  `curl` and `git` as programs. One `curl` process per file read
  (`process.run(program: tools.curl, ...)` at line 87), an index on
  `file://` included. A missing `curl` is `error[no_curl]` at exit 2 (line
  91; `measurements/C5.md`; pinned by
  `tests/golden/fetch/add-and-fetch-with-no-curl-or-git.case`); exit 2 is the
  contract's *the tool could not run* (`.claude/rules/cli-surface.md` § the
  contract of every invocation). What `curl` is told today (lines 64-82):
  `-q -fsS --globoff --proto =https,file --proto-redir =https --location
  --max-redirs 5 --connect-timeout 30 --speed-limit 1 --speed-time 60
  --max-filesize <cap>`: up to five redirects to **any** `https://` host, a
  30-second connect bound and a stall bound; no `--netrc` word (whether
  `curl` reads `.netrc` unasked is a question, unread). **A relative
  `file://` source needs `git` today**: the same golden case pins
  `error[no_git]: `file://../idx` cannot be read: git could not be started on
  this machine, so the program's repository is not known, and a `file://`
  source is read only inside it` (its `expected`, line 10). C5 ran with `git`
  on its PATH and an absolute `file://`.
- **Git.** `compiler/fetch/git_source.hero` (423 lines): `ls-tree` at line
  103 and one `git cat-file blob` per file at line 108.
- **The index.** `compiler/fetch/index_source.hero` (509 lines): the
  protocol is `<index>/<name>/versions`, `<name>/<version>/list` (lines
  `<sha256hex>  <path>`, sorted) and `<name>/<version>/files/<path>`; the sum
  is `sha256-` and the SHA-256 of the list's text. `HEROES_INDEX` is
  `"https://index.heroes-lang.org"` (lines 49-50), which a catalogue with no
  `index` line reads; `host index.heroes-lang.org` answers `NXDOMAIN` (run
  22:55).
- **The runtime's TLS.** `runtime/platform/hero_tls.c` (6,008 lines, `wc
  -l`): SChannel, Network.framework, and OpenSSL 3 or 4 through `dlopen`
  (`ssl_names` at line 2798 lists `libssl.so.3` and `libssl.so.4`). It entered
  at `89a33de42` on 2026-11-17 (`git log --diff-filter=A --format='%h %ad'
  --date=short -- runtime/platform/hero_tls.c`), after panel 235 and panel 242.
  The compiler does not link the platform layer: `runtime/runtime.c` lists
  `platform/` under `#if 0` from line 471.
- **Panel 242's R5** (`docs/panel/242-the-compiler-may-depend-on-a-package-...md`,
  line 169): *`git` and `curl` stay programs*; libcurl refused for the
  compiler, without a header of its own by the ffi-pragmatist's veto, with
  one by its cost (*the seed's line, a library every verb loads, the Windows
  leg, row 83's nothing else installed*). Measured by its ffi-pragmatist on
  two verbs, `--version` and `check /dev/null`
  (`docs/panel/242-reports/ffi-pragmatist.md:197`; the synthesis, lines
  89-90): a `heroes` linked with `-lcurl` exits 127 on a Linux without
  libcurl; *every verb* is that seat's prediction (the synthesis, line 247),
  not a measurement. `grep -ln hero_tls docs/panel/*.md` names **no sitting's
  synthesis**; `grep -rln hero_tls docs/panel/` names 19 files of panels 251,
  253, 254, 260 and 266 (the critic's count, `docs/panel/270-*` left out),
  briefs, reports and evidence. Whether any of them weighed `hero_tls` for the
  package manager's transport is a question, unread whole.
- **`heroes doctor`** asks `git` and `curl` since defect 3164's repair
  (`30b1e6595`, 2026-12-08); on this Mac it reads `ok git git version
  2.56.1` and `ok curl curl 8.7.1 ...` (`./heroes doctor`).
- **Levels.** `compiler/cli/verbs.hero`: `run_build` defaults to `-O0` (line
  42), `run_run` to `-O2` (line 73), `run_test` to `-O0` (line 148);
  `--release` refused (`.claude/rules/cli-surface.md`).
- **The runtime's place.** `compiler/cli/runtime_places.hero` (the comment at
  lines 165-169): three places in order, `$HEROES_RUNTIME`, then `runtime/`
  under the **working directory**, then `runtime/` under each ancestor of the
  real executable, nearest first (`ancestors`, line 85; defect 277).
- **The spec on packages.** Spec § 1, lines 27-59 (`sed -n 27,59p
  spec/heroes-spec.md`): a bracketed `use`, the catalogue `heroes.toml`, an
  entry by source, exact version and `sum` or by local `path`, `heroes add`,
  the `packages` line. **It names no index address, no `curl`, no `git`
  program and no compiler version.** Tokens: real **14,553** (claude-opus-5,
  2026-12-08), vendored maximum 11,066, headroom 1,831 against 16,384 with the
  FFI floor's 60 (`./heroes measure spec/heroes-spec.md`, run 22:50).

## What was measured on 2026-12-09

Each line: the fact, then its file. Unrun is said.

**curl**
- C1: with clang installed, **Debian trixie-slim, Ubuntu 24.04 (with and
  without recommends) and Alpine have no `curl`**; Fedora 45 has it; **no
  Linux image has `git`** after installing clang; `libssl.so.3` is on Debian,
  Ubuntu and Alpine, Fedora 45 has only `libssl.so.4`; **no CA bundle** on
  Debian and Ubuntu installed `--no-install-recommends`. `C1.md`.
- C1-windows: `C:\Windows\System32\curl.exe` is curl 8.16.0 on Schannel, a
  Windows component, on the box (Windows Server 2025, build 26100); **no
  `git` on the OS**. A clean Windows 10/11 client: INFERENCE, unrun.
  `C1-windows.md`.
- C2: `heroes add rebel` of Rebel 0.1.0 (2,139 files, 51,881,604 bytes)
  starts **2,141 `curl` processes**, by `file://` and by `https://localhost`
  alike; one face, `rebel/strings`, **34**; `heroes build` starts none. The
  timings (per file, one connection reused, `--parallel`) are **unrun**, owed
  on a still machine. `C2.md`.
- C3: the seed's one line **compiles and links with the TLS members
  (`hero_tls`, `hero_net`, `hero_stream`, `hero_time`, and `hero_stream_net` on
  Linux) at the first try, no flag added**, on macOS and Linux arm64: +146,032
  bytes (+0.69%) on macOS, +218,616 (+0.99%) on Linux, +8.5 MB of `bss`;
  three frameworks on macOS (CoreFoundation, Network, Security); on Linux no
  new `NEEDED` and no newer `GLIBC_`. A 30-line probe over
  `hero_tls_connect` reads `HTTP/1.1 200 OK` on the Mac, Linux arm64, Debian
  slim with `ca-certificates` and Fedora 45 (OpenSSL 4); **bare Debian slim
  and Ubuntu fail `HERO_TLS_CERT_UNTRUSTED`** (no CA bundle), and with libssl
  removed `HERO_TLS_UNSUPPORTED`; neither crashes. Build time unmeasured.
  `C3.md`.
- C3-windows: the probe reads `HTTP/1.1 200 OK` over Schannel on the box; the
  compiler's Windows line takes the five files, +136,192 bytes (0.41%), five
  System32 DLLs more (Secur32, CRYPT32, ncrypt, WS2_32, IPHLPAPI), and one
  warning more, `wcscpy` deprecated at `hero_tls.c:2079`. **Nobody ran
  `heroes add` on the box**; whether the CI's Windows leg runs the `fetch`
  goldens is a question, unread. `C3-windows.md`.
- C4: the site's host answers `http://` with a `301` to `https://` and serves
  no content in plain HTTP; a missing file is a real `404`; an HTML page's
  address is a folder. `C4.md`.
- C5: no `curl` on the PATH: `error[no_curl]`, exit 2, nothing written, on a
  `file://` index too. `C5.md`.
- C6: on `debian:trixie-slim`, `apt-get install --no-install-recommends curl`
  gives a `curl` with **no CA bundle**: `https://heroes-lang.org/` fails, curl's
  exit 77; `ca-certificates` is a separate install. **With its recommends**
  (`apt-get install -y curl`), `ca-certificates` comes with it and the same
  request reads `200`. `C6.md`.
- C1 also found, on Alpine with clang: no `curl`, but BusyBox's `wget` with
  `ssl_client` reads `https://heroes-lang.org/` at exit 0 (`C1.md`, lines
  95-97).
- **Defect 3217** (filed 2026-12-09, `blocking`): `hero_tls.c`'s message for
  every unsupported OpenSSL says *this machine has no OpenSSL 3: libssl.so.3
  could not be opened* (line 3720), whatever the cause. To be repaired after
  round 271 merges; `gh issue view 3217`.

**git**
- G1: a git entry of N files costs **7 + N** git processes (12 at N = 5, 47
  at N = 40), N of them `cat-file blob`; **one `cat-file --batch` gives
  byte-identical blobs** (5 of 5, 40 of 40) under `core.autocrlf=true` and `*
  text eol=crlf`. Git for Windows unrun. `G1.md`.
- G2: a pointer to Rebel inside this monorepo: a sparse, blobless, depth-1
  clone narrowed to the folder is 20 MB of `.git` and 55 MB of checkout; the
  plain depth-1 fetch `heroes` makes is 165 MB of `.git` and 27,489 files;
  **no catalogue key narrows a git entry to a folder**
  (`compiler/module/catalogue.hero:250-269`). `G2.md`.

**The index**
- E1: Cloudflare Pages holds **20,000 files a site** on the Free plan, 100,000
  on paid ones, 25 MiB a file; R2 states no egress charge. **Read by a
  reading agent, quotes as returned; the historian re-reads them today.**
  INFERENCE: about nine Rebel versions fit the Free plan. `E1.md`.
- E2: Rebel 0.1.0 laid out as a static index: `heroes add rebel` **exits 0
  from `file://` and from `https://localhost:8443`, the same sum, equal to
  `shasum`'s**, and the program builds and runs. **Rebel 0.1.0's files differ
  between `v0.7.0` and `52c9b9a06`** (35 files: 6 added, 1 deleted, 25
  modified, 3 renamed; another sum), so an index publishing `0.1.0` must say
  which commit's files it holds. `E2.md`.

**Running a built program**
- O2: an abort's message is byte-identical at `-O0` and `-O2`; **a built
  binary run directly prints its callers as raw addresses**, under `heroes
  run` as `file:line`. `O2.md`.
- O3: `heroes build -O2` after `heroes run` **compiles nothing again** (the
  key holds the level, never the verb) and links once more. `O3.md`.
- O1 (build CPU, size and run time at both levels): **unrun**, owed on a still
  machine.
- R1: every binary carries **`minos 27.2`**, the build machine's macOS;
  `heroes build` has no flag for it, but `MACOSX_DEPLOYMENT_TARGET` reaches
  clang through the environment and works (13.0 gives `minos 13.0`), held by
  no test. `R1.md`.
- R2: built on Debian 13, every binary needs **GLIBC_2.34**: it fails to start
  on glibc 2.31 and runs on 2.35. `R2.md`.
- R3-windows: a plain program imports `ADVAPI32` and `KERNEL32` only (static
  CRT); a platform member adds its own System32 DLLs. `R3-windows.md`.
- R4: **no static binary today**: glibc `-static` fails to link
  (`runtime/parts/siglookup.c:194`), `-static-pie` aborts at start; **on musl
  the runtime does not compile** (8 errors, `sigjump.c` and `siglookup.c`),
  task 3158 as filed. `R4.md`.

**Channels**
- K1: a Homebrew-shaped `bin/` symlink works (the executable's real path is
  resolved); **`share/heroes/runtime` is never looked in** (run; `libexec/`
  read in the code, not run);
  and on this Mac a binary inside the repository silently took the main
  checkout's `runtime/`, the walk going to `/`. `K1.md`.
- K2: `seed/` and `runtime/` are **9.76 MB** gzipped (5.9% of the tag's 165.07
  MB) and make a working compiler; with `compiler/` 12.93 MB. `K2.md`.
- K3 (winget, scoop, Nix, a Claude Code plugin's format): **unrun**, the
  historian's.

**The oldest `heroes`**
- V1: the compiler of `v0.7.0` checks three of today's Rebel examples clean;
  `v0.7.0`'s seed is HEAD's. `V1.md`.
- V1b: the compiler of `v0.6.0` (2026-11-03) refuses each at its first `use
  <rebel>/...` with `error[expected_module_name]`, a hint pointing at a local
  file, and **nothing naming the compiler's age**. The bracketed `use` entered
  on 2026-11-08 (`301ce606c`), so this is a pre-package compiler meeting a
  package. `V1b.md`.

## The routes, and the question that makes one nobody listed exist

Each list is the coordinator's vocabulary (CLAUDE.md § RUN IT): a seat that
finds a route not here names it, and says what would have to be true for it.

- **curl**: (a) as today; (b) `curl` kept, many files to one process
  (`--parallel`, a `-K` list), one connection reused; (c) `file://` read by
  `heroes` itself; (d) HTTPS in the compiler over `hero_tls`, an HTTP/1.1
  client the compiler holds (in Heroes, in C, or both); (e) each platform's own
  HTTP stack (WinHTTP, `NSURLSession`/CFNetwork, libcurl through `dlopen` on
  Linux); (f) a helper built on demand, against CLAUDE.md § 10's one binary;
  (g) the status quo, `heroes doctor` and the message naming how to install
  `curl` per platform; (h) the index read through `git`, which removes `curl`
  and keeps `git` (the milestone page's own list, lines 38-40); (i) `wget`
  where `curl` is absent (Alpine, C1); (j) route (d) with roots `heroes`
  carries, through `hero_tls_connect`'s roots parameter (`runtime/hero_tls.h`,
  lines 197-206: *the only authorities trusted where `roots_count` is not
  0*), which would remove `ca-certificates` from C1's, C3's and C6's images,
  at the price of roots a release must refresh; (k) plain HTTP where the
  sum is already pinned (`heroes fetch` of an entry checks every file against
  the list and the list against the catalogue's `sum`,
  `compiler/fetch/index_source.hero`, lines 21-24), TLS needed only for
  `add`'s `versions` and `list`; C4 says this host answers every `http://`
  with a `301`. **What any route replacing `curl` must keep or answer for**:
  today's five redirects to any `https://` host, the 30-second connect bound
  and the stall bound, and `curl`'s proxy variables (`HTTPS_PROXY`).
- **git**: (a) as today, 7 + N; (b) one `cat-file --batch`, 8; (c) *pointers
  in, files out*: the index's generator reads git and a consumer reads files
  over HTTPS, so a consumer needs no `git`; (d) a forge's archive endpoint
  over HTTPS, which asks for an unpacker; (e) a minimal git client (smart
  HTTP, packfiles, zlib) in the compiler; (f) a forge's raw per-file
  endpoints at a commit, with its tree listing (an API, rate limited), read
  by the same per-file client as the index, no `git` and no unpacker.
- **The index**: (a) files a static host serves; (b) pointers to a forge's
  commit; (c) both; plus who holds a name, a withdrawn version, a
  re-publication with other bytes refused by a program that runs. **The
  engine that publishes**: (d) a service that takes uploads; (e) an index of
  pointers a request amends; (f) no publishing step, an index derived from a
  forge on the first request and a checksum record refusing other bytes after
  it. The author's choice of 2026-11-17 refused *a static index alone with
  publishing left to git and a request by hand*
  (`docs/roadmap/milestones/M-package-index.md`, line 46).
- **The oldest `heroes`**: (a) nothing, as today; (b) a catalogue field;
  (c) the index answers (a version records the oldest release that checks
  it, computed by the index's generator, and `heroes add` takes the newest
  this compiler can build) with no field in the catalogue; (d) a better
  message for a form this compiler does not know, inside a package's file;
  (e) a mix.
- **The channels**: (a) each channel builds from the seed with the one clang
  line (the milestone page's wording); (b) a channel ships a binary built by
  the project's CI; (c) both, by channel. The archive: the whole tag, or
  `seed/` and `runtime/` alone (K2). Each tried in private how (a tap in a
  local folder, a manifest installed from a file, a flake by path, an image
  built locally).
- **`-O` and the floors**: `build`'s default (a) `-O0` as today, (b) `-O2`,
  (c) by verb as today with `run` at `-O2`; the macOS floor (a) the build
  machine's, as today (R1), (b) a channel sets `MACOSX_DEPLOYMENT_TARGET` at
  its build, (c) a flag of `build`; the glibc floor (a) the build image's, as
  today (R2), (b) a shipped `heroes` built in an older image, which lowers
  `GLIBC_2.34` with no static link, (c) static on musl after task 3158.

## Rules for every seat

- Build only in your own copy, `.claude/worktrees/p270-<seat>/`, a detached
  worktree of `52c9b9a06` the coordinator makes, your compiler built there
  from the seed, `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`,
  and stage 2 where you need it, `./heroes build compiler/main.hero -o
  heroes-next`. Never another seat's folder, never the main checkout's
  `./heroes`.
- **Beware the runtime search** (K1): a binary takes `runtime/` under the
  working directory before any ancestor of itself, and every folder under
  `.claude/worktrees/` has the main checkout's `runtime/` above it. So a test
  of an installed layout on this Mac runs in a container or under
  `HEROES_RUNTIME`; nothing under `.claude/worktrees/p270-<seat>/` stands
  outside every checkout.
- Write your report as you go, `docs/panel/270-reports/<seat>.md` in the
  sitting's tree, and nothing else there.
- No file outside the repository's root; no paid run but what your brief
  names; **never print a credential** (`gh auth status`, never `gh auth
  token`); no GitHub write; stop a process by its PID only.
- **Nothing is timed while another session's gate runs**: read `uptime`
  first; a number taken at a load above 4 is written down with the load, and
  `real` far above `user` plus `sys` is discarded.
- Containers: the images `heroes-linux-arm64:latest`, `heroes-linux:latest`
  and `heroes-linux-gtk:arm64` exist here (`docker images`, 22:55); pulling another is allowed (the author,
  2026-12-03); one container of yours at a time, removed when done. The
  Windows box is the coordinator's to start; ask in your report.
- End your report with a verdict per question your seat judges (adopt / adopt
  with conditions / refuse; a veto only where your seat has one), your
  conditions, and one falsifiable prediction with the milestone at which it
  becomes checkable.
