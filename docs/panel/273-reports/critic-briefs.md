# Panel 273, completeness critic, FIRST PASS (the briefs, before any seat)

Begun 2026-12-19 at 15:50:39 CET (`date`), in the sitting's worktree
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-273`, HEAD `4ff91abde`
(`git rev-parse HEAD` = `main` = `origin/main` = `4ff91abdef186118057ed1846bcd3943ddb06d81`; `git status --short`
reads only `?? docs/panel/273-briefs/`). Read: the skill's steps 2, 3b and 3c; `00-shared.md`,
`compiler-engineer.md`, `ffi-pragmatist.md`; the preparer's `build/p273-prep/numbers.txt`; the model
`docs/panel/272-reports/critic-briefs.md`. No build, no container started, no timing, no paid run, nothing
written on GitHub (`gh issue view` and `gh issue list` reads only). Written as I go; this section 0 last, at 16:04.

Verdicts: **VERIFIED** (the command), **FALSE** (the command and what it printed), **UNVERIFIABLE** (why).
Line numbers `00:NN` are `00-shared.md`'s, `ce:NN` `compiler-engineer.md`'s, `ffi:NN` `ffi-pragmatist.md`'s.

## 0. The repairs the briefs need, most consequential first

1. **The review's evidence is due to be swept tonight** (00:31-38, 00:51, ce:41, ffi:17-18). Every shape,
   script and reading the seats are told to copy stands in `.claude/worktrees/r-3321-scratch/`, a folder that
   is no worktree: `git worktree list` names `panel-273`, `wd-msan-4ff91abde` and `wd-msan-dc5d1f4b1` and no
   `r-3321` (`.claude/worktrees/r-3321/` is an empty plain folder, made 11:13). Its newest file is 13:53:44
   (`find ... -type f | stat`), no tracked file on any local branch names it (`git grep -l -F r-3321-scratch
   <branch>` over every `refs/heads/`: none), and `.claude/hooks/sweep.py` removes such a folder once nothing in
   it changed for `QUIET = 360` minutes (`sweep.py:116`, `judge_folder` :857-873, `standing` = worktrees only,
   :1036-1040): from about 19:54 today, at the next session start or hourly prompt. A seat stalled by a limit,
   the synthesis and the second critic would then cite files that no longer exist. **Repair**: copy
   `review/` (its text files and `shapes/`) and `fix/report.md` into `panel-273/build/p273-prep/r-3321/` now,
   and point 00:31-51, ce:41 and ffi:17 there.
2. **Decide the lane before the launch, not from question 16 afterwards** (00:3-4, 00:218-223). Every route
   changes what a reader-facing runtime message says (a name dropped, another name, or the C name relabelled);
   question 17 may amend panel 156's R1, and panel 156 sat with five seats (`ls docs/panel/156-briefs/`: five seat
   briefs and `00-shared.md`), as panel 271, whose R2 route (a) widens, did (`ls docs/panel/271-briefs/`: five
   seats and `blind`). The skill: *"When in doubt take the full panel"*, *"anything a reader of the spec could get
   wrong"*. A full panel decided when the two seats return costs a second round of briefs and launches. A question
   for the coordinator, with this critic's reading that the doubt exists.
3. **Question 4 is handed without three answers the project already holds** (00:94-98, 00:183-185).
   (i) Defect 3323 was classed `adjacent`, *"a true message less exact than it could be: the stack did run out,
   and the report names no function rather than a wrong one"* (`gh issue view 3323`: `CLOSED`, `class:adjacent`,
   its § Class), against 3324's `blocking` for the C name: the class rule already reads route (c)'s output as
   adjacent and today's as blocking. (ii) Panel 156's R2, ratified 2026-09-16, ordered *"The 'nothing is printed'
   comment is corrected to what the code does, under its own date"* (its file :138-139); `git log -S 'Nothing is
   printed when the walk' -- runtime/` lists one commit, `271669cf4` (2026-09-15), so the sentence was never
   corrected: it is the same comment panel 156 read at `stack.c:450-457`, moved, not one *"at another line"*.
   (iii) Four of the seven places that name a function already drop a non-Heroes name: `stack.c:1581` (a fault
   passed on), `os.c:603` (the crash handler), `stack_check.c:89` (the stack protector), `frame.c:227` (the
   room's bound, `panic: stack exhausted` too); three print it: `stack.c:1791-1793` (stack exhausted),
   `:2053-2055` (dead handle), `:2069-2071` (null). Read with `grep -n` and `sed -n`.
4. **One mounted copy, three platforms writing the same compiler names** (00:233-245, 00:257-263, ce:41-45).
   The compiler is built "inside the same way from your copy's seed", i.e. `heroes-from-seed`, `heroes-s2` and
   `heroes` at the copy's root, with the copy mounted, and an arm64 and an amd64 container may stand at once
   ("one per architecture at a time"). An ELF build overwrites the Mac's Mach-O `./heroes` and the other
   architecture's ELF, and a later `./heroes run tests/harness/main.hero -- ./heroes ...` judges with whichever
   wrote last. **Repair**: per-platform names (`heroes-linux-arm64`, `heroes-linux-amd64`) or a container-local
   copy (lane r-3321 ran its gates in `/w2`, `r-3321-scratch/amd64-run-gates.sh:4`), results written back alone.
   The `build/` cache is keyed by the compiler's identity and target (`compiler/cli/toolchain.hero:98-112`), so
   its sharing is likely harmless: an inference, unrun.
5. **The clock lock binds the seats' starts, not what is already running, and nothing else on this Mac**
   (00:270-279). (a) "Starts no build, no container command and no suite" lets a job the other seat started
   before the lock (an msan leg, a callgrind run in a container) run through the clock: the holder must first read
   `docker stats --no-stream` (every container near 0%) and `ps`, and the other seat must have nothing running,
   not only start nothing. (b) The coordinator's `r3321-amd64` and `wd-msan-*` worktrees (defect 3325) and any
   other session are bound by nothing: the brief should say the coordinator holds still while `273-clock`
   stands. (c) No rule for a holder that dies mid-clock (a limit, the watchdog): write the expected end into
   `holder`; past it, the coordinator, not the other seat, clears it. (d) **This Mac is on battery**: `pmset -g
   batt` at 15:58, *"Now drawing from 'Battery Power' ... 100%; discharging; 7:22 remaining"*; it is a fanless
   M3 (`sysctl -n hw.model` `Mac15,13`, 4 performance and 4 efficiency cores), whose thermal slowing the
   `real`/`user + sys` ratio cannot see; and the round's gate crossed a hibernation **at 1% charge** (`pmset -g
   log`: *"2026-12-18 00:02:45 ... Wake from Hibernate ... Using BATT (Charge:1%)"*, the 23:55:41 to 00:02:45 of
   `4ff91abde`'s body). Amphetamine's assertion (verified) does not stop that. **Repair**: `pmset -g batt` and
   `pmset -g therm` beside every reading, both seats' clocks on one power source, and the author asked for mains
   power before launch, since the sitting's containers drain the battery whether or not a clock runs.
6. **Question 9 lacks C's rule and the project's own prior art** (00:197-199, ffi:23-30). C11 7.14.1.1p5: a
   handler of an asynchronous signal that refers to an object of thread storage that is not a lock-free atomic is
   undefined by the letter; `hero_entered` is a plain pointer (`runtime/heroes_runtime.h:1144`), so making the
   read defined moves a declaration of the runtime's header, the ffi seat's ABI ground (the handler already reads
   plain thread-locals, `hero_stack_lo` :631-632). And panel 263's P4 already chose a per-thread slot a stub reads
   with no call, per platform (`runtime/parts/cbstack.c:2316-2328`, `:2340-2366`: Darwin a key's slot through
   `TPIDRRO_EL0`, Linux a local-exec `_Thread_local`, Windows `_tls_index` read by hand); `alloc.c:1767-1775`
   records a Darwin `_Thread_local` reading 0 inside a key's destructor. Also: on POSIX under `--sanitize` the
   guard yields to ASan (`stack.c:111-118`, `:1062-1064`), so the handler that would read the state runs in plain
   and MemorySanitizer builds only; "under `--sanitize`" applies to Windows' ASan handler, which names nothing
   (`stack.c:1120-1124`).
7. **Route (a)'s state is per thread; the stacks that run out are three** (00:193-196, 00:214-217, ce:7-9). The
   handler tells exhaustion on the thread's stack (`stack.c:1910-1911`), a callback's carved stack (`:1914`) and
   a C coroutine's (`:1915-1917`). A thread-local may name a call made on another stack of the same thread
   (coroutine A's Heroes function calls C that switches to coroutine B, whose C runs out): live, but not on the
   stack that ran out, which ce:7-9's veto refuses. No question names a coroutine or a fibre, though four of
   the 16 watchdog cases run beside Boost's (`ls tests/golden/run | grep watchdog`). **Repair**: add the
   coroutine to question 7 or 15, and ask what proves the record belongs to the stack that ran out (an `sp`
   recorded at the call, inside `[lo, hi)`).
8. **The price misses the compiler's run time, and the site count undercounts** (ce:66-77, ffi:44-47). Both
   briefs time `--clock build` alone; route (a) adds work to every extern call inside the compiler's own binary,
   which `--clock check` measures without clang's share (`tests/harness/latency.hero:5`: `--clock
   check|build|corpus|all`). **Repair**: `--clock all`. And `grep -c` counts lines: the seed holds 149 lines but
   **150** occurrences of `hero_c_returned(&hero_here` (`grep -o ... | wc -l`), the line joiner putting two on one
   line; ce:68 should count with `grep -o ... | wc -l`.
9. **The adopted route's gate is narrower than the map's** (ce:48-53). `.claude/rules/verification.md`'s row for
   `compiler/emit/**`: `emission`, `emit`, `determinism`, `wholes`, `descriptors`, `lldb`, everything
   `compiler/**` gets, and the compiler's own tests; route (a) changes the compiler's own C, so the fixpoint
   (stage 3's and stage 4's `--emit-c` equal by `cmp`, as `4ff91abde`'s gate read) is owed too. `entered.hero`'s
   test at :181, *the library's calls carry no bracket*, fires the day a route widens into the library. The brief
   names `run`, `emission`, `runtime` and `msan.hero` only.
10. **The names a bracket's record must reproduce** (00:170-177, 00:214-217). The walk names a generic
    function's instance (`run/fixedbugs-2371-a-generic-instance-that-recurses-for-ever-is-named`), a package's
    function whole (defect 3244's seven `.case` folders), and a callback's thunk without its marker
    (`stack.c:561-567`, defect 2277); a `HeroPlace` names the source function (`stop_place.literals`). Q15 cites
    CLAUDE.md's *generic, tagged* and lists no such shape. **Repair**: one shape each in Q15, and in Q2 the
    question whether a bracketed report spells them as the walk does.
11. **State the soundness bar against today's walk** (ce:7-9). `stack.c:125-126`: *"a chain may name any word of
    that range, a record whose frame is gone or one no frame wrote"*; the 3259 cases (`...-a-stale-record-a-switch-
    names-in-a-reused-block-...`). Worded as it is, the veto refuses the frame-record walk as well; say whether
    route (b) is held to "never" or to "no worse than the walk's records".
12. **The amd64 container's known reds, before any route** (00:265-266). `619479345`'s body: under msan up to 22
    of 40 at -O2 a silent 139, *"its SIGSEGV seen never to reach the runtime's handler"*, and `run` narrowed to
    `fixedbugs-3244` 6 passed 1 failed, the callback case at `--sanitize -O2`, 20 of 20 with both runtimes,
    *"reads as Rosetta's"*; the emulation is Rosetta (`docker top r3321-amd64`: `/run/rosetta/rosetta`). A seat
    will otherwise read that red as its route's.
13. **The neighbours' readings are of two older runtimes** (ce:45-47). The review read `dc5d1f4b1` and
    `619479345`; `b-deep` named `heroes_c` with both on both architectures (`e5-shapes-amd64.txt`,
    `e5-shapes-arm64-bdeep.txt`; the climb's 16-frame limit, lifted after the review, `stack.c:925-931`) and did
    not build in `e5-shapes-arm64.txt`'s run. "Must not move what the walk already names" needs the control's
    4ff91abde readings first; say so.
14. **What the fault's own symbol is, beside the defect** (00:166-169, 00:204-205, ffi:17-22). On Linux
    `hero_own_symbol` answers only an `STT_FUNC` of nonzero size covering the address (`symbols.c:205-206`): the
    same routine with no `.type` or `.size` is told with no name today. On Darwin `dladdr` answers
    (`stack.c:802-810`); for a pc inside a function whose symbol `dladdr` does not read (unexported, stripped),
    whether it answers the nearest preceding symbol, possibly an `h_` function that `hero_stack_blame_in:1024`
    returns as the fault's own, is a question, unrun. Both are shapes Q15 should hold.
15. **Q13 omits two reports** (00:208-209): `stack_check.c:87` (the brief's own list at 00:93 has it) and
    `frame.c:225-229`, which names through `hero_stack_symbol` with no walk.
16. **Route (b)'s test shape** (00:178-182, ffi:31-36). The defect's shape saves the caller's frame register and
    return address before zeroing them (`pushq %rbp`; `stp x29, x30, [sp, #-16]!`, `shape.h`), so the live return
    address lies 3,072 + 16 bytes above the fault, and the stale words its earlier calls leave name `leaf` again:
    an inference, unrun. The defect's shape cannot tell a sound scan from an unsound one; say Q3's purpose-built
    shape is the only test.
17. **Small**: (a) 00:100-101, `FRAME_NAMED_ON_WINDOWS` alone does not skip "every case pinning a name": four
    constants do, `CALLBACK_` 2 rows, `CALLER_` 3, `FRAME_` 17, `INSTANCE_` 2 (`grep -o 'why: [A-Z_]*NAMED_ON_WINDOWS'
    | sort | uniq -c`). (b) ce:65, `CEILING`'s value 300 is `suite_layout.hero:50`; :48-49 are its comment and
    declaration. (c) 00:134-135, defect 3244's seven are folders `<name>.case/` holding `main.hero` and
    `main.expected`, not files. (d) ce:7 and ffi:6-7 give vetoes wider than the agent files (`.claude/agents/
    compiler-engineer.md:27-28`, a core construct or the ceiling; `ffi-pragmatist.md:28-29`, the C ABI or
    bindings); cite CLAUDE.md § 4, *"Seats veto on soundness"*, as their ground. (e) 00:263-264: add the
    coordinator's worktrees `wd-msan-4ff91abde` and `wd-msan-dc5d1f4b1` to what a seat never touches. (f) Docker's
    VM holds 8 CPUs and 7.65 GiB (`docker info`) for up to five containers; an exit 137 is the VM's, not a
    route's, until shown otherwise.

## 1. The tree

- HEAD `4ff91abde`, the trunk's `main`: **VERIFIED** (above).
- Defects 3321 (`619479345`), 3322 (`04d9909f8`), 3323 (`cb7c6cc8a`) in the tree: **VERIFIED** (`git log
  --oneline -1 <c>`; `git merge-base --is-ancestor <c> HEAD` exit 0, and for `dc5d1f4b1`, `604f28486`, `6db3fcf61`).
- The tree's key `7054be7c6f54261f`: **VERIFIED** (`python3 -I -c "...provenance.tree_sources('.')"`, 15:51).
- `git status --short` empty at 15:39:45: **UNVERIFIABLE** (a past state); at 15:50 only the briefs are untracked.

## 2. Where it comes from (00:24-70)

- Defect 3324 open, `kind:defect`, `class:blocking`, `area:runtime`, M-delivered-toolchain, filed 2026-12-17, no
  comment: **VERIFIED** (`timeout 60 gh issue view 3324 --json ...`, 15:54: created `2026-12-17T06:58:08Z`, 0
  comments). Its reading, 5 of 5 at both levels, both architectures, both runtimes: **VERIFIED** (its body; the
  review's `e5-shapes-*.txt`). *Where to look* `cfi.c:424-459`: **VERIFIED** (`git show 619479345:runtime/parts/cfi.c
  | grep -n 'hero_own_cfi_row(uintptr'`: 424; at `cb7c6cc8a`: 579). Now :574-596 (doc :574, function :579-596):
  **VERIFIED**.
- `findings.md` written 2026-12-17 06:52 by its head line: **VERIFIED**. `main.hero` 17, `shape.h` 14, `build.sh`
  35, `runn.sh` 10, `e5-shapes-amd64.txt` 48, `e5-shapes-arm64.txt` 60: **VERIFIED** (`wc -l`). The shape as
  described (no `.cfi_*`, `.type`, `.size`, `.hidden`, 3,072 bytes, frame register and link register zeroed):
  **VERIFIED** (`cat shape.h`); not said: it saves both first (repair 16). `/tmp` and `/rv/`: **VERIFIED**. Also:
  `runn.sh` bounds what it READS of `/tmp/rvn.err` to 4,000 bytes, not the file.
- `grep -c cfi` 4, 6, 0: **VERIFIED** (`a-x86-leaf` 4 as well). The readings of `c-nocfi`, `a-*`, `d-fnmatch`:
  **VERIFIED** (`cat e5-shapes-*.txt`). `d-fnmatch` names `main.leaf` and `main.down` on **arm64** with both runtimes;
  its no-name reading is x86-64's alone, as the brief says. `cb7c6cc8a` repairing it, 5 of 5: **VERIFIED** (its body
  :37-39). Old = `dc5d1f4b1`: **VERIFIED** (`git log -1 --format='%h %p' 619479345`; `findings.md:5-6`).
- *Not read at this tree* and the inference through `return first;`: **consistent with the code** as I read it
  (`stack.c:972-982`: no row, NONE at the first step; :1035-1038; :1043-1044 breaks on `fp` 0; :1053); unrun.
- The lane's report `fix/report.md:80-84` and its quotation: **VERIFIED**.
- Open beside it: **VERIFIED** (`gh issue list --state open --search 'stack exhausted in:title,body'`, 16:03: 3319,
  3324; `gh issue view 3325`: filed `2026-12-19T12:02:18Z`, its case, its panic, run 50470416629, 15 of 15 at both
  compilers, `blocking`). Also found by `gh issue list ... 'called from in:title,body'`: task 2265 (open,
  M-promised-surface), *a stop raised inside a bound `hero_os.h` function names its place*, the `HeroPlace` route
  (a) would record; adjacent, not the defect's.
- 16 files of `docs/panel/` name *stack exhausted*: **VERIFIED**. Panel 156's R1 at :126-131, *"No symbol is
  pinned ..."*: **VERIFIED**; ratified by delegation, :244-253 (:246): **VERIFIED**; the contradiction at its :75-83:
  **VERIFIED**, and the same comment (repair 3).

## 3. What the tree holds (00:72-147)

- `cfi.c` 665 lines, doc :10-86, :74-86, :78-80, `HERO_CFI` :88-91: **VERIFIED**. `HERO_CFI_OBJECTS` 64 at :503,
  `hero_cfi_objects_take` :545, `dlopen(... RTLD_NOLOAD | RTLD_LAZY)` never closed when kept: **VERIFIED**; taken from
  `hero_stack_guard_install` (`stack.c:2167`), from `hero_args_set` (`os.c:779`), "before a program's first line":
  **VERIFIED**. `hero_cfi_row_in` :599-663, 0 at :649 (and at :630, an address below the index's first entry):
  **VERIFIED**.
- `stack.c` 2,388 lines; `hero_stack_is_heroes` :492-496; `hero_stack_say_heroes_name` :547-594, :550, :593;
  `hero_stack_symbol` :802-810; `HERO_STACK_WALK_CEILING` :827; `hero_stack_c_step` :893-922;
  `hero_stack_up_through_c` :969-1010, doc :951-968; `hero_stack_blame_in` :1021-1054, :1035-1038, :1053;
  `hero_stack_tell_exhausted` :1786-1798; `hero_stack_say_recursion` :1695; `hero_stack_names` :1653: **VERIFIED**
  (`grep -n`, `sed -n`).
- The walk's callers `stack.c:1580`, `:1789`, `:2050`, `:2063`, `os.c:598`, `stack_check.c:87` (with `sp` 0):
  **VERIFIED** (`grep -n 'hero_stack_blame_in(\|hero_stack_blame('`). Not a caller but a namer: `frame.c:225`.
- The comment at `stack.c:2031-2035`: **VERIFIED contradicted.** :2034-2035 say *"Nothing is printed when the walk
  finds no Heroes name, which is a fault raised entirely inside C"*; both arms print `who` whenever not NULL
  (:2053-2056, :2069-2072), and `hero_stack_blame_in` hands back `first`, the pc's own symbol (:1053), which is
  NULL only where no symbol covers the pc: on Linux a shared library's function (`hero_own_symbol` reads the
  executable alone, `stack.c:803-804`), a routine with no sized `STT_FUNC` (`symbols.c:205-206`). So the comment is
  true of a fault in a shared object on Linux and false of C in the executable and of nearly every fault on Darwin
  (`dladdr`). The review's `e-null` *called from heroes_c* with the old runtime: **VERIFIED**. History: repair 3.
- Windows `stack.c:2215-2219`: **VERIFIED**. `platform_skips.hero:119-120`: **FALSE as worded** (repair 17a).
- Thread-locals :451, :631-632, :641-642 (under `HERO_STACK_GUARD_YIELDS_TO_ASAN`, :640), :1168-1169: **VERIFIED**.
- Panel 271's verdict :515-519, *about 17:44*: **VERIFIED**; R2 :288-320: **VERIFIED**; `6db3fcf61` (task 2298):
  **VERIFIED**. `alloc.c:167`, `heroes_runtime.h:1144` (doc :1134-1143), `alloc.c:1454`, `:1640`, `:1657`;
  `spawn.c:244-248`, `:508`, `:631`: **VERIFIED**.
- `entered.hero` 214 lines; `held` :84, `brackets` :90, `opened` :108, `CLOSED` :113, `around` :117, `spawned` :122,
  tests :146 and :181, head :29-35; the bracket's C as quoted: **VERIFIED**. Its callers `heroes_call.hero:70-83`,
  `ops.hero:172-174`, `threads.hero:123`: **VERIFIED** (`grep -n 'entered\.'`). `unwind_scope.hero` 374 lines,
  `before_call` :264 (saves only where `unwinds && foreign && held`), `after_call` :272: **VERIFIED**.
- +9.0 and +49.0 at panel 271's :295: **VERIFIED as carried** (the line holds them; the method is
  `271-reports/ffi-pragmatist.md:69-72`, callgrind, Linux arm64, per iteration of acquisition, `value`, `close`
  and the loop, not per call into C).
- `extern_call.hero` 198 lines, :50, :161, :162, :165; `stop_place.hero:100-103`; `c_returned.hero` `asked` :45 (body
  :46): **VERIFIED**. `hero_c_watched` is a relaxed atomic load (`heroes_runtime.h:1131`;
  `rebind_entries.c:194`): **VERIFIED**.
- Seed: 149 lines, 6, 0: **VERIFIED** (`grep -c`); 150 occurrences (`grep -o | wc -l`; repair 8). Seed at
  `604f28486`, 2026-12-06, untouched since (`git log 604f28486..HEAD -- seed/heroes.c`: 0): **VERIFIED**.
  `tests/emission/` 1,614, 1,132, 28: **VERIFIED** (`find -name '*.c' | wc -l`; `grep -rl ... | wc -l`).
- Cases 9, 1, 1; 6 headers of 3321; 7 of 3244; 16 watchdog, one 3325's; 3323's `.leaf` and `!panic at -O2:` `.down`:
  **VERIFIED** (`ls | grep -cE`; `cat *.expected`). Also: every 3321 and 3322 case pins `.down` at every level.
- 64 goldens; no undotted name after `stack exhausted in`; the prose words after `called from`: **VERIFIED**. Wider:
  `git grep` of the same two phrases over `tests compiler runtime examples rebel`, goldens and emissions excluded,
  finds C names only in comments (`cbstack.c:1711`, `cfi.c:36`, `suite_surface.hero:2200`).
- Spec 0, :341 as quoted; design.md :176, :427, :484, :671, :2446, :2723, :3651: **VERIFIED**.
- The alternate stack `256 * 1024` at :2114: **VERIFIED**. `produce.hero:352` inside the test at :315, the only
  `"-shared"` under `compiler/`: **VERIFIED** (`grep -rn`).

## 4. Rules for every seat (00:225-283)

- `library_source.hero` moved by 2 commits since `604f28486` (`0baca4205`, `f9241764d`): **VERIFIED**.
- No compiler at the key: the main checkout's `sources 4bc342e20d1198df`; three in `r-3321-scratch/gate/`,
  `heroes-s2` `4fbf40041f15faf9`, `heroes-s3` and `heroes-s4` `594008d12a2f6146`: **VERIFIED** (`find ... -maxdepth 3`;
  `--version` of each).
- Stage 3 reading `sources 7054be7c6f54261f`: **UNVERIFIABLE** here (no build); consistent with `4ff91abde`'s body,
  *"Over 8c6a47908, key 7054be7c6f54261f, stage 3 and stage 4 identical by cmp"*.
- Images `heroes-linux:latest` amd64 and `heroes-linux-arm64:latest` arm64: **VERIFIED** (`docker image inspect`).
  clang 22.1.8, glibc 2.41, `ulimit -s` 8192, the tools and `paca` 8: **UNVERIFIABLE** without starting a container;
  consistent with `docs/platforms/linux/Dockerfile.amd64:38-40` (`silkeh/clang:22`, Debian 13, glibc 2.41).
  MemorySanitizer runs in the arm64 image: `stack.c:139-146` records 816 runs there on 2026-12-11.
- `r3321-amd64` up 2 days: **VERIFIED** (`docker ps -a`, 15:54); idle (`docker stats --no-stream` 0.00%, 572.6 MiB;
  `docker top`: `sleep infinity` under Rosetta).
- 8 cores: **VERIFIED**. The load at 15:39: **UNVERIFIABLE** (past); 2.32 at 15:54. Amphetamine's
  `PreventUserIdleSystemSleep 1`: **VERIFIED** (`pmset -g assertions`); the battery: repair 5.
- The Windows box off: **UNVERIFIABLE** here (not asked; `power-on.py --dry-run` reads the state, not run).
- `619479345`'s silent 139s: **VERIFIED** (its body :54-75); what the brief leaves out: repair 12.

## 5. The seat briefs

- ce: `fixedbugs-3321-*.h` 6; `271-reports/compiler-engineer.md` 584 lines; `msan.hero:78` usage; `cb7c6cc8a`'s body on
  the runtime suite's refusal of `hero_cfi_objects` (:61-66); `latency.hero`'s `compare ... --clock --runs`:
  **VERIFIED**. `suite_layout.hero:48-49`: **FALSE** for the value (repair 17b).
- ffi: `271-reports/ffi-pragmatist.md:70-72`, `otool`, `objdump`, the watchdog filter, 3325's case among them:
  **VERIFIED**. Valgrind needs `apt-get` in the container, as said.
- 3325 and `r3321-amd64`: **held**. 00:60-61 makes 3325 the coordinator's and a seat's reading welcome; 00:263-264
  forbids `r3321-amd64` and every container not named for the seat; ffi:57 says *file nothing*; ce:56-57 relies on
  00's *no GitHub write*. Add the `wd-msan-*` worktrees (repair 17e).
- The clock: repair 5. Within its own terms (two seats who obey it) it holds one clock at a time; it does not hold
  *the machine stays still* for jobs already running, for the coordinator or other sessions, or against the
  battery and the fanless Mac's heat.

## 6. Routes nobody listed (each a question, none built)

- **(c') The C name kept and said to be C's**: *stack exhausted inside the C function `heroes_c`; the Heroes
  function that called it is not established*. True, and it keeps the one fact the handler holds; it changes a
  message's words, so it bears on the lane (repair 2).
- **(a') The caller's frame register and stack pointer recorded at the call**, the walk continued from them: the
  walk's own names follow (`down` at -O2, as 3323 pins) and the recursion clause from the same walk; freshness by
  the record lying inside the stack that ran out and above the fault's `sp` (repair 7).
- **(e) A shadow stack** (x86-64 CET's user shadow stack, Arm's GCS) holds only live return addresses, which would
  make a scan sound where one is enabled; whether any of the four legs or the containers has one is unrun, and
  Rosetta and Apple's cores are unlikely to.
- **(f) C called on a stack of its own**, as callbacks run on carved stacks (panel 263): the stack that ran out names
  the call. Heavy; precedent unverified here.
- What the brief's question 5 already names: the FDE coverage read at build or at start.

## 7. Questions the sitting does not ask

Repairs 6, 7, 10, 11 and 14 carry most. Also: a C function with no table running out on the alternate stack inside a
Heroes signal handler (`signest.c`); whether the route serves the abort's call list (`parts/calls.c`), which walks
the same records (`stack.c:119-122`); and the battery, which is the sitting's risk before it is the clock's.

## 8. Count

About 70 framing facts checked: **63 VERIFIED**, **2 FALSE** (repair 17a and 17b, both small), **7 UNVERIFIABLE**
here (a past `git status`, a past `uptime`, stage 3's key, the images' tool versions and `paca`, the Windows box's
state, the carried price, panel 156's carried Go precedent). The consequential findings are omissions, not falsehoods:
repairs 1 to 16. Nothing was written outside the repository's root; nothing in `r-3321-scratch` or any seat's folder
was written.
