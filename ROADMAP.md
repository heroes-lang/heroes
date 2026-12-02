# ROADMAP — where the project is, and what is next

The status and the chain. Why the table looks the way it does is
`docs/roadmap/shape.md`; who scheduled each row and what ratified it is
`docs/roadmap/scheduling.md`.

**The open issues are GitHub's**, https://github.com/heroes-lang/heroes/issues,
and this file counts none of them, GitHub's counts being the truth (the
author's answers of 2026-10-12). A preamble and the tables are the whole of it
(author instruction 2026-09-16, `.claude/rules/records.md` § A live list is a
preamble and its items).

## Where we are

| | |
|---|---|
| **Current milestone** | none open since M-rebel-library, row 76, closed on 2026-12-02, its tag `m-rebel-library` placed once push 7's CI reads green over a clean list (below); the next row, M-rebel-packages-manager (78), stays `scheduled` until somebody opens it |
| **Next** | M-rebel-packages-manager, row 78: the package manager written with Rebel, its interface unchanged (feature 2315); M-package-index, row 79, after it; and the release `v0.7.0` on a clean `main` once `m-rebel-library` stands (task 2930) |
| **Last closed** | **M-rebel-library**, 2026-12-02 ([076](docs/records/journal/076-rebel-library.md)): Rebel, the non-standard standard library, a package a program takes or leaves, written from scratch in Heroes under `rebel/` (`library/0.1.0`, its generators and a second group of examples with a CI pipeline of its own), over a platform layer of one C file per capability in `runtime/platform/`; `core` removed from every trace, the compiler, its examples and its net using no library; `heroes doc` the seventeenth verb; the new sentence, *Heroes imposes no standard library and offers one that is optional*, on the site and in law 18; M-core-packages, M-doc-generator and M-web-framework retired into it; a callback C calls run on a stack of the runtime's own (panel 263's route (b''), ratified by the author's reading on 2026-12-01, effective at the CI's green); sittings 251 to 264; the decisions it invalidated in one register (decision 2610); the tag placed once push 7's CI reads green (below) · before it **M-package-manager**, 2026-11-09 ([075](docs/records/journal/075-package-manager.md)): a dependency named by an alias in angle brackets, `use <json>/parse`, which the program's catalogue, `heroes.toml`, resolves to an index or a git source with the fingerprint of every file it holds; `heroes add` and `heroes fetch`, the only verbs that fetch; sittings 235 to 240 · before it **M-latency-ceiling**, 2026-11-01 ([074](docs/records/journal/074-latency-ceiling.md)) · before it **M-compatibility-promise**, 2026-10-30 ([073](docs/records/journal/073-compatibility-promise.md)) · before it **M-generated-programs**, 2026-10-29 ([072](docs/records/journal/072-generated-programs.md)) · v1 **reached** at M-selfhost-fixpoint, 2026-08-18 |
| Milestones closed | **77** of **92** · `m-rebel-library` the 77th tag matching `m*`, the legacy `m0`-`m8` included, placed on 2026-12-02 over a clean list: the six `blocking` defects open that day at 10:17 (2870, 2874, 2913, 2914, 2915 and 2916) closed at about 21:51 on push 8's green, run 46914684356, and decisions 2902 (panel 263's ratification) and 2610 (the register) closed beside them, so the tag stands over no open decision; it stands on `90b6dfc02`, push 8's head, annotated at 22:02 and pushed at 22:06, and `records/tagged` read 32 passed and 0 failed with it in place · before it `m-package-manager`, placed on 2026-11-10 over a clean list once the round's Windows leg read `unsupported` with no failure ([075](docs/records/journal/075-package-manager.md)); this cell said *of 93* from 2026-11-19, when step 63a took the chain to 92 rows, until this close, by a count over it |
| The compiler | **248,113** lines of Heroes in **951** modules (`git ls-files selfhost`, every `*.hero`, `wc -l`, 2026-12-02 at M-rebel-library's close, on push 7's head `2a99e9651`); until then **222,981** in **855** (`find selfhost -name '*.hero'`, 2026-11-15, over batch 39's round); until then **222,706** in **855** (2026-11-15, over batch 38's round); until then **221,852** in **849** (2026-11-15, over batch 37's round); until then **221,545** in **849** (2026-11-14, over batch 36's round); until then **221,250** in **847** (2026-11-13, over batch 35's round); until then **219,261** in **840** (2026-11-13, over batch 34's round); until then **217,578** in **835** (2026-11-12, over batch 33's round); until then **216,074** in **831** (2026-11-11, over batch 32's round); until then **213,991** in **822** (2026-11-11, over batch 31's round); until then **210,809** in **810** (2026-11-11, over batch 30's round); until then **205,645** in **786** (2026-11-10, over defects 2409 to 2411's round; this cell said 205,397 at M-package-manager's close, where the tree held 205,539, read by panel 241's critic) · the seed **368,732** lines of C, 40,969,191 bytes (`wc -lc`, 2026-12-02), refreshed at M-rebel-library's step 207a on 2026-11-26 (`43df12cbf`) so that the compiler it makes reads the harness's `layer`; before it 350,286 lines and 36,575,601 bytes, refreshed at step 90a on 2026-11-21 (`7c02309aa`) so that the compiler it builds is the tree's again; before it 317,928 lines and 33,265,381 bytes, refreshed twice by task 2401's round on 2026-11-10, in one stage each (`8bf61be46` for the six renamed modules, `40326b8b8` over a dated citation); before them 317,924 lines and 33,263,247 bytes, refreshed by panel 240's landing on 2026-11-10 (`fd15c2280`), in one stage from batch 26's, its fixpoint over two generations, since the compiler the old seed built read five of the net's own tests red on programs in the new spelling; before it 315,285 lines and 32,967,237 bytes, refreshed by batch 26 on 2026-11-09 for panel 238's R9 (`46b29bcab`); before it 278,527 lines and 29,043,650 bytes, refreshed by the release `v0.6.0` on 2026-11-03 in one stage from the seed before it; before it 276,991 lines and 28,876,131 bytes, not refreshed at M-latency-ceiling, its two-stage build green, refreshed at M-compatibility-promise for `HERO_RUNTIME_ABI` 32 by `abi-put-back` (`cd47d9b85`, rebuilt by the seed before it, its fixpoint over two generations), at M-panic-location for 31 the same way (`80a888f39`), and before them by the release `v0.5.0` on 2026-10-25 at 271,387 lines and 27,000,911 bytes, in panel 219's s4 shape, refreshed only when the two-stage build goes red and at each release (M-bounded-seed's rhythm), the compiler built in two stages and stage 2 judging |
| The platforms | **four**, since 2026-09-18: Linux x86-64, **Linux arm64**, Darwin arm64, Windows x86-64. The two Linux legs are one axis apart by construction, both named `ubuntu-26.04` and `ubuntu-26.04-arm` since 2026-10-26 (defect 2229), one Ubuntu release and so one clang and one libc, so a divergence between them has one candidate cause; until then this cell said *same Debian, same clang, same libc*, false from the runs of 2026-10-26, when `ubuntu-latest` had moved the x86-64 leg to Ubuntu 26.04 (clang 21.1.8) while arm64 stayed on 24.04 (clang 18.1.3). On both, gcc builds the seed too, and the compiler it makes must emit the C the compiler clang makes emits (M-witnessed-seed). Windows is the one the author starts by hand |
| The spec | **11041** on the vendored ranks and **14,517** on the reader's own, *claude-opus-5, 2026-11-30* (`heroes measure spec/heroes-spec.md`, 2026-12-02 at M-rebel-library's close, the ledger's newest row 11041, step 253a on 2026-11-30: panel 263's c1 back in § 9; the ledger's rows after 8490 being M-core-packages' panels 247 and 248 and decision 2498, then eleven of M-rebel-library's sittings from 251 to 264 and the amendments of 260 and 263, and four rows its lanes and its coordinator wrote, each its own); until then **8490** and **11,108** (`heroes measure spec/heroes-spec.md --refresh`, 2026-11-13, panel 246's R3, the ledger's row 8490: § 13 tells a thread its one `i64` and the two calls that start and join it); until then **8417** and **11,014** (2026-11-12, feature 2295's landing of panel 234's R6, the ledger's row 8417: § 13's opening names the platform layer's `hero_net.h` and `hero_time.h`); until then **8386** and **10,973** (2026-11-11, panel 244's landing, the ledger's row 8386: the catalogue's three sources, `internal`, § 13's opening and a fetched package's constants); until then **8314** and **10,898** (2026-11-09, panel 240's landing), against the ceiling below, M-package-manager's sittings spending what their rows of the ledger say; until then **8019** and **10,514** (2026-10-30), panel 232's eleven sentences spending 171 of them (decision 2262, feature 2274); until then **7890** and **10,343** (2026-10-29), § 11's `exit` (task 2250); until then **7879** and **10,328** (2026-10-28), § 9's floor of depth spending 32 of them (panel 184's R6, landed by panel 231's R4, decision 2243); until then **7854** and **10,296** (2026-10-27), § 13 naming `hero_os.h` the language's own spending 20 of those 21 (decision 2228); until then **7838** and **10,276** (2026-10-26), § 12's sentence on an `assert`'s sides giving 21 back (panel 230's R2, the sitting's -21 a hit); until then **7854** and **10,297** (2026-10-24), the claim in the opening line giving 2 back that day; until then **7856** and **10,299** (2026-10-21), panel 227's built-ins sentence spending 13 and the consolidation block 251 of its 1,500, and before them **7846** and **10,286** (2026-10-18), and before them **7703** and **10,108** (2026-10-17), and before them **7655** and **10,048**, against a ceiling of **16384**, raised from 10240 by author decision on 2026-10-14 with a budget of 1,500 for the consolidation block (`heroes measure spec/heroes-spec.md`, 2026-10-13). Panel 210's landing in batch 21 spent the 20 above M-inferred-cell's 10,024: an `@` parameter nothing writes or ends refused, and `@_` refused; the claim in the opening line, by author instruction, spent 6 more on 2026-10-12, gave 2 back on 2026-10-13, when it named LLMs, and 2 more on 2026-10-24, when it became *a language for the age of agents* |
| The contract | **8882** on the reader's own against a ceiling of **12288**, judged on `claude-opus-5`, refreshed 2026-12-01; **6729** on the vendored ranks (`heroes measure CLAUDE.md`, 2026-12-02); until then **8359** on the reader's own, refreshed 2026-10-29, and **6347** on the vendored ranks, 2026-11-09, two sentences since spending 32 (the catalogue's input class, 2026-11-07, and the push rule, 2026-11-09); until then **6315**, 2026-10-29 |
| Records | sittings **263** distinct numbers in `docs/panel/`, the newest 264 · journals **77**, numbered files only · milestone pages **65** in `docs/roadmap/milestones/` · measurements **61**, the documents alone · issues on GitHub, counted there since 2026-10-12 · questions **520** in `docs/learn/`, 495 open, not issues since 2026-10-05 · `docs/records/book/beats/` **145** (`git ls-files` and `ls`, 2026-12-02, this close's journal and beat counted) |
| Waiting on the author | the open decision issues on GitHub, the `kind:decision` label: decision 2902, panel 263's ratification, ratified by the author's reading on 2026-12-01 and effective at the CI's green, edited and closed then, and decision 2610, the register of the decisions M-rebel-library invalidates, closing at its close (both open on 2026-12-02 at 10:17); before them decision 2594, opened 2026-11-19 with panel 253, R3's question whether the author's decision 24 admits a vendored C cryptography library, answered by the author that evening (*yes*, for primitives that read no outside data) and closing with the commit that writes the answer into M-rebel-library's page and design.md; decisions 2449 and 2461, panels 243's and 244's ratifications, opened 2026-11-10, ratified by the author's reading on 2026-11-11 and closed with batch 30's push; decision 2475, panel 245's ratification, opened 2026-11-11, its R1 widened at the landing by two words of advice the round's gate found refusing headers C11 defines whole (recorded on the issue), ratified by the author's reading on 2026-11-12 with the five widenings of batches 31 and 32, closing with batch 33's push; before them decision 2415, panel 241's ratification, open from 2026-11-10 until it closed that day; before it none open once decision 2387, answered by the author on 2026-11-09 with *repair it tonight*, closes with defect 2388 at M-package-manager's push, and panel 240 ratified by the author's reading the same night (decision 2397); before that none open since decision 2304 was ratified on 2026-11-06, panel 234's R1 to R16 as adopted, the paired run at the close in place of a run now and one at the close included, read and approved by the author the day the sitting was committed; decision 2283, the soundness lane the author convened on 2278, answered *(A)* and closed with that sitting; decision 2282, the latency ceiling's level and floor of effect, taken with the recommended default while the author was away and closed, for the author to read and turn; CodeQL's default setup switched off by the author on 2026-10-12 and replaced by `.github/workflows/codeql.yml` (defect 674) |

**Re-measured 2026-12-02 at M-rebel-library's close**, on `2a99e9651`, the tree push 7's gates ran on, and on push 7's head `8165021f3`, which adds to it this close's commit and the README's banner (steps 267a to 267d): gate A from 09:51 to 10:00, stage 2 and stage 3 emitting the same bytes, 42,647,728, `sources 36a442bd50d4fe68`, from the seed of step 207a, the seed's compiler reading both roots of the harness at exit 0, the compiler's own 2,412 tests all passed; the runtime for both Windows targets under `zig cc`, plain and sanitized, no unexplained warning; the net's own 734 tests all passed; gate B 38 suites, 18,357 tests passed and 0 failed, from 10:00 to 14:16 across the Mac's sleep (11:33 to 13:59 by `pmset`), in three pools (`run` in four shards four at a time, the other suites three at a time, and a third pool taking the second's queue longest first, three at a time) with `warnings` in two shards beside them and `cache` alone after them, 9 and 0; `latency` 5 and 0 on push 7's head, the gate's script having left it out by a wrong comment; the site's build green on push 7's head, 680 pages in 10m 18s; `runtime` 10 and 0 on this tree with the floors push 6's gates told, every one raised in the close's commit; the latency ledger's fifth row on push 6's stage 2 (`sources 38cb428b4fa4c110`), `check` 11.16 s, the seed 11.15 s and the warm build 59.99 s, past decision 2396's level, which the author's answer of that morning raised by decision 2282's rule to 12.3, 12.3 and 66.0 s with its cause named, the compiler's source 20.7 % larger and the seed 24.3 % (`b4d24fb97`), the `compare` against m-package-manager's compiler not run, that compiler refusing today's ring of modules; push 6's CI run 46813044611, 49 jobs green, 4 red and 2 skipped, the four cases on their first native x86-64 runs and one on Darwin arm64, repaired by steps 266a to 266d; push 7's run 46893944772, cancelled by push 8's arrival at 39 jobs success, 0 failure and 15 cancelled (the net: Linux x86-64 7 of 7, Linux arm64 5 of 7, Windows x86-64 21 of 24, Darwin arm64 0 of 9, six of those never given a runner); push 8's run 46914684356, on `90b6dfc02`, 53 of its 55 jobs success and 0 failure, the net's 9 jobs on Darwin arm64, 7 on Linux arm64, 7 on Linux x86-64 and 24 on Windows x86-64 among them, the held-out suite and the release job skipped, completed 2026-12-02 at 20:05 CET. The account is [076](docs/records/journal/076-rebel-library.md); M-package-manager's close is [075](docs/records/journal/075-package-manager.md).

**The by-hand probe `.claude/rules/verification.md` owes where `selfhost/print/`
moved runs after the push, beside the CI, as § The optimistic chain says since
2026-10-09 and panel 229's R4 restates**; the run after M-rechecked-issues' push
judged defect 2139's seed whole, and the rest of it is written on that defect's
issue when it ends.

---

## The chain

One table, one row per milestone, **closed first and scheduled after**: rows 1–77
are done, in the order they closed up to 75, row 77 having closed before row 76, and rows
78–92 are what is next, in the order they will be taken. **This sentence said 1–37 and 38–59
until 2026-09-10**, 1–47 and 48–71 until 2026-09-12, and 1–51 and 52–76 until
2026-09-13, when two closed rows were found parked at 75 and 76 behind the
scheduled block, then 1–53 and 54–76 later that same day, when
`M-handle-verdict` entered at 55 and the twenty-two rows after it each moved one
down, and 1–53 and 54–77 until M-deferral-ledger closed that evening, and 1–55
and 56–77 until M-cleanup-verdict closed on 2026-09-14 — a close that both ticked
its own row and entered `M-marked-acquisition` at 57, the form its own verdict
admitted, so the twenty-one rows after it each moved one down and the table is
78 long, and 1–56 and 57–78 until M-marked-acquisition closed later the same
day, which is the first close in this table that opened no row after itself, and
1–57 and 58–78 until M-check-completeness closed on 2026-09-17. **That close did
not move it, and the OPENING of row 59 later the same day is what found it**: the
sentence read *1–57 done* over a table whose row 58 said `done 2026-09-17` eight
lines below. Then 1–58 and 59–78 until M-arm-platform closed on 2026-09-18, and
1–59 and 60–79 when `M-readable-bytes` entered at 60 the same day, on author
instruction and on panel 161's largest unresolved finding, so the nineteen rows
after it each moved one down and the table was 79 long, and 1–60 and 61–79
when M-readable-bytes closed later that same day, the second close in this table
that opened no row after itself. **That last clause was false as it was written,
and the OPENING of row 61 on 2026-09-18 found it**: the same close entered
`M-declared-extents` at 61 and `M-buildable-structs` at 62, both out of panel
164, so it opened two rows rather than none, **the table is 81 long**, and the
scheduled block is 61–81. The sentence restated a length it had not recounted,
which is the one thing this paragraph exists to prevent. Then 1–60 and 61–81
until 2026-09-23: M-declared-extents's close ticked row 61 and entered
`M-agreed-retention` at 62, so **the table is 82 long** and the scheduled block
is 62–82, and that close restated neither this sentence nor *61 of 81* in § Where
we are; the OPENING of row 62 found both. Then 1–61 and 62–82 until M-agreed-retention
closed on 2026-09-28 and opened no row, the table still 82 long, counted at that
close. Then 1–62 and 63–82 until 2026-10-12, false from 2026-10-04: M-issue-files
opened at 83 behind the scheduled block that day, and M-inferred-cell entered at
84 and closed there on 2026-10-10, two rows past a sentence that named 82 which
neither close restated. **The OPENING of M-typed-inspection on 2026-10-12 found it**,
and by author instruction re-ordered the table closed rows first and renumbered
it: the two late closes take 63 and 64 in the order they closed, M-typed-inspection
65, and the nineteen scheduled rows 66–84, the table 84 long by a count over it. It is the
one number in this file that no instrument reads, so it is
restated here and re-read at every close with § Where we are — and at every
OPENING too, which is what moved it twice on one day, what caught it at row 59,
and what caught it again here. Then 1–64, 65 open and 66–84 until
M-typed-inspection closed on 2026-10-13, opening no row and restating neither;
**the OPENING of M-buildable-structs on 2026-10-14 found it**, row 66 open and
the table still 84 long by a count over it. Then 1–65, 66 open and 67–84 until
later the same day, when, by the author's instruction, M-bounded-seed opened at
67, five more rows entered (M-witnessed-seed at 68, M-rechecked-issues at 70,
M-latency-ceiling at 74, M-compared-languages at 79 and M-launch-posts at 86)
and the eighteen scheduled rows took a new order, consolidation first: the
table is 90 long by a count over it. Then 1–65, 66 and 67 open and 68–90 until
M-buildable-structs closed on 2026-10-17, opening no row. Then 1–66, 67 open and
68–90 until M-bounded-seed closed the same day, opening no row. **That close
restated the history and not this paragraph's first sentence, and the ENTRY of
row 68 on 2026-10-18 found it**, still reading *1–66 done, 67 open*. Then 1–67
and 68–90 until that day, when M-readonly-lend entered at 68 by panel 217's R6,
ratified the evening before, and the twenty-three scheduled rows after it each
moved one down: the table is 91 long by a count over it. Then 1–67 and 68–91
until later that day, when M-readonly-lend opened at 68, opening no other row. Then
1–67 done and 68 open until it closed that night, opening no other row, and
1–68 done and 69–91 until M-witnessed-seed opened at 69 the next morning,
opening no other row; then 1–68 done, 69 open and 70–91 until it closed that
night, opening no other row, and 1–69 done and 70–91 until M-thesis-harness
opened at 70 on 2026-10-20, opening no other row; then 1–69 done, 70 open
and 71–91 until it closed on 2026-10-24, opening no other row and restating
neither this sentence nor § Where we are's *Next*. **The OPENING of
M-rechecked-issues on 2026-10-25 found it**, the table 91 long by a count over
it, 70 rows `done` and 21 `scheduled` before it opened at 71. Then 1–70 done, 71 open and 72–91
until M-rechecked-issues closed on 2026-10-25, opening no row and restating § Where we are but not
this sentence; **the OPENING of M-panic-location on 2026-10-26 found it** in its lane, the table 91
long by a count over it, 71 rows `done` and 20 `scheduled` before it opened at 72; and **the ENTRY
of row 82 the same day found it** on the trunk, still reading *row 71 is open*: M-standalone-compiler
entered at 82 by the author's instruction, the ten scheduled rows after it each moved one down, and
the table is 92 long by a count over it, 71 rows `done` and 21 `scheduled`. The two met when the
lane merged the trunk, the same day: 1–71 done, 72 open and 73–92 next, the table 92 long, 71 rows
`done`, one `**OPEN**` and 20 `scheduled`. Then 1–71 done, 72 open and 73–92 until M-panic-location
closed on 2026-10-26, opening no row and restating § Where we are but not this sentence; **the
OPENING of M-generated-programs on 2026-10-28 found it** on the trunk, the table 92 long by a count
over it, 72 rows `done` and 20 `scheduled` before it opened at 73. Then 1–72 done, 73 open and 74–92
until M-generated-programs closed on 2026-10-29, opening no row and restating this sentence; then
1–73 done and 74–92 next until M-compatibility-promise opened at 74 the same day, the table 92 long
by a count over it, 73 rows `done` and 19 `scheduled` before it opened. Then 1–73 done, 74 open and
75–92 until M-compatibility-promise closed on 2026-10-30, opening no row and restating this sentence. **That clause
restated this history and not the sentence above it, which still read *row 74 is open*, and the OPENING
of M-latency-ceiling on 2026-10-30 found it**, the table 92 long by a count over it, 74 rows `done` and 18
`scheduled` before it opened at 75. Then 1–74 done, 75 open and 76–92 until M-latency-ceiling closed on
2026-11-01, opening no row and restating this sentence. Then 1–75 done and 76–92 next until
M-core-packages opened at 76 on 2026-11-05, the table 92 long by a count over it, 75 rows `done` and
17 `scheduled` before it opened. Then 1–75 done, 76 open and 77–92 next until M-package-manager
opened at 77 beside it on 2026-11-07 and M-package-index entered at 78, both by the author's
instructions of 2026-11-06, the fifteen scheduled rows after 77 each moving one down, the table 93
long by a count over it, 75 rows `done`, 2 open and 16 `scheduled`. Then 1–75 and 77 done, 76 open and 78–93
next since M-package-manager closed on 2026-11-09, opening no row, the table 93 long by a count over
it, 76 rows `done`, 1 open and 16 `scheduled`. **That close restated this history and not the
sentence above it, which still read *rows 76 and 77 are open* and *78–93*, and M-rebel-library's
landing found it on 2026-11-19**: its row took 76, where M-core-packages had stood; M-core-packages,
M-doc-generator and M-web-framework, retired into it by the author's decisions 4 (2026-11-15) and 23
(2026-11-16), left the chain, their pages kept with a dated note and their names in
`docs/roadmap/names.md`; M-rebel-packages-manager entered at 78, before M-package-index, by
decision 4 and the order M-package-index's page took on 2026-11-17; M-package-index moved one down
to 79 and the thirteen scheduled rows from M-compared-languages on each moved one up, their order
kept, the table 92 long by a count over it, 76 rows `done`, 1 open and 15 `scheduled`. Then 1–77 done and
78–92 next since M-rebel-library closed on 2026-12-02, opening no row, the table 92 long by a count over it, 77
rows `done` and 15 `scheduled`; that close restated § Where we are's *76 of 93*, false since step 63a took the
table to 92 on 2026-11-19 without it, and this sentence's *in the order they closed*, which row 77 closing
before row 76 had made true only up to 75. `warrant` is why a milestone exists: **v1** (the self-hosting
finish line), **closure list** (design.md §1.0 — the compiler needs it), **§1.1**
(comprehension is the objective), or **scheduled, no warrant**.

**The cells hold no prose.** Who scheduled a milestone, which panel ratified it,
and why one overtook another are in `docs/roadmap/scheduling.md`.

| # | milestone | state | tag | journal | what it delivers · warrant |
|---|---|---|---|---|---|
| 1 | **M-day-zero** | done 2026-08-03 | `m0` | [000](docs/records/journal/000-setup.md) | git, workspace, four hand-written C targets |
| 2 | **M-token-stream** | done 2026-08-04 | `m1` | [001](docs/records/journal/001-lexer.md) | the lexer, and `--dump-tokens` |
| 3 | **M-syntax-tree** | done 2026-08-04 | `m2` | [002](docs/records/journal/002-parser.md) | parser, AST, the canonical formatter |
| 4 | **M-name-resolution** | done 2026-08-04 | `m3a` | [003](docs/records/journal/003-resolver.md) | scopes, no shadowing, order-free top level |
| 5 | **M-typed-frontend** | done 2026-08-04 | `m3` | [004](docs/records/journal/004-checker.md) | the frontend complete: names, types, errors as a product |
| 6 | **M-ir-lowering** | done 2026-08-04 | `m4` | [005](docs/records/journal/005-lowering.md) | desugaring, the three-address IR with basic blocks |
| 7 | **M-scalars-run** | done 2026-08-04 | `m5a` | [006](docs/records/journal/006-scalars-run.md) | the first native binary |
| 8 | **M-strings-ownership** | done 2026-08-05 | `m5b` | [007](docs/records/journal/007-strings-and-ownership.md) | `str` in C, and the ownership pass |
| 9 | **M-value-aggregates** | done 2026-08-10 | `m5c` | [008](docs/records/journal/008-aggregates.md) | records and variants by value, copy-on-write |
| 10 | **M-optional-map** | done 2026-08-10 | `m5d` | [009](docs/records/journal/009-the-map-and-the-fallible.md) | `T?` and `{K: V}` — the last two types |
| 11 | **M-generics-library** | done 2026-08-11 | `m6` | [010](docs/records/journal/010-sugar-tests-generics-library.md) | sugar, `heroes test`, generics, the library |
| 12 | **M-module-namespace** | done 2026-08-12 | `m8a` | [011](docs/records/journal/011-modules-the-namespace.md) | a program is many files |
| 13 | **M-ffi-ladder** | done 2026-08-12 | `m-ffi-ladder` | [012](docs/records/journal/012-the-ffi-ladder.md) | Heroes calls C; SQLite with no shim |
| 14 | **M-header-constants** | done 2026-08-12 | `m-header-constants` | [013](docs/records/journal/013-header-constants.md) | the number leaves the file |
| 15 | **M-literal-bases** | done 2026-08-12 | `m-literal-bases` | [014](docs/records/journal/014-literal-bases.md) | `0x` `0o` `0b`, the `_` separator |
| 16 | **M-sized-integers** | done 2026-08-12 | `m-sized-integers` | [015](docs/records/journal/015-sized-integers.md) | eight widths; `int` stops being a word |
| 17 | **M-program-corpus** | done 2026-08-13 | `m-program-corpus` | [016](docs/records/journal/016-the-program-corpus.md) | nine programs, six compiler defects, a CI |
| 18 | **M-binding-fidelity** | done 2026-08-14 | `m-binding-fidelity` | [017](docs/records/journal/017-binding-fidelity.md) | what an `extern` accepts |
| 19 | **M-struct-passing** | done 2026-08-15 | `m-struct-passing` | [018](docs/records/journal/018-struct-passing.md) | a struct crosses by value |
| 20 | **M-complete-structs** | done 2026-08-15 | `m-complete-structs` | [019](docs/records/journal/019-complete-structs.md) | every field form a C header can write |
| 21 | **M-selfhost-probe** | done 2026-08-15 | `m-selfhost-probe` | [020](docs/records/journal/020-selfhost-probe.md) | the lexer ported, to measure what was missing |
| 22 | **M-selfhost-port** | done 2026-08-17 | `m-selfhost-port` | [021](docs/records/journal/021-selfhost-port.md) | the compiler twice over, and one hash · **v1** |
| 23 | **M-selfhost-fixpoint** | done 2026-08-18 | `m-selfhost-fixpoint` | [022](docs/records/journal/022-selfhost-fixpoint.md) | the fixpoint and the seed · **v1** |
| 24 | **M-harness-port** | done 2026-08-18 | `m-harness-port` | [023](docs/records/journal/023-harness-port.md) | the net in Heroes · closure list |
| 25 | **M-bootstrap-archive** | done 2026-08-19 | `m-bootstrap-archive` | [024](docs/records/journal/024-bootstrap-archive.md) | the third language dies · v1's last clause (design.md:82) |
| 26 | **M-separate-compilation** | done 2026-08-26 | `m-separate-compilation` | [025](docs/records/journal/025-separate-compilation.md) | one `.c` per module, prototypes across TUs, the cache · closure list |
| 27 | **M-argv-execution** | done 2026-08-31 | `m-argv-execution` | [026](docs/records/journal/026-argv-execution.md) | the compiler runs programs by argument list, and the shell stops being the boundary |
| 28 | **M-package-layout** | done 2026-09-02 | `m-package-layout` | [027](docs/records/journal/027-package-layout.md) | `use` paths, the qualifier, `as`, and where a program's files live |
| 29 | **M-selfhost-nesting** | done 2026-09-02 | `m-selfhost-nesting` | [028](docs/records/journal/028-selfhost-nesting.md) | the compiler's own modules move into ten directories |
| 30 | **M-corpus-coverage** | done 2026-09-02 | `m-corpus-coverage` | [029](docs/records/journal/029-corpus-coverage.md) | every language form has a program that runs it |
| 31 | **M-documentation-site** | done 2026-09-02 | `m-documentation-site` | [030](docs/records/journal/030-documentation-site.md) | the site, anchored to programs that run |
| 32 | **M-robustness-guards** | done 2026-09-03 | `m-robustness-guards` | [031](docs/records/journal/031-robustness-guards.md) | the guards that shut the holes §1.12 named: `@` on an immutable, the stack, the C pointer verdict, the harness scratch · §1.12 |
| 33 | **M-corpus-depth** | done 2026-09-04 | `m-corpus-depth` | [032](docs/records/journal/032-corpus-depth.md) | the rung between a program and the compiler: nine programs, and half of every frame · **§1.1** |
| 34 | **M-c-callbacks** | done 2026-09-05 | `m-c-callbacks` | [033](docs/records/journal/033-c-callbacks.md) | a Heroes function reaches a C callback parameter, and a foreign thread is refused by name rather than left to corrupt · **§1.11**, **§1.12** |
| 35 | **M-isolated-threads** | done 2026-09-06 | `m-isolated-threads` | [034](docs/records/journal/034-isolated-threads.md) | Part 7.13 concurrency: three of four measured corruption classes closed, and the door was in the checker |
| 36 | **M-thread-stacks** | done 2026-09-06 | `m-thread-stacks` | [035](docs/records/journal/035-thread-stacks.md) | the guard speaks on every thread, and a worker's floor is the thread that ran `main` · **§1.12**
| 37 | **M-declared-freer** | done 2026-09-07 | `m-declared-freer` | [036](docs/records/journal/036-declared-freer.md) | `owned <C function>`: the string C hands you is freed by the name its own declaration gives · **§1.12**
| 38 | **M-open-repository** | done 2026-09-08 | `m-open-repository` | [037](docs/records/journal/037-open-repository.md) | the repository opens, and every page that says it is shut stops saying so · CLAUDE.md §14
| 39 | **M-discard-refusal** | done 2026-09-08 | `m-discard-refusal` | [038](docs/records/journal/038-discard-refusal.md) | `_ =` on a fallible value becomes a compile error, in two positions and not three · **§1.1**
| 40 | **M-closures-verdict** | done 2026-09-08 | `m-closures-verdict` | [039](docs/records/journal/039-closures-verdict.md) | the ruling on Part 7 items 1 and 12: both refused, closures to Part 6 and inline blocks left unplaced · **§1.1**
| 41 | **M-cstr-lifetime** | done 2026-09-09 | `m-cstr-lifetime` | [040](docs/records/journal/040-cstr-lifetime.md) | a `cstr` may not outlive the `str` it was lent from: three positional clauses, 0 of 638 files moved. **The tag came later than the close, at the author's word on 2026-09-09**: this milestone shipped with defect 024 open by panel 122 R5's design, the lend C RETAINS, and `records/tagged` reads the newest tag's own commit for clean lists, so the tag stands on the commit that ratified panel 125, the first where every list this milestone left open is clean; the tag's own message says so · **§1.12**
| 42 | **M-held-bytes** | done 2026-09-09 | `m-held-bytes` | [041](docs/records/journal/041-held-bytes.md) | §4.19's FOURTH case: `x: cstr @ s.lease()` is a COPY C may read until `end_lease(@x)`. Two sittings, four refused rules, one capability; defect 024 CLOSED with its limit named, and the first tag since 2026-09-08 because the list is clean · **§1.12**
| 43 | **M-interpolation-verdict** | done 2026-09-09 | `m-interpolation-verdict` | [042](docs/records/journal/042-interpolation-verdict.md) | the ruling on design.md Part 7 item 7: string interpolation ENTERS as `f"line {n}: {word}"`, three counts and one sitting, the spelling the author's; closed with the verdict and not the form, as it was named to · **§1.1** |
| 44 | **M-interpolated-strings** | done 2026-09-09 | `m-interpolated-strings` | [043](docs/records/journal/043-interpolated-strings.md) | `f"line {n}: {word}"`: one token kind, one AST node, three helper modules, four decided ceilings moved by their measured lines, the spec at +138 real with R6's two sentences, and `heroes mutate` reaching the holes · **§1.1**
| 45 | **M-anchored-spec** | done 2026-09-11 | `m-anchored-spec` | [044](docs/records/journal/044-anchored-spec.md) | the specification takes the shape of a Report: thirteen numbered sections in reference order, one home per rule, the numbers as the citation anchors, two checks that keep the form, 81 citations converted, and the site's page copying the text in one click · **§1.6** |
| 46 | **M-labelled-builtins** | done 2026-09-11 | `m-labelled-builtins` | [045](docs/records/journal/045-labelled-builtins.md) | defect 025 repaired: the same-typed-argument rule reaches the two built-ins it did not, both halves of it, 1022 call sites relabelled, and the classic argument inversion drops from 367 survivors to 75 with the swapped `fail(` at zero · **§1.2** |
| 47 | **M-positional-values** | done 2026-09-11 | `m-positional-values` | [046](docs/records/journal/046-positional-values.md) | defect 026 narrowed: a label at a call through a function value is refused, the note stops prescribing the hole in silence, and `spec § 3` says the call is positional — a sentence vetoed as false at the ballot that the refusal made true · **§1.2** |
| 48 | **M-labelled-types** | done 2026-09-11 | `m-labelled-types` | [047](docs/records/journal/047-labelled-types.md) | defect 026 repaired: a function type names the parameters that can be confused, the names are part of its identity, and the classic inversion through a function value goes from 17% to 100% — at 432 lines against a condition of about 150, which is the sitting's own headline · **§1.2** |
| 49 | **M-named-callbacks** | done 2026-09-11 | `m-named-callbacks` | [048](docs/records/journal/048-named-callbacks.md) | the role inversion through a generic callback, closed at 7 of 7 against a cheaper reading's 2 of 7: `fold`'s type names its accumulator and its element, and a function handed to it names them the same way — a naming mandate the author chose over the sitting's own recommendation, with both numbers in front of them · **§1.2** |
| 50 | **M-rotated-records** | done 2026-09-12 | `m-rotated-records` | [049](docs/records/journal/049-rotated-records.md) | the records become directories, one entry per file and one milestone per file, and the file that held each stays behind as a map so every citation still resolves · CLAUDE.md §14 |
| 51 | **M-stated-grammar** | done 2026-09-12 | `m-stated-grammar` | [050](docs/records/journal/050-stated-grammar.md) | every syntactic form stated once, in Wirth's notation, inside the specification beside the prose that governs it, and `heroes grammar` for the half the compiler can print from its own tables · **§1.1** |
| 52 | **M-reflection-verdict** | done 2026-09-12 | `m-reflection-verdict` | [051](docs/records/journal/051-reflection-verdict.md) | reflection refused at run time and as a general tag; a field's name becomes a name the checker resolves · **scheduled, no warrant** |
| 53 | **M-declared-thresholds** | done 2026-09-12 | `m-declared-thresholds` | [052](docs/records/journal/052-declared-thresholds.md) | every ceiling and floor says which way it may move, and something notices when it should have moved and did not · **§1.1** |
| 54 | **M-deferral-ledger** | done 2026-09-13 | `m-deferral-ledger`, taken 2026-09-13 once all three defects closed | [053](docs/records/journal/053-deferral-ledger.md) | every Part 7 item with no milestone gets a dated verdict or a return condition, and Part 8's homeless warts with it · nine sittings, and **nine times the item's stated reason was measured false or expired before its verdict could be written** · five refused to Part 6 with falsifiers, two deferred again with conditions somebody can check · coverage refused as Part 6's **first row whose subject is a tool** · wart 8 rewritten because the cost is in the **spelling**: the same push is 0.02 s at a million through a plain name or a lent field, and 11.51 s at fifty thousand through a field in place |
| 55 | **M-handle-verdict** | done 2026-09-14 | `m-handle-verdict` | [054](docs/records/journal/054-handle-verdict.md) | the ruling on telling one C handle from another, and three defects that were one question · **§1.12**, defects 029, 030, 031 |
| 56 | **M-cleanup-verdict** | done 2026-09-14 | `m-cleanup-verdict` | [055](docs/records/journal/055-cleanup-verdict.md) | the ruling on a scope-bound release for a C handle: a releaser keyed on the TYPE refused to Part 6, because ownership is a property of the CALL · a decision, not a feature |
| 57 | **M-marked-acquisition** | done 2026-09-14 | `m-marked-acquisition` | [056](docs/records/journal/056-marked-acquisition.md) | the mark goes where the obligation is CREATED — on the acquiring call — so a C handle nobody releases stops being silent · panel 147 R4, **§1.12** |
| 58 | **M-check-completeness** | done 2026-09-17 | `m-check-completeness` | [057](docs/records/journal/057-check-completeness.md) | ten defects the hunt turned up, closed — and three were not what their own entry said · scheduled, no warrant |
| 59 | **M-arm-platform** | done 2026-09-18 | `m-arm-platform` | [058](docs/records/journal/058-arm-platform.md) | the fourth real machine: arm64 Linux, where a container runs and where `char` is unsigned · **§1.12** |
| 60 | **M-readable-bytes** | done 2026-09-18 | `m-readable-bytes` | [059](docs/records/journal/059-readable-bytes.md) | a C byte buffer becomes text a program can print: the inbound direction `str` has never had · **§1.11** |
| 61 | **M-declared-extents** | done 2026-09-21 | `m-declared-extents` | [060](docs/records/journal/060-declared-extents.md) | how far C may read through a lent address, and what becomes of the pointer afterwards: `counted_by` declares the extent and the emitter checks it against the field's own `sizeof` in C; then the author flipped the default, so a C parameter is taken to KEEP what it is handed and a lend reaches only one declared `lent`; and where no word can reach — C frees the bytes from a callback, or from a later call with no pointer at all — the runtime names the leases that were live. **Seven defects, all closed** · **§1.12**, **§4.19** |
| 62 | **M-agreed-retention** | done 2026-09-28 | `m-agreed-retention` | [061](docs/records/journal/061-agreed-retention.md) | one C function, one story about who frees what it is handed: two modules may declare it with contradictory retention marks and the compiler takes both; one declaration cannot carry a contract chosen per call, which is `sqlite3_bind_text`'s three modes; and nothing says a pointer C made is C's to free once. Opened at M-declared-extents's close, because its four carried items had no home a reader would look in · **§1.11**, **§4.19** |
| 63 | **M-inferred-cell** | done 2026-10-10 | `m-inferred-cell`, deleted 2026-10-11 and placed again the same day on `eeb23937` | [062](docs/records/journal/062-inferred-cell.md) | a mutable cell declared by its own symbol, `@=`, and typed by its value as a binding is; a cell nothing re-binds refused with a certain fix; the tree rewritten through the compiler's own fix. Panel 209, ratified 2026-10-10; four steps in one lane the same day |
| 64 | **M-issue-files** | done 2026-10-12 | `m-issue-files` | [063](docs/records/journal/063-issue-files.md) | every item this project tracks is one GitHub issue: one file each of `issues/` first, a card on each, then 2,029 issues imported in the order they were born with their own days, then GitHub alone and the folder out of the tree. Opened 2026-10-04 by author instruction, ahead of every scheduled row because the lists it replaces are where every other milestone's work is filed |
| 65 | **M-typed-inspection** | done 2026-10-13 | `m-typed-inspection` | [064](docs/records/journal/064-typed-inspection.md) | a stopped program shows Heroes values: the frame lists the author's bindings alone, the emitter declaring what it invented `nodebug`, and one fixed formatter, `editors/lldb/heroes_lldb.py`, which the editor loads, shows a record, a `str`, a `[T]`, a `{K: V}`, a `T?`'s live arm and a variant's case in Heroes' syntax; the names keep their C prefix, refused in the emitted C by panel 213's two vetoes and kept by the author's answer of 2026-10-14 on its issue 2037 · scheduled, no warrant |
| 66 | **M-buildable-structs** | done 2026-10-17 | `m-buildable-structs` | [065](docs/records/journal/065-buildable-structs.md) | a C struct with long arrays is built by naming the fields that matter and ending with `rest: zero`. Panel 178 counted 42 public structs on Darwin with an array longer than 8, and panel 194's recount 33 and 27 on the two Linux legs, where the repository has none; a five-field `utsname` needed 1280 literal zeros until `rest: zero` landed in batch 13 (panel 164) · **§1.11**, **§1.12** |
| 67 | **M-bounded-seed** | done 2026-10-17 | `m-bounded-seed` | [066](docs/records/journal/066-bounded-seed.md) | the seed bounded in shape and in rhythm: its re-anchoring `#line`s joined to their anchors, refreshed only when the two-stage build needs it and at each release, every program carrying the key of what it was compiled from, and kept in the history at every tag, the history rewritten once and announced · scheduled, no warrant |
| 68 | **M-readonly-lend** | done 2026-10-18 | `m-readonly-lend` | [067](docs/records/journal/067-readonly-lend.md) | a function reads the caller's place without claiming to change it: `lent` on a parameter, C's `const T *` bound read-only, and beside it an `@` of the same place and a read-only lend past a variadic prototype refused · **§1.1**, **§1.11** |
| 69 | **M-witnessed-seed** | done 2026-10-18 | `m-witnessed-seed` | [068](docs/records/journal/068-witnessed-seed.md) | the seed witnessed by a second implementation: the archived Rust bootstrap rebuilt and agreeing with the seed at its tag, a gcc leg beside clang, every seed since the archive rebuilt from the one before it, 39 of 39, and every refresh since naming its route for the CI; then the bootstrap out of the tree, kept at its tag · scheduled, no warrant |
| 70 | **M-thesis-harness** | done 2026-10-24 | `m-thesis-harness` | [069](docs/records/journal/069-thesis-harness.md) | Part 11's metrics 2 and 4 run for the first time, as a Heroes program: forty held-out tasks sealed and a prediction pushed before the run, the primary inconclusive at +0.0 points with no discordant pair, the strict arm paying at turn 1 and level by turn 3 · **§1.1** |
| 71 | **M-rechecked-issues** | done 2026-10-25 | `m-rechecked-issues` | [070](docs/records/journal/070-rechecked-issues.md) | every open issue re-checked against the tree: closed with the commit that settled it, closed with the reason it no longer applies, repaired, or re-homed on a row still to come · scheduled, no warrant |
| 72 | **M-panic-location** | done 2026-10-26 | `m-panic-location` | [071](docs/records/journal/071-panic-location.md) | an abort a program raises names its file, line, column and function, an `assert` on any value shows both sides, and no program's text forges a report · **§1.12** |
| 73 | **M-generated-programs** | done 2026-10-29 | `m-generated-programs` | [072](docs/records/journal/072-generated-programs.md) | programs nobody wrote: a generator that composes valid Heroes and knows the answer before the compiler is asked, five oracles over every program, a reducer, and the sample in the net · **§1.12** |
| 74 | **M-compatibility-promise** | done 2026-10-30 | `m-compatibility-promise` | [073](docs/records/journal/073-compatibility-promise.md) | the paragraph `1.0.0` rests on, and the suite that makes a broken promise red · CLAUDE.md §14 |
| 75 | **M-latency-ceiling** | done 2026-11-01 | `m-latency-ceiling` | [074](docs/records/journal/074-latency-ceiling.md) | a latency the compiler may not lose without a decision: three clocks timed on a still machine at every close by `tests/harness/latency.hero`, a ledger row per close, decision 2282's level and floor of effect; task 2279's 2.0 % found and given back; the incremental frontend its return condition · CLAUDE.md § Verification |
| 76 | **M-rebel-library** | done 2026-12-02 | `m-rebel-library` | [076](docs/records/journal/076-rebel-library.md) | Rebel, the non-standard standard library: a package a program takes or leaves, complete in the areas it covers, written from scratch in Heroes, the compiler and its examples using none; `heroes doc`, and `core` removed |
| 77 | **M-package-manager** | done 2026-11-09 | `m-package-manager` | [075](docs/records/journal/075-package-manager.md) | dependencies named by an alias, `use <json>/…`, which the program's catalogue resolves to an index or git with their fingerprints, fetched by `heroes add` and `heroes fetch` over C; bindings instead of a standard library |
| 78 | **M-rebel-packages-manager** | scheduled | — | — | the package manager written with Rebel, its interface unchanged, the one part of the compiler's tools that takes the library (feature 2315) · scheduled, no warrant |
| 79 | **M-package-index** | scheduled | — | — | the index a Heroes package is published to and fetched from, beside git, as `pip install` reads PyPI · scheduled, no warrant |
| 80 | **M-compared-languages** | scheduled | — | — | the same tasks written by a model in Heroes, Go, Rust, C and Zig, scored on hidden tests, turns and silent failures, the prediction registered before the first run · scheduled, no warrant |
| 81 | **M-deployable-binary** | scheduled | — | — | what the machine that RUNS a Heroes program needs, on the three platforms, and which `-O` a shipped artifact carries |
| 82 | **M-standalone-compiler** | scheduled | — | — | `heroes` needing nothing else installed: a C compiler and a linker inside it, and what each platform's C library needs beside it · scheduled, no warrant |
| 83 | **M-install-channels** | scheduled | — | — | a Homebrew tap, winget, a Nix flake, a Docker image, all built from the seed and pinned to a `v*` release tag; the version scheme itself was decided ahead, 2026-09-07 |
| 84 | **M-online-compiler** | scheduled | — | — | the compiler reached without installing anything: the site's visitor writes Heroes and gets its answer · scheduled, no warrant |
| 85 | **M-lsp-server** | scheduled | — | — | `heroes lsp` |
| 86 | **M-vscode-extension** | scheduled | — | — | the extension, complete |
| 87 | **M-publication-gate** | scheduled | — | — | the last gate before anything goes outward · CLAUDE.md §14 |
| 88 | **M-launch-posts** | scheduled | — | — | the first posts, each with the numbers its command produced, after the first hour a stranger spends was tried · scheduled, no warrant |
| 89 | **M-microcontroller-verdict** | scheduled | — | — | the ruling on a Heroes program running on a microcontroller under an RTOS, RISC-V first; the two facts a 32-bit build refuses today are its brief · **§1.12**, Part 2 |
| 90 | **M-qbe-backend** | scheduled | — | — | Part 7 item 15 — the proof that the IR is not C in disguise |
| 91 | **M-journey-book** | scheduled | — | — | the journey — how this language came to be |
| 92 | **M-guide-book** | scheduled | — | — | the guide, as a book you would find in a shop · **§1.1** |

Three closed milestones have no tag of their own because they were parents or
sub-steps: **M-checker-core**, **M-data-declarations** and **M-rich-diagnostics**
landed inside `m3`, and **M-native-backend** was the parent of the four backend
milestones and was never tagged. § The names carries them.

`git tag --list --sort=creatordate` gives the same chronology from git itself.
