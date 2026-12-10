# Panel 270, historian's report (advisory, no veto)

Opened 2026-12-09. The clock: this seat has no shell (the brief, line 7-8),
so no `date` was run; the session's day is 2026-12-09 and every page below
was read on that day through WebFetch or WebSearch, its URL beside it. A
precedent is `verified` where the page was read today and the quoted words
are the page's as the fetch returned them; `unverified` where it could not
be read, and then it carries no weight. *Heroes of code* was not consulted
as evidence for anything below.

A caution on the instrument, said once: WebFetch hands the page to a small
model that answers a prompt, so a "quote" is what that model returned as
the page's words. Where it said a figure stood only in a table, that is
written; where it paraphrased, the line says so.

Written section by section; a stop leaves what is above it.

## 1. E1's pages, re-read 2026-12-09

| E1's claim | Page | What the page says today | Stands? |
|---|---|---|---|
| 20,000 files a site on Free | https://developers.cloudflare.com/pages/platform/limits/ | "Cloudflare Pages sites can contain up to 20,000 files on the Free plan." | **stands**, verified |
| 100,000 on paid, with `PAGES_WRANGLER_MAJOR_VERSION=4` | same | "Paid plans (such as Pro, Business, and Enterprise plans) can have up to 100,000 files per site." and "To enable this increased limit, set the environment variable `PAGES_WRANGLER_MAJOR_VERSION=4` in your Pages project settings." | **stands**, verified |
| 25 MiB a file | same | "The maximum file size for a single Cloudflare Pages site asset is 25 MiB." | **stands**, verified |
| builds 500 / 5,000 / 20,000; one at a time on Free; 20-minute timeout | same | the build counts are a table (500 Free, 5,000 Pro, 20,000 Business); "1 build at a time" on Free; "Concurrent builds are counted per account."; "Builds time out after 20 minutes." | **stands**, verified (the counts from the table, as the fetch reported it) |
| deployments kept 30 days, 100 newest kept | same | "Deployments are kept for 30 days."; the table: the 100 most recent deployments plus the current production one always kept | **stands**, verified |
| R2: no egress charge | https://developers.cloudflare.com/r2/pricing/ | "There are no charges for egress for any storage class." | **stands**, verified |
| R2 free tier 10 GB-month, 1 M Class A, 10 M Class B | same | "10 GB-month / month", "1 million requests / month", "10 million requests / month" | **stands**, verified |
| (not in E1) R2 prices | same | Standard "$0.0185 / GB-month", Class A "$4.50 / million requests", Class B "$0.36 / million requests"; the fetch also reported a note that pay-as-you-go subscriptions begun before 2027-01-01 keep "$0.015/GB-month" until 2027-03-15 (reported, not quoted, by the fetch) | new, verified as returned |
| public bucket as custom domain; `r2.dev` non-production, rate-limited | https://developers.cloudflare.com/r2/buckets/public-buckets/ | "Expose your bucket as a custom domain under your control."; "This endpoint is intended for non-production traffic."; "Public access through `r2.dev` subdomains is rate-limited and should only be used for development purposes." | **stands**, verified |
| R2 limits page (E1 did not read it) | https://developers.cloudflare.com/r2/platform/limits/ | objects per bucket "Unlimited"; data per bucket "Unlimited"; max object "5 TiB per object"; one request "5 GiB (single-part) / 4.995 TiB (multi-part)"; key length "1,024 bytes"; metadata "8,192 bytes"; buckets per account "Unlimited, with a default limit of 100,000."; concurrent writes to one key "1 per second" (a higher rate returns 429); `r2.dev` "has a variable rate limit applied to it." | new, verified |

**What it changes for question 3.** E1's inference (about nine Rebel
versions on Pages' Free plan) rests on a limit the page still states. R2's
limits page now answers what E1 left open: **no object count limit**, so
an index of files on R2 behind a custom domain has no growth ceiling of
Pages' kind; its costs are storage past 10 GB-month and operations past
the free tier, egress free. The `r2.dev` address is not one to publish an
index on, by R2's own words. Whether a custom domain on R2 answers `http://`
with a redirect as Pages did in C4 is not stated on the pages read; unread.

## 2. K3, the channels: what each asks of a project that ships C and builds with clang

All read 2026-12-09, all `verified` unless the line says otherwise.

**Homebrew (a tap).**
- https://docs.brew.sh/How-to-Create-and-Maintain-a-Tap : "Taps are external
  sources of Homebrew formulae, casks and/or external commands", "usually a
  Git repository available online"; "If hosted on GitHub, we recommend that
  the repository's name start with `homebrew-`" (a recommendation); formulae
  "can be added under either the `Formula` subdirectory, the
  `HomebrewFormula` subdirectory or the repository's root"; "Users can
  install any of your formulae directly with `brew install
  user/repository/formula`"; bottles (binary packages) "will be built by
  GitHub Actions" if the default workflows are kept.
- https://docs.brew.sh/Formula-Cookbook : a formula "can be created with
  `brew create <URL>` where `<URL>` is a zip or tarball"; its install
  example is `system "./configure", *std_configure_args(prefix: libexec)`;
  `bin.install` "moves the file `foo` into the formula's `bin` directory";
  "Add a valid test to the test do block of the formula."; a bottle is a
  "pre-built keg poured into a rack of the Cellar instead of building from
  upstream sources". So a tap formula **builds from source by running
  commands** (the page's `system` example) and **ships a binary only if a
  bottle is made**; whether the one clang line can stand as that `system`
  call is an inference from the example, unrun (K1 and K2's to try).
  The `libexec` prefix in the page's own example is where K1 found
  `heroes` does not look for `runtime/`.
- **Does Homebrew itself need `curl` and `git`? Yes, both, by its own
  installer.** https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh :
  `REQUIRED_GIT_VERSION=2.7.0`, `REQUIRED_CURL_VERSION=7.41.0`, and the
  aborts "You must install Git before installing Homebrew." and "You must
  install cURL before installing Homebrew."; on macOS "A usable Git is
  required to install Homebrew. Install Git, Xcode or the Xcode Command Line
  Tools." https://docs.brew.sh/Homebrew-on-Linux gives the Debian line
  `sudo apt-get install build-essential procps curl file git`. On macOS,
  https://docs.brew.sh/Installation : "When building formulae from source,
  Command Line Tools (CLT) for Xcode ... or Xcode"; and
  https://docs.brew.sh/Support-Tiers : "Xcode Command Line Tools are not
  required when installing bottles or casks on Apple Silicon."
- Homebrew's Linux floor, a precedent for question 6:
  https://docs.brew.sh/Support-Tiers Tier 1 Linux: "Using a system `glibc`
  version ≥ 2.39"; https://docs.brew.sh/Homebrew-on-Linux : "Homebrew can
  install its own current versions of glibc and gcc for older distributions
  of Linux."

**Scoop.** https://github.com/ScoopInstaller/Scoop/wiki/App-Manifests :
required properties are `version`, `description`, `homepage`, `license`;
`url` ("The URL or URLs of files to download."), `hash` ("a file hash for
each URL in `url`") and `bin` ("programs (executables or scripts) to make
available on the user's path") are listed as optional; `installer` is
"Instructions for running a non-MSI installer", able to run a `file` or a
`script`. https://github.com/ScoopInstaller/Scoop/wiki/Creating-an-app-manifest :
installs from "scoop install hello.json", a network share, or a URL. **Neither
page says a manifest builds from source**; its examples download a file and
put it on the PATH. Whether an `installer` `script` could run clang is an
inference, unverified, and would need clang on the user's Windows machine.

**winget.** https://learn.microsoft.com/en-us/windows/package-manager/package/manifest :
the minimal schema requires, per installer, `InstallerType` ("exe, msi, msix,
inno, wix, nullsoft, appx, font"), `InstallerUrl` and `InstallerSha256`;
"All tools must support a silent install."; "Only one pull request per
package version is allowed." https://github.com/microsoft/winget-pkgs/blob/master/doc/manifest/schema/1.12.0/installer.md :
"Portable packages are supported as of Windows Package Manager 1.3." and
"Zip packages are supported as of Windows Package Manager 1.5.";
"NestedInstallerType is required when InstallerType is an archive type such
as '.zip'"; `PortableCommandAlias` is "The alias which is added to the PATH".
**Every type the pages list is a built artefact; no source type is listed.**
So winget needs a binary (a zip holding `heroes.exe` and `runtime/` is the
nearest shape). Trying it in private:
https://learn.microsoft.com/en-us/windows/package-manager/winget/install :
`winget install --manifest <path>`, and "this feature needs to be enabled by
an administrator. To enable this feature run `winget settings --enable
LocalManifestFiles`."

**Nix flake.** https://nix.dev/manual/nix/stable/command-ref/new-cli/nix3-flake :
a flake is "a filesystem tree (typically fetched from a Git repository or a
tarball) that contains a file named `flake.nix` in the root directory";
"packages.x86_64-linux must be an attribute set of derivations built for the
`x86_64-linux` platform"; "Nix will automatically generate and use a _lock
file_ called `flake.lock`"; references `path:` ("arbitrary local
directories"), `git:`, `tarball`. **Flakes are experimental by Nix's own
manual**: "This program is experimental and its interface is subject to
change.", and https://nix.dev/manual/nix/stable/development/experimental-features
lists `flakes` among "Currently available experimental features", which
"can be changed or removed at any time". A flake by path is the private
trial the brief names.

**A Claude Code plugin.** https://code.claude.com/docs/en/plugins-reference :
the manifest `.claude-plugin/plugin.json` "is optional", and "`name` is the
only required key"; the standard layout's `bin/`: "Files here are on the
Bash tool's `PATH` while the plugin is enabled ... claude.ai and Cowork don't
install a plugin that has this directory"; `--plugin-dir` loads a plugin from
a folder (the page names the `inline` marketplace for it).
https://code.claude.com/docs/en/plugins/marketplace-reference.md : plugin
sources are a relative path, `github`, `url` (a git repository), `git-subdir`
("One subdirectory of a git repository, fetched with a sparse checkout"; "Claude
Code asks the server for a partial clone"), `npm`, `archive` ("Zip archive
over HTTPS", with `sha256`: "Claude Code refuses a download that doesn't
match") and `command` ("Use a `command` source when a tool installed on the
user's machine produces the plugin directory"; the command "prints the plugin
directory's absolute path as one line and exits 0"). **No page read says a
plugin builds C**; a plugin carries files, so a `heroes` in `bin/` would be a
binary per platform. The `command` source is a route nobody listed: `heroes`
installed by another channel prints the plugin's folder, and the plugin
carries no binary (the page's words; whether it fits CLAUDE.md § 10 is the
panel's, not mine). `git-subdir`'s sparse, partial clone of one folder is
also the shape G2 measured for a pointer into this monorepo.

**What the channels say for question 4, read together.** A Homebrew
formula builds from source by its cookbook's own example; a flake's
packages are "derivations built for" a platform; winget needs a built
artefact by its schema; Scoop's pages show only downloaded files. Homebrew's
own installer refuses to proceed without `curl` and `git`, so a Homebrew
user has both.

## 3. How package managers fetch

Each block: what the tool runs or links, what its pages say of roots, how
its index is hosted and how a version is published. All read 2026-12-09.

### Go (`cmd/go`, the module proxy, the checksum database), verified

- **In-process HTTP and TLS.**
  https://github.com/golang/go/blob/master/src/cmd/go/internal/web/http.go
  imports `"crypto/tls"` and `"net/http"`; its wrapper "rejects redirects to
  plain-HTTP URLs if the original URL was secure", with the error
  "redirected from secure URL %s to insecure URL %s", and caps redirects at
  10 ("Go's http.DefaultClient allows 10 redirects before returning an
  error", "Mimic that behavior here"). A precedent for what route (d) must
  keep: Heroes' `curl` line holds five redirects, https only.
- **`git` as a program, only for `direct`.** https://go.dev/ref/mod :
  "The default value of `GOPROXY` is: `https://proxy.golang.org,direct`";
  "`direct` indicates that the `go` command should communicate with a
  version control system"; "A version control tool must be installed in a
  directory in `PATH` in order for the `go` command to use it"; "the `go`
  command by default will only use `git` and `hg` to download code from
  public servers." So a Go user fetching through the proxy needs no `git`;
  route (c) of git, *pointers in, files out*, is Go's shape.
- **The index is files, one archive per version.** Same page: the proxy's
  endpoints are `$base/$module/@v/list` ("a list of known versions ... in
  plain text, one per line"), `@v/$version.info`, `@v/$version.mod`,
  `@v/$version.zip` ("a zip file containing the contents of a specific
  version of a module") and `@latest`; and "The requests have no query
  parameters, and no specific headers are required, so even a site serving
  from a fixed file system (including a `file://` URL) can be a module
  proxy." **The precedent for Heroes' static index is exact in shape**
  (`versions`, a list, then content), **with one departure**: Go serves a
  version's files as one zip, Heroes as one address per file (C2: 2,141
  `curl` processes for Rebel 0.1.0).
- **No publishing step.** https://proxy.golang.org/ : to get a version in,
  tag it and "explicitly request that version via `go get
  module@version`", after which it should appear "within about a minute";
  "We do not accept requests to remove cached modules or versions from
  proxy.golang.org."; a bad release "may still be available in the mirror
  even if it is not available at the origin." Route (f) of the index, *an
  index derived from a forge on the first request*, is this.
- **Who holds a name.** https://go.dev/ref/mod : "A module path is the
  canonical name for a module"; "The repository root path is the portion of
  the module path that corresponds to the root directory of the version
  control repository where the module is developed." The name is the
  repository's address; nobody allocates it.
- **What refuses other bytes.** https://proxy.golang.org/ : sum.golang.org
  is "an auditable checksum database which will be used by the go command to
  authenticate modules", and "records cannot be modified or removed once
  they have been added to the tree." https://go.dev/ref/mod : "`GOSUMDB`
  defaults to `sum.golang.org`, the Go checksum database run by Google"; on
  a mismatch with `go.sum`, "the `go` command reports a security error and
  deletes the downloaded file without adding it into the module cache."
- **A withdrawn version.** https://go.dev/ref/mod : "A `retract` directive
  indicates that a version or range of versions of the module defined by
  `go.mod` should not be depended upon."; "users will not upgrade to it
  automatically"; "The `retract` directive was added in Go 1.16."
- **Roots.** https://pkg.go.dev/crypto/x509 : "The environment variables
  SSL_CERT_FILE and SSL_CERT_DIR can be used to override the system default
  locations"; `SetFallbackRoots` (go1.20) "sets the roots to use during
  certificate verification, if no custom roots are specified and a platform
  verifier or a system certificate pool is not available" (the docs give a
  container without a root bundle as the example).
  https://pkg.go.dev/golang.org/x/crypto/x509roots/fallback : "Package
  fallback embeds a set of fallback X.509 trusted roots in the application",
  "This allows the application to work correctly even if the operating
  system does not provide a verifier or system roots pool"; its bundle is
  "parsed from the NSS trust store"; "It's recommended that only binaries,
  and not libraries, import this package."; "This package must be kept up
  to date for security and compatibility reasons. Use govulncheck to be
  notified of when new versions of the package are available." **This is
  route (j) with a fallback rule, not a replacement rule**: the system's
  roots first, carried roots only where the system has none. Whether the
  `go` command itself imports `fallback` was not read; unverified.

### Cargo and crates.io, verified except one line

- **libcurl and libgit2 as libraries.**
  https://raw.githubusercontent.com/rust-lang/cargo/master/Cargo.toml :
  `curl = "0.4.49"`, `curl-sys = "0.4.88"`, `git2 = { version = "0.21.0",
  features = ["https", "ssh"] }`, `gix = ...`, and the feature `all-static =
  ['vendored-openssl', 'curl/static-curl', 'curl/force-system-lib-on-osx',
  'vendored-libgit2']`. **Whether rust-lang's own distribution builds Cargo
  with `all-static`** rests on a Debian patch description the search
  reported ("primarily used by rust-lang/rust distributing cargo the
  executable"); its page answered 404 when fetched: **unverified**.
- https://doc.rust-lang.org/cargo/reference/config.html :
  `net.git-fetch-with-cli`, default false: "If this is `true`, then Cargo
  will use the `git` executable to fetch registry indexes and git
  dependencies. If `false`, then it uses a built-in `git` library.";
  `http.cainfo`: "If not specified, Cargo attempts to use the system
  certificates."; `http.proxy` falls back to "`HTTPS_PROXY` or
  `https_proxy`"; `http.multiplexing`, default true: "Cargo will attempt to
  use the HTTP2 protocol with multiplexing. This allows multiple requests to
  use the same connection, usually improving performance when fetching
  multiple files." That last is the precedent for route (b) of curl.
- **The index is files of metadata, the payload one file per version.**
  https://doc.rust-lang.org/cargo/reference/registry-index.html : "The `git`
  protocol stores index files in a git repository and the `sparse` protocol
  fetches individual files over HTTP"; "one file for each package ... Each
  version of the package has a separate line in the file"; `cksum` is "A
  SHA256 checksum of the `.crate` file"; "The JSON objects should not be
  modified after they are added except for the `yanked` field"; the download
  endpoint "should send the `.crate` file for the requested package";
  "Cargo caches the crate metadata files, and captures the `ETag` or
  `Last-Modified` HTTP header". The page does not call a `.crate` a tarball,
  so this report does not either.

### Zig (`build.zig.zon`), verified at tag `0.15.1` and in two release notes

Zig's repository moved: `github.com/ziglang/zig/blob/master/...` answered
404 and Codeberg served a bot check, so the files were read at the `0.15.1`
tag on GitHub's raw host; newer text is unread.
- **Own HTTP, own TLS, own git client, own unpackers.**
  https://raw.githubusercontent.com/ziglang/zig/0.15.1/src/Package/Fetch.zig :
  accepts `file`, `http`, `https`, `git+http`, `git+https` ("unsupported URL
  scheme: {s}" otherwise), holds `http_client: *std.http.Client`, and
  unpacks `tar.gz`, `tar.xz`, `tar.zst`, `zip`, plain `tar` and `git_pack`.
  https://raw.githubusercontent.com/ziglang/zig/0.15.1/src/Package/Fetch/git.zig :
  "Git support for package fetching. This is not intended to support all
  features of Git: it is limited to the basic functionality needed to clone
  a repository for the purpose of fetching a package." **This is route (e)
  of git, a minimal git client in the compiler, held by a living compiler.**
- **What happened at the debut.** https://ziglang.org/download/0.11.0/release-notes.html :
  "Zig 0.11 is the début of the official package manager."; "Zig 0.11.0 now
  provides a client implementation of Transport Layer Security v1.3."; "there
  is not yet a TLS server implementation and so this code has not been
  fuzz-tested."; the HTTP client "is used by the Compiler to fetch URLs as
  part of Package Management" and "is still very immature and not yet
  tested in a robust manner."; "The hash is not of the archive itself, but
  of its contents."; "There is no "official" package repository." When TLS
  1.2 reached Zig's client: the search found commits of late 2024 and 2025,
  no release note said so on the pages read; **unverified**.
- **Roots from the system, no carried set.**
  https://raw.githubusercontent.com/ziglang/zig/0.15.1/lib/std/crypto/Certificate/Bundle.zig :
  `rescan` "scans the host operating system file system standard locations
  for certificates"; on Linux it tries six files in order, the first
  `/etc/ssl/certs/ca-certificates.crt`, then three directories; on Windows
  it opens the `ROOT` store. Where none is found on Linux the bundle is
  empty and `rescan` returns no error (the fetch's reading of the code).
- **No index; a URL and a hash.**
  https://raw.githubusercontent.com/ziglang/zig/0.15.1/doc/build.zig.zon.md :
  "Each dependency must either provide a `url` and `hash`, or a `path`."; the
  hash "is computed from the file contents of the directory of files that is
  obtained after fetching `url`" "and applying the inclusion rules given by
  `paths`"; "When updating this field to a new URL, be sure to delete the
  corresponding `hash`, otherwise you are communicating that you expect to
  find the old hash at the new URL." Heroes' `sum` is likewise a sum over a
  version's files, not over an archive's bytes (00-shared.md, the index).

### opam, verified in part

https://opam.ocaml.org/doc/Manual.html : `download-command` is "the command
to use for downloading packages"; "If set to a single element, will use the
`curl` and `wget` presets if set to those idents, and use the named
executable with a curl-compatible command-line otherwise." **opam runs an
external downloader, `curl` or `wget`, as Heroes runs `curl`**: precedent
for routes (a) and (i). "opam repositories can be accessed using local or
remote (ssh) paths, HTTP URLs, or one of the supported version control
systems (git, Mercurial, Darcs)." Whether opam *requires* one of the two
and what it picks when both are absent: https://opam.ocaml.org/doc/Install.html
does not say; unverified.

### Swift Package Manager, verified

https://github.com/swiftlang/swift-evolution/blob/main/proposals/0292-package-registry-service.md :
status "Implemented (Swift 5.7)"; the motivation: "it clones the Git
repository for each dependency", and "A version tag in the Git repository
for a dependency can be reassigned to another commit at any time."; the
registry's endpoints list releases, fetch a release's metadata, and
"Download source archive for a package release" at
`/{scope}/{name}/{version}.zip`; "Swift Package Manager will refuse to
download dependencies if there's a mismatch in integrity checksums."; "If no
prior checksum exists, it's saved to `Package.resolved`", the model named
"Trust on first use (TOFU)". The proposal read states no rule that a
release is immutable. **SwiftPM added an HTTP registry of archives, its
proposal naming as motivation the case E2 just measured on Rebel: one
version's name over two sets of bytes.**

### Nimble, verified

https://nim-lang.github.io/nimble/index.html : Nimble "has some runtime
dependencies on external tools, these tools are used to download Nimble
packages"; "you need to have git installed and added to your environment
PATH"; "The same goes for Mercurial repositories."; minimum "Git 2.22 from
2019-06-07". https://github.com/nim-lang/packages : "Packages.json is a
simple array of objects", each with a `url` ("The url from which to
retrieve the package") and a `method` ("Currently "git" and "hg" is
supported"); "To add your own package, fork this repository, edit
packages.json and make a pull request." **This is the author's variant of
2026-11-23, an index of pointers a request amends, as a living language
runs it**; its price, by its own page, is `git` on every user's PATH.
The Swift Package Index keeps the same shape:
https://github.com/SwiftPackageIndex/PackageList : "The canonical list of
repositories indexed by the Swift Package Index"; "Anyone can add a package
to the Swift Package Index."; "The package repositories must all be
publicly accessible."; "The packages should have at least one release
tagged as a semantic version".

### Plain HTTP where the bytes are pinned (route (k)), verified with a caveat

https://wiki.debian.org/SecureApt : "secure apt adds an OpenPGP signature
for the Release file"; Release lists checksums of the Packages files, and
when apt "downloads an individual package, it can also check its checksum
against the content of the Packages file"; "a chain of verification from
the package that you are going to install" back to the provider. The page
does not say whether the transport must be HTTPS; it rests integrity on the
signature and the hash chain alone. The page marks itself outdated. Heroes'
`fetch` has the same chain's lower half (the catalogue's `sum` over the
list, the list over each file); its root is the catalogue, not a signature.

### Tools that carry their own roots (route (j)), verified

- **Node.js**: https://nodejs.org/api/cli.html , `--use-bundled-ca`: "The
  bundled CA store, as supplied by Node.js, is a snapshot of Mozilla CA
  store that is fixed at release time. It is identical on all supported
  platforms."; `--use-system-ca` "Added in: v23.8.0". Kept fresh by
  releasing Node.
- **Deno**: https://docs.deno.com/runtime/reference/env_variables/ ,
  `DENO_TLS_CA_STORE`: "Possible values: `system`, `mozilla`. Defaults to
  `mozilla`." The page does not say where the `mozilla` store lives;
  that Deno carries it in its binary is an inference, unverified.
- **Python's certifi**: https://pypi.org/project/certifi/ : "Python package
  for providing Mozilla's CA Bundle"; "Certifi does not support any
  addition/removal or other modification of the CA trust store content.";
  its versions are dates, the newest "2026.11.20". Kept fresh by releases.
- **curl's own extract**: https://curl.se/docs/caextract.html : "The Mozilla
  CA certificate store in PEM format (around 200KB uncompressed)"; "This
  service checks for updates every day"; the bundle "last updated by Mozilla
  on Thu Dec 3 04:12:02 2026 GMT" (as the fetch returned the date).
- **Go's `fallback`**, above: carried roots used only where the system has
  none, "must be kept up to date".

**Where roots are missing**, by the pages: Go falls back where a binary
imports `fallback`; Node and Deno default to their own store, so a bare
image's missing `ca-certificates` does not reach them (an inference from
"identical on all supported platforms" and "Defaults to `mozilla`"); Zig
and Cargo read the system's and have nothing else on the pages read.

## 4. Publishing: names, withdrawal, other bytes under an old version

- **crates.io**, verified: https://doc.rust-lang.org/cargo/reference/publishing.html :
  "a publish is generally permanent. The version can never be overwritten,
  and the code cannot be deleted."; "crate names on crates.io are allocated
  on a first-come-first-serve basis. Once a crate name is taken, it cannot
  be used for another crate."; a yank: "no new dependencies can be created
  against that version, but all existing dependencies continue to work",
  "all packages with a `Cargo.lock` will not break, while any future
  `Cargo.lock` files generated will not list the yanked version"; "A yank
  **does not** delete any code"; the goal is for crates.io "to act as a
  permanent archive of crates that does not change over time." **Later**:
  https://rust-lang.github.io/rfcs/3660-crates-io-crate-deletions.html
  "proposes a mechanism for crate authors to delete their crates from
  crates.io under certain conditions": published "less than 72 hours", or a
  single owner, no reverse dependencies, and "downloaded less than 100
  times for each month it has been published"; whether a deleted name may
  be reused is an unresolved question there. Whether and when crates.io
  implemented it was not read. (crates.io's own policy page rendered
  nothing to the fetch, and https://rust-lang.org/policies/crates-io/
  answered 404: unread.)
- **Go**, verified, section 3: the name is the repository; `retract` since
  1.16; the proxy refuses removal requests; the checksum database is
  append-only and a mismatch is "a security error".
- **npm**, verified, and **what happened to them**:
  https://blog.npmjs.org/post/141577284765/kik-left-pad-and-npm (dated
  "March 23rd, 2016 6:21pm"): "Azer unpublished his `kik` package and 272
  other packages"; "we began observing hundreds of failures per minute";
  "This impacted many thousands of projects."; npm "took the unprecedented
  step of re-publishing the original `0.0.3`".
  https://blog.npmjs.org/post/141905368000/changes-to-npms-unpublish-policy
  (dated "March 29th, 2016 9:57am"): "If the version is less than 24 hours
  old, you can unpublish it."; older, "the unpublish will fail, with a
  message to contact support@npmjs.com"; support will check "if removing
  that version of your package would break any other installs. If so, we
  will not remove it."; "No new packages can be published using the same
  name and version." Today, https://docs.npmjs.com/policies/unpublish :
  "you can unpublish anytime within the first 72 hours after publishing";
  later only with "no other packages in the npm Public Registry depend on
  it", "less than 300 downloads over the last week" and "a single
  owner/maintainer"; "Once `package@version` has been used, you can never
  use it again."
- **SwiftPM**, verified, section 3: TOFU checksums in `Package.resolved`;
  the motivation was reassignable tags.

**Read together**: every registry read refuses other bytes under a
published version, by policy (crates.io, npm) or by a record that runs
(Go's checksum database, SwiftPM's `Package.resolved`, Heroes' own `sum`
in the catalogue). npm let a version vanish and narrowed that after
left-pad cost "many thousands of projects"; crates.io never allowed it,
and RFC 3660 proposes a narrow door. Withdrawal, where kept, is a mark and
not a deletion (Cargo's yank, Go's retract).

## 5. The oldest compiler a package builds with

- **Cargo `rust-version`**, verified. https://rust-lang.github.io/rfcs/2495-min-rust-version.html :
  "Start Date: 2018-06-28", "Rust Issue: rust-lang/rust#65262"; summary:
  "Add `rust` field to the package section of `Cargo.toml` which will be
  used to specify crate's Minimum Supported Rust Version". The landing
  release: https://doc.rust-lang.org/cargo/reference/rust-version.html
  "**MSRV:** Respected as of 1.56" (the page does not say *stabilised*).
  With an older toolchain: "Cargo will report that as an error to the
  user. This makes the support expectations clear and avoids reporting a
  less direct diagnostic like invalid syntax or missing functionality in
  the standard library."; opt-out `--ignore-rust-version`; "`cargo add`
  will auto-select the dependency's version requirement to be the latest
  version compatible with your `rust-version`." The index carries it per
  version (`rust_version`, section 3), and
  https://doc.rust-lang.org/cargo/reference/resolver.html : "With the
  `fallback` setting, the resolver will prefer packages with a Rust version
  that is less than or equal to your own Rust version", the default of
  resolver `"3"` ("`edition = "2024"` default, requires Rust 1.84+").
  **Cargo is route (e), a mix: a manifest field, copied into the index, which
  `cargo add` and the resolver read.**
- **Go's `go` line**, verified. https://go.dev/doc/toolchain : "Before Go
  1.21, Go toolchains treated the `go` line as an advisory requirement: if
  builds succeeded the toolchain assumed everything worked, and if not it
  printed a note about the potential version mismatch."; "Go 1.21 changed
  the `go` line to be a mandatory requirement instead."; with a newer line,
  "the `go` command runs the newer toolchain instead", looking for it on the
  PATH "and otherwise downloads and caches a copy"; "The default
  `GOTOOLCHAIN` setting is `auto`"; with switching disabled, "the `go`
  command will refuse to run in a main module or workspace in which the
  `go` line requires a newer version of Go." https://go.dev/ref/mod : "If an
  older Go version builds one of the module's packages and encounters a
  compile error, the error notes that the module was written for a newer
  Go version." **Go before 1.21 is route (d), the better message; Go after
  1.21 is route (b), a field that refuses.**
- **Zig `minimum_zig_version`**, verified at `0.15.1`:
  https://raw.githubusercontent.com/ziglang/zig/0.15.1/doc/build.zig.zon.md :
  "This is currently advisory only; the compiler does not yet do anything
  with this version."

**Read together**: all three declare the oldest compiler in the package's
manifest. V1b's finding, a `v0.6.0` compiler failing on `use <rebel>/...`
with "nothing naming the compiler's age", is the case Cargo's page names as
the reason for its error ("avoids reporting a less direct diagnostic like
invalid syntax") and the case Go's pre-1.21 note answered. CLAUDE.md § 2
and `catalogue.hero:8-13` refuse a declared version deliberately; no
precedent read does without one, so the departure is deliberate here and
should stay written as one.

## 6. Defaults and floors of shipped binaries

- **Default optimisation level**, verified.
  Cargo, https://doc.rust-lang.org/cargo/reference/profiles.html : `[profile.dev]
  opt-level = 0`, `[profile.release] opt-level = 3`; "The `dev` profile is
  used for normal development. It is the default for build commands like
  `cargo build`"; "The `--release` flag is equivalent to
  `--profile=release`." https://doc.rust-lang.org/cargo/commands/cargo-install.html ,
  `--debug`: "Build with the `debug` profile instead of the `release`
  profile", so `cargo install` defaults to release (the page's implication,
  no sentence says it whole). **Cargo picks the level by verb**, as Heroes
  does with `build` and `run`.
  Zig, https://ziglang.org/documentation/0.15.1/ , Build Mode: "Debug"
  marked "(default)", its bullets "Fast compilation speed", "Safety checks
  enabled", "Slow runtime performance"; ReleaseSafe "Safety checks enabled",
  "Medium runtime performance".
  Go, https://pkg.go.dev/cmd/compile : `-N` "Disable optimizations.", `-l`
  "Disable inlining."; that optimisation is on by default is the flag's
  implication, no sentence says it.
- **macOS floor**, verified. Rust,
  https://doc.rust-lang.org/rustc/platform-support/apple-darwin.html : "The
  minimum supported version is macOS 10.12 Sierra on x86, and macOS 11.0
  Big Sur on ARM64."; "This version can be raised per-binary by changing
  the deployment target ... `rustc` respects the common environment
  variables used by Xcode to do so, in this case
  `MACOSX_DEPLOYMENT_TARGET`."; the default is printed by `rustc
  --print=deployment-target` (the page gives no value). Go,
  https://go.dev/wiki/MinimumRequirements : "For Go 1.27 and later: macOS
  13 Ventura or newer". **Both state a floor that does not move with the
  build machine; R1 found Heroes' binaries carry the build machine's
  `minos 27.2`.** That Rust's default equals its stated minimum is an
  inference from "can be raised"; unverified.
- **glibc floor**, verified. Rust,
  https://doc.rust-lang.org/rustc/platform-support.html :
  `x86_64-unknown-linux-gnu` "64-bit Linux (kernel 3.2+, glibc 2.17+)",
  `aarch64-unknown-linux-gnu` "ARM64 Linux (kernel 4.1+, glibc 2.17+)".
  **What happened to them**:
  https://blog.rust-lang.org/2022/08/01/Increasing-glibc-kernel-requirements/ :
  from "glibc >= 2.11" and "kernel >= 2.6.32" to "glibc >= 2.17" and
  "kernel >= 3.2", "with the Rust 1.64.0 release"; "Creating binaries that
  support old glibc versions requires either building on an operating
  system with old glibc (for native builds)" (the fetch cut the sentence
  there); "LLVM 16 will require GCC 7.1 or newer". So Rust's floor is held
  by an old build environment, and it was raised when that environment cost
  too much. Go, https://go.dev/wiki/MinimumRequirements : "For Go 1.24 and
  later: Kernel version 3.2 or later."; no glibc floor stated. Python,
  https://peps.python.org/pep-0600/ (Status "Final", Created "03-May-2019"):
  "the wheel's creator promises that the wheel will work on any mainstream
  Linux distro that uses glibc version" X.Y or newer; "Wheels have to be
  built on carefully-chosen platforms of the oldest possible vintage."; "the
  auditwheel project will maintain an up-to-date set of tools and build
  images". Homebrew's Tier 1 Linux asks glibc ≥ 2.39 (section 2).
  **A route nobody listed**: Zig's linker targets a chosen glibc without an
  old image. https://andrewkelley.me/post/zig-cc-powerful-drop-in-replacement-gcc-clang.html
  ("2020 Mar 24"): the glibc stubs "amount to only 192 KB (27 KB gzipped),
  and they allow Zig to target any version of glibc", with
  `-target native-native-gnu.2.25` on `zig build-exe`, while "`zig cc`
  currently does not provide a way to choose a specific glibc version" (as
  of that post); https://github.com/rust-cross/cargo-zigbuild : "To build
  for a specific minimum glibc version, add that version as a suffix to the
  `--target` value", with the caveat "This feature does not necessarily
  match the behaviour of dynamically linking". For Heroes it would apply to
  the shipped `heroes` built on the CI only, and it brings a second C
  toolchain to that build; whether that collides with *the C toolchain
  stays the machine's* is the panel's reading, not mine.
- **Static Linux binaries**, verified. Go, https://go.dev/doc/faq : "The
  linker in the `gc` toolchain creates statically-linked binaries by
  default."; https://pkg.go.dev/cmd/cgo : "The cgo tool is enabled by
  default for native builds on systems where it is expected to work",
  disabled when cross-compiling or when no C compiler is found, "set it to
  1 to enable the use of cgo, and to 0 to disable it." Zig, the post above:
  "Zig currently assumes a static libc when musl is chosen", and `file`
  reads the result "statically linked". cargo-zigbuild: static glibc "is
  **not supported**", a `*-musl` target recommended instead. Rust lists
  `x86_64-unknown-linux-musl` "64-bit Linux with musl 1.2.5" (platform
  support page). **Every static route read goes through musl or through no
  libc at all; none through glibc's `-static`**, the route R4 found failing.

## 7. The precedents each question rests on

| Q | Precedent | Status |
|---|---|---|
| 1 curl | Go: HTTP and TLS in-process, https-to-http redirects refused, 10 redirects | verified |
| 1 | Zig: own HTTP, TLS 1.3 client at the debut, "very immature", "not been fuzz-tested" | verified |
| 1 | Cargo: libcurl linked as a library; HTTP/2 multiplexing on one connection by default | verified |
| 1 | Cargo dist built `all-static` | **unverified** |
| 1 | opam: `curl` or `wget` run as programs (`download-command`) | verified |
| 1 | Homebrew: refuses to install without `curl` and `git` | verified |
| 1 | Go `fallback`: carried roots only where the system has none, "must be kept up to date" | verified |
| 1 | Node: bundled Mozilla store "fixed at release time", the default | verified |
| 1 | Deno: `mozilla` store the default | verified; carried in binary **unverified** |
| 1 | apt: integrity by signature and hash chain, transport not named | verified |
| 2 git | Go: `git` only for `direct`; the proxy needs none | verified |
| 2 | Zig: a minimal git client in the compiler | verified |
| 2 | Cargo: built-in git library, `git` CLI opt-in | verified |
| 2 | Nimble: `git` required on PATH | verified |
| 2 | Claude Code `git-subdir`: sparse, partial clone of one folder | verified |
| 3 index | Go proxy: static files incl. `file://`, one zip per version, no publish step | verified |
| 3 | Cargo sparse index: one metadata file per crate, one `.crate` per version | verified |
| 3 | Nimble, Swift Package Index: pointer lists amended by request | verified |
| 3 | Go sumdb append-only; crates.io "can never be overwritten"; npm "never use it again" | verified |
| 3 | yank / retract / npm unpublish after left-pad / RFC 3660 proposed | verified |
| 3 | SwiftPM: registry added, motivated by tags that move | verified |
| 3 | R2: no object-count limit; Pages: 20,000 files Free | verified |
| 4 channels | Homebrew tap builds from source; bottles optional | verified |
| 4 | winget: built artefact only; local manifests need an admin's setting | verified |
| 4 | Scoop: builds from source | **unverified** (not stated) |
| 4 | Nix flakes experimental by Nix's manual | verified |
| 4 | Claude Code plugin: `bin/` binaries; `command` source | verified |
| 5 oldest | Cargo `rust-version`, RFC 2495, respected as of 1.56, error + resolver fallback | verified |
| 5 | Go `go` line advisory before 1.21, mandatory since; GOTOOLCHAIN=auto | verified |
| 5 | Zig `minimum_zig_version` advisory only | verified |
| 6 -O, floors | Cargo build at 0, install at release; Zig Debug default | verified |
| 6 | Rust macOS 10.12 / 11.0 floor, raised by `MACOSX_DEPLOYMENT_TARGET`; Go macOS 13 | verified |
| 6 | Rust glibc 2.17 since 1.64.0, by old build environments | verified |
| 6 | manylinux: oldest-vintage build images | verified |
| 6 | Zig glibc-version targeting; cargo-zigbuild suffix | verified |
| 6 | Go static by default; Zig static on musl; glibc static unsupported in cargo-zigbuild | verified |

## Verdict, argument, condition (the historian's format)

**verdict**: approve (advisory)

**argument** (116 words): Every route the brief lists has a living
precedent; history refuses none. Three departures should be written down
as deliberate or repaired. Every package source read ships a version as one
download (Go's zip, Cargo's `.crate`, SwiftPM's zip, Zig's archive); Heroes
serves one address per file, 2,141 processes in C2. Rust and Go state a
macOS floor independent of the build machine; Heroes inherits the
builder's (R1). Cargo, Go and Zig all declare the oldest compiler; Heroes
refuses that by § 2, and V1b shows the silent failure Go answered with a
note, then in 1.21 with a refusal. Carried roots, where read, are a
fallback (Go) or a release-pinned store (Node, certifi), refreshed by
release.

**condition**: my reading turns if a registry is found that serves one
address per file of a version and kept it at scale, or a toolchain that
ships binaries whose macOS floor is the build machine's by design; or if
Zig's TLS history shows its own client failing package fetches in the
field (that would weigh against an own-crypto route, not against
`hero_tls`'s platform stacks).

**Per question** (adopt / adopt with conditions / refuse; advisory):
1. `curl`: **adopt with conditions** route (d): keep Go's redirect rules
   (https only, a cap), read `HTTPS_PROXY` (Cargo, Go), and roots as Go's
   `fallback` does: the system's first, carried roots only where none,
   refreshed every release (Node, certifi).
2. `git`: **adopt** (c) for consumers, as Go's proxy does; a git source
   stays for whoever chooses it.
3. The index: **adopt with conditions**: any engine, provided a published
   version's bytes are refused if they change (every precedent has this),
   and that the per-file layout is a written choice against the single
   download every package source read uses.
4. Channels: **adopt with conditions**: Homebrew tap from source first (it
   brings `curl` and `git`); winget only with a CI-built binary; a flake is
   on an experimental interface.
5. Oldest `heroes`: **adopt with conditions** (d) at least: Cargo's own
   stated reason for its error is V1b's message.
6. `-O` and floors: **adopt with conditions**: a fixed macOS floor
   (Rust, Go); glibc lowered by an older build image (Rust, manylinux) or
   by version-targeted stubs (Zig); static only by musl.

**Prediction (falsifiable)**: if the index keeps one address per file, the
owed C2 timing on a still machine will show a cold `heroes add rebel` over
`https://` at least five times slower than the same 2,139 files fetched as
one archive over one connection. Checkable when C2's timings run, at the
latest at M-delivered-toolchain's close.

## Search: how it was done

Tools: WebFetch on named pages, WebSearch where a page's address was not
known. Languages and systems swept: Go (`cmd/go`, proxy, sumdb,
`crypto/x509`, `x509roots/fallback`, toolchains, FAQ, cgo, compile flags,
minimum requirements), Rust and Cargo (Cargo.toml, config, registry index,
publishing, `rust-version`, resolver, profiles, `cargo install`, RFC 2495,
RFC 3660, platform support, Apple targets, the 2022 glibc post), Zig
(`Fetch.zig`, `git.zig`, `Bundle.zig`, `build.zig.zon.md` at `0.15.1`,
release notes 0.11.0, 0.14.0, 0.15.1, the 2020 `zig cc` post,
cargo-zigbuild), opam (manual, install page), SwiftPM (SE-0292), Nimble
(guide, nim-lang/packages), Swift Package Index (PackageList), npm (two
2016 posts, unpublish policy), Debian (SecureApt), Node, Deno, certifi,
curl's CA extract, PEP 600, Homebrew (install script, installation, Linux,
support tiers, tap, cookbook), Scoop (two wiki pages), winget (manifest,
installer schema, install command), Nix (flake, experimental features),
Claude Code (plugin and marketplace references), Cloudflare (Pages limits,
R2 pricing, R2 limits, R2 public buckets).

Queries made with WebSearch, verbatim: `rust-lang bootstrap dist cargo
"all-static" feature curl static`; `build.zig.zon.md minimum_zig_version
"currently advisory" OR "ignored" zig doc`; `ziglang.org "build.zig.zon"
package manager url hash "zig fetch" documentation`; `zig cc "-target
x86_64-linux-gnu.2.17" glibc version`; `npm blog 2016 "changes to npm's
unpublish policy" left-pad`; `ziglang release notes std.crypto.tls "TLS
1.2" client support added`.

**Looked for and not found, and where**: rust-lang's dist using Cargo's
`all-static` (searched as above; the Debian patch page 404'd); whether
`cmd/go` imports `x509roots/fallback` (not looked for in the source); when
Zig's TLS client gained TLS 1.2 (0.11.0 notes say TLS 1.3; 0.14.0 notes'
visible part names a PR with no text; commits only in mirrors); opam's
requirement of `curl` or `wget` (manual and install page); where Deno's
`mozilla` store lives (env-variables page); crates.io's own policy text
(crates.io/policies rendered empty; rust-lang.org/policies/crates-io 404);
whether crates.io implemented RFC 3660 (not looked for); Zig's current
`build.zig.zon.md` (GitHub master 404, Codeberg bot check); whether Scoop
builds from source (two wiki pages); a sentence stating Rust's default
deployment target value (Apple-target page). Each stays a question, not a
finding.
