# Panel 274, historian (read `00-shared.md` first)

Advisory, no veto. Your question: who has done each of Q1 to Q9 before, and what happened to them. **Every
precedent below is a candidate to check, never an assertion of this brief**: verify it by web search and a
page you read, quote the page's own words with its address and the day you read it, and mark each
`verified` or `unverified`. A sentence that something does not exist names what you searched and where
(your `search` field). Your folder, should you keep notes, is **`.claude/worktrees/274-historian/`**; you
build nothing, run nothing paid, print no credential. Your report:
`.claude/worktrees/panel-274/docs/panel/274-reports/historian.md`, written as you go, so a stopped seat
leaves what it had.

Panel 270's report already verified pages on Go's checksum database, crates.io's permanence and yank, and
npm's unpublish (`docs/panel/270-reports/historian.md` §§ 3 and 4, read 2026-12-09); panel 235's on PyPI's
PGP removal (`docs/panel/235-reports/historian.md`, read 2026-11-07). Re-read what you rely on; a page read
on another day is that day's.

## The candidates, by question

- **Q2, Q3, the log and what a client checks**: Go's checksum database (its design document, the `note`
  format, tiles, `GOSUMDB`, `GONOSUMDB` and `GOPRIVATE` for an index that is not the default, and whether
  its key was ever rotated); Certificate Transparency (RFC 6962, RFC 9162, the Static CT API and Sunlight);
  C2SP's `tlog-tiles`, `signed-note`, `tlog-checkpoint` and `tlog-witness`; Sigsum; Sigstore's Rekor (and
  whether a newer Rekor serves tiles). For each: what is signed, how often, what a client keeps between
  runs and where, and whether a client verifies consistency or leaves it to monitors and witnesses.
- **Q1, publishing**: crates.io (a checksum per version in its index; whether its index is signed today;
  any accepted RFC on index signing or TUF), PyPI (PEP 458 and 480, TUF; PEP 740's attestations; the PGP
  removal), npm (provenance through Sigstore, and registry signatures), RubyGems, Maven Central (signatures
  it requires of publishers), Homebrew (attestations), Debian's archive (`Release` and `InRelease`
  signed, the hashes listed, how archive keys rotate). Which sign at the index and which at the author.
- **Q7, keys and their rotation**: TUF's specification (roles, expiry, root rotation by a chain of
  signed roots), Debian's archive keys, Go's checksum-database key as compiled into `go`; what each does
  when a key is lost or must change, and what a client older than the change does. **Another index's key
  named in the environment** (the critic's F7, 00-shared § 4 Q7 (d)): how `GOSUMDB` names another
  checksum database and its key (the `name+hash+key` form, if the page says so), and whether any other
  client names a trusted key by an environment variable. **A signed head compiled into each release** (the
  critic's F7, 00-shared § 4 Q3 (vi)): whether any client ships a log's checkpoint or a signed root inside
  its release (TUF's root shipped with the client is the candidate), and what it does with a head older
  than the one it ships.
- **Q4, Q5, two hashes**: Gentoo's GLEP 74 and its Manifest hashes; Subresource Integrity's several
  digests; apt's several hashes per file; whether any system requires two hashes of different
  constructions both to match, and why. 064's survey, an agent's and *read and not re-run*, said, whole
  (`docs/measurements/064-*.md` line 44): *"SRI and npm check the strongest algorithm and any of its
  digests, pip any, Portage all it supports (GLEP 74 any subset), apt all that both sides know; Nix, Cargo
  and Go hold one. None of them makes a second hash mandatory for 5c's reason."* So two of those it read,
  Portage and apt, check every hash they know, the nearest precedents to a sum whose two halves must both
  match; verify that sentence's claims from the pages, and what *"for 5c's reason"* leaves open. 3237's
  *5c* gives the reason in its body (`gh issue view 3237 --json body`, read in this repair): *"since a sum
  lies under both signatures and a collision in a single hash would give two trees one sum with both
  signatures still valid; SHA-2's chain and Keccak's sponge are built in opposite ways."* And the
  literature on hash combiners (concatenation's collision resistance).
- **Q6, Q9, the algorithms and their custody**: NIST SP 800-208 (LMS and XMSS, its hardware-module
  requirement, the state), RFC 8554, FIPS 204 (ML-DSA); NSA's PP-26-4956 and CNSA 2.0 on SHA3-384
  (*"allowed for internal hardware functionality only"*, as feature 3237 quotes the advisory: is a SHA3-384
  sum beside SHA-384 outside the profile?); who signs software or firmware with LMS today and how they keep
  the counter; dual or composite signatures where both must verify (IETF drafts on composite ML-DSA);
  whether SP 800-208's `LMS_SHA256_M24_*` and `LMOTS_SHA256_N24_*` identifiers, *"TBD"* in its text, were
  assigned since and where; whether hardware modules sign LMS or ML-DSA (PKCS#11 3.x mechanisms), each a
  question. **SLH-DSA** (the critic's F8, 00-shared § 4 Q6 (d)): FIPS 205's stateless hash-based
  signature, its status, its signature sizes and verify cost as the standard states them, who signs with
  it today, and **whether PP-26-4956 or CNSA 2.0 admits it** (3237's body names no SLH-DSA, `grep -c` of
  its body read 0 in this repair): admitted, or refused by the profile, each from the page. **A rented
  cloud HSM or key service** (the critic's F8, 00-shared § 7): which providers sign LMS/HSS, XMSS or
  ML-DSA with a key they hold, from which date, at what published price, and whether the provider keeps the
  LMS state; each from the provider's own page, a question until read.
- **Q8, a package built before it is published**: `cargo publish`'s verification build and its
  `--no-verify`; docs.rs (builds after publishing, does not gate it); the Swift Package Index's
  compatibility matrix (platforms and compiler versions recorded per package); conda-forge and Homebrew
  (CI builds before a change merges); Debian's buildds; Nix's Hydra; Go, npm and PyPI, which may build
  nothing. What each verifies, on which platforms, and whether it gates the publish or records a result.

## What you return

Your seat's structure (`.claude/agents/historian.md`), a table per question of `precedent | what the page
states | address | read on | verified or unverified`, and the `search` field: queries, languages, systems
and pages swept. Each line says what the page itself states, nothing of what Heroes would do about it
(`.claude/rules/records.md` § And the record says whose idea it was: a decision's `## Prior art` is written
only from such lines). Then `## Custody` if a precedent bears on it.
