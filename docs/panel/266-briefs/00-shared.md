# Panel 266: shared brief (BIG BANG, 2026-12-03; first written 21:11-21:12, rewritten 21:20 after the critic's first pass, `docs/panel/266-reports/critic-briefs.md`, whose five failed facts the first version carried)

Every seat reads this first, then its own brief. The sitting's tree is
`a35d46626` (batch 40's round, branch `lane-p266`,
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/lane-p266`), frozen
until the synthesis. Every number below carries the command that produced it;
a fact not run here says so. Paths are from the repository's root unless they
say otherwise.

## The question

**Defect 2865** (`gh issue view 2865`; its body says filed 2026-11-25, GitHub's
date is 2026-11-26; class `adjacent`): *A header one member of the platform
layer reads stops the build of every program whose groups say `layer`, one
that reaches no such member included.*

## What the class is, read in the tree (corrected)

- The members are 43 C files, `ls runtime/platform/*.c | wc -l`, beside 24
  headers (`.h`).
- **The one place a member reads a system header it does not need**:
  `runtime/platform/hero_printing.c` opens CUPS with `dlopen` at the first call,
  *so a build needs neither its headers nor the library* (its own comment, lines
  17-20); but where `cups/cups.h` stands (`#if __has_include(<cups/cups.h>)`,
  lines 1865-1866, the only `__has_include` in the layer, `grep -n
  __has_include runtime/platform/*`), seven `_Static_assert`s hold the member's
  own copies of CUPS's records to it (lines 1869-1875). **So the class is a
  header that is present and disagrees** (or is broken), never a missing one: a
  `cups.h` written after a build makes the next build exit 2 (the issue's
  reproduction). **Whether a real `libcups2-dev` (Debian trixie) or
  `libcups3-dev` trips the asserts is unrun** (the issue says so too).
- Other headers a Linux may or may not have, from `grep -hoE
  '#\s*include\s*<[^>]+>' runtime/platform/*` (the critic's): `linux/memfd.h`
  (`hero_syslog.c:50`), `linux/stat.h` (`hero_disk.c:122`), `sys/random.h`
  (`hero_sys.c:93`, `hero_ui_web_gtk.c:76`); whether a supported Linux lacks
  any is unrun. `hero_acl.c`'s `uuid/uuid.h` is under `#if defined(__APPLE__)`
  (lines 53-57), Linux never reads it. GTK, ODBC and PulseAudio are loaded at
  run time.
- **The reproduction, rerun 21:19 with exit codes in the files**
  (`docs/panel/266-reports/planted.txt`, `control.txt`), compiler `sources
  0b0f88160f2fa982`: a copy of `runtime/` under `build/p266-repro/runtime`
  with one `#error` appended to `platform/hero_printing.c`, then
  `HEROES_RUNTIME=<copy> ./heroes build
  tests/golden/run/the-platform-layer-clock-never-goes-back.hero` (one group,
  `extern "hero_time.h" layer`): `build exit=2`, *internal error: the platform
  layer did not compile / compiling the platform layer's hero_printing failed
  ... / error: no platform layer*. With the tree's runtime: `build exit=0`,
  the program prints *the clock reads: true*, `run exit=0`.

## What already exists (the first version said otherwise)

- **Panel 260** (`docs/panel/260-a-group-that-binds-the-platform-layer-says-layer-...md`,
  ratified 2026-11-26 and landed) sat on this layer. Read it whole. It records:
  the author's principle of 2026-11-25, meant as *a library that uses the layer
  and does not declare it is an error, never a fallback that compiles
  everything; paying more when you use libraries that need the layer is fine,
  paying when you do not use it is not* (its line 23-26); route (a), the
  archive of what the program's headers reach, measured short (9
  member-to-member calls outside its closure on macOS, 107 on Linux) and its
  lane's half *that retries the link with the whole archive is the fallback the
  author refuses* (line 287-288); the reach cache measured unsound in this
  defect's own shape (*a `cups.h` written after a cold build makes the next
  build exit 2*); routes (P1), a per-platform archive shipped, and (P2), one
  archive per machine.
- **`compiler/cli/layer_link.hero`** (247 lines, panel 260's R4), asked first
  for every program (`compiler/cli/whose.hero`): for a declared program it
  tells a missing layer name with *the member that defines it and why this
  build holds none* (`unbuilt`, `why_unbuilt`); `why_unbuilt` finds the member
  by `c_words.used` over the member's text, compiling nothing;
  `layer_bound.declared_names` maps a name to its header;
  `link_report.references` already reads GNU ld's and MSVC's `LNK2019`
  (`link_report.hero:282`, `:306`).
- **`compiler/cli/runtime_refused.hero`**: defects 2108 and 2920 tell a
  machine's failure to compile the runtime as the machine's
  (`produce.hero:146-148`), not as an internal error.
- **The tests that pin today's contract**: `layer.hero:534`, a member whose own
  arm disagrees with its header refuses the whole archive; `layer.hero:333`
  and `:406`, every member in the archive; `layer_reach.hero:332`, every member
  linked whole, the CI's guard.
- **Spec § 13** (`spec/heroes-spec.md` line 411) says *a build links the layer
  only where a module it compiles holds a group saying `layer`* and nothing of a
  member that does not compile (the critic searched wider: lack, missing,
  machine, not found, internal error, platform, member, archive). The spec:
  vendored maximum **11,041**, real **14,517** (claude-opus-5, 2026-11-30),
  `./heroes measure spec/heroes-spec.md`.

## The routes (ask what would make one nobody listed exist)

- **(a)** the reach closure decides the members a program needs (measured
  short at panel 260);
- **(b)** lane b40-cli-b's proposal (`.claude/worktrees/rebel-scratch/logs/b40/cli-b/2865-notes.md`):
  the archive of the members that compile, the refused members' words kept
  beside it, the failure told at a link that needs one;
- **(c)** every layer program still stops, told as the machine's (the member,
  the header, clang's words), as `runtime_refused` tells the runtime's;
- **(d)** (a) as a first answer and the link as the judge;
- **(e)** repair the member, not the archive: hold `hero_printing.c`'s layouts
  to `cups.h` only in the project's CI or the `runtime` suite, or turn a
  mismatch into a constant that makes the `dlopen` arm answer
  `HERO_PRINTING_UNSUPPORTED`; complementary to (b) or (c) for the class;
- **(f)** panel 260's (P1) and (P2);
- **(g)** `heroes doctor` tells ahead which members do not compile here
  (`compiler/cli/doctor.hero:121-201` already asks the archiver and `swiftc`
  for the layer);
- **(h)** tell the cause by where clang stopped: inside the runtime's own text,
  the compiler's bug (internal error); inside a system header, the machine's.

## The questions the sitting must answer

1. Does a real `libcups2-dev` or `libcups3-dev` trip the asserts today?
2. Under (b), what key asks a refused member again once its header is fixed,
   installed or removed (a failed `-M` lists no files)?
3. Is (b)'s omission, or (d)'s link as judge, the fallback the author refused
   on 2026-11-25? The synthesis answers with the author's own words, and where
   it cannot, the question goes to the author.
4. Under (b), the project's own bug (an arm that disagrees with its header) is
   silent for every program that does not link that member; is that
   acceptable, given `layer.hero:534`?
5. Is a Swift member `swiftc` refuses the same class?
6. Does `layer_link`'s `why_unbuilt` tell a false cause for a member refused
   under (b)?

## Rules for every seat

- Build only in your own copy, `.claude/worktrees/p266-<seat>/` (a detached
  worktree of `a35d46626` the coordinator made), your compiler built there from
  the seed, `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`, then,
  where you need stage 2, `lockf -k
  /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/rebel-scratch/locks/stage2-b
  ./heroes build compiler/main.hero -o heroes-next` (other lanes share this
  Mac; the lock holds every whole-compiler build). Never another seat's folder.
- Write your report as you go, `docs/panel/266-reports/<seat>.md` in the
  sitting's tree, and nothing else there.
- No file outside the repository's root; no paid run but what your brief names;
  never print a credential; no GitHub write; stop a process by its PID only.
- A Linux container: the image `heroes-linux-gtk:arm64` exists (its Dockerfile
  in `.claude/worktrees/rebel-scratch/logs/b40/linux/docker/`; it installs no
  CUPS or uuid development package); pulling another image is allowed (the
  author, 2026-12-03); one container of yours at a time, removed when done.
- End your report with a verdict (adopt / adopt with conditions / refuse; a veto
  only where your seat has one), your conditions, and one falsifiable
  prediction with the milestone at which it becomes checkable.
