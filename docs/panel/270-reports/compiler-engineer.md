# Panel 270, compiler-engineer's report (written as it went, 2026-12-09, from `uptime` 23:14)

Status: DONE (`date` 23:54:09)

**Every window below is bounded by a clock a command printed** (`uptime` in a
command's output, or `date`), corrected in place at `date` 23:43:46 on the
coordinator's reading: sections 5 to 9 and a correction had carried ends
written before the clock reached them.

Seat: the ceiling (design.md §1.1, §1.7, Part 5) and soundness (the veto: a
route that can place bytes other than those the sum names, or that makes a
verb's outcome depend on a program the compiler does not know is there).
Questions judged: 1, 2, 3 (what the transport must read), 5, 6.

My copy: `.claude/worktrees/p270-compiler-engineer/`, detached at `52c9b9a06`.
Every number below carries its command; an inference says so.

## 0. Status log

- `uptime` 23:14, load `2.10 2.94 5.97`; briefs and measurements C2, C3, C4, C5, E2,
  G1, G2, R1, O3, V1b, BRIEF read.
- 23:15 seed compiler built in my copy: `clang -I runtime seed/heroes.c
  runtime/runtime.c -o heroes`, `real 13.14 user 12.65 sys 0.30` (load 2.32),
  `--version` `sources 6a6f271f7d98b0d9`.
- 23:18 stage 2 cold, `./heroes build compiler/main.hero -o heroes-next`,
  `real 172.31 user 127.50 sys 31.95` (load 2.6 to 3.0; a fresh worktree's
  cold `build/`), `sources 1b82ab8234c78c79`; `heroes-next` 28,989,704
  bytes, `otool -L` `libSystem.B.dylib` alone. Seed `seed/heroes.c`
  43,183,529 bytes, 394,359 lines.
- before `uptime` 23:23, a slip, corrected: my first logs went to the session's scratchpad
  under `/private/tmp`, outside the repository's root (CLAUDE.md § Hard
  stops). Moved to `.claude/worktrees/p270-compiler-engineer-scratch/` and
  the originals removed; two files there that were not mine left untouched.
  Then moved again into my copy's ignored `build/p270-scratch/`, on the
  coordinator's reminder.
- `date` 23:46:47: two citations of section 1 corrected in place, both
  written from memory and wrong: the `layer` rule is spec § 13 (FFI), not
  § 4, and the PNG test stands at `index_source.hero:302-303` and `320`.
  And a process stopped by name: the first server, by `pkill -f` on its
  unique path, where the brief asks a PID; every later stop by PID.
- `date` 23:52:36: section 5's binary size corrected in place, 30,341,624
  to **30,341,688** bytes (`ls -l`): the first figure was the build before
  the `filled` repair; the binary every run of section 5 used was rebuilt
  at 23:34:48 (`ls -l -T`).

## 1. The code read, counted (`wc -l`, my copy at `52c9b9a06`)

| file | lines | what it holds for this sitting |
|---|---|---|
| `compiler/fetch/transport.hero` | 415 | `got` (52-111): one `curl` process per file, the words at 60-86; `no_curl` at 90-93; `local_said` (117-124) asks a `file://` file's kind BEFORE curl, so a missing file, a folder and a link are refused by the compiler and never by curl |
| `compiler/fetch/git_source.hero` | 423 | `ls-tree` at 103, one `cat-file blob` per file at 105-108 |
| `compiler/fetch/index_source.hero` | 509 | protocol at 1-24; `HEROES_INDEX` 49-50; `versions` 66-116; `written` 228-275, the listing held to `sum` at 263-269 before any file |
| `compiler/fetch/index_files.hero` | 112 | `written` 35-58, `landed` 62-75: each file `transport.got` then `hero_file_sha256` against its line |
| `compiler/fetch/*.hero` (35 modules) | 8,554 | the package manager's verbs whole |
| `runtime/runtime.c` | 591 | `#if 0` from 471 to 591: the platform list, never compiled into the compiler |
| `runtime/platform/hero_tls.c` | 6,008 | |
| `runtime/platform/hero_net.c` | 5,620 | |
| `runtime/platform/hero_stream.c` | 2,040 | |
| `runtime/platform/hero_stream_net.c` | 197 | |
| `runtime/platform/hero_time.c` | 249 | |
| `runtime/hero_tls.h`, `hero_stream.h`, `hero_net.h`, `hero_stream_net.h`, `hero_time.h` | 405, 531, 800, 120, 80 | |
| `rebel/library/0.1.0/files/http.hero` + `http/**` | 14,997 | Rebel's HTTP client and server, for scale only: the compiler takes nothing of it (`.claude/rules/rebel.md`) |

`compiler/cli/verbs.hero`: `run_build` `-O0` (line 42), `run_run` `-O2`
(73), `run_test` `-O0` (148). `compiler/module/catalogue.hero:1-13` refuses
*a language version* among the keys; `:250-269` the seven keys an entry has.

**What a module of `compiler/` binds to reach TLS.** Spec § 13 (FFI), line 411: a
group whose header is the layer's says `layer`, and *a build links the layer
only where a module it compiles holds a group saying `layer`*. So a fetch
module writes `extern "hero_tls.h" layer` and `extern "hero_stream.h" layer`,
as Rebel's floors do (`rebel/library/0.1.0/files/tls/hero_tls.hero:22`,
`io/hero_stream.hero:19`; shapes read, no code taken), and stage 2 links the
members by the build's own route (`compiler/cli/layer.hero:148-153`). The
seed's line does not: it names `runtime/runtime.c` alone.

**The layer gives the compiler byte-level files too**: `hero_stream_open`
(`runtime/hero_stream.h:170`) writes `[u8]`, where the compiler's own
`hero_file_write` takes a `str`, which must be UTF-8 (spec, `validated_bytes`).
A package's file is any bytes (the index's own test publishes a PNG,
`index_source.hero:302-303` and `320`), so an in-process reader needs the layer's
stream to write what it read, or a new byte-writing function in
`hero_compiler.h`.

## 2. What `curl` does today that a replacement must answer for (run between `uptime` 23:25 and 23:26)

My own server (`build/p270-scratch/scripts/serve.py` in my copy: HTTP/1.1
keep-alive over TLS on `127.0.0.1:8471`, a self-signed certificate for
`localhost` and `127.0.0.1`, one log line per connection, per request and per
`Authorization` header), serving Rebel 0.1.0 laid out as E2 laid it out; its
`versions` reads `0.1.0 sha256-0808effc...1f38`, E2's sum.

- **`.netrc`: settled, curl does not read it unasked.** A fake `HOME` whose
  `.netrc` names `127.0.0.1` and `localhost`, and `/usr/bin/curl` (8.7.1,
  SecureTransport) with `transport.hero`'s exact words: the server logged
  `Authorization` **None**; the same words plus `--netrc-optional` sent Basic
  credentials (the fake file's). So no credential reaches an index today, and
  a replacement that sends none loses nothing here.
- **Proxies: curl honours the environment's, unasked.** The same words with
  `HTTPS_PROXY=http://127.0.0.1:9`, `https_proxy=...` and `ALL_PROXY=...`
  each failed `curl: (7) Failed to connect to 127.0.0.1 port 9`: curl went to
  the proxy. So today `heroes add` works behind a proxy the environment names,
  with no word of Heroes saying so; a replacement that ignores the variables
  fails there, which is a loss to name, not an inference.

## 3. The index's lines are read strictly, so their shape is decided once (run between `uptime` 23:27 and 23:28)

`index_source.versions` (lines 97-102) refuses any `versions` line that is
not exactly `<version> <sum>` (`sums.sum_shape` asks a length of 71,
`compiler/module/sums.hero:14-15`). Run with today's compiler (`heroes-next`,
baseline stage 2) on an index whose one line carries a third field:

```
$ heroes add rebel --index file://../idx3 -C app-v3
error[index_refused]: line 1 of the index's `rebel/versions` is not `<version> <sum>`: `0.1.0 sha256-0808effc...1f38 0.8.0`
exit 1
```

So **a mark added to `versions` later (a withdrawn version, the oldest
`heroes` that checks a version) breaks `heroes add` for every compiler
already shipped with this reader**, `v0.7.0` among them. The listing is read
as strictly (`fetch/listing_read.hero:33-79`, E2). Whatever the sitting rules
for question 3 and question 5, the line's shape is decided before the next
release, or the reader is taught now to pass over what it does not know.

What `index_source.hero` would change, by case:

- **an index of pointers**: the consumer's reading does not change if the
  generator turns pointers into files (route (c) of question 2, *pointers
  in, files out*); a consumer reading pointers itself needs a git client or
  an archive, which is question 2's cost, not the index's.
- **a withdrawn version**: `fetch` of an entry already written never reads
  `versions` (C2: `face-b`, `versions 0`, `list 1`), so a version taken off
  `versions` with its files kept stays fetchable for every catalogue that
  names it (Cargo's yank), and `add` stops offering it. Nothing in
  `index_source.hero` changes for that. A version whose files are deleted is
  `absent`, told by `unserved` (lines 139-162).
- **a version re-published with other bytes**: refused today only where a
  catalogue already holds the sum: `written` compares the listing's hash with
  the entry's `sum` before any file (263-269), then each file with its line
  (`index_files.hero:62-75`), then the staged tree (`staging.hero:139-145`).
  A first `heroes add` takes whatever sum `versions` serves (lines 66-116):
  no reading of the compiler refuses a re-publication for a program that has
  not added the package yet. That refusal is the engine's (the index's (d) to
  (f)) or a checksum record's, never `heroes`'s.

## 4. Question 5 from the compiler's side (read between `uptime` 23:26 and 23:28)

- **The compiler knows a module is a placed package's** with no new input:
  a module's identity is `<entry>/<path>` for a package's file
  (`compiler/module/placed.hero:18-47`, `is_package`, `entry_of`,
  `inside_of`), and the catalogue entry gives its version. So route (d), *a
  refusal inside a placed package's file says this package may need a newer
  `heroes`*, is a note added where a module's parse diagnostics are
  gathered, keyed on `is_package`, naming the entry, its version and
  `VERSION` (`compiler/main.hero`). INFERENCE, unbuilt: 20 to 40 lines and
  one golden; it changes no form and no catalogue key.
- **A catalogue field (b) is a declared version in CLAUDE.md § 2's sense**:
  it names the release of the language a package was written for, and
  `compiler/module/catalogue.hero:8-13` refuses *a language version* among
  the keys by name. And V1b measured why it would not help where it is
  needed: the old compiler is the one that meets the new form, and it reads
  no field it does not know.
- **Route (c), the index answering**, needs the third field this section's
  run shows today's reader refuses: it costs `index_source.hero` a field read
  and `add` a choice among versions (`fetch/versions.hero` already orders
  them), and it must be decided before the next release, or never.

## 5. Route (d) built: HTTPS in the compiler over `hero_tls` (written between `uptime` 23:18 and 23:33)

**What was written, in my copy** (uncommitted, nothing left the copy):

| file | lines (`wc -l`) | code lines (no comment, blank or test) | what |
|---|---|---|---|
| `compiler/fetch/tls_conn.hero` (new) | 240 | 169 | `extern "hero_tls.h" layer` and `extern "hero_stream.h" layer`; a connection with a read buffer; the 30 s connect bound (`hero_tls_connect`'s `ms`) and the 60 s stall bound (`hero_tls_set_deadline` before every read); a byte-exact file sink; the `file://` copy (route (c)) |
| `compiler/fetch/https_get.hero` (new) | 250 | 154 | the request, redirects (five, `https://` or a same-host path alone, `http:`, `//host` and `file:` refused), `404`/`410` as `absent`, one session's connection reused and dialled again where the server closed a kept one |
| `compiler/fetch/http_framing.hero` (new) | 289 | 204 | status line, fields, `Content-Length`, chunked with extensions and trailers, close-delimited; a length beside `chunked` refused (RFC 9112); every line, head and body bounded |
| `compiler/fetch/transport.hero` | 415 to 387 | | `got` now reads in-process: `file://` copied, `https://` through the session; curl's words and `no_curl` gone |
| `compiler/fetch/index_files.hero` | 112 to 132 | | one session for every file of a version |
| **in `runtime/`** | **0** | | `hero_tls.c` and its four members are used as they stand |

`git diff --stat` on the two changed files: `53 insertions(+), 61
deletions(-)`. The checker took the whole compiler at the fourth try, each
refusal telling its own repair (`build/p270-scratch/check1.log` to
`check4.log` in my copy): an unused parameter, a field never written, an
unlabelled call of two `str`s, an `@` on a `consumes` argument.

**What stays a program**: `git`, for `transport.root_of` (the program's
repository, which a relative `file://` needs) and for git entries.
`Tools.curl` is now read by nothing but a `_ = tools.curl` kept so the
callers' shape did not move in the prototype; the real change removes the
field and its 4 signatures (INFERENCE from `grep`, unbuilt).

**What it costs the compiler binary, stage 2 at its default `-O0`**:
`heroes-tls` 30,341,688 bytes against `heroes-next` 28,989,704 (+1,351,984,
the three modules and the four layer members, with their `-g`); `otool -L`
adds `CoreFoundation`, `Network` and `Security` to `libSystem` (the members'
own `.linker_option`s, as C3 found for the seed's line). Build time not a
measurement: `real 286.24 user 205.86 sys 55.46` at load 9 to 14, cold.

**Two defects of my own, found by running it, both repaired**: a test
certificate with no `serverAuth` usage, which Apple's trust evaluation
refuses (*not permitted for this usage*, kind 34) and curl's SecureTransport
build let pass: so the prototype is stricter than today's route on macOS,
and my fixture now has a small authority and a leaf; and a push through a
field, `c.pending @ c.pending.push(b)`, which copies the whole buffer at
every byte (spec § 10): the first run made 180 requests on one connection in
130 s at 98% CPU and was stopped by its PID.

## 6. Question 2, `git`, from the compiler's side (read and written between `uptime` 23:30 and 23:34)

- **Route (b), one `cat-file --batch`**: the runtime already takes a
  program's standard input from a file (`hero_run_go(program, in_path, ...)`,
  `runtime/hero_os.h:434`), which `process.run_given` passes empty
  (`compiler/cli/process.hero:149-155`). So (b) is: a `run_fed` beside
  `run_given` that names the input (about 10 lines), the object names written
  one a line, one `git cat-file --batch` into one file, and that file split
  by its `<oid> blob <size>\n` headers into the staging tree. The split reads
  bytes, so it needs a byte reader: the layer's stream, which route (d)'s
  `tls_conn.hero` already binds, or a C function in `hero_compiler.h`.
  INFERENCE, unbuilt: 70 to 110 lines in `git_source.hero` and
  `process.hero`, no new program, 7 + N processes become 8. G1 measured the
  bytes the same (5/5, 40/40) under `core.autocrlf=true` and `eol=crlf`, and
  each blob is still held to the listing's sum before placing, so no byte
  the sum does not name can be placed by it. Adopt.
- **Route (c), pointers in, files out**: an index entry's `heroes add` then
  needs no `git` for its files. What it still needs `git` for, read in the
  code: `transport.root_of` (`transport.hero:171-213`), the program's
  repository, asked by every `add` and `fetch` (C2: one `git` process in
  each of its runs) and refused as `no_git` only for a `file://` source
  (`address.hero:208-209`); and a `git = ...` entry, whole
  (`git_source.hero:78-110`), which (c) does not touch.
- **The root without `git`** (the critic's M8): a relative `file://` is read
  only inside the program's repository, and the compiler asks git where that
  is. The rule is a confinement (a catalogue cannot make `heroes` read outside
  the program's tree) and it should stay. Its executor need not be git: the
  nearest ancestor of the program's real folder holding a `.git` (a folder,
  or a file as a worktree's and a submodule's are) is git's own answer in the
  ordinary case. INFERENCE, unbuilt: about 25 lines and a test held to
  `git rev-parse --show-toplevel` where git is present; git's ceilings
  (`GIT_CEILING_DIRECTORIES`, `safe.directory`'s ownership refusal, a
  filesystem boundary) are where the two could differ, and each differs in
  the direction of a walk that accepts what git refused, so the walk must
  refuse a `.git` owned by another user as git does, or the sitting says it
  need not.

### The runs (run between `uptime` 23:34 and 23:36, H's `real 30.02` among them; the prototype `heroes-tls`, `sources 00556928317a9f90`)

Each run is `build/p270-scratch/scripts/runs.sh` in my copy: a fresh program
folder, the counting stand-ins of C2 first on `PATH`, the server's own log
for connections and requests. Load 5.4 to 7.0 throughout (another session's
gate), so every *wall* below is a reading, never a timing.

| run | index | exit | curl | git | TLS connections | requests | sum |
|---|---|---|---|---|---|---|---|
| baseline, today's `heroes-next` (curl) | `https://127.0.0.1:8471` | 0 | **2,141** | 1 | **2,141** | 2,141 | `sha256-0808effc...1f38` |
| A, whole package | `https://127.0.0.1:8471` | 0 | **0** | 1 | **3** | 2,141 | the same |
| B, `file://` (route (c)) | `file://../idx` | 0 | 0 | 1 | none | none | the same |
| C, every answer chunked, with extensions and a trailer | `.../chunked` | 0 | 0 | 1 | 3 | 2,141 | the same |
| D, every request a `308` to a relative `Location` | `.../r` | 0 | 0 | 1 | 3 | 4,282 | the same |
| E, every request a `302` to `https://localhost:8471/...` | `.../away` | 0 | 0 | 1 | **4,282** | 4,282 | the same |
| F, no authority given | `https://127.0.0.1:8471` | 2 | 0 | 1 | 0 | 0 | none written |
| G, one face, `add rebel/strings` after A | (A's) | 0 | 0 | 0 | 2 | 34 | (A's entry) |
| H, a server that accepts TCP and never speaks | `https://127.0.0.1:8472` | 2 | 0 | | | | `real 30.02` |
| I, a package the index lacks | `add nosuch` | 1 | 0 | | | | |

- A: the program then builds and prints `yes`; `diff -r` of the placed tree
  against the index's files, `heroes.list` aside, finds **0 differences**.
- F says `error[unreachable]: no TLS connection to `127.0.0.1:8471`: the
  peer's certificate was refused: "p270 test authority" certificate is not
  trusted (kind 32)`, Apple's own words: exit 2 as curl's exit 60 is today
  (E2).
- H says `error[unreachable]: ... the time given passed first (kind 16)`
  after `real 30.02`: curl's `--connect-timeout 30`, kept.
- I says `error[absent]: the index `https://127.0.0.1:8471` lists no package
  `nosuch`: `https://127.0.0.1:8471/nosuch/versions` answered 404: the index
  serves no such file`, exit 1: today's words.
- **E is a cost of my prototype, found by running it**: one session holds one
  connection, so an index that redirects every file to another host (a CDN,
  say) flips host twice a file, 4,282 handshakes where curl makes 2,141. A
  session keeping one connection per host repairs it (INFERENCE, about 15
  lines, unbuilt). C4 saw same-host redirects only on the project's host.
- The stall bound is `hero_tls_set_deadline(60 s)` before every read: *no
  byte for 60 s*. curl's `--speed-limit 1 --speed-time 60` is *under 1 byte
  a second averaged over 60 s*, which also ends a trickle of one byte every
  59 s; mine does not. Matching curl is a running count against
  `hero_time_monotonic_ns` (`hero_time.h`, a member already linked):
  INFERENCE, about 15 lines, unbuilt.

## 7. Question 6 from the compiler's side (read and written between `uptime` 23:30 and 23:38)

- **`build` at `-O2` by default** is one word, `compiler/cli/verbs.hero:42`
  (`default_level: "-O0"`). What moves with it, read: O3 measured that `run`'s
  objects serve `build -O2` (the keys hold the level, never the verb), so the
  common path *run, then build* compiles nothing again; the `lldb` suite names
  `-O0` itself (`tests/harness/suite_lldb.hero:175`) and does not move;
  `test` stays `-O0` (`verbs.hero:148`); and **design.md line 732 moves**:
  *at an `-O0` build (`heroes build`, `heroes test`), the one an author
  debugs; `-O2` (`heroes run`) carries the line tables alone (panel 197)*.
  So the cost is not the compiler's lines but panel 197's promise that the
  binary `build` leaves is the one a debugger reads whole. O2 measured the
  abort's words byte-identical at both levels. What a first `build` costs in
  clang's time at `-O2` is O1's, unrun. From my seat: no objection to (b) or
  (c); the ruling owes design.md:732 a sentence.
- **`MACOSX_DEPLOYMENT_TARGET` is in the key, checked rather than redone**:
  `Toolchain.compiler_key` digests clang's whole `-###` answer
  (`compiler/cli/toolchain.hero:148`, `answer_text`), every build asks it once
  (`compiler/cli/clang_added.hero:20-25`), and the variable moves the job's
  triple (`arm64-apple-macosx13.0.0` against `27.2.0`, R1's lines 81-89, which
  also measured 3 fresh objects and the 27.2 ones untouched). So the variable
  is keyed apart **through clang's answer**, never by name: any variable that
  moves a `-cc1` word is, and one that moves only the link is not, but the
  link is never cached (O3). What it lacks is a test: R1 found none. A flag of
  `build` (route (c)) adds a word to `flags.hero` and to the catalogue for
  what the environment already does; route (b), a channel setting the
  variable at its build, costs the compiler nothing.
- **The glibc floor** is the build image's (R2) and costs the compiler
  nothing either way; static on musl is task 3158 (R4: eight errors in
  `sigjump.c` and `siglookup.c`), a runtime change outside this sitting's
  reach.

### What the 120 `fetch` goldens say of it (run between `uptime` 23:36 and 23:38, both printed by the run's own command)

`./heroes-tls run tests/harness/main.hero -- ./heroes-tls fetch` in my copy
(`build/p270-scratch/logs/fetch-goldens.log`): **`fetch: 120 passed, 1
failed`**. The one is `add-and-fetch-with-no-curl-or-git.case`, first apart at
its line 5: with no `curl` on the `PATH`, `heroes add json --index
https://index.example.invalid` no longer says `error[no_curl]` but
`error[unreachable]: no TLS connection to `index.example.invalid:443`: the
resolver knows the name, and it holds no address of the kind asked (DNS error
-65554) (kind 3)`, still exit 2; its three `no_git` commands read
byte-identically. So **every `file://` case, 45 by `grep -l file://`, reads
the same through the compiler's own reader as through curl**, and the case
that moves is the one whose subject route (d) removes. Two things it owes:
that case's first command rewritten (it now asks the resolver, where panel
235's R19 says no case reaches the network: `127.0.0.1:1` would keep it
local), and the hero_tls wording *the resolver knows the name* for a
`.invalid` name, which reads oddly (`NoSuchRecord`, -65554): a question for
the runtime's table, not filed here.

## 8. The routes of question 1 not built, their cost and what each weakens

- **(b) one `curl` for many files** (`-K` list, `--parallel`): keeps `curl`,
  so C1's images still lack it. And the gain is the whole version's only: a
  face is placed by `closure.next` reading each landed file to find the next
  (`index_files.hero:61-74`), so its files cannot be listed up front, and
  C2's 34 processes for `rebel/strings` stay 34. Each file's `404` against a
  network failure must then be read back per transfer from `--write-out`.
  INFERENCE, unbuilt: about 60 lines in `transport.hero` and
  `index_files.hero`, 0 goldens moved. Refuse as the destination; it is no
  step toward (d) either, since (d) replaces the same function.
- **(c) `file://` read by `heroes` itself**: built inside (d) (run B, 0
  curl, the same sum, the goldens unmoved), 35 lines of `tls_conn.hero`
  through the layer's stream. Alone, it removes no program while the root is
  git's (section 6); with the root found by the compiler it removes both from
  a `file://` index.
- **(e) each platform's own HTTP stack**: three clients (WinHTTP,
  `NSURLSession`, libcurl by `dlopen`) where `hero_tls` already gives one
  interface over the same three systems' TLS; and on Linux libcurl by
  `dlopen` meets C1's images, which have no `curl` and, INFERENCE unread, no
  libcurl either. Refuse on the ceiling.
- **(f) a helper built on demand**: CLAUDE.md § 10, no second binary.
  Refuse.
- **(h) the index read through `git`**: C1 found no `git` on any Linux image
  either, so it trades one absent program for another, and G2 measured what a
  git source of this monorepo costs (165 MB of `.git`). Refuse.
- **(i) `wget` where `curl` is absent**: a second program with its own words
  for the bounds today's `curl` words hold (`https://`-only redirects,
  `--max-filesize`, the stall). Whether BusyBox's `wget` can be told each is
  unread here; where it cannot, the same verb holds different bounds by which
  program the `PATH` finds, which my brief's veto names (*a verb's outcome
  depending on a program the compiler does not know is there*). Refuse.
- **(j) roots `heroes` carries**: `hero_tls_connect`'s `roots` works (my
  runs A to H pass roots exactly so, read from `SSL_CERT_FILE`), so the cost
  is a bundle of about 200 KB in the tree and a release that must refresh it,
  a trust store frozen at each tag that no system update reaches, against
  `hero_tls.h`'s own premise (*a security update of the system reaches every
  program*). Refuse as the default; `SSL_CERT_FILE` naming a file of roots,
  as curl and OpenSSL read it, covers a machine whose store is empty, and the
  message for `CERT_UNTRUSTED` on Linux names `ca-certificates` (C6: curl
  needs the same package).
- **(k) plain HTTP where the sum is pinned**: for `fetch` of an entry
  written, sound (every file is held to the listing, the listing to the
  catalogue's sum) and worthless on this host (C4: every `http://` is a `301`
  to `https://`, so TLS is needed anyway). For `add`, `versions` and `list`
  over plain HTTP let anybody on the path choose the sum the catalogue is
  written with, and every later `fetch` then verifies their bytes. **Veto on
  (k) for `add`'s reads**: it is a route that places bytes no honest sum
  names, under a sum a network attacker wrote.

## 9. The seed's one line under route (d) (run between `uptime` 23:41 and `date` 23:43:14)

`./heroes-tls build compiler/main.hero --emit-c -o build/p270-scratch/seed-tls.c`
in my copy: 44,826,775 bytes, 409,208 lines (the baseline compiler's own
emission, for the difference, below). `--emit-c` links nothing and names no
layer member (`compiler/cli/produce.hero:151-152`), so the seed's line is
where the members must come from. On this Mac:

| line | exit | what |
|---|---|---|
| `clang -I runtime seed-tls.c runtime/runtime.c` (unchanged) | 1 | 9 undefined: `_hero_tls_connect`, `_hero_tls_set_deadline`, `_hero_tls_last_error`, `_hero_tls_last_message`, `_hero_stream_open`, `_read`, `_write`, `_close`, `_last_error` |
| the same plus `platform/hero_tls.c hero_net.c hero_stream.c hero_time.c` | 0 | 0 errors, 0 warnings; 22,219,480 bytes |
| **unchanged**, over `seed-tls-unity.c`: the emission with five `#include "platform/<member>.c"` lines appended | **0** | **0 errors, 0 warnings**; 22,219,624 bytes; `otool -L` `libSystem`, `CoreFoundation`, `Network`, `Security` |

And **the compiler clang made from that one-line seed works**: run A again
with it, exit 0, 0 curl, 1 git, 3 TLS connections, 2,141 requests, the same
sum (`seedunity-https`, before `date` 23:43:14).

So there is a route nobody listed, with what would have to be true for it
measured on two of three platforms: **the whole-program emission carries the
layer members the program reaches, as `#include`s after its own text**, and
the seed's line stays byte-identical in CLAUDE.md, `seed/README.md`,
`README.md`, the CI and the latency instrument (`tests/harness/suite_latency.hero:282`
pins it; `grep -rn 'seed/heroes.c runtime/runtime.c'` names 9 living files
outside the dated records). The five members compile as one unit, alone and
after the runtime's header, on this Mac and on Linux arm64 (earlier this
session, before `uptime` 23:27; `build/p270-scratch/unity/`); Windows unrun. Its cost is in the emitter:
`--emit-c` of a program whose modules hold a `layer` group appends one line
per member `layer_reach` would link (INFERENCE, about 20 lines in
`compiler/emit/` or `cli/produce.hero`, and the `emit` goldens of programs
with a `layer` group move). It also mends a gap of today's, unrun as such: a
program with a `layer` group is not built by `clang -I runtime x.c
runtime/runtime.c` from its own `--emit-c`, for the same 9-symbol reason.

**Corrected before `date` 23:43:14, by the count**: *9 living files* above was a reading of a
cut `grep`, not a count. `git grep -l 'seed/heroes.c runtime/runtime.c' --
. ':!docs/panel' ':!docs/records' ':!docs/measurements' ':!docs/learn'`
names **37**: four hooks (`fmt_check.py`, `guard_bash.py`, `test_hooks.py`,
`trees.py`), five workflows (`ci.yml`, `codeql.yml`, `deploy-site.yml`,
`rebel.yml`, `texts.yml`), CLAUDE.md, `README.md`, `seed/README.md`, two
rule files, the panel skill, five platform and roadmap pages, two harness
modules, and fifteen files of the site (its pages in both editions, its five
variants, `claims.ts`, `lexed.ts`, `llms.txt`, `site/README.md`); list in
`build/p270-scratch/logs/seed-line-files.txt` of my copy. A changed line
therefore publishes the site (CLAUDE.md § Hard stops) and moves the hooks;
the emission carrying its members moves none of the 37.

### The same on Linux arm64 (`heroes-linux-arm64:latest`, run between `date` 23:43:51 and 23:46:03)

`build/p270-scratch/scripts/linux.sh` and `linux45.sh` in my copy, one
container each, `runtime/` mounted read-only (logs `logs/linux.log`,
`logs/linux45.log`):

| line | exit | what |
|---|---|---|
| the seed's line unchanged, the prototype's C | 1 | the same 9 symbols undefined (18 references) |
| the line plus the five members | 0 | 0 errors, 0 warnings; 23,006,544 bytes |
| **the line unchanged, over the emission carrying the members** | **0** | 0 errors, 0 warnings; 23,005,256 bytes; `NEEDED` `libgcc_s.so.1` `libc.so.6` alone; newest `GLIBC_2.34` (C3's and R2's floor, unmoved) |

That last compiler, with `PATH` holding `git` and `clang` alone (no
`curl`), against my server started inside the container on its own
`127.0.0.1:8471`: `heroes add rebel` **exit 0, 3 connections, 2,141
requests, `sum = "sha256-0808effc...1f38"`**, the same. With no
`SSL_CERT_FILE`: `error[unreachable]: ... self-signed certificate in
certificate chain (kind 32)`, exit 2, OpenSSL's words. (My first run of
steps 4 and 5 failed on my own script, `timeout` not on the narrowed
`PATH`; rerun with `/usr/bin/timeout`.)

### The emission's size against HEAD's (emitted by 23:47:12, `ls -l -T`, its log begun at 23:44:05; counted between `date` 23:52:36 and 23:54:00)

`heroes build compiler/main.hero --emit-c` of HEAD's `compiler/` (a `git
archive HEAD compiler` copy, `build/p270-scratch/base-tree/`, under
`HEROES_RUNTIME`, since my first baseline was emitted from the modified tree
by mistake and matched it byte for byte): `seed-base.c` **44,582,981 bytes,
406,700 lines**; the prototype's `seed-tls.c` **44,826,775 bytes, 409,208
lines**: route (d) adds **243,794 bytes and 2,508 lines** to the seed (+0.5%
and +0.6%), and the members' route of section 9 adds 6 lines more. (The
committed `seed/heroes.c` is 43,183,529 bytes, not HEAD's emission; why is
unread, and does not touch the difference.)

## 10. What the three frameworks cost every verb on macOS (run between `date` 23:47:46 and 23:52:36)

`build/p270-scratch/scripts/launch.sh` in my copy: the two binaries
alternated, **100 launches a block, 7 pairs, the first pair discarded**,
`/usr/bin/time -p` around each block; load `3.04` at the start, `2.06` to
`2.78` after; logs `logs/launch-*.log`. Noise floor read from the six kept
pairs themselves: a block's `real` moved by at most 0.02 s (0.2 ms a launch)
in every column but the two of the run that set HEAD's seed-built compiler
bare against the frameworks, whose blocks moved by up to 0.10 s with `user`
moving with them, so the best kept block is every column's figure. `real`
stayed within 0.11 s of `user` plus `sys` in every kept block.

| binaries (all on this Mac) | verb | per launch, best kept pair | difference |
|---|---|---|---|
| `heroes-next` / `heroes-tls` (stage 2) | `--version` | 2.9 ms / 4.1 ms | **+1.2 ms, +41%** |
| `heroes-next` / `heroes-tls` (stage 2) | `check` of a 2-line program | 12.2 ms / 13.9 ms | **+1.7 ms, +14%** |
| an empty C `main`, bare / with the three frameworks `-needed_framework` | none | 1.6 ms / 2.5 ms | +0.9 ms |
| HEAD's emission by the seed's line, bare / the same C with the three frameworks | `check` | 11.8 ms / 13.2 ms | +1.4 ms |
| HEAD's emission with the frameworks / the prototype's one-line seed (`mac-h2`) | `check` | 13.1 ms / 13.2 ms | **+0.1 ms, inside the floor** |

So **the whole of the loss is the frameworks loaded at launch, none of it
the new code**: HEAD's own compiler, its code untouched, pays the same once
it names the three frameworks. Every verb pays it (measured on `--version`
and `check`; the others an INFERENCE, since the loader maps the frameworks
before `main`), though only the verbs that fetch reach TLS. This is a loss CLAUDE.md
§ Verification forbids (*never slow the compiler down*) and robustness
(rank 3) does not buy, since the verbs that pay it never fetch.

**And the remedy is the one the Linux engine already takes**
(`hero_tls.c:2670-2805`: OpenSSL opened with `dlopen` at the first call that
needs it). The macOS engine imports **87 framework symbols** (`nm -u
heroes-tls`, `nw_`, `sec_`, `Sec`, `CF` and `kSec`/`kCF` names); a probe,
`build/p270-scratch/lazy/l.c`, linked to `libSystem` alone, `dlopen`s the
three frameworks and finds `CFDataCreate`, `SecTrustEvaluateWithError` and
`nw_connection_create` by `dlsym` at exit 0. The engine rewritten that way is
**unrun**: about 150 to 250 lines in `runtime/platform/hero_tls.c`, a table
and its opening (INFERENCE from the Linux engine's shape, unbuilt), and its
`kSec`/`kCF` constants are data symbols `dlsym` must read through a pointer.
It would also stop every Heroes program that uses `hero_tls` on macOS from
paying the load before its first connection. Windows: the probe's import
table names seven DLLs (`C3-windows.md` lines 89-95), loaded at launch, their
cost **unrun**.

## 11. Verdicts, conditions and one prediction (written from `date` 23:52:36)

My mandate's first question, **core or sugar**: none of what I judge below
adds a construct the checker, the lowering and the backend must all handle.
Route (d) is tool code under `compiler/fetch/` over the `layer` route spec
§ 13 already states (line 411); no form, no checker rule, no IR, no emitter
change but the optional one of section 9. So **no veto on the ceiling**. The
ceiling's measure here is lines, where they land, and the C the compiler
links.

**Question 1, `curl`: adopt (d), HTTPS in the compiler over `hero_tls`, with
(c) inside it, on conditions.** Measured: 779 lines in three new modules
(527 of code), `transport.hero` and `index_files.hero` +53 -61, **0 lines in
`runtime/`**, every module under its ceiling (`layout` 4 passed, 0 failed,
for each of the five); the 120 `fetch` goldens unmoved but the one pinning
`no_curl`; Rebel 0.1.0 added over HTTPS with **0 curl processes and 3 TLS
connections where curl makes 2,141 of each, the same sum**, on this Mac and
on Linux arm64, from a compiler built by the seed's unchanged one line; the
seed +243,794 bytes, +2,508 lines. What it costs that is not lines: the
compiler now links 14,114 lines of the platform's C it did not link before
(`wc -l`: `hero_tls.c` 6,008, `hero_net.c` 5,620, `hero_stream.c` 2,040,
`hero_time.c` 249, `hero_stream_net.c` 197); on macOS three frameworks
loaded at every launch, **+1.2 ms on `--version` (+41%) and +1.7 ms on a
small `check` (+14%), all of it the frameworks** (section 10); on Windows
seven DLL names in the import table (C3-windows, cost unrun); on Linux
nothing at launch, OpenSSL opened only when TLS is first asked. Its
soundness: no route places bytes the sum does not name, since the sum's
three checks stand after the transport whatever it is; what (d) removes is a
program whose words, backend, store and environment the compiler does not
hold (`curl` honours `HTTPS_PROXY` unasked, section 2) from the one verb that
writes a trust anchor, the catalogue's sum.

Conditions, each a thing my prototype does not do yet:

1. **The launch cost repaired before it lands**: the macOS engine opens its
   frameworks with `dlopen` at the first call, as the Linux engine opens
   OpenSSL (section 10: 87 symbols; the `dlopen` probe exit 0; the rewrite
   unrun), and the latency instrument (`compare --clock all`) reads no loss
   past its floor on `check` and `build`. Section 10 is my clock, not that
   instrument's.
2. **Proxies decided, never silent.** `curl` honours `HTTPS_PROXY`,
   `https_proxy` and `ALL_PROXY` today (section 2). (d) either speaks
   `CONNECT` (`hero_tls_connect_after`'s steps exist for exactly this,
   `runtime/hero_tls.h` lines 138-225, `HERO_TLS_STEP_EXPECT_LINE` at 156;
   whether that step reads a proxy's answer carrying header lines is
   unread) or, where such a variable is set, refuses at exit 2 naming it;
   never a connection made around the proxy the environment names.
3. **One connection per host**, so run E's 4,282 handshakes are 2,141 or
   fewer.
4. **The stall bound as curl's**, an average under one byte a second over
   60 s, not *no byte for 60 s*.
5. **The roots: the system's store**, and `SSL_CERT_FILE` naming a file of
   them as curl and OpenSSL read it, a variable of the command's surface
   (`.claude/rules/cli-surface.md`) the sitting or the spec-warden admits;
   the `CERT_UNTRUSTED` message on Linux names `ca-certificates` (C6: curl
   without it exits 77 on Debian slim).
6. **Defect 3217 repaired first** (`00-shared.md` lines 189-192): its
   message becomes `heroes add`'s.
7. **The seed's line stays one line**: the whole-program emission carries
   the members it reaches (section 9), or the sitting accepts a changed line
   in 37 files, the site's among them.
8. **Windows run before it lands**: `heroes add` over Schannel on the box,
   unrun by anyone (C3-windows ran a probe, not the verb).

Refused: (b), (e), (f), (h), (i), (j) (section 8). **Veto on (k) for
`add`'s reads** (section 8): plain HTTP lets the network write the sum.
(g), the status quo with a better message, is the fallback where a
condition above cannot be met.

**Question 2, `git`: adopt (b), one `cat-file --batch`** (section 6), 7 + N
processes to 8, the bytes G1 measured identical, each still held to its
sum. **(c), pointers in, files out: adopt from the compiler's side**: an
index entry's `add` then reads files and needs `git` only for the program's
root, which the compiler can find itself (section 6, about 25 lines, owing
`safe.directory`'s ownership refusal). A `git = ...` entry keeps needing
`git`, whole; the catalogue keeps that key.

**Question 3, what the transport must read: files a static host serves, by
HTTPS GET on HTTP/1.1, one address per file, as the protocol stands**
(`compiler/fetch/index_source.hero:1-24`); nothing in it needs HTTP/2, an
archive or zlib, and per-file addresses are what let a face fetch 34 files
of 2,139 (run G). **The lines' shape is decided before the next release**
(section 3, measured: a third field on a `versions` line is `index_refused`
today). From the compiler's side the engine is the index's: (d) uploads and
(e) a request amending pointers ask nothing of `heroes`; (f), an index
derived from a forge with a checksum record, asks `heroes` nothing unless
the record is to guard a first `add`, and then `heroes` reads and checks a
signed record (Go's `sum.golang.org` shape), a cost in the compiler this
sitting has not measured. **A program serving the index, written in Heroes
with Rebel, does not touch decision 1**: decision 1 bars Rebel from
`compiler/` (`.claude/rules/rebel.md`), and the compiler reads only the
files such a program serves; the 2026-11-17 choice stands from my side.

**Question 5, the oldest `heroes`: adopt (d), the note on a refusal inside
a placed package's file** (section 4: the compiler knows the file is a
package's, `compiler/module/placed.hero:18-47`, and the entry's version), 20
to 40 lines (INFERENCE), no form, no key. **Refuse (b)**: a declared version
in CLAUDE.md § 2's sense, and one the old compiler cannot read (V1b). **(c)
only if its field is decided before the next release** (section 3).

**Question 6: no objection to `build` at `-O2`**: one word, the cache shares
`run`'s objects (O3); the ruling owes `docs/design.md` lines 732-733 a
sentence (they say `heroes build` is the `-O0` build an author debugs, panel
197). `MACOSX_DEPLOYMENT_TARGET` is keyed through clang's `-###` answer
(`compiler/cli/toolchain.hero:148`) and needs a test, not a flag; the glibc floor costs
the compiler nothing.

**The prediction**, one, checkable at M-delivered-toolchain's tag: if (d)
lands, `git diff --numstat 52c9b9a06 <the milestone's tag> --
compiler/fetch/` sums to **under 1,500 inserted lines**, every adopted route
of questions 1, 2 and 5 included (my prototype's 832 inserted, plus the
conditions' proxy, per-host connections, stall bound and roots, plus `cat-file
--batch`, the root's walk-up and the note), **and** `heroes add rebel` against
the project's index, with `curl` absent from `PATH` on the CI's Linux leg,
exits 0. Falsified by either number.

**What would change my verdict on (d)**: a Windows run of the verb that
fails where curl's succeeds; a proxy a user's network requires that
`hero_tls_connect_after` cannot speak, with no message the sitting accepts;
or the latency instrument still reading a loss past its floor on a verb
that never fetches after the macOS engine opens its frameworks lazily, in
which case (g) is my answer for v1 and (d) waits.

## 12. What of mine still runs (read at `date` 23:54:00)

Nothing. The local HTTPS server, `timeout 3600` PID 17458 and its Python
PID 17460, stopped by `kill 17458` (and 17460 asked after, already gone);
`ps -p 17458,17460` lists neither, `pgrep -fl p270-scratch` counts 0,
nothing listens on `127.0.0.1:8471`, `docker ps` lists no container. What
stays on disk is in my copy alone: `heroes`, `heroes-next`, `heroes-tls`
at its root (untracked, never to be committed), the prototype's three new
modules and two changed ones under `compiler/fetch/` (uncommitted), and
`build/p270-scratch/` (ignored): scripts, logs, the test authority's
certificate and key, the index and programs, the emissions and the binaries
of sections 9 and 10. The sitting's tree holds this file alone of mine.
