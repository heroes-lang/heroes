# Panel 274, historian's report (advisory, no veto)

Opened on the session's day, 2026-12-21. **The clock**: this seat has no shell (its tools are Read,
Write, WebSearch and WebFetch, `.claude/agents/historian.md`), so no `date` was run and **no hour is
written anywhere below** (CLAUDE.md § RUN IT, *a time not so read is not written*). Every page below was
read on 2026-12-21 through WebFetch, its address beside it; a line read only in a search result's
snippet says so and is marked `unverified`. Two PDFs that WebFetch could not parse (NIST SP 800-208 and
FIPS 205) were saved by the fetch tool itself and their pages read as images with the Read tool, so
those quotes are the documents' own printed words.

**What `verified` means here**: the page was fetched on 2026-12-21 and the quoted words are the page's
as the fetch returned them. **A caution on the instrument, said once** (as panel 270's historian said
it): WebFetch hands the page to a small model that answers a prompt, so a quote is what that model
returned as the page's words; where it paraphrased, the line says so. A claim the page does not state
is `unverified`, never inferred. *Heroes of code* was not used as evidence for anything below.

Each table line says what the page states, nothing of what Heroes would do about it
(`.claude/rules/records.md` § And the record says whose idea it was). Readings for Heroes are kept to
§ The seat's output and § Custody, and are marked as readings.

Written section by section; a stop leaves what is above it.

## Q2 and Q3: the log, and what a client checks and keeps

**The finding that matters most to this sitting, first.** Go's checksum database has, since a change
closed on 2026-12-04, required **two signatures on every signed tree head, an Ed25519 one and an
ML-DSA-44 one, both verified**, with the `go` command carrying both public keys. That is 3237's *both
required* shape (two signatures over the same head, each required), in a living package client,
seventeen days before this sitting; Go pairs a classical with a post-quantum signature, where 3237 pairs
two post-quantum families. The rows marked G below carry it.

| # | precedent | what the page states | address | read on | status |
|---|---|---|---|---|---|
| G1 | Go: two keys, both required | `knownGOSUMDB` maps `sum.golang.org` to two verifier keys; comments: *"ML-DSA-44 key, required alongside Ed25519 for post-quantum security."*, *"In use since Go 1.28, and backported to Go 1.27.5 and Go 1.26.12."*, *"Ed25519 key, in use since Go 1.13."*, and *"We only accept SumDB records that contain signatures for ALL keys."* | https://tip.golang.org/src/cmd/go/internal/modfetch/key.go?m=text | 2026-12-21 | verified (the file at tip, not at a tag) |
| G2 | Go: what an older cache does when a key is added | the same file: *"a user might update their Go toolchain to a newer version which includes a new key, but has stale /lookup/ and /latest caches that do not yet include the signature corresponding to the new key"*; *"the oldest key must treat failure as a hard failure. However, any other key treats a missing signature as a cache miss"*; the properties sought include *"The addition of new keys does not require users to clean their mod cache"*; and *"This setup would also work reasonably well if we ever decide to start rotating our keys at some point in the future."* | same | 2026-12-21 | verified |
| G3 | Go: the FIPS exception | the same file: *"ML-DSA-44 is unavailable in FIPS 140-3 Go Cryptographic Module v1.0.x."*; the fetch reports an `init()` that removes the ML-DSA-44 key when `fips140.Version()` starts with `v1.0.` (paraphrase of code) | same | 2026-12-21 | verified as returned |
| G4 | Go: the issue and its date | golang/go#83639, *"cmd/go: support ML-DSA signatures for SumDB notes"*, opened December 3, 2026, closed December 4, 2026, milestone Go1.28; body: *"Out of an abundance of caution, we should ensure that cmd/go can support ML-DSA signature verification for SumDB notes."*, linking words.filippo.io/nsa-advisory; a commit title *"cmd/go: require ML-DSA signature alongside Ed25519 for sum.golang.org"*; a comment *"ML-DSA is only required when using the built-in keys for sum.golang.org"*, and private databases may *"set `GOSUMDB` to an ML-DSA-44 key if they want to"*. No comment says why ML-DSA-44 rather than 65 or 87, and none names LMS or SLH-DSA | https://github.com/golang/go/issues/83639 | 2026-12-21 | verified |
| G5 | Go: the backport | golang/go#83643, *"cmd/go: support ML-DSA signatures for SumDB notes [1.27 backport]"*, opened December 3, 2026, closed December 4, 2026 (CL 869788 on `release-branch.go1.27`), milestone Go1.27.5; listed among the Go1.27.5 cherry-picks | https://github.com/golang/go/issues/83643 ; https://github.com/golang/go/issues?q=milestone%3AGo1.27.5+label%3ACherryPickApproved | 2026-12-21 | verified |
| G6 | Go: the release | *"go1.27.5 (released 2026-12-08)"* and *"go1.26.12 (released 2026-12-08)"*, each naming *"bug fixes to ... the `go` command"*; the page names no sumdb change | https://go.dev/doc/devel/release | 2026-12-21 | verified |
| G6b | Go 1.28's draft notes | *"the Go command now requires an ML-DSA-44 signature in addition to the existing Ed25519 signature"* from `sum.golang.org`; *"Setting `GOSUMDB` to explicitly use only the Ed25519 key"* restores the old behaviour (the fetch's paraphrase around the quoted phrase); *"Go 1.28 is not yet released. These are work-in-progress release notes."*, expected *"in February 2027"* | https://tip.golang.org/doc/go1.28 | 2026-12-21 | verified (a draft) |
| G7 | Go: the live head carries two signatures | the fetch of the live head reported two signature lines, both named `sum.golang.org`, one of roughly 90 to 100 characters and one of roughly 3,000; tree size 74371332 at the moment of the fetch. That the two are the Ed25519 and the ML-DSA-44 signature is an inference from their sizes, unverified | https://sum.golang.org/latest | 2026-12-21 | verified as returned (sizes are the fetch's estimate) |
| G8 | Go: another database and its key, named in the environment | *"The `GOSUMDB` environment variable sets the name, URL, and public key of the checksum database."*; forms `GOSUMDB="sum.golang.org+<publickey>"` and `GOSUMDB="sum.golang.org+<publickey> https://sum.golang.org"`; *"The `go` command knows the public key of `sum.golang.org` ... use of any other database requires giving the public key explicitly."*; `off` means *"all unrecognized modules are accepted"*; `GONOSUMDB` *"defaults to `GOPRIVATE`"* | https://go.dev/ref/mod (characters 100,000 on) | 2026-12-21 | verified |
| G9 | Go: the verifier key's form | *"a plain text string of the form "<name>+<hash>+<keydata>""*; *"A given server may have multiple public keys, each identified by a 32-bit hash of the public key."*; this page (x/mod's documentation as served) still says *"There is only one key type, Ed25519 with algorithm identifier 1."*, so it lags G1 | https://pkg.go.dev/golang.org/x/mod/sumdb/note | 2026-12-21 | verified (the page lags G1) |
| G10 | Go: what the client keeps and checks | *"The `go` command performs "inclusion" proofs ... and "consistency" proofs ... before adding new `go.sum` lines"*; *"authenticating the signed tree hash against the client's timeline of signed tree hashes"*; *"Signed tree hashes and new tiles served by the checksum database are stored in the module cache"* | https://go.dev/ref/mod | 2026-12-21 | verified |
| G11 | Go: where the latest head lives, and the design's date | design 25530 by Russ Cox and Filippo Valsorda, *"Last updated: April 24, 2019."*; *"The `go` command will cache the latest signed tree size and tree hash in `$GOPATH/pkg/sumdb/<sumdb-name>/latest`."*; on an inconsistent pair it will *"complain loudly on standard error and fail the build"*; `go clean -modcache` does not clear the latest tree hash (paraphrase); gossip is a future option, *"add gossip, so that different users can check whether they are seeing different logs"*; key rotation not discussed | https://go.googlesource.com/proposal/+/master/design/25530-sumdb.md | 2026-12-21 | verified |
| G12 | Go: the key ever rotated? | the search for a replacement of the `033de0ae` key returned only `key.go`; G1 says the Ed25519 key has been *"in use since Go 1.13"*, and G2 says rotation is something *"we ever decide to start"* | search below; G1's address | 2026-12-21 | verified (that no rotation is stated); that none ever happened is unverified |
| G13 | Go: tiles | *"Each Tile can be encoded as a "tile coordinate path" of the form tile/H/L/NNN[.p/W]."*, height *"1 ≤ H ≤ 30"*; the package *"follows the design of Certificate Transparency"* (RFC 6962); a consistency proof is *"a verifiable proof that a particular log tree contains as a prefix all records present in an earlier tree"*. The height sum.golang.org uses is not stated on the pages read | https://pkg.go.dev/golang.org/x/mod/sumdb/tlog | 2026-12-21 | verified; Go's own height unverified |
| G14 | Russ Cox's tiles article | *"Transparent Logs for Skeptical Clients"*, March 1, 2019: *"the stored form of the log is append-only, so cached data never goes stale"*; *"If there are caches in front of the server, each differently-sized partial tile must be given a different name."*; *"the client caches the most recently observed log size N and top-level hash T"*; *"If a devious server can distinguish individual clients, it can still serve different logs to different clients."*, answered by comparing clients and by signing `Latest()` (paraphrase of the last clause) | https://research.swtch.com/tlog | 2026-12-21 | verified |
| C1 | C2SP `tlog-tiles` | *"a tile represents the entire subtree of height 8 with its hashes as the leaves"*; *"Full tiles MUST be exactly 256 hashes wide, or 8,192 bytes."*; paths `<prefix>/checkpoint`, `<prefix>/tile/<L>/<N>[.p/<W>]`, `<prefix>/tile/entries/<N>[.p/<W>]`; tiles: *"This endpoint is immutable, so its caching headers SHOULD be long-lived."*; checkpoint: *"This endpoint is mutable, so its headers SHOULD prevent caching beyond a few seconds."*; *"a finite set of static resources which can be fetched with HTTP GET requests"*; *"MUST NOT serve redirect responses"*; *"When fetching a subsequent checkpoint, the client MUST verify its consistency with the current checkpoint."* No version or status line; no object storage named | https://c2sp.org/tlog-tiles | 2026-12-21 | verified |
| C2 | C2SP `signed-note` | *"A note is text signed by one or more keys."*; type `0x01` Ed25519; `0x04` timestamped Ed25519 cosignatures; `0x05` RFC 6962 tree head signatures; `0x06` *"Timestamped ML-DSA-44 checkpoint cosignatures"*; *"MUST accept at least up to 16 signatures"*; *"Verifiers MUST ignore signatures from unknown keys"*; *"If a signature from a known key fails to verify, clients SHOULD reject the whole note."*; *"If no signature from a known key verifies successfully, clients MUST reject the note."*; *"post-quantum signatures can be up to nearly 5kB in size"*. The page sets no rule that ALL known keys must sign: that rule is Go's own (G1) | https://c2sp.org/signed-note | 2026-12-21 | verified |
| C3 | C2SP `tlog-checkpoint` | *"A checkpoint is a signed note where the body is precisely formatted for use in transparency log applications."*; origin, tree size in ASCII decimal, base64 root hash, optional extension lines, *"NOT RECOMMENDED"*; *"A log or cosigner MUST NOT sign any checkpoint which is inconsistent with any checkpoint it previously signed."*; it does not say where a client stores its latest checkpoint | https://c2sp.org/tlog-checkpoint | 2026-12-21 | verified |
| C4 | C2SP `tlog-witness` | *"A witness is an entity exposing an HTTP service identified by a name and a public key."*; *"Witnesses verify that the checkpoint is consistent with their previously recorded state of the log"*; the witness *"SHOULD use ML-DSA-44"*; a client *"MAY concatenate it to the checkpoint, and use a [note] verification function configured with the witness keys it trusts"*; *"it must not be possible to partition clients from monitors, either by splitting the tree or by serving a stale view to monitors"*. No k-of-n threshold, no status stated | https://c2sp.org/tlog-witness | 2026-12-21 | verified |
| C5 | C2SP Static CT API | a *"read-path HTTP static asset hierarchy"* served *"as static assets which can be fetched with HTTP GET requests"*; the same immutable and mutable caching rules as C1; *"formerly known as the Sunlight API"*. No checkpoint rate, no object storage named | https://c2sp.org/static-ct-api | 2026-12-21 | verified |
| C6 | Sunlight | *"a Certificate Transparency log implementation and monitoring API designed for scalability, ease of operation, and reduced cost"*, *"designed by Filippo Valsorda for the needs of the WebPKI community"*; the Static CT API *"is allowed by the CT log policies of the major browsers"*; *"the object storage backends used by some Static CT log read paths are nearly rate-limit free!"* | https://sunlight.dev/ | 2026-12-21 | verified |
| Z1 | Cloudflare Azul: a static log on R2 with compute beside it | April 11, 2025 (page metadata), Luke Valenta: *"our static CT log implementation, Azul"*; for tiles *"The natural choice is Cloudflare R2."*; *"each CT log is controlled by a single DO"* (a Durable Object, the single writer); an alarm to *"trigger the log sequencing every second"*; *"implement the CT log in Rust"*; the latest checkpoint is held in *"strongly-consistent transactional storage"* (the fetch reads it as Durable Objects storage). The repository: *"A Static CT API log implementation for deployment on Cloudflare Workers."* | https://blog.cloudflare.com/azul-certificate-transparency-log/ ; https://github.com/cloudflare/azul | 2026-12-21 | verified (that it signs a checkpoint each second is not stated) |
| Z2 | R2: one key, one write a second | *"Maximum concurrent writes to the same object name (key)"*: *"1 per second"*; *"Concurrent writes to the same object name (key) at a higher rate return HTTP 429 (rate limited) responses."* (panel 270's historian read the same on 2026-12-09) | https://developers.cloudflare.com/r2/platform/limits/ | 2026-12-21 | verified |
| Z3 | R2: an overwritten object behind a cached domain | *"Strongly consistent: readers will immediately see the latest object globally"*; but *"the consistency model is necessarily relaxed when accessing content via a domain with caching enabled"*: *"the old (previous) object will continue to be served to clients until the cache TTL expires"*; the cache does not affect *"Worker API bindings or the S3 API"* | https://developers.cloudflare.com/r2/reference/consistency/ | 2026-12-21 | verified |
| T1 | RFC 6962 | *"June 2013"*, *"Category: Experimental"*; *"The hashing algorithm for the Merkle Tree Hash is SHA-256."*; tree heads signed by *"elliptic curve signatures using the NIST P-256 curve"* or RSA of *"at least 2048 bits"*; *"Violation of the append-only property is detected by global gossiping"*; *"The exact mechanism for gossip will be described in a separate document"* | https://www.rfc-editor.org/rfc/rfc6962.html | 2026-12-21 | verified |
| T2 | RFC 9162 | *"December 2021"*, *"an Experimental Protocol"*, *"This document obsoletes RFC 6962."*; leaf `HASH(0x00 || d[0])`, node `HASH(0x01 || ...)`, *"this domain separation is required to give second preimage resistance"*; the hash is a log parameter from a registry whose initial content is SHA-256 alone (`0x00`); a client *"SHOULD also verify consistency between the provided STH and an STH it knows about"*; split views *"can be detected by multiple clients comparing their instances of the STHs"*, gossip being *"an active area of research and not defined here"* | https://www.rfc-editor.org/rfc/rfc9162.html (both halves) | 2026-12-21 | verified |
| S1 | Sigsum | *"Sigsum Log Server Protocol"*, *"Stable version v1"*; *"A tree leaf contains a (SHA256) checksum, a signature, and a key hash."*; *"A log signs the serialized tree head directly using Ed25519."*; no cryptographic agility (paraphrase); *"The log should wait to update the published tree head until it collected a satisfactory number of cosignatures."*; the verifier *"verifies, offline, that the proof is valid and complies with the verifier's policy"*, the policy defining *"known logs and which witnesses to be depended on for security"*, *"offline"* meaning *"not making any additional outbound connections, neither while verifying nor later"*. Whether the verifier keeps state is not stated | https://git.glasklar.is/sigsum/project/documentation/-/raw/main/log.md ; https://www.sigsum.org/ | 2026-12-21 | verified |
| R1 | Sigstore Rekor v2 | October 10, 2025: *"a tile-backed transparency log implementation"*; tile reads *"fully cacheable and can be served by a CDN"*; *"Log shard URLs will be distributed via Sigstore's TUF repository."*; *"The log will return inclusion proofs on upload and these should be persisted alongside artifacts and their signatures."*; witnessing to *"provide stronger security guarantees that the log remains append-only"*; cost: *"a reduction in storage costs from the tile-based backend"* | https://blog.sigstore.dev/rekor-v2-ga/ | 2026-12-21 | verified |
| R2 | Rekor v2 not the default | June 28, 2026: *"the sigstore.dev public good instance will continue using Rekor v1 as the default log for the foreseeable future"*; v2 *"introduces breaking changes in client behavior"*, and the move to post-quantum cryptography will bring more (paraphrase); staying on v1 to *"minimize disruption until absolutely necessary"* | https://blog.sigstore.dev/rekor-evolution/ | 2026-12-21 | verified |

**What the Q3 rows say about the kept head, read together** (the pages' words, no reading for Heroes):
Go keeps the latest head in a file under `$GOPATH`, which `go clean -modcache` does not clear, and fails
the build on an inconsistent one (G10, G11); Russ Cox's design keeps *"the most recently observed log
size N and top-level hash T"* (G14); `tlog-tiles` asks a consistency check against *"the current
checkpoint"* without saying where it is kept (C1); Sigsum's verifier works *"offline"* on a proof
carrying witness cosignatures, and its page names no kept state (S1); Rekor v2 leaves the append-only
guarantee to witnessing and monitors (R1); RFC 6962 and 9162 leave split views to gossip, *"not defined
here"* (T1, T2). On the mutable head (the critic's F21): C1 and C5 say the checkpoint's headers
*"SHOULD prevent caching beyond a few seconds"*, and R2's own page says an overwritten object behind a
cached domain is served old *"until the cache TTL expires"* (Z3).

## Q1: publishing, and who signs at the index and who at the author

| # | precedent | what the page states | address | read on | status |
|---|---|---|---|---|---|
| P1 | PyPI, PEP 458 (the index signs, TUF) | *"Status: Accepted"*, *"Created: 27-Sep-2013"*; *"PyPI will automatically generate signed repository metadata for these packages."*; roles root, timestamp, snapshot, targets, delegating to bins; *"the _bin-n_ roles sign for all PyPI projects with online keys"*; root keys held by holders the PSF board names, *"(t, n) keys ... t > 1"*; root, targets and bins *"SHOULD each expire in one year"*, timestamp, snapshot and bin-n *"in one day"*; *"The latest good copy of _root_ metadata and a TUF client library MUST be included in any new version of pip shipped with CPython."* The page does not say PyPI has deployed it | https://peps.python.org/pep-0458/ | 2026-12-21 | verified; deployment **unverified** (the search found a 2020 signing ceremony and an RSTUF status thread, no production announcement) |
| P2 | PyPI, PEP 740 (the author attests, the index verifies at upload) | *"Final"*, created *"08-Jan-2024"*, resolved *"17-Jul-2024"*; *"Each attestation object MUST be verifiable by the index."*; *"If the index fails to verify any attestation in attestations, it MUST reject the upload."*; identity *"such as Trusted Publishing"* | https://peps.python.org/pep-0740/ | 2026-12-21 | verified |
| P3 | PyPI removes author PGP signatures | Donald Stufft: *"about 50k signatures had been uploaded to PyPI by 1069 unique keys"*; *"about 30% of them were not discoverable on major public keyservers"*; *"only 36% of them were capable of being meaningfully verified"*; *"the continued support of uploading PGP signatures to PyPI is no longer defensible."* No publication date in the text; the image is named `2023-05-23-removing-pgp.png`, and PEP 740 says uploads were disabled *"since"* May 2023. **The removal concerns signatures authors uploaded**, not index metadata (PEP 458 stands *"Accepted"*, P1) | https://blog.pypi.org/posts/2023-05-23-removing-pgp/ | 2026-12-21 | verified (the date from the URL and PEP 740, not the text) |
| P4 | npm, registry signatures (the index signs) | the registry signs *"the package name, version and tarball sha integrity"*; keys at *"`registry-host.tld/-/npm/v1/keys`"*; `expires` is *"null or a simplified extended"* ISO 8601 timestamp; *"PGP-based registry signatures were deprecated on April 25th 2023"* | https://docs.npmjs.com/about-registry-signatures | 2026-12-21 | verified |
| P5 | npm, a rotation by expiry, as served | the endpoint lists two `ecdsa-sha2-nistp256` keys: `SHA256:jl3bwswu80Pj...` with `"expires":"2025-01-29T00:00:00.000Z"` and `SHA256:DhQ8wR5APBvF...` with `"expires":null` | https://registry.npmjs.org/-/npm/v1/keys | 2026-12-21 | verified (the endpoint); when the second key began signing is unverified |
| P6 | crates.io, index signing | RFC PR #3724, *"Implement The Update Framework (TUF) for Project Signing"*, opened October 31, 2024, **open**: *"We propose the creation of two distinct TUF repositories for signing of Rust Project content and crates, respectively."*; a comment that crates.io updates roughly three times a minute (paraphrase); a concern that TAP-16 Merkle proofs would need regeneration on every publish (paraphrase); the last visible question asks how root keys rotate | https://github.com/rust-lang/rfcs/pull/3724 | 2026-12-21 | verified |
| P7 | Rust's 2026 goal | *"Implement Verifiable Mirroring Prototype"*: *"implement a first trial pass of RFC #3724, with modifications"*; *"experiment with using classic TUF and the Merkle proofs for the index files instead of direct artifacts"*; of Rust artifacts: *"users must trust the HTTPS endpoint of the infra providers implicitly"* | https://goals.rust-lang.org/2026/mirroring.html | 2026-12-21 | verified |
| P8 | Maven Central (the author signs, required) | *"All files deployed need to be signed with GPG/PGP and a `.asc` file containing the signature must be included for each file."*; *"`.md5` and `.sha1` are required,"* *"`.sha256` and `.sha512` are supported but not mandatory."* | https://central.sonatype.org/publish/requirements/ | 2026-12-21 | verified |
| P9 | RubyGems (the author may sign) | *"RubyGems can cryptographically sign gems."*; *"In practice signing is rarely used because there is no established chain of trust for signing certificates"*; *"each certificate must be trusted manually"*; Bundler *"records a `CHECKSUMS` section in newly generated lockfiles"* | https://guides.rubygems.org/security/ | 2026-12-21 | verified |
| P10 | Homebrew (the CI attests, the API is signed) | *"Homebrew CI emits an attestation with `actions/attest` for every bottle it publishes"*; verification only *"when `HOMEBREW_VERIFY_ATTESTATIONS` is set"*, *"We hope to make attestation verification the default in future."*; a formula *"pins each download to an explicit `sha256` checksum"*; `formula.jws.json` and `cask.jws.json` are *"JWS-signed and verified by Homebrew before use"* | https://docs.brew.sh/Homebrew-Security-and-Supply-Chain | 2026-12-21 | verified (no dates on the page) |
| P11 | Debian's archive (the archive signs its index of hashes) | *"InRelease files are signed in-line while Release files should have an accompanying Release.gpg file."*; *"Clients may not use the MD5Sum and SHA1 fields for security purposes, and must require a SHA256 or a SHA512 field."*; *"The Valid-Until field may specify at which time the Release file should be considered expired by the client."*, *"Client behaviour on expired Release files is unspecified."*; `Signed-By`: *"a client should only accept future updates to the repository that are signed with keys listed in the field"* | https://wiki.debian.org/DebianRepository/Format | 2026-12-21 | verified |

**Read together** (the pages' words): the index signs at PyPI under PEP 458 (accepted, deployment
unread), at npm (ECDSA, two keys served, one expired), at Homebrew (its JSON API, JWS), at Debian
(`InRelease`) and at Go (G1); the author signs at Maven Central (required) and RubyGems (optional,
*"rarely used"*); PyPI took author PGP signatures out after measuring that *"only 36%"* could be
verified, and moved to attestations the index verifies at upload (P2); crates.io's index-signing RFC has
stood open since 2024-10-31 (P6). That crates.io's index carries no signature today rests on a 2025
project-goal sentence seen only in a search snippet: unverified.

## Q7: keys, their rotation, another index, a root shipped in the client

| # | precedent | what the page states | address | read on | status |
|---|---|---|---|---|---|
| K1 | TUF: the client ships the root | *"Version: 1.0.37"*, *"Last modified: 8 October 2026"*; *"The client-side of the framework MUST ship with trusted root keys for each configured repository."*; *"We assume that a good, trusted copy of this file was shipped with the package manager or software updater"* | https://theupdateframework.github.io/specification/latest/ | 2026-12-21 | verified |
| K2 | TUF: root rotation by a chain | *"Version N+1 of the root metadata file MUST have been signed by:"* *"(1) a THRESHOLD of keys specified in the trusted root metadata file (version N)"* and *"(2) a THRESHOLD of keys specified in the new root metadata file being validated (version N+1)"*; intermediate roots fetched one version at a time from N+1 (paraphrase) | same | 2026-12-21 | verified |
| K3 | TUF: expiry and rollback | *"If the trusted root metadata file has expired, abort the update cycle, report the potential freeze attack."*; *"Clients MUST NOT trust an expired file."*; *"Clients MUST NOT replace a metadata file with a version number less than the one currently trusted."*; *"The client MUST write the file to non-volatile storage as FILENAME.EXT (e.g. root.json)."* | same | 2026-12-21 | verified |
| K4 | PyPI's plan: a root shipped with pip | P1: *"The latest good copy of _root_ metadata and a TUF client library MUST be included in any new version of pip shipped with CPython."*; compromised root keys: *"PyPI administrators MUST push new _root_ metadata that revokes trust in the compromised keys"*; a client *"should be able to transparently update its copy"* from version 1 to 3 through version 2 (paraphrase around the quote) | https://peps.python.org/pep-0458/ | 2026-12-21 | verified |
| K5 | Sigstore: an embedded root, and what happened to it | sigstore-go: *"DefaultRoot returns the root.json for the public good instance"*, also `StagingPQCRoot`, *"the root.json for the PQC staging instance"*; *"CachePath is the location on disk for TUF cache"* *"(default $HOME/.sigstore/tuf)"*. And sigstore/root-signing#817, opened May 3, 2023, open: *"Clients embed a version of root metadata as the initial source of trust into their client apps"*; *"They should also update that version sometimes, and it seems this is not always happening"*; *"updating the root metadata should not be done lightly or in an automated fashion as it is the _source of all trust_"* | https://pkg.go.dev/github.com/sigstore/sigstore-go/pkg/tuf ; https://github.com/sigstore/root-signing/issues/817 | 2026-12-21 | verified |
| K6 | Chrome: a signed list in every release, and a freshness window | *"Chrome will enforce CT so long as the `log_list_timestamp` of the freshest version of the log list Chrome stores"* is within the past 70 days (the fetch's paraphrase of the tail); *"These updated log lists are included in all updates to Chrome's software,"* *"as well as delivered separately to Chrome clients daily."*; *"If the installed version of Chrome has not applied security updates and has been unable to obtain an updated CT log list"* *"from the Component Updater for 70 days or more, then CT enforcement will be disabled."* | https://raw.githubusercontent.com/chromium/ct-policy/main/ct_policy.md | 2026-12-21 | verified (the list holds logs, not a log's checkpoint) |
| K7 | Go: another database's key, in the environment | G8: `GOSUMDB="<name>+<publickey> <url>"`; *"use of any other database requires giving the public key explicitly"* | https://go.dev/ref/mod | 2026-12-21 | verified |
| K8 | Nix: a trusted key named in the environment | `NIX_CONFIG`: *"its contents are treated as the contents of a configuration file."*; `trusted-public-keys` default *"cache.nixos.org-1:6NCHdD59X431o0gWypbMrAURkbJ16ZPMQFGspcDShjY="*, *"A whitespace-separated list of public keys."*; `require-sigs`: *"any non-content-addressed path added or copied to the Nix store"* *"must have a signature by a trusted key."* | https://nix.dev/manual/nix/stable/command-ref/conf-file | 2026-12-21 | verified |
| K9 | Go: adding a key without breaking old caches | G2 (the transition design for a key added to the `go` command's set, newest first, a missing newer signature in an old cache read as a cache miss) | G1's address | 2026-12-21 | verified |
| K10 | Debian: one archive key per release | *"The current procedure is that there is one ftp-master key per release."*; the *"former procedure introduced a new key once per year"*; stable is *"signed by both the ftp-master automatic archive signing key in use at the time of the release"* and the release key (paraphrase of the second half); a new key is *"put into the relevant archive packages"* and announced *"well in advance of being used"*. The page does not say the old key signs the new one | https://ftp-master.debian.org/keys.html | 2026-12-21 | verified |
| K11 | a client that ships a log's checkpoint in its binary | searched, not found (§ Search); the nearest read are K4 and K5 (a TUF root shipped), K6 (a signed list with a timestamp shipped in each release) | search below | 2026-12-21 | **not found** |

**What happened, read together** (the pages' words): TUF and PEP 458 ship a root with the client and
rotate it by a chain each old root signs (K1, K2, K4); Sigstore's clients embed one and its own tracker
says updating it *"is not always happening"* (K5); Chrome ships a signed list in every release and
**disables enforcement**, rather than refusing, when it is 70 days stale (K6); Go carries its keys in
the `go` command's source (G1), names any other database's key in `GOSUMDB` (K7), and wrote a
transition for adding a key (K9); npm rotates by serving an old key with an `expires` beside a new one
(P5); Debian keys each release (K10).

## Q4 and Q5: two hashes, and what checks them

| # | precedent | what the page states | address | read on | status |
|---|---|---|---|---|---|
| H1 | Gentoo GLEP 74 | *"Final"*, created 2017-10-21; BLAKE2B and SHA512 *"Recommended"*, MD5 and SHA1 *"Deprecated"*; *"an implementation may choose to verify an arbitrary subset of them"*; *"should any tested hash yield a mismatch, the verification must fail."*; *"at least one algorithm specified for a particular entry must be supported for the verification to succeed."*; the subset rule is *"to avoid the overhead of computing multiple hashes on non-performant systems"* and *"to handle transition to new hashes gracefully"*. The page gives no algorithm-failure reason for carrying several | https://www.gentoo.org/glep/glep-0074.html | 2026-12-21 | verified |
| H2 | Subresource Integrity | *"W3C Working Draft, 20 March 2026"*; *"the user agent will choose the strongest hash function in the list"*; two digests of one algorithm *"would allow the user agent to accept two different content payloads"*; rationale *"in order to provide agility in the face of future cryptographic discoveries"*, *"To allow authors to switch to stronger hash functions without being held back by older user agents"* | https://www.w3.org/TR/SRI/ | 2026-12-21 | verified |
| H3 | apt: every hash it knows | `HashStringList::operator==`: *"Two lists are similar if at least one hashtype is in both lists and the hashsum matches."*; *"All hashes are checked by default, if one doesn't match false is returned regardless of how many matched before."*; *"If a hash is forced, only this hash is compared, all others are ignored."*; `VerifyFile`: *"verify file against all hashes in the list"* | https://salsa.debian.org/apt-team/apt/-/raw/main/apt-pkg/contrib/hashes.h | 2026-12-21 | verified (the header at `main`) |
| H4 | apt: since when | a 2015 commit by David Kalnischkies changing `VerifyFile` from the best hash alone to all hashes: seen in a search snippet; the commit page answered 503 and the sources.debian.org header 404 | search below | 2026-12-21 | **unverified** |
| H5 | Debian's repository format | P11: clients *"must require a SHA256 or a SHA512 field"*; MD5 and SHA1 not for security | https://wiki.debian.org/DebianRepository/Format | 2026-12-21 | verified |
| H6 | the combiner literature: concatenation | Boneh and Boyen, *"In proceedings of Crypto '06, LNCS 4117, pp. 570-583, 2006"*: *"We wish to construct a new hash function H that is collision resistant if at least one of H1 or H2 is collision resistant."*; *"Concatenating the output of H1 and H2 clearly works, but at the cost of doubling the hash output size."*; any secure construction evaluating each function once *"cannot output fewer bits than simply concatenating"* the two | https://crypto.stanford.edu/~dabo/abstracts/hashing.html | 2026-12-21 | verified |
| H7 | the combiner literature: what concatenation does not buy | Antoine Joux, CRYPTO 2004, *"Multicollisions in Iterated Hash Functions. Application to Cascaded Constructions"*: finding many-way collisions *"is not much harder than finding ordinary collisions"*; concatenating the outputs of several iterated hash functions to build a larger one *"does not yield a secure construction"* (the abstract as an index page returns it; Springer's own page redirected to a login) | https://www.springerprofessional.de/en/multicollisions-in-iterated-hash-functions-application-to-cascad/14201652 | 2026-12-21 | verified (abstract, secondary host) |
| H8 | Pietrzak, EUROCRYPT 2007 | that no black-box robust combiner much shorter than concatenation exists: seen in a search snippet only | search below | 2026-12-21 | **unverified** |
| H9 | SHA-3 as a different design | NIST: SHA-1 attacks led NIST to *"develop a new cryptographic hash algorithm for standardization through a public competition"*; announced *"November 2, 2007"*; *"KECCAK as the winning algorithm"* on October 2, 2012 (paraphrase of the date); FIPS 202 titled *"SHA-3 Standard: Permutation-Based Hash and Extendable-Output Functions"*. The page names no sponge and no reason of diversity from SHA-2 | https://csrc.nist.gov/projects/hash-functions/sha-3-project | 2026-12-21 | verified (what 3237's *"opposite ways"* rests on is not on this page) |
| H10 | single-hash systems | Sigsum: SHA-256, no agility (S1); RFC 9162's registry: SHA-256 alone (T2); Homebrew: `sha256` (P10); Maven Central: `.md5` and `.sha1` required (P8) | as cited | 2026-12-21 | verified |

**Verifying 064's survey sentence** (`docs/measurements/064-*.md` line 44, as the brief quotes it):
*"SRI and npm check the strongest algorithm and any of its digests"*: SRI verified (H2), npm's client
rule not read; *"pip any"*: not read; *"Portage all it supports (GLEP 74 any subset)"*: GLEP 74 says *"an
arbitrary subset"*, every tested one must match (H1), and Portage's own rule was not read; *"apt all
that both sides know"*: verified (H3, *"All hashes are checked by default"*); *"Nix, Cargo and Go hold
one"*: Go and Cargo hold one by panel 270's pages (read 2026-12-09, not re-read today), Nix not read.
*"None of them makes a second hash mandatory for 5c's reason"*: in the pages read, apt checks every hash
both sides carry and GLEP 74 fails on any tested mismatch, and neither page gives a collision in one
algorithm as its reason (H1 gives overhead and transition; H3 gives no reason). The literature's answer
to 5c's question, a sum that stays collision resistant if either hash is, is concatenation, and no
shorter construction of that kind exists (H6); Joux's result is that concatenating iterated hashes
buys little beyond the stronger of the two (H7).

## Q6 and Q9: the algorithms, the profile, and their custody

| # | precedent | what the page states | address | read on | status |
|---|---|---|---|---|---|
| A1 | NIST SP 800-208: a hardware module, required | §1: *"This recommendation requires that key and signature generation be performed in hardware cryptographic modules that do not allow secret keying material to be exported, even in encrypted form."*; §1.1: *"Stateful HBS schemes are not suitable for general use because they require careful state management that is often difficult to assure"*; an application that fits: *"the authentication of firmware updates for constrained devices"*. Published *"October 2020"* | https://nvlpubs.nist.gov/nistpubs/SpecialPublications/NIST.SP.800-208.pdf (PDF pages 10 to 11, read as images); https://csrc.nist.gov/pubs/sp/800/208/final | 2026-12-21 | verified |
| A2 | SP 800-208 §8.1: the counter | *"Implementations of the key generation and signature algorithms in this document shall only be validated for use within hardware cryptographic modules."*; *"FIPS 140-2 or FIPS 140-3 Level 3 or higher physical security"*; *"The cryptographic module shall not allow for the export of private keying material."*; the module *"shall increment the leaf index of the private key ... and shall store the incremented leaf index value in nonvolatile storage before exporting a signature value or accepting another request to sign a message."* | same PDF, page 28 of the document | 2026-12-21 | verified |
| A3 | SP 800-208 §9.1: a file is not enough | *"With many operating systems, simply writing the update to a file is not sufficient because the write operation will be cached with the actual write to non-volatile memory occurring later."*; *"Some hardware cryptographic modules implement monotonic counters"* | same PDF, page 30 | 2026-12-21 | verified |
| A4 | SP 800-208 §7: HSS across modules, all bottom keys up front | *"simply copying the private key would create a risk of OTS key reuse"*; one option: *"create multiple stateful HBS keys on different cryptographic modules and then configure clients to accept signatures created using any of these keys"*; another: HSS or XMSS^MT *"with two levels of trees where the trees are instantiated on different cryptographic modules"*; *"the cryptographic module that holds the top-level tree is a potential single point of failure"*; *"all of the bottom-level keys should be generated up front as part of the initial key generation ceremony."* | same PDF, page 22 | 2026-12-21 | verified |
| A5 | the TBD identifiers, assigned | IANA, *"Last updated: 2025-10-14"*: `LMS_SHA256_M24_H5` to `H25` are `0x0000000A` to `0x0000000E`, `LMOTS_SHA256_N24_W1, W2, W4, W8` are `0x00000005` to `0x00000008`, each referenced to RFC 9858. RFC 9858, *"Additional Parameter Sets for HSS/LMS Hash-Based Signatures"*, *"October 2025"*, Informational, IRTF, S. Fluhrer (Cisco) and Q. Dang (NIST): *"These assignments are included in [NIST_SP_800-208], but the IANA registrations only reference this document."* | https://www.iana.org/assignments/leighton-micali-signatures/leighton-micali-signatures.xhtml ; https://www.rfc-editor.org/rfc/rfc9858.html | 2026-12-21 | verified (RFC 9858's sentence reads as if SP 800-208 already holds the values; 064 read them as *"TBD"* there, and this seat did not open SP 800-208's tables) |
| A6 | FIPS 204 | *"August 13, 2024"*, *"FIPS 204 (Final)"*; *"This standard specifies ML-DSA, a set of algorithms that can be used to generate and verify digital signatures."*; *"ML-DSA is believed to be secure, even against adversaries in possession of a large-scale quantum computer."* | https://csrc.nist.gov/pubs/fips/204/final | 2026-12-21 | verified (ML-DSA-87's sizes not read) |
| A7 | FIPS 205, SLH-DSA | *"August 13, 2024"*, *"FIPS 205 (Final)"*; *"This standard specifies the stateless hash-based digital signature algorithm (SLH-DSA)."*, *"based on SPHINCS+"*. Table 2: SLH-DSA-SHA2-192s pk 48 bytes, sig 16 224 bytes, category 3; 192f sig 35 664; 256s pk 64, sig 29 792, category 5; 256f sig 49 856; 128s sig 7 856. Key pairs of these sets *"may be used to sign up to 2^64 messages"*. Verify cost is not in the table read | https://csrc.nist.gov/pubs/fips/205/final ; https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.205.pdf (page 43, read as an image) | 2026-12-21 | verified |
| A8 | CNSA 2.0 as an NSA author restates it | draft-jenkins-cnsa2-pkix-profile-08, *"Published 2 December 2026"*, Michael J. Jenkins, NSA Center for Cybersecurity Standards, independent submission, Informational, *"not endorsed by the IETF"*: *"NSA has selected two: ML-DSA-87 [FIPS204] for signing and ML-KEM-1024 [FIPS203] for key establishment."*; *"With SHA-384 (preferred, or alternatively SHA-512), AES-256, and LMS/XMSS, these comprise the CNSA Suite 2.0."*; *"Any other hashing outside of ML-DSA or ML-KEM MUST use either SHA-384 or SHA-512; SHA-384 SHOULD be used."*; *"HashML-DSA is not permitted."* It names no SHA-3, no SLH-DSA, no HSS | https://datatracker.ietf.org/doc/html/draft-jenkins-cnsa2-pkix-profile | 2026-12-21 | verified (a draft, and a certificate profile, not the suite's advisory) |
| A9 | CNSA 2.0's own text on SHA3-384, HSS, SLH-DSA | *"SHA3-384 or SHA3-512 allowed for internal hardware functionality only (e.g., boot-up integrity checks)"* and *"The multi-tree algorithms HSS and XMSSMT are not allowed"*: both seen only in search snippets attributed to NSA's 2022 FAQ and to Wikipedia; NSA's hosts (media.defense.gov, nsa.gov) answered 403 to every fetch and the Internet Archive is refused by the fetch tool. Wikipedia's page, fetched, names neither the SHA-3 restriction nor HSS, and gives the May 2025 advisory's address, `https://media.defense.gov/2025/May/30/2003728741/-1/-1/0/CSA_CNSA_2.0_ALGORITHMS.PDF`, unread | https://en.wikipedia.org/wiki/Commercial_National_Security_Algorithm_Suite (fetched); NSA addresses unread | 2026-12-21 | **unverified** (both quotes); SLH-DSA: neither admitted nor refused on any page read |
| A10 | PP-26-4956 | Filippo Valsorda, *"What to Make of the NSA Advisory"*, 2 Dec 2026, on an NSA advisory whose PDF is `CSA_Immediate_Actions_Push_Toward_PQC.PDF`, dated 1 Dec 2026 by its URL: *"Their CNSA 2.0 guidelines allow only ML-KEM and ML-DSA as general-purpose algorithms."*, *"CNSA 2.0 specifically requires the largest parameters, ML-DSA-87 and ML-KEM-1024."*; no profile number, no LMS, SHA-3 or SLH-DSA named. The Quantum Insider, December 2, 2026, quotes the title *"Immediate Actions to Push Toward Post-Quantum"* and *"Prioritize quantum-resistant firmware signatures and hardware roots of trust"*, no identifier. The identifier PP-26-4956 appears only in a vendor blog's search snippet | https://words.filippo.io/nsa-advisory/ ; https://thequantuminsider.com/2026/12/02/nsa-faster-post-quantum-cryptography-migration/ | 2026-12-21 | verified (the two pages); the number and the advisory's own text **unverified** |
| A11 | dual signatures, both required: a standard | RFC 10073, *"Composite Module-Lattice-Based Digital Signature Algorithm (ML-DSA) for Use in X.509 Public Key Infrastructure"*, *"November 2026"*, Standards Track: *"a PQ/T hybrid scheme"* combining ML-DSA *"with traditional algorithms"*; *"where the operator wants extra protection against breaks or catastrophic bugs in ML-DSA"*; *"Compliant applications MUST output "Valid signature" (true) if and only if all component signatures"* *"were successfully validated"*; ML-DSA-87 is paired with ECDSA P-384, brainpoolP384r1, P-521, Ed448 and RSA-PSS 3072 and 4096, pre-hashed with SHA-512 (or SHAKE256 for Ed448) | https://www.rfc-editor.org/rfc/rfc10073.html ; https://datatracker.ietf.org/doc/draft-ietf-lamps-pq-composite-sigs/ | 2026-12-21 | verified |
| A12 | dual signatures in firmware: Caliptra | the 2.1 ROM spec: *"Manufacturer ECC P-384 signature of the Firmware Manifest header hashed using SHA2-384."*; *"Vendor MLDSA-87 signature of the Firmware Manifest header hashed using SHA2-512"*, or an LMS signature over the header with SHA2-384 (paraphrase); `FUSE_PQC_KEY_TYPE`, *"One-hot encoded selection of PQC key type for firmware validation"*; manifest types *"0x1 – ECC & MLDSA Keys"* and *"0x3 – ECC & LMS Keys"*; revocation fuses: *"If bit-n is set, the nth key is disabled."*, *"The last key index is never revoked, regardless of the fuse value."* The page does not say *verify both* in those words; for debug images *"the manufacturer ECC and selected PQC header signatures have been verified"* | https://chipsalliance.github.io/caliptra-web/docs/2.1/firmware/rom_spec.html (the first 100,000 characters) | 2026-12-21 | verified (ECC with ONE selected post-quantum scheme, never LMS and ML-DSA together) |
| A13 | a rented key service: AWS KMS | *"AWS KMS creates and protects all ML-DSA keys and signature operations in FIPS 140-3 Security Level 3 validated hardware security modules."*; key specs `ML_DSA_44`, `ML_DSA_65`, `ML_DSA_87`; *"asymmetric key signatures for messages up to 4 KB using the `RAW` message type"*, larger through `EXTERNAL_MU`. The page lists ML-DSA and ML-KEM as its post-quantum keys; no LMS, XMSS or SLH-DSA. Launch June 13, 2025 and any price: search snippet only | https://docs.aws.amazon.com/kms/latest/developerguide/mldsa.html | 2026-12-21 | verified (the page); date and price **unverified** |
| A14 | a rented key service: Google Cloud KMS | `PQ_SIGN_ML_DSA_44`, `_65`, `_87` (*"Pure module-lattice-based digital signature algorithm using the ML-DSA-87 parameter set (FIPS 204)"*) and `PQ_SIGN_SLH_DSA_SHA2_128S` (*"Pure stateless hash-based digital signature algorithm."*); the post-quantum table is usable at the *"`software`"* protection level, the `hsm` subsections for it being empty as the fetch read them; no LMS, HSS or XMSS | https://docs.cloud.google.com/kms/docs/algorithms | 2026-12-21 | verified as returned (HSM availability as the fetch read the page; a launch stage not stated) |
| A15 | PKCS#11 3.2 mechanisms | `CKM_ML_DSA` and SLH-DSA sections in working drafts, a Committee Specification announced: search snippets only; `CKM_HSS` not described | search below | 2026-12-21 | **unverified** |

**Read together** (the pages' words): SP 800-208 binds LMS signing to a FIPS 140 Level 3 module that
stores the counter before a signature leaves it, says a file write is *"not sufficient"*, and for HSS
asks every bottom key at the first ceremony (A1 to A4). The identifiers 064 found *"TBD"* stand in
IANA's registry under RFC 9858 since 2025 (A5). Two signatures both required is a published standard
(RFC 10073, ML-DSA with a classical algorithm), Go's checksum database (G1, Ed25519 with ML-DSA-44) and
Caliptra's firmware (ECC with one selected of ML-DSA-87 or LMS); in none of the pages read are two
post-quantum families, a lattice one and a hash-based one, both required over one message. The two
rented services read sign ML-DSA (AWS in a Level 3 HSM; Google at the software level as read) and
Google SLH-DSA-128s; neither page names LMS.

## Q8: a package built before it is published

| # | precedent | what the page states | address | read on | status |
|---|---|---|---|---|---|
| B1 | `cargo package` / `cargo publish`: the author's machine builds | step 3: *"Extract the `.crate` file and build it to verify it can build."*, *"This will rebuild your package from scratch to ensure that it can be built from a pristine state. The `--no-verify` flag can be used to skip this step."*; `--no-verify`: *"Don't verify the contents by building them."*; `--target` default *"is the host architecture"* (whether it governs step 3 is not stated); `cargo publish`: *"Upload the crate to the registry. The server will perform additional checks on the crate."* | https://doc.rust-lang.org/cargo/commands/cargo-package.html ; https://doc.rust-lang.org/cargo/commands/cargo-publish.html | 2026-12-21 | verified |
| B2 | docs.rs: builds after the publish | *"All targets other than `x86_64-unknown-linux-gnu` are cross-compiled."*; *"Maximum number of build targets"* *"10"*; *"Network access will not be enabled for any crate."*; a failed build can be retried *"from crates.io website"*. The page does not say a failed build unpublishes or blocks the crate | https://docs.rs/about/builds | 2026-12-21 | verified (that it does not gate is not stated in those words) |
| B3 | Swift Package Index: records a matrix | it *"compiles the code across a comprehensive set of Swift versions and platforms"*; *"The build system supports all Apple platforms (iOS, macOS, watchOS, tvOS ) and Linux."*; compatibility *"based on real-world results from our build system"*; unsupported shown grey, signalling *"a lack of platform or Swift version support rather than a failure per se"*. Whether results gate inclusion is not stated | https://swiftpackageindex.com/docs/builds | 2026-12-21 | verified |
| B4 | conda-forge: a review, then the CI builds | a recipe goes to staged-recipes by pull request; *"After merging the PR, our CI infrastructure will build the package and make it available in the conda-channel."* The page does not describe per-platform builds before the merge | https://conda-forge.org/docs/maintainer/adding_pkgs/ | 2026-12-21 | verified |
| B5 | Homebrew: the bot builds each pull request | BrewTestBot runs on *"macOS and Linux runners"* *"to build bottles and test the lifecycle of changes"*; *"The bot automatically builds pull requests and updates their status depending on the result of the job."* Whether a pass is required to merge is not stated | https://docs.brew.sh/BrewTestBot | 2026-12-21 | verified |
| B6 | Debian: buildds after the upload | *"A daemon performing the building on a particular platform is referred to as the 'buildd'."*; each upload that is not architecture-independent goes to every build daemon (paraphrase). Failure handling and migration not stated | https://wiki.debian.org/buildd | 2026-12-21 | verified |
| B7 | Nix's Hydra; Go, npm and PyPI building nothing | not read in this sitting | none | none | **not read** |

**Read together**: the author's machine builds before upload at Cargo, on the host target by default,
with an opt-out (B1); a service builds after the publish and records results at docs.rs and the Swift
Package Index (B2, B3); a CI builds before a merge at Homebrew, and after a reviewed merge at conda-forge
(B5, B4); Debian builds each architecture after the upload (B6).

## Custody (a reading, advisory)

The only primary text read on custody is SP 800-208 itself (A1 to A4), and it is narrower than the
brief's list: a stateful key's signing is *"only ... validated for use within hardware cryptographic
modules"* at FIPS 140 Level 3, the counter stored before the signature leaves, a file write *"not
sufficient"*. A CI runner and a signer inside the publishing service's host meet those words only if a
Level 3 module sits behind them. **The route this seat would recommend, as a reading**: SP 800-208's own
§7 shape, HSS with two levels on two modules, every bottom key made at one ceremony, because it is the
one route the standard describes for surviving a lost module; **with one caveat that may turn it**: CNSA
2.0 is reported to refuse HSS (A9), and that sentence could not be read on NSA's pages. If the
primary text confirms it, the profile-compliant routes are single-tree LMS keys on several modules
*"and then configure clients to accept signatures created using any of these keys"* (A4), or SLH-DSA,
which no CNSA 2.0 page read admits (A8, A9). **Rented services**: neither of the two read signs LMS
(A13, A14), so the rented route serves ML-DSA-87 alone today: AWS in a Level 3 HSM, a provider trusted
and a monthly price this seat did not read. **Cost to the author**: two hardware modules at Level 3 and
a ceremony with a written recovery procedure, or the rented ML-DSA half plus a module for LMS.

## The seat's output

- **verdict**: approve (advisory)

- **precedents** (each row above is marked; the ones a route rests on):
  - Q2/Q3 the log and the client: Go's checksum database, tiles, inclusion and consistency proofs, the
    last head kept in a file under `$GOPATH` (G10, G11) **verified**; C2SP `tlog-tiles`, `signed-note`,
    `tlog-checkpoint`, `tlog-witness`, Static CT, Sunlight (C1 to C6) **verified**; Azul serving tiles
    from R2 with one writer beside it (Z1) **verified**; R2's per-key write limit and stale cached
    overwrites (Z2, Z3) **verified**; RFC 6962 and 9162 (T1, T2), Sigsum (S1), Rekor v2 and its
    postponement (R1, R2) **verified**. Go's own tile height **unverified**.
  - Q3/Q6 both signatures required: Go, Ed25519 and ML-DSA-44, since 2026-12-04 (G1 to G6b)
    **verified**; RFC 10073 (A11) **verified**; Caliptra ECC with one PQC (A12) **verified**. Two PQC
    families both required: **not found** on the pages read.
  - Q1 publishing: PEP 458 (accepted; deployment **unverified**), PEP 740, PyPI's PGP removal, npm's
    two keys, crates.io's open TUF RFC, Maven Central, RubyGems, Homebrew, Debian (P1 to P11)
    **verified**.
  - Q7 keys: TUF's shipped root and chained rotation (K1 to K3), PEP 458 (K4), sigstore-go's embedded
    root and its staleness issue (K5), Chrome's 70-day window (K6), `GOSUMDB` (K7), `NIX_CONFIG` (K8),
    Debian's per-release key (K10) **verified**; a checkpoint shipped in a client: **not found**.
  - Q4/Q5 two hashes: GLEP 74, SRI, apt's all-hashes rule, Boneh and Boyen, Joux (H1 to H3, H6, H7)
    **verified**; apt's 2015 change and Pietrzak **unverified**.
  - Q6/Q9: SP 800-208 §§1, 7, 8.1, 9.1, RFC 9858 and IANA's identifiers, FIPS 204, FIPS 205's sizes,
    the NSA author's CNSA 2.0 restatement, AWS KMS, Google Cloud KMS (A1 to A8, A13, A14)
    **verified**; CNSA 2.0's SHA3-384 and HSS sentences, PP-26-4956's number and text, PKCS#11 3.2
    **unverified**.
  - Q8: `cargo package` verify, docs.rs, Swift Package Index, conda-forge, BrewTestBot, Debian buildd
    (B1 to B6) **verified**; Hydra not read.

- **argument** (112 words): History refuses no route on the table. Since 2026-12-04 Go's checksum
  database requires two signatures on every head, Ed25519 and ML-DSA-44, with a written transition for
  clients whose cache predates the second key; Go names another database's key in the environment and
  keeps the last head in a file under `$GOPATH`, failing the build on inconsistency. Cloudflare's Azul
  serves a log's tiles from R2 beside one writer. Three departures should be written as deliberate: two
  post-quantum families both required (Go, RFC 10073 and Caliptra pair classical with post-quantum);
  two hashes both required by design (apt checks all it knows, GLEP 74 any subset, SRI the strongest);
  custody outside SP 800-208's hardware module.

- **condition**: my reading turns if NSA's own text is read and refuses HSS (then route Q7 (c) leaves
  the profile 3237 cites) or admits SLH-DSA (then Q6 (d) answers custody with no counter); if a system
  is found requiring a lattice and a hash-based signature together over one message, and what happened
  to it; if a client is found that ships a log checkpoint in its release, and how it ages; if a rented
  service is found signing LMS with the provider keeping the counter; or if Go's two-key rule is
  withdrawn before Go 1.28 ships (its notes are a draft).

## Search

**Tools**: WebSearch for addresses not known, WebFetch on named pages, Read on two PDFs the fetch tool
saved. **Systems, languages and documents swept**: Go (`cmd/go` key file at tip, the module reference,
design 25530, `sumdb/note`, `sumdb/tlog`, the release history, the Go1.27.5 milestone, issues 83639,
83643 and 38910, the Go 1.28 draft notes, `sum.golang.org/latest`), Russ Cox's tlog article, C2SP
(`tlog-tiles`, `signed-note`, `tlog-checkpoint`, `tlog-witness`, `static-ct-api`), Sunlight, Cloudflare
(Azul's post and repository, R2 limits and consistency), RFC 6962, RFC 9162, Sigsum (site and
protocol), Sigstore (Rekor v2 GA, Rekor evolution, sigstore-go `tuf`, root-signing#817), PyPI (PEP 458,
PEP 740, the PGP post), npm (registry signatures, the keys endpoint), crates.io (RFC PR 3724, the 2026
mirroring goal), Maven Central, RubyGems, Homebrew (security page, BrewTestBot), Debian (repository
format, ftp-master keys, buildd), TUF 1.0.37, Chrome's CT policy and log lists, Nix's configuration
page, GLEP 74, SRI, apt's `hashes.h`, Boneh and Boyen, Joux, NIST (SHA-3 project, SP 800-208, FIPS 204,
FIPS 205), IANA's LMS registry, RFC 9858, RFC 10073, draft-jenkins-cnsa2-pkix-profile-08, Wikipedia's
CNSA page, Filippo Valsorda's advisory post, The Quantum Insider, Caliptra 2.1's ROM spec, AWS KMS,
Google Cloud KMS, Cargo (`package`, `publish`), docs.rs, the Swift Package Index, conda-forge.

**Queries made with WebSearch, verbatim**: `sum.golang.org public key rotation "sum.golang.org+033de0ae"`;
`golang proposal sumdb ML-DSA-44 post-quantum signature sum.golang.org`; `"sumdb" "ML-DSA" golang/go
issue checksum database post-quantum key`; `Rekor v2 tile-backed transparency log tlog-tiles sigstore
general availability`; `PyPI TUF PEP 458 deployed RSTUF signed metadata production announcement`;
`npm registry ECDSA signing key rotation expires old key npm audit signatures changelog`; `crates.io
index signing RFC TUF "rust-lang/rfcs" 3724 OR "crates.io TUF"`; `Homebrew bottle build provenance
attestations sigstore brew verify HOMEBREW_VERIFY_ATTESTATIONS`; `sigstore-go embedded trusted root TUF
root.json shipped in client binary refresh`; `Chrome Certificate Transparency log list older than 70
days enforcement disabled component updater`; `transparency log client ships embedded checkpoint in
release binary rollback floor "checkpoint" embedded firmware transparency`; `apt HashStringList
VerifyFile all hashes supported must match "usable" hashes apt-pkg hashes.cc`; `Joux 2004
"Multicollisions in iterated hash functions" concatenation two hash functions CRYPTO`; `Boneh Boyen "On
the impossibility of efficiently combining collision resistant hash functions" concatenation robust
combiner`; `CNSA 2.0 algorithms NSA SHA-384 SHA-512 LMS XMSS ML-DSA-87 software firmware signing "SHA3"
allowed internal hardware`; `"PP-26-4956" NSA`; `"CSA_Immediate_Actions_Push_Toward_PQC" OR "Immediate
Actions to Push Toward Post-Quantum" NSA advisory December 2026`; `datatracker draft jenkins cnsa2
profile ML-DSA-87 LMS XMSS SHA-384 "CNSA 2.0"`; `AWS KMS ML-DSA post-quantum signing keys announcement
ML_DSA_87 pricing`; `Google Cloud KMS quantum-safe digital signatures ML-DSA SLH-DSA LMS HSM general
availability`; `Caliptra firmware signing ECDSA P-384 and LMS both signatures required manifest
specification`; `PKCS#11 3.2 OASIS CKM_ML_DSA CKM_SLH_DSA CKM_HSS mechanisms specification published`;
`Cloudflare Azul static CT log Workers R2 Durable Objects transparency log tiles`.

**Looked for and not found, and where** (each stays a question, never a finding):
- NSA's own CNSA 2.0 texts (the 2022 FAQ, the 2022 and May 2025 algorithm advisories, the
  `updates-to-cnsa-20-algorithms` article): media.defense.gov and nsa.gov answered 403, and the fetch
  tool refuses web.archive.org. So SHA3-384's *"internal hardware functionality only"*, the refusal of
  HSS and XMSS^MT, and whether SLH-DSA is admitted were not read from NSA; PP-26-4956's number was seen
  in one vendor blog's snippet only, and the advisory's text not at all.
- A production system requiring a lattice and a hash-based signature together over one message: not on
  Go's key file, C2SP `signed-note`, RFC 10073, Caliptra 2.1's ROM spec, Sigsum's protocol or the two
  Rekor posts.
- A client that ships a log's checkpoint inside its release: the search above returned Android binary
  transparency logs, witnesses and an IETF draft, none saying so.
- A rented service signing LMS, HSS or XMSS: looked for on AWS KMS's post-quantum page and Google Cloud
  KMS's algorithm list only; Azure and the hardware vendors were not searched.
- PyPI's PEP 458 in production: the search returned the PEP, a 2020 ceremony and an RSTUF status
  thread.
- The tile height sum.golang.org uses: not on the module reference, design 25530, `sumdb/tlog` or the
  tlog article.
- Why Go chose ML-DSA-44 over 65 or 87: not on issue 83639.
- apt's 2015 all-hashes commit: the commit page answered 503; sources.debian.org's header 404 (read at
  salsa instead).
- Joux's abstract on Springer (a login redirect) and the IACR copy (403): read on an index host.
- PKCS#11 3.2's status and `CKM_HSS`: OASIS discussion pages were seen in snippets, not fetched.
- ML-DSA-87's key and signature sizes: FIPS 204's tables not opened.
- npm's client rule for several digests, pip's, Portage's own and Nix's hash rules: not read today.
- Nix's Hydra, and whether Go, npm or PyPI build anything at publish: not searched.
