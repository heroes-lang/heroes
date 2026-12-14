# M-homed-issues — every open issue on the row that owes it, and no defect open

**Entered and opened 2026-12-03, at row 79, by the author's instruction**, given
in conversation and meant as: *something is missing that triages all the open
issues; and remember I want to reduce the open issues, to reach zero at the
end* (`docs/roadmap/scheduling.md`, the entry of that day). Scheduled, no
warrant. It is worked in the lane `lane-chain`, and its work stands on
GitHub as task 3049, filed the same evening, so whoever holds the row next
starts from there and not from a session's notes.

**What was counted before it was entered**, on GitHub on 2026-12-03, each line
its command's (`heroes run tests/harness/issues.hero -- open --json`, read at
18:29):

- **103 issues open**: 52 defects (2 `blocking`, 39 `adjacent`, 11
  `improvement`), 38 tasks and 13 features; no decision open.
- **78 of the 103 name M-rebel-packages-manager**, the row that was next: all
  52 defects, 19 tasks and 7 features. That row's own work is one of them,
  feature 2315. The other 25 name ten milestones: M-publication-gate 11,
  M-compared-languages 3, M-install-channels, M-qbe-backend and
  M-deployable-binary 2 each, and M-guide-book, M-package-index,
  M-microcontroller-verdict, M-launch-posts and M-standalone-compiler 1 each.
- **The earlier re-check did not reach zero, and was not asked to**:
  M-rechecked-issues, row 71, started from 57 open on 2026-10-25, closed 15
  and left 42 open with their dated comments
  (`docs/records/journal/070-rechecked-issues.md`), *left on its row with
  that comment* being one of the outcomes its close allowed.
- **The pace is there**: 705 issues closed between 2026-11-01 and the
  afternoon of 2026-12-03, by GitHub's search, 284 of them in the week of
  2026-11-23.
- **A sample of titles read for premises already false**: defect 2577 is about
  the `strconv` of the last version of `core`, the package that left the
  tree on 2026-11-19 (`7ddb4ed74`), and the tree tracks no file under
  `packages/` (`git ls-files`, 0); task 2313 is itself a search of every issue on
  dependencies and the core packages; task 2303 asks whether *the core
  packages'* names enter the `1.0.0` promise, and the library is Rebel since
  2026-11-15. A reading is not a measurement, which is why this row runs each
  one again.
- **19 of the 52 defects name a platform or a toolchain in their title**
  (Windows, GTK, x86-64, Rosetta, an old gcc, ppc64le), so their repairs are
  judged where that platform is (`.claude/rules/platforms.md`).

**Where the 52 defects stood as the row opened.** Defects 3047 and 3048, the
two `blocking`, are what `m-compiler-layout`'s tag waits on and are repaired
by that row's own session. **Batch 40 is this row's first repairs**: the
author opened it the same afternoon, in that session, over the 38 `adjacent`
defects that placing `m-compiler-layout` would age into `blocking`
(`.claude/rules/verification.md` § Bounded discovery; read from the rule,
`records/tagged` not run with the tag placed). Twelve are left for this row's
own batch: defect 3044, `adjacent`, filed 2026-12-03, and the eleven
`improvement`s, 2575, 2577, 2581, 2585, 2591, 2617, 2687, 2810, 2864, 2879 and
3019; and whatever batch 40 files beside its repairs.

**Batch 41 is this row's repair half** (the author's answer *1a* of
2026-12-03, given in the session that holds batch 40 and relayed to this lane
at about 21:05, meant as: *batch 41 takes every defect open when it is
composed*, defect 2865 once that session's panel 266 has ruled). So the twelve
above are not a batch of this row's own; they go into batch 41 with the rest.
Counted on GitHub on 2026-12-04 at 01:31 (`heroes run tests/harness/issues.hero
-- open --kind defect --json`): **67 open defects**, 3 `blocking`, 50
`adjacent` and 14 `improvement`, every one on M-rebel-packages-manager, 18 of
them filed since 2026-12-03 (3044, 3047, 3048, and 3050 to 3064). A batch holds
sixteen to sixty-four (`.claude/rules/verification.md` § The batch), so if more
than 64 stand open when batch 41 is composed, `/batch`'s order fills it and the
rest open batch 42; this row's acceptance, no defect open, waits on both.

**What it delivers.**

- **Every issue open at its start is run again against the tree** and carries
  a dated comment saying against which commit and what came out, then leaves
  in one of four ways: closed with the commit that settled it; closed with the
  reason it no longer applies, the reason a comment and never an edit;
  repaired here; or re-homed on the row that owes it. *Left where it is* is an
  outcome only where the row it names is the row that owes it.
- **Every open defect is repaired**, the `improvement`s too, or closed with
  the reason it no longer applies. The tag rule asks less, zero `blocking` and
  zero `systemic` (CLAUDE.md § Verification); this row's acceptance asks zero,
  the author's goal.
- **M-rebel-packages-manager stops holding what is not its own.** Of the 25
  features and tasks on it beside 2315, the runs owed on a native x86-64
  machine and on the Windows box are run (tasks 3012, 3013, 3015 and 3016),
  the questions that are decisions go to `/decide` (tasks 3009 and 3010,
  whose titles open *Decide*), the one that asks a sitting is given it (task
  3006), and each of the rest goes to the row that owes it or is closed with
  its reason.
- **The issues of the rows the re-ordering changed**: task 938 closes with the
  sitting on design.md's QBE sentences; feature 813, which named
  M-qbe-backend, is given its outcome; and issues 2263 to 2267, 2269, 2303,
  2637 and 2640 move from M-publication-gate to M-promised-surface.
- **A rule of the close**, so the pile does not grow back: a milestone closes
  over no open issue on its own GitHub milestone (`/step` § 5's checklist,
  the bullet of 2026-12-03). And M-publication-gate takes as a condition that
  no issue of the project's own stands open.

**What it does not deliver**: zero open issues. The features and tasks of the
rows still to come stay open on those rows, each closed or moved by its own
row's close; zero is M-publication-gate's condition, row 89.

**Acceptance.** `heroes run tests/harness/issues.hero -- open --kind defect`
prints nothing; `records/homes` and `records/tagged` are green with GitHub
asked; every issue open at the start carries its dated comment; no open
feature or task names a milestone that does not owe it, which for
M-rebel-packages-manager means the list `open --milestone
M-rebel-packages-manager` holds that row's own work and nothing else; and the
counts after stand beside the counts before in the journal, never in the
ROADMAP.

**Its size**, an inference from the dates of closed rows and never a
measurement: two to four days. Row 71 took one day over 57 issues with no
batch of repairs; this one reads 103, and its repairs are batch 41's (above;
until 2026-12-04 this sentence said *a batch of twelve after batch 40*).

**Named for the deliverable**, the issues each on the row that owes it,
`homed` being the record's own word (`records/homes`). The names refused and
why a new id rather than a reopening of M-rechecked-issues are
`docs/roadmap/names.md`'s.

**Step 6, 2026-12-07: the issues open at the start, run again against
7706806e5.** Of the 103, the 49 defects are closed: every defect open that day,
24, was filed after the start, and they are batch 42's. Of the 54 features and
tasks, 5 had closed, and ten had moved with a dated comment at step 3, the nine
to M-promised-surface and feature 813 here. The other 39, and three filed since
on M-rebel-packages-manager (3094, 3128 and 3159), were run again, each given
its comment against that commit: 13 stay on the row that names them, feature
2315's body corrected to its row's page and the pages that did not name issue
2080 or feature 862 naming them now; 2 close as no longer applying (925 and
1103); 2 move to M-published-packages (974 and 2460); task 1375 waits on
M-deployable-binary for its decision, filed that day, since moving it would
rewrite its title; and 24 come here: ten runs (2593, 2630, 3004, 3007, 3012,
3013, 3015, 3016, 3018 and 3159), six repairs (1072, 2619, 2660, 2714, 3046
and 3128), four sittings (2298, 2358, 3006 and 3094, feature 813's outcome to
be read in the same one), three decisions (2680, 3009 and 3010), and task
2313, which closes with this row's journal. M-rebel-packages-manager then
holds feature 2315 alone among its features and tasks.

**Three things the re-check found that no item holds.** Six of the 24 (1072,
2630, 2660, 2680, 2714 and 3128) are Rebel's library or its programs, and of
rows 79 to 93 of the chain one names Rebel, row 80, as the library the package
manager takes (a `grep` of the rows that day): so they are here because this
row's rule forbids leaving an item on a row that does not owe it, and a row
that owns Rebel's library is the author's to place, put to them that day with
a recommendation. No machine of this project and no leg of the CI is Darwin
x86-64 (`ci.yml`'s four: Linux x86-64 and arm64, Darwin arm64, Windows
x86-64), so the item of tasks 3012, 3013 and 3015 that asks one has no machine
here, and its outcome, a machine found or the item closed with its reason, is
written before this row closes; whether GitHub still offers a macOS runner on
x86-64 is a question, unasked. Their Linux x86-64 items could run on the CI's
`ubuntu-26.04` leg in a job written for them, a route unrun. And the programs
and instruments tasks 3004, 3015 and 3016 name lived in lanes' scratch folders
that are gone, no tracked file holding them: they are rewritten before the
runs, from what the records quote of them.

**The author's answers of 2026-12-07** to the re-check's questions, decisions
3166 to 3170 and two put without an issue. *1b*: the six items of Rebel's
library and programs (1072, 2630, 2660, 2680, 2714 and 3128) stay on this row
and are done before it closes, and no row is added for Rebel, which answers the
recommendation above. *2b* (decision 3168): no list excuses a face; task 2714
gives each unlisted face the application that uses it in its real mode,
`main.skips` naming the platform where its demo cannot run
(`rebel/examples/README.md` § A10). *3a* (decision 3167): task 2680 takes a
suppression scoped to `libfontconfig.so` and gives the display back to the
drivers' `sanitize` run, after one run proves it, no ASan or UBSan report and
no leak outside fontconfig; a run that shows one leaves the native tests off
the sanitized runs until that is a defect repaired. *4c*, meant as: *we no
longer support Intel Macs*: Darwin x86-64 is no platform of Heroes
(`.claude/rules/platforms.md`), so the Darwin x86-64 items of tasks 3012, 3013
and 3015 close with that reason, the rest of each still owed here, and the
runtime's branches for it are feature 3172's. *5b* (decision 3166): feature
1375 closes, routes (b), (f), (g) and the coalescing kept in panel 182's file
with their conditions, and MemorySanitizer as a Linux x86-64 leg is task 3171,
done on this row. *6c* (decision 3170): the Heroes hooks and their differential
test are removed, the hooks Python as decision 2610's register holds. *7d*
(decision 3169): design.md §4.19's *undecided* gives way to route (c), the shim
a header of the program's own whose `static inline` functions the program's
unit compiles, through a sitting of the soundness lane. **It sat the same day as panel 268**
(`docs/panel/268-a-programs-own-c-shim-is-a-header-of-its-own-compiled-in-every-unit-that-reads-it-and-a-door-holds-no-state-of-its-own.md`):
the route is in design.md with two rules its seats found it needs, a door holds
no state of its own and a door's names are its own, since an object of static
storage a header defines is one object per unit that reads it (`0` printed for
`42` at exit 0, the compiler silent). The sitting filed defects 3175 to 3183 on
this row, seven of them `blocking`, and 3175's refusal owes a full sitting.


**The author's answers of 2026-12-11**, on the coordinator's triage of the
24 features and tasks still open here that night (24 by `heroes run
tests/harness/issues.hero -- open --milestone M-homed-issues --json`, run just
after 00:12:33; no defect open by the same program's `--kind defect` at
00:33:24, TOOLCHAIN's seven closed after its push of `792b884f2`). *1a*:
task 2714's `audio` face goes to `monitor`, a sound notifier writing an alert's
tone as a WAV and playing it on the device, the demo writing and reading the
WAV back on every leg and the device's play named in `main.skips` or
`main.varies`. *2a*: feature 3172 owes no sitting, the refusal made by name as
defect 2849 made it for 64-bit POWER and 32-bit x86, with `heroes doctor`
saying so. *3a*: task 3171's leg is a module of the harness and a job of
`ci.yml` over measurement 046's `--emit-c` route, with no new flag of
`heroes`. *4a*: task 3128 takes both routes, the tests reshaped so a folder is
removed before the asserts, and a sweep in the shared fixture removing a dead
process's `build/rebel-fs-*` folders. *5a*: task 3018's mode 4 is ruled from
spec § 13's words as not promised, panel 263's R1 corrected beneath its line,
with no sitting. *6a*: the two sittings this row convenes (tasks 2298, 2358
and 3006 together; feature 3094 apart) seat the blind reader, a paid run of at
most 20 USD each.

**The author's answers of 2026-12-13**, `1a 2b 3a 4b`, through `/decide` on
the four features and tasks open here that are neither a defect nor a run
already dispatched (no `decision` issue stood open: `heroes run
tests/harness/issues.hero -- open --kind decision` printed nothing at
17:03:48). *1a*: feature 2660 is delivered, `notes` showing the three cases of
panel 256's R10 since 7fc8832de and testing the stop's two paths since
e83b96aa0, and it closes once the CI has read `notes` on Darwin and Linux;
R10's Windows half, a console's close, a logoff, a shutdown or a service's
stop counted as `.terminate` is on Darwin and Linux, is feature 3292 on
M-promised-surface, the row that rules what `os` promises on each platform.
*2b*: task 2593 moves to M-delivered-toolchain, 113 of its 158 slots held to
their headers here (a4c558fb0, e53ac2cc7) and the 45 of `hero_tls.c`, read
right and held by nothing, held where task 3230 rewrites that file, so two
lanes never write it at once. *3a*: task 3004's Linux x86-64 count is a job of
`.github/workflows/owed-runs.yml`, dispatched by the author after the push;
the row its comment called MSVC is the box's Windows x86-64 row, already
counted, the box's `clang -v` reading `Target: x86_64-pc-windows-msvc` at
17:19:39. *4b*: task 3007's sitting waits for a clock of
`tests/harness/latency.hero` over the programs both compilers accept, so
`compare` sets two compilers against each other where neither reads the
other's `compiler/`; the clock lands first, and the still sitting runs in this
row's close.

**The author's answers of 2026-12-14**, given between 01:19 and 01:22 to two
questions the coordinator put with its recommendations, meant as: *3004 (a),
the frame's task (a)*. *3004 a*: task 3004's count on this Mac, Darwin arm64
+357 a callback over the base on 2026-12-13, past the +320 of 2026-12-11 by
defect 3259's repair, raises Darwin's ceiling to +360 with 3259 named as its
cause (panel 263, § The author's word on the cost, a fourth time); slimming
`hero_rebind_ranges_seen`, 26 of the 38, is task 3296 on M-promised-surface,
never a condition of this row's tag, and Linux x86-64 stays judged at +320 by
the job the author dispatches after the push. *The frame's task a*: lane
r-3290's 150 samples of a jump out of a handler under Linux's AddressSanitizer,
and what would bring the question back, are a comment on defect 3290 rather
than a task of their own.
