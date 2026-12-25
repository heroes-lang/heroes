# Panel 277, the completeness critic's first pass: the briefs

*Passages on how the project keeps its credentials, and on points judged apart from this sitting, are not published.*

Written from 2026-12-24 00:18 to 2026-12-24 00:30 (`date`), over the briefs as they stood before their correction and
before any seat was launched. No verdict on the proposal. *Run* means run for this pass on macOS, by the evidence compiler of 00-shared § 9, over copies
of the golden fixtures, from `file://` or a server on 127.0.0.1. *Page* means opened that night; most were read through a
reader that returns extracts, so a quotation is as it returned it, except GitHub's status feed and every header, read
raw. **Nothing ran on Linux or Windows, no account was asked, and our client was never pointed at a real host.**

## 1. The facts

| # | the fact, and where the briefs rest on it | the command or the page | what it said | |
|---|---|---|---|---|
| 1 | `heroes add`: `versions`, `checkpoint`, the withdrawal's pointer (`404`), `compilers`, `list`, the files, the record's pointer, a tile, `compilers`: the files and 8 | run, a server's log | the same order and count; a withdrawn newest version adds one pointer | holds |
| 2 | a log of one record: no tile, one request less | run | 9 requests for 2 files | holds |
| 3 | `heroes fetch`, no tree: the files and 5, in the order given | run | 7 for 2 files | holds |
| 4 | the host dead, the tree placed: `fetch` keeps it with a note, `run` runs, both exit 0 | run | the same | holds |
| 5 | the host dead, no tree: `fetch` exit 2 `unreachable`; `run` exit 1 `package_unread` | run | the same | holds |
| 6 | every file served and `_log` gone: `no_log`, exit 1, nothing placed | run | the same, and the files had been downloaded | holds |
| 7 | the withdrawal's pointer deleted: 2.0.0 added, exit 0, no word; also to a program that kept that very head | run, both | the same | holds |
| 8 | the newest line cut from `versions`: 1.4.2 added, exit 0, no word | run | the same | holds |
| 9 | a head one record older: the four rows of *one version apart* | run, all four | the same; and with the kept head deleted, `fetch` places | holds |
| 10 | `whole_log.py` reads 485 or 462 bytes, agrees with each root, shows both lies | run, four indexes | the same | holds |
| 11 | *"What today's client never takes from the wire is a name, a link or a file's place"* (00-shared 210) | run: a version the log does not hold, its two file names mine | `add` took `sum` from `versions`, then the listing and its names from the same host, wrote both files into its staging folder, then answered `unlogged`, exit 1. True of a pinned `fetch`, whose `sum` is the catalogue's | **false** for `add` |
| 12 | *"the log is asked after every file is down"* (549, and S1's *"today the log is asked after the files"*) | rows 1 and 3 | true of `fetch`. `add` asks the head and the withdrawal first; only the version's own record comes after the files | **false** for `add` |
| 13 | a checkpoint is three lines and a fourth is refused | `note.hero`'s `body_of`; run | `head_refused`, *"this client reads no extension line"* | holds |
| 14 | *"a checkpoint stays three lines, which is why the date is a leaf"* (534); `security.md` 209 to 211, *"It has to be a leaf"* | run: a third signature line, by a key nobody holds, with a time in its bytes | `added json 1.4.2`, exit 0: today's client ignores the line, as 274's R6 says. C2SP's cosignature carries *"The timestamp as an eight-byte, big-endian integer"* (page) | **false** |
| 15 | three kinds of record, read strictly, *"one record has one spelling"* | `signer/records.hero` | the same. Today's client reads no record's text at all, it hashes the one it expects | holds |
| 16 | the listing holds no length; 474,813 bytes; 258,278 gzipped | computed | 196 bytes and a name a line, exactly; 258,278 at level 6 | holds |
| 17 | the single stream: 13,609,528 bytes, 11,809 more in the listing, nine hostile shapes refused, 0 written of 512 MiB of zeros | `one_stream.py`, run | the same | holds |
| 18 | 2,142 files, 52,167,538 bytes, the largest 4,577,465; 347 top-level entries, 230 files and 117 folders | `find`, `stat` | the same | holds |
| 19 | one archive, 13,744,639 bytes | `git archive`, `gzip -9` | 13,744,667: a tree's tar carries the hour it was made | holds |
| 20 | the six faces: files, bytes, entries reached, their streams; 13,779,770 in all, median 11,661 | a walk of the `use` lines | the same, to the byte | holds |
| 21 | H8's bundles: `strings` 112,756, `web` 2,638,105, 126,548,019 for 228 | computed with no container, `gzip -9` | 110,214, 2,597,547, 124,002,317: 2% less, so the brief's were made another way, which it does not say | holds, within 2.4% |
| 22 | contents changed: 162 since `v0.7.0`, 677 since 2026-12-02, 6 since 2026-12-14, of 2,139 | `git ls-tree` | the same | holds |
| 23 | the arithmetic: 46, 155, 191, 151, 727, nine, 56, 84, 106, 27, 1,276, 930 USD | done again | the same | holds |
| 24 | the whole repository, 182,831,997 bytes | `git archive HEAD`, `gzip -6` | 182,888,590 at the later commit | holds |
| 25 | the lines and files of § 4's table, the uploader's 18 and the five that name `s3.`, 17 commands, the example's 39 and 7,118, tar's 928 in 4 | `wc -l`, `grep -c` | the same | holds |
| 26 | the paths and lines cited in `compiler/`, `rebel/generators/`, `.claude/rules/`, `ci.yml`, spec § 1, `site/README.md`, `v0.7.0` | `sed -n` on each | the same | holds |
| 27 | no package's tag; no `heroes.toml` under `rebel/library`; no reader of a `name` record in the client; `gh run download` in `ci.yml` and the generator alone | `git tag`, `find`, `grep`, `git grep` | the same | holds |
| 28 | the evidence compiler, the tree's key, the two empty diffs | `--version`, `provenance.tree_sources`, `git diff --stat` | `47c1e8d4213d4cf7`, `57527ab6008356b8`, nothing | holds |
| 29 | the quotations of panels 235, 270 and 274, of the two milestone pages, of 3224, 3349, 3394 and 3395 | each read at its place | the same words | holds |
| 30 | 270's R3 was *"kept because it brings no unpacker into the compiler"* (525) | panel 270, R3 and the author's verdict | R3's first reason is that *"it lets a face fetch its own files"*; and **the author kept it by name, *4c*, *"one address per file stays"***, which 525 does not cite | **false** as a reason |
| 31 | the redirect rule is the sitting's (541), the slow host's bound is ordinary work (551) | panel 270, R1's first condition; *1a*, *"R1's route (d) as adopted"* | *"at most five redirects; 30 s to connect; a stall is under one byte a second averaged over 60 s"*: both are ratified, by the author's reading of 2026-12-10 | **false** |
| 32 | after the first real head these cannot change: `state` as the last leaf, an unknown kind's rule, the signer's guards (511) | `signer/owed.hero`, `signer/main.hero`; `security.md` 431 to 432 | a log takes a new kind of record at any later size; the other two are programs. `security.md` says it itself: *"The first two cannot be changed later. The others can"* | **false** |
| 33 | *"a language's release already carries other files"* (573) | `gh release view v0.7.0 --json assets` | none. 3395 rules that a release will; none has | **false** |
| 34 | `v0.7.0` is *Latest*, 2026-12-06 | `gh release list` | the same | holds |
| 35 | a listing sent at two bytes a second: 205 seconds, exit 0 | a slow server on 127.0.0.1, run | 206 seconds, exit 0 | holds |
| 36 | two bodies of 65,250 bytes, 64 MiB each once inflated, then `sum_mismatch` | the same | the same requests and refusal; the disk's peak was not measured here | holds |
| 37 | an empty folder, a file made executable and an extended attribute pass `heroes check`; a link does not | run | the same | holds |
| 38 | a git repository tagged and added with no index: `git`, `tag`, `commit` and both hashes written | run | the same | holds |
| 39 | *"Requests to static assets are free and unlimited"*; *"There is no additional cost for storing Assets"* | https://developers.cloudflare.com/workers/static-assets/billing-and-limitations/ | word for word; with `run_worker_first` a request past the free limit gets `429` | holds |
| 40 | 20,000 files a version, 25 MiB a file, 100 Workers, 1,000 routes a zone | https://developers.cloudflare.com/workers/platform/limits/ | the same | holds |
| 41 | no script need stand in front | https://developers.cloudflare.com/workers/static-assets/direct-upload/ | *"To deploy a static-assets-only Worker, omit `main_module`"* | holds |
| 42 | that a missing path answers `404` *"is drawn in a diagram"* (174) | https://developers.cloudflare.com/workers/static-assets/ | in prose: *"If no Worker script is present, a `404 Not Found` response is returned."* Still measured by nobody | **false** |
| 43 | the default freshness, and a `_headers` file changes it | https://developers.cloudflare.com/workers/static-assets/headers/ | *"can be overridden, removed, or added to"*, `Cache-Control` in its example; 100 rules, 2,000 characters a line. **Silent on what a `404` carries** | holds |
| 44 | a deployment in *"up to a few seconds"* | https://developers.cloudflare.com/workers/versions-and-deployments/version-skew/ | the same; meanwhile a new file *"can be missing"* where the old version still answers | holds |
| 45 | the manifest: every path, a size, 2 to 32 hexadecimal digits, only changed bytes travel | the direct upload's page | the same | holds |
| 46 | whether a deployment credential can be limited to one Worker is unknown (332) | https://developers.cloudflare.com/changelog/post/2026-09-15-granular-worker-permissions/ | it takes *"Specified Workers"* and a role; *Editor* is *"Update and deploy a Worker without the ability to delete it"*, *"available today for all customers"* | **false** since 2026-09-15 |
| 47 | R2 has no hard stop; limits are Workers' and Durable Objects' alone, since 2026-11-13 | https://developers.cloudflare.com/billing/manage/spend-management/ and the changelog of that day | the same meaning. Its words for an alert are *"Products keep running"*; *"do not pause or limit usage"* was not found there | holds |
| 48 | the Developer Platform's terms, §§ 1 and 8 | https://www.cloudflare.com/service-specific-terms-developer-platform/ | both sentences stand; § 1's limit is for requests that would unduly burden the network | holds |
| 49 | release files: 1,000 a release, under 2 GiB, no limit on size or bandwidth; § 9 may *"throttle your file hosting"*; no number anywhere | https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases and the acceptable use policies | the same; no number on either, nor in the change of 2025-05-08 | holds |
| 50 | GitHub *"tightened anonymous limits on 2025-05-08"* | https://blog.github.com/changelog/2025-05-08-updated-rate-limits-for-unauthenticated-requests/ | cloning over HTTPS, the REST API and raw files are named; release downloads are not | holds |
| 51 | *"its release assets failed for 1 h 41 min on 2026-12-01"* (138; row 16 at 598) | https://www.githubstatus.com/api/v2/incidents.json, raw | that is how long the notice stood. The failure ran from 2026-11-30 20:15 to 2026-12-01 18:40 UTC, **22 h 25 min**, intermittent. And two more in the three weeks before: 2026-11-08, 08:43 to 12:29 UTC, *"46.1% of release asset download requests failed"*; 2026-11-09, about 05:10 to 08:15, 38.5% timed out, 76% at the peak | **false** |
| 52 | the five addresses' headers | `curl -sIL`, one request each | the same: raw `max-age=300`, a raw `404` with `expires` five minutes on, a release `302` with `no-cache`. A made-up query string still answered `HIT` | holds |
| 53 | an immutable release locks its tag and its files | https://docs.github.com/en/code-security/concepts/supply-chain-security/immutable-releases | the same; the *latest* mark can still be moved, and the release deleted | holds |
| 54 | GitHub Pages as a second place (H10, the addresses' table) | https://docs.github.com/en/pages/setting-up-a-github-pages-site-with-jekyll/about-github-pages-and-jekyll | names that *"Start with `_`"* are not built, and our log stands in `_log/`. The briefs say nothing of it | holds, and lacks this |
| 55 | what a live Worker answers: the `404`, its headers, `no-store` on three files, compression, the spread of a deployment | needs an account | | unrun |
| 56 | our own client against a GitHub address | the ffi-pragmatist's | | unrun |
| 57 | any GitHub address read across a change | T2 | | unrun |
| 58 | anything on Linux and Windows, Windows' names among them | the ffi-pragmatist's | | unrun |
| 59 | a false `compilers` file (`security.md`'s run 6) | not made again: no question rests on it | | unrun |
| 60 | a dependency's withdrawal is not asked | read alone | | unrun |
| 61 | the six steps from end to end, and R6 asked by `write` | the compiler-engineer's; two steps need a key | | unrun |
| 62 | the precedents of `history.md` and § 4's pages: Elm, Bintray, Bazel, OpenTofu, the contributing pages | the historian's | | unrun |
| 63 | the author's words of 2026-12-23 | a relay | | unrun |

## 2. The corrections, with their text

Lines are those of 00-shared before its correction, unless a file is named.

- **137 to 139**, from *Bintray* to *opened again)*: *"Bintray closed in 2021; GitHub tightened anonymous limits on
  2025-05-08 (cloning over HTTPS, the REST API and raw files; release downloads are not named); and its release
  downloads failed three times between 2026-11-08 and 2026-12-01, mostly for callers with no login: 46.1% of requests for 3 h
  46 min on 2026-11-08, 38.5% over about three hours on 2026-11-09, and, intermittently, for 22 h 25 min from
  2026-11-30 at 20:15 UTC (GitHub's status feed)."*
- **598, row 16**, last cell: *"The hours are of two things: the notice stood from 18:47 to 20:27 UTC, the failure from
  2026-11-30 20:15 to 2026-12-01 18:40. Two more, 2026-11-08 and 2026-11-09 (F3). That is our client's case under H1,
  H2 and K."*
- **165**, H1's last cell: *"a credential of the host's, which since 2026-09-15 can be limited to one Worker with the role*
  Editor*, deploy and never delete; and one to attach the archive"*. **332 to 333**: strike the two things a page answers
  (rows 46 and 42).
- **174 to 175**: *"With no script, *'a `404 Not Found` response is returned'* (Cloudflare's static assets page); **measured
  by nobody here**, and no page says which freshness that `404` carries, which matters because every `add` asks for
  one."*
- **193**, H7: *"`assets.base_path` puts a Worker's files under a path of its route (Cloudflare's page, Wrangler
  4.148.0); the field the direct upload takes for it is unread, and nothing was run"*.
- **210 to 211**: *"A pinned `fetch` takes no name from the wire that the catalogue's `sum` does not vouch for. A first
  `add` does: its `sum` is the host's `versions`, so the names, their number and their bytes are the host's until the
  log refuses them, after they are written to the staging folder (run)."* **549**: *"`fetch` asks the log after every file
  is down; `add` asks the head and the withdrawal first and the version's record last"*.
- **253**, GitHub Pages: add *"and it builds no folder whose name starts with `_`, so `_log/` needs its Jekyll step turned
  off (how: unread)"*.
- **254**: in place of *Whether an asset can be replaced with no gap … is a question, unrun*: *"`gh`'s own `--clobber` is
  *'Delete and re-upload'*, *'If the upload fails, the original assets will be lost'*: there is a gap, in which the
  checkpoint is a `404`"*.
- **The addresses' table, a row to add** (route 1 of § 3): *"`github.com/<owner>/<repo>.git/info/refs?service=git-upload-pack`,
  then `raw…/<commit>/…` | `200`, `no-cache, max-age=0, must-revalidate`; 698 bytes on a small repository; then an address
  whose bytes never change | two requests; both kinds are named in the change of 2025-05-08; unread across a change"*.
- **241 to 247, the part's table**: say how H8's bundles were made (no container and `gzip -9` give 2% less), and add the
  cut of route 2 below.
- **511**, the first row: *"`sum` is over the listing for ever: each file's size on its line. The first records' words
  are for ever: `name rebel heroes-lang` must be true, and a later kind of record may add to it."* **512** gains *"what a
  record of an unknown kind is to a reader; the date, wherever it is written"* and loses *"with a floor, a first real head
  already signed"* (§ 4). The signer's guards move to *before each signature, and changeable*.
- **525**: *"**270's R3**, *'One address per file is a written choice'*, kept first because *'it lets a face fetch its own
  files'*, **and the author's own *4c* of 2026-12-10**, *'one address per file stays'*"*.
- **A row to add to the ratified table**: *"the redirect rule, the lowest rate and the 30 seconds | **270's R1, first
  condition**, ratified by the author's *1a*"*; strike the redirect rule at **541** and the slow host from ordinary work at
  **551**.
- **527 and 534**: *"The date can be a leaf, or a time in a signature line beside the two, which today's client
  ignores (run)"*; strike *which is why the date is a leaf*.
- **573**: *"a language's release will carry other files, by 3395; `v0.7.0` carries none"*.
- **`compiler-engineer.md`**, point 3, last sentence: *"A stream a folder at every depth, 466 of them, costs `strings`
  111,207 bytes and `http` 1,099,455, and nothing overlaps: attack it."* Point 5, add: *"and a rule that takes, for a pinned
  `fetch` alone, an older head proved a prefix of the kept one"*. Point 6, add: *"Price the date in a signature line by a
  third key, and say what a floor refuses in the very first release."*
- **`ffi-pragmatist.md`**, point 1: *six candidates*, the sixth the pair above. Point 3: *"The rate you find turns 270's R1,
  first condition: name it."*
- **`historian.md`**, point 1: in place of *What did GitHub itself write … how many times has it happened?*: *"Its status
  feed gives three between 2026-11-08 and 2026-12-01 (00-shared F3): check them, and look before 2026-10-30, where the feed ends."* Point 4,
  add: *"Whose date is signed by a key of its own that a machine holds, as TUF's timestamp is?"*

## 3. Routes nobody listed

1. **A ref, then a commit.** GitHub serves a branch's newest commit uncached, and a file at a commit never changes. So
   the second place can be a small repository whose files are the index: one `git push` moves the listing, the stream, the
   log and the checkpoint at once, its history is the monitor's evidence, and no asset is ever replaced. Two anonymous
   requests; headers read, not read across a change; a stream of 13.6 MB a version in a repository is a size to weigh.
2. **One stream a folder, at every depth**: 466 streams, 13,834,289 bytes in all. `strings` needs 4 of them, 111,207
   bytes, against 1,688,065 by top-level entry and 110,214 by its bundle; `http` 44, 1,099,455. About 42 versions in 20,000
   files. Computed, no client built.
3. **The date signed by a machine.** TUF's timestamp key *"must be kept online"* by design. A third key, its line beside
   the two, would renew the date with no person and no leaf. It answers the brief's fourth push. It adds a key to 3394.
4. **The listing at the head of the stream.** The catalogue's `sum` vouches for the listing and the listing for the files,
   so one address, on either host, would place a pinned version. *Cloudflare gone: nothing installs* would then be true
   of `add` alone, if a `fetch` may say that the log could not be asked. That last is 274's R5, the author's.
5. **An older head, for a pinned version only**, taken when it is proved a prefix of the kept one. It fills the cell K is
   silent on.
6. **Two Workers**, one for the bytes and one for the log and lists: two deployments, so *bytes first, checkpoint last*
   holds inside Cloudflare, and a mistaken deployment of one removes nothing of the other. Between H1 and H7.
7. **K3, K8 and the record before the bytes, at one free place.** Not in the tables under its own name, and it is the
   smallest route that answers all three things the author said: no bill, no opened container, nobody in the middle who
   cheats about versions. Its price is F3.

**Handed to a seat as a fact, and a question:** that a part is worth keeping small (a whole `add rebel` never asks for
one; nobody counted who does); that `api.github.com` is the only fresh address with a low limit; that a floor *"works
with no second host and no clock"* (true, and see below for when).

## 4. Is K more than the need? What can wait

**Fixed for ever by the first signed head, and no more than this:** the listing's line, so the **size**, for each
version already published; and the words of the first records, which can be added to by a later kind and never taken
back. A later version could even carry a new form of listing: the log holds only its sum, and today's client tells a form
it does not know as that (`listing_read.hero`'s `form_said`, read).

| part of K | can it come after the first head? | after 0.8.0? |
|---|---|---|
| K3's sizes in the listing | **no** | no |
| K3's stream | yes | yes, at the price of serving loose files until then, or of refusing 0.8.0, which CLAUDE.md § 2 allows before `1.0.0` |
| K8, all the records read; the record before the bytes | yes | it could, but each 0.8.0 left behind would keep today's hole: owed by its own ground |
| the rule for an unknown kind of record | yes | **no**, once a client reads them all: it is what lets every later record in |
| K4's `state`, K10's age | yes | yes: an older client skips what it does not know |
| K7's floor | yes | **yes, at no loss**: in the first release every genuine head older than its floor is one never published, so it refuses nothing that exists. It begins to work in the second. An inference. So the brief's third push, a real head before 0.8.0, is owed by nothing |
| K5, K7 and K9's second place, and falling over to it | yes, nothing signed names a place | yes |
| K1, the CI's sum | yes, it is a program | yes |
| K6, the monitor | yes | yes, before there is anybody to protect |

**So, of ten parts, one cannot wait for the first head and two should not wait for 0.8.0.** The second place is the part
with the most cost (two credentials, two waits, T2, T3) and is what the author questioned in as many words, *why two
archives*; it buys availability only, and GitHub's own month (row 51) says how much that place is worth to a caller with
no login.

## 5. The split

- **Ratified, and not marked so**: 270's R1, first condition (row 31); the author's *4c* (row 30).
- **Marked as fixed by the first head, and not**: `state`, the unknown kind, the signer's guards (row 32).
- **Marked as ordinary, and the sitting's**: the lowest rate, since it turns R1; the choice of `compilers` among logged
  versions, if K8 is adopted, since the client then reads the list from the records.
- **Rightly apart**: the language's releases signed and logged (532); the accounts (566); 270's R3 on a pinned withdrawn
  version, whose telling moves no ruling.
- **The spec-warden's absence holds**: `grep` over the specification finds no word on the listing or on what a `sum` is
  taken over, so K moves three examples' digits and no rule.

## Commands

All under `noexc` and `timeout` where a Heroes program ran; the fixtures copied into this pass's own folder.
`heroes add json --index file://<copy>` over the honest index, the pointer deleted, the line cut, the head of two
(exit 0 each); the same with the kept head of three (exit 2, `older_head`); over a loopback HTTPS server that logs
requests (exit 0), with `_log` moved away (exit 1), the server stopped (exit 0 with the tree, 2 without), a version the log
does not hold (exit 1, `unlogged`); a third signature line (exit 0); a fourth text line (exit 1); a server at two
bytes a second (exit 0 after 206 s) and with inflating bodies (exit 1); `one_stream.py`, `whole_log.py`; a script over the
`use` lines for the faces, the streams and the bundles; `gh issue view`, `gh release view`, `gh api` reads; `curl -sIL` on
eight public addresses, one request each, and a `GET` of three repositories' refs.
