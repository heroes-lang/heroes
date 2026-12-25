# Panel 277, the compiler-engineer

*Passages on how the project keeps its credentials, and on points judged apart from this sitting, are not published.*

Opened 2026-12-24 at 00:49 (`date`). Copy: a detached worktree at `c4edb145c`,
its own compiler built from its seed (`heroes 0.7.0`, `sources
6a6f271f7d98b0d9`). Everything below was run in that copy; the Mac was not
still (load 34 to 37), so no time here is a speed claim. What was not run says
*unrun*. Until the last section, `## Commands`, stands, a verdict here is
provisional.

## Facts, as they came (2026-12-24, 00:46 to 01:05)

**Built so far**: the leaning's item 1 and item 2 for one place, then T3's two
places, in `compiler/fetch/`. Type-checked by the seed's compiler, no error.

- *Sizes*: `runtime/parts/sums.c` already counts the bytes it hashes, so
  `hero_file_sums` answers `<sha384> <sha3-384> <size>` for +3/−2 lines; the
  tree's writer (`compiler/module/fingerprint.hero`, `list_text`) then writes
  them by itself, `heroes.list` and every index listing being that one text.
  `fingerprint.hero` +15/−5, `listing_read.hero` +36/−7, `edited.hero` 4 lines
  (four slices that assumed the name at column 194).
- *Streams*: new `folder_stream.hero`, 135 lines of code with no test or
  comment: 1 module that groups the listing by folder, names the stream, and
  unpacks while holding each file to its line. `index_files.hero` 68 to 82,
  `fetch_pool.hero` 122 to 116.
- *Whole log*: new `log_read.hero`, 106 of code, in place of
  `log_tiles.hero`'s 152; `index_log.hero` 190 to 169, `index_source.hero` 196
  to 171, `made_log.hero` 106 to 88. The client gets SMALLER by 93 lines
  of code by reading all the records: tiles, pointers, inclusion and
  consistency proofs leave it. **The whole of the leaning, counted again at 17:21
  over `compiler/fetch/` and `compiler/module/`, no test and no comment: 10,054
  lines before, 10,112 after, +58**, the streams and the sizes being the rest;
  `wc -l` of `compiler/fetch/` 18,918 to 18,393, most of it the tests of what
  left, and the new tests are still owed.
- *Rebel 0.1.0 packed* (`mkindex.py`, gzip -9): 2,142 files, a listing of
  486,622 bytes with sizes, 466 streams, 13,834,289 bytes in all.
- *The stream's address*: the first 64 digits of the SHA-384 of the folder's
  own listing lines. It does not depend on what the compressor wrote, so two
  machines need not make the same gzip bytes, and a folder no version changed
  is one stream for both: `kit` 3.0.0 after 2.0.0 published 1 new stream of 3.
- *A part, wave by wave* (`waves.py` over the real `use` lines): `strings` 33
  files, 4 streams, 111,207 bytes, 3 waves that ask; `http` 263 files, 44
  streams, 1,099,455 bytes, requests by wave 1, 14, 23, 4, 2; `web` 73 streams,
  2,763,578; `mcp` 97 streams, 3,276,674, 10 waves; over the 115 faces the
  median is 7 waves, the most 10. The listing is asked whole for any part.

## Two places, and a part by git, as code (01:05 to 01:14)

Written in the same copy, type-checked by the seed's compiler, no error; the
runs are below once a slot is free. Lines of code, no test and no comment.

- **Two places and the log's records kept**: +145 lines in 5 files.
  `places.hero` new, 47; `index_log.hero` 169 to 228; `log_read.hero` 106 to
  153; `index_source.hero` 171 to 184; `kept_head.hero` 86 to 65. The kept
  records are what makes it short: *the longest log the run holds proof of,
  the program's own among them* is one rule, 27 cells under one test, and it
  replaces *the newer of two consistent heads*.
- **A version's bytes from any public git**: +94 lines in 2 files,
  `git_part.hero` new, 62, and `index_files.hero` 82 to 114. Of
  `git_source.hero` `blobs` and `folder_of` stand, of `git_batch.hero`
  `written` whole; the tag questions (`ls-remote`, `tag_moved`) are not asked,
  the commit being named. Nothing of `heroes.toml` moves.
- **One fetch for a part does not exist**: which files a face reaches is known
  only by reading them, so it is one `git fetch` a wave (`gitwaves.py`, a
  local forge of mine, git 2.98.0, protocol by `file://`):

| | names alone | then, wave by wave | in all | git fetches | the same by streams, with the listing |
|---|---|---|---|---|---|
| `strings`, Rebel in its own repository | 80,758 | 117,263 | 198,021 | 5 | 111,207 in 4 streams |
| `http`, the same | 80,758 | 1,129,843 | 1,210,601 | 8 | 1,099,455 in 44 streams |
| `web`, the same | 80,758 | 2,789,670 | 2,870,428 | 10 | 2,763,578 in 73 streams |
| `strings`, Rebel inside this repository's tree | 1,140,737 | 117,263 | 1,258,000 | 5 | |
| all of it, its own repository, depth 1 | | | 14,559,122 | 1 | 13,834,289 in 466 streams |
| all of it, this repository, depth 1 | | | 186,049,615 | 1 | |

  The index's listing, 486,622 bytes plain, is asked on top in both routes:
  git's names are SHA-1 and the leaf's sum is over the listing. **So Rebel by
  git wants a repository of its own**, or 1.1 MB of names of ours per install.

## H13, a proxy as Go's in three parts, priced from the code (addendum, 01:08)

**Part a, the ordered list: it is what the +145 lines above are**, 5 files,
and no other module of `compiler/fetch/` moves: `heroes.toml`, the lock and a
placed package's key are made of the catalogue's `index` line, never of the
place that answered. What the two rules cost where the client meets each answer
(`https_get.hero` 107 to 121, `tls_conn.hero` 48, `folder_stream.hero`):

| the place | the client's code today | absence alone (Go's comma) | any failure (Go's pipe) |
|---|---|---|---|
| `404` | `absent` | next | next |
| `403`, `410`, `429`, `5xx` | `unreachable` | **the install stops** | next |
| no name, no answer, a TLS refusal | `unreachable`, 30 s at most | **stops** | next, the 30 s once a run |
| under a byte a second | `unreachable`, after 60 s | **stops** | next |
| other bytes than the listing's | `sum_mismatch` | **stops** | next, and said |
| two bytes a second for ever | none | waits | waits: both rules owe a bound on the whole |

**Any failure.** A free host that has had enough of us answers `429` or `5xx`,
or `403`, and never `404`: under absence alone the second place is not asked in
the one case it exists for. Go needs the comma because its proxy also says *no*
and the bytes of a first use are judged by what the proxy said; here the
signed record is found before a byte is asked, so a place's refusal, silence or
lie can only cost time. The rule costs no line more than the other: it is the
absence of a test. What it owes and I wrote: a place found dead is asked last
for the rest of the run (`places.down`, 12 lines), or every package pays its 30
seconds again.

**Part c, a user's own place**: `places.of` alone, read from one variable as
`fetch/reach.hero` reads `HTTPS_PROXY`: an estimate of 25 to 35 lines in
`places.hero`, a refusal's words, one line told on stderr, one golden. *Unrun.*

**The four questions.**

1. **The copy first, git second.** Git first makes `git` a thing an index
   package needs, which it is not today; asks 5 to 10 fetches in turn, each a
   connection, where streams are asked several at once; and sends every user's
   address to a stranger's host. Git second costs those only on the day ours
   is down.
2. **Any failure**, by the table.
3. **Not owed in 0.8.0.** Nothing signed, listed or locked names a place, so c
   comes in any release. What cannot come later is a's rule, since a 0.8.0
   never learns another. When c comes, the user's list **replaces** ours, as
   `GOPROXY` does: a company that names its copy so that nothing leaves its
   network is betrayed by *asked before the others* the first time its copy
   answers `403`. That is also why c needs no comma and pipe of its own.
4. **In the code, two names, and one of them ours to point elsewhere**: the
   domain is already the indirection a signed file would be. A signed list
   read by 0.8.0 is about 20 lines more (a `place` record of the log), helps
   only where both names are gone and the log is still served by one of them,
   which is never, unless it was read before; so it waits. What must be data
   is H12's, one address a package, since no release can hold it.

## The runs of the leaning, on my client (17:02 to 17:12)

The client is `build/st2`, `sources 0a1d209a1e61db6b`, built from the copy by
the seed's compiler; the logs are signed by the shipped test keys (`trial.hero`,
and `rawlog.hero`, mine, which signs any lines). *Today* is the round's
compiler, `sources 27ee06377fa5f0fc`.

**Whole and part.** `heroes add rebel@0.1.0` over 466 streams, exit 0, and
`diff -r` against `rebel/library/0.1.0/files` says nothing over 2,142 files. A
part `strings`, 33 files, and `http`, 263, by streams; the same two **by git**
from a local forge, one fetch a wave, and `diff -r` of the two trees placed
says nothing. A client that takes a version from any public git, held to the
signed listing, is therefore a thing that runs, for 94 lines.

**Sixteen streams made to harm**, one folder of 200,000 and 5 bytes
(`proto_hostile.hero`; the line is `folder_stream.hero`'s unless said):

| the stream | refused by | bytes written, never past the listing's |
|---|---|---|
| cut in half | the inflate's end | 100,115 |
| bytes after its end | the inflate, a byte where a member may stand | 168,788 |
| a second gzip member with bytes | the limit, the listing's sum of sizes | 168,788 |
| one byte changed | the file's hashes, before the next is opened | 200,000 |
| a byte short; a byte long | the end asked of the last file; the limit | 200,004; 168,788 |
| two files swapped | the first file's hashes | 200,000 |
| 1 GiB of zeros in 1,043,656 bytes | the limit | 196,608 |
| no gzip; empty; a wrong CRC | the inflate | 0; 0; 168,788 |
| a listing whose size is a lie, 100 for 200,000 | the limit | 0 |
| **a listing whose size is a lie, 512 MiB, and a bomb** | the limit | **536,856,296** |
| a size over 512 MiB, or `05` | `listing_read.hero`, no byte asked | 0 |

The last but one is the finding. **Sizes in the listing bound a file and not a
version**: a listing may be 16 MiB, some 80,000 lines, each allowed 512 MiB.
The client owes one line more, a cap on the sum of the sizes (Go's is 500 MiB
for a module's zip, `modfetch`), and only the listing's sizes make that refusal
possible before a byte is asked. Neither is in today's client.

Two things that are not faults: zeros or an empty member after a gzip's end are
taken, so a stream is not one spelling of its bytes; and it need not be, since
the address is made of the lines and the files are hashed one by one.

**The log's records, read whole** (`logcases.py`, ten shapes):

| the index serves | today | mine |
|---|---|---|
| a record of an unknown kind, `state ...`, `place ...` | read past, exit 0: it never sees it | read past, counted in the root, exit 0 |
| `revoked! kit 2.0.0` | never sees it | `head_refused`, *update `heroes`* |
| a version in the log and not in `versions` | **adds the older one, exit 0, no word** | adds the newer: `versions` is not read |
| a withdrawal in the log and no `_withdrawn` file | skips it, and says so | the same |
| two places, the first a record behind | not applicable | goes by the longer, no refusal |
| then only the lagging one answers | **`older_head`, exit 2** | goes by the records kept, exit 0 |
| two heads of one size that differ; a shorter one that is no beginning of the longer | not seen | `split_view`, exit 1 |
| a log rewritten under a program that kept its head | `inconsistent_head` | the same |
| one record changed in the first place's bundle, the second honest | not seen | the second is gone by, and it is said |
| one stream changed at the first place | `sum_mismatch` | the second gives it, and it is said |

**Today's SIGNER over an unknown kind refuses the whole log**: *`state
2026-12-24` is no record this log writes*, exit 1 (`signer/records.hero`,
`entry_of`). So the client's rule is not enough: a signer that adds a kind must
be the first program that knows it, and an older signer stops, which is right
and must be meant.

**And a hole in the rule as I wrote it, found by its third shape**: `withdrawn
kit 2.0.0 because` is read as an unknown kind, so 2.0.0 is added, exit 0. A
known kind that grows a word would go silent in every 0.8.0 left behind. The
rule to write is three sentences: *a kind's own words come first and never
change; words may be added after them and are passed over; a kind or a word that
may not be passed over ends with `!`, and refuses the log.*

**T3, every cell** (`cells.py`, 27 cells, `add` and a pinned `fetch` in each, 54
runs; N is a log of 3 records, M the same and one more, `-` a place that serves
nothing):

```
kept first second | heroes add kit | heroes fetch, kit 2.0.0 pinned, its tree absent
none N     N      | ok 2.0.0                     | ok 2.0.0
none N     M      | ok 3.0.0                     | ok 2.0.0
none N     -      | ok 2.0.0                     | ok 2.0.0
none M     N      | ok 3.0.0                     | ok 2.0.0
none M     M      | ok 3.0.0                     | ok 2.0.0
none M     -      | ok 3.0.0                     | ok 2.0.0
none -     N      | ok 2.0.0                     | ok 2.0.0
none -     M      | ok 3.0.0                     | ok 2.0.0
none -     -      | exit 1 no_log                | exit 1 no_log
N    N     N      | ok 2.0.0                     | ok 2.0.0
N    N     M      | ok 3.0.0                     | ok 2.0.0
N    N     -      | ok 2.0.0                     | ok 2.0.0
N    M     N      | ok 3.0.0                     | ok 2.0.0
N    M     M      | ok 3.0.0                     | ok 2.0.0
N    M     -      | ok 3.0.0                     | ok 2.0.0
N    -     N      | ok 2.0.0                     | ok 2.0.0
N    -     M      | ok 3.0.0                     | ok 2.0.0
N    -     -      | exit 2 unreachable           | exit 1 absent
M    N     N      | ok 3.0.0                     | ok 2.0.0
M    N     M      | ok 3.0.0                     | ok 2.0.0
M    N     -      | ok 3.0.0                     | ok 2.0.0
M    M     N      | ok 3.0.0                     | ok 2.0.0
M    M     M      | ok 3.0.0                     | ok 2.0.0
M    M     -      | ok 3.0.0                     | ok 2.0.0
M    -     N      | ok 3.0.0                     | ok 2.0.0
M    -     M      | ok 3.0.0                     | ok 2.0.0
M    -     -      | exit 2 unreachable           | exit 1 absent
```

No cell refuses a pinned version whose bytes and record are there; the six
refusals are the cells where nobody serves the bytes, or nothing is kept and
nobody answers. *The newer of two consistent heads* is silent on `M - N`, where
today's client refuses (`older_head`, exit 2, run); with the records kept it is
not a case. The proof that an older head is a prefix of the kept one needs the
kept RECORDS, or tiles from the very place that lags, which has only its own:
so C5 as written cannot be built on a kept head alone.

**One place that hangs** (`hang.py`, a server of mine that accepts and says
nothing): both asked at once, `add` ends in 30.1 s, exit 0, one note; a port
nobody listens on, 0.1 s. **With the first place deaf my prototype fails**, 60.2
s and exit 2: `<name>/<version>/compilers` is asked of the first place alone
(`compilers_placed.hero`). So a second place is not only a head and streams: the
record of the releases is a third thing to carry, about 10 lines more, unwritten.
And a program waits for a thread it started (spec § 11), so *together* still
costs the dead one's 30 seconds at every run: with two places the bound of a
connection should come down, `tls_conn.Bounds` being a parameter already.

**At how many records does the whole log cost more?** (`sizecases.py`, `file://`)

| records | bundles, bytes | by `gzip -9` | mine | today |
|---|---|---|---|---|
| 4 | 713 | 426 | 0.2 s | 0.1 s |
| 1,000 | 235,409 | 121,784 | 0.2 s | 0.5 s |
| 10,000 | 2,366,155 | 1,219,711 | 1.3 s | 0.3 s |

One proof reads at most two level-0 tiles and the partial ones above, about 50 KB
at any of these sizes (24,576 a full tile, by arithmetic), so **in bytes the whole
log costs more from about 200 records, in requests never before some 1,000, and
only at a program's first run**: my client keeps the records, and a later run
could ask only the last bundle. The bundles compress to half, being
hexadecimal, if the host is told they are text. This is the price of K8, and it
grows with everybody's versions: at 100,000 records a new program asks 24 MB. It
is right for an index of the project's own packages (3394), and a strangers'
index needs either the signed log cut in one per name, or proofs again. **So the
tiles must go on being served** though no 0.8.0 reads them; that is free, and it
is what lets a 0.9 change its mind.

## The cut in three layers, attacked by the code (point 0)

**A 0.8.0 never updated, five years on.** By the runs above it reads the log
whole, passes over what it does not know, skips what is withdrawn, and refuses
only what ends with `!`. What it never has: a third place, an address moved by
anything but our domain, a word about the date, and the shape of a record that
grew. And it pays for everybody: every name ever published, whole, in each new
program. The items that stand in the wrong layer:

1. **The date does not lose nothing by waiting: it goes to layer two, as a word
   told and never a refusal.** Nobody else can tell the user that the genuine
   head they were shown is last spring's, and a 0.8.0 cannot learn to look.
   What makes it cheap is asking less of it: `state <day>` is appended when a
   head is signed anyway, so nobody is woken to sign one (3395), and `heroes add`
   says *the index's log was last signed on 2026-12-30* where that is more than
   some months back. A clock that is wrong then gives a wrong note and stops
   nothing. Estimates, *unwritten*: the client 20 to 25 lines, the signer's new
   kind 25 (`records.hero`'s variant, `text_of`, `entry_of`; `owed.hero`'s
   push). **Nothing in `compiler/` reads the day today** (grep: only
   `hero_file_clock`, a file clock; TLS judges a certificate's days in the
   system's own code), and that call may be enough.
   The dear form, a refusal past a date, does wait: it asks for a promise of
   how often a person signs. C3, a third key's line, can come any year: a
   checkpoint with a line by a key nobody knows is accepted by today's client
   and by mine, exit 0 (run).
2. **Whether `version` names its commit is not in layer one.** Under *words may
   be added after a kind's own* it can be said later, of the versions to come,
   and for those already logged by a kind of its own. And H12 does not want it
   signed: the sum judges the bytes, so where they stand may be a file of the
   index that changes when a repository moves.
3. **Missing from layer two: a head older than the kept one is not a refusal.**
   It is one today, exit 2, with ONE place that caches (run). It costs the
   kept records, which are also what makes a later run ask only the new ones.
4. **Missing from layer two: a cap on the sum of a version's sizes**, one line,
   run above.
5. **The sizes are fixed twice.** By the first real head for the index's
   versions, and **by the release of 0.8.0 for every git entry**, whose `sum`
   is over the same listing (`fingerprint.hero`): 204 tracked catalogues hold
   a `sum`. It costs no one today: `v0.7.0` wrote `sha256-` sums, and the
   shape of two hashes came on 2026-12-22 and is in no release. After 0.8.0 it
   costs every catalogue in the world.
6. **The CI's sum belongs before the first head, as an act**: a listing made
   wrong is signed for ever, and it is about 25 lines (below).

**The second place is rightly in layer three, for one reason the brief does not
give**: the first address is a domain of ours, so a dead host is replaced
without a new `heroes`. It is hours of outage, never an end. If the domain were
the host's, it would be layer one. Its code is written and measured, +145 lines
and some 10 for `compilers`; I would not put it in 0.8.0.

## The other points of H

**1, the sizes, by file.** The runtime +3/−2 (`parts/sums.c`); the compiler
`fingerprint.hero`, `listing_read.hero`, `edited.hero`; the generator
`listing.hero` (`line_of`, `listed_of`, `NAME_AT`, `SUM_LENGTH` stands) and the
uploader's `download.hero` 205 to 312, which cuts at the same column, about 15
lines, *unwritten*. The fixtures: 141 `list` files under `tests/golden/fetch`,
their 95 signed heads (`fixtures.hero` writes them again), 4 `heroes.list`, 423
files of `tests/golden` holding a `sha3-384-` sum, and spec § 1's three sums.
**A `check` of a Rebel program**: it hashes the placed tree as today
(`placed_tree.hero:55`); the size is counted while hashing, so nothing more is
read, and 11,809 bytes more of listing are hashed. What it could gain, a changed
file told by its size before any hash, is not written.

**2, the same bytes on two machines?** No, and it need not be: the address is
made of the lines. But a deployment that *refuses to change a published path*
must keep the stream already published and never compare the compressor's bytes.

**3, T1.** By the tables above, a folder's stream costs a part 1 to 8 % over a
bundle a face (`csv` 23 %) and asks 4 to 97 requests, in as many waves as the `use` lines
are deep, median 7: the waves, one after another, are its cost and not the
bytes. **The address by the lines holds and is worth its code**, which is 8
lines: a version adds only the folders that changed (`kit` 3.0.0, 1 new stream
of 3), and nothing says where a stream stands. The whole stream beside them is
the one thing I would not build: `add rebel` is one request for 466, at the
price of doubling the bytes stored, and requests are asked several at a time.

**6, the floor.** A constant in `index_keys.hero`, a size and a root, written by
whoever cuts the release after the last head signed; checked by one more size
in the list `log_read.whole` already takes, about 8 lines. In the very first
release it refuses nothing: no genuine head is older. Its place, layer three, is
right.

**`sign` with nothing new** signs nothing today, and may go on so.

**7, the CI's sum.** Each leg already holds it: `build` writes the index into
its scratch folder first (`main.hero`, `written(guarded: false)`), so `l.sum` is
computed on four machines from the commit CI checked out. One line more in
`builds-<leg>`, `sum <sha384> <sha3-384>`, read by `builds.lines_read` and held
to the tree's in `written`: about 25 lines in 3 files, an estimate. Against which
commit: the run's own, and the version's folder has no tag.

**8, the deployment.** Lines of code with no test: of the uploader's 1,709,
**362 stand** (`plan`, `objects`, `heads`, `trial_read`, `credentials`, `aims`),
**941 fall** (`host` 187, `survey` 105, `upload` 41, `lanes` 69, `s3_double`
253, `cases*` 286), and 406 are written again or bent (`download` 164,
`fixture_runs` 92, `fixture_index` 82, `main` 68). New: one module that sends a
manifest, buckets and one `PUT`, and a double of that server: 250 to 350 lines,
an estimate; **the requests to a server of my own were not made: *unrun*.**
*Bytes first, checkpoint last* does not survive and is not needed: the folder
changes whole. **What replaces it is a worse hazard**: today's uploader cannot
delete, and a deployment deletes whatever the folder it is given lacks, so a
machine with half an index breaks every pinned program at once. The refusal owed
before the first deployment: read the log served, take every version's listing,
make each stream's address from its lines, and send nothing if one is missing
from the folder. It can be complete, since the addresses are computed and not
listed: that is a second worth of the address by the lines.

**9, the rivals.** H4 gives the uploader nothing to write and keeps the per-file
client, at 46 whole installs a day. H6, a file at an address made of its hash,
is one line and lifts the ceiling of versions as the streams do, but asks 2,142
requests a `rebel`. C8 is layers one and two, and is what I would ship. **What I
would not build**: the whole stream, a signed file of places, the monitor.

## H12, the bytes from any public git

**(d) Where the address stands.** A file of the index, `<name>/sources`, a line a
version: the git, the commit, the folder. Not the log: an address signed there
is there for ever after its repository moves, and each move costs a person's
signature. Whoever deploys writes it. A lie in it sends the user's `git` to a
host of the liar's choice, and spends their time; it never gives a wrong byte,
each file being held to its line (`git_part.hero`, `wave`), and the listing to
the signed record. That is not nothing: it is a stranger's server talking to the
user's `git`, which the user did not type, where today's git entry is typed.
**(e) The copy**: the generator takes it as it writes the listing, being the
moment it holds the bytes, as folder streams, which is `H`'s form and no second
one. `add` and `fetch` say one note, *`<place>` ...; `<next>` is asked*, printed
in the runs above.

**The two orders.** *Git first*: `git` becomes a thing every index package
needs; one fetch in turn for each wave, 5 to 10 connections where streams go
several at once; the names first, 80 KB for Rebel alone and 1.1 MB inside this
repository; each user's address shown to the package's host; and a repository
that goes takes the installs to the second place for ever, 2 seconds or 30 each.
*The copy first*: nothing of that, until our host is down. **The copy first.**
Its lines are the same 94, plus about 20 for the file of (d), *unwritten*; a
folder inside a repository moves nothing in `heroes.toml`, the catalogue naming
the index and not the git.

## A, how a version reaches the index

**10, the request read in place of `published()`.** Prototyped: a committed
text, one request a line, `<name> <publisher> tree <library>` or `<name>
<publisher> git <address> <tag> <commit> <folder> <version>`. Where each line
lands: `requests.hero` new, 39 lines of code; `packages.hero` +5/−1 (a
`Package` gains `publisher` and `here`); `main.hero` +14/−3, half of it a verb of
mine to run it. Still owed, *unwritten*: `client.hero` 99 and `leg.hero` 80, the
two other readers of `published()`, 4 lines; the refusals' tests.

**Nothing of `git_source.hero` is written again**: the two trees may not use
each other's modules (`.claude/rules/rebel.md`), but the generator is already
handed a compiler, so the prototype runs that compiler's own `heroes add --git`
into a scratch program and takes the tree it placed. Tag, commit, names, blobs
and modes are then judged by the very client a consumer runs. The price: `write`
takes the compiler as a word, which it does not today.

**Run** (17:22 to 17:28): Rebel by `published()` and Rebel by a request, `diff
-r` says nothing over 2,144 files; a tagged git repository of mine by a request,
`wrote tiny 1.0.0`, exit 0, its bytes the repository's by `cmp`; the same with
another commit in the request, refused, exit 2; and that index, signed by the
test keys, read by today's client, `added tiny 1.0.0`, a program using it
printing 42. The door is walked through whole by a package that is not in this
tree, for some 60 lines.

**The publisher's word has to reach the signer, and that is A's one finding for
the first real head.** `write` puts it in the index, a file `<name>/publisher`,
and the signer reads it there: about 15 lines in 2 files, *unwritten*.

**13, a `path` entry in a version published.** A consumer's `add` of such a
version from a `file://` index, by today's client and by mine:
`requirement_refused`, exit 1, *a package fetched by its `version` or `git`
holds no `path`*. So it is a version nobody can ever install, in a log that
takes nothing back. **The generator writes it without a word** (run: `wrote kitp
1.0.0`, exit 0, `heroes.toml` among its files; `written` unguarded, and the
guarded form adds the question of the commit and of the legs, by reading). The
refusal belongs in `written`, before `listed`: about 10 lines and one test,
before the first head.

**11, a verb.** Three shapes, by `.claude/rules/cli-surface.md` line 27, *a new
top-level verb needs a proven overload of an existing one*:

- *an upload*: refused. It overloads nothing, needs a service that never sleeps
  and a secret in a publisher's hands, and the net cannot test it against a
  `file://` index, as 3349 says itself.
- *a pointer sent*: refused for now. What it sends is one line of text that a
  pull request carries, two programs that already compose: line 27's own
  *nothing*.
- *a check that sends nothing*: the only one with a question of its own, *would
  the index take this folder?*, and the only one the net can test whole, from a
  folder. But the generator's `write` answers it for the project's packages, and
  no stranger is served by this milestone. If it comes, it is a flag of what
  reads a package already and not an 18th row (17 today, counted).

274's 250 to 400 lines are for the first; the third I would put at 120, an
estimate.

**12, the six steps.** One word that runs 3 and 4 is a gain: it fetches the
legs' records and writes the folder, and changes nothing outside this machine.
One word that runs 3 to 6 is a hazard: it would put a person's two acts, the
signature and what the world is served, behind one key press, and R12 keeps the
signer apart so that the program with the network is never the program with the
keys. A page holding the six in order is
owed either way; the brief's writer found none.

**14, does a service that runs alone fall to 3395?** Only its last step. A
person's act is asked at every signature, not at every version, so a service may
read requests, fetch, check, build and queue, and a person signs one head for all
that is queued. What falls is *publishes alone*: with one head a day the index is
a day late, and that is the price, said. A second log signed by a machine's key
does not escape it: a client that believes it believes the machine.

**And without `git` on the PATH** (run): `heroes add` from an index works, today's
client and mine, exit 0; by git it is `no_git`, exit 2. So *git first* is a new
thing asked of every machine.

## Verdicts

None of this is a construct of the language: the lexer, the checker, the
descriptors, ownership and the emitter are not touched, by any route here. It is
all the tool, `compiler/fetch/`, 18,918 lines in 68 files, tests included. **No
veto: neither ground of mine is met.**

### H, on K

- `verdict`: **object**, to the cut and not to the parts. Layer one: approve the
  sizes and the publisher's word; the commit does not belong there. Layer two:
  approve; the log read whole, the streams, the record before any byte and the
  unknown kind are built and run, the redirect rule, the lowest rate and
  `compilers` are only read; four things are missing from it, the kept
  records with an older head no refusal, a cap on a version's sizes, *words may
  be added, `!` may not be passed over*, and the date as a word told. Layer
  three: the second place, the floor and the monitor are right there; the date
  is not, and the CI's sum is an act owed before the first head.
- `section`: design.md §1.1 and §1.12. Nothing in design.md speaks of an index's
  log or of a client that is never updated; that ground is this sitting's own
  and I invent no section for it.
- `implementation_cost`: written and run. The one-place leaning is +58 lines of
  code net (10,054 to 10,112 over `compiler/fetch/` and `compiler/module/`): the
  whole log −93 (`log_tiles.hero` −152, `index_log.hero` 190 to 169,
  `index_source.hero` 196 to 171, `log_read.hero` +106), the streams and sizes
  the rest (`folder_stream.hero` +135, `listing_read.hero` 62 to 81,
  `index_files.hero` 68 to 82, `fetch_pool.hero` 122 to 116); `runtime/parts/sums.c` +3/−2. Two places and
  the kept records +145. Owed beside: the generator's streams and sizes, the
  uploader's column, 141 listings and 95 signed heads of the fixtures.
- `needed_for_self_hosting`: no.
- `argument`: Reading the whole log makes the client smaller. What is wrong is where the cut puts what a
  0.8.0 left behind can never learn. It would refuse a genuine head for being a
  cache's minutes old, pass over a withdrawal that grew a word, unpack a listing
  of 80,000 lines at 512 MiB each, and never say that the head it was shown is
  last spring's. Each is one to twenty-five lines now and unreachable later. The
  second place is the reverse: +145 lines, and our domain lets us replace the
  first from outside. And the whole log costs a new program 24 MB at 100,000
  records: right for our packages, wrong for everybody's.
- `prediction`: at the tag of M-delivered-toolchain, if layers one and two land
  with one place, `compiler/fetch/` and `compiler/module/` hold at most 150 lines
  of code more than the 10,054 of `c4edb145c`, no test and no comment, and
  `log_tiles.hero` is gone; past 250 if the second place lands with them.
- `condition`: I approve the cut once the older head, the cap, the added words
  and the date's word stand in layer two and the commit leaves layer one. I turn
  against reading the whole log if this index is to take strangers' packages
  before a 0.9 can replace the client.

### H12, the bytes from any public git (and H13 beside it)

- `verdict`: **object** to git first; **approve** git as a later second place of
  the bytes, the copy of ours first. H13: part a approved, by any failure; b is
  the copy H already makes; c later, and it replaces our list.
- `section`: design.md §1.12 for the order; the rest as above.
- `implementation_cost`: 94 lines in 2 files, written and run (`git_part.hero`
  62, `index_files.hero` +32), about 20 more for the address's file, *unwritten*.
  Part c, 25 to 35, *unwritten*.
- `needed_for_self_hosting`: no.
- `argument`: It runs, and gives the same bytes. But *a part's two fetches* is
  one fetch a wave, 5 to 10 in turn; git must be on every machine, which an index
  does not ask today; Rebel in this repository costs 1.1 MB of names before a
  byte; and the user's `git` speaks to a host the index chose. As a place asked
  when ours is silent, all that is paid on one bad day, and its worth is real:
  it exists already for each package and nobody has to keep it alike. The
  author's question, *why not any public git*, has a good answer: any, and
  second.
- `prediction`: with git second, `heroes add rebel` on a machine with no git
  exits 0 whenever our host answers, and the `fetch` form holds that case at the
  milestone's tag.
- `condition`: git first, if the free hosts are measured to stop us in a normal
  month, or if a stated closure per face makes it one fetch.

### A, how a version reaches the index

- `verdict`: **approve** A1, A2 and A3.
- `section`: design.md §1.1; `.claude/rules/cli-surface.md` line 27 for A3.
- `implementation_cost`: `requests.hero` 39 lines, `packages.hero` +5,
  `main.hero` +14, prototyped; the publisher's file 15, R6's refusal 10, the two
  other readers 4, *unwritten*.
- `needed_for_self_hosting`: no.
- `argument`: A request a program reads costs 60 lines because the client a
  consumer runs already judges a git tree, and the generator can run it. The
  strongest thing against it is what it does not carry: the publisher's word has
  to reach the signer. That is settled before the first real head or never.
- `prediction`: at the first real head, `grep -c PUBLISHER
  rebel/generators/package_index/signer/owed.hero` is 0.
- `condition`: I turn if a stranger's request must be served in this milestone:
  then the check on a request, not the request, is the work.

**What of A must be settled before the first real head**: the publisher's word
and the road it takes to the signer; the refusal of a `path` entry; the four
legs' sums equal. **Before 0.8.0**: nothing of A. The client reads no request.

## What is unrun, or not done

- **The compiler's own tests over the copy were not run**, and some fail by
  construction: `made_index.hero` still writes loose files, and the tests of
  `listing_read`, `fingerprint` and `kept_head` hold today's shapes. What is
  claimed rests on the runs above.
- No time and no count of requests against a server that speaks TLS: every
  install here is over `file://`, the two hanging servers aside. T1's seconds
  are *unrun*.
- The deployment's requests to a server of mine; `compilers` from the second
  place; H13's part c; the file of (d); the publisher's file; the date; the
  floor; the CI's sum: *unwritten*, their lines estimates.
- Linux and Windows. A real host. `write` with its guards on.

## Commands

All in the copy, 2026-12-24. `NX` is the runner that keeps a crash from the
desk, always the first word, `timeout` inside it; `st2` the prototype's client.

| what it settled | the command | exit |
|---|---|---|
| the prototype type-checks | `NX timeout 150 build/seedc check compiler/main.hero` | 0 |
| the client is built | `NX timeout 900 build/seedc build compiler/main.hero -o build/st2` | 0 |
| Rebel whole by streams | `st2 add rebel@0.1.0 --index file://../idx`, then `diff -r` | 0, 0 |
| a part by streams, and by git | `st2 fetch`, the second with `HEROES_PROTO_GIT`, then `diff -r` of the two | 0, 0 |
| sixteen hostile streams | `build/hostile <list> <stream> <tree>` over `build/tools/hostile.py`'s files | 0, each refusal printed |
| ten shapes of the log | `python3 -I build/tools/logcases.py` | 0, each verb's exit in the table |
| today's client and signer over them | `oldcases.py`, `oldcases2.py`, `CLIENT` the round's compiler; `build/trial <index>` | 0; the signer 1 |
| 27 cells of two places | `python3 -I build/tools/cells.py` | 0 |
| a deaf place, a closed port | `python3 -I build/tools/hang.py` | 0; the verbs 0, 0, 2 |
| 4, 1,000 and 10,000 records | `python3 -I build/tools/sizecases.py` | 0 |
| bytes by git, wave by wave | `python3 -I build/tools/gitwaves.py <repository> <folder> <tree> strings json http web` | 0 |
| waves and streams of every face | `python3 -I build/tools/waves.py <tree> strings json http web mcp` | 0 |
| a third signature line | a line appended to a checkpoint, `add kit@1.0.0`, both clients | 0, 0 |
| no `git` on the PATH | `PATH=<a folder with timeout alone> ... add kit@1.0.0`, both clients; `fetch` by git | 0, 0; 2 |
| a `path` entry published | `add kit --index ...`, both clients; `build/pindex plain <index> <request>` | 1, 1; 0 |
| the request in place of `published()` | `build/pindex plain a`, `plain b build/requests-1 st2`, `diff -r a b` | 0, 0, 0 |
| a git repository by a request | `build/pindex3 plain c build/requests-5 st2`, `cmp`, `build/trial c`, today's `add tiny` and `build` | 0 each |
| another commit in the request | `build/pindex3 plain d build/requests-6 st2` | 2 |
| lines of code | `sed '/^## Tests/q'`, no comment, `grep -c .`, over `compiler/fetch/` and `compiler/module/` | 0 |
| what `v0.7.0` wrote | `git show v0.7.0:compiler/module/sums.hero`, `git log -S'sha3-384-'` | 0 |
