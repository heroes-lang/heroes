# Small metadata of our own, bytes on somebody else's free host: who did it, and what happened

Research date 2026-12-23 (the session's date; no clock was read). This is precedent, not a proposal.

**How each claim is marked.**

- **[R]** the page was opened with a fetch tool during this session. The tool returns extracts chosen by a
  small model, so a sentence in quotation marks is the extract it returned, not raw HTML compared by eye.
- **[P]** the document itself was read page by page.
- **[S]** seen only in a search result's summary. Treat as unverified.
- **Inference** is written where a sentence is my reading rather than a source's.

---

## 0. The answer in short

Yes, it has been done many times, by large and small projects.

- **The nearest match in shape is OpenTofu's registry.** Pre-generated static files hold metadata, checksums
  and keys; the provider's bytes come from GitHub release assets; the client checks checksum and signature.
  Its authors say it runs "essentially for free with no servers". [R]
- **The nearest match in size and spirit is Elm.** Its index holds the manifest, docs, README, one URL and one
  hash per version; the bytes are GitHub's generated zip of a tag. It is also the best documented warning. [R]
- **The nearest match in trust is Go.** A signed transparent log holds the hashes, so whoever serves the bytes
  need not be trusted. But Go normally serves the bytes from its own mirror and goes to the origin only as a
  fallback. [R]
- **I found nobody combining all three**: a signed log of hashes, bytes only on a free third-party host, and
  one maintainer. What was searched is in section 7. That is a gap in what I found, not a proof of absence.

The hash protects users from wrong bytes. In every case below it did **not** protect them from missing bytes.

---

## 1. Who does it, and exactly how

### 1.1 Bytes on GitHub's generated archive of a tag or commit

**Elm.**
- Metadata: `package.elm-lang.org`. Bytes: GitHub's zipball of the tag. The live record for one core package,
  opened today, is `{"url":"https://github.com/elm/core/zipball/1.0.5/","hash":"9288a757..."}`. [R]
  https://package.elm-lang.org/packages/elm/core/1.0.5/endpoint.json
- Who computes the hash: the **publisher's own client**. `elm publish` downloads the zip from GitHub, hashes it,
  and sends `elm.json`, `docs.json`, `README.md` and the field `github-hash` to `/register`. [R]
  https://raw.githubusercontent.com/elm/compiler/master/terminal/src/Publish.hs
- On a difference: the package is not written to the cache and the client reports a bad-archive-hash
  error. [R] https://raw.githubusercontent.com/elm/compiler/master/builder/src/Elm/Details.hs

**Packagist / Composer (PHP).**
- Metadata: Packagist. Bytes: `api.github.com/repos/.../zipball/<commit>`. Pin: the commit. The `shasum` field
  is an **empty string** in the live record opened today, so there is no hash for the client to check. [R]
  https://repo.packagist.org/p2/psr/log.json
- A contributor on hosting the zips themselves: it "would require a big change to the infrastructure (and its
  cost)" (2020-10-07). [R] https://github.com/composer/packagist/issues/1126

**Nix (nixpkgs).** `fetchFromGitHub` downloads the generated archive but hashes the **unpacked contents**, not
the archive. [R] https://discourse.nixos.org/t/github-archive-checksums-may-change/25108

**Zig.** No central index. A dependency is a URL plus a hash of contents, and the documentation is explicit:
"packages do not come from a `url`; they come from a `hash`", and the URL is "just one of many possible
mirrors". A mismatch "will prevent zig from using it". [R]
https://raw.githubusercontent.com/ziglang/zig/0.14.0/doc/build.zig.zon.md

**vcpkg.** Ports pin a SHA-512 of the archive. [S] Its maintainer on January 2023: "We were extremely
affected." [R] https://github.com/orgs/community/discussions/46034

### 1.2 Bytes on uploaded release assets

**OpenTofu registry.**
- Metadata: a GitHub repository, from which a Go program "pre-generates all possible answers of the API" and
  uploads static files to Cloudflare R2, which was **sponsored**. Bytes: "from the supplied GitHub releases
  URL"; modules are cloned from git. Checksum and signature are verified after download. [R] (2024-09-12)
  https://opentofu.org/blog/building-the-opentofu-registry/
- It avoids GitHub's API limits by reading release feeds and `git ls-remote` instead. [R] same page
- Published versions are treated as immutable; the registry "will never modify the artifacts or checksums of
  an already-indexed version in place". [R] https://github.com/opentofu/registry/blob/main/POLICY.md

**Terraform registry (providers).** Publishing "requires at least one version be available on GitHub Releases",
with a `SHA256SUMS` file and a GPG signature. The page warns against replacing a released version, because it
causes checksum errors for users. [R] https://developer.hashicorp.com/terraform/registry/providers/publishing

**Bazel Central Registry.** A git repository served at `bcr.bazel.build`. Each version has one URL and one
SHA-256 "integrity"; the record opened today points at an uploaded release asset. Versions are add-only, and a
check verifies that a GitHub URL is stable. [R]
https://bcr.bazel.build/modules/zlib/1.3.1/source.json ,
https://github.com/bazelbuild/bazel-central-registry/blob/main/docs/README.md
It did **not** begin there: before 2023 its records used generated archives (section 2.1).

**Roc.** No index; a package is a URL whose file name **is** the hash, usually a GitHub release asset. [S]

**aqua.** Checksums kept in the user's repository, bytes on GitHub releases. [S]

### 1.3 Git itself as the byte transport

- **Nimble (Nim).** `packages.json` in a GitHub repository; it holds a name, URL and method. The README lists no
  hash or commit field; versions come from git tags; packages "may be removed if the url stops working". [R]
  https://github.com/nim-lang/packages
- **Racket.** A catalog "converts package names to other package sources"; for a git source the checksum is the
  commit. [R] https://docs.racket-lang.org/pkg/Package_Concepts.html
- **dub (D).** The registry polls GitHub, GitLab, Bitbucket and others with a cron job; its README warns that
  GitHub's API without authentication "is quite rate-limited". [R] https://github.com/dlang/dub-registry
- **Swift packages.** The client remembers the commit it first saw for a version and refuses another. Seen in a
  real report (2024-05-02), where a maintainer had moved tag 2.8.8. [R]
  https://github.com/Swinject/Swinject/issues/560

### 1.4 Metadata free, bytes in the project's own storage

- **Go.** Default `https://proxy.golang.org,direct`. The hash is over "the names and contents of files within
  the archive in a deterministic order", and "is not affected by file order, compression, alignment, and other
  metadata". On a mismatch the command reports a security error and deletes the file. New hashes are checked
  against the signed log with inclusion and consistency proofs. [R] https://go.dev/ref/mod
- **Typst.** Authors open a pull request containing the whole package; an action builds one archive per package
  plus an index, then uploads both behind a CDN. [R] https://typst.app/blog/2023/package-manager
- **PureScript.** Metadata in GitHub repositories, tarballs in "an S3-compatible storage backend", SHA-256 and
  size checked before unpacking. [R]
  https://raw.githubusercontent.com/purescript/registry-dev/master/SPEC.md
- **Quicklisp.** Keeps "an archive of project files" itself. [R] https://quicklisp.org/beta/faq.html

---

## 2. What went wrong, dated

### 2.1 GitHub's generated archives changed

| When | What | Consequence and change |
|---|---|---|
| 2014-06-26 (reported) | After a repository is transferred, the redirect serves an archive "with a new checksum" | Noted by opam's developers as rare. [R] https://lists.ocaml.org/pipermail/opam-devel/2014-June/000577.html |
| 2020-08-04 | "an unannounced serverside change by GitHub, which broke download of tarballs by git-tree-hash": the URL returned the latest `master` instead | Julia before 1.4, and 1.4 on Windows, would "silently install the wrong version", because they did **not** check the hash. The registry's URLs were rewritten as a workaround; GitHub rolled back by 08-05. [R] https://discourse.julialang.org/t/pkg-downtime-incident/44288 |
| 2022-02-01 | Elm users saw hashes change on packages with no recent activity | Next day, second hand: "github fixed the situation". Cause never confirmed in the thread. [R] https://discourse.elm-lang.org/t/potential-breaking-change-in-github-zipballs-codec/8121 |
| 2023-01-30, 18:35 UTC, **7 hours** | GitHub's upgraded git used an internal gzip: "subtle changes" to the archives, "leading to checksum mismatches. No content was changed." | Rolled back. [R] https://blog.github.com/news-insights/company-news/github-availability-report-january-2023/ |
| 2024-02-07 to 09 | A Homebrew formula's hash changed though the tag had not moved. The project's own file used git's `export-subst`, and the text depended on whether the tag was still the branch's head | Maintainers held the change as a possible attack until explained; fixed upstream. [R] https://github.com/Homebrew/homebrew-core/pull/162013 |

One author counted January 2023 as "at least the third time" Bazel builds had broken this way. [R]
https://jayconrod.com/posts/127/how-github-s-upgrade-broke-bazel-builds

**What GitHub said and promised.**
- Its staff: "we've sent mixed signals to the community over the years." [R]
  https://github.com/orgs/community/discussions/46034
- 2023-02-21: archives byte-for-byte stable "for no less than a year"; six months' notice before a change,
  which it may shorten for a serious vulnerability; "switch to release assets" if the bytes matter for
  security; otherwise "consider designs that can accommodate (infrequent) future hash changes". [R]
  https://blog.github.com/open-source/git/update-on-the-future-stability-of-source-code-archives-and-hashes/
- The documentation today: "The exact compression settings used to generate a zipball or tarball may change over
  time", with "at least six months' notice". Also: "if the repository name changes, the root directory name
  will change as well." [R]
  https://docs.github.com/en/repositories/working-with-files/using-files/downloading-source-code-archives

**What projects changed.** Bazel told rule authors to upload release archives and planned a check against
unstable URLs in its registry (2023-02-15), a check its documentation now describes. [R]
https://blog.bazel.build/2023/02/15/github-archive-checksum.html . Nix needed little, because it hashes the
contents. [R]

**A content hash is not a complete cure.** It survives recompression. It does not survive `export-subst`:
in July 2025 a Nix contributor counted about 60 packages carrying one such file, 16 with broken hashes. [R]
https://discourse.nixos.org/t/fetchfromgithub-and-the-versioneer-fixing-source-reproducibility/66539
Inference: nor does it survive a repository rename, unless the root directory is stripped before hashing.

### 2.2 Repositories deleted or renamed

- **Elm, 2020-09-17.** A GitHub user name change altered the archive hash of a widely used package and broke
  other people's CI. The language's author called redesigning the package hashes the highest priority for
  package work. [R] https://discourse.elm-lang.org/t/skinney-murmur3-not-downloading/6285
  The record opened today still has the same shape: one GitHub zipball URL and one hash.
- **Elm, 2023-02-03.** An author deleted two repositories and a company's build stopped. Another member
  republished them under a new name the next day. [R]
  https://discourse.elm-lang.org/t/revive-deleted-code-of-elm-packages/8928
- **Elm, 2024-05-17.** "169 of 1860" packages, about 9 per cent, had a latest version that could not be
  installed; most cases were "renaming the package, the username, or moving the tags". [R]
  https://discourse.elm-lang.org/t/9-of-elm-packages-are-broken/9789
- **Julia, 2020-03-22.** GitHub suspended a whole organisation without a stated reason; installs of its packages
  and their dependants failed. It was back after "a bit of social media outreach". [R]
  https://discourse.julialang.org/t/juliaimages-organization-temporarily-unvailable/36367
- **Measured across a whole distribution: Guix.** Sources were downloaded again from their original addresses,
  with the fallback off. After one year 3.6 per cent were lost (726 packages); after five years, 8.5 per cent.
  Changed bytes were 0.3 per cent after one year and 1 per cent after five. [P] section 4.1 and Table 1,
  https://arxiv.org/abs/2405.15516 . These are all hosts, not GitHub alone.

### 2.3 Names taken over ("repojacking")

- **PHP, 2022-05-19.** A deleted organisation's name was registered again by a stranger, who published a release
  that collected cloud credentials. Packagist began serving it "almost immediately"; it was told on 05-24 and
  removed the version. [R]
  https://concretecms.org/about/project-news/security/supply-chain-hack-phpass-repo-jacking
- **Go, 2023-12-04.** A security firm counted more than 9,000 module repositories exposed by user name changes and
  more than 6,000 by account deletion. [R] https://www.vulncheck.com/blog/go-repojacking
- **GitHub's defence has a threshold.** The old owner/name pair is retired only if the repository had more than
  100 clones, or more than 100 uses in Actions, in the week before the rename (or holds a Marketplace
  action). [R] https://docs.github.com/en/account-and-profile/reference/username-reference
  Inference: most packages of a small language would fall below it, so their old names can be reused.
- Inference that matters here: a hash log protects versions **already** recorded. It does not stop the new owner of
  a name from publishing the **next** version, if owning the repository is what authorises publishing.

### 2.4 Tags moved

- **PHP, 2026-05-22 and 23.** An attacker with a leaked token replaced the tags of four Laravel-Lang
  repositories; about 700 historical versions. Packagist removed the releases and unlisted the packages. [R]
  https://snyk.io/blog/laravel-lang-supply-chain-advisory
- **What Packagist changed, 2026-07-07.** "Once a version has been published, the git reference it points to can
  no longer change." It adds that this "does not make the downloaded archives themselves immutable", because
  GitHub "does not guarantee byte-identical archives for the same commit over time". [R]
  https://blog.packagist.com/immutable-versions-on-packagist/

### 2.5 GitHub limiting or asking for less

- **CocoaPods, 2016-03-08.** A GitHub engineer: about 1.1 million clones and fetches in a week, the repository
  almost permanently rate-limited; he advised, longer term, distributing without git operations. [R]
  https://api.github.com/repos/CocoaPods/CocoaPods/issues/comments/193772935
  CocoaPods stopped shallow clones and automatic updates (2016-05-04), then made a CDN the default
  (2019-08-05). [R] https://blog.cocoapods.org/Master-Spec-Repo-Rate-Limiting-Post-Mortem/ ,
  https://blog.cocoapods.org/CocoaPods-1.8.0-beta/
- **Homebrew, 2020-12.** "GitHub has requested this as these are extremely expensive operations": version 2.7.0
  (2020-12-21) refuses to update shallow clones; 4.0.0 (2023-02-16) replaced git clones with JSON files. [R]
  https://github.com/Homebrew/brew/pull/9383 , https://brew.sh/2020/12/21/homebrew-2.7.0/ ,
  https://brew.sh/2023/02/16/homebrew-4.0.0/
- **Cargo's index.** The design document for its HTTP index says GitHub "indicated they don't want to support
  shallow clones of large repositories", and that `raw.githubusercontent.com` "is not suitable as a CDN". [R]
  https://rust-lang.github.io/rfcs/2789-sparse-index.html

All three were about cloning a large **index** through git, not about downloading packages. A static index
served over HTTP avoids that failure. **I found no case of a project throttled or suspended for the traffic of
its release assets**, after two searches for exactly that; the policy in section 4 allows it all the same.

### 2.6 Limits on callers who are not logged in

- The REST API allows 60 requests an hour without a login, and 1,000 an hour per repository with the token
  GitHub Actions supplies. [R]
  https://docs.github.com/en/rest/using-the-rest-api/rate-limits-for-the-rest-api
- 2025-05-08: GitHub tightened limits for anonymous git over HTTPS, the API and
  `raw.githubusercontent.com`, citing scraping. [R]
  https://blog.github.com/changelog/2025-05-08-updated-rate-limits-for-unauthenticated-requests/
  Users reported 429 errors, some from install scripts and Actions; staff called part of it "an unintended
  consequence" and adjusted it. [R] https://github.com/orgs/community/discussions/159123
- What tools changed: Composer asks for a token. **mise** answers most release queries from a cache host of its
  own, so that most installs need no token. [R]
  https://getcomposer.org/doc/articles/troubleshooting.md , https://mise.jdx.dev/dev-tools/github-tokens.html

I found no published numeric limit for downloading release assets without a login.

### 2.7 Outages

- **GitHub, 2026-08-17.** Archive and raw downloads "failing at about 50 percent" at one point. [R]
  https://www.itnews.com.au/news/github-sees-hours-long-outage-628222
  GitHub's report gives 7 hours 35 minutes in its heading and about 6 hours 44 minutes in its text, and the
  extract I got does not mention archives. [R]
  https://blog.github.com/news-insights/company-news/github-availability-report-august-2026/
- **GitHub, 2026-12-01.** **Release assets** failed intermittently for callers not logged in, automated tools and
  CI included: cached redirects outlived the short-lived links they held. A third-party copy of the report has
  it starting on 11-30. [R] https://prismix.dev/incident/github-copilot/6j7gctcffjyj ,
  https://uptimerobot.com/is-it-down/github/2026-12-01/ . The two disagree on the hours.
- **The project's own half fails too: Bazel, 2025-12-26.** An expired certificate took down its registry and mirror
  for about 13 hours; renewal had been failing for a month with no alert. [R]
  https://blog.bazel.build/2026/01/16/ssl-cert-expiry.html
- **dub, 2025-04-10.** Registry unresponsive all day; its author named garbage collection and "very aggressive
  crawlers". Someone proposed a static index like Homebrew's; another feared it would make GitHub a single
  point of failure; the reply was that the client needs only "a HTTP url to download the index from". [R]
  https://digitalmars.com/d/archives/digitalmars/D/code.dlang.org_is_down_377946.html ,
  https://lists.puremagic.com/pipermail/digitalmars-d/2025-May/344497.html

---

## 3. Who left, and who arrived

### 3.1 Began with bytes on GitHub (or on authors' hosts) and left

| Project | When | Why, in its words |
|---|---|---|
| Deno `/x` | 2020-08-03 | "we would hit API limits, and the code could change out from under users"; moved to its own S3 bucket "where we can preserve it forever". [R] https://deno.com/blog/registry2 |
| Go | 2019-08-29 | A mirror that can "continue to serve source code that is no longer available from the original locations". [R] https://go.dev/blog/module-mirror-launch |
| Julia | by 1.5 | "It is possible for authors to delete code repositories of registered Julia packages"; also too deeply tied to git and GitHub. [R] https://pkgdocs.julialang.org/dev/protocol/ |
| PureScript | 2020 on | Began wanting to "remove hosting costs entirely" by relying on GitHub; rejected pointers to repositories because "packages could get removed from GitHub, or people could edit tags"; planned one GitHub release per package in its **own** repository; its specification today says S3-compatible storage. [R] https://discourse.purescript.org/t/the-bower-registry-is-no-longer-accepting-package-submissions/1103/ , https://discourse.purescript.org/t/rfc-a-new-registry-for-purescript-packages/1354 |
| PyPI | PEP of 2014, resolved 2015 | It once allowed files hosted elsewhere. Dropped: users see a failure when "the external service is down but PyPI is not", and unsafe downloads. Only 59 projects depended on safely hosted external files, 931 on unsafe ones. [R] https://peps.python.org/pep-0470/ |
| Packagist | announced 2026-07-07, not done | "Our next goal for immutability is now to provide immutable artifacts for each version", hosted by itself. [R] |

PyPI's security reason does not apply where the index records a hash. Its reliability reason does.

### 3.2 Moved to GitHub, or to another free or cheaper arrangement

| Project | When | Why |
|---|---|---|
| Homebrew's binaries | 2021-04-12 | "due to Bintray's shutdown on May 1st 2021"; went to GitHub Packages, with GitHub's help. [R] https://brew.sh/2021/04/12/homebrew-3.1.0/ |
| Helm's official charts | 2020-10-19 | Google's support for the bucket had ended; "directly hosted out of GitHub". Cost is **not** stated as a reason. [R] https://helm.sh/blog/helm-turns-five |
| CocoaPods' index | 2019 on | Served by jsDelivr: "14 billion requests per quarter". [R] https://www.jsdelivr.com/blog/jsdelivr-will-continue-to-serve-cocoapods-packages/ |
| Zig's site and compiler downloads | 2024-09-12 | Left S3 and CloudFront because it "became more expensive to run due to increased traffic"; now one rented machine, with downtime accepted and signed files on volunteers' mirrors. [R] https://ziglang.org/news/migrate-to-self-hosting/ , https://ziglang.org/news/announcing-community-mirrors/ |

### 3.3 Free offers that ended

- **GitHub's own gem hosting**, 2009-10-08: building disabled, old gems served "for at least one year". [R]
  https://blog.github.com/news-insights/the-library/gem-building-is-defunct/
- **Bintray**, 2021-05-01 (above). A Homebrew maintainer later wrote that old files "have all been deleted". [R]
  https://github.com/Homebrew/discussions/discussions/691

---

## 4. Generated archive or uploaded release asset

| | Generated archive of a tag or commit | Uploaded release asset |
|---|---|---|
| Who makes the bytes | GitHub, on request | The author, once |
| GitHub's word on the bytes | Compression "may change over time", six months' notice | A SHA-256 is computed for every asset since 2025-06-03 [R] https://blog.github.com/changelog/2025-06-03-releases-now-expose-digests-for-release-assets/ |
| January 2023 | Changed for 7 hours | Not affected, by Bazel's account |
| Tag moved | Contents change | Unaffected by the tag, but the author can replace the file, unless the release is immutable |
| Repository renamed | Root directory name changes, so the hash changes | File unchanged (inference; not tested) |
| `export-subst` | Contents may change with no action by the author | Not applicable |
| Can be locked | No | Yes. Immutable releases, generally available 2025-10-28: tag cannot move, assets "cannot be modified or deleted", tags cannot be reused in a recreated repository [R] https://docs.github.com/en/code-security/concepts/supply-chain-security/immutable-releases |
| Can still vanish | Yes | Yes. The page describes deleting an immutable release; deleting the repository also removes the bytes (inference) |
| Stated limits | None found | Under 2 GiB a file, up to 1000 a release, no limit on "bandwidth usage" [R] https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases |

**On "costs nothing".**
- The no-limit sentence sits beside GitHub's acceptable-use policy: for usage "significantly excessive in relation
  to other users" it may suspend the account or "throttle your file hosting". [R]
  https://docs.github.com/en/site-policy/acceptable-use-policies/github-acceptable-use-policies
  Inference: the traffic falls on each author's repository rather than on the index's owner.
- GitHub Packages: free for public packages; the container registry is "currently free", with at least a month's
  notice of a change. [R] https://docs.github.com/en/billing/concepts/product-billing/github-packages
- GitHub Pages, a possible home for the metadata: a soft limit of 100 GB a month, and past it "we may not be able
  to serve your site". [R] https://docs.github.com/en/pages/getting-started-with-github-pages/github-pages-limits
  That is the behaviour the question asks for: it stops, and the extract I read mentions no bill.

---

## 5. How registries guard against a disappearing upstream

1. **Copy everything into own storage.** Go, Julia, Deno, PureScript, Typst, Quicklisp. Julia states the rule: a
   storage server that has served a resource "must be able to serve that same resource version forever". Go does
   not promise it: its mirror "does not save all modules forever". [R] https://proxy.golang.org/
2. **Copy only what is lost.** opam keeps a GitHub repository of source archives "that have had their original
   distribution locations removed from the Internet", with matching checksums, beside a cache on its own host. [R]
   https://github.com/ocaml/opam-source-archives . It costs storage only for the lost ones, but somebody must
   still hold a copy when the loss is noticed: one issue proposes recovering two archives "from caches". [R]
   https://github.com/ocaml/opam-repository/issues/24886
3. **Copy at acceptance.** Conan Center backs up third-party sources, citing origins that "might become unavailable
   or even disappear". [R] https://blog.conan.io/2023/10/03/backup-sources-feature.html
4. **Fall back to a public archive, by hash.** Guix asks Software Heritage when the origin fails: 94 per cent of
   current packages were archived there. Limits: retrieval can take "from minutes to days"; it stores the contents
   of a tarball and not the tarball, so a hash of the **contents** is much easier to look up than a hash of the
   archive; and in early 2024 the fallback did not fire on a hash mismatch. [P] sections 3.2 to 4.3
5. **Snapshots by a third party.** racksnaps publishes daily snapshots of Racket's catalog, content-addressed. [R]
   https://github.com/Bogdanp/racksnaps
6. **The user's cache as the last copy.** In Elm's 2023 loss, a member pointed to the local package folder as
   the place to recover the code from. [R]
7. **Several addresses for one hash.** Zig's stated model; Bazel's registry file has a `mirrors` list, empty in the
   file opened today. [R] https://bcr.bazel.build/bazel_registry.json

---

## 6. Summary table

| Project | Metadata at | Bytes at | Pin | Known failure | What they changed | Source |
|---|---|---|---|---|---|---|
| Elm | own server | GitHub generated zip of the tag | archive hash, computed by the publisher's client | rename 2020, bytes 2022, deletion 2023; 9% of latest versions broken in 2024 | record has the same shape today | 1.1, 2.1, 2.2 |
| Packagist | own server | GitHub generated zip of a commit | commit; no byte hash | takeover 2022, tags rewritten 2026 | references frozen 2026-07-07; own artifacts planned | 1.1, 2.3, 2.4 |
| Bazel Central Registry | git repository, static host | authors' release assets | SHA-256 of the archive | bytes changed 2023; own certificate expired 2025 | release assets asked for, URL check, expiry alerts | 1.2, 2.1, 2.7 |
| OpenTofu | git repository to static files on R2 (sponsored) | GitHub release assets | checksum and signature | none found | avoided the API from the start | 1.2 |
| Terraform providers | own registry | GitHub release assets | signed SHA256SUMS | replaced releases cause checksum errors | warns authors | 1.2 |
| Homebrew | git, then JSON files | GitHub Packages, before that Bintray | SHA-256 | host closed 2021; GitHub asked it to stop shallow clones 2020 | moved host; dropped clones | 2.5, 3.2 |
| CocoaPods | git, then CDN | authors' hosts (unverified) | not checked here | rate-limited 2016 | full clones, then CDN 2019 | 2.5 |
| Go | own log and mirror | own mirror, then origin | content hash in a signed log | names exposed to takeover, counted in 2023 | mirror and log 2019 | 1.4, 2.3, 3.1 |
| Julia | git repository, own servers | own servers, GitHub as fallback [S] | git tree hash | wrong code 2020-08; organisation suspended 2020-03 | package servers; check to be extended | 2.1, 2.2, 3.1 |
| opam | git repository | authors' hosts, own cache | archive checksums | renames change hashes; sources vanish | repository of rescued archives; MD5 alone refused 2024 [R] https://discuss.ocaml.org/t/ann-opam-repository-policy-change-checksums-no-md5-and-no-extra-files/14720 | 2.1, 5 |
| Nix | git repository | GitHub generated archives and others | content hash | `export-subst` | workarounds proposed 2025 | 2.1 |
| Zig packages | none | any URL | content hash | none searched for | n/a | 1.1 |
| Nimble | JSON in a git repository | authors' git repositories | git tag; no hash in the index's README | not found | removes dead entries | 1.3 |
| Racket | own catalog | authors' git repositories | commit | not found | third-party snapshots exist | 1.3, 5 |
| dub | own server | not confirmed | not confirmed | registry down 2025-04 | static index proposed | 1.3, 2.7 |
| Deno `/x` | own site | GitHub, then own S3 | git tag, immutable copy | API limits, code changing | left GitHub 2020 | 3.1 |
| PureScript | git repositories | own S3-compatible store | SHA-256 and size | Bower's registry closed to new names 2020 | own store | 3.1 |
| Typst | git repository | own CDN | immutable version | not searched | n/a | 1.4 |
| Guix | git repository | origins, then Software Heritage | content or archive hash | 8.5% lost in five years | fallback archive | 2.2, 5 |
| PyPI | own server | authors' hosts allowed until PEP 470 | not checked here | external hosts down | external hosting removed | 3.1 |

---

## 7. How the search was done

- **Named candidates looked at:** Elm, Packagist/Composer, Homebrew, CocoaPods, Bazel Central Registry, opam, Julia,
  vcpkg, Conan, Go, Terraform, Nix, Zig, crates.io, Swift packages, Scoop, winget, Nimble, Deno.
- **Added:** OpenTofu, PureScript, Bower, Typst, Racket and racksnaps, dub, Quicklisp, Roc, Lean's Reservoir, mise,
  aqua, Helm, Guix with Software Heritage, PyPI's external hosting, GitHub's gem hosting, jsDelivr.
- **Queries**, in substance: each project's name with "GitHub archive hash changed", "repository deleted",
  "rate limit", "hosting cost", "mirror"; "repojacking"; "raw.githubusercontent.com 429"; "release asset outage
  2025 or 2026"; "release assets throttled, suspended, excessive bandwidth"; "releases/download 429";
  "export-subst hash"; and, for the exact combination asked about, "package index transparency log hashes bytes
  hosted on GitHub releases registry stores only metadata".
- The last query returned log libraries and a PyPI prototype, no project of our shape. One query is thin evidence.

---

## 8. What I could not verify

- **vcpkg**: how it pins, and what it changed after January 2023. Only a maintainer's comment was read; a second
  search for its response found nothing.
- **winget and Scoop**: hash mismatches from replaced installers [S]; Scoop's behaviour on a mismatch is not on the page
  I opened.
- **crates.io**: where the crate files live and who pays. Not opened.
- **Swift**: official documentation of the recorded fingerprint. The address I tried does not exist.
- **Nimble's lock file**: two addresses tried, both missing.
- **Roc and aqua**: search summaries only. **Lean's Reservoir**: search summary only; what happens to a deleted
  repository was not found.
- **Quicklisp's costs**: a figure of about 5 dollars a month in 2014 appears in a search summary; the page refused the
  fetch.
- **dub**: that its client downloads GitHub's generated zips. Not stated on the pages opened.
- **PureScript**: why it went from GitHub releases to S3-compatible storage, who pays, and which provider.
- **OpenTofu**: whether it rebuilds HashiCorp's providers from forks. Its R2 terms were not examined.
- **Guix's blog of 2019**: the site refused the fetch; the 2024 paper was read instead.
- **Software Heritage's request limit** for anonymous callers (120 an hour) [S].
- **Whether Elm's failures of February 2022** came from GitHub: the thread never confirms it.
- **Whether GitHub limits anonymous downloads of release assets**: users' reports of 429 errors do not say clearly that
  release assets were hit, and no official number was found.
- **How many maintainers each project has**: "one to few maintainers" is my reading, not a figure from a source.
- **A search summary was wrong once and was caught**: it gave January 2023's archive incident as 35 minutes. GitHub's
  own report gives 35 minutes to another incident of the same day and **7 hours** to this one. Other [S] items may
  hide the same kind of error.
