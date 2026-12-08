# M-delivered-toolchain — Heroes delivered, over the C toolchain the machine already has

**Entered and opened 2026-12-08, at row 80, by the author's instructions of that day**
(`docs/roadmap/scheduling.md`), three rows of the chain fused into it: M-rebel-packages-manager (80),
M-package-index (81) and M-install-channels (86), each retired into this one, their pages keeping the
dated notes. Scheduled, no warrant.

**What was decided before it opened**, each the author's that day:

1. **Rebel never enters the compiler, the package manager included**, meant as: *bringing Rebel into
   the compiler would spare us external dependencies, but would break the no-standard-library promise
   for good*. Feature 2315 is refused, and decision 6's one exception is withdrawn
   (`.claude/rules/rebel.md`).
2. **No second binary**: `heroes add` and `heroes fetch` stay verbs of `heroes` (CLAUDE.md § 10).
3. **The C toolchain stays the machine's**: M-standalone-compiler was retired into none, meant as: *we
   already took clang for granted when we took QBE out*.
4. **One row for the three**, meant as: *the one big step for this matter*.

**What it delivers**, three parts, each described on the page of the row it came from and read there:

- **the package manager as `heroes` holds it**: `heroes add` and `heroes fetch`, which M-package-manager
  (row 77) delivered over C with `curl` and `git` run as programs (`compiler/fetch/transport.hero`), their
  interface held by the `fetch` goldens; what this row changes in it is what its opening sitting rules;
- **the index a package is fetched from**, M-package-index's page: the address a catalogue with no
  `index` line reads answering, and Rebel fetched from it by name and version;
- **the channels that install `heroes`**, M-install-channels' page: a Homebrew tap, winget or scoop, a
  Nix flake, a Docker image and an agent's plugin, each built from the seed with the one clang line and
  pinned to a release tag, installed and `heroes doctor` run on its platform in private, the outward act
  left to M-publication-gate. Tasks 810 and 2084 are this part's.

**The opening sitting's questions**, each a question rather than a premise:

- **Whether the compiler can do without `curl`, above all, and `git`**, the author's question of
  2026-12-08, meant as: *I would still evaluate doing without git and curl, above all curl*. What stands
  that day, read in the tree: `compiler/fetch/transport.hero` runs both; an index source is fetched one
  `curl` process per file (`compiler/fetch/index_files.hero`); the fingerprint is the runtime's C
  (`runtime/parts/sha256.c`, panel 242's R4); and panel 242's R5 keeps both as programs. The routes the
  coordinator could name, a list that measures its vocabulary (CLAUDE.md § RUN IT): the two programs as
  they are; the index read through `git`, which removes `curl` and keeps `git`; an HTTPS client in the
  compiler over the platforms' own TLS, as the runtime's `runtime/platform/hero_tls.c` reaches it for
  Rebel, which removes `curl` and asks what that costs the compiler's tree; and for a git source, no route
  the coordinator knows that removes `git` short of a git client, which nothing in the tree holds. Defect
  3164 is that `heroes doctor` says nothing of either program.
- **The index's engine**, M-package-index's question: the author's choice of 2026-11-17, files a site
  serves, beside the author's variant of 2026-11-23, an index of pointers. That choice also wrote the
  index in Heroes with Rebel; a program that serves an index is not the compiler, so decision 1 above
  leaves it standing, a reading the sitting confirms or turns.
- **The channels' shape**, M-install-channels': which channels, in what order, and how each is tried in
  private.
- **How a package names the oldest `heroes` it builds with.** A program's catalogue pins every package it
  takes, Rebel among them, and `heroes` is a release tag built from its seed, so both versions are named
  today; whether a package must also name the compiler it needs is unrun.
- **design.md's sentences**: §1.11's rule and the paragraph naming the package manager written with
  Rebel as its one exception say what stood before 2026-12-08, and a sitting rewrites them (CLAUDE.md
  § 4).

**Acceptance** is written at its opening, on what the sitting rules.

**Named for the deliverable** (CLAUDE.md § 14): the toolchain delivered to somebody who has not built it.
The names refused, `M-standalone-toolchain` and `M-whole-toolchain`, are `docs/roadmap/names.md`'s.

**2026-12-08, later: M-published-packages retired into this row**, by the author's instruction
meant as *merge step 81 into 80* (`docs/roadmap/scheduling.md`). The row delivers publishing to the
index beside fetching from it: the way a package's author publishes a version, who holds a name and
what answers a second claimant, what a withdrawn version does to a build that pinned it, and a version
published twice with different bytes refused. M-published-packages' page keeps what it inherited from
M-package-index's, and the engine, a service that takes uploads or an index of pointers a request
amends, stays the opening sitting's question. The id is kept: the row was opened that day and its
acceptance is written at its opening, so no promise of it changed shape (CLAUDE.md § 14).

**2026-12-08, that evening: M-deployable-binary retired into this row**, by the author's answer *1a*
(`docs/roadmap/scheduling.md`). The row also delivers what the machine that RUNS a Heroes program
needs, read with `otool` and `ldd` on the three platforms, and which `-O` a shipped artifact carries,
M-deployable-binary's page holding what it measured and asked; the `-O` decision joins the opening
sitting's questions. The id is kept, for the reason above.
