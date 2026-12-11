# Panel 271, completeness critic, first pass: the briefs before any seat

Started 2026-12-11 01:01 CET (`date` read 01:01:41). Every check below was run in the frozen worktree
`.claude/worktrees/panel-271` (HEAD `792b884f2`) unless it says otherwise. Verdicts: **verified** (the command),
**FALSE** (the command and what it printed), **unverifiable** (why). Written as I go; the summary is at the end.

## Checks

### The frozen tree and the compiler (00-shared.md § The sitting)

- `792b884f2` = `origin/main` = `main` = HEAD, author date 2026-12-10 22:46:33 +0100: **verified**
  (`git rev-parse HEAD origin/main main`, `git log -1 --format='%H %ad' --date=iso`).
- `./heroes` a byte copy of `round-274/heroes`, sha256 `8e60f465...2f84331f` both: **verified** (`cmp`, `shasum -a 256`).
  `heroes 0.7.0`, `sources 0d8e35f037428249`: **verified** (`./heroes --version`). And the key is the tree's:
  **verified** (`provenance.tree_sources` of the worktree printed `0d8e35f037428249`), which the brief did not say.
- Apple clang 21.0.0, arm64, page 16,384: **verified** (`clang --version`, `uname -m`, `pagesize`).
- The issues' labels, milestone and comment counts (2298: 6, last 2026-12-09; 2358: 2, last 2026-12-07; 3006: 1,
  2026-12-07): **verified** (`gh issue view <n> --json labels,milestone,comments`; read only).
- Panel 268's file line 12 names M-homed-issues: **verified** (`sed -n 12p`; *on* ends line 11).
  *"so the milestone's panel gate was asked"*: **an inference**, the connective is *so*; the record of the asking is
  not cited. The triage (`triage-homed.md` § Sittings) says the same from panels 268 and 269 having sat. Low stakes,
  but it should say where the asking stands or say *inferred*.
- **FALSE as written**: *"two of them edit `spec/heroes-spec.md`"*. The brief's own proposal puts a spec diff on
  all three (2298's (S) or (M) at § 13:497 and (M) at § 4:164; 3006 at § 13:438; 2358 at § 13:464). The sentence
  is the triage's (written before 2298 had a spec candidate). Repair: *"each may edit the spec"*.

### The spec lines (00-shared.md § The proposal, question 1(c), 3006)

- § 4:164 is `Param = "@" ident ":" Type | ident ":" Type [ "lent" ] .`: **verified** (`sed -n 164p`; § 4 runs 130-167
  by `grep -n '^## '`).
- § 13:464, § 13:497, § 9:341 as quoted: **verified** (`sed -n`). § 13:489-492 holds *"mark the parameter `@` and the
  value does not survive the call"* across 491-492: **verified**.
- `grep -n 'one function' spec/heroes-spec.md`: no line, exit 1: **verified**; `grep -i 'at a time'`: no line either.
- `grep -n -i stack`: lines 341, 393, 438 alone: **verified**; 393 is § 11 (`spawn_sized`), 341 § 9, 438 § 13.
- Lines 393 and 438 are 3,288 and 3,265 characters, the only two over 1,500: **verified** (`awk 'length > 1500'`).
- The four variant diffs under `blind/variants/` match the brief's quoted diffs: **verified** by reading both.

### The counts (00-shared.md § The proposal; spec-warden.md items 2 and 3)

- Spec today 11,066 cl100k_base / 10,879 legacy, real 14,553 `claude-opus-5` 2026-12-08, headroom 1,831, FFI floor
  60: **verified** (`./heroes measure spec/heroes-spec.md`). *"not withheld, which pinned.hero's head says happens
  where its digest does not match"*: **verified** (`compiler/measure/pinned.hero:44-45`).
- `271-blind/inputs/spec-now.md` `cmp` equal to the frozen spec, sha256 `23a70a8b...5fa2d5d`: **verified**.
  Each `variants/spec-*.diff` is exactly `diff spec-now.md spec-<v>.md`: **verified** (the hunks compared).
- The deltas, `./heroes measure ../271-blind/inputs/spec-<v>.md` (run from the frozen root; from `inputs/` it exits on
  the missing `vendor/tokenizers/`): 1B 11,095 / 10,908 (+29 / +29), 1C 11,114 / 10,927 (+48 / +48), 2B 11,133 /
  10,943 (+67 / +64), 3B 11,039 / 10,851 (-27 / -28): **verified**, all four.
- *"`measure --refresh` refuses any other path"*: **verified** for every path but `CLAUDE.md`, which it also takes
  (`pinned.hero:106-112`, its test at 138-148). Harmless.
- **FALSE**: spec-warden.md, *"at most eight in all, the count your seat used at panels 263 and 270"*. Panel 263's
  warden made **one** (`263-reports/spec-warden.md:6` and `:26`, *"the one paid request, 11:23:45"*; `:314`, *"the one
  paid request made"*); panel 270's made **five** (`270-reports/spec-warden.md:87`, *"Five requests to `count_tokens`
  in all"*). Neither is eight and their sum is six. Eight may still be the right cap (four diffs, c2, a shorter 3006
  sentence, a § 9 placement, a 2358 replacement word), but it must be justified by this sitting's candidates, not by
  a count that was not used.

### 2298's reproducers (00-shared.md § What the tree does today), re-run at 01:05-01:08 in a copy under the scratchpad (load 7.98 at 01:05, `uptime`; no timing taken)

- `heroes check direct.hero`: exit 1, `error[handle_used_after_end]` at `direct.hero:10:25`, second note *"this is
  decided one function at a time ... inside a helper is the runtime's to stop, before C"*: **verified**.
- `u1`: check exit 0; run exit 134, `at <slots>/slot.hero:11:12, in slot.value`, `called from 0x100033467, in
  h_1slotsslot_value`, `called from u1.hero:6, in u1.main`; `./u1` names `called from 0x10004a047, in u1.main`:
  **verified**, addresses identical. `u2`: prints `7`, exit 0: **verified**. `u3`: exit 134, `called from u3.hero:6`:
  **verified**. `leak`: prints `7`, exit 134, one frame `1 taken at <slots>/slot.hero:8:12, in slot.open`: **verified**.
- **Framing to repair, the "middle frame"**: `h_1slotsslot_value` is **`slot.value` itself**, by its C name
  (`heroes build u1.hero --emit-c`, line 270: `int64_t h_1slotsslot_value(Slot * h0_s) {`). So the line is not a
  middle frame between the package and the program; it is the top frame's own function named a second time, by
  address, after the stop's place already named it by line. The brief's question to the compiler-engineer stands,
  but should say this. **And it may be new**: the issue's comment of 2026-12-07, at `7706806e5`, quoted the same
  shape as `at <slots>/slot.hero:14:12, in slot.value`, then `called from main.hero:6, in main.main`, with no such
  frame. Whether that comment elided it or it appeared since is **unrun** (a compiler built at `7706806e5` settles
  it; see below if I ran it).
- The header is *"`tests/golden/run/abort-handle-given-back-twice.h` reworded"*: the file exists (`ls`); the rewording
  was not compared (not a premise any seat rests on).

### Where the reproducers live, and which suite walks them (the coordinator's question)

- `git ls-files docs/panel | grep -c heroes.packages`: 0, so `reproducer/2358/fetched/heroes.packages/` would be the
  first under `docs/panel/`: **verified**. But 187 tracked files already stand under a `heroes.packages/` folder
  elsewhere (`git ls-files | grep -c 'heroes.packages/'`), e.g. defect 2351's own case under
  `tests/golden/unsupported/`, so the shape is not new to the tree.
- **No suite of the four walks it**: `records` reads every tracked file but `project_walk` leaves out any path with
  a folder named `heroes.packages` (`tests/harness/suite_records.hero:2112-2121`, `placed_trees.within`); `unseen`
  the same by `exempt` (`suite_unseen.hero:394-396`); `canonical` walks only its `SOURCE_DIRS`, none under `docs/`
  (`suite_canonical.hero:97-108`), and exempts placed trees anyway (`:148`); `probe`'s roots are `compiler`, `tests`
  and `examples` (`suite_probe.hero:270-284`). `corpus` walks `examples` alone (`suite_corpus.hero:58`). The one
  consequence: once committed, `kbd.hero` and `keys.h` under it are held by **no** suite, `unseen` included (an
  invisible character there would pass). The rest of `271-briefs/` is read by `records` and `unseen` as any
  `docs/panel/` file is (1,238 `.hero` files are tracked under `docs/panel/` already).
- **A finding the prep did not ask: the commit of the briefs will be REFUSED as they stand.** `blind/t1/slot-C.hero`
  (arm C, written in the proposed `consumes` syntax) does not parse today: `./heroes fmt` exits 1,
  `error[expected_params_close]` at 13:25 and 20:24. The commit guard asks `fmt` of every `.hero` a commit carries,
  with no exemption for `docs/` (`.claude/hooks/staged.py:96-183`, called from `guard_bash.py:957`), and refuses
  *"does not parse"*. The precedent is a `.hero.txt` name (`docs/panel/186-briefs/blind-3/program.hero.txt` and four
  more under `186-briefs/probes/`). Every other `.hero` of the 25 under `271-briefs/` parses and is canonical
  (`./heroes fmt <f>` compared with the file). Nothing under `271-briefs/` is ignored (`git check-ignore --stdin`:
  none; 61 files, as the prep said).

### A correction of my own, and the same fault in the prep

- From 01:04 to 01:12 I wrote my copies of the reproducers under the session's scratchpad,
  `/private/tmp/claude-501/s/883491702207/scratchpad/critic/`, which is **outside the repository's root**, against
  CLAUDE.md § Hard stops and my brief. Moved whole into `.claude/worktrees/271-critic-scratch/` (ignored,
  `git check-ignore -v`: `.gitignore:34`) and nothing left there (`ls`: no such file).
- **The prep did the same**: its report's § Files written names *"Scratch, outside the tree's records:
  `/private/tmp/claude-501/s/883491702207/scratchpad/` (`t1key/`, `r2298/`, `r2358/`, `r3006/`, `t3key/`, `p263prog/`,
  `p270x/`, `tools/make_variants.py`, the issues' JSON)"*, which the shared brief's own rule (*"No file outside the
  repository's root"*) forbids the seats. The coordinator should move or remove those folders (they are the prep's
  work, so not mine to delete) and the shared brief's measurements' provenance should name where they now stand,
  since `tools/make_variants.py` is the script that *"asserts each edit applies once"*.

### 2358's reproducers and the code that did not move (re-run 01:09-01:11, in `.claude/worktrees/271-critic-scratch/`)

- Defect 2351's case, copied and built: exit 1, four `error[ffi_constant_type]`, `PK_HALF` (a float), `PK_GREEN` (an
  enumerator), `PK_MINDIV` and `PK_OBJECT` (both *"not an integer constant expression ... [-Werror,-Wgnu-folding-constant]"*):
  **verified**. `own/`: exit 0, `0.5`, `7`, `8`, `1099511627779`: **verified**. **Precision**: `own/main.hero` binds
  `PK_HALF`, `PK_RED`, `PK_GREEN` and `PK_FINE`, never `PK_MINDIV` nor `PK_OBJECT`, so *"the same header bound in a
  program's own module"* shows two of the four refusals lifted by the probe, and says nothing of what the probe does
  with the two that must stay refused. The seats should not read the four-against-four as like for like.
- `viapath/`: `66 256 0.25 6 200`, exit 0; `fetched/`: exit 1, four errors at `kbd.hero:2`, `:3`, `:4`, `:11`, the
  record's *"it is a record, which no enumerator holds"*, `:5` accepted: **verified**. `viapath/kbd/` and the placed
  tree are byte-equal, and the two `main.hero` too (`diff -r`).
- `git diff --stat 7706806e5 792b884f2`: `value_fetched`, `constant_dump`, `enumerator_value` unchanged; `value_ask.hero`
  29 and `value_run.hero` 6; `compiler/check/moved*.hero` and `runtime/parts/alloc.c` unchanged: **verified**. Not said
  by the brief and worth a seat's knowing: over the same range `runtime/parts/calls.c` (4 lines, `hero_stack_word`),
  `cbstack.c` (6), `stack.c` (474) and `spec/heroes-spec.md` (lines 108 and 467, defect 3182 / panel 269) **did** move,
  so the issue comment of 2026-12-07 that *"the spec has not moved since 98566c1ff"* no longer holds at the frozen tree.
- The blind task 3's files are the fetched reproducer byte for byte (`diff`): **verified**. Task 3 tells the reader
  *"`heroes fetch` has placed version 1.0.0"*; it was placed by hand (00-shared.md says so). The build checks the sum
  either way, so the premise is harmless, but it is a fiction the sitting's record should name.

### 3006's reproducers (re-run once each at 01:08, load 5.42, default build)

- `c1`: exit 134, *"... while 255 callbacks C called have not returned, 255 stacks ... holding 1073725440 bytes of
  it, and a stack for a callback C called asked for 4210688 bytes of it"*: **verified**. `c2` `held 200` exit 0,
  `c3` `held 1000` exit 0, `c3big2` exit 134 at 13107, *"asked for 81920 bytes"*: **verified**. `-O0` three runs,
  `-O2` one, and `c3` at 10000: carried, not re-run. Arithmetic: 255 x 4,210,688 = 13107 x 81,920 = 1,073,725,440:
  **verified**.
- `c1.hero` and `park.h` `cmp` equal to `263-briefs/blind/programs.tar.xz`'s `programs/q7.hero` and `park.h`:
  **verified** (extracted into my scratch). The blind `t1`, `t2`, `t3` files equal the reproducers (`diff`), but
  `slot-C.hero`, which differs from `slot-A.hero` on lines 13 and 20 alone (`close` and `shut` marked): **verified**.
- `pagesize` 16,384 here; `heroes-linux-arm64:latest` reads `getconf PAGESIZE` 4096, `aarch64`, clang 22.1.8:
  **verified** (`docker run --rm`).
- **The 16 KiB is not unexplained; the code states it**, in lines the brief did not cite. A held stack is counted at
  *"its usable size and its record's page, its guards not"* (`cbstack.c:74-76`, again at `:1342-1345` and `:1119`),
  and `hero_cb_map` computes `size = (want + page - 1) & ~(page - 1)` and `counted = size + page`
  (`cbstack.c:1484-1498`), `page` being `hero_page_size()`. So 4,210,688 = the room rounded up to a page + one page,
  and on a 4 KiB-page Linux the predicted counts are about 4 MiB + 4 KiB and 64 KiB + 4 KiB (a prediction from the
  code, **unrun** there). *"says nothing of 16 KiB"* is true of the two ranges cited and misleads as a description of
  the code; question 4's *"the 16 KiB measured above the room"* should say it is the record's page.
- **And the two ranges the brief cites disagree with each other**, which the brief does not say: the head,
  `cbstack.c:25-27`, says *"the thread's own stack's size, a known range's (`makecontext`'s)"*, a whole range's size;
  `:953-962` says *"the room the callback had on the stack C entered it on, C's stack pointer where it called less the
  lowest byte of that stack's known range ... (panel 263's R17 ...: sized as the range's whole size until then"*, and
  `hero_cb_size_wanted` (`:1475-1482`) computes `here - lo`, the room left. So the head comment is stale since R17,
  the candidate sentence's *"the room left"* follows the code, and the issue's comment of 2026-12-07 quoted the stale
  head as *"the rule the text would state"*. A seat that quotes `:22-27` as the rule quotes the old rule. (Probably a
  comment defect to file, `adjacent`; the coordinator's call.)

### The compiler each seat is told to build (00-shared.md § Rules for every seat; ffi-pragmatist.md; spec-warden.md)

- **FALSE premise, and the one most likely to cost a seat its afternoon**: *"Build your compiler there from the seed
  ... and stage 2 where you change `compiler/`"*, and the ffi-pragmatist's and spec-warden's *"build its compiler from
  the seed there"*, assume a seed-built compiler is the frozen tree's. It is not: the tree's own `heroes-from-seed`
  reads `sources 6a6f271f7d98b0d9` against the tree's `0d8e35f037428249` (`./heroes-from-seed --version`;
  `provenance.tree_sources`). The seed was last refreshed at `604f28486` (2026-12-06, `git log -1 -- seed/heroes.c`),
  and **77 commits have touched `compiler/` since** (`git rev-list --count 604f28486..HEAD -- compiler/`), among them
  the `value_ask.hero` and `value_run.hero` changes question 3 rests on (`a80916df4` and `b6da33a13` of toolchain-open, and `94a42faf7` and `d802ff9df` of round 268, by `git log 604f28486..HEAD -- compiler/cli/value_ask.hero compiler/cli/value_run.hero`)
  and defect 3182's nullptr check. And `compiler/library_source.hero` moved twice since the refresh (`0baca4205`,
  `f9241764d`), so by `.claude/rules/verification.md`'s correction of 2026-12-10 stage 2 is not the tree's either:
  **stage 3 is** (inferred from that rule and the two commits; stage 2's key **unrun** by me). The compiler-engineer's
  brief states the stage-3 condition but as a condition; it holds. Repair: every seat builds to stage 3 and reads
  `--version` against `0d8e35f037428249` before any run, or takes a byte copy of the frozen `heroes` (key verified
  equal to the tree's) into its own copy. Otherwise the ffi-pragmatist's 2358 runs and the warden's `measure` run on
  a compiler the shared brief's measurements did not use.

### Question 2's premises

- *"Windows, where panel 253's R5 found no walk"*: **true of R5's day, stale as a premise**. R5 read `stack.c:858`,
  no walk (253's file, lines 781-782); today `runtime/parts/calls.c:68-80` says *"ON WINDOWS the walk is the system's,
  `RtlCaptureStackBackTrace`"*, frames named from the PDB by `parts/pdb.c`, and `:530-585` walks across the callback
  stacks with `RtlVirtualUnwind`. So route (W) has a Windows arm to price, not an absence to note; lane b37-check's
  *"no Windows arm"* (the issue's comment of 2026-11-14) is stale for the same reason.
- *"(T) a narrowed thread-local place of the program's last call into a package (lane b37-check's comment)"*: the
  comment says only *"or a narrowed thread-local store"*; *"of the program's last call into a package"* is the
  brief's gloss. It is also **panel 253's own conservative route (B)**, *"naming only the program's call into a
  package (B); refused as less complete"* (253's file, lines 798-799), which the brief does not name; the sitting
  should know (T) was weighed once, for aborts.
- *"3,245 calls against 791 abort sites"*: **verified** as 253's text (line 799-800); unrun here, as the brief says.
- Panel 253's R5 required the walk to *"start at the aborting frame"* (line 791). That is why `slot.value` appears
  twice in `u1`'s abort (above): the frame the stop already names by its place is now walked too. Whether its
  unresolved address under `heroes run` is R5 as ruled or a defect remains the compiler-engineer's question.

### Question 3's premises

- Panel 235 R9 C5 at 496-501 and 685-688, the conservative alternative at 818-820: **verified** (`sed -n`). Panel
  244 § Disagreements opens at 135, its C5 bullet at 137-142, § Left open's question at 171: **verified**. 244's
  ffi-pragmatist § 1.5 at line 96, its flags (`-isystem`, the three `-Werror=` words, `-fsyntax-only`) and *"neither
  needs a value printed, since the build itself emits the C name"*: **verified** (lines 99-101, 119). The value_ask
  and value_c2 heads name panels 216 and 218: **verified**. Defect 2109's four files exist: **verified** (`ls`).
- `clang_floor.hero:25` the floor 18, `:28-29` 18.1.3 the CI's Ubuntu leg: **verified**.
- **No clang 18 is on this Mac or in its images**: `heroes-linux-arm64:latest` and `heroes-linux:latest` read Debian
  clang 22.1.8, `heroes-linux-gtk:arm64` **19.1.7** (`docker run --rm <img> clang --version`), the nearest to the
  floor; panel 244 also names a Homebrew clang 22.1.8 here. So *"on clang 18, the floor"* needs the network
  (`apt-get` in `ubuntu:24.04`, its version unrun) or the CI after a push. The seat should be told 19.1.7 exists.
- **The image list is incomplete**: `docker images` now also lists `ubuntu:20.04`, `ubuntu:26.04` and
  `apache/kafka:4.1.1`, which the brief's 00:46 list does not (whether they were pulled after 00:46 is unknown).
- spec-warden item 5, *"which the spec says nowhere: `grep -n -i undefined`"*: the grep is **not empty**, it prints
  line 438 (POSIX leaving calls after a non-async-signal-safe interruption undefined). The claim about constants
  holds (no line on a constant C leaves undefined; `grep -i 'C leaves'` reaches only 438's callback clause), but the
  brief should say what the grep prints.
- `§ 13:509` *"`when 0` after a result"*: **verified**.

### Question 4's premises (beyond the 16 KiB and the stale head, above)

- § 13:438 holds R16's thread clause, *"one C suspends inside a call it made and resumes on another thread aborts
  there, saying so"*: **verified**. Panel 263's registration line 30 gives c2's text and the critic's sentence for
  R16's, *"a function of the program C calls back, or resumes, on a thread the program did not start aborts"*, which
  is **not** today's 438 wording: *"R16's thread clause, which already stands at § 13:438"* is true of R16, not of
  the verdict session's version of it.
- *"§ Why `q7` is read wrong"*: no such heading in `263-reports/llm-ergonomist-blind.md` (its `##` headings by
  `grep -n '^#'`); it is a bold paragraph at line 136, inside § The answers, arm by arm. Cite the line.
- Issue 3006's *"65 right of 100 against 56"*: **verified** against 263's table (`adopted` 65, `now` 56 build-right).

### The "middle frame" is not new (run 01:14-01:15)

- `git archive 7706806e5 seed runtime` into `.claude/worktrees/271-critic-scratch/t7706/`, the seed's compiler built
  there (`clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`, `real 16.23 user 15.84`, load 5.87, not a
  timing anyone should cite), `heroes run u1.hero` from a copy of the reproducer: the abort prints **`called from
  0x100031f83, in h_1slotsslot_value`** between `slot.value`'s place and `called from u1.hero:6`. The frozen tree's
  own `heroes-from-seed` prints the same shape. So the line stood with 7706806e5's runtime too, and the issue's
  comment of 2026-12-07 most likely elided it (that comment's compiler was `sources 707cc79a163d36d5`, not the seed's,
  so this is near, not identical). The brief's *"(unfiled)"* question stands; it is not a regression since that day.

### The blind seat (llm-ergonomist.md), checked in `.claude/worktrees/271-blind/`

- `du -sh` 4.7M; `check_area.py` 29 folders, 0 faults (run once more at about 01:12; it writes each folder's
  `.git/` as the brief says): **verified**. `run.sh` equals the copy under `271-briefs/blind/runner/` (`diff`), and
  differs from panel 270's (`270-reports/evidence.tar.xz`) only in its header, the preflight's task comment, `CAP`
  0.80 to 0.65, `CEILING` 9.50 to 19.50 and `WARDEN`: **verified** (`diff`); `MARGIN` 0.25 unchanged.
  28 x 0.65 + 0.25 = 18.45: **verified**. Panel 270's two preflight logs read `cost 0` and claude 2.1.326:
  **verified** (from its evidence archive). `claude --version` reads 2.1.332 now: **verified**.
- The 28 labels: `key.txt` gives 1-A 4, 1-B 4, 1-C 4, 2-A 5, 2-B 5, 3-A 3, 3-B 3; each session folder's `spec.md`
  hashes to its arm's variant and task 1 C's folders hold `slot-C.hero`, A's and B's `slot-A.hero`: **verified**, all
  28 (`shasum`, `cmp`). **Precision**: *"`order.txt` (the labels `r01` to `r28` in a shuffled order)"*: `order.txt` is
  `r01`..`r28` in order; what `random.SystemRandom().shuffle` shuffled is the arms onto the labels
  (`tools/make_sessions.sh:8-9`, `:52`). The effect, a shuffled run order of arms, is the same.
- `scan.py`'s 26 `NAMES`: none in any file of `s/` (a script over every file outside `.git/`): **verified**.
- Panels 266 and 267: ten reports at 0.135 to 0.188 USD, 6 or 7 turns, 40,336 characters: **verified** (`grep`).
  Panel 263: 0.48 to 0.68 a session: **verified** (its § The spend). *"Offered `Read` alone"*: **verified** as
  266's record (`llm-ergonomist-1.md:14-15`: the command passed `--tools "Read,Write"`, the session was offered
  `Read` alone). Note that the tasks tell the reader *"no tool but Read and Write"*, which then is not what it gets.
- *"the author's *6a* of 2026-12-11, at most 20 USD"*: **unverifiable** from any file I can read (no file under the
  repository holds it; `triage-homed.md`'s question 6 is about the sittings' timing, not money). The brief should
  quote what the author meant and say whether *6a* is the yes for the paid run or only its ceiling, since step 3 of
  the same brief still asks for a yes.
- The key's provenance names `/private/tmp/claude-501/.../scratchpad/t1key/`, `r3006/`, `t3key/`: paths outside the
  repository, in a file that will be a record. They resolve nowhere once the scratchpad is emptied.

### Timing: two seats are asked for numbers the rules forbid taking now

- The compiler-engineer is asked for *"`heroes check compiler/main.hero`'s time before and after"*, the
  ffi-pragmatist for nanoseconds per acquisition on this Mac and in a container. Load read 7.98 at 01:05, 5.42 at
  01:08 and 5.87 at 01:14 (`uptime`), and four other seats will be building compilers beside them. CLAUDE.md
  § Verification: *"While a clock runs the machine stays still"*, a noise floor measured first; and
  `.claude/rules/verification.md` § The latency ceiling's instrument: `heroes run tests/harness/latency.hero --
  compare <before> <after>` is *"the only comparison the rule admits as a breach"*. The briefs' rule (*"a number taken
  at a load above 4 is written down with the load"*) lets a number through that the contract would discard. Better:
  the seats report the work added (instructions, frames walked, bytes per handle, lines) and the coordinator times
  the adopted route once, with the machine still, by `compare`.
- The census the compiler-engineer is asked for covers `git ls-files '*.hero'`, **10,356 files** (4,252 under
  `tests/golden`, 1,952 Rebel's library, 1,408 Rebel's examples, 1,238 `docs/panel`), and the whole `check`, `run`,
  `emission`, `determinism` and `corpus` forms, for three routes, at a sitting beside other lanes. The brief names no
  bound in time or processes; `docs/panel`'s 1,238 are sittings' probes, many written to fail, and should be left out.

## A route nobody listed

- **Question 1, (M) written by (S)**: the mark required, and its absence at a function whose body ends the `@`
  parameter on every path told at the package with a `certain` Fix that writes `consumes` (the summary computed
  once, for the author of the package, never for the caller's verdict). The caller's verdict stays local (177's
  ground), the package's author pays one `heroes fix`, and (S)'s inference is spent where it moves nothing a caller
  reads. What would have to be true: the Fix is certain only where the body ends the parameter on every path, which
  is (M)'s own check.
- **Question 2, 253's (B)**: naming only the program's call into a package, the conservative route 253 refused *"as
  less complete"* for aborts; (T) is its leak-time form, and the sitting should weigh it under that name.
- **Question 3, the routes the frame of the question excludes**: panel 235's conservative alternative
  (`235-...md:818-820`, Cargo's stance, the probe run on a fetched header, bounded at 30 s and 1 MiB), cited in the
  brief's records but not in question 3; and **values written at publication**, the package carrying its constants'
  values for each platform, held by its sum (leads, unverified here: Go's generated `zerrors_<os>_<arch>.go` files,
  Rust's `libc` crate writing constants by target). The blind key already counts a reader's `hardcoded` answer
  apart; that answer is this route done by hand, and the historian should be asked for it.
- **Question 4**: no sentence at all in § 13, the size told by the abort that already names it (*"asked for 4210688
  bytes"*), with § 9:341's *"the stack C called the callback on"* corrected to *"a stack this runtime gives it"*
  alone. The cheapest true text; the spec-warden should price it beside the 67-token one.

## Questions the sitting should ask and does not

1. **Does (S)'s *"a function of the program"* reach a package's function?** Item 2298 is about a package's wrapper;
   the spec's only other *"function of the program"* is § 13:438's signal-handler clause (`grep`), and nothing says
   a package's functions are the program's. The key's B answers (`REFUSED`) rest on reading it so; a reader who
   does not will answer `BUILDS`, and the key would grade a fair reading wrong.
2. **Under (M), and under (S), what of a call through a function value?** The grammar's `TypeArg` already takes `@`
   (`spec/heroes-spec.md:127`), so `(function(@Slot) -> ())` is a type, and a function value has no body to
   summarise and, under (M) as drafted, no place for the mark: the diff touches `Param` (§ 4:164) and not
   `TypeArg` (§ 3:127). Either the mark enters function types (more tokens than the +48 priced) or a call through
   a value stays the runtime's, and the sentence must say so to stay true.
3. **Principle 0 for 2358**: which program the chain owes needs a fetched enumerator, float or record? The issue's
   comment of 2026-12-07 counted Rebel's 2,237 bound constants (2,207 `i64`, 15 `u64`, 14 `i32`, 1 `ptr`, no float),
   no `enum` in `runtime/platform/*.h`, and 48 of 48 Rebel example catalogues by `path`. None of that is in the
   brief; question 5 asks for robustness and payment but not for the need.
4. **Does a callback's stack sentence hold on Windows as worded?** `hero_cb_map`'s Windows arm reserves
   `HERO_CB_WIN_LOW + size + page + guard` (`cbstack.c:1503`); what *"the room left on the stack C called it on"* is
   for a Windows thread whose stack grows by guard pages is a question the ffi-pragmatist reads, but the sentence's
   truth on the third platform is not among question 4's parts by name (*"is the candidate sentence true on the
   three platforms"* is, but the brief's measurements are this Mac's alone).

## Facts a seat is handed and cannot check

- The ffi-pragmatist's clang 18 (no image here has it; `heroes-linux-gtk:arm64`'s 19.1.7 is the nearest, unlisted).
- Any Windows number (the box is the coordinator's to start).
- The compiler-engineer's and ffi-pragmatist's timings under the load above (see § Timing).
- The author's *6a* (no file holds it).
- The historian is told to *"read `uptime` first"* and to make a copy by `git worktree add` with the shared rules;
  it has no Bash (`.claude/agents/historian.md`'s tools), and its own brief says it builds nothing. Harmless, but the
  shared rules should exempt it.

Finished 2026-12-11 01:16 CET (`date` read 01:16:21).

## Summary for the coordinator: what to repair before launching

**False or stale, must repair**
1. The seats' compiler: a seed-built compiler (and stage 2) is not the frozen tree's (`6a6f271f7d98b0d9` against
   `0d8e35f037428249`; 77 commits on `compiler/` since the seed's refresh, `library_source.hero` among them). Tell
   every seat to build stage 3 and check `--version`, or to take a byte copy of the frozen `heroes`.
2. `blind/t1/slot-C.hero` does not parse today, so the commit of `271-briefs/` will be refused by the guard
   (`staged.py`); rename it `slot-C.hero.txt` in the record (panel 186's precedent).
3. spec-warden.md: *"eight, the count your seat used at panels 263 and 270"*: they used one and five.
4. 00-shared.md: *"two of them edit the spec"*: all three candidates do.
5. Question 2: *"Windows, where R5 found no walk"*: Windows walks today (`calls.c:68-80`).
6. The 16 KiB: the code states it, the record's page (`cbstack.c:74-76`, `:1498`); and `cbstack.c:22-27` (the head
   the brief quotes as the rule) is stale against `:953-962` and `hero_cb_size_wanted` since R17.
7. The "middle frame" is `slot.value` itself, the aborting frame R5 told the walk to start at, and it was already
   there with `7706806e5`'s runtime.
8. Scratch outside the repository: the prep's (and, for eight minutes, mine, now moved); the key's provenance paths
   point there.

**Imprecise, should repair**: (T)'s gloss is the brief's, and (T) is 253's (B); `own/` binds two of the four
refused constants, not four; `grep -i undefined` prints 438; *"§ Why `q7`"* is line 136, not a section; *"R16's
thread clause"* at 438 is not the verdict session's wording; the image list lacks three images and clang 19.1.7;
`order.txt` is not what was shuffled; the census and the two timings need bounds the rules allow.

**Verified**: the frozen tree, its compiler and key, the spec's lines and greps, the four diffs and their counts,
every reproducer's outcome as stated, the code that did not move, every line count of the compiler-engineer's
brief, the cited lines of panels 177, 234, 235, 244, 253 and 263, the blind area's arms, labels, names, runner and
budget arithmetic.

**The question asked**: `reproducer/2358/fetched/heroes.packages/` is walked by no suite: `records` and `unseen`
leave out any path under a folder named `heroes.packages` by `placed_trees.within`, `canonical` reads no `docs/`, and
`probe` and `corpus` read `compiler`, `tests` and `examples` alone. Its two files would be held by nothing,
`unseen` included.

## Repaired by the coordinator's agent

Started 2026-12-11 01:20:28 CET, this list written from 01:31:24 (`date` both). Every command below was run by the
agent that made the repair, in `.claude/worktrees/panel-271` (HEAD `792b884f2`, `git rev-parse HEAD origin/main main`
three times the same) unless it says otherwise, its scratch in `.claude/worktrees/271-critic-scratch/repair/` with
`TMPDIR` set there. The critic's text above is unchanged. No seat was launched, no paid run made, no `measure
--refresh` run, nothing committed, nothing written to GitHub (`gh issue view` read alone).

**The critic's eight items**

1. **The seats' compiler.** Re-run: `./heroes --version` `sources 0d8e35f037428249`, `cmp` and `shasum -a 256` equal
   to `round-274/heroes` (`8e60f465...2f84331f`); `./heroes-from-seed --version` `sources 6a6f271f7d98b0d9`;
   `provenance.tree_sources` of the tree `0d8e35f037428249` (again at 01:30:16); `git log -1 -- seed/heroes.c`
   `604f28486`; `git rev-list --count 604f28486..HEAD -- compiler/` 77; `git log 604f28486..HEAD --
   compiler/library_source.hero` `f9241764d`, `0baca4205`. **And stage 2 and stage 3, which the critic left unrun**:
   from `git archive 792b884f2` in `repair/t792/`, `clang -I runtime seed/heroes.c runtime/runtime.c -o
   heroes-from-seed && ./heroes-from-seed build compiler/main.hero -o heroes-s2 && ./heroes-s2 build
   compiler/main.hero -o heroes`, each `--version`: `6a6f271f7d98b0d9`, `27306505327f225f`, **`0d8e35f037428249`**,
   exit 0 (`repair/stage3.log`). Repaired: `00-shared.md` § The sitting (the three keys, measured) and § Rules for
   every seat (stage 3 or a byte copy of `round-274/heroes`, `--version` read before any run, the stage that judges a
   prototype); `compiler-engineer.md`, `ffi-pragmatist.md` (this Mac and the container) and `spec-warden.md`, each
   pointing there.
2. **`slot-C.hero` does not parse.** Re-run: `./heroes fmt` over the 25 `.hero` under `271-briefs/`: `slot-C.hero`
   exit 1, `error[expected_params_close]` at 13:25 and 20:24; the 24 others parse and are canonical (output `cmp` to
   the file). Panel 186's precedent: `git ls-files 'docs/panel/186-briefs/*.hero.txt'` names six (one under
   `blind-3/`, **five**, not four, under `probes/`). Repaired: `mv` to `blind/t1/slot-C.hero.txt` in
   `271-briefs/` and in `.claude/worktrees/271-blind/inputs/t1/` (sha256 `8e120602...77c4b3a6` before and after,
   both); the two citations, `runner/tools/make_sessions.sh:42` and `runner/tools/check_area.py:30`, edited in both
   copies (`bash -n`, a Python parse, clean); the readers keep `slots/slot.hero`, their task's name, and no session
   folder was touched (`make_sessions.sh` not re-run, so the shuffle stands). `python3 -I tools/check_area.py` from the
   area's `runner/`: 29 folders, 0 faults, after the rename and again at 01:30:50; `diff -r` of the area's `inputs/t1`,
   `t2`, `t3`, `variants`, `runner` (but `key.txt`, `order.txt`) and `cmp` of the four texts against
   `271-briefs/blind/`: equal at 01:30:50. Now 24 `.hero` under `271-briefs/`, all parsing and canonical, and one
   `.hero.txt`; 61 files, none ignored (`git check-ignore --stdin`: none). Cited in `llm-ergonomist.md` and
   `compiler-engineer.md`.
3. **The warden's eight.** Re-run: `grep -n` of `263-reports/spec-warden.md` (lines 6, 26, 314: one request) and
   `270-reports/spec-warden.md:87` (five). Repaired in `spec-warden.md`: the cap justified by this sitting's
   candidates, which with the critic's no-sentence route for question 4 are **nine** (the four diffs, c2, a shorter
   3006 sentence, that sentence at § 9:341, a 2358 replacement word, the no-sentence route); **the cap moved from
   eight to nine for that reason, the coordinator's to turn back**. Also: *"its report, line 27"* is line 26 (and 6,
   314), *"lines 27-31"* lines 26-31 (`sed -n 27,31p`); *"`--refresh` refuses any other path"* now names `CLAUDE.md`
   too (`compiler/measure/pinned.hero:106-112`, `sed -n`).
4. **"Two of them edit the spec".** `00-shared.md` § The sitting: *each may edit*, the proposal putting a diff on all
   three, and the triage's *"2358 and 3006 both edit"* quoted at `triage-homed.md:379` (`sed -n 379p`). The
   *"so the milestone's panel gate was asked"* is now said as the triage's inference from panels 268 and 269 having
   sat (`triage-homed.md:381`), the asking itself uncited.
5. **Windows walks today.** Re-run: `sed -n 66,82p runtime/parts/calls.c` (*"ON WINDOWS the walk is the system's,
   `RtlCaptureStackBackTrace`"*), `sed -n 528,540p`, `grep -n 'RtlVirtualUnwind\|RtlCaptureStackBackTrace'` (lines
   535, 571, 585); 253's file `sed -n 779,801p` (781-782 *"`stack.c:858`, no walk"*). Repaired: `00-shared.md`
   question 2, `compiler-engineer.md` item 2, `ffi-pragmatist.md` item 1. Lane b37-check's comment of 2026-11-14 says
   *"(a function and no line, no Windows arm)"* (`gh issue view 2298 --json comments`), named stale in question 2.
6. **The 16 KiB and the stale head.** Re-run: `sed -n 20,28p`, `72,77p`, `948,975p`, `1115,1122p`, `1340,1347p`,
   `1470,1510p` of `runtime/parts/cbstack.c`; `grep -n` placing `counted = size + page` at 1498, `whole =
   HERO_CB_WIN_LOW + ...` at 1503, `HERO_CB_WIN_LOW` (256 KiB) at 1065; `python3`: 4,194,304 + 16,384 = 4,210,688;
   65,536 + 16,384 = 81,920; 255 x 4,210,688 = 13,107 x 81,920 = 1,073,725,440; on a 4,096-byte page 4,198,400 and
   69,632 (a prediction from the code, unrun on Linux); `pagesize` 16384; `docker run --rm heroes-linux-arm64:latest
   getconf PAGESIZE` 4096. Issue 3006's comment of 2026-12-07 quotes `cbstack.c:22-27` as *"The rule the text would
   state"* (`gh issue view 3006 --json comments`). Repaired: `00-shared.md` question 4 and § What the tree does today
   (the code states the record's page; the head disagrees with `:953-962` and `hero_cb_size_wanted`),
   `compiler-engineer.md` item 4 (asks whether the head is a comment defect to file), `ffi-pragmatist.md` item 3
   (the 4 KiB prediction to confirm), `spec-warden.md` item 6, and `blind/runner/key-answers.md` (both copies, `cmp`
   equal).
7. **The "middle frame".** Re-run: a copy of `reproducer/2298/`, `heroes build u1.hero --emit-c`: line 270
   `int64_t h_1slotsslot_value(Slot * h0_s) {`; `heroes run u1.hero`: exit 134, `called from 0x100033467, in
   h_1slotsslot_value`. And at `7706806e5`: `git archive 7706806e5 seed runtime` into `repair/t7706/`, the seed's
   compiler built there (`--version` `6a6f271f7d98b0d9`, the seed unchanged since `604f28486`, an ancestor of
   `7706806e5` by `git merge-base --is-ancestor`), `heroes run u1.hero` from another copy: exit 134, `called from
   0x100031f83, in h_1slotsslot_value`, the critic's address. The issue's comment of 2026-12-07 reads `at
   <slots>/slot.hero:14:12, in slot.value`, then `called from main.hero:6, in main.main` (`gh issue view 2298`).
   Repaired: `00-shared.md` § What the tree does today, `compiler-engineer.md` item 5, with 253's line 791 (*"start
   at the aborting frame"*).
8. **The scratch outside the repository.** `cp -Rp` of `r3006/`, `t1key/` and `t3key/` from
   `/private/tmp/claude-501/s/883491702207/scratchpad/` into `.claude/worktrees/271-prep-scratch/` after 01:23:07
   (`date`; `lsof +D` and `ps` named no process in them first); `diff -r` equal, all three, and `find | wc -l` 488,
   500 and 608 on each side; then `rm -rf` of the three outside copies (`ls`: no such file).
   `git check-ignore -v`: `.gitignore:34`. The key's three paths now name the new place (`key-answers.md` lines 15,
   31 and 48 before the repair, both copies, `cmp` equal after). **No provenance key hashed a path**: the placed
   folder's key is `sha256` of the index, name, version and sum (`compiler/module/placed.hero:130`), and
   `t3key/fetched/`'s `main.hero`, `heroes.toml` and `heroes.packages/`, copied from the new place into
   `repair/t3fetched/`, built to exit 1 with four `error[ffi_constant_type]` at `kbd.hero:2`, `:3`, `:4`, `:11`, as
   before; nothing recomputed. `00-shared.md` § Rules names the new place. **Not moved, outside the instruction's
   three**: the prep's `r2298/`, `r2358/`, `p263prog/`, `p270x/`, `tools/make_variants.py` and the issues' JSON still
   stand in that scratchpad (`ls` at 01:27:24 for `make_variants.py`); `00-shared.md` § The proposal says where the
   script stands and that it is the coordinator's to move. The prep's report,
   `.claude/worktrees/blocking-268/panel-271-prep.md:35`, still names the old place (not a brief; not edited).

**The smaller imprecisions**

- *(T)'s gloss and 253's (B)*: `gh issue view 2298 --json comments` (the comment says *"or a narrowed thread-local
  store"* alone); 253's file lines 798-799. `00-shared.md` question 2 and the records list, `compiler-engineer.md`,
  `ffi-pragmatist.md` and `historian.md` name (T) as (B)'s leak-time form.
- *`own/` binds two of four*: `cat reproducer/2358/own/main.hero` and `own/pk.h`; `00-shared.md` § 2358.
- *`grep -i undefined` prints 438*: `grep -n -i undefined spec/heroes-spec.md` prints line 438 alone, the POSIX clause
  (`grep -o`), and `grep -n -i 'C leaves'` line 438 alone; `spec-warden.md` item 5 quotes it.
- *"§ Why `q7`"*: `grep -n '^#' 263-reports/llm-ergonomist-blind.md`, `sed -n 136p`; `00-shared.md`'s records list
  cites line 136 and § The predictions, scored at 143.
- *R16's thread clause*: `sed -n 30p 263-briefs/blind/registration.md` and `grep -o 'one C suspends[^.]*\.'
  spec/heroes-spec.md`; `00-shared.md` question 4 quotes both and says 438 holds R16, not the verdict session's words.
- *The image list and clang 19.1.7*: `docker images` at 01:27:02 (13 images, `ubuntu:20.04`, `ubuntu:26.04` and
  `apache/kafka:4.1.1` among them); `docker run --rm <image> clang --version` for the three `heroes-*` images (22.1.8,
  22.1.8, **19.1.7**); this Mac: Apple clang 21.0.0 and Homebrew clang 22.1.8 (`/opt/homebrew/opt/llvm@22`); no clang
  18 by `which -a`, the Cellar's list, `find /opt/homebrew -maxdepth 4 -name 'clang-1*'` and `mdfind -name clang-18`.
  `00-shared.md` § Rules and `ffi-pragmatist.md` item 2 (18 needs the network or the CI's leg, which is said).
- *`order.txt`*: `head -3` and `wc -l` of `runner/order.txt` (`r01`.. in order, 28), `make_sessions.sh:8-9` and `:52`;
  `llm-ergonomist.md`.
- *The census and the timings*: `git ls-files '*.hero' | wc -l` 10,356; per folder (`git ls-files '<dir>/*.hero'
  '<dir>/**/*.hero' | sort -u | wc -l`) 4,252, 1,952, 1,408, 1,238. `compiler-engineer.md` item 1: `docs/panel/`
  left out, **bounded at two processes and 60 minutes of wall per route, a bound this agent chose** (none was
  given), nothing timed; `ffi-pragmatist.md` item 1 counts work and times nothing; `00-shared.md` § Rules: no seat
  times, the coordinator times the adopted route with the machine still (`latency.hero compare` for compile time,
  CLAUDE.md § Verification's rule for run time). `uptime` read 6.95 at 01:25 and 6.84 at 01:31.

**Also repaired, from the critic's checks and its other sections**

- *The 2358 range's other moves*: `git diff --stat 7706806e5 792b884f2 -- ...` (`calls.c` 4, `cbstack.c` 6,
  `stack.c` 474, the spec 4), `git diff -U0` (lines 108 and 467), `git log` (`559637217`); `00-shared.md` § 2358 says
  issue 3006's *"has not moved since 98566c1ff"* no longer holds.
- *Task 3's `heroes fetch` fiction*: named in `00-shared.md` § 2358 and `llm-ergonomist.md`; the readers' task left
  as written.
- *"Offered `Read` alone" against the tasks' "Read and Write"*: `sed -n 14p 266-reports/llm-ergonomist-1.md` and
  `run.sh:67` (`--tools "Read,Write"`); said in `llm-ergonomist.md`, the readers' texts left as written.
- *The historian has no shell*: `.claude/agents/historian.md:4`; exempted in `00-shared.md` § Rules and
  `historian.md`.
- *`TypeArg`*: the critic's `spec/heroes-spec.md:127` is `TypeArgs`; `TypeArg` with `@` is line 128 (`sed -n
  118,129p`), cited so in question 1(g) and `spec-warden.md` item 3.

**The routes and questions nobody listed**, added to `00-shared.md` as questions the sitting must answer: 1(e) (M)
written by (S); 1(f) whether *"a function of the program"* reaches a package's function (`grep -n 'function of the
program'`: line 438 alone); 1(g) a call through a function value (`TypeArg`, line 128); question 2's (T) as 253's (B);
3(f) panel 235's conservative alternative (`sed -n 816,821p` of 235's file) and values written at publication (its
leads unverified, put to the historian in `historian.md`); 3(g) Principle 0's need (the 2358 comment's counts, carried
and marked so); 4(a) no sentence in § 13 (put to the warden as a priced candidate); 4(b) the sentence on Windows
(`cbstack.c:1503`, `:1065`).

**The author's *6a***: the critic found no file holding it. It stands at the end of
`docs/roadmap/milestones/M-homed-issues.md` on branch `round-274`, lines 200-202 of
`.claude/worktrees/round-274/`, uncommitted (`git status --short` ` M` at 01:25:55): *"the two sittings this row
convenes (tasks 2298, 2358 and 3006 together; feature 3094 apart) seat the blind reader, a paid run of at most 20 USD
each"*. Quoted in `00-shared.md` question 6 and `llm-ergonomist.md` (§ The budget and step 3), **read as the
author's yes for this seat's paid run within 20 USD in all**, a run past it or a second run asking again; that
reading is this agent's, from the words, the coordinator's to correct.

**Left as they were**: the grading of task 1 arm B (the key's `REFUSED` rests on question 1(f), and the synthesis
grades B once the sitting rules, as the key already says of text keys); every measured outcome the critic verified
and no repair touched.

Finished 2026-12-11 01:32 CET (`date` read 01:32:14).
