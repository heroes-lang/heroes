# Panel 270, historian (read 00-shared.md first; repaired by 23:13:43 after the critic's first pass, `docs/panel/270-reports/critic-briefs.md`)

*Corrected 2026-12-09 at 23:58 by the coordinator, from the file's modification time (`ls -lT`, saved 23:13:43): this heading said `repaired 23:30-23:45`, a window written before it had come; panel 270's synthesis records it.*

Advisory, no veto. Every precedent you give is verified by a page you read
today, its URL beside it and the words the page itself states; a claim you
could not read is written *unverified* and carries no weight (CLAUDE.md
§ RUN IT; `.claude/rules/records.md` § And the record says whose idea it was).
Write `docs/panel/270-reports/historian.md` as you go. You have no shell and
need none.

1. **Re-read E1's pages** (`measurements/E1.md`): Cloudflare Pages' file
   limits and R2's pricing and limits (read R2's limits page, which E1 did
   not), and say whether each quote stands today.
2. **K3, the channels**: what a Homebrew tap formula, a Scoop manifest, a
   winget manifest, a Nix flake and a Claude Code plugin each need of a
   project that ships a C source and builds with clang; whether winget and
   Scoop can build from source or need a binary; whether Homebrew itself
   needs `curl` and `git`, and which.
3. **How package managers fetch, each a question to read and not a premise
   about it**: Go's `cmd/go` and its module proxy and checksum database;
   Cargo and crates.io's sparse index (does Cargo link libcurl?); Zig's
   package fetching (`build.zig.zon`, a URL and a hash; does Zig hold its own
   HTTP and TLS client?); opam (does it run an external `curl` or `wget`?);
   Deno; Swift Package Manager; Nimble. And tools that **carry their own
   root certificates** rather than read the system's (route (j) of
   00-shared.md), and how they keep them fresh.
   For each: what the tool runs or links to fetch, what it does where TLS
   roots are missing, and how its index is hosted (files, pointers, or both),
   and how a version is published (an upload service, a pointer a request
   amends, or no publishing step: Go's proxy derives a module from its
   repository on the first request).
4. **Publishing**: who holds a name (crates.io, the Go proxy's
   `module path = repository`, npm), a withdrawn version (crates.io's yank,
   Go's `retract` directive, npm's unpublish rules after 2016), and what
   refuses a re-published version with other bytes (Go's checksum database,
   crates.io's immutability).
5. **The oldest compiler a package builds with**: Cargo's `rust-version`
   (RFC 2495, the release it landed in), Go's `go` line and toolchain rules
   (Go 1.21), Zig's `minimum_zig_version`, and what each tool does with an
   older compiler.
6. **Defaults and floors of shipped binaries**: the default optimisation level
   of Zig, Rust and Go builds; the macOS deployment target Go and Rust set by
   default; the glibc floor of Rust's and Go's own release binaries, and how
   projects lower a glibc floor without a static link (an older build image,
   or another route); how Zig and Go make static Linux binaries.
7. End with the precedents each of questions 1 to 6 would rest on, marked
   `verified` or `unverified`, and one prediction.
