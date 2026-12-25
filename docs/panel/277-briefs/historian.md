# Panel 277, historian (read `00-shared.md` first, § 3 to § 5 and § 7 before the rest)

*Passages on how the project keeps its credentials, and on points judged apart from this sitting, are not published.*

Your mandate is precedent, advisory, no veto. **Every claim is read on the web this sitting or it is `unverified`**, and
the page's own words are quoted: when this project's prior art was read again, 33 of 90 lines said more than the page
did (`.claude/rules/records.md` § And the record says whose idea it was). Your report is
`docs/panel/277-reports/historian.md`, written as you go. You build nothing, and no query names this project or its
author.

## What is already in the record, not to be searched again

- `docs/panel/235-reports/historian-survey.md`, Table 3: Go, crates.io, pub.dev, npm, PyPI, Hex and JSR, each with who
  publishes, how it is authenticated and what is withdrawn.
- `docs/panel/235-reports/historian.md` § 8: crates.io's typosquat, a typosquat cached by Go's mirror for over three
  years, namespaces arriving late.
- `docs/panel/270-reports/historian.md`: Nimble's `packages.json` and the Swift Package Index, pointer lists amended
  by a request.
- `docs/panel/274-reports/`, the historian's: PyPI's PGP removed, npm's signatures, PEP 458 and 740.
- **`docs/panel/277-briefs/research/history.md`**, on who held an index without holding its bytes. **You verify it and
  widen it; you do not write it again.**

## H, who hosted for nothing and how it ended (00-shared § 3)

1. **`history.md`, held to its pages.** Open the source of each precedent the leaning rests on and mark it right, wrong
   or more than the page says: Elm's 169 of 1,860 and its causes, GitHub's archives of 2023-01-30, Julia's August 2020,
   Bintray's end, GitHub's limits of 2025-05-08, OpenTofu's split and who pays for its R2, Bazel's certificate, Guix's
   count. **GitHub's release downloads first**: its status feed gives three failures between 2026-11-08 and 2026-12-01
   (00-shared F3): check them, and look before 2026-10-30, where the feed ends.
2. **The metadata's host lost.** That report holds few such rows, Bazel's certificate among them. Whose *metadata*
   host went, for how long, and what did their clients do? This is what K answers with a second place.
   Who gave a client a second address for a signed head, and what did an older copy there do to the ones who had seen
   a newer?
3. **The security reading, held to its pages.** `docs/panel/277-briefs/research/security.md` was written through a
   page reader that returns extracts. Open and mark: apt's `Check-Valid-Until`, on by default and why; TUF's rule on
   an expired timestamp and on slow retrieval; `GOPROXY`'s comma and pipe; Cargo's CVE-2022-36113 and 36114;
   CVE-2025-62518; GitHub's page on immutable releases; Cloudflare's direct upload and rollbacks.
4. **A date in what is signed** (K4). Who has it, how long does it last, and **what broke when it passed with nobody
   there**: a mirror, an archive, a registry refused by its own users for an expired file, or by a machine whose clock
   was wrong? What did they do then: lengthen it, warn in place of refusing, or let a machine renew it?
   Whose date is signed by a key of its own that a machine holds, as TUF's timestamp is?
   **And who shipped a client first and added the date later**: what became of the clients left behind?
5. **A head compiled into the client** (K7). 274's historian found *"no client doing so"* (K11). Look again, and wider
   than package managers: whoever ships a program with the newest state it must not go back behind. Who, and what did
   it cost at a release?
6. **A client that reads the whole log**, not one proof (K8): who does, up to what size, and what did it move to
   afterwards? And who found a hidden record that way?
7. **Two free places for a signed head** (T2). Who serves one from a GitHub address, which one, and what did its cache
   do to them? What does GitHub itself write about freshness there?
8. **Free, with no card to charge, and one deployment that is the whole folder.** Which public registry of some size
   runs, or ran, on a free static plan, and what made it leave? Has Cloudflare limited or closed a free account for
   traffic of this kind: what is on record, and what is only a forum's word? Who lost published versions by a
   deployment or a sync that deletes?

8b. **The bytes from any git** (H12, Q15), the author's route. Who takes a package from whatever public git holds it, with
   the index holding metadata and hashes alone, and how did it end: Go before and after its mirror (*`direct`*, `GOVCS`,
   and its page's sentence that the mirror *"takes on the security risk of running the version control commands using a
   custom sandbox"*, https://go.dev/ref/mod), Nimble, Swift's package manager, Cargo's git dependencies, Julia before
   and after its package server, Zig, Nix. For each: what a repository that went away cost its users; who added a copy of
   its own, when, and what made them; and **what a hostile git server did to a client's `git`**, by advisory and date.

## A, how a version arrives, and whose it is (00-shared § 4)

9. **Break the list of routes.** § 4 names what was not searched: Debian, Nix, CPAN, CTAN, Conan, vcpkg, Hackage, NuGet,
   RubyGems. Is there a route by which a version reaches an index that none of the eleven rows describes?
10. **The pages of § 4's table**, read by the writer through a summarising reader, to be opened and quoted: Elm's
   `Publish.hs` and what the registry checks on its side (is a request to `/register` really accepted with no
   credential?), Packagist's about page, Terraform's provider publishing, Maven Central's namespace page,
   opam-repository's and Julia General's contributing pages, Registrator's README. Mark each row right, wrong or more
   than the page says.
11. **What went wrong with each family**, with dates and sources: a token stolen and used; a repository or an account
    renamed or lapsed and taken by somebody else, for the indexes that point at repositories; a tag moved after the
    fact; a maintainer's key lost; a request merged by a person who did not look. Which family had the fewest, and is
    that known or only unreported?
12. **The project first, strangers later.** Which index opened with its own packages alone and let others in afterwards,
   and what did it have to change at the door when it did? The sitting needs this most for A, since a leaf of the log is
   for ever.
13. **What a publisher is called in a permanent record**: an account's name, a numeric id, a repository's address, a
    key. Who chose what, and who had to change it?

## What you return

Your seat's structure (`.claude/agents/historian.md`), each precedent `verified` with its URL and the day or
`unverified`, one `verdict` for H, one for H12 and one for A, and `search`: the queries and the places swept, so that a *not found*
says where.
