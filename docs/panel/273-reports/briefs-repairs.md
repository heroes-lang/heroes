# Panel 273, the briefs repaired after the completeness critic's first pass

Begun 2026-12-19 at 16:16:37 CET (`date`), in the sitting's worktree
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-273`, HEAD `4ff91abde` (`git rev-parse HEAD`:
`4ff91abdef186118057ed1846bcd3943ddb06d81`; `git status --short` at 16:15:06 read only `?? docs/panel/273-briefs/`
and `?? docs/panel/273-reports/`). Input: `273-reports/critic-briefs.md` § 0, repairs 1 to 17, and the coordinator's
four decisions (the full panel, since reversed by the author's instruction of 16:26; the review's evidence copied;
power; the `wd-msan-*` worktrees), and its instruction of 16:26 (the soundness lane; each seat's route kept as a
patch). One line per repair:
what changed and where, or why it was not applied. Every number here was produced by a command run in this pass;
the command is named beside it. No seat launched, no timing, nothing committed or filed.

## Facts this pass read first

- The tree's key: `7054be7c6f54261f` (`python3 -I -c "import sys; sys.path.insert(0, '.claude/hooks'); import
  provenance; print(provenance.tree_sources('.'))"`, 16:15:15). `python3 -I .claude/hooks/provenance.py` alone fails
  with `ModuleNotFoundError: No module named 'trees'` (`-I` keeps the script's folder off the path), so the briefs
  name the `-c` form.
- No compiler at that key stood within three levels of `.claude/worktrees/` at 16:15:15 (`find ... -maxdepth 3
  -type f -perm +111 \( -name heroes -o -name 'heroes-s*' -o -name heroes-next -o -name heroes-from-seed \)`, each
  asked `--version`): `r-3321-scratch/gate/heroes-s2` `4fbf40041f15faf9`, `heroes-s3` and `heroes-s4`
  `594008d12a2f6146`.
- The copies: `diff -rq .claude/worktrees/r-3321-scratch/review panel-273/build/p273-prep/review-r3321` printed
  nothing, 458 files on each side (`find -type f | wc -l`), 16:15:33; every one of the 86 files of
  `build/p273-prep/fix-r3321/` is equal by `cmp` to its namesake under `r-3321-scratch/fix/`, `report.md` among them
  (105 lines, `wc -l`).
- Power, 16:15:06: `pmset -g batt` *"Now drawing from 'Battery Power' ... 100%; discharging; 8:52 remaining"*;
  `pmset -g therm` *"No thermal warning level has been recorded"* (and no performance warning, no CPU power status);
  `pmset -g assertions` `PreventUserIdleSystemSleep 1`, Amphetamine's *Single-Use - System* assertion among its
  holders.

## The repairs

1. **Applied** (the coordinator's decision 2). The copies were checked before any path moved (above). Repointed:
   `00-shared.md` § Where it comes from, the review (`panel-273/build/p273-prep/review-r3321/`, with the reason and
   the two comparisons) and the lane's report (`panel-273/build/p273-prep/fix-r3321/report.md:80-84`); § Rules, *Your
   copy*, a seat now reads the copies and never builds in `build/p273-prep/` or `r-3321-scratch/`;
   `compiler-engineer.md` § 2 item 1 and `ffi-pragmatist.md` item 1, the shape and the scripts copied from
   `review-r3321/`. The one remaining mention of `r-3321-scratch/gate/` is the search for a compiler at the key, a
   reading of where binaries stood, not a path a seat copies from (rewritten under repair 4's line on the compiler).
2. **Declined, by the author's instruction of 2026-12-19, relayed by the coordinator at 16:26, to cut the work to fit
   two days**: the sitting stays in the soundness lane, `compiler-engineer` and `ffi-pragmatist`. Applied first, from
   16:20, on the coordinator's decision 1 (the head said *full panel, five seats*, with a table of five and question 16
   reworded); undone from 16:27, and `00-shared.md`'s head now says *SOUNDNESS*, by that instruction, with the
   critic's reasons kept (every route moves a runtime message a person reads; question 17 may amend panel 156's R1;
   panels 156 and 271 each sat with five seats, `ls docs/panel/156-briefs/` and `ls docs/panel/271-briefs/` read at
   16:20, five seat briefs each beside `00-shared.md`), and a table of the two seats with their copies, reports and
   route patches. Question 16 asks the two seats what the lane gives up per route. No `spec-warden.md` or
   `historian.md` was written; the two measurement files this pass made for the first under
   `build/p273-prep/spec-warden/` were removed at 16:27, and the spec's count is in `00-shared.md`'s spec bullet
   instead. **What the full panel would have added**: the blind reading, by a reader of the spec alone, of the three
   messages the routes would print (`stack exhausted in heroes_c`, `stack exhausted` with no name, or another name),
   and the spec-warden's measured price of any sentence a route would need; the synthesis says this is what the lane
   gave up.
3. **Applied.** `00-shared.md` § What the tree holds: the sentence *"Panel 156 found the same contradiction at another
   line"* is replaced by what was run: the same comment, moved (panel 156's file :77-78 quotes it at `stack.c:450-457`),
   its R2 (:133-140, the order at :138-139) never carried out (`git log --oneline -S 'Nothing is printed when the
   walk' -- runtime/`: one commit, `271669cf4`, 2026-09-15); two new bullets: the seven reports that name a function,
   four dropping a non-Heroes name (`stack.c:1581`, `os.c:603`, `stack_check.c:89`, `frame.c:227`) and three printing
   it (`stack.c:1791-1793`, `:2053-2055`, `:2069-2071`), each read with `sed -n` at 16:17; and defect 3323's class,
   `adjacent`, quoted from its § Class (`gh issue view 3323`, 16:16:53). Question 4 now names the three answers and asks
   whether the seven reports should answer one rule.
4. **Applied, widened by one finding.** `00-shared.md` § Rules has a new bullet, *In a container, never the Mac's
   binary names*: per-architecture names (`heroes-from-seed-linux-<arch>`, `heroes-s2-linux-<arch>`,
   `heroes-s3-linux-<arch>`), named twice on each harness line, each one's `--version` written. **The finding**: the
   harness's scratch is `build/harness-<pid>` (`tests/harness/main.hero:154-157`, `SCRATCH`, and :242, `SCRATCH + "-" +
   shell.pid()`), and two containers number their processes from 1, so two harness runs in one mounted copy from two
   containers at once can share a folder (an inference from the code, unrun); the bullet forbids that and gives the
   container-local copy as the route when both must run at once (lane r-3321's `/w2`,
   `r-3321-scratch/amd64-run-gates.sh:4`, read 16:18), results written back into `<copy>/build/p273-<seat>/<arch>/`. The
   build cache's sharing stays an inference, unrun (`compiler/cli/toolchain.hero:98-112`, read 16:17). Also in the
   compiler bullet: the tree's key by the command that works (`python3 -I .claude/hooks/provenance.py` alone fails,
   `No module named 'trees'`, 16:15:06), and the preparer's three stages in `build/p273-prep/compiler/` (`build.log`:
   seed's compiler `sources 6a6f271f7d98b0d9`, stage 2 `sources 66d3f5af643abfd2`, stage 3 `sources
   7054be7c6f54261f` at 16:21:40), with *no seat uses it*.
5. **Applied** (with the coordinator's decision 3). The clock bullet of `00-shared.md` § Rules is rewritten in four
   parts. (a) Taking it: the holder writes its expected end and, before the first timed run, waits for and writes a
   still machine (`docker stats --no-stream`, every container near 0% CPU; `ps -Ao pid,pcpu,etime,command`, no job of
   either seat). (b) While it stands: the other seat has nothing running, not only starts nothing; the coordinator
   holds still, its `r3321-amd64` and `wd-msan-*` included. (c) A holder that stops mid-clock: past the expected end,
   the coordinator clears the folder, never the other seat. (d) Power: `pmset -g batt` and `pmset -g therm` beside
   every reading, a timing on battery says so, and a `compare` straddling a change of power source is discarded; the
   readings at 16:15:06 quoted (battery, 100%, discharging; no thermal warning recorded), the author asked for mains
   power by the coordinator; the machine (`sysctl -n hw.model` `Mac15,13`, 4 and 4 cores by `hw.perflevel0/1.
   physicalcpu`, 16:19:37), and the hibernation at 1% charge (`pmset -g log`, *"2026-12-18 00:02:45 ... Wake from
   Hibernate ... Using BATT (Charge:1%)"*, read 16:21:59; `4ff91abde`'s body :33, *"hibernation from 23:55:41 to
   00:02:45"*), which Amphetamine's assertion did not prevent. The critic's own wording *"both seats' clocks on one
   power source"* is held as the per-comparison rule above; a rule across the two seats' separate comparisons was
   not added, each `compare` being judged alone.
6. **Applied.** `00-shared.md` question 9 gains three facts. C's rule, quoted from N1570 § 7.14.1.1p5, the
   committee's last draft of C11, read at `port70.net/~nsz/c/c11/n1570.html` at 16:19 (two verbatim clauses: *"the
   signal handler refers to any object with static or thread storage duration that is not a lock-free atomic
   object"*, *"other than by assigning a value to an object declared as volatile sig_atomic_t"*); `hero_entered`'s
   plain declaration (`heroes_runtime.h:1144`) against the plain thread-locals the handler already reads
   (`stack.c:631-632`). Panel 263's P4 slots, with their lines read with `sed -n` at 16:23: the doc
   `cbstack.c:2316-2328`, Windows :2344-2352, Darwin's key :2354-2362, Linux's local-exec :2364-2366 (the critic's
   *:2340-2366* narrowed to the arms); `alloc.c:1767-1775`. Which handler runs: `stack.c:111-118` and the yielding arm
   from :1062, Windows' ASan handler :1120-1124. `ffi-pragmatist.md` item 2 asks what a defined read would need and
   whether changing the header's declaration breaks a binding built against today's.
7. **Applied.** `00-shared.md` question 7 is now *Threads, `spawn` and the other stacks of one thread*: the three
   exhaustion arms (`stack.c:1910-1911`, :1914, :1915-1917, read 16:17), the coroutine shape, and the question of what
   proves a record belongs to the stack that ran out; question 15 gains the coroutine shape;
   `compiler-engineer.md` § 2 item 3 and `ffi-pragmatist.md` item 7 run it. The four Boost cases among the 16
   watchdog cases: `grep -l -i boost tests/golden/run/*watchdog*`, 16:17, four `fixedbugs-2919-...` names.
8. **Applied.** `--clock all` in place of `--clock build` in `compiler-engineer.md` § 2 item 5 and
   `ffi-pragmatist.md` item 5, with the reason (`tests/harness/latency.hero:5`, `--clock check|build|corpus|all`, read
   16:17). The count: `00-shared.md` now gives 149 lines (`grep -c`) and 150 occurrences (`grep -o ... | wc -l`, 16:17)
   of `hero_c_returned(&hero_here` in the seed; `compiler-engineer.md` counts its bracket and today's site with
   `grep -o ... | wc -l`.
9. **Applied.** `compiler-engineer.md` § 2 item 2 names the gate `.claude/rules/verification.md`'s table gives the
   files a route touches (`compiler/emit/**`: `emission`, `emit`, `determinism`, `wholes`, `descriptors`, `lldb`,
   plus `compiler/**`'s `canonical`, `layout`, `order`, `probe`, `records`, `seed`, `spec` and the compiler's own tests;
   `runtime/**`: `runtime`, `emission`), the fixpoint (stage 3 and stage 4 by `cmp`, `4ff91abde`'s body :6-7 and :24),
   and `entered.hero`'s test at :181, quoted (read with `sed -n 178,186p` at 16:17).
10. **Applied.** `00-shared.md` question 2 asks whether a bracketed report spells a name as the walk does, with the
    three names (`run/fixedbugs-2371-a-generic-instance-that-recurses-for-ever-is-named`, by `ls | grep 2371`;
    defect 3244's seven folders; the thunk, `stack.c:561-567`) and the `HeroPlace`'s spelling
    (`compiler/emit/stop_place.hero:46`, `literals`, and its test :226, read with `grep -n`, 16:17); question 15 gains
    one shape each.
11. **Applied, as a question to the seat, not a ruling.** `compiler-engineer.md`'s veto paragraph now quotes the
    walk's own admission (`stack.c:125-127`, read with `sed -n 123,127p`) and defect 3259's 16 run cases (`ls
    tests/golden/run | grep -cE '^fixedbugs-3259-.*\.hero$'`, 16:23), and asks the seat to say which bar it holds
    each route to, *never* or *no dead frame where today's walk names none*, and why. Choosing the bar for the seat
    was declined: it is the soundness judgement the seat's veto exists to make, and the brief's job is to make the
    choice visible.
12. **Applied.** `00-shared.md` § Rules has a bullet, *The amd64 container's known reds, before any route*, quoting
    `619479345`'s body :71-75 and :63-65 (`git log -1 --format=%B 619479345`, read 16:18), and asking the control at
    `4ff91abde` first. The emulation is named Rosetta from the same body's :8 (*"amd64 under Rosetta on this
    Mac"*); the critic's `docker top r3321-amd64` was not re-run, that container being the coordinator's.
13. **Applied.** `compiler-engineer.md` § 2 item 1: the neighbours' readings are of `dc5d1f4b1`'s and `619479345`'s
    runtimes; `b-deep` read `heroes_c` with both (`review-r3321/e5-shapes-amd64.txt` :9-16, `e5-shapes-arm64-bdeep.txt`
    :1-8, read with `sed -n` at 16:24) under the 16-frame limit since lifted (`stack.c:925-931`), and did not build in
    `e5-shapes-arm64.txt` (:17, :22, :27, :32; the critic named three of the four); so the control's `4ff91abde`
    readings come first and *not moved* is judged against them.
14. **Applied.** `00-shared.md` question 15: the fault's own symbol, on Linux (`symbols.c:205-206`, read with `sed -n
    203,207p`: `STT_FUNC`, defined, nonzero `st_size`, covering) and on Darwin (`stack.c:802-810`, `dladdr`), the
    Darwin half put as a question, unrun; the early return cited as `stack.c:1024-1025` (the critic's *:1024* is the
    lookup, :1025 the return).
15. **Applied.** `00-shared.md` question 13 adds `stack_check.c:87` (with `sp = 0`) and `frame.c:225-229`, which names
    through `hero_stack_symbol` with no walk (read with `sed -n 222,231p`, 16:17).
16. **Applied.** `00-shared.md` question 3 says the defect's shape cannot tell a sound scan from an unsound one, with
    `shape.h`'s prologue read with `cat` from the review's copy (the saves before the zeroing, both architectures), as
    an inference from the shape, unrun. The critic's *"3,072 + 16 bytes above the fault"* is written as *just above the
    3,072-byte frame*: by `shape.h` the saved pair sits right above the frame and the return address is its upper
    word, a reading of the code, not a measurement, so no byte count is stated. The stale words' names rest on the
    shape's `main.hero` (read with `cat` at 16:26: `down` calls `leaf`, the one caller of `heroes_c`, then recurses):
    they name `leaf` or `down` again, so an unsound scan may print the right name by accident.
17. (a) **Applied.** `00-shared.md`'s Windows bullet names the four constants and their rows (`grep -o 'why:
    [A-Z_]*NAMED_ON_WINDOWS' ... | sort | uniq -c`, 16:17:26: `FRAME_` 17, `CALLER_` 3, `CALLBACK_` 2, `INSTANCE_` 2).
    (b) **Applied.** `compiler-engineer.md` § 2 item 5: `CEILING` declared at `suite_layout.hero:49`, valued at :50
    (`sed -n 46,51p`). (c) **Applied.** `00-shared.md`: defect 3244's seven are `.case` folders, each holding
    `heroes.packages`, `heroes.toml`, `main.hero` and `main.expected` (`ls` of each of the seven, 16:22: seven alike).
    (d) **Applied.** `compiler-engineer.md` and `ffi-pragmatist.md` cite CLAUDE.md § 4, *"Seats veto on soundness"*
    (`CLAUDE.md:217`), as the ground of the wider veto, beside each agent file's own (`compiler-engineer.md:27-28`,
    `ffi-pragmatist.md:28-29`, read with `grep -n veto`). (e) **Applied** (the coordinator's decision 4).
    `00-shared.md` § Rules, *What no seat touches*: `r3321-amd64` and the worktrees `wd-msan-4ff91abde` and
    `wd-msan-dc5d1f4b1` (`git worktree list`, 16:17:26); `ffi-pragmatist.md`'s container line names them too. (f)
    **Applied.** `00-shared.md` § Rules, *Containers*: Docker's machine, 8 CPUs and 8,215,052,288 bytes, 7.65 GiB
    (`docker info --format '{{.NCPU}} CPUs, {{.MemTotal}} bytes'`, 16:17:26), shared by the four seat containers
    and `r3321-amd64`; an exit 137 is the machine's until shown otherwise.


## Beyond the critic's list

- **The route's patch** (the coordinator's instruction of 16:26): `compiler-engineer.md` § 2 item 7 and
  `ffi-pragmatist.md` item 9 ask each seat to keep its route as
  `docs/panel/273-reports/<seat>-route.patch`, `git -C <copy> diff 4ff91abde -- . ':(exclude)seed/heroes.c'` after
  `git add -N` of its new files (the command's form run read-only in `panel-273` at 16:28: 0 lines, exit 0), its
  `git apply --stat` and the key of the stage built from it in the report; `00-shared.md` § Rules, *Your report*,
  allows that one file beside the report, and the head's table names both patches.
- **The spec's count, for question 16**: `build/p273-prep/compiler/heroes-s3 measure spec/heroes-spec.md` at
  16:26:13 (`--version`: `sources 7054be7c6f54261f`, the tree's key): real 14739 (`claude-opus-5`, the pin of
  2026-12-12, digest matching), vendored maximum 11206, headroom 1645 against 16384, 14799 with the FFI floor's 60.
  Plain `heroes measure` reads the pinned record (`compiler/measure/pinned.hero:54-64`, the four constants, and the
  digest's comment :44-47, read with `sed -n`), offline: no
  request was made. Written into `00-shared.md`'s spec bullet with the sentences a route could touch (`:202`, `:341`,
  `:393`, by `grep -n` at 16:26) and panel 156's R6 (its file :172-181).
- **The compiler at the key**, built in `panel-273/build/p273-prep/compiler/` (16:15:26 to 16:21:40, `build.log`
  there, `TMPDIR` inside it), kept for the coordinator and named in `00-shared.md` as no seat's; its build also wrote
  the compiler's cache under `panel-273/build/`, which git ignores.
