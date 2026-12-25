# The package index: a design review, before anything is built

Written 2026-12-24, the clock read 00:11 CET as this file was first saved. Defensive review of our
own design. Nothing was built, published, committed or sent to a live host.

*Passages on how the project keeps its credentials, and on points judged apart from this sitting, are not published.*

**How to read the claims.** *Run* means I ran it here and read the result.
*Read* means I read the code or the page and did not run it. *Unverified* means
neither. Code lines are of the tree `r-dt-next` at `b6ddc6399`. Runs used the
compiler already built there (`build/gate-c2/stage3`, `heroes 0.7.0`, sources
`27ee06377fa5f0fc`) on macOS, against copies of the golden indexes and a server
on this machine's own loopback address. **Linux and Windows: nothing was run.**
Web pages were read through a page reader that returns extracts, so a quotation
is as it returned it, not compared with the page's source.

## 1. Verdict

**The bytes are safe and the news is not.** No single party named in the brief,
nor Cloudflare, GitHub, the DNS zone and the network all together, can make a
client accept altered bytes for a version the log signs. But the client asks the
log only *"is this record there?"* and never *"what is there?"*, so a host can
hide a withdrawal or a new version under the genuine, newest signed head. That
works today, silently, exit 0, even against a program that had already kept that
head (runs 1 to 3).

The general shape (listing, log, two signature families) is right. Two parts of
the proposal are not:

1. **The second place copies the wrong thing.** It duplicates the archive, which
   the hash already protects wherever it comes from, and leaves on one host the
   only thing a host can lie about: which head is newest. The checkpoint and the
   log need the second place more than the archive does.
2. **A tar archive is the wrong container.** The listing already names every
   file. One compressed stream of the files, in the listing's order, needs no
   container, no names, no types and no links, and came out smaller.

One thing the design has that it does not use: the log already publishes its
records in bundles. A client that reads all of them (485 bytes for the test
log of 3 records) and recomputes the root **cannot be lied to about versions or
withdrawals under a given head**. I ran that check over the lying indexes: it
exposes each lie of that kind (run 4). It needs no change to anything signed.

## 2. What was run

| # | What the host did | What the user of `heroes add json` saw |
|---|---|---|
| 1 | Genuine head of 3 records; the withdrawal's pointer file deleted (a 404) | `added json 2.0.0`, exit 0, no word. Honest host: takes 1.4.2 and says 2.0.0 is withdrawn |
| 2 | The same, to a program that had kept that very head of 3 | `changed json 1.4.2 -> 2.0.0`, exit 0, no word |
| 3 | The line of 2.0.0 cut from `versions` | `added json 1.4.2`, exit 0, no word. Honest host: 2.0.0 |
| 4 | Runs 1 and 3 again, judged by a 30-line script that reads the entry bundles alone | Root recomputed and equal to the signed one; 2.0.0 shown withdrawn in the first, shown missing from `versions` in the second |
| 5 | An old signed head of 2 records, to a program that had kept none | Accepted, exit 0, no word. To one that kept 3: `error[older_head]`, exit 2 |
| 6 | A false `compilers` file: newest "refuses", older "checks" | Older version taken, exit 0, with a note that names the newest |
| 7 | A version the log does not hold | Every file was downloaded first, then the log was asked; `error[unlogged]`, exit 1, nothing kept |
| 8 | Two files answered as 65,250-byte gzip bodies, 64 MiB each once inflated | Peak 132,796 KiB on disk, then `sum_mismatch`, exit 1, all removed |
| 9 | The listing sent at 2 bytes a second | 205 seconds, then `added json 1.4.2`, exit 0. The stall bound never acted |
| 10 | (local) `heroes check` over a placed package with additions | An added link to a file or folder, a dangling link and a FIFO are refused. An empty folder, a file made executable and an extended attribute pass unseen |
| 11 | (local) hostile tar files given to macOS `bsdtar` and to Python's `tarfile` | § B |
| 12 | (local) one stream with no container, a 54-line prototype | § B |

Two of the scripts stand in `tools/` beside this file.

## A. Two places for the same bytes

**Does it weaken integrity? No.** Both are held to one signed listing. Two
places can differ and the worst outcome is a refusal.

**A1. The copies differ.** *Who*: whoever can write to the second place, or an
accident there. *Proposal*: the client
notices only when Cloudflare fails, so a bad second copy stays unnoticed until
the day it is needed. *Missing*: a scheduled check that downloads both and
compares, and on the client, **wrong bytes from one place must also send it to
the other**, with a line that names the place that was wrong. The brief says
"tried when the first does not answer"; wrong bytes are an answer. Go makes this
choice explicit: in `GOPROXY` a comma falls through only on 404 or 410, a pipe on
any error ([Go modules](https://go.dev/ref/mod)). Falling through is safe here
because the hash judges, not the place.

**A2. One place slow on purpose.** *Who*: the first host, or somebody on the
network path. *What*: it sends one byte a second. *Sees*: a command that never
ends and never fails over. *Today*: works. The bound is "at least 60 bytes over
each 60 seconds" (`compiler/fetch/tls_conn.hero:48-51`); run 9 passed under it.
At one byte a second 13.8 MB takes about 160 days (arithmetic). *Proposal*: does
not stop it, and is defeated by it, since the first place *does* answer. TUF
lists this as the endless data and slow retrieval family
([TUF](https://theupdateframework.github.io/specification/latest/)). *Missing*: a
minimum rate or a whole-transfer deadline, after which the other place is tried
and the slowness is told.

**A3. Can an attacker of one place choose which is used?** Yes, the first can
always push the client to the second by failing. That gains nothing while both
are judged by the same hash, and it stops gaining nothing the day anything
unsigned (an address, a redirect, a size) comes from the place that failed.

**A4. The real cost.** Every piece of metadata still has one home. With Cloudflare
down, the GitHub archive serves nobody, because the listing and the log are not
there. **As written the second copy buys almost no availability and no
security.** A second copy of the metadata buys both (§ C).

## B. Opened before it is checked

**What a hostile archive can do.** Its author is whoever controls either host, or
the DNS zone, since at this point nothing about the archive has been checked.

| Entry in the archive | macOS `bsdtar` (run) | Python `tarfile`, no filter (run) | Python `data` filter (run) |
|---|---|---|---|
| `../outside` | refused | **wrote outside** | refused |
| absolute name | leading `/` dropped, written inside, exit 0 | **wrote outside** | leading `/` dropped, written inside |
| a link, then a file through it | refused | **wrote outside** | refused |
| hard link to a file outside | refused | **linked the outside file** | refused |
| FIFO | **created** | created | refused |
| one name twice, names equal but for case, or Unicode-equal | **last one wins, silently, exit 0** | the same | the same, silently |

So a library or system unpacker is not a safe default. The history says the same
of better-staffed projects. Cargo's own unpacker let a crate corrupt a file
outside through a link, and had no bound on an extracted bomb
([CVE-2022-36113 and 36114](https://blog.rust-lang.org/2022/09/14/cargo-cves/)).
Two tar readers that disagreed on whether the size stands in the PAX or in the
ustar header let one archive show different files to each
([CVE-2025-62518](https://edera.dev/stories/tarmageddon)). Our own
`rebel/library/0.1.0/files/archive/internal/tar_read.hero` reads PAX, GNU long
names and global records: that is the same surface (*read*).

**Trailing data** and **lying sizes**: with tar they are a question for each
reader. **A bomb**: 512 MiB of zeros is 521,844 bytes of gzip. The only bound
today is 512 MiB a file (`compiler/fetch/index_files.hero:31-34`), checked file
by file with 8 at once (`fetch_pool.hero:43`), so by the code about 4 MB of
traffic can fill 4 GiB of disk before the first refusal (arithmetic; run 8 did
this at a small scale).

### Is a container needed? No

**The simpler form: the files' bytes, one after another in the listing's order,
compressed as one stream.** The listing says every name; with **each file's size
on its line** it says every boundary too. The reader never takes a name, a type,
a mode or a link from the stream, never writes past a size the signed listing
gives, and refuses the first file whose two hashes differ, before the next one
is opened.

I wrote it and attacked it (54 lines of Python). Refused: one changed byte, a cut
stream, a file missing, one byte more, trailing bytes, a second gzip member,
512 MiB of zeros (0 bytes written), not gzip, and an older version's bytes. Rebel
0.1.0 is **13,609,528 bytes** this way against 13,791,866 as `tar.gz`; the sizes
add 11,809 bytes to its listing.

**Then the archive's own hash is not needed**, and the question "where can it go"
goes away: every byte the stream may contain is fixed by the listing. The one
thing it would add is refusing before the decompressor runs, and a hostile host
already reaches that decompressor today through a gzip-encoded answer (run 8). If
it is wanted anyway, it can be a word of the dated record of § C, where it can
change without touching a version's sum. It cannot go in the listing, for the
reason `ours.md` gives, nor in the `version` record, where one recompression
would contradict a log that never forgets.

**Two things to change in the order of work, whatever the container:**

- Prove the version's record **before** any file is asked for. Today
  `index_source.hero:175-207` writes the files, then calls
  `index_log.included` (run 7).
- **The sizes are now or never.** The listing is what `<sum>` hashes, so adding
  them later changes every published version's sum. Today no real head is signed
  and the compiled-in keys are the test keys (`index_keys.hero:61`).

## C. The log

**C1. A hidden withdrawal or a hidden version (works today).** *Who*: the host,
or whoever answers for it. *Story*: version 2.0.0
turns out to have a hole and is withdrawn. The attacker serves everything as it
is, the genuine newest head included, and answers 404 for one small file. *Sees*:
every `heroes add` installs the version with the hole, exit 0. *Why*:
`index_log.hero:114-123` reads "no pointer" as "not withdrawn", and
`index_source.hero:73-117` takes the unsigned `versions` as the full list. A
Merkle proof can show presence; it has no way to show absence. *Proposal*: does
not stop it. *Missing*: the client reads **all the records** of the head it
verified, recomputes the root, and derives versions, withdrawals and publishers
from them; `versions`, `_withdrawn` and the pointers stop being believed. A
version's record is about 230 bytes, so 1,000 records are about 230 KB and 10,000
about 2.3 MB (arithmetic). That is right for years here, and a sum of a compact
state can join the dated record below before it stops being right.

**C2. An old head, for ever (works today for new programs).** *Story*: the
attacker serves last spring's whole index, consistently. *Sees*: old versions,
missing withdrawals, all correctly signed. The head carries no date, so nothing
can be noticed. *What limits it*: a program that already kept a larger head
refuses (run 5). That memory is `heroes.packages/_log-head`, one per program
(`kept_head.hero:44-46`), so a new program, a clean checkout and every CI job
start from nothing and accept any head ever signed. **The length of a freeze is
unlimited, and nobody would notice** unless a person compares by hand. Debian
closes this with a date in the signed file: `Check-Valid-Until`, on by default,
because it "prevents replay attacks"
([apt.conf](https://manpages.debian.org/unstable/apt/apt.conf.5.en.html)). TUF
gives it a role of its own, and an expired file must not be trusted. Go's design
does not discuss it
([sumdb](https://go.googlesource.com/proposal/+/master/design/25530-sumdb.md));
its answer is one memory of the head per user, and proxies that audit.
*Missing*: four things, cheap together.

1. A **dated record as the last leaf of every head**:
   `state <date> <next head by>`, further words allowed and ignored by a client
   that does not know them. It has to be a leaf, because the checkpoint can carry
   nothing more: `compiler/verify/note.hero:149-156` refuses a fourth line.
2. The **checkpoint and the log at two places**, the newer of the two consistent
   heads winning, two inconsistent ones refused, and one unreachable place told.
   A freeze then needs both hosts, or one host and the network to the other.
3. A **floor head** (size and root) compiled into each `heroes` release: no head
   older than the compiler is accepted. Panel 274 did not adopt it (unbuilt, and "no client
   doing so was found"). I would reopen it: of the four
   it is the only one that works with no second host and no clock, which is what a
   brand new program on a CI runner has.
4. A **monitor**: a scheduled job, holding no secret, that reads the log from both
   places, checks consistency with the last head it saw, and opens an issue when
   a record appears that no tag of the repository explains.

**What to do when the date has passed** is the maintainer's to choose. My
recommendation: `heroes add <name>` refuses, naming the date and the way through
(naming the version); `heroes fetch` of a version already pinned goes on with a
note, since its bytes are fixed. A refusal everywhere would turn one maintainer's
holiday into an outage. Every renewal costs one signature, which a person gives.

**C3. A split view.** Two different heads of one size need two real signatures of
both families (`compiler/verify/head.hero:75-113`), so no host can do it. A
program that saw both sides refuses (`kept_head.hero:100-112`); two users who
saw one side each never compare. Only
the monitor, and later a witness, would notice. A witness signs a head after
checking it extends the last one
([tlog-witness](https://c2sp.org/tlog-witness)); since the client ignores
signatures by keys it does not know, witnesses can be added later.

**C4. No head at all.** The client refuses `no_log`
(`index_log.hero:175-229`). It stops installs and forges nothing.

**C5. What first contact trusts.** The keys compiled into `heroes`, and so
whatever delivered `heroes`. Nothing else, once C2 is done.

**An honest note on the log itself.** With one publisher, one signer, no monitor
and no witness, an inclusion proof gives a user no more than a signed list
would. What a log adds begins when somebody other than the signer reads it. The
monitor is what makes the log worth its cost, not an extra.

## D. What is not signed

| What | What a liar gains | Stopped? |
|---|---|---|
| `versions` | Hides the newest (run 3). Cannot invent one: `unlogged` | No. C1 |
| Withdrawal marks | Hides any of them (run 1) | No. C1 |
| `compilers` | Steers to an older, genuine version (run 6), told in a note. Useful to an attacker who knows the hole in the older one | Partly. Let it choose only among logged versions not withdrawn, keep the note |
| The archive's address | If a served file named it: a request from the user's machine to any host, and a choice of who sees it | Not decided. Build both addresses in code from name and version |
| Redirects | `https_get.hero:61-62` and `https_place.hero:30-49` follow 5, to any `https` host. A liar learns the user's address, or points a machine at a host only it can reach; the hashes still hold | Partly. Metadata: same host only. Archive: only from GitHub to GitHub's own asset host |
| HTTP headers | A cache told to keep `checkpoint` freezes by accident. Workers' default is `public, max-age=0, must-revalidate` ([headers](https://developers.cloudflare.com/workers/static-assets/headers/)); ours says `no-store` (`uploader/objects.hero:16-30`) | Yes if the rule is carried over |
| Special names | On Workers `_headers` and `_redirects` are read and not served, and `.html` names get 307 by default ([html handling](https://developers.cloudflare.com/workers/static-assets/routing/advanced/html-handling/)). A package file with such a name would be missing or moved. Whether that holds in inner folders: unverified | Only with `html_handling: "none"`. Not publishing loose files removes the question |

**A withdrawn version already pinned, or pulled in by another package.** `heroes
fetch` places a pinned withdrawn version without a word, and one that arrives as
a dependency is not asked about at all (`build_list.hero:59-117`, *read*; the
pinned case has a golden that says so). The user of a program with a known hole is
never told. Both should be told, not refused.

## E. Names

Only the project's own packages can be published today (`owed.hero`, publisher
`heroes-lang`, `records.hero:36`), so E1 to E3 describe what comes with
strangers. They matter now for one reason: the first `name` record is written
under the first real head, and a log does not forget.

- **E1. First claim and look-alikes.** Somebody registers `rebeI` or `jsn`.
  *Today*: impossible. *Later*: nothing planned. *Wanted*: refuse a new name that
  equals an existing one after folding case, `-`, `_` and look-alike letters; say
  the publisher in `added ...`.
- **E2. A publisher's account is taken over.** The next version is signed and
  logged like any other, because the log records that it was published and not
  that it is good. npm says this of provenance: it links a package to a source and
  a build, and does not guarantee there is no malicious code
  ([npm](https://docs.npmjs.com/generating-provenance-statements)). Sigstore says
  the same of a stolen identity
  ([threat model](https://docs.sigstore.dev/about/threat-model/)). *Wanted*: the
  repository's numeric id rather than its name, the commit in the version's
  record, a delay before a new version is what `add` takes by default, and a
  notice to the old contacts.
- **E3. A dependency added in a new version.** `add` prints `added strings 1.0.0
  for json` (`add.hero:196-215`): told, not asked. Good enough now.
- **The `name` record is never read by the client** (`index_log.hero`), so today
  it protects nobody. Decide now what its publisher word means, then read it.

## G. Denial and cost

- **Bill**: by `hosts.md`, static assets on the Free plan have no overage price,
  and past a limit the deploy is refused. That holds while no Worker script and no
  R2 stand on the path. I did not re-check it.
- **Stop, by our own growth**: 20,000 files a version of the site. One Rebel
  version is about 2,150 loose files, so **about nine Rebel versions fill it, and
  the tenth cannot be published** (arithmetic). Loose files **and** an archive is
  therefore not a plan that lasts. Without loose files a version is a listing, a
  stream and a few small files. If a user of one part must not download 13.6 MB, use
  one stream for each of the 347 top-level entries instead: 13,778,974 bytes in
  all, median 11,661, still about 56 versions (measured, then arithmetic).
- **Stop, by others**: a complaint or a suspension closes either place; the Free
  zone's bot checks can answer 403 to a client that is not a browser; GitHub limits
  anonymous downloads by address, at a rate it does not publish, so a shared CI
  address can be refused by somebody else's traffic. All three (`hosts.md`) are why
  the metadata needs two homes.
- **Stop, by the network**: a slow answer, A2.

## H. What others do, and what we lack

| System | What it does at this point | What we lack |
|---|---|---|
| Go sumdb and GOPROXY | Inclusion and consistency before a sum is written; the head remembered per **user**, outliving a cache clean; explicit rule for falling to the next proxy; proxies audit; reserved Windows names and Unicode case pairs refused; archives capped | A per-user head, auditors, the name rules, a stated fallback rule |
| TUF | A signed snapshot of **which versions are current**, a signed timestamp with an expiry, sizes in signed metadata | All three: C1, C2, B |
| Debian apt | A signed, dated Release covers indexes that carry each file's **size and checksum** ([SecureApt](https://wiki.debian.org/SecureApt)); many mirrors, none trusted | The date, the size, mirrors of the metadata |
| Cargo | The index holds the archive's checksum, checked before it is opened; `yanked` is the one mutable field ([index](https://doc.rust-lang.org/cargo/reference/registry-index.html)); its page speaks of no signature | We are stronger on signing. Its lesson is what unpacking costs |
| npm provenance, Sigstore | A public log links an artifact to a source commit and a build, and relies on independent monitors | Source commit in the record, monitors |

What we have that most lack: two independent signature families, a whole-tree fingerprint checked at every build, and a refusal of most
odd names before anything is written.

## I. The attacks, in one table

"Proposal" is the flow as the brief states it.

| Attack | Stopped today | By the proposal | What is missing | Severity |
|---|---|---|---|---|
| Altered bytes from any host, DNS or network | Yes | Yes | Nothing | - |
| Invented version | Yes | Yes | Prove it before downloading | - |
| **Withdrawal hidden** | **No** (run 1) | **No** | Read all records | High |
| **New version hidden** | **No** (run 3) | **No** | Read all records | High |
| **Old head to a new program or CI** | **No** (run 5) | **No** | Date, second checkpoint, floor head | High |
| Old head to a program that kept one | Yes (run 5) | Yes | Per-user memory later | - |
| Archive that writes outside, links, devices | Not reachable | **Depends on the unpacker** | No container | High if tar |
| Names merged by the unpacker | Yes, by the listing | Refused late, by the final fingerprint (inference) | No container | Low |
| Bomb | Late: 512 MiB a file (run 8) | Late | Sizes in the listing | Medium |
| Slow first place | **No** (run 9) | **No** | Minimum rate, then the other place | Medium |
| Deploy that deletes or rolls back | Yes, uploader only adds | **No** | Refuse a deploy that drops a path | Medium |
| Pinned or indirect withdrawn version | **No**, silent (read) | **No** | Tell it | Medium |
| Second copy wrong, unnoticed | No second copy | **No** | Scheduled comparison | Low |
| Lying `compilers` | Told, not stopped (run 6) | The same | Bound its choice | Low |
| Redirect to any host | Bytes safe, address leaked | The same | Rule per kind | Low |
| Empty folder, mode, attribute added to a placed tree | No (run 10) | The same | Say so in the spec | Low |
| Look-alike or taken-over publisher | Not reachable | Not reachable | § E, before strangers | Later: high |

## J. What must change, and when

### Before the first real signed head

The first two cannot be changed later. The others can, but the first signature
would already carry their mistake, or the first client would never learn them.

1. **Each file's size on its line of the listing.** `<sum>` is over it, for ever.
2. **What the publisher word of a `name` record means**, and whether a `version`
   record names its source commit. The first records are permanent.
3. **The dated record is the last leaf of every head**, with room for more words,
   and the rule for a record of an unknown kind (skipped and told).
4. **Real keys replace the test keys**, and no head signed for a rehearsal under
   the real keys is ever published.

### Before the release that first reads the signed index

The brief says 0.7.0. **The tag `v0.7.0` already exists in the repository**, and
the records speak of 0.8.0 for this, so the coordinator should settle which is
meant. What follows binds whichever release first carries the client, because a
program left with an older client never gets these checks.

1. The client reads all the log's records and derives versions and withdrawals.
2. The client requires the dated record and acts on a passed date.
3. The log is proved before any package byte is requested.
4. One compressed stream in the listing's order. No tar, no unpacker.
5. Two places for everything, checkpoint included; the newer consistent head wins;
   wrong or slow bytes send it to the other; every fallback is told by place.
6. A minimum rate or a deadline.
7. A floor head compiled in.
8. Addresses built in code; the redirect rule of § D.
9. A name that one platform cannot hold refused.
10. A deploy tool that refuses to drop or change a published path.
11. Withdrawn versions told on `fetch` and for dependencies.
12. The monitor running, before there are users to protect.

### Can wait

Witness signatures; a per-user head (panel 274 calls it stronger, and says a rule on
what the command may read refuses it today); look-alike checks, publisher shown and a
delay on new versions (**before the first stranger publishes, not after**);
Unicode case folding; build provenance; a compact signed state for when the log
passes some thousands of records.

## K. The corrected flow

1. The tag is made. CI, on more than one leg, computes the listing (two hashes,
   **size**, name) from the tag and publishes its sum.
2. A step judged apart from this sitting.
3. The version is written as **one compressed stream of the files in the
   listing's order**.
4. The last record of every head is `state <date> <next head by>`. Both families
   sign.
5. A tool of ours reads what is live, refuses if anything published
   would vanish or change, and publishes listing, stream, log and checkpoint to
   **both** places: package bytes first, checkpoint last.
6. A scheduled job elsewhere reads both places, checks they agree, that the log
   only grew and that every record matches a tag, and otherwise raises an alarm.
7. `heroes add` takes the checkpoint from both places, checks both signatures, the
   compiled-in floor and the kept head, keeps the newer, refuses two that
   contradict each other, and says when a place did not answer.
8. It reads **all** the records, recomputes the root, reads the date, and derives
   versions and withdrawals from them alone.
9. It takes the listing and holds it to the signed sum, then takes the stream from
   either place, writing only the listed names and sizes, stopping at the first
   wrong hash, going to the other place on wrong, slow or absent, and saying which.
10. It fingerprints the tree from disk, moves it into place, keeps the head, and
    prints what was added, what was withdrawn, and how old the head is.

## L. Not verified

- Anything on Linux or Windows, unpackers included.
- The real keys and any live host: by rule not touched.
- That a dependency's withdrawal is not asked: read in the code, not run.
- That the whole-log check behaves the same in our client: run in Python only.
- The one-stream reader in Heroes: only the Python prototype was run.
- Limits, prices and throttles of Cloudflare and GitHub: from `hosts.md`.
- What a missing path answers by default. The configuration page gives
  `not_found_handling` as `none`; it must be a 404, since the client treats
  nothing else as absent (`https_get.hero:107-111`).
- How fresh a second copy of the checkpoint on GitHub would be behind its cache.
  This decides which GitHub address can carry it, so it should be measured first.
