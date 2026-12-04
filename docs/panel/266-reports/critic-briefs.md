# Panel 266, completeness critic, first pass: the briefs before any seat starts

Read 2026-12-03, between about 21:15 and 21:45, against the frozen tree
`.claude/worktrees/lane-p266` at `a35d466267d1bf99359ab9245c47eacf3ddd3d28`
(`git rev-parse HEAD`; branch `lane-p266`; `git status` shows only the two
untracked sitting folders). Reading only: no compiler built, no program built,
no container started, no paid run, no GitHub write, no credential read. The one
GitHub read was `gh issue view 2865`. Every line below carries its command or
the file and line it was read from.

## 1. Facts that FAILED

**F1. The headers a machine may lack (00-shared.md lines 44-50) are wrong on
both counts, and the error is load-bearing.**
- `hero_printing.c` does not need `cups/cups.h`. Its own header comment
  (lines 17-20) says CUPS is "opened with `dlopen` at the first call ... so a
  build needs neither its headers nor the library". The header is read only
  under `#if __has_include(<cups/cups.h>)` (lines 1865-1866), and where it
  stands, seven `_Static_assert`s hold the member's own copies of CUPS's
  records to it (lines 1869-1875). This is the only `__has_include` in the
  layer (`grep -n __has_include runtime/platform/*.c *.h`).
- `hero_acl.c`'s `<uuid/uuid.h>` sits under `#if defined(__APPLE__)` (lines
  53-57). Linux never reads it.
- Defect 2865's own body says the same thing (`gh issue view 2865`): a
  `cups.h` **written after** a build makes the next build exit 2, and "whether a
  real `libcups2-dev` whose records differ ... trips the same `_Static_assert`s
  is unrun".

So the class is **a header that is present and disagrees** (or is broken), not
a header that is missing. Every seat reads the opposite framing. Consequences:
- The ffi-pragmatist's task 2 ("a Linux container without `libcups2-dev` (or
  without `uuid-dev`)") would reproduce nothing.
  `docker image history --no-trunc heroes-linux-gtk:arm64` shows an `apt-get
  install` with no CUPS or uuid development package, so by the member's design
  both programs should build there. That is my inference from the source,
  unrun.
- The historian's analogy set (CPython's `_tkinter` when Tk is missing) frames
  the wrong failure. The nearer shape is a feature switched on because a probe
  found a header, which then breaks the build. Build systems have a name for
  this: Gentoo's "automagic dependencies". That name is a search lead for the
  historian, not verified here.

**F2. The enumeration of headers is incomplete.**
- I listed every angle include of `runtime/platform/*.c` and `*.h` with
  `grep -hoE '#\s*include\s*<[^>]+>' | sort | uniq -c`. Besides libc, POSIX,
  Apple and Windows headers, it names Linux kernel headers:
  - `<linux/memfd.h>`, `hero_syslog.c:50`;
  - `<linux/stat.h>`, `hero_disk.c:122`.
- It also names glibc-version headers: `<sys/random.h>`, `hero_sys.c:93` and
  `hero_ui_web_gtk.c:76`.
- The brief grepped the `.c` files only; the layer also has 24 `.h` files.
- Whether a supported Linux lacks any of these is unrun.

**F3. "Filed 2026-11-26"**: that is GitHub's `createdAt`
(2026-11-26T12:58:32Z). The issue's own body opens "Filed 2026-11-25", and its
Origin and Class lines are dated 2026-11-25. The title and the class
`adjacent` match.

**F4. "The link failure readers ... all exit 2 `internal error: linking
failed`"** is the lane's note (`rebel-scratch/logs/b40/cli-b/2865-notes.md`),
carried into the brief's file list. It is false for a program saying `layer`:
- `compiler/cli/layer_link.hero` (247 lines, panel 260's R4) is asked first
  for every program (`cli/whose.hero`).
- For a declared program it tells the missing layer name with
  `layer_header.UNBUILT`, "the member that defines it and why this build holds
  none" (`unbuilt` and `why_unbuilt`).
- None of the five briefs names this module, `cli/whose.hero` or panel 260
  (`grep -c 260 docs/panel/266-briefs/*.md` reads 0 in each).

**F5. The control run's output cannot be checked from the sitting's
artifacts.**
- `control.txt` holds only `wrote build/p266-repro/clock-control`, and that
  binary is gone (`ls build/p266-repro/` lists control.txt, planted.txt and
  runtime).
- Neither file records an exit code.
- The two printed lines the brief quotes match
  `tests/golden/run/the-platform-layer-clock-never-goes-back.expected` exactly,
  so they are plausible but not this run's record.

## 2. Facts that HELD

| Fact | Command |
|---|---|
| tree `a35d46626` | `git rev-parse HEAD` |
| three seat worktrees, detached at `a35d46626` | `git worktree list` |
| `ls runtime/platform/*.c \| wc -l` = 43 | run |
| seven `wc -l` counts: 590, 509, 359, 149, 176, 407, 504 | run |
| clock golden: one group `extern "hero_time.h" layer`, line 6 | `grep -n extern` |
| the planted copy differs from `runtime/` in `platform/hero_printing.c` alone | `diff -rq` |
| `planted.txt` holds the quoted internal error | read |
| compiler `sources 0b0f88160f2fa982` | `./heroes --version` |
| panel 234's R6 at line 400, quoted correctly | `sed -n 398,410p` |
| spec § 13 at line 411; `grep -n -i layer` gives 3 lines | run |
| the spec's silence holds on a wider word list too (lack, missing, machine, not found, internal error, platform, member, archive) | grep |
| `measure`: maximum 11041, real 14517, claude-opus-5, 2026-11-30; pin current (digest matches, exit 0) | `./heroes measure spec/heroes-spec.md` |
| every compiler-engineer pointer | `layer.hero`: `compiled` :127, `run_clang` :143, `deps.vouched` :92, `reaches` :183, `publish` :96/114/173, the test :333, `sort(names) == sort(layered)` :406; `layer_reach.for_build` :62 with the error at :74-75; `produce.hero:152` |
| 9 and 107 | `rebel-scratch/coord/layer-speed-routes.md` lines 20, 241, 246, and panel 260's "Not adopted" |
| image `heroes-linux-gtk:arm64`, 1.36 GB | `docker images` |
| the lock file exists | `ls` |

**Not verifiable reading only:**
- that `0b0f88...` is stage 2 of this tree (the key was not recomputed);
- "about 2.5 minutes" for stage 2 (would need a build);
- "eleven lanes" (`git worktree list` shows 28 worktrees besides the main one;
  which sessions are live was not asked);
- the CI's Ubuntu runner having `cups.h` (`ci.yml`'s `apt-get` lines name no
  CUPS package; the runner image's contents are unread).

**Paths given bare that resolve only under
`.claude/worktrees/rebel-scratch/`:** `coord/layer-speed-routes.md` and
`logs/b40/linux/docker/` (`ls -d coord` fails at the root).

## 3. Seats handed a fact they cannot check, or a task the tree already answers

**ffi-pragmatist:**
- Task 2 rests on F1.
- Task 3 asks it to build a name-to-member map and per-linker parsers. Both
  exist:
  - `layer_bound.declared_names` maps a name to its header;
  - `layer_link.why_unbuilt` finds the member by `c_words.used` over the
    member's text, compiling nothing;
  - `link_report.references` already reads GNU ld and MSVC `LNK2019`
    (`link_report.hero:282`, `:306`).
- The brief should point at them and ask what they miss.

**compiler-engineer:** the brief omits four pieces of code that bear on its
veto.
- `layer_link.hero`: under route (b) `why_unbuilt` would tell a member that was
  refused as "the object this target builds of it defines it nowhere", a false
  cause, which is the brief's own veto ground.
- `runtime_refused.hero`: route (c)'s in-tree precedent; defects 2108 and 2920
  tell a machine's failure as the machine's (`produce.hero:146-148`).
- The test `layer.hero:534`: a member whose own arm disagrees with its header
  refuses the whole archive. This is the contract (b) inverts.
- The test `layer_reach.hero:332`: every member linked whole, the CI's
  remaining guard.

**spec-warden:** `heroes measure <copy> --refresh` exits 2 unless the path
argument is literally `spec/heroes-spec.md` (`compiler/measure/pinned.hero:106-110`).
The seat must run it from its worktree's root with that relative path. Any
other path to the copy, absolute or renamed, is refused.

**Every seat:** panel 260 is missing from the briefs. It sat on this layer, was
ratified on 2026-11-26 and landed. Its file records:
- route (a), already measured short;
- the author's principle of 2026-11-25: "never a fallback that compiles
  everything";
- the refusal of the "retry the link with the whole archive" half;
- routes (P1) and (P2);
- the reach cache measured unsound in this defect's exact shape.

## 4. Routes nobody listed

- **(e) Repair the member, not the archive.** The defect's cause is the one
  `__has_include` plus `_Static_assert` probe in the layer, which breaks the
  member's own promise that a build needs no CUPS header. Two ways:
  - hold the layouts to `cups.h` in the project's CI or the `runtime` suite
    only;
  - or turn a mismatch into a constant that makes the `dlopen` arm answer
    `HERO_PRINTING_UNSUPPORTED`.

  Either needs no compiler change, and it is complementary to (b) or (c) for
  the general class.
- **(f) Panel 260's (P1)**, a per-platform archive shipped, **and (P2)**, one
  archive per machine.
- **(g) `heroes doctor` tells ahead** which members do not compile here.
  `doctor.hero:121-201` already asks the archiver and `swiftc` for the layer.
- **(h) Tell the cause by where clang stopped.** A refusal inside the runtime's
  own text is the compiler's bug (internal error). A refusal inside a system
  header is the machine's (`runtime_refused`). This bears on the wording of
  both (b) and (c).

## 5. Questions the sitting should ask and does not

1. Does a real header trip the asserts? Debian trixie's `libcups2-dev` and any
   `libcups3-dev`: unrun, and it decides whether the class has a real trigger
   today.
2. Under (b), what key re-asks a refused member once its header is fixed,
   installed or removed? A failed `-M` lists no files, and panel 260 measured
   that the reach cache fails in exactly this case.
3. Is (d)'s "link as the judge" the retry-the-link fallback the author refused
   on 2026-11-25? Is (b)'s silent omission a fallback under that principle?
4. Under (b), the project's own bug (an arm that disagrees with its header) is
   silent for every program that does not link that member, and only the CI's
   whole-link test sees it. Is that acceptable?
5. Is a Swift member that `swiftc` refuses the same class? The proposal speaks
   of clang's words only.
6. Which lane is this? A candidate spec sentence plus a diagnostic is a full
   panel (SKILL.md, step "Two lanes"), and the llm-ergonomist has no brief, only
   "if the author pays". The sitting should put that paid run to the author now,
   with its size and budget, and record which lane ran. As written, the
   spec-warden registers a prediction for a seat that may never sit.
