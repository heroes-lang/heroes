# Panel 272, historian (read `00-shared.md` first)

Advisory, no veto. Your folder, were you to build, would be
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-historian/`; you build nothing and need
not make it. Your report:
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-272/docs/panel/272-reports/historian.md`,
written as you go. Every precedent is verified on the web with its source and marked `verified` (the
page read in this sitting says what your line says) or `unverified`; an unsourced one is inadmissible.
No paid run; never print a credential.

**Panel 266's historian report** (`docs/panel/266-reports/historian.md`, 345 lines by `wc -l`) verified
ten precedents on 2026-12-03 and 04, P1 to P10 (autoconf, Gentoo's *automagic dependencies*, CPython's
optional extension modules, Erlang/OTP, Rust's `libc` and `ctest`, Go's `x/sys`, `openssl-sys`, Cargo's
optional dependencies, static archives, compilers telling a system header's text from the program's).
Re-read any you cite: a precedent of that report is carried, not verified, until you read its page again.
That report's § search lists what it did **not** search; two of those are this sitting's questions.

The shape this sitting asks about: **a build that leaves out a component that fails to compile on the
machine, so that only a program needing it fails, at its link, told the component's own compile error;
with each component cached alone, and a transient failure never cached as the component's.** Search
leads, to verify, not given facts:

1. **Caching a failure.** Whether build caches keep a failed compile (negative caching) and how they tell
   a failure of the source from one of the environment (a full disk, a killed compiler): ccache, sccache,
   Bazel's action cache and remote cache, Buck2, Gradle's build cache, Nix. When each re-asks.
2. **Re-asking a failure under other conditions to tell the code's error from the environment's.**
   Leads: icecream (icecc) and distcc, said to compile a failed remote job again locally; anything that
   re-runs a failed compile in a syntax-only mode to classify it. What each concluded and when.
3. **A component left out and told at use**, beyond P3 and P4: Perl's `Configure` and its optional
   extensions, Qt's configure features, Python's `--disable-test-modules` or setuptools' optional
   extensions (`optional=True`), GCC's runtime libraries not built for a target. When the failure is told
   (build, link, run), to whom, in which words, and what went wrong in practice.
4. **A silent substitution after an omitted member** (266's report: *not searched*): a linker taking
   another library's definition of a symbol an omitted archive member would have defined, and what
   defects it caused; symbol interposition precedents.
5. **The cached unit**: a component cached alone rather than its archive (ccache's per-object entries,
   Bazel's per-action keys against a library's), and what each keys on (its own inputs' contents, the
   headers its preprocessor opened, the compiler's identity).

For each: which route of 00-shared.md it is, and any route nobody listed. End with a verdict (advisory),
your conditions, one falsifiable prediction with the milestone at which it becomes checkable, and a
§ search listing your queries, the pages read, the pages unreachable and what you did not search.
