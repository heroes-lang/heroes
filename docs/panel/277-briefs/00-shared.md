# Panel 277, shared brief: the package index, how a version reaches it, and where its bytes stand at no cost ever

*Passages on how the project keeps its credentials, and on points judged apart from this sitting, are not published.*

Written 2026-12-23 from 23:50 to 2026-12-24 (`date`), in the worktree `.claude/worktrees/dt-sitting-277`, at
`210b463da`; the text it replaces is `7c26a0042`'s, whose question B is panel 278's since `210b463da`. **The session
that wrote this convened nobody and decided nothing**: no seat, no critic and no paid session has run. Every number
carries the command or the place that produced it. *Run* means run that night for this brief; *read* means read in the
code, a record or a page that night; a figure of the four research reports not run again is called theirs. The
reports, `ours.md`, `hosts.md`, `history.md` and `security.md`, stand in `docs/panel/277-briefs/research/`, with two of
the security review's scripts under `tools/`.

**Brought up on 2026-12-24 from 00:12 to the security reading** (`security.md`, first saved 00:11), and **corrected from
00:31 after the critic's first pass** (`docs/panel/277-reports/critic-briefs.md`: 63 facts checked, ten of them false).
Each correction was run or opened again by the corrector unless a line says *the critic's*. Three things are new, all in
§ 3: **the leaning is cut in three layers, by when each part stops being changeable**; the part install has a cheaper
cut; and **the bytes from any public git, the author's route of that night** (H12).

**Why it sits.** Feature 3349 stays in M-delivered-toolchain (the author's ruling of 2026-12-23, relayed by the
coordinator). And that evening the ground under the index moved (§ 1).

## 1. What changed, and the proposal

**The author, 2026-12-23, 23:32 to 23:35 and at about 23:57** (the coordinator's relay, in English, as what was
meant; read nowhere in the tree):

- Limits, so that nothing is ever spent: the service is to be blocked rather than paid for.
- This may be a panel's matter, with research first. Is there no way of using a service one does not pay for, for
  example letting the packages be downloaded in the end from GitHub, the registry holding only the metadata, with
  hashes checked against GitHub's bytes? The maintainer pays for no traffic. Look in history for whoever did it.
- Why two archives, and is that not a security problem? Ask a security expert whether anybody can cheat somewhere in
  the middle.
- 2026-12-24, relayed while this page was being corrected: *"why can't GitHub be any public git?"* That is H12.

They were told, as a proposal, that one of two free hosts could fall and the other would serve. § 3 says when that is
true and when it is not.

And on 2026-11-23 they had already asked that the index hold no package's files, only a pointer (§ 2).

```
A1. A version reaches the index through a REQUEST the index's generator reads: a name, a publisher, and where
    the bytes stand (a git address, a tag, a commit, a folder inside it). The generator reads the bytes there
    and writes their listing. Whether it also KEEPS them is H's.
A2. The project's own packages enter by that request now; a stranger's enters by the same one later.
A3. No verb `heroes publish`, no upload and no publisher's secret in this milestone.
H.  The metadata and the bytes stand where no traffic, no storage and no attack can become a bill. A host that
    has had enough of us stops; it never charges.
K.  What is signed for ever is right from the first head: each file's size, and words that are true. The first
    release that reads the index believes the log's records and nothing else, and takes a version as one
    compressed stream a folder, with no container. The bytes may also come from the public git the package was
    published from (H12). A second place, a date, a monitor and the rest come later (§ 3, three layers).
```

A text to attack, not a resolution.

**What it overturns, said plainly.** If the sitting adopts K, H1, H2, H3 or H12, the index's host is no longer R2 (H4 keeps
it, behind a Worker; H5 is today's plan). R2 is the author's answer of **2026-12-20 on feature 3224**, *go with R2*,
whose reasons are § 7's row 1. Decision 3394, which is cited for it, says of the host only *"The index's bucket is the
author's to make, private until the trial of feature 3224 has read it"*, and a comment of 2026-12-23 adds a trial
bucket (`gh issue view 3394 --comments`). Those two sentences fall with it, and so do
the S3 half of the uploader (3,797 lines in 18 files, `wc -l`; five of them name `s3.`) and step 2 of
`docs/platforms/macos/INDEX-KEYS.md` § 5.

**What stands whatever the host**, since none of it names who serves the address. **K moves some of it on other grounds,
and § 6 names each**:

- the leaf, `version <name> <version> <sum>`, and the origin, `index.heroes-lang.org/_log` (3394);
- the two families of keys, their spares and their custody, a person's act at every signature, and the rule on the test
  keys (3394, 3395);
- this milestone's index publishes the project's own packages alone (3394);
- panel 274's R5, R11 and R12: the log, the order of release and domain, the signer apart.

## 2. What is already decided, and by whom

Read, not run again but where said. **The seats record real objections to these and do not stage dissent**
(`.claude/skills/panel/SKILL.md` step 1).

- **The author, 2026-11-17** (`docs/roadmap/milestones/M-package-index.md`, *Decided 2026-11-17*): the index
  is written in Heroes with Rebel, its static half first, *"then the service that publishes (uploads, who
  holds a name, what a withdrawn version does)"*. *"Refused: a static index alone with publishing left to git
  and a request by hand"*. **The proposal's A1 stands close to those refused words, so the sitting answers
  them in writing** (§ 5, Q5).
- **The author, 2026-11-23** (the same page, *A variant the opening sitting measures*), meant as: *the index
  should not hold a package's files, only a pointer, a sort of link, saying how to fetch them*. The page says
  what a pointer gives up: *"a repository deleted or a tag rewritten ends a build the index cannot mend"*.
- **Panel 235** (ratified 2026-11-07): R6, *"the verb that publishes or records a release refuses a catalogue
  holding one"*, one being a `path` entry (its lines 631 and 632); R20, names first-come, a withdrawn version
  kept and marked, *"the index applies C3's refusals at publish"* (its line 801). R6's words presume a verb
  and chose none.
- **Panel 270's R3** (its lines 268 to 300): files a static host serves, one address per file; a published
  version never overwritten and never deleted; a withdrawal a mark; a name its first publisher's and never
  given to another.
- **Panel 270's R1 and R2**, and the author's reading of 2026-12-10 (*1a*, *4c*): the client's bounds, *"at most five
  redirects; 30 s to connect; a stall is under one byte a second averaged over 60 s"*; *"a consumer of an index needs
  none"*, of `git`; and *"one address per file stays"*.
- **Panel 274**: R5 and R6 the log and its head; R10 a version is built on each leg of the CI with nothing
  run, recorded, and refused only where none builds it; R12 the signer is a program of its own on its own
  host, *"so no stranger's header (R10) is compiled on a host that holds a key"* (its line 459); R14 files
  this feature.
- **Decision 3394** (closed 2026-12-22, `gh issue view 3394`): the leaf's bytes and the origin ratified;
  **this milestone's index publishes the project's own packages alone; another publisher's are 3349's**.
- **Decision 3395** (closed 2026-12-22): **a person's act at every signature**. Read with
  R12, every new head is a person's, a stranger's version included, so a service that runs alone
  could receive, check and queue a version and could not publish it. That is a consequence the writer drew;
  the compiler-engineer says whether it holds.
- **The milestone's own promise** (`docs/roadmap/milestones/M-delivered-toolchain.md`, *2026-12-08, later*):
  the row *"delivers publishing to the index beside fetching from it: the way a package's author publishes a
  version, who holds a name and what answers a second claimant, what a withdrawn version does to a build that
  pinned it, and a version published twice with different bytes refused"*. Decision 3394 is later and narrower.
- **The author, 2026-12-20, on feature 3224**, meant as: *go with R2*, for three reasons (§ 7, row 1). **Theirs to turn
  again, and § 1 says why they may.**
- **Panel 270 kept the other road written down** (its line 294): *"The alternative recorded for the author: one archive
  per version, 10.8 times faster"*, a loopback measurement of its own.

## 3. Question H: where the metadata and the bytes stand

### What a client asks today, run

The evidence compiler of § 9 against a server of the writer's own on this Mac that wrote down every request, over
fixtures of `tests/golden/fetch` whose log holds two records (one, no tile is asked, and it is one request less):

| the act | requests | what they were |
|---|---|---|
| `heroes add json`, a version of 2 files | 10: **the files and 8** | `versions`, `checkpoint`, the withdrawal's pointer (its good answer is **`404`**), `compilers`, `list`, the files, the record's pointer, a tile, `compilers` again |
| `heroes fetch`, its tree absent | 7: **the files and 5** | `list`, the files, `checkpoint`, the pointer, a tile, `compilers` |
| `heroes fetch`, its trees placed, **the host dead** | none answered, exit 0 | *kept*, and a note that a record of releases could not be asked |
| `heroes run`, its trees placed, the host dead | none, exit 0 | |
| `heroes fetch`, no tree, the host dead | exit 2, `unreachable` | |
| `heroes run` of a program that uses the package, no tree, the host dead | exit 1, `package_unread` | names `heroes fetch` |
| `heroes fetch`, `list` and every file served, **`_log` gone** | exit 1, `no_log` | nothing placed |

So a pinned program goes on building from the tree on its disk, and a **fresh checkout** needs every host its route
needs. Trees live in each program's `heroes.packages/`, and no cache is shared (panel 235's R7).

Rebel 0.1.0, `rebel/library/0.1.0/files`, run: **2,142 files**, 52,167,538 bytes, the largest 4,577,465; **2,150
requests** a whole `add`, by the row above; as one archive **13,744,639 bytes** (`git archive`, `gzip -9`), 52% of
25 MiB; its listing 474,813 bytes, 258,278 gzipped. For **one face**, `strings`, by a walk of the `use` lines: 33
files, 478,605 bytes, 121,374 each gzipped alone. **The listing is asked whole for a part too**, so a part costs about
953 KB plain today, not 479.

### What a route must answer, from `history.md`

- **F1. The bytes under one address change.** GitHub's generated archives moved for 7 hours on 2023-01-30, and in
  August 2020 an address gave another commit's code, which Julia installed because it did not check.
- **F2. The upstream goes, or is renamed, or is suspended.** 169 of 1,860 Elm packages could not be installed at
  their latest version on 2024-05-17 (the page opened again for this brief: 9%, its causes renames, deletions and
  moved tags among them, and others that are no host's fault).
- **F3. The free host ends its offer, limits it, or falls over, and so does our own half.** Bintray closed in 2021;
  GitHub tightened anonymous limits on 2025-05-08 (cloning over HTTPS, the REST API and raw files are named; release
  downloads are not); and its release downloads failed three times between 2026-11-08 and 2026-12-01, mostly for callers
  with no login: 46.1% of requests for 3 h 46 min on 2026-11-08; 38.5% timed out over about three hours on 2026-11-09,
  76% at the peak; and, intermittently, for 22 h 25 min from 2026-11-30 at 20:15 UTC. Its git over HTTPS was degraded
  for 7 h 37 min on 2026-11-03, 0.65% of requests failing on average (all four from GitHub's own feed,
  https://www.githubstatus.com/api/v2/incidents.json, read again; it goes back to 2026-10-30). Bazel's own registry went
  down for an expired certificate in December 2025.

A hash answers F1 by **refusing**, which keeps the user safe and leaves the install broken: *"The hash
protects users from wrong bytes. In every case below it did not protect them from missing bytes"* (`history.md`). A name
taken over by a stranger is the fourth failure there, and is question A's (Q3, Q6).

### The routes: cost, stop, versions

| | what it can cost at worst | what stops first, and at how many whole installs a day | Rebel versions that fit |
|---|---|---|---|
| **H1**, the leaning until 2026-12-24. Metadata, per-file layout and one archive a version on Cloudflare **Workers static assets**, Free plan, no script in front; the same archive on a GitHub release as the second address | **0**: *"Requests to static assets are free and unlimited"*, *"There is no additional cost for storing Assets"* (the billing page, read). The terms let Cloudflare *"temporarily limit your storage and/or the number of requests"* | **no number is written.** First a file past 25 MiB, then the 20,000 files, then Cloudflare's patience | **nine**: 2,142 files and about 8 more a version, of 20,000 |
| **H2.** Metadata there; the archive on a GitHub release **alone**; no per-file layout | **0** on both | GitHub's anonymous throttle, whose number neither report found: *"suspend your Account, throttle your file hosting"* (§ 9 of its policy, read) | about 2,500, at 8 files a version |
| **H3.** Metadata there; the bytes from the package author's **own GitHub repository and tag**, each file held to the listing (Elm's shape). **Its wide form is H12** | **0**; the traffic is the author's repository's | GitHub's again; by raw file, the limit it tightened in 2025, at 2,142 requests an install; by archive, a whole repository | about 2,500 |
| **H4.** R2 behind a **Worker script**, Free plan | **0 by arithmetic**: 100,000 requests a day are at most 3.1 million reads a month of the 10 million free, if one request makes one read; storage grows by uploads alone. `hosts.md` fails it all the same: R2 has no stop of its own | **the 100,000 requests a day: 46 whole installs** as the client asks today, 10,000 with an archive; one stranger can spend them, and the index is shut until midnight UTC | 191 per file, 151 with the archive, in 10 GB |
| **H5.** R2 with a public domain, as 3224 has it | **no ceiling.** Reads past 10 million a month are 0.36 USD a million: 1,000 a second for 30 days is about 930 USD, less what the edge answers; `checkpoint`, `versions` and `compilers` are `no-store`, so it never answers those | nothing stops; free up to **155 whole installs a day** | 191 or 151, then 0.015 USD a GB a month |

R2 has no hard stop: read again that night, Cloudflare has had spending limits **since 2026-11-13, for Workers and
Durable Objects alone**, *"A Workers limit does not include Durable Objects, Workers AI, Workers KV, R2, or other
products"*, and *"A limit does not guarantee a maximum invoice amount"*
(https://developers.cloudflare.com/billing/manage/spend-management/); its budget alerts *"do not pause or limit
usage"*. More products are said to be coming, R2 not named.

### The routes: the user, the upstream, the work

| | a user of ONE face pays | an upstream gone: a pinned fresh checkout | F1 / F2 / F3 | what the client gains | who deploys, with what |
|---|---|---|---|---|---|
| **H1** | today's 953 KB plain, 38 requests a `fetch` | one of the two archives gone: the other serves. **Cloudflare gone: nothing installs**, the listing and the log being there alone | yes / yes / **for the bytes only** | a file that names the places, a reader of the archive, a second address and the rule for trying it | a person, after `sign`; a credential of the host's, which since 2026-09-15 can be limited to one Worker with the role *Editor*, deploy and never delete (https://developers.cloudflare.com/changelog/post/2026-09-15-granular-worker-permissions/, opened again); and one to attach the archive |
| **H2** | the whole archive, **13.7 MB**, and the listing | either host gone ends it | yes, by an immutable release / our own repository only / **no** | the same, no second address, and the part cut from the whole (`closure.narrowed` does it for git) | the same two |
| **H3** | the whole repository's archive: **182,831,997 bytes for ours** at `gzip -6`; 13.8 MB if Rebel had one of its own; per raw file, as today | **gone with it**, every version of it | refused, never repaired / **no** / **no** | a folder inside a repository, and an archive's reader or a raw address per file | the metadata as H1; nobody for the bytes |
| **H4** | as today | R2 or the Worker gone ends it | yes / yes / **no** | **nothing** | the uploader as built; the Worker deployed once |
| **H5** | as today | the same | yes / yes / **no** | **nothing** | the uploader as built |

**A host must also do two things** (`ours.md` § 6), or it is safe and broken:

- **a real `404`** for what is not there, since every `add` asks for a withdrawal's mark and must be told there is
  none. With no script, *"a `404 Not Found` response is returned"*
  (https://developers.cloudflare.com/workers/static-assets/, opened again); **measured by nobody here**, and no page
  says which freshness that `404` carries, which matters because every `add` asks for one. Cloudflare *Pages* without a
  `404.html` answers the home page at `200` (`site/README.md:118`, measured there);
- **a fresh `checkpoint`**, `versions` and `compilers`. Workers send `public, max-age=0, must-revalidate` unless a
  `_headers` file says otherwise (read), and a deployment reaches everywhere in *"up to a few seconds"* (`hosts.md`).
  In those seconds a client may read the new `versions` and the old head, and is refused `unlogged`. The uploader
  avoids that today by five stages, each read back before the next (`uploader/upload.hero`'s header): one
  deployment is not five stages, and whether it becomes two or three is the compiler-engineer's.

**One deployment names every file.** The direct upload's manifest must list each path the new version needs, unchanged
ones included, with a size and at most 32 hexadecimal digits of a hash; only changed bytes travel (read). So a folder
that lacks a version **removes it from the index**, which is 3224's first reason against such hosts. What stands
against it here: the uploader's `download` rebuilds the whole folder from the signed log alone (its header, read).

### Routes the request did not list, found by the writer: none is built

| | the idea | what it buys | what it costs |
|---|---|---|---|
| **H6** | per-file layout, each file at an address made of **its hash**, which the listing already holds | a version adds only the contents that changed: 162 since `v0.7.0`, 677 since 2026-12-02, 6 since 2026-12-14, of 2,139 (`git ls-tree`). At those rates 20,000 files hold about 106, 27 or 1,276 versions, not nine | one line of the client (`index_files.hero:116`), the generator, and the 97 or 98 fixtures `ours.md` counts; **before the release that reads the index** |
| **H7** | one Worker for each published version, by a route `<host>/rebel/0.1.0/*`; 100 Workers, 1,000 routes a zone (read) | **a published version is never deployed again**, so no later mistake removes it; 20,000 files each; no client sees it | up to about 99 versions. `assets.base_path` puts a Worker's files under a path of its route (Cloudflare's page on serving a subdirectory, Wrangler 4.148.0 or later, opened again); the direct upload's page does not name it (`grep`), and nothing was run |
| **H8** | **one compressed bundle a face**, instead of one address a file | `strings` in 110,214 bytes, `web` in 2,597,547 (`gzip -9`, no container, run again); 228 faces and 8 files a version, so about 84 versions | 124,002,317 bytes a version (run again), the bundles overlapping; a module that is no face has no bundle |
| **H9** | a part read from GitHub's archive **by ranges**: a release asset answers `206` to a range (run on another project's asset), Workers answers the whole file (`hosts.md`) | small parts with no per-file layout | files compressed one by one, and a table of offsets that somebody must vouch for |
| **H10** | **a second address for the metadata too**. The head is signed, so any static host may serve it | the one answer to F3 for the metadata | GitHub Pages holds an answer 10 minutes, so whoever kept a newer head is told `older_head`; and it builds no folder whose name starts with `_`, so `_log/` needs its Jekyll step turned off, by a file `.nojekyll` (GitHub's pages, opened again; unrun); two deployments to keep alike |
| **H11** | jsDelivr as the per-file layout's second address (`hosts.md` § 8) | small parts, nothing billed | its terms forbid *"a general-purpose file or media hosting service"* and keep what was served after its deletion (read); a package past 150 MB is not served, so Rebel would need a repository of its own |

### Routes the critic found that no table held

Marked with who ran what. None is built.

| | the route | what is known, and by whom |
|---|---|---|
| **C1** | **a ref, then a commit**: the second place is a small public repository whose files are the index. GitHub serves a branch's newest commit uncached, and a file at a commit never changes, so one `git push` moves the listing, the streams, the log and the checkpoint at once, and no file is ever replaced | the ref's address answers `200`, `no-cache, max-age=0, must-revalidate`, 21,991 bytes on a repository of 331 refs (the corrector, `curl`). Two anonymous requests, both of kinds the change of 2025-05-08 names. Unread across a change (T2). 13.8 MB a version in a repository is a size to weigh |
| **C2** | **a stream a folder, at every depth** | measured by the critic, and again by the corrector: **now the leaning for the bytes**, below |
| **C3** | **the date signed by a machine**: a third key, its line beside the two, renews the date with no person and no leaf. TUF's timestamp key is online by design | today's client ignores a third signature line that carries a time: `added json 1.4.2`, exit 0 (both ran it). It adds a key to 3394 |
| **C4** | **the listing at the head of the stream**, so one address, on any host, places a pinned version | unrun. *Nothing installs* would then be true of `add` alone, if a `fetch` may say that the log could not be asked: that is 274's R5 |
| **C5** | **an older head, for a pinned version only**, taken when it is proved a prefix of the kept one | unrun. It fills the cell of T3 that *the newer of two consistent heads* is silent on |
| **C7** | **two Workers**, one for the bytes and one for the log and the lists | unrun. *Bytes first, checkpoint last* then holds inside one host, and a mistaken deployment of one removes nothing of the other. Between H1 and H7 |
| **C8** | **one free place**, with the sizes, all the records read, and the record proved before the bytes | the smallest route that gives no bill, no opened container, and nobody in the middle who cheats about versions. Its price is F3. **Layers one and two of the leaning are this route** |

### H12, the author's route: the bytes from any public git

**The author, 2026-12-24, relayed by the coordinator: *"why can't GitHub be any public git?"*** This brief knew the idea
only as H3, a repository on GitHub read as an archive or as raw files. Widened, it is this: the index holds metadata and
hashes alone, and says of each version **which public git holds it** (any `https` git: GitHub, GitLab, Codeberg, one's
own server), the folder in it, **the commit**, and the sum. `heroes` takes it with the git protocol it already speaks for
a git entry (`compiler/fetch/git_source.hero`: `ls-remote`, the tag at depth 1, `ls-tree`, one `cat-file --batch`). No
forge's API, archive or address form is learnt, and nothing changes from one host to another. It is also the author's own
variant of 2026-11-23, *only a pointer, a sort of link*, whose written price is availability (§ 2).

**The seats weigh it as a candidate for the leaning's bytes, with the static copy as its second place, and not as an
also-ran.** Nothing signed changes for it: the sum is taken over the tree, the same for a git entry as for an index's
(`ours.md` § 2). F1 does not touch it, since no archive is made.

**What a part costs, run by the corrector at 00:35**: `git` 2.98.0, anonymous, none of the user's configuration, one
public repository a forge.

| | GitHub, `C2SP/C2SP` | GitLab, `gitlab-org/cli` | Codeberg, `forgejo/docs` |
|---|---|---|---|
| the whole, at depth 1 | 114 files, 556,520 bytes, 1 s | 2,156 files, 20,180,349 bytes, 2 s | 306 files, 7,370,955 bytes, 1 s |
| the names alone (`--filter=blob:none`), then one folder's files by their hashes in one more fetch | 5 files, 11,901 bytes in all | 3 files, 121,982 bytes | 6 files, 22,796 bytes |
| a commit two behind the tip, which no ref names, asked by its hash | given | given | given |

So a part is cheap by git on all three, in two fetches. The last row does not say what the seats must ask: those commits
were still in their branch's history. **Rebel, from our repository** (`git pack-objects` in this tree, no network): the
names of the whole commit 1,110,323 bytes, Rebel's contents 14,500,426, `strings`' 33 files 117,185, `http`'s 263
1,129,773. The folders on the way to Rebel and under it, alone, are 82,639; no forge was asked for those alone.

**What stands in its way**, read or run:

- **Today's client takes no part**: it fetches a commit whole, and its `cat-file --batch` over a clone that lacks the
  contents asks for them one at a time (run on this machine: 6 contents, 6 trips; git's own page: *"Dynamic object
  fetching tends to be slow as objects are fetched one at a time"*, https://git-scm.com/docs/partial-clone).
- **`git` on the user's machine**: without it the answer is `error[no_git]`, exit 2, *"install git, or put it on the
  PATH"* (`tests/golden/fetch/add-and-fetch-with-no-curl-or-git.case`), and 270's R2 is ratified, *"a consumer of an
  index needs none"* (§ 6).
- A git entry names no folder inside its repository (§ 4), and Rebel stands in one.
- `compiler/fetch/git_given.hero` allows `https` and `file` alone; how it runs the program is judged apart from this
  sitting.
- F2 whole: 169 of 1,860 Elm packages. And F3: the limits of 2025-05-08 name cloning.

**What the seats settle, each with a run** (T4): **(a)** what it asks of the user, `git` installed, and what a machine
without it is told; **(b)** what a part costs by git, `--filter=blob:none` and a read of one folder against the whole at
depth 1, on GitHub, GitLab and Codeberg, three public repositories; **(c)** which hosts still give a commit by its hash
once its tag is moved or deleted; **(d)** where the address stands, so that a repository can move with no new version,
since the sum and not the address is what is signed; **(e)** the answer to a repository that goes: a copy of ours, in
which free place, taken when.

**How the two would join, the writer's arithmetic, to be attacked.** *Git first, the static copy when git is absent or
fails*: the traffic goes elsewhere, as the author asked, and the copy may be the one whole stream, 9 files a version,
about 2,200 versions, at 13.6 MB for whoever wants one part and has no git. *The static copy first*: folder streams, no
git needed by anybody, and **the public git is a second place that exists already for every package, costs nothing and
has nobody to keep it alike**. Either way the copy is taken as the version is published, when the generator reads the
bytes to write their listing.

### The archive opened before anything of it is checked, and what the security reading answers

The author's question of 23:57, and it holds against **H1 and H2 as this brief was given them**. The per-file hashes
are checked on what comes OUT of the archive, and **the archive's own hash is in nothing that is signed**: `ours.md`
puts its address and size in a file TLS alone vouches for, and calls that enough because a wrong address *"can only end
in a refusal"*. True of what is placed, since the staged tree is summed again before it moves
(`compiler/fetch/staging.hero:141-153`). Not true of what is **opened**: whoever answers for either host hands an
archive's reader the names, links, sizes, doubles and expansion of their choice, before one hash has been asked.

**How far today's client already does it**, read: it asks for `gzip` (`https_get.hero:249`) and inflates each answer,
under a bound, **before** the file is hashed (`body_file.hero`, then `fetch_pool.hero:210-213`), the listing and the
head included. So *per file* is not free of it either. A pinned `fetch` takes no name from the wire that the catalogue's `sum`
does not vouch for. **A first `add` does**: its `sum` is the host's `versions`, so the names, their number and their bytes
are the host's until the log refuses them, after they are written to the staging folder (run again: a version the log
does not hold, two names of the server's choice, both files asked for, then `error[unlogged]`, exit 1).

| | the route | what it asks, and what is unsettled |
|---|---|---|
| **S1** | **the archive's hash in what is signed**, checked before a byte is opened | *where*: a field of the leaf `version`, ratified by 3394 and movable **only before the first real head**; or a record of its own kind in the log, which can come later and costs two or three requests more; **not the listing**, which is computed again from the placed tree. And the order must turn: today `fetch` asks the log after the files, and `add` the version's own record last (the run above), and here the record is proved, the archive is landed whole and hashed, and only then opened |
| **S2** | **no container**: the version's files one after another in the listing's order, one compressed stream, so its reader has no path, no link and no size of its own | **the listing holds no length** (a line is two hashes and a name; 2,142 of them make 474,813 bytes exactly so), so the cuts come from somewhere: from the stream, which then has sizes of its own; from the listing, which changes every `sum`; or from a file beside, where a lie ends in a hash that fails. The decompressor still runs on unchecked bytes, as today |
| **S3** | **per file only**, no archive | nothing new is opened, and nothing is gained: 2,150 requests an install, nine versions, unless H6 |

**The security reading takes S2 with the lengths in the listing** (its § B). Run by its writer: a tar made to harm,
opened by macOS's `bsdtar` and by Python's reader, leaves a FIFO, or the last of two files of one name, or a file
outside the folder; the stream with no container, a prototype of 54 lines, refused its nine hostile shapes and wrote
nothing of 512 MiB of zeros. Rebel is **13,609,528 bytes** that way, the lengths adding 11,809 to its listing. S1 it
calls not needed then, and never to be put in the `version` record, *"where one recompression would contradict a log
that never forgets"*: that answers the choice this table left open. **No route is adopted that opens a container.**

### The part install, the leaning for the bytes: one stream a folder, at every depth

`security.md` § G proposes a stream for each of Rebel's 347 top-level entries. The critic found the cut that beats it:
**the files standing in one folder are one stream, at every depth, and each file at the root is a stream of its own.**
Measured again by the corrector, `gzip -9` with no container, over `rebel/library/0.1.0/files`; the count of files adds
the 8 a version has beside its bytes, the listing among them.

| the cut | streams a version | their bytes | files a version | versions of Rebel in 20,000 files |
|---|---|---|---|---|
| **a folder, at every depth** | **466**: 230 files of the root, 236 folders | 13,834,289 | **474** | **42** |
| the same, and the whole stream beside it | 467 | 27,443,817 | 475 | 42 |
| a top-level entry | 347 | 13,779,770 | 355 | 56 |
| a face's bundle (H8) | 228 | 124,002,317 | 236 | 84 |
| the whole in one | 1 | 13,609,528 | 9 | 2,222 |
| loose files, today | 2,142 | 52,167,538, plain | 2,150 | 9 |

What a user of one face receives, a walk of the `use` lines:

| face | its files | its bundle | by top-level entry | **by folder** |
|---|---|---|---|---|
| `strings` | 33 | 110,214 | 4 streams, 1,688,065 | **4 streams, 111,207** |
| `json` | 59 | 184,099 | 8, 2,043,177 | 8, 186,980 |
| `csv` | 82 | 250,460 | 12, 1,949,099 | 14, 309,203 |
| `http` | 263 | 1,022,302 | 36, 3,423,156 | 44, 1,099,455 |
| `web` | 471 | 2,597,547 | 56, 4,321,336 | 73, 2,763,578 |
| `mcp`, the largest | 592 | 3,032,310 | 75, 4,715,971 | 97, 3,276,674 |

Over the 115 faces the median is 655,672 bytes. With the root's 230 files in one stream, `strings` would pay 2,569,709:
that is why each stands alone. The largest stream is 1,676,086 bytes, far under 25 MiB.

**What it leaves**: the listing is still asked whole, 486,622 bytes with the sizes (474,813 and 11,809), so `strings` is
about 598 KB plain where it is 953 today; a whole Rebel is 466 requests, or one with the whole stream beside; and 42
versions are Rebel's alone, a second package sharing the same 20,000 files.

**Found by the corrector, unbuilt: an address made of the folder's own lines of the listing.** Those lines hold each
file's hashes, so the client computes the address and nothing new is served, and a folder that did not change is not
published again. Of the 466 streams 82 differ since `v0.7.0`, 259 since 2026-12-02, 3 since 2026-12-14 (`git ls-tree` on
the four commits), so at those rates 20,000 files hold about 217, 74 or 1,776 versions, not 42. It is H6's idea on this
cut.

A question and not a fact: that a part is worth keeping small. A whole `add rebel` never asks for one, and nobody has
counted who does (the critic).

### Which GitHub address could carry a checkpoint: what the headers say

`curl` on other projects' public files, 2026-12-24 at 00:14, the last row at 00:35, one request each:

| the address | what it answered | the trouble with it |
|---|---|---|
| `raw.githubusercontent.com/<owner>/<repo>/<branch>/...` | `200`, `max-age=300`, a shared cache's `HIT` | up to 5 minutes old; and **a `404` there carries `expires` 5 minutes on**, so a file asked for too early stays missing |
| GitHub Pages | `200`, `max-age=600` | up to 10 minutes old; and it builds no folder whose name starts with `_`, so `_log/` needs a `.nojekyll` (H10) |
| a release's asset, `releases/download/<tag>/<file>` | `302` with `no-cache`, then `200` from the asset host's cache | the one with no age written on it. **There is a gap when one is replaced**: `gh`'s `--clobber` is *"Delete and re-upload"*, and *"If the upload fails, the original assets will be lost"* (its manual, opened again), and in the gap the checkpoint is a `404`; an *immutable* release refuses the replacement; and 2026-12-01's failure was exactly a redirect kept too long (§ 7, row 16) |
| `releases/latest/download/<file>` | `302` with `no-cache` to the newest release | one immutable release a head would do; but *latest* on our repository is the language's, so it needs a repository of its own |
| `api.github.com` | not asked | 60 requests an hour an address, by `hosts.md` |
| `github.com/<owner>/<repo>.git/info/refs?service=git-upload-pack`, then `raw.../<commit>/...` (C1) | `200`, `no-cache, max-age=0, must-revalidate`, 21,991 bytes for 331 refs; then an address whose bytes never change | two requests, both of kinds the change of 2025-05-08 names |

A header is what a cache promises, not what it does after a change. **Nobody has measured one of these across a
change.**

### Two places, their heads one version apart: what today's client does, run

The fixtures of the report's runs, an index of three records and its copy of two, the evidence compiler of § 9,
`file://`:

| the program | what it is served | the answer |
|---|---|---|
| new, keeps no head | the head of 2 | `added json 2.0.0`, exit 0, no word: 2.0.0 is withdrawn in the third record |
| keeps the head of 3, its tree placed, `heroes fetch` | the head of 2 | `kept json 1.4.2`, exit 0 |
| keeps the head of 3, **its tree absent**, `heroes fetch` of a pinned version | the head of 2 | **`older_head`, exit 2, nothing placed**: *try again in a minute* |
| keeps the head of 3, `heroes add` | the head of 2 | `older_head`, exit 2 |

So a second place that lags by a cache's minutes is not a curiosity: once the first place is down, it refuses every
program that has seen the newer head, attacked by nobody, for as long as the cache lasts. *The newer of two consistent
heads wins* covers both places answering and says nothing of this; C5 would. And today a program reads **one**
address, *"a program reads one index, which its catalogue's `index` line names"* (the client's own words, run).

### The coordinator's leaning, K, in three layers: attack the cut first

K was `security.md` § K whole, ten parts, all before the first release. The critic asked of each part when it stops being
changeable, and found that one cannot wait for the first signed head and two should not wait for 0.8.0 (its § 4). **The
leaning is now that cut, and the seats attack the cut before the parts: an item in the wrong layer is what this sitting
most needs to find.** *What waiting costs* is a user's cost, in one sentence.

**Layer one. Fixed for ever by the first real signed head.**

| the item | what waiting costs a user |
|---|---|
| **each file's size on its line of the listing** | a version published without them has its sum without them for ever, so for as long as it is installed its user's `heroes` learns how much to unpack from whoever sends it, under today's bound of 512 MiB a file |
| **a true word for the publisher**, in `name rebel heroes-lang` | whoever reads that record, in any year, reads the word chosen that day; a later kind of record may add to it and never take it back |
| **whether a `version` record names its commit** | a version logged without it tells its user nowhere, in signed words, which source it came from, until a later kind of record says it for that version |

With them, and nothing to choose: no head signed for a rehearsal under the real keys is ever published, and the bytes of
Rebel 0.1.0 are the ones it will keep.

**Layer two. In the release that first carries the client, 0.8.0, since a `heroes` left behind never learns better.**

| the item | what waiting costs a user |
|---|---|
| **the client reads all the log's records**, computes the root again, and takes versions and withdrawals from them alone | each 0.8.0 left behind would go on installing a withdrawn version, or missing a new one, under a genuine head and with no word |
| **the rule for a record of an unknown kind** | with none, the first new kind the log ever takes is refused, or misread, by every 0.8.0, whose user can add no package until they update |
| **one compressed stream a folder, and no container** | a 0.8.0 that reads loose files must be served loose files, nine versions of Rebel to a deployment, or be refused the day they stop (CLAUDE.md § 2 allows that before `1.0.0`) |
| **the order: the version's record proved before any byte of it is asked for** | each 0.8.0 left behind goes on writing names and bytes of a stranger's choice to its staging folder before it asks whether that version was ever published |
| *the critic's*: **the redirect rule and the lowest rate** | a host that sends two bytes a second holds an `add` for as long as it likes, and nothing is told (206 seconds, exit 0, the critic's run) |
| *the critic's*: **`compilers` chooses only among versions logged and not withdrawn** | a host can go on sending a user to an older, genuine version, told in a note |
| *the corrector's*: **where the client learns the places of the bytes**, one address in the code or a file that names them (Q10, Q15) | any later place, a git among them, then needs a new `heroes`, and whoever stays on 0.8.0 never has it |

**Layer three. Later, with nothing lost by waiting.** That heading is the leaning's claim, and the first thing to attack.

| the item | what waiting costs a user |
|---|---|
| **the second place** | while the one host is down, or has had enough of us, nobody installs a package they do not already have on disk, until a person points the address at another host |
| **the date**, a record or a third signature line | a new program, a clean checkout or a CI job that is shown last spring's genuine head cannot tell; and a 0.8.0 left behind never will, since it does not know to look |
| **the monitor** | a hidden record, or one no source explains, is noticed only if a user notices it; before there are users, by nobody and at nobody's cost |
| **the CI's sum of a version** | a version whose listing was made wrong by an accident is published as it stands, and put right by the next one |
| **the floor head**, compiled into a release | in the first release nothing: every genuine head older than its floor is one never published; from the second on, a new program accepts any older genuine head |

Where the ten parts went: K3 to layers one and two; K8 and K9's order to two; K7's keys and kept head stand as built;
K1, K4's date, K5's and K9's second place, K6, K7's floor and K10's age to three; K5's rule that a deployment drops no
published path is a program's, owed before the first deployment (§ 6).

**Where a free second place is cheap, and what the author was told.** They asked that nothing be ever spent and that the
traffic go elsewhere, and were told, as a proposal, that one of two hosts could fall and the other would serve. **With the
second place in layer three that is not true of 0.8.0**: the listing and the log have one home, and `fetch` places nothing
without them (`no_log`, run). The author is owed that sentence whatever the sitting adopts. Four forms, cheapest first:

1. **The bytes, from the public git the package was published from** (H12): it exists already for every package, costs
   nothing, and nobody keeps it alike. The price is in the client: `git`, a part's two fetches, and an address.
2. **A copy nobody's client reads**: the same folder pushed to a public repository. If the host stops, the address, which
   is ours, is pointed at another static host *"which no compiler sees"* (3224). An inference: nobody has done it or
   timed it, and it is a person's act.
3. **The bytes at a second static address**: the listing judges them, so no freshness is asked. 466 streams fit a release's
   1,000 assets and 500 uploads an hour (`hosts.md` § 1). The client gains an address and the rule for wrong, slow or
   absent bytes.
4. **The listing, the log and the head at a second address**: the one form that keeps 0.8.0 installing when the host is
   gone, and the dear one: a fresh checkpoint (T2), two heads one version apart (T3), two waits.

**What the leaning rests on that was run.** The report's runs 1, 3 and 5, made again by the writer over its fixtures with
another compiler and a third time by the critic: the withdrawal's pointer deleted, `added json 2.0.0`, exit 0, where the
honest index gives 1.4.2 and says why; the newest version's line cut from `versions`, `added json 1.4.2`, exit 0, no word;
the old head, above. And `whole_log.py` over the four indexes reads 485 or 462 bytes, computes each root again, and shows
both lies. **So the class is open in the client today**, under a genuine head.

**Where the corrector would push:**

1. **Is the date rightly in layer three?** The critic's own report says it both ways: its § 2 puts *the date, wherever it is
   written* before 0.8.0, its § 4 lets it come after. The words can wait, if the unknown kind's rule stands. A client
   that acts on them cannot, for whoever never updates.
2. **An unknown record, skipped and told, is told at each `add`, for ever, by every older release.** And a kind that means
   *stop* would be skipped like the rest. Should a record say of itself whether it may be skipped? The records are read
   strictly today, *"one record has one spelling"* (`signer/records.hero`'s header).
3. **Does the commit belong in layer one at all?** If a later kind of record can say it, waiting costs little; if H12 is
   adopted, it is what a git is asked for, and it could stand beside the address, unsigned.
4. **There is no tag to compute from.** `git tag --list` holds the language's, the milestones' and no package's. The CI's
   sum waits for Q2's answer, or names a commit.
5. **A date asks two clocks and a person.** The reader's machine must know the day, and every head past its date needs a
   new one a person signs (3395), where today's signer signs nothing when nothing is new. C3 answers the person and adds
   a key.
6. **Two places are two waits.** The client gives a dead host 30 seconds to connect (`compiler/fetch/tls_conn.hero`,
   `connect_ms: 30000`). Whoever's network blocks one place pays that at every `add`, unless both are asked at once.
7. **A stream is still opened before it is hashed**: the decompressor runs on what nobody vouched for, as today. The
   listing's sizes bound what comes out of it, where today's bound is 512 MiB a file.
8. **Is C8, one free place, enough for 0.8.0?** It is layers one and two. The seats say what would have to happen for a user
   of it to be worse off than under K whole.

**The report's own unverified list (its § L), beside the leaning as asked:** anything on Linux or Windows, unpackers
included; the real keys and any live host; that a dependency's withdrawal is not asked (read, not run); that the whole-log
check behaves the same in our client (Python alone); the one-stream reader in Heroes (Python alone); the limits, prices
and throttles, taken from `hosts.md`; how fresh a second checkpoint on GitHub would be behind its cache.

### Four things the seats settle with a command, before a verdict

- **T1, the part.** The folder cut against the whole stream and H8's bundles: bytes, requests and time for `strings`,
  `http` and a whole Rebel, from a server on this machine, and files a version, with and without an address made of the
  folder's lines. *compiler-engineer.*
- **T2, the address.** Which GitHub address carries a checkpoint with no stale cache, **read across a change**: a
  public file that somebody else's robot rewrites often, its truth taken with `git ls-remote`, the address polled
  beside it, the lag written down. No account, no write. *ffi-pragmatist; the historian says who does it already.*
- **T3, one version apart.** A client of two places, prototyped, over every cell of: kept head none, N, N+1; the first
  place at N, at N+1, dead, slow; the second the same. For `add`, for a pinned `fetch`, for a fresh checkout. The
  writer's bar, to be attacked too: **no cell refuses a pinned version whose bytes and record are there.**
  *compiler-engineer.*
- **T4, any public git** (H12): its (a) to (e), each with a run. (a) and (c) are the *ffi-pragmatist's*; (d), (e) and a
  part of Rebel by git in our own client the *compiler-engineer's*; (b) is both's, the hosts by the first and the client's
  work by the second; who did it before, and what it cost them, the *historian's*.

### The questions of H

- **Q8. The cut, then K or a route of the tables**: which item stands in the wrong layer, and what does its user lose? Then
  which of K's parts is owed by its own ground, and which only by another?
- **Q9. The stream**: a folder, a top-level entry, a face, or one; its address, by name or by the folder's lines; and does
  a stream's own hash (S1) add anything once the listing holds the sizes? **The author asked two things, and each is
  owed an answer in plain words**: why two archives, and can anybody in the middle cheat.
- **Q10. Where a client learns the two addresses.** The report builds both in the code, since a file that named one
  would let a liar send the reader's machine to any host (its § D); this brief had a file name them, the only door by
  which a host is added with no new `heroes`. And whose own index, named by a catalogue's `index` line, has a second
  place?
- **Q11. The ceiling.** 20,000 files hold 42 versions of Rebel by folder, 2,222 as one stream, nine as loose files. Is 42 a
  ceiling to accept, to lift by the address, or a reason to ask a git first?
- **Q12. Who deploys**: a person, or the CI given a folder already signed. In Heroes, by the direct-upload API: no
  `wrangler`, no script (CLAUDE.md § 10).
- **Q13. The GitHub half, if a second place is static**: which repository (a setting on ours binds the language's releases
  too), which tag, since `v` is the language's and a release *"carries one binary, Windows'"* (`.claude/rules/records.md` § Release
  tags), who attaches.
- **Q14. The news**: of the four guards against an old head (the date, the second place, the floor, the monitor), is one owed
  before 0.8.0 after all, and what does each cost whom? When a date has passed, does `add` refuse and `fetch` go on with
  a note, as the report recommends?
- **Q15. The author's: why can't GitHub be any public git?** (a) to (e) of H12, then the verdict they ask for: git first and
  the static copy second, the static copy first and git second, or neither, and in which layer. The answer is owed to
  the author in plain words, the price for a user with no `git` among them.

## 4. Question A, how a version reaches the index: what is built today

`wc -l` on each folder's `.hero` files, the evening of 2026-12-23:

| part | files | lines | what it does |
|---|---|---|---|
| `rebel/generators/package_index/` | 11 | 3,599 | `write <folder> <builds>`, `check <compiler>`, `build <compiler> <leg>`, `withdraw <folder> <name> <version>` (its `main.hero`'s header) |
| `.../package_index/signer/` | 21 | 6,840 | the log, the two signatures, `sign <index> <log> <keys>` |
| `.../package_index/uploader/` | 18 | 3,797 | `upload`, `trial`, `download`, to an S3 bucket. **Its S3 half stands only under H4 and H5** |
| `compiler/fetch/` | 68 | 18,918 | what `heroes add` and `heroes fetch` run |

**The project's route today, step by step** (read from the generator's header and
`docs/platforms/macos/INDEX-KEYS.md` § 5; run end to end by nobody the writer could find a record of, and
**never against a real host**, a question for whoever runs the trial):

1. a new folder `rebel/library/<version>/files`, committed and pushed;
2. the CI's legs each run `build <compiler> <leg>` and hand back an artifact `builds-<leg>`
   (`grep -n 'builds-' .github/workflows/ci.yml`: lines 1215, 1238, 1245, 2293);
3. `gh run download <run> --pattern 'builds-*' --dir <builds>`, by hand;
4. the generator's `write`, which refuses a version folder git does not see as committed, other bytes under a
   published version, and a version with an `extern` group no leg built;
5. the signer's `sign`, a person's act;
6. the uploader's `upload`, another. **Under K, H1, H2, H3 or H12 this step becomes a deployment, and under H1 and H2
   one more attaches the archive** (Q12, Q13).

INDEX-KEYS.md § 5 holds steps 5 and 6 and says only that the folder is the one *"the generator's `write`
fills"*; `git grep -l 'gh run download' -- docs rebel .github compiler` names `ci.yml` and the generator's
`main.hero` alone. **The writer found no page that holds the six in order.**

**The door's fixed places**, what a second package or a second publisher meets first:

- `packages.published()` (`rebel/generators/package_index/packages.hero`) returns one `Package`, `rebel`,
  whose `library` is a folder of this tree;
- `records.PUBLISHER`, `"heroes-lang"` (`signer/records.hero:36`), is written into the log for every new name
  (`signer/owed.hero:179`). The leaf is `name <name> <publisher>`, the publisher 1 to 128 bytes of printable
  ASCII with no space. The header says *"Who a publisher IS, the credential a package's author holds, is
  feature 3349's question, open"*. **A leaf is for ever**, so what that word means for the first name written
  is settled the day the first real head is signed;
- a git entry of a catalogue names `git`, `tag`, `commit` and `sum` and no folder inside the repository
  (spec § 1's example; `heroes add --help` lists `--tag`, `--path`, `--as`, `--index` and `-C`). Rebel stands
  at `rebel/library/0.1.0/files`, so a pointer to it needs that folder, and H12 needs it for the bytes too;
- **does a client show or check who published a name?** `grep -i publisher` over `compiler/fetch/*.hero`
  prints error texts and tests and no reader of the `name` record. Whether one should exist is Q3's;
- **does the generator refuse a package whose own catalogue holds a `path` entry (R6)?** `grep -n 'catalogue'`
  over the generator's eleven modules shows no such refusal, and `find rebel/library -name heroes.toml`
  prints nothing, so the case has never been met. A question, not a defect filed.

**What a stranger can do today with no index**, run on 2026-12-23 with the evidence compiler of § 9: a git repository
holding `kit.hero`, tagged `v0.1.0`; `heroes add "file://<repository>" --tag v0.1.0` printed `added kit v0.1.0`, exit 0,
and wrote `git`, `tag`, `commit` and both hashes; a program with `use <kit>/kit` then ran, printing `1`. The golden
`tests/golden/fetch/add-a-git-source.case` holds the same act. So what an index adds for a stranger is a short name, the
newest version found, the log, and bytes that outlive the repository (**not under H3, nor under H12 with no copy**).

**A precedent in the tree**: `rebel/examples/registry`, 39 `.hero` files and 7,118 lines (`find | wc`), a
package index in small and its client: pack, sign with the publisher's Ed25519 key, upload with a scoped
token, a server that validates, judges a name too like another, and limits rates (its README, read, not run).

### The routes, with what each would cost

**What was searched**: feature 3349's three names (a verb, a web upload, a pointer request); panel 235's
survey, Table 3 (Go, crates.io, pub.dev, npm, PyPI, Hex, JSR); panel 270's historian (Nimble, Swift Package
Index); panel 274's Q1b; the example above; and, on the web that evening, the pages the last column
names, **read through a tool that summarises a page**, so their quotations are the historian's to open and
check. **Not searched**: Debian, Nix, CPAN, CTAN, Conan, vcpkg, Hackage, NuGet, RubyGems. The list measures
this vocabulary and no more, and the historian is asked to break it. Costs are estimates by the place named,
and **none but rows 10 and 11 is built**.

| # | the publisher types | credential | what it costs here | what it gives up | who does it |
|---|---|---|---|---|---|
| 1 | `heroes publish`, the bytes uploaded | a long-lived token, from the environment | an 18th row of `compiler/cli/table.hero` (17 today, `grep -c 'Command('`) and 250 to 400 lines (274's compiler-engineer, § 9); **and a service that never sleeps**, a database, accounts, abuse; *"two weeks or more"* (M-published-packages.md:47, an inference by its own words) | the token leaks once and publishes for ever; the service cannot sign (§ 2) | crates.io, Hex (panel 235's Table 3) |
| 2 | the same, from the forge's CI | a short-lived OIDC token of the forge | row 1's, plus checking the forge's tokens in the service | no publisher outside the forges listed; crates.io's first release is manual (235) | crates.io, npm, PyPI, JSR |
| 3 | nothing: a web page takes a file | an account on our site | row 1's service, plus the site's accounts | the bytes uploaded need not be any repository's | not verified here |
| 4 | `heroes publish`, which checks and sends a **pointer**; the service reads the tag again | none in the client's source | the verb, and a small endpoint that answers | needs a forge both sides can read, and a server for the endpoint | Elm: `elm publish` checks the tag on GitHub, no local change since it, the archive built again, then registers name, version and commit; no token in https://github.com/elm/compiler/blob/master/terminal/src/Publish.hs, read by a reader's summary |
| 5 | **a pull request** adding a pointer to a repository | the forge's account | *"two to four days as an index of pointers"* (M-published-packages.md:48, the same inference), a request's format and a check on the pull request | a forge account; somebody or something merges | Nimble, Swift Package Index (panel 270); opam-repository and Julia's General, https://github.com/ocaml/opam-repository/blob/master/CONTRIBUTING.md and https://github.com/JuliaRegistries/General |
| 6 | **a comment** a bot reads | the forge's account, a collaborator of the repository | row 5's, plus a bot with rights on our side | a bot's credential is ours to keep | Julia's Registrator: *"Only collaborators on the package repository and public members on the organization"*, https://github.com/JuliaRegistries/Registrator.jl |
| 7 | **`git tag` and `git push`**, nothing else: the index reads tags of the repositories it knows | none | the reader of row 5, run on a clock or on request; a first registration still needed | a name must be tied once to a repository | Go's proxy, *"there is no such thing as a package repository account"* (235); Packagist, *"New versions of your package are automatically fetched from tags"*, https://packagist.org/about |
| 8 | any of the above, **signed by the publisher's own key** | a key registered at the first publish | key registration, loss and rotation, a second signature to check | PyPI removed PGP in 2023 (235's § 8); a lost key is a lost name | Terraform's providers, *"required to be signed"*, https://developer.hashicorp.com/terraform/registry/providers/publishing; our `registry` example |
| 9 | proof that a namespace is theirs, by DNS or by a file in a repository, then any of the above | the domain or the repository | a check at first registration | Heroes names are short and first-come (R20), not domains | Maven Central, https://central.sonatype.org/register/namespace/ |
| 10 | **the six steps above** | the project's own keys | built; a page that holds them, or one word that runs them | the project alone | this tree |
| 11 | a git tag and no index | none | built | no short name, no newest version, no log; ends with the repository | this tree |

**The writer's reading, to be attacked**: 5 and 7 joined, over 10. A name is tied once to a repository by a request that
is public and reviewed; from then on a version is what that repository's tag says, so a request to index version 1.2
needs no secret, since the truth is read from the repository and not from whoever asks. Where the generator copies the
bytes (every route of H but H3, and H12 with no copy) a deleted repository or a moved tag breaks no build, which answers
the price the author's variant names. We hand a publisher no token, no server of ours runs, and the one writer of R12
stays one. **Its weak side, for the seats**: the credential is then the publisher's forge account, and whoever takes
it or the repository publishes under the name; whether an account renamed can be taken by another person is the
historian's; it leans on one forge, which H12's own question turns: must the repository a request names be on GitHub?
And it is slow, a person signing each head.

### What is left to build now, what is decided now and built later

The writer's draft of the split, which Q7 judges (H's own split is § 6):

| | now | decided now, built later |
|---|---|---|
| the route | the project's: the six steps on one page or behind one word of the generator, run once whole against a trial of the host H names | the request a stranger sends |
| the request | its fields and its file's place, with Rebel's as the first one, read in place of `packages.published()` | the check on a stranger's pull request |
| the publisher | what the word `heroes-lang` in the first leaf means, since the leaf stands for ever | how a second publisher's word is proved |
| the refusals | R6 (`path`), R20 (C3's refusals), R10's build, asked of the project's packages by the generator | the same asked of a stranger's before anything is signed |
| withdrawal | the generator's `withdraw`, built | who may ask for one, and by which door |
| the command | whether `heroes` gets a verb at all | the verb, if yes |

## 5. The questions of A

- **Q1. Which route does the project publish by, now**, and is a page enough or must one word run it?
- **Q2. What does the door look like**: a request's fields, its file, where it stands, and whether the
  project's packages enter through it now, so the first stranger meets a door already walked through. What tag
  would a request for Rebel name? `vX.Y.Z` is the language's and nothing else starts with `v`
  (`.claude/rules/records.md` § Release tags are a third namespace).
- **Q3. Who is a publisher**: a forge account, a repository's address, a key, a domain. What the leaf's word
  means, whether a forge's numeric id belongs in it (an account's name can change hands: a question for the
  historian), and whether `heroes add` should ever show it.
- **Q4. Does `heroes` get a verb?** `.claude/rules/cli-surface.md` line 27 asks a new top-level verb for *"a
  proven overload"* of an existing one, and its line 22 a subcommand for a different artifact class; the file
  says itself that the two sentences pull apart. If yes: does it upload, send a pointer, or only check,
  applying R6, R20 and R10 before anybody is asked? If no: what refuses a stranger's mistake before it reaches us?
- **Q5. The credential.** Each route's row above; where a secret exists, it is read from the environment
  (`cli-surface.md` line 106), never argv, and never from a file in the user's home, a fifth input class
  (line 127).
  **And the answer to the author's refusal of 2026-11-17**: is a request a program reads, checks,
  builds and logs *"publishing left to git and a request by hand"*, or what those words lacked? The author's
  variant of six days later, and 3349's own text, which lists *"a pointer request"* among the routes, are
  what the writer found on the other side. If the sitting cannot tell, it is the author's question.
- **Q6. What a stranger's version is refused for**, by whom and at which step; what answers a second claimant
  to a name; who withdraws; and what happens when the repository behind a name is gone or taken over.
- **Q7. What the milestone's promise needs** (§ 2, *The milestone's own promise*) for 3223 and 3349 to close: the
  project's route alone, or the stranger's door built.

## 6. What must be settled before what, and whose word each point moves

**The deadline is the release that first carries the client, 0.8.0 by the arithmetic of panel 274's R11, and not
0.7.0**, which is out since 2026-12-06 (`gh release list`: *Latest*). `v0.7.0` holds the same address (`git show
v0.7.0:compiler/fetch/index_source.hero`, its line 50) and cannot read this index under any route: R11's release note
says so to its users. Nothing is owed to keep it working (CLAUDE.md § 2).

**The three layers of § 3 are the deadlines, and this section says whose word each moves.** Layer one is Q3's and Q9's;
layer two Q8 to Q11's and Q15's; layer three Q12 to Q14's. Beside them, for 0.8.0: the public keys and their spares, which
stand (3394, 3395). Beside the third: witnesses; one head a user in place of one a program; look-alike names and a delay
on new versions, before the first stranger; which company answers behind an address; the verb (Q1, Q2, Q4 to Q6).

*Later* is said of what stays changeable: Q1, Q7 and Q12 are still owed before the milestone closes, and the monitor
before there is anybody to protect. **A real head before 0.8.0 is owed by nothing**: the first release needs no floor.

### Points that move something the author has already ratified

The sitting may recommend each; **its resolution must name the ruling it turns, and the author ratifies that by name**.

| the point | what it moves |
|---|---|
| each file's size in the listing | **274's R2**, the line `<sha384 hex> <sha3-384 hex>  <name>`; with it the digits of the three `sum` examples of spec § 1 (lines 48, 54, 58), R4's, whose form does not move, and every golden sum a second time (R2 counts 52 distinct ones in `tests/golden/fetch` and 67 files in `tests/golden/check`) |
| one compressed stream a folder | **270's R3**, *"One address per file is a written choice"*, kept first because *"it lets a face fetch its own files"*, which the folder cut still does, **and the author's own *4c* of 2026-12-10**, *"one address per file stays"* |
| the bytes from a git (H12) | **270's R2**, *"a consumer of an index needs none"*, if git comes first with no copy behind it; the wording of 2026-11-17, *"the indexes as files a site serves"*; and it takes up the author's own variant of 2026-11-23 |
| the redirect rule, the lowest rate and the 30 seconds | **270's R1, first condition**, *"at most five redirects; 30 s to connect; a stall is under one byte a second averaged over 60 s"*, ratified by the author's *1a* |
| the client believes the records alone, not `versions` nor a `404` | how 274's R5 and 270's R3 were built (3223): the record asked for one at a time. R5's tree and its rule on the size stand |
| the date, `state <date> <next head by>` as the last leaf or a time in a third signature line, which today's client ignores (run) | as a leaf, **3394's**, ratified as three kinds; **R12**, which signs a head only when a leaf is new; and each renewal is a person's act (**3395**). As a line by a third key (C3), 3394's two keys |
| the publisher's meaning, the commit in `version` | **3394's leaf** |
| the floor head | **274's R8**, *"Not adopted: a recent head compiled into each release (Q3 (vi)), unbuilt, and no client doing so was found (historian K11)"*. Reopened by the report. In the first release it would refuse nothing, so R11's order need not turn |
| the checkpoint and the log at two places | the author's answer on **3224**, one host, R2. R8 stands, and its *"try again in a minute"* is no answer to the second place's lag |
| the CI's sum | **R10**, a leg's record says how a build ended and gains a sum |

**Not touched**: 274's R1, R3, R6 (a checkpoint's text stays three lines, wherever a date is written), R7 and R9; 3394's
origin and custody; 3395's spares and its rule on the test keys.

### Points the sitting decides

The cut in three layers (Q8); the stream, its cut and its address (Q9, T1); the bytes from a git, first, second or not
(Q15, T4); the root computed again from all the records; the order, record before bytes; the newer of two heads, and T3's
cells; what sends a client to the other place, and what it says; where the places are written (Q10); `compilers` choosing
among logged versions, once the client reads its list from the records; an unknown record's treatment; which GitHub
address (T2). **And two the report leaves to the author**: what a passed date does, and how long a head lasts. The seats
give the cost of each.

### Ordinary work, for issues and not for this sitting

**Drafts for the coordinator; nobody has filed one.** Those marked *today* are in the client as it stands.

- *Today*: `fetch` asks the log after every file is down (`index_source.hero:175-207`); `add` asks the head and the
  withdrawal first and the version's record last (both run again). A withdrawal or a version can be
  hidden: K8 closes it, and it is a defect whether K is adopted or not.
- *Today*: two bodies of 65,250 bytes put 132,796 KiB on the disk before the refusal (its run 8): the bound is 512 MiB
  a file, eight at once.
- *Today*: an empty folder, a file made executable and an extended attribute added to a placed package pass `heroes
  check` unseen (its run 10). The report would have the specification say so: that sentence would be the
  spec-warden's.
- *Today*: a pinned version since withdrawn is placed without a word, and a golden holds it so
  (`tests/golden/fetch/fetch-places-a-pinned-version-the-signed-log-marks-withdrawn.case`). 270's R3 rules that it is
  placed; telling it moves no ruling.
- The deploy tool that refuses to drop or change a published path; the monitor, with the comparison of the two places
  in it.

| the issue | the questions that touch it |
|---|---|
| **3224**, the index's host and its generator | all of H; the author's *go with R2* stands on it, and falls by K, H1, H2, H3 or H12 |
| **3394**, the leaf, the origin, the keys | Q3 and Q9 (the leaf's bytes, before the first head); Q14 (the date); Q12 (the bucket falls with R2) |
| **3395**, the spares, a person at each signature, the channels | Q14 (one act a renewal); Q12; Q13 (a language's release will carry other files, by 3395; `v0.7.0` carries none, `gh release view v0.7.0 --json assets`) |
| **3223**, the log, withdrawal, the client's side | Q8, Q9, Q10, Q14, Q15, T3 |
| **3225**, the `compilers` record | Q8: vouched for by TLS alone |
| **3349**, how a version reaches the index | Q1 to Q7, the CI's tag, and Q15: the request's git and the bytes' may be one |
| **2084**, the agent's plugin | none found: its channel is `marketplace.json` on the site (3395), not this index |

## 7. Where the old briefs, the reports and the request disagree, and what the writer checked

| # | they say | the writer found, and how |
|---|---|---|
| 1 | The request: decision **3394** has R2 | The host is the author's comment of 2026-12-20 on **3224**, with three reasons: publishing adds objects and never replaces the whole; no file ceiling; free at this size, 10 GB (`gh issue view 3224 --comments`). H1 fails the first two as written there: it meets Pages' ceiling, the reason Pages was refused |
| 2 | The first request: decided *before 0.7.0*. `security.md` § J saw the tag and asked | Before the first head, or before 0.8.0 (§ 3's layers); the coordinator corrected it on 2026-12-24 |
| 3 | The first request, of H1: *survives the loss of either host* | False for the metadata's host, **run**: `heroes fetch` with the log's files gone and every other served ends `no_log` and places nothing. `security.md` § A4 finds the same by reading; K whole answered it, and layers one and two do not |
| 4 | The request, of H1: *the only one that keeps the partial install small* | H4 and H5 do, unchanged; H8 would; the folder cut does; and so does a git, asked for one folder (H12) |
| 5 | `ours.md`: a user of `strings` pays 479 KB | 953 KB plain: the listing is asked whole. Its 33 files counted again, the same |
| 6 | `hosts.md`: a package of 2,150 files, an archive of **5 MB, assumed** | 2,142 files, 2,150 requests; **13.7 MB**, made and weighed. Its *about 2,000 archives* in 10 GB are about 727 |
| 7 | `ours.md`: 13,791,866 bytes; the request: 13.8 MB | 13,744,639 by `git archive` and `gzip -9`: another tar, the same thing |
| 8 | `ours.md`: 20,000 files hold about 3,300 versions of metadata | about 2,500, counting 8 files a version and not 6, and 2,222 with one stream beside them; all inferences |
| 9 | `ours.md` proposes Cloudflare **Pages**; `hosts.md` **Workers static assets** | Both pages say 20,000 files and 25 MiB. `hosts.md`: Pages' Browser Integrity Check cannot be turned off, a danger to a client that is no browser; `site/README.md:118`: Pages answers `200` for what is missing. The writer sides with Workers, whose `404` nobody has measured |
| 10 | `hosts.md`: GitHub first, Cloudflare's copy as the mirror; H1: Cloudflare first | Open (Q10). GitHub first spends the one host whose limit is unknown; Cloudflare first puts each install on the one whose terms are the vaguer |
| 11 | `hosts.md`: *one archive per package is right on every host*; `ours.md`: it costs the part its smallness | Both true, of different users. H8 is the writer's way between |
| 13 | `hosts.md` fails H4, R2's storage having no guard | Its reads cannot pass the free tier, by arithmetic; its storage grows by our uploads alone. The author's word is *rather blocked than paid*: does that arithmetic satisfy it? The sitting says |
| 14 | `hosts.md` doubts Cloudflare's *large files* clause | The Developer Platform's terms, § 8, read: *"Unlike most Cloudflare products, the Developer Platform can be used to host content"*. That a public registry of archives is what they mean is an inference |
| 15 | `ours.md` § 6: the archive's line under TLS alone *is enough* | Enough for what is placed, not for what is opened: the author's question, § 3's open defect |
| 16 | `history.md`: the failure of 2026-12-01 met callers **not logged in**, and its two copies of the report disagree on the hours | The hours are of two things: the notice stood from 18:47 to 20:27 UTC, the failure from 2026-11-30 20:15 to 2026-12-01 18:40, and it *"appeared to affect unauthenticated downloads, including automated tools and CI workflows"* (GitHub's feed, read again). Two more, 2026-11-08 and 2026-11-09 (F3). **That is our client's case** under H1, H2 and a second place on a release |
| 17 | `ours.md`: request counts read from the code | **Run** against a server's log: `add` is the files and 8, `fetch` the files and 5 |
| 18 | The old brief's A1: *the generator copies the bytes in, so the index stays the files a static host serves* | Rewritten (§ 1): kept by every route but H3, and *files* becomes an archive under H1 and H2 |
| 19 | The old brief, by panel 270's R3: *one address per file* | Kept by H1, H4, H5; made content's by H6; dropped by H2 |
| 21 | `security.md` § K: *the tag is made*, and the CI computes from it | No package has a tag: `git tag --list` (§ 3, the fourth push) |
| 22 | `security.md` § G: a stream for each of 347 top-level entries, for whoever wants a part | Its total counted again, the same; `strings` pays 1,688,065 bytes by it, fifteen times its bundle, and 111,207 by the critic's folder cut |
| 23 | `security.md` § D: both addresses built in the code; this brief's Q10: a file names them | Open (Q10). Each has its price: a new `heroes` for a new host, or a file that can lie. H12 cannot be built with the first |
| 25 | `security.md`: runs on `r-dt-next` at `b6ddc6399`, another compiler | `git diff --stat 210b463da b6ddc6399 -- compiler/fetch compiler/verify rebel/generators` prints nothing: the same client and signer. Runs 1, 3, 4 and 5 made again, the same answers |
| 26 | This brief until 2026-12-24: S2's lengths *change every `sum`*, put as a price | A price paid once if it is paid now: no real head is signed (`index_keys.hero:61`, `TEST_KEYS`) |
| 27 | This brief until 00:31, ten facts | False, by the critic's rows 11, 12, 14, 30 to 33, 42, 46 and 51; each is put right in its place |
| 28 | The critic's own report: its § 2 has the date before 0.8.0, its § 4 lets it come after | Open: § 3's first push. The cut follows its § 4 |
| 29 | `ours.md` § 6, R2 (a), and H3's row: the repository comes whole | True of today's client and of an archive, not of git: one folder in 11,901 bytes of 556,520, and so on two more forges (H12, run) |

## 8. The seats, three and the critic

Only the seats whose input differs (CLAUDE.md § 4, CL-023).

| seat | what only it holds | what it runs in its own copy |
|---|---|---|
| **compiler-engineer**, a veto | the client, the generator, the signer's records and the uploader, priced in the live tree | T1 and T3; the listing with its sizes, the streams' reader and the root computed from all the records, prototyped; H12's (d) and (e), and a part of Rebel taken by git; the direct upload's request sent to a server of its own; the request file in place of `published()` |
| **ffi-pragmatist**, a veto | the platforms' own TLS, decompressors and `git`, which read what a stranger's host sends | T2; H12's (a), (b) and (c); our client against a real GitHub release asset, its redirect included, on three platforms; the hostile stream and the slow host against the client's own decompressor and bounds; Windows' names |
| **historian**, no veto | the pages | nothing: `history.md` and `security.md`'s precedents checked at their sources; who takes a package from any git, who dates a head, who compiles one in, and what each broke |
| the critic, both passes | what the briefs and the synthesis left out | |

**Not convened, and what would change it.** *spec-warden*: K moves the digits of three `sum` examples of spec § 1 and
no rule, priced at the landing as 274's R4 priced them; a folder in a git entry, which H12 and A's request may need; a
sentence on what a placed tree's check does not see (§ 6), a verb, or a line on publishing brings this seat in before the
synthesis. *llm-ergonomist*: **no paid blind reading is
asked for**, and no other paid run either, a blind reading being of a sentence and none moving. The paid run the old
brief priced went with its question to panel 278, where it is still not authorised.

**The security reading**, `research/security.md`, is an input of every seat and is no seat's verdict: its author ran
its twelve rows on macOS alone and lists what it could not verify (§ 3). The critic's first pass over
these briefs is `docs/panel/277-reports/critic-briefs.md`; its lines are those of the text before this one.

## 9. The compiler and the copies

- **The evidence compiler** is `.claude/worktrees/dt-reserved/build/own-stage2`: `heroes 0.7.0`, `sources
  47c1e8d4213d4cf7`. **It is not this tree's**: `provenance.tree_sources` (`.claude/hooks/provenance.py`) gives
  `57527ab6008356b8` here. **Between the two, `git diff --stat c055dd981 210b463da -- compiler/fetch rebel/generators`
  prints nothing**: the client and the generator are the same text; `compiler/cli` and `runtime` moved. A seat that
  rests a verdict on a run repeats it with its own.
- **Your copy** is `.claude/worktrees/277-<seat>/`, made with `git worktree add --detach` at the commit that carries
  these briefs, then `rm -rf build`; your compiler is the first stage whose `--version` reads the tree's key, built from
  the seed in it (`clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`, then `./heroes build compiler/main.hero
  -o <stage>`). Each stage is its own command, in the background. Never another seat's copy, never the trunk's binary.
- **Your report** is `docs/panel/277-reports/<seat>.md`, in the coordinator's worktree, written as you go.
- **No account is opened, no bucket or Worker made, nothing deployed or uploaded, no paid run, no API request, no write
  to GitHub, no push.** `gh auth status`, never `gh auth token`. **Nothing of
  the project's real keys, wherever they stand, is read, listed or run**, and nothing is signed with a real key.
- A request to an outside service carries no name, address or project of the author's.
- **The security reading's runs are made again only against your own copy**: a `file://` index or `https://127.0.0.1`,
  the fixtures of `tests/golden/fetch`, a certificate you make and throw away, no key committed. Never a live host.
- A `git` run against a public forge is anonymous and reads: `GIT_CONFIG_GLOBAL=/dev/null GIT_CONFIG_NOSYSTEM=1
  GIT_TERMINAL_PROMPT=0`. A git server you make stands on 127.0.0.1.
- An archive or a page fetched is untrusted: its own empty folder, no program run from inside it.
- The repository is public: no personal path and no user name in a report.
- A program that may not end is built and its binary run under `timeout`, its output to `/dev/null` or through
  `head -c`.

## 10. What the writer could not verify

1. **An assets-only Worker's answers**: the real `404`, a `no-store` on three files, whether the listing travels
   compressed, how long a deployment takes to reach everywhere. No account of ours was asked. **A trial of one version
   settles all four, and it is the author's act.**
2. **The tree's own compiler.** The runs of § 3 and § 4 are the evidence compiler's, whose `compiler/fetch` is this
   tree's and whose link and runtime are not (§ 9).
3. **GitHub's limit on anonymous downloads of a release's files**: no number found, by the writer or by any report;
   and **how any of its addresses behaves across a change** (T2): the writer read headers, one request each. The same for
   an anonymous `git` fetch: which forge refuses it, after how many, is unread.
4. **Our own client against a GitHub release**: only `curl` was tried, on another project's asset (one redirect, two
   hosts, `206` to a range).
5. **Whether anything can be billed under H1 at all**: four pages say no; no page promises it for ever, and an
   attacker's traffic is Cloudflare's to bear or to refuse.
6. **Every estimate of versions**: arithmetic on one package's three intervals of 2026-12, on no other's.
7. **The cost of every client change**: nothing of K, S1, S2, H1 to H3, H6 to H12 or C1 to C8 was built in Heroes. Rebel's own
   tar modules are 928 lines in 4 files (`wc -l`), which the compiler does not use.
8. **The project's six steps, whole.** The writer ran none. Whether `write` refuses a package with a `path` entry (R6)
   is open.
9. **Every web page**, read by a summarising tool in one evening, § 4's table and § 3's; a quotation is the historian's
    to open. The row for Elm says there is no credential in the client's source; what its registry asks is unread.
10. **Whether decision 3395 forbids a service that publishes alone**: an inference from two records.
11. **Whether a request a program reads is what the author refused on 2026-11-17**: theirs to say.
12. **The author's words of 2026-12-23**, § 1's and the ruling on 3349: the coordinator's relay.
13. **The costs of § 4's routes 1 to 9**: estimates of their sources, none measured, and *"two to four days"* was
    written before the log, the signatures and R10 existed.
14. **`security.md`'s runs 2, 6 and 10**: taken from it. Its § L stands in § 3.
15. **Whether a client that believes the records alone can drop the tiles, the pointers and the consistency proof**:
    the writer thinks so, since the root of any smaller size comes from the same records; nobody has built it.
16. **A part of a package by git in our client**, a commit no branch reaches any more, and any of it
    on Linux or Windows: unrun (T4). The corrector's three repositories were small and asked once.
17. **Every sentence of *what waiting costs***: a reading of the code and of the runs named, not a run of its own.
