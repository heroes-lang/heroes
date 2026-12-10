# Panel 270, compiler-engineer (read 00-shared.md first; repaired by 23:13:43 after the critic's first pass, `docs/panel/270-reports/critic-briefs.md`)

*Corrected 2026-12-09 at 23:58 by the coordinator, from the file's modification time (`ls -lT`, saved 23:13:43): this heading said `repaired 23:30-23:45`, a window written before it had come; panel 270's synthesis records it.*

Your copy: `.claude/worktrees/p270-compiler-engineer/`. Your ceiling is the
compiler's cost and soundness (design.md §1.1, §1.7, Part 5); your veto stands
on soundness: a route that can place bytes other than those the sum names, or
that makes a verb's outcome depend on a program the compiler does not know is
there, is refused. The questions you judge: 1, 2, 3 (what the transport must
read), 5 and 6.

1. **Read** `compiler/fetch/transport.hero` whole, `compiler/fetch/git_source.hero`
   (lines 90-120), `compiler/fetch/index_source.hero` (the protocol, its header,
   lines 1-24; `HEROES_INDEX` and the reading of `versions` and `list` from
   line 40), `compiler/fetch/index_files.hero`,
   `compiler/cli/verbs.hero` (lines 42, 73, 148), `compiler/cli/runtime_places.hero`
   (lines 60-100 and 160-230), `compiler/module/catalogue.hero` (lines 1-40 and
   250-269), and `runtime/runtime.c` from line 460 to the `#endif` of its `#if
   0`. Count with `wc -l`; cite lines.
2. **Question 1, route (d)**, HTTPS in the compiler over `hero_tls`. C3 says
   the seed's line links the TLS members unchanged (`measurements/C3.md`).
   Build it far enough that the numbers are yours: the members the seed's line
   and the compiler's own build need; how a module of `compiler/` reaches
   `hero_tls.h` (a group saying `layer`, panel 260, or the runtime's own
   header); an HTTP/1.1 GET over one connection for many files, with a
   `Content-Length` and chunked bodies, redirects as `curl` is told today
   (up to five, to any `https://` host, `transport.hero` lines 64-82; C4 saw
   same-host ones only, one a `308` with a relative `Location`), the 30-second
   connect bound and the stall bound, and a bound on bytes. Whether to narrow
   the redirects is yours to argue, not a finding. Measure: lines
   added in `compiler/` and `runtime/`, modules past their ceiling (`./heroes
   run tests/harness/main.hero -- ./heroes layout <path>`), the seed's size
   before and after, the stage 2 build's CPU only if `uptime` reads under 4,
   and `heroes add rebel` from a local HTTPS server (E2's setup,
   `measurements/E2.md`) with the process count (C2's stand-in) and the sum.
   Name what is lost: `curl`'s proxy variables (`HTTPS_PROXY`), IPv6
   fallbacks, HTTP/2; whether `curl` reads `.netrc` unasked (no `--netrc` word
   is passed today) is a question to settle, not a premise; and what of the 120 `fetch` goldens (`ls
   tests/golden/fetch`, 120 `.case` folders) moves
   (`./heroes run tests/harness/main.hero -- ./heroes fetch`).
3. **Question 1, routes (b) and (c)**: the cost of one `curl` for many files
   (a `-K` list or `--parallel`) and of reading `file://` without `curl`,
   in lines and in what the goldens pin. **A relative `file://` source needs
   `git` today** (`no_git`, the golden's `expected`, line 10: *a `file://`
   source is read only inside* the program's repository), so (c) alone
   removes no program unless that rule moves: say whether it should.
   Routes (i) `wget` and (k) plain HTTP where the sum is pinned
   (00-shared.md): their cost and what they would weaken.
4. **Question 2**: route (b), `cat-file --batch` in `git_source.hero` (G1 says
   the bytes are the same), its lines; route (c), *pointers in, files out*:
   what `heroes add` of a git entry would still need `git` for.
5. **Question 3, from the compiler's side**: what `index_source.hero` would
   change for an index of pointers, for a withdrawn version, and for a
   re-published version with other bytes (does any reading today refuse it,
   or only the sum a catalogue already holds?). And the engine
   (00-shared.md, the index's (d) to (f)): what each asks of `heroes`, if
   anything; and whether a program that serves the index, written in Heroes
   with Rebel (the 2026-11-17 choice), touches decision 1 at all.
6. **Question 5**: routes (c) and (d). For (d): where a parse refusal inside a
   placed package's file could say *this package may need a newer `heroes`*,
   and whether the compiler knows the file is a package's (`heroes.packages/`).
   Whether a catalogue field (b) is *a declared version* in CLAUDE.md § 2's
   sense, from the compiler's side.
7. **Question 6**: what changes if `build`'s default becomes `-O2` (O3 says the
   cache already shares `run`'s objects); `MACOSX_DEPLOYMENT_TARGET` (R1, whose
   lines 81-89 already measured that the cache keys it apart: check rather than
   redo): is a variable that reaches clang through the environment in the cache key
   (clang's `-###` answer, asked once by `clang_floor.identity` and kept as
   `Toolchain.asked_answer`, `compiler/cli/clang_added.hero:20`)? O1's timings are the
   coordinator's, on a still machine.
8. Verdict per question, conditions, one prediction.
