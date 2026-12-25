# Free hosts for a package index that must never bill

Read and measured on 2026-12-23, 23:36 to 23:41 CET. Read-only: no account was
created and nothing was uploaded.

How to read the evidence:

- **[page]**: a number read on the official page, opened today, URL given.
- **[measured]**: an anonymous GET or HEAD made today from one address in
  Europe, against somebody else's public files. One or two runs each.
- **[third party]**: a page that is not the host's own.
- **[inference]**: my own reasoning, not run.

Two figures are **assumptions**: one archive of a 2,150-file package is about
5 MB, and one install asks for one archive.

## The answer

| Pair (metadata + bytes) | Can it bill? | First limit that bites |
|---|---|---|
| **A. Workers static assets + GitHub Releases** | No | GitHub's anonymous throttle per address, no number published |
| **B. Workers static assets for both, archives up to 25 MiB** | No | Not traffic: 25 MiB a file, 20,000 files a version |
| C. GitHub Pages + GitHub Releases | No | 10 minutes of staleness; then 100 GB a month, soft |
| D. jsDelivr as a second mirror of the bytes | No | 20 MB a file, 150 MB a package; no fresh checkpoint |
| E. Workers Free + R2 | **Yes** | 100,000 requests a day refuses, but R2 storage and operations bill |

**Recommended: A, with B's copy as a mirror for every archive under 25 MiB.**
The client checks the bytes against a digest in the signed index, so which host
answered does not matter for safety.

"Cannot bill" holds under these conditions:

1. The Cloudflare account never subscribes to Workers Paid or R2.
2. The GitHub account never puts index or package files in Git LFS, a private
   package, or a job on a larger runner.
3. No Worker script and no Workers Caching stands in front of the static files
   (trap 1 below).

## 1. GitHub Releases, assets of a public repository

- **Limits [page]**: 1,000 assets a release, each under 2 GiB. "There is no
  limit on the total size of a release, nor bandwidth usage."
  https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases
- **Payment / overage**: no metered product is named for release assets, so
  there is nothing to bill. Excess is refused: the acceptable use policy lets
  GitHub "throttle your file hosting", suspend the account, or, after notice,
  delete a repository that strains the infrastructure.
  https://docs.github.com/en/site-policy/acceptable-use-policies/github-acceptable-use-policies (section 9)
- **API versus direct URL**: `api.github.com` allows 60 requests an hour per
  address without a login, and answers 403 or 429 past it [page].
  https://docs.github.com/en/rest/using-the-rest-api/rate-limits-for-the-rest-api
  The direct URL `github.com/<owner>/<repo>/releases/download/<tag>/<file>` does
  not spend that budget: the counter read 4 of 60 before and after a release
  download and an archive download [measured].
- **Anonymous limit on the direct URL**: no number published that I could find.
  See host 4 for the 2025 throttling.
- **Redirects [measured]**: one, 302 from `github.com` to
  `release-assets.githubusercontent.com`, with a signed URL valid for under an
  hour (53 and 57 minutes in two runs). The client must follow a cross-host redirect and never store the
  target. `/releases/latest/download/` adds a redirect.
- **Range requests [measured]**: honoured (206), so a download can resume.
- **Immutable releases exist [page]**: once enabled, the tag cannot move and the
  assets cannot be changed or deleted, and a release attestation is generated.
  The whole release can still be deleted, but its tag name cannot be used again.
  Attach every asset to a draft first, then publish.
  https://docs.github.com/en/code-security/supply-chain-security/understanding-your-software-supply-chain/immutable-releases
- **Attestations**: `gh release verify` and `gh release verify-asset` check
  them [page]; they cannot check GitHub's generated source archives.
  https://docs.github.com/en/code-security/how-tos/secure-your-supply-chain/secure-your-dependencies/verify-release-integrity
  The attestation endpoint answered 200 without a login [measured], but it is on
  the API, so it spends the 60 an hour. The API also gives a `sha256` digest for
  an asset of a current release, and null for one from 2024 [measured].
- **Publishing rate [page]**: about 80 content-creating requests a minute and
  500 an hour (the REST limits page above).
- **Terms**: this is the documented use, packaging software for others to
  download.

## 2. GitHub's generated archives (codeload)

- **Promise about the bytes [page]**: the file contents for a commit ID stay the
  same; the compressed bytes may not. "GitHub will give at least six months'
  notice before changing compression settings." The repository name is a
  directory inside the archive, so a rename changes it. For security GitHub
  recommends releases instead.
  https://docs.github.com/en/repositories/working-with-files/using-files/downloading-source-code-archives
- **Consequence**: a digest of the archive file is not safe for ever. A digest
  of the unpacked tree is.
- **Redirects [measured]**: one, `github.com/.../archive/...` to
  `codeload.github.com`. No `Content-Length` was sent, so a client cannot know
  the size in advance. Two downloads of one tag gave the same SHA-256, which says
  nothing about next year.
- **Limits**: no number published for anonymous clients. Nothing billed, with one
  exception: if Git LFS objects are included in archives, each download counts
  against the owner's LFS bandwidth (trap 2).
- **Unit**: a whole repository, never one package of several.

## 3. GitHub Pages

- **Limits [page]**: site up to 1 GB; "a *soft* bandwidth limit of 100 GB per
  month"; 10 builds an hour, soft, not applied to a custom Actions workflow;
  deployment times out at 10 minutes; 429 possible, no number given.
  https://docs.github.com/en/pages/getting-started-with-github-pages/github-pages-limits
- **Overage**: refused or a polite email, never a bill. No payment method.
- **Staleness**: `Cache-Control: max-age=600` on two Pages sites [measured], and
  up to 10 minutes for a push to publish [page]. No way to set another header was
  found. https://docs.github.com/en/pages/getting-started-with-github-pages/creating-a-github-pages-site
- **Redirects**: none for a plain file [measured].
- **Custom domain**: yes, with HTTPS [page].
  https://docs.github.com/en/pages/getting-started-with-github-pages/securing-your-github-pages-site-with-https
- **Terms**: intended "primarily as a showcase for personal and organizational
  projects"; commercial hosting is excluded and high-bandwidth use is said to be
  possibly unsuitable. A small index fits; the archives do not.
  https://docs.github.com/en/site-policy/github-terms/github-terms-for-additional-products-and-features

## 4. raw.githubusercontent.com

- **2025 change [page]**: tighter limits for requests without a login, naming
  "downloading files from raw.githubusercontent.com". **No number is given.**
  https://github.blog/changelog/2025-05-08-updated-rate-limits-for-unauthenticated-requests/
- A GitHub employee wrote on 2025-05-14 that the throttling had caught
  legitimate users and had been adjusted. Users in the same thread and another
  report 429 inside CI.
  https://github.com/orgs/community/discussions/159123
  https://github.com/orgs/community/discussions/157887
- One reference site puts it at about 60 to 100 requests a minute per address and
  calls it observed and undocumented [third party].
  https://www.x-cmd.com/ratelimit/github
- **Staleness [measured]**: `max-age=300`, five minutes. No redirect.
- **Files [page]**: a repository refuses a file over 100 MiB and warns over 50.
  https://docs.github.com/en/repositories/working-with-files/managing-large-files/about-large-files-on-github
- **Billing**: none. **Verdict**: unfit as a primary host, because the limit is
  per address, unpublished, and has already hit CI.

## 5. GitHub Packages and ghcr.io

- **Billing [page]**: free for public packages. "Container image storage and
  bandwidth for the Container registry is currently free", with one month's
  notice of any change. Private packages are metered: blocked without a payment
  method, billed with one.
  https://docs.github.com/en/billing/concepts/product-billing/github-packages
- **Limits [page]**: 10 GB a layer, 10 minutes an upload. No pull limit
  published.
  https://docs.github.com/en/packages/working-with-a-github-packages-registry/working-with-the-container-registry
- **Client work [measured]**: public, but not a plain GET. Without a token the
  manifest is 401; the client asks `ghcr.io/token` for an anonymous one, sends it
  as a header, then follows a 307 to `pkg-containers.githubusercontent.com`.
- **Verdict**: cannot bill today, but the word is "currently", and it needs a
  registry client. A reserve, not a first choice.

## 6. Cloudflare Workers static assets and Cloudflare Pages, Free plan

- **Requests [page]**: "Requests to static assets are free and unlimited." No
  storage charge either.
  https://developers.cloudflare.com/workers/static-assets/billing-and-limitations/
  Pages says the same of its own static files.
  https://developers.cloudflare.com/pages/functions/pricing/
- **Limits [page]**:

  | | Workers Free | Pages Free |
  |---|---|---|
  | Files | 20,000 a version | 20,000 a site |
  | File size | 25 MiB | 25 MiB |
  | Projects | 100 Workers | 100 projects |
  | Builds on Cloudflare | 3,000 minutes a month | 500 a month, one at a time |
  | `_headers` rules | 100 | 100 |

  https://developers.cloudflare.com/workers/platform/limits/
  https://developers.cloudflare.com/pages/platform/limits/
  https://developers.cloudflare.com/workers/ci-cd/builds/limits-and-pricing/
- **Builds are avoidable**: files can be uploaded ready-made from any CI. Only
  changed files travel, but each version's list must name every file. The
  Cloudflare API allows 1,200 requests per five minutes.
  https://developers.cloudflare.com/workers/static-assets/direct-upload/
  https://developers.cloudflare.com/fundamentals/api/reference/limits/
- **Past a limit**: refused. The Free plan has no overage price; only a Worker
  script counts against 100,000 requests a day, then error 1027.
- **Payment method**: the agreement asks for one for Paid Services only [page].
  https://www.cloudflare.com/terms/
- **Rate limit per address**: none documented; the Workers page says there is no
  general limit on requests per second.
- **Staleness**: Workers says a deployment reaches every location in "up to a
  few seconds" [page], and the default header is
  `public, max-age=0, must-revalidate` with an `ETag`. That is the best answer
  found for the signed checkpoint. During those seconds two locations can serve
  two versions, so archives and index bundles should have names made from their
  digest and stay in the next version.
  https://developers.cloudflare.com/workers/versions-and-deployments/version-skew/
  https://developers.cloudflare.com/workers/static-assets/headers/
  Pages is less clear: assets may stay in a data centre up to one week after a
  deployment.
  https://developers.cloudflare.com/pages/configuration/serving-pages/
- **Custom domain on a Free zone**: yes. A Worker's custom domain needs an active
  Cloudflare zone and brings its own certificate; Pages allows 100 a project.
  https://developers.cloudflare.com/workers/configuration/routing/custom-domains/
- **Range requests [page]**: not honoured by either; the answer is 200 with the
  whole file, so an interrupted download starts again.
- **Redirects**: none for a plain file. Both have rules that rewrite `.html`
  names, so index files should not end in `.html`.
- **Choose Workers, not Pages**, for two reasons:
  1. Browser Integrity Check: "You cannot turn off this check for a Pages
     project", even on a custom domain. It answers 403 to some default library
     user agents. Measured on a `pages.dev` host: `Python-urllib/3.12` got 403;
     curl, Wget, Go's default, an invented `examplepkg/1.0` and no header at all
     were let through. On a Worker's custom domain the zone's own setting
     applies, so it can be turned off.
     https://developers.cloudflare.com/pages/platform/known-issues/
     https://developers.cloudflare.com/waf/tools/browser-integrity-check/
  2. Cloudflare's own Pages page sends new static sites to Workers.
     https://developers.cloudflare.com/pages/
- **Bot Fight Mode** may challenge API traffic and cannot be adjusted by rule; it
  must be off for the zone.
  https://developers.cloudflare.com/bots/get-started/bot-fight-mode/
- **Terms**: package files are not excluded. Two cautions:
  - The CDN clause lets Cloudflare limit a non-Enterprise site that serves "video
    or a disproportionate percentage of pictures, audio files, or other large
    files", and names the Developer Platform as the *paid* service to use
    instead. Workers belongs to that platform, but whether its Free plan
    satisfies a clause that says "Paid Services" is **not settled by the text**.
    It clearly applies to proxying GitHub's archives through the Free zone, so do
    not do that.
    https://www.cloudflare.com/service-specific-terms-application-services/
  - Free Services can end at Cloudflare's sole discretion (the agreement above).

## 7. Cloudflare R2 behind a Free Worker, for comparison

- **Free each month [page]**: 10 GB-month, 1 million Class A operations,
  10 million Class B. Past that it is **billed**: storage $0.015 per GB-month,
  $0.0185 for new subscriptions from 2027-01-01 and existing ones from
  2027-03-15; $4.50 and $0.36 a million operations; units rounded up.
  https://developers.cloudflare.com/r2/pricing/
- An R2 subscription goes through a checkout first [page].
  https://developers.cloudflare.com/r2/get-started/
- The Worker's 100,000 a day is at most 3.1 million a month, under the 10 million
  reads if each request makes one read [inference]. **Storage has no such guard**:
  about 2,000 archives of 5 MB fill the free 10 GB.
- `r2.dev` is rate-limited and meant for development only.
- **Verdict**: fails the "can never bill" test.

## 8. jsDelivr and the smaller CDNs

- **Terms [page, effective 2026-10-05]**: free, with no limit on bandwidth or
  requests. Using it as a "general-purpose file or media hosting service" is
  prohibited, as are files in large quantities. Recommended ceiling 10,000
  actively accessed files a repository, soft limit 100,000. It may be withdrawn.
  https://github.com/jsdelivr/jsdelivr/blob/master/Terms%20of%20Use.md
- **Size [page]**: single GitHub files over 20 MB and packages over 150 MB are
  not supported by default. The documented path serves files *in the repository at
  a tag*; I found none for release assets.
  https://github.com/jsdelivr/jsdelivr
- **Staleness**: exact versions for ever, aliases 7 days, branches 12 hours
  [page]. For a branch the client is told `max-age=604800`, seven days
  [measured]. Purging needs access requested by email. **Never for the
  checkpoint.**
- **Permanence**: a tag once served is kept for ever and cannot be updated or
  withdrawn on request, so a mistaken publication stays public.
- **Others**: Statically and raw.githack.com publish no size limits on the pages
  I opened; raw.githack.com states it has no uptime guarantee and is run by one
  person. UNPKG serves npm only.
  https://statically.io/ , https://raw.githack.com/ , https://unpkg.com/

## 9. Other candidates

- **Codeberg**: a non-profit for free software, and it does not charge for
  resources. 750 MiB of Git plus 1.5 GiB for packages, releases, LFS and
  attachments before asking, about 320 archives of 5 MB. It says its
  infrastructure is "frequently abused as a content delivery network", so ask
  first. `codeberg.page` sent `max-age=60, stale-while-revalidate=3600`
  [measured]. A good second mirror.
  https://blog.codeberg.org/new-storage-limits-on-codeberg-what-you-need-to-know.html
  https://docs.codeberg.org/getting-started/faq/
- **GitLab.com**: 60 requests an hour per address without a login, in effect now;
  package registry requests are exempt. GitLab Pages: 1,000 requests per 50
  seconds per address, site up to 1 GB. A repository over 10 GiB becomes
  read-only, not billed.
  https://docs.gitlab.com/user/gitlab_com/rate_limits/
  https://docs.gitlab.com/user/gitlab_com/
  https://docs.gitlab.com/user/storage_usage_quotas/
- **Internet Archive**: "free storage, and free bandwidth, forever, for free" for
  library material. 1 TB an item, 1,000 files recommended, and executable files
  may be removed. One redirect to a numbered server [measured]. An archive of last
  resort, not an index host.
  https://help.archive.org/help/rights/ , https://help.archive.org/help/uploading-tips/
- **Fastly Fast Forward**: free services for eligible open-source projects, by
  application and approval. A sponsorship, not a guarantee by construction.
  https://www.fastly.com/fast-forward

## The pairs, with traffic

Assumption repeated: one archive is about 5 MB.

| Host | One archive per install | 2,150 requests per install |
|---|---|---|
| Workers static assets | no documented traffic limit; 20,000 archives fit in a version | no documented traffic limit; **9 such packages fill the 20,000 files** |
| GitHub Releases | no bandwidth limit; throttle unpublished | 3 releases a package at 1,000 assets each, over 4 hours to publish at 500 an hour |
| GitHub Pages | 100 GB is **20,000 installs a month**; 1 GB holds 200 archives | same bytes; 429 possible, no number |
| raw.githubusercontent.com | unpublished | likely refused within the first install [inference] |
| `api.github.com` | 60 installs an hour per address | 36 hours for one install |
| Any Worker script, Free | 100,000 installs a day | **46 installs a day** |
| R2 reads | 10 million a month free, then billed | 4,651 installs a month free, then billed |
| jsDelivr | 20 MB a file | 4 packages reach the recommended 10,000 files |
| GitLab Pages | 1,000 requests per 50 s per address | one install takes at least three 50-second windows |

**One archive per package is right on every host.** Loose files break the file
count long before they break the traffic.

### What a CI user behind a shared address hits first

- **Pair A**: the index from Workers has no documented per-address limit. The
  archive passes through `github.com`, whose anonymous throttle is unpublished.
  If the client calls `api.github.com` even once per install, that is the first
  wall: 60 an hour shared by everyone on the address. **The client must build the
  direct URL from the index and never call the API.**
- **Pair B**: nothing documented on traffic. The likely failure is a 403 or a
  challenge from the zone's own bot settings.
- **Pair C**: GitHub's throttle on both halves, so one block stops everything.

The client should send its own `User-Agent`, treat 403 and 429 as "try the
mirror", obey `Retry-After`, and keep archives in a local cache by digest.
`api.github.com` refused a request without a `User-Agent` with 403; release and
raw URLs did not [measured].

## Traps

1. **A Worker in front turns "free and unlimited" into a quota.** With
   `run_worker_first`, matching requests always run the script, and past the Free
   limit they get 429 instead of the static file. With Workers Caching on, cached
   static files are "billed at the same per-request rate as requests that invoke
   the Worker". On Free, 100,000 requests from one stranger would then stop the
   index until midnight UTC [inference]; on Workers Paid it becomes a bill.
   Deploy the static files with no script and no caching option.
   https://developers.cloudflare.com/workers/platform/pricing/
2. **Git LFS bills the owner for strangers' downloads.** Free: 10 GiB a month,
   about 2,100 archives of 5 MB. Without a payment method it is blocked. With one
   and the budget deleted, "you are billed for all usage beyond the free quota".
   Never use LFS here.
   https://docs.github.com/en/billing/concepts/product-billing/git-lfs
3. **25 MiB is below "some tens of MB".** Larger archives go to Releases only, or
   are cut into parts the index lists.
4. **A digest of a codeload archive can stop matching** after a change of
   compression settings.
5. **jsDelivr cannot unpublish.**

## Not verified

- The numeric limit for anonymous downloads from `github.com/.../releases/`,
  `codeload` and `raw`. None was found published, and I did not probe with bursts.
- Whether ghcr.io limits anonymous pulls. No official statement found.
- Whether Cloudflare's "large files" clause is satisfied by the Free plan of
  Workers. Only Cloudflare can answer.
- Whether opening a Cloudflare Free account asks for a card today: no account was
  created. The agreement ties it to Paid Services.
- Whether Workers Caching on the Free plan counts static files against the
  100,000 a day. The page states the rate, not the Free case.
- Whether Bot Fight Mode is off by default on a new Free zone.
- "A few seconds" of propagation for a Worker deployment: read, not timed.
- The Internet Archive's terms of use: the page returned no text without a
  browser.
- Anonymous download from GitLab's generic package registry: its page shows
  tokens only.
- A 5 MB archive for 2,150 files: assumed, not built.
- Everything here can change; the host may do so without the maintainer's
  consent. That can stop the service, not create a bill, under the conditions in
  "The answer".
