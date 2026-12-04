# Panel 266, historian (read 00-shared.md first; rewritten 21:20 after the critic's first pass)

Advisory, no veto. Every precedent verified on the web with its source; an
unsourced one is inadmissible. Write your report to
`docs/panel/266-reports/historian.md` as you go.

The defect's shape: **a component that probes for a system header and, where
it finds one, checks itself against it, so that a header present and different
breaks the build** of things that never use that component. Search leads, to
verify, not given facts: Gentoo's name for this, *automagic dependencies*;
autoconf's `--with`/`--without` and why distributions force them; CPython's
optional extension modules (a module whose build fails is left out and told at
the end of the build, the import failing later); Go's cgo and build
constraints; Rust's `cfg` and crates' optional features; static archives whose
members the linker chooses. For each: when the failure is told (build, link,
run), to whom, in which words, and what went wrong in practice. Then which of
the shared brief's routes (a) to (h) each one is, and any route nobody listed.
