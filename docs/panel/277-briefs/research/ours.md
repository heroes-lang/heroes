# Can the index hold only metadata, and the packages' bytes come from a free host?

What our own tree says, for the sitting 277. Read on branch `r-dt-next` at `ec62f46f2`, 2026-12-23, written that
evening from 23:46 (`date`). Paths are relative to the repository. Three words are used strictly: **measured** (a
command was run for this report), **read** (from the code or a record, line given), **INFERENCE** (neither).
Nothing was built, no `heroes` binary was run, and GitHub was only read.

## The answer in short

- **Yes, as far as integrity goes.** `<sum>` is taken over a listing of each file's own two hashes and its name,
  never over an archive. The signed log commits to that `<sum>`. So changed bytes from any host are refused before
  anything is placed (§ 2).
- **What a second host can still do is refuse.** It can delete, rate-limit or be down. Integrity is the hash's;
  availability is whoever holds the bytes.
- **Metadata only means losing the per-file layout.** `heroes add rebel` makes 2,150 requests today. With one archive
  it makes about 11. A program that takes only `rebel/strings` pays 13.8 MB in place of 479 KB.
- **The client lacks one thing**: a tar reader (or a simpler bundle's). Inflate, HTTPS, redirects to another host and
  bounds are already in.
- **A route the question did not list (R4, § 6)**: one archive fits under the 25 MiB a file that Cloudflare Pages
  allows, so the same free static host could hold the metadata and the archive, with no second host.

## 1. The layout, and what a client requests

### The files

| address under the index | what it holds | read by a client |
|---|---|---|
| `<name>/versions` | one `<version> <sum>` a line | yes, `compiler/fetch/index_source.hero:8` |
| `<name>/<version>/list` | the listing `sum` is taken over | yes, `:9` |
| `<name>/<version>/files/<path>` | each file at its own address | yes, `:10` |
| `<name>/<version>/compilers` | which releases check this version | yes, `compiler/fetch/checked_by.hero:1-12` |
| `_log/checkpoint` | the signed head | yes, `compiler/fetch/log_tiles.hero:7-9` |
| `_log/leaf/<64 hex>` | where a record stands in the log | yes, `index_log.hero:135-136` |
| `_log/tile/<L>/<N>[.p/<W>]` | the log's hashes | yes, `log_tiles.hero:7-9` |
| `_log/tile/entries/...`, `<name>/<version>/_builds`, `<name>/_withdrawn` | the records' text, the legs' builds, the withdrawals | no |

The address is compiled in: `HEROES_INDEX = "https://index.heroes-lang.org"` (`index_source.hero:52-53`).

### `heroes add rebel`, in order

New program, no version written, a log of 2 to 256 records. **Read from the code, not from a server's log.**

| # | request | where |
|---|---|---|
| 1 | `/rebel/versions` | `index_source.hero:73-117`, called at `add_wanted.hero:293` |
| 2 | `/_log/checkpoint` | `checked_by.hero:90`, `index_log.hero:114-115` |
| 3 | `/_log/leaf/<hash of "withdrawn rebel 0.1.0">`, whose good answer is `404` | `index_log.hero:143-149` |
| 4 | `/rebel/0.1.0/compilers` | `checked_by.hero:94`, `:213-227` |
| 5 | `/rebel/0.1.0/list` | `index_source.hero:217-220` |
| 6 | N times `/rebel/0.1.0/files/<path>`, up to 8 at once | `index_files.hero:109-124`, the address at `:116` |
| 7 | `/_log/leaf/<hash of "version rebel 0.1.0 <sum>">` | `index_log.hero:71-89` |
| 8 | `/_log/tile/0/000.p/<size>` | `log_tiles.hero`, `stored_hash` |
| 9 | `/rebel/0.1.0/compilers`, a second time | `build_list.hero:91`, `placing.hero:65-68`, `compilers_placed.hero:59-107` |

`heroes fetch` of an entry already written asks for `list`, the files, `checkpoint`, one leaf, one tile and `compilers`.
A program that kept an older head also asks for the tiles of the consistency proof.

| run | requests | Rebel 0.1.0, N = 2,142 | connections |
|---|---|---|---|
| `heroes add rebel` | N + 8 | **2,150** | 8 single-use, and up to 8 pooled: up to 16 |
| `heroes fetch`, whole | N + 5 | **2,147** | 5 and up to 8: up to 13 |
| `heroes fetch`, `packages = ["strings"]` | 33 + 5 | 38 | up to 13 |
| `heroes fetch`, `packages = ["json"]` | 59 + 5 | 64 | up to 13 |

The connections: `transport.got` opens and closes a session for each metadata file (`transport.hero:67-71`); the files go
through `fetch_pool` with `WORKERS` 8 (`fetch_pool.hero:43-44`), each worker keeping its own.

**When only some packages are named** (`packages = [...]`, `index_files.hero:65-93`, `closure.hero`), the client asks for
the named modules and all they reach, in waves. Measured with a script over the tree's `use` lines, not with the
compiler:

| face | files | waves | bytes |
|---|---|---|---|
| `strings` | 33 | 4 | 478,605 |
| `json` | 59 | 7 | 797,999 |
| `csv` | 82 | 6 | 1,119,867 |
| `http` | 263 | 7 | 4,493,429 |
| `web` | 471 | 9 | 11,100,424 |
| `mcp`, the largest | 592 | 10 | about 13.3 MB |

Over the 115 top-level faces the median is 155 files. `heroes add rebel` always takes the version whole;
`heroes add rebel/csv` needs the entry already in the catalogue (`add_package.hero`, defect 2612).

**A second program on the same machine fetches everything again.** There is no store: trees live in each program's
`heroes.packages/`, and panel 235's R7 (its lines 635 to 651) says *"no user cache folder is read and no lock between two
programs is needed"*. In one program, a tree already placed is kept.

**What a request costs** (panel 270, lines 108 and 109, not run again): on loopback, 4.12 s file by file against 0.38 s
for one archive; on the real host 49 to 104 ms a request on one reused connection.

## 2. What the leaf commits to: the fact it all rests on

The leaf, `compiler/fetch/index_log.hero:62-63`:

```
function record_of(name: str, version: str, sum: str) -> str
    return "version " + name + " " + version + " " + sum + "\n"
```

`<sum>` is `sha384-<hex> sha3-384-<hex>`, both over the same text, the listing (`compiler/module/fingerprint.hero:72-74`).
The listing is one line per file, `<sha384> <sha3-384>  <name>`, in the order of the names (`fingerprint.hero:120-141`):

```
        sum = hero_file_sums(path: (base + "/" + name).cstr(), status: @status)
        ...
        lines @ lines.push(sum + "  " + name + "\n")
```

**So it is each file's hash in a listing, and no archive's bytes.** Measured: a script of mine that builds the listing
that way over an index already on disk gave exactly the `sum` on that index's `versions` line. Panel 235 took this from
Go and quotes it (its line 840): *"the `.zip` file itself is not hashed, so file order, compression, alignment, and
metadata don't affect the hash"*.

**Bytes from any host are caught if changed, at four places:**

1. the listing against the catalogue's `sum`, before any file is asked for (`index_source.hero:254-259`):
   ```
       got = fingerprint.sum_of(listing)

       if got != sum
           return fail(
               code: "sum_mismatch",
   ```
2. each file against its line, as it lands (`fetch_pool.hero:210-213`):
   ```
       sum = hero_file_sums(path: job.into.cstr(), status: @status)

       if status != HERO_OS_OK || sum != job.sum
           return fail(code: "sum_mismatch", msg: job.mismatch)
   ```
3. the whole staged tree, read back from the disk, before it is moved into place (`staging.hero:141-153`):
   ```
       got = fingerprint.of(s.tree)
       ...
       if got.must() != sum
   ```
   An extra file, a missing one or a renamed one changes this sum too;
4. the record itself, proved a leaf of the signed head, else `unlogged` (`index_log.hero:71-89`, `:162-170`).

Every later build checks the placed tree again (panel 274, R3). `index_source.hero:449-481` tests a file changed on the
index: it is named and nothing is placed. A git entry already uses the same `sum` over a tree that comes from any git
host (`add_wanted.hero:221`), so the property is in use today.

**What the `sum` does not cover:**

- file modes and empty folders;
- the `compilers` record, vouched for by TLS alone (`checked_by.hero:10-13`);
- a version the host hides from `versions`, or a withdrawal mark it answers `404` for;
- **availability**. A host can stop an install; it cannot change one.

So the names, the hashes and the log have to stay on a host we answer for, and the bytes do not.

## 3. What the client already has

| needed for one archive | there today | where |
|---|---|---|
| a decompressor | **yes**, inflate and gzip, with a limit on the output | `compiler/fetch/inflate.hero:84-85`, 423 lines and 14 modules in `inflate/internal/` |
| a tar or zip reader | **no**, in neither `compiler/` nor `runtime/` | Rebel has both: `rebel/library/0.1.0/files/archive/internal/`, tar 1,102 lines over six modules with their tests |
| a redirect to another host | **yes, followed**: `https://` only, five at most | `https_get.hero:10-11`, `:61-62`, `:92-119`; `https_place.hero:30-49` |
| size bounds | yes: a text 16 MiB, a file 512 MiB, bytes on the wire bounded apart | `index_source.hero:57-58`, `index_files.hero:33-34`, `body_file.hero:7-15` |
| narrowing a whole tree to a part | yes, git entries use it | `closure.hero`, `narrowed` |

- The inflate is used today only for a body the host sent with `Content-Encoding: gzip`. It was copied in from Rebel by the
  author's answer *4c* (panel 270, lines 473 to 483), which already says of an archive: *"with the inflate in, it costs a
  tar reader"*.
- **The redirect rule was decided by panel 270's R1, condition 1** (lines 179 to 181), keeping what `curl` was told before.
  Only `404` means absent; `403` and `410` are refused (`https_get.hero:103-114`).
- **GitHub's releases fit these bounds. Measured with `curl` over HTTP/1.1, not with our client**: a public release asset
  answers `302` to another host with a `Location` of 937 bytes and a query, then `200`,
  `application/octet-stream`, a `Content-Length` and no `Content-Encoding`. That is one redirect and two connections. A
  missing asset answers `404`. Our line limit is 8,192 bytes (`http_head.hero:35-40`).
- **Git sources** (`git_source.hero:82-118`) run the machine's own `git`: `ls-remote`, a fetch of the tag at depth 1,
  `ls-tree`, one `cat-file --batch`. `git` is needed for a git entry (`transport.hero:153-157`) and not for an index
  entry. Only `https` and `file` are accepted (`git_given.hero:25-42`). It reads the committed blobs because a repository's
  `.gitattributes` changes both a checkout and `git archive` (`git_source.hero:11-15`). It takes the repository's whole
  tree: an entry names no folder inside it (`docs/roadmap/milestones/M-package-index.md:73-75`).

## 4. The decisions that made the present shape

| date | what | reason written | where |
|---|---|---|---|
| 2026-11-07 | each file at its own address | the first client needs `curl` alone: *"no `git`, no `tar`, no zip and no zlib"*; JSR's shape | `docs/panel/235-reports/ffi-pragmatist.md:249-253`; `index_source.hero:12-20` |
| 2026-11-07 | `sum` over a listing (R6); no store shared by programs (R7); a static index, no signing at first (R20) | an archive's own hash *"verifies no git source"* and changes with whoever packs it | panel 235, lines 612-651, 798-804; the same report, lines 281-295 |
| 2026-11-17 | the index is written in Heroes with Rebel, static half first, then the service that publishes | below | `M-package-index.md:44-52` |
| 2026-11-23 | the author's variant: hold no files, *"only a pointer, a sort of link"* | none decided; its price is written: it keeps integrity and *"gives up its availability"* | `M-package-index.md:60-84` |
| 2026-12-10 | panel 270 R3: one address per file is *"a written choice"* | a face fetches 34 files of 2,139; the protocol and its goldens stay; no unpacker in the compiler | panel 270, lines 268-297 |
| 2026-12-10 | R2 refuses a forge's archive and a forge's raw endpoints, for git entries | *"an unpacker"*; *"an API, rate limited"*. *"None was built"* | panel 270, lines 257-266 |
| 2026-12-20 | the host is Cloudflare R2 | below | issue 3224 |
| 2026-12-22 | the log, the keys, a signer apart; our own packages alone in this milestone | | panel 274; issues 3394, 3395 |

**The recorded alternative.** Panel 270 kept *"one archive per version, 10.8 times faster"* for the author to choose
(lines 294 to 297). Its reason against it, *"an unpacker nobody built"*, is corrected in the same file (lines 484 to 490):
false of the project, since Rebel carries both. The historian's prediction, at least five times faster on the real host,
is still to be scored.

**Why R2** (the author's answer on 3224): publishing adds objects, while each deployment of Cloudflare Pages or GitHub Pages
replaces the whole site; no file ceiling, while Pages Free holds 20,000 files, about nine Rebel versions; no charge for
traffic, and 10 GB free, about 190 versions.

**What was said of GitHub as a host**: that answer alone, about GitHub Pages: 1 GB a site, about nineteen versions, and its
limits page, *"not intended for or allowed to be used as a free web-hosting service"*. **No record weighs GitHub Releases
as a place for the bytes** (searched: the panels, `docs/records/`, `docs/roadmap/`, `docs/platforms/`, issues 3223, 3224,
3225, 3349, 3394 and 3395).

**Why the domain is ours**: no sentence gives a reason. What stands is its effect: 3224 says the index can move host
*"at the same address, which no compiler sees"*, and the log's origin is that name (3394), so a head signed under another
name would not verify.

### The refusal of 2026-11-17

The question was *"after the package manager and the web framework, should we make a site that acts as the Heroes package
repository?"*. Of three choices the author took the index written in Heroes with Rebel, *"the first large public
application the library carries"*, *"its static half first"*, *"then the service that publishes (uploads, who holds a
name, what a withdrawn version does)"*. Then: *"Refused: a static index alone with publishing left to git and a request by
hand, and leaving the row as it stood."* (`M-package-index.md:44-52`.)

**No reason is written**, neither there nor in the commit that entered it (33b15c021). What can be read is what was
preferred: a service that settles uploads, names and withdrawals, and an application that shows Rebel. **The words are
about how a version is published, not about where its bytes stand**, so this question does not collide with them. Six
days later the author's own variant asked for pointers.

## 5. The sizes

Measured 2026-12-23. The archives were written beside this file and deleted.

| Rebel 0.1.0, `rebel/library/0.1.0/files` | |
|---|---|
| files | **2,142** (1,955 `.hero`, 187 `.ledger`) |
| bytes | **52,167,538**; the largest 4,577,465; the median 10,060 |
| `.tar.gz`, level 6 / 9 | 13,890,528 / **13,791,866** |
| `.zip`, level 6 / 9 | 14,899,229 / **14,819,279** |
| each file gzipped alone, level 6 | 14,585,118 |

| the metadata of that version | bytes |
|---|---|
| `list` | **474,813** (258,278 gzipped) |
| `_log/checkpoint` | about 7,470 |
| one line of `versions` | 216 |
| `compilers` | 14 |
| a leaf's pointer / a record in a tile | 2 / 96 |

**In all 9 files and about 483 KB**, 98% of it the listing: `versions`, `list`, `compilers`, `_builds`, `checkpoint`, two
pointers and two tiles. The sum is composed from its parts, since no signed index of Rebel is on this disk. A further
version adds about 6 files and 475 KB.

INFERENCE from those: 20,000 files would hold about 3,300 versions of metadata, and 1 GB about 2,100, where the present
layout holds about nine and nineteen. On R2, 10 million free reads a month are about 4,650 whole adds today, and over a
million at 9 reads each.

## 6. The routes, module by module

Line and module counts are estimates; nothing was built. `tests/golden/fetch` holds **155 cases**: 98 carry an index of
their own in `idx/`, 97 of them a listing with its files, 7 run over HTTPS, and 9 print a listing's or a file's refusal
(counted by `grep` and `find`).

### R1. Metadata on a free static host, one archive per version on a GitHub release

**One correction to the route as asked: the listing cannot name the archive's address.** The listing is the text `sum` is
taken over. An address in it would be signed for ever, could never move to another host, and could not be rebuilt from the
placed tree, so `staging.hero:148` would refuse every install. It needs a file of its own, say
`<name>/<version>/archive`: one line per place, an address and a size, several lines being mirrors. TLS alone vouches for
it, as for `compilers`, and that is enough: a wrong address can only end in a refusal. The leaf, the `sum`, the catalogue
and the specification do not change.

| part | modules |
|---|---|
| client, changed | `index_source` (reads the new file), `index_files` (the whole branch, `:66-67`, becomes one download and an unpack; a part goes through `closure.narrowed`), `made_index` and perhaps `loopback` for the tests: **3 or 4** |
| client, new | the unpacker, which writes only names the listing holds, refuses links, doubles and extras, and bounds its output; 4 to 6 tar modules copied from Rebel: **5 to 7** |
| transport, log, sums | **0** |
| generator | `main`, `served`, `client`, and a writer of an archive whose bytes repeat: **about 4** |
| uploader | `objects`, `plan`, `survey`, `download`, and a step that attaches the archive before `versions` names it: **about 5** |
| goldens | **0** if per-file stays as the fallback, with a few new cases; **97 or 98** fixtures move if per-file is dropped |

- `heroes add rebel` becomes about **11 requests**: 8 of metadata, the new file, and 2 for the archive with its redirect.
- A part costs the whole archive, 13.8 MB. Metadata only and a cheap part cannot both be had.
- `.claude/rules/records.md` § Release tags bears on it: *"nothing else starts with `v`"*, and *"a release carries one
  binary, Windows'"*. A release holding a package needs a tag of its own shape and the author's word.
- **A shorter form, unbuilt**: a bundle that is the files' bytes one after another in the listing's order, with their
  lengths, gzipped. The names come from the checked listing alone, so there is no tar reader, no link and no name to
  refuse. Its price is a format of our own that no other tool opens.

### R2. The bytes from the author's own GitHub tag

| form | client | what stands against it |
|---|---|---|
| (a) `git` | built; needs a folder inside a repository, so the catalogue's form and spec § 1 | `git` on every consumer's machine, which panel 270's R2 removed |
| (b) GitHub's source archive | a tar reader, the archive's top folder, a folder inside it: about 6 to 8 modules | `.gitattributes` can change the archive's bytes, and the hashes then refuse an honest package |
| (c) GitHub's raw address per file, at a commit | the smallest, the base at `index_files.hero:116`: 2 or 3 modules | still N requests, on endpoints panel 270 refused as rate limited |

Each needs a new metadata file with the address and the commit, as R1 does. A moved tag is caught. **All three lose
availability**: a repository deleted, renamed or made private ends every new fetch, the price written on 2026-11-23.
Goldens: as R1, plus new cases.

### R3. The present layout on a free static host

Client **0** modules, goldens **0**. The uploader (18 modules, 3,797 lines, written for S3) is replaced by a deployment. The
ceilings return, about nine versions on Pages Free and nineteen on GitHub Pages, and an add stays at 2,150 requests. So it
is free for about nine versions and not for ever.

### R4. Not listed in the question: the archive beside the metadata, on the same free static host

Panel 270's `270-briefs/measurements/E1.md` read, on 2026-12-09, a limit of 25 MiB a file and 20,000 files on Pages Free.
Rebel's archive is 13.2 MiB. The client's work is R1's; the uploader's is R3's. There is no second host, no release tag
and no redirect. Its limits: a package over 25 MiB compressed, one deployment replacing the whole site (3224's first
reason, still true), and whether Pages caps a site's total bytes, which I did not find written.

### What a free static host must also do

Read from the generator's own rules and the site's measurements, and easy to miss:

- **answer `404` for what is not there.** Request 3 depends on it. Cloudflare Pages without a `404.html` answers every
  unknown path with the home page at `200` (`site/README.md:118`, measured there). The client would then refuse every
  install, since the answer is no place in a log (`index_log.hero:147-157`): safe, and broken;
- **let us set `no-store`** on `checkpoint`, `versions` and `compilers`. `uploader/objects.hero:18-33` says what a stale one
  does: an install refused as `older_head` or `unlogged`. Cloudflare Pages reads a `_headers` file (`site/README.md:18`).
  GitHub's own Pages site answered `cache-control: max-age=600` tonight (one `curl`); whether a site can change that I did
  not find out;
- **serve names that start with `_`** (`_log`), a question for GitHub Pages, unrun.

### The smallest change that makes a version one download

The new file `<name>/<version>/archive`, read by `index_source.hero`; an unpacker, with a tar reader copied from Rebel or
the bundle above; and the whole branch of `index_files.placed` (`index_files.hero:66-67`). The inflate, the redirects, the
bounds, the leaf, the `sum`, the catalogue and the specification stay as they are, and per-file stays for a part and for
`file://`, so no golden moves. **Dropping the per-file files from the index is a second and separate choice**, and it is
the one that makes the index metadata only. The index has never been served, so both are free to choose before the release
that first reads it, and not after.

## 7. The 277 brief: what this overturns or extends

`docs/panel/277-briefs/00-shared.md` at `7c26a0042`.

| lines | the sentence | effect |
|---|---|---|
| 20-22, A1 | *"the generator copies the bytes in, so the index stays the files a static host serves"* | **overturned** by R2; **amended** by R1, whose bytes go to a release of ours; kept by R4 |
| 52-54 | the author's variant of 2026-11-23, a pointer and no files | **reopened**, now for the consumer's download and not only for the publisher's request |
| 59-61 | panel 270's R3, *"one address per file"* | **overturned** for a whole version by R1 and R4 |
| 93-104 | the six steps | **extended**: step 4 also writes the archive; R1 adds a step before 6 that attaches it; step 6 changes with the host |
| 119-121 | a git entry names no folder inside the repository | becomes a **need** of R2 |
| 131-132 | an index adds *"bytes that outlive the repository"* | **false** under R2; true under R1 while our release stands |
| 164-166 | *"The generator copies the bytes, so a deleted repository or a moved tag breaks no build"* | kept by R1 and R4, **overturned** by R2 |
| 169 | *"it leans on one forge"* | **extended** from publishing to every download, under R1 and R2 |
| 187-190, Q1 and Q2 | the route and the request's fields | **extended**: where the bytes go, and the tag a package's release carries |
| 203-207, Q5 | the refusal of 2026-11-17 | **narrowed**: it speaks of publishing; hosting is a separate question |
| 207-208, Q6 | *"what happens when the repository behind a name is gone"* | **extended** under R2: it becomes every consumer's failure |

The brief says nothing of what hosting costs, so the cost is a new question for half A. A2, A3 and all of half B are
untouched. Panel 274's log, keys and signer are untouched under every route.

## 8. What I could not verify

- **The request and connection counts** are read from the code. No server's log was read.
- **Our own client has never fetched from a GitHub release.** Only `curl` was tried, on another project's asset.
- **The limits and terms** of Pages, GitHub Pages and R2 are the records' readings of 2026-12-09 and 2026-12-20, not read
  again tonight. Not found in our records: GitHub's limits on a release asset's size and traffic, its rate limits on raw
  files, whether its terms allow this use, and whether R2 can ever send a bill past its free tier.
- **"Nothing, ever" cannot be shown from here.** Every free tier is a company's present offer. The domain is paid for
  already by the site; no record of its yearly cost was found.
- **Whether R2 or Pages compresses the listing** in transit, a question 3224 left to its trial, which has not run.
- **The author's reason for the refusal of 2026-11-17**: none is written, and I give none.
- **Every line and module estimate in § 6**, and the bundle form: nothing was built.
- **Whether one archive's bytes repeat** on another machine. The `sum` does not need it; a mirror's check by hand would.
- **The metadata's total** for a signed Rebel index, composed from its parts.
- **The face counts** come from my script over the `use` lines, not from `closure.hero` run.
