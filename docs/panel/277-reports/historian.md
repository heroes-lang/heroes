# Panel 277, historian: who did this before, and what happened to them

*Passages on how the project keeps its credentials, and on points judged apart from this sitting, are not published.*

Advisory, no veto. Every page marked **V** (verified) was opened on 2026-12-24, the day the session gives; this seat had
no shell, so no hour is written. The page reader returns extracts of at most about 125 characters, so a quotation is as
it returned it, not compared with the page's source. **U** (unverified) means a search summary, a page that would not
open, or a page that does not say it. *Inference* is written where a sentence is mine. The Guix paper alone was read page
by page. Nothing was built, and no query named this project or its author.

## verdict

- **H: approve layers one and two of the cut; object to layer three's heading, *with nothing lost by waiting*.**
  Hackage is the nearest whole precedent of K, and its second address saved its users twice, once from the loss of the
  host (2018) and once from the publisher's own bad head (2023) (P1). The second *place* can wait. What cannot is the
  client's ability to learn of one: the slot belongs in 0.8.0, in a signed file, and so does C5.
- **H12: approve as the second place of the bytes; object to a git with no copy behind it.** Julia was exactly H12, went
  to its own servers, and kept git as the fallback (P8). Go did the same (P9). Which of the two is asked *first* is not
  settled by precedent: Go and Julia ask the copy first, Conan and Guix the origin (P12).
- **A: approve routes 5 and 7 joined over 10, on three conditions**: a numeric owner id beside the name (P27), the
  generator treated as the first victim of a hostile git (P14), and a word in the first leaf that stays true when
  strangers come (P26). Elm shows that a request needs no credential when the server reads the tag itself (P22).

## precedents

### H: a metadata host lost, and a second address for a signed head (point 2)

**P1. Hackage. V.** TUF's design: root keys kept offline, a machine-signed timestamp, a signed list of mirrors, an
append-only index.
- 2018-04-12: the main server was deleted by mistake, *"about a day of Hackage downtime"*. `cabal-install` *"is able to
  fall back to mirrors relatively seamlessly (and securely!)"*. Lost was what the mirrors did not hold: manual
  documentation, deprecations, maintainer groups. https://blog.hackage.haskell.org/posts/2018-04-26-downtime.html
- 2023-07-11: a root rotation published a signature by an unknown key, and strict clients refused the whole file
  (*"Unknown key"*) from 1:29 to 8:16. cabal fell back to a mirror whose **older** root lacked the bad key, and the
  update went through. https://discourse.haskell.org/t/hackage-failure/6953
- Where the addresses are learnt (Q10): the mirror list *"is signed by the mirror key"*, itself signed by the root
  (https://raw.githubusercontent.com/haskell/hackage-security/master/README.md); *"mirrors do not need to be trusted"*
  (https://www.well-typed.com/blog/2016/09/hackage-reliability-via-mirroring).
- The price of a date at a second place: its API lets the clock be skipped for when *"the main server is down for longer
  than the expiry dates used in the timestamp files on mirrors"*.
  https://hackage-content.haskell.org/package/hackage-security-0.6.4.0/docs/Hackage-Security-Client.html

Three lessons for K, each an inference. A second address also protects from *our own* bad head, which no brief counts. An
unknown signature or record is better skipped than refused. A dated head at a second place dies while its signer is away.

**P2. OpenTofu, the nearest match in shape, failed in both halves. V.** `history.md` says *none found*; its status feed
holds three. https://status.opentofu.org/feed
- 2026-06-08, 08:02 to 09:59 UTC: *"Downloading providers and modules from GitHub erroring due to GitHub outage"*, the
  bytes' half.
- 2025-08-13, 10:35 to 12:41 UTC: *"OpenTofu registry is incorrectly rate limiting some users"*, a rule *"mistakenly
  firing"* in front of the static half.
- 2026-11-11, 14:00 to 18:06 UTC: *"Registry Index is Stale"*.
- 2025-11-18, about two hours in Cloudflare's own outage: **U** for the registry (a third party's tracker), **V** for
  Cloudflare, 11:20 to 17:06 UTC, https://blog.cloudflare.com/18-november-2025-outage/ .

Its R2 is **sponsored by Cloudflare**, not a free plan (*"Here we owe a big thanks to Cloudflare"*), and it says that
*"partial uploads to R2 can leave incomplete data"*. **V.** https://opentofu.org/blog/building-the-opentofu-registry/

**P3. Bazel. V.** The certificate expired *"On 2025-12-26, at 07:35:39"*, about 13 hours, index and mirror together. The
cause was a change of 2025-10-30 to its DNS records; renewal failed from *"Around 2025-11-26"*, and *"these failures
never triggered any notifications"*. Its advice to users: a filled download cache and an up-to-date lockfile.
https://blog.bazel.build/2026/01/16/ssl-cert-expiry.html

**P4. Elm, 2020-01-23. V.** The index answered *"502 Bad Gateway"*, *"This has happened once before"*; those who cached
`~/.elm/` *"did not experience any downtime on CI"*.
https://discourse.elm-lang.org/t/what-to-do-when-elm-package-registry-is-down/5048

**P5. An older head at the second place (T3, C5). V for two systems.**
- Go's client: an older head is `msgPast`, *"msgPast means msg was from before c.latest"*; it is checked for consistency
  and the kept head stays; only an *inconsistent* one is a `SecurityError`.
  https://raw.githubusercontent.com/golang/mod/master/sumdb/client.go
- apt: *"treat older Release files than we already have as an IMSHit"*, that is, as *not modified*, silently, because such
  errors come mostly from mirrors out of step and teach users to ignore them.
  https://github.com/Debian/apt/commit/6bf93605fdb8e858d3f0a79a124c1d39f760094d
- Fedora's metalink listing the previous checksums for a few days: **U**, its ticket stands behind a wall.

I found no system that refuses a *pinned* version because a mirror is one head behind, so today's `older_head` in the
third row of the shared brief's two-places table has no precedent I know, and **C5 is what these two do**. Go also gives a
signed head a second address with no new trust: a proxy may serve the database under `/sumdb/<name>/`, and `404` or `410`
on its `supported` file sends the client to the origin.
https://raw.githubusercontent.com/golang/proposal/master/design/25530-sumdb.md

**P6. GitHub's release downloads. V.** The brief's figures match GitHub's feed
(https://www.githubstatus.com/api/v2/incidents.json). **Before 2026-10-30 there are more**, anonymous callers again:
- 2026-06-08, about 06:30 to 08:36 UTC, *"isolated to unauthenticated traffic"*, workflows that *"depended on release
  downloads"*; by its hours, P2's first incident from the other side (inference).
  https://blog.github.com/news-insights/company-news/github-availability-report-june-2026/
- 2025-12-22, 22:01 to 22:32 UTC, *"Unauthenticated requests from Actions jobs, such as release downloads, were also
  impacted"*. https://blog.github.com/news-insights/company-news/github-availability-report-december-2025/
- 2026-08-17: that release *assets* were hit is **U**; GitHub's report for August does not name them.

So five on record in about a year, and the caller they hit is ours.

**P7. A sync or a deployment that deletes. V.** Arch Linux, 2009-08-16: a backend script removed many packages from the
central server, and the mirrors that synced deleted them too; caught about six hours later.
https://archlinux.org/news/package-deletion-issues/ . A mirror is no backup against a mistaken deletion unless it refuses
one, which is K5's rule.

### H12: the bytes from any git (point 8b)

**P8. Julia, H12's own shape. V.** A registry of metadata and tree hashes, the bytes cloned from the author's git by
libgit2 or the `git` program. https://pkgdocs.julialang.org/dev/protocol/
- Why it left: *"It is possible for authors to delete code repositories of registered Julia packages"*; git was *"an
  ongoing headache, especially behind firewalls and on Windows"*; *"A large set of protocols and an unbounded list of
  servers needed to be whitelisted"*. The last answers *why not any public git* from the side of a user in a company.
- What it kept: `JULIA_PKG_SERVER=""` *"disables package server usage and forces git clones"*.
  https://pkgdocs.julialang.org/v1/registries/
- On 2020-08-04 the fallback saved people: 1.4 outside Windows warned of the wrong archive, took a git checkout, and got
  the right code. https://discourse.julialang.org/t/pkg-downtime-incident/44288

**P9. Go. V.** `https://proxy.golang.org,direct`: its own copy first, git second, and second only on `404` or `410`. The
brief quotes the page rightly (*"takes on the security risk of running the version control commands using a custom
sandbox"*). `GOVCS` defaults to `public:git|hg,private:all` since 1.16, since a malicious server may *"cause the invoked
version control command to run unintended code"*. https://go.dev/ref/mod . Why the mirror: *"source code that is no longer
available from the original locations"*, 2019-08-29, https://go.dev/blog/module-mirror-launch . What the copy hides: *"you
can keep fetching a module from proxy.golang.org long after the upstream version has disappeared"*, 2021-08-06,
https://drewdevault.com/blog/goproxy-breaks-go/ .

**P10. A git host nearly shut a whole language out. V, and in no brief.** SourceHut announced it would *"disable git
access for the Go Module Mirror on February 24th, 2023"*: about 2,500 requests an hour, about 70% of its git host's
outgoing traffic, up to 4 GiB a day for one module. Called off on 2023-01-31, once Go's team stopped the refreshing.
https://sourcehut.org/blog/2023-01-09-gomodulemirror/ . **A small forge is a party with a bill of its own.** H12 moves our
cost onto strangers who never agreed to it, and an index that polls tags on a clock, one way to run route 7, is what
angered this one. Read a repository on request instead.

**P11. Others who went the same way. V but where said.**
- Swift, SE-0292: *"The Git repository for a dependency can be moved or deleted"*; a tag *"can be reassigned to another
  commit at any time"*; a clone *"is expensive for both the server and client"*. It added a registry beside git.
  https://raw.githubusercontent.com/apple/swift-evolution/main/proposals/0292-package-registry-service.md
- Deno, 2020-08-03: *"we would hit API limits, and the code could change out from under users"*; moved to its own bucket.
  https://deno.com/blog/registry2
- Packagist, 2026-07-07: *"Our next goal for immutability is now to provide immutable artifacts for each version"*, on its
  own hosts, not done. https://blog.packagist.com/immutable-versions-on-packagist/
- crates.io refusing git dependencies at publish, and Nimble's dead entries: **U**, no count found.

**P12. Origin first, a copy behind: the counter-precedents. V.**
- Conan, 2023-10-03: *"first attempt to find the sources on the original server"*; *"if that fails, it will fall back to
  our server"*. https://blog.conan.io/2023/10/03/backup-sources-feature.html
- Guix (https://arxiv.org/abs/2405.15516, read whole): of 1.4.0's 20,184 sources, 3.6% were gone after one year (726
  packages); of 1.0.0's 8,794, 8.5% after five. It falls back to **Software Heritage**, a free public archive that can be
  asked *by a git commit's hash*, when the origin is unreachable.

**A free second place for H12's bytes that no route of `00-shared.md` names** is that same Software Heritage; `history.md`
§ 5 item 4 has it. It costs nothing and is asked by commit. Its limits: 120 anonymous requests an hour (V,
https://archive.softwareheritage.org/api/); making an archive ready *"can take from minutes to days"*; and Guix's fallback
did not fire on a hash that *differed*, only on an address that failed. So it is a last rescue and not a mirror, and our
own rule must send wrong bytes to the other place too. Its terms of use were not read.

**P13. Where the address stands (Q15 d): outside what is signed, and movable. V.**
- Packagist lets an address change only if *"the old and new reference must be the identical full commit hash"*, checked by
  fetching from the new one (page of P11). This is the rule to copy.
- Julia: a transfer is one *"in which you edit the repo URL in the package's Package.toml file"*, by a pull request.
  https://raw.githubusercontent.com/JuliaRegistries/General/master/README.md
- Zig's manual: *"packages do not come from a `url`; they come from a `hash`"*; the address is *"just one of many possible
  mirrors"*. https://raw.githubusercontent.com/ziglang/zig/0.14.0/doc/build.zig.zon.md . What it costs when the address
  belongs to the user: *"if that URL goes dead the depender has to edit their manifest"*.
  https://nesbitt.io/2026/07/09/unboxed-zig.html

**If the `version` record names its commit, forty digits are not enough for ever. V, and in no brief.** Git's own page, of
3.0: *"The default hash function for new repositories will be changed from "sha1" to "sha256""*, once libraries,
applications and forges are ready. https://git-scm.com/docs/BreakingChanges . GitLab has it as an experiment since
2024-08-19 (https://about.gitlab.com/blog/gitlab-now-supports-sha256-repositories/); GitHub's state is **U**. A leaf that
stands for ever admits both lengths from the first head, or leaves the commit outside, beside the address.

**P14. What a hostile git did, by advisory and date.** To a client:

| advisory | what | |
|---|---|---|
| CVE-2026-113408, git 2.56.1, 2026-11-10 | *"A malicious server can supply a name containing path-traversal components"*, on cloning an **empty** repository | V [1] |
| CVE-2026-111760, the same release | *"An attacker-controlled Git server can exploit this discrepancy to replace a clone's `.git` file or directory"*, recursive clones | V [1] |
| CVE-2025-48385, git 2.50.1, 2025-07-08 | *"the remote end can cause the client to write the bundle to an arbitrary location"*; closed by `transfer.bundleURI=false` | V [2] |
| CVE-2025-48384, the same release | a submodule's path; a hook run, recursive clones | V [2] |
| CVE-2025-68119, Go, 2026-01-15 | version strings handed to `git` *"could allow an attacker to write to arbitrary files"*; Go now refuses those that begin with `-` or `/` | V [3] |
| CVE-2022-46176, Cargo, 2023-01-10 | SSH host keys unchecked; it reached people whose **own git configuration** rewrites HTTPS to SSH | V [4] |
| CVE-2024-32002, CVE-2018-16873, CVE-2017-15041 | | U |

And to the **index**, which is worse:

| who | what | |
|---|---|---|
| CocoaPods' trunk, 2015-06-04 to 2021-04-19 | the server validated a stranger's address with `git ls-remote`; `--upload-pack` injected; *"a remote code execution bug in the central CocoaPods server holding keys for the Specs repo"*; every session wiped | V [5] |
| Packagist, CVE-2021-29472 and CVE-2022-24828 | a crafted address, then crafted branch names; Packagist.org named as vulnerable | V [6] |

[1] https://blog.github.com/open-source/git/git-security-vulnerabilities-announced-7/ ,
[2] https://blog.github.com/open-source/git/git-security-vulnerabilities-announced-6/ ,
[3] https://openwall.com/lists/oss-security/2026/01/15/3 ,
[4] https://blog.rust-lang.org/2023/01/10/cve-2022-46176/ ,
[5] https://blog.cocoapods.org/CocoaPods-Trunk-RCE/ and https://justi.cz/security/2021/04/20/cocoapods-rce.html ,
[6] https://blog.packagist.com/composer-command-injection-vulnerability/ and
https://blog.packagist.com/cve-2022-24828-composer-command-injection-vulnerability/

The brief's runs used git 2.98.0, of 2026-12-21 (https://noise.getoto.net/2026/12/21/highlights-from-git-2-98/), later than
both fixes by its date.

**P15. A copy is taken once, at publication.** A copy of git packages for Swift found that *"archive construction is not
reproducible, so any resync of an affected package publishes a new checksum"*: **V**, 2026-08-01,
https://github.com/tuist/tuist/issues/12195 . Its outage of 2026-08-03, about ten hours and 22,113 versions, is **U**: the
page timed out three times.

### Point 1: `history.md` held to its pages

| the claim | reading |
|---|---|
| Elm, 169 of 1,860, 2024-05-17 | **right**; its causes are listed with no count each, so *most cases* says more than the page; the shared brief's wording is the better. https://discourse.elm-lang.org/t/9-of-elm-packages-are-broken/9789 |
| GitHub's archives, 2023-01-30, 7 hours | **right**. https://blog.github.com/news-insights/company-news/github-availability-report-january-2023/ |
| Julia, 2020-08-04 | **right**, and lacks the half in P8: outside Windows 1.4 warned and went to git |
| Bintray, 2021-05-01 | **right**. https://brew.sh/2021/04/12/homebrew-3.1.0/ |
| GitHub's limits, 2025-05-08 | **right**; release downloads are not named. https://blog.github.com/changelog/2025-05-08-updated-rate-limits-for-unauthenticated-requests/ |
| OpenTofu, its split and who pays | **right**; *known failure: none found* is **wrong** (P2) |
| Bazel's certificate, renewal failing *for a month* | **right**; the cause is a month older (P3) |
| Guix, 3.6% and 8.5% | **right**, read in the paper's Table 1 |

### Point 3: `security.md` held to its pages

| the claim | reading |
|---|---|
| apt's `Check-Valid-Until`, on by default, against replay | **right**. Its neighbour matters too: `Check-Date`, on, refuses a file from the future past 10 seconds, the wrong clock's case. https://manpages.debian.org/unstable/apt/apt.conf.5.en.html |
| TUF, an expired timestamp not trusted | **right**: *"discard it, abort the update cycle, and report the potential freeze attack"*. https://raw.githubusercontent.com/theupdateframework/specification/master/tuf-spec.md |
| TUF lists *slow retrieval* (its § A2) | **more than the pages say**: neither that specification (1.0.37, 2026-10-08) nor https://theupdateframework.io/docs/security/ holds the words; both list *endless data*. The defect it names was run, and stands on that run |
| `GOPROXY`'s comma and pipe | **right** (P9's page) |
| Cargo's CVE-2022-36113 and 36114 | **right**; not carried: *"Users relying on crates.io are not affected"*. https://blog.rust-lang.org/2022/09/14/cargo-cves/ |
| CVE-2025-62518 | **right**. https://edera.dev/stories/tarmageddon |
| Immutable releases | **right**; the release itself can still be deleted. https://docs.github.com/en/code-security/concepts/supply-chain-security/immutable-releases |
| Cloudflare's direct upload and rollbacks | **right**, the second with a bound: *"the 100 most recently published versions"*. https://developers.cloudflare.com/workers/static-assets/direct-upload/ |

### Point 4: a date in what is signed

**P16. What broke when it passed with nobody there. V.**
- Mozilla, 2019-05-04: an intermediate certificate expired and *"nearly all add-ons share the same"* one; the hotfix
  *"suppressed re-validating the signatures"*. https://hacks.mozilla.org/2019/05/technical-details-on-the-recent-firefox-add-on-outage/ .
  On 2025-03-14 a root expired, and an old Firefox *"will not be able to use their add-ons"*.
  https://blog.mozilla.org/addons/2025/03/10/root-certificate-will-expire-on-14-march-users-need-to-update-firefox-to-prevent-add-on-breakage/
- Docker Content Trust: the official images' oldest certificates expire from 2025-08-08; the advice is *"unset
  DOCKER_CONTENT_TRUST"*. https://www.docker.com/blog/retiring-docker-content-trust/
- HashiCorp, 2026-04-18: the key had been extended two months before, and copies embedded in tools failed all the same: *"An
  advisory cannot update those copies"*.
  https://scalr.com/learning-center/hashicorp-gpg-key-expired-fixing-terraform-download-errors
- Debian's snapshot archive asks for `check-valid-until=no` to read its older entries. https://snapshot.debian.org/

**What they did then**: stop checking, or tell the user to switch the check off. HashiCorp lengthened the date, and that did
not reach the copies already out.

**P17. The client first, the date later (the first of the corrector's pushes). V.** cabal from 1.24.0.0 to before 3.10.2.0
*"skip the verification of the key policy file's expiration timestamp"*. When 3.10.2 began to check, repositories *"were not
keeping their timestamp.json up to date"*, and users were handed `--ignore-expiry`.
https://haskell.github.io/security-advisories/advisory/HSEC-2023-0015.html ,
https://discourse.haskell.org/t/cabal-install-3-10-2-0-released/8009/11 . **A date nobody checks is not kept, and the clients
left behind never check it.** So waiting costs what the layer-three table says it does, and that is not nothing.

**P18. The gentlest form on record. V.** Chrome *stops enforcing* certificate transparency 70 days after its last update
rather than refusing. https://googlechrome.github.io/CertificateTransparency/ct_policy.html . It leans the same way as the
report's *`add` refuses, `fetch` goes on with a note*.

**P19. A machine's key for the date (C3). V.** TUF: that key *"must be kept online"* and *"the risk posed to clients by the
compromise of this key is minimal"* (the specification above); Hackage does so. No theft of one found, after a shallow
search. **The trap**: GitHub's scheduled workflows are *"automatically disabled when no repository activity has occurred in 60
days"*, which stops a renewing robot, and a monitor, in the very silence they are for.
https://docs.github.com/en/actions/reference/workflows-and-actions/events-that-trigger-workflows

### Points 5 to 8

**P20. A floor compiled in: 274's K11 has a counter-example outside package managers. V.** Bitcoin Core ships
`nMinimumChainWork` and `defaultAssumeValid`, moved before each major release; the cost is a line of its release checklist
and a reviewer's recheck. https://raw.githubusercontent.com/bitcoin/bitcoin/master/doc/release-process.md . It dropped its
older, *hard* checkpoints and kept the minimum (https://mirror.b10c.me/bitcoin-bitcoin/31649/). No package manager found
doing it.

**P21. A client that reads the whole list (K8). V.** RubyGems: `/versions`, one file, *"append only during the month"*, read by
ranges, and *"recalculated at the start of each month, removing yanked rubygems"*
(https://guides.rubygems.org/rubygems-org-compact-index-api). **A signed log cannot be compacted so**, and ours only grows;
at the security report's 230 bytes a record that is far off. A stranger's hidden record found by reading a log whole: none
found. What did reach a log by mistake: Google's Android log took a test package at index 39, and *"No entries ... can be
rewritten"*, 2025-12-04, https://developers.google.com/android/binary_transparency/google1p/errata . That is layer one's rule on
rehearsal heads.

**A signed head at a GitHub address (T2). V.** GitHub's staff on `raw`: files answered `max-age=86400` in place of 300, some
caches not clearing, *"We had fixed the problem with raw files"*, February 2023, and users reporting it again in 2024 and
2025 (https://github.com/orgs/community/discussions/46691). **Five minutes is a promise that has broken**, which supports C1,
a ref and then a commit. Sigstore keeps its *test* TUF repository on GitHub Pages and the real one on Google's storage
(https://www.github.com/sigstore/root-signing-staging/blob/main/docs/infrastructure.md). `serverless-log`, a log kept in a
GitHub repository, *"will be archived in early 2027"* (https://github.com/transparency-dev/serverless-log).

**Free and static, at size (point 8). V.** Homebrew's index, the metadata of its default installs, is *"JWS-signed and verified
by Homebrew before use"* and *"generated and served from GitHub Pages"*
(https://docs.brew.sh/Homebrew-Security-and-Supply-Chain), rebuilt by an Action *"run periodically"*
(https://github.com/Homebrew/formulae.brew.sh). **It is the strongest precedent found for a signed index on a free static
host**, its bytes standing elsewhere. That page says nothing of an old file served again. A free Cloudflare account closed for
package traffic: only a forum's word (https://news.ycombinator.com/item?id=34235237, plan not stated).

### A: how a version arrives (points 9 to 13)

**P22. § 4's table, held to its pages. V.**

| row | reading |
|---|---|
| Elm | **right, and the open question is answered**: the server's `Register.hs` authenticates no caller, asks GitHub that the tag's commit equals the one sent, and refuses a version already there. It stores the hash sent **without checking it**. The source read is `master`'s, not proof of what is deployed. https://raw.githubusercontent.com/elm/package.elm-lang.org/master/src/backend/Package/Register.hs |
| Packagist, Terraform, Maven Central, opam | **right**, at the pages the table names |
| Julia General, Registrator | **right**; three days' wait for a new package, fifteen minutes for a new version (P13's README) |

**P23. Routes the eleven rows lack. V but where said.**
1. **Staged, then approved by a person**: npm's `npm stage publish`; a CI may stage, a maintainer approves with a second
   factor; general since 2026-05-22. https://docs.npmjs.com/staged-publishing . The nearest precedent for 3395's act.
2. **A signed tag is the upload**: Debian's tag2upload; a service fetches, checks, builds and signs with its own key, and
   publishes the request even if it fails. https://wiki.debian.org/tag2upload
3. **A third party packages it**, the author needing to do nothing: Homebrew and Debian among others.
4. **A robot polls the upstream and opens the request**: Homebrew, *"every 3 hours"*. https://docs.brew.sh/Autobump
5. **The first user's request brings it in**: Go's proxy, with no registration (P9's page).
6. **The index fetches an address the author gives**: CPAN's PAUSE, **U**.

**P24. What went wrong, by family.**
- *A token stolen*: Laravel-Lang, 2026-05-22, the tags of four repositories replaced, about 700 versions. **V.**
  https://snyk.io/blog/laravel-lang-supply-chain-advisory
- *A name lapsed and taken*: PHPass, 2022-05-19 to 24; Packagist *"was happy to begin tracking the repository as if it had
  never been deleted"*. **V.** https://concretecms.org/about/project-news/security/supply-chain-hack-phpass-repo-jacking .
  Go, 2023-12-04: over 9,000 repositories exposed by renames, 6,000 by deletions. **V.**
  https://www.vulncheck.com/blog/go-repojacking . GitHub retires a name only past 100 clones or uses in the week before, so a
  small package's name may be taken. **V.** https://docs.github.com/en/account-and-profile/reference/username-reference
- *A request merged by a robot*: Homebrew's cask reviewer, April 2021, **U**. *A lost key*: none sourced.
- *Which family had the fewest*: no study found that compares them, so **unknown, not low**.

**P25. The project first, strangers later. V.** Terraform until 0.13 *"could only automatically download providers distributed
by HashiCorp"*, by bare names. Opening the door in 2020 took namespaced addresses, since that *"solves the issue of namespace
collisions"*.
https://hashicorp.com/en/blog/automatic-installation-of-third-party-providers-with-terraform-0-13 . The upgrade command and the
legacy address it needed: **U**.

**P26. A first word chosen so as to stay true. V.** Typst put every package under `preview`, lacking yet the means to judge who
owns a name. https://typst.app/blog/2023/package-manager . *Inference*: `heroes-lang` is safe in the first leaf only if it is
written down now **what kind of word it is**, since a second publisher's may be of another kind.

**P27. What a publisher is called. V.** PyPI *"always checks the `repository_owner_id` claim"*, ids being *"stable and permanent
unlike usernames"* (https://docs.pypi.org/trusted-publishers/internals/); OpenSSF asks the same of every registry
(https://repos.openssf.org/trusted-publishers-for-all-package-repositories). **npm bound trust to a name and had to change**:
over 1,500 packages exposed, reported 2026-06-06, repaired 2026-10-02. That is a secondary source's account, and others give the
repair differently (https://workos.com/blog/npm-trusted-publishing-slugfest). pub.dev checks a domain once, then keeps an
identity of its own (https://dart.dev/tools/pub/verified-publishers). *Inference*: with any git allowed, a server of one's own
gives no such id, so Q3's answer needs a second form for those.

## argument

Whoever held an index without holding its bytes was protected by the hash from wrong bytes and never from missing ones;
Go, Julia, Deno, Guix and Conan each added a copy. So the author's git is a good second place, already there, and a poor
only one. For the metadata, Hackage shows a second address earning its keep even against the publisher's own mistake. Its
place can come later; the client's knowing where to look cannot, since whoever stays on 0.8.0 never learns. Dates kept by
people lapse, and clients then stop checking: warn on a pinned fetch. The leaf's first words last longest, so no name that
can change hands stands there alone.

## condition

- **H** turns if a registry is found that shipped a client with one fixed address and later moved everyone to two without
  leaving the old clients behind; or one that lost users to an attacker through a *signed* list of mirrors.
- **H12** turns towards git alone if a registry of some thousand packages is found that has served from authors' gits for
  years with no copy and a measured loss under one in a hundred; Elm's 9% and Guix's 3.6% in a year say otherwise.
  It turns towards git *first* if somebody measured fewer failures so than copy first; no such measure was found.
- **A** turns if a pointer index is found that was taken over **although** it held the numeric id and the commit.

## search

**Swept, by project**: Go, Julia, Swift, Tuist's registry, Zig, Nimble, Nix, Cargo, Conan, Guix, Software Heritage, Packagist,
Elm, OpenTofu, Terraform, Bazel, Hackage and cabal, RubyGems, npm, PyPI, pub.dev, JSR, Deno, Typst, Homebrew, CocoaPods, Debian,
Fedora, Arch, Maven Central, opam, Sigstore, Chrome, Mozilla, Docker, Bitcoin Core, git, GitHub, GitLab, SourceHut, Cloudflare,
TUF, the C2SP log tools.

**Queries, in substance** (their exact words were not kept): each project with *outage*, *expired*, *mirror*, *fallback*,
*rate limit*, *repository deleted*, *moved*, *transferred*; *hostile git server*, *malicious clone*, *command injection* with each
package manager; *older Release file*; *metalink previous checksum*; *checkpoint compiled into the client*, *minimum chain
work*; *raw.githubusercontent.com stale*; *TUF on GitHub Pages*; *timestamp key stolen*; *staged publish*; *tag2upload*;
*repojacking*; *trusted publisher owner id*; *Cloudflare free plan suspended*; *formula.jws.json outage*; *git 2.98.0*; *sha256
repositories forge support*.

**Looked for and not found**, each by few queries: a hostile-git advisory against SwiftPM or Nix; a count of Nimble's dead
entries; a stolen timestamp key; a hidden record discovered by a monitor; a package manager with a floor head; an official
case of a free Cloudflare account closed for package traffic; a study comparing the families of A; an outage of Homebrew's
index on Pages.

**Not opened**: CTAN, NuGet and Hackage's approval of new names (point 9); crates.io's own storage.

**Would not open**: Fedora's ticket 4866 and Mozilla's wiki report (a wall), Tuist's postmortem (timed out three times),
Blacksmith's status page (404), GitHub's status history (empty; the feed was used). Whether a commit is still given once its
tag is deleted: sources disagree, left to the ffi-pragmatist's run.
