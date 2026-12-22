# Panel 275, what the briefs became after the critic's first pass

The critic's first pass is `critic-briefs.md`, findings F1 to F18, written between 08:14 and 08:29 on
2026-12-21. This is the coordinator's account of what each finding changed in `275-briefs/`, written from
08:30 that day (`date` read `08:30:06`). No seat had started: the four seats' worktrees the critic saw at
08:23 were the coordinator's, made empty at 08:15 so that a seat would not have to.

| finding | what changed, and where | the command behind a new fact |
|---|---|---|
| F1, panel 215's lock | 00-shared § 2 gains *A kind whose values are never copied has already landed*, § 3 gains panel 215, § 4's route A and Q4 point at it; `compiler-engineer.md` and `build-affine.md` start from `lock_copies.hero`; `ffi-pragmatist.md` gains item 7; `spec-warden.md` gains the ten readers as ground for its predictions | `wc -l compiler/check/lock_copies.hero` → 345; `sed -n 1,14p` of it; `sed -n 84,112p docs/panel/215-*.md` |
| F2, `(thread T)` is a handle whose copies § 11 makes legal | 00-shared § 4 gains Q0; `build-affine.md` counts threads and mailboxes apart; `spec-warden.md` item 3; `compiler-engineer.md`'s Q0 bullet; `historian.md` item 5 | `sed -n 110p` and `sed -n 393p spec/heroes-spec.md` |
| F3, the `retains` case held one name | 00-shared's Q3 rewritten on the two `retains`-result goldens; `compiler-engineer.md` item 3 and `ffi-pragmatist.md` item 2 name them | the critic's `git grep -l -E '\) -> [A-Za-z_?]+ retains'`, 14 files |
| F4, *every refusal rests on cost* was false, and one brief leaned | 00-shared § 3's last bullet rewritten with who vetoed what; Q1 asks whether the amendment reaches a veto on a core construct; `compiler-engineer.md`'s opening no longer says its veto ground is gone | `sed -n 314,319p docs/panel/145-*.md`; `sed -n 15,25p docs/panel/177-reports/ffi-pragmatist.md` |
| F5, routes nobody listed | 00-shared § 4: E split into E-scope and E-live, K and W added, B named among the refused with R; every seat's verdict line lists the seven routes; `compiler-engineer.md` builds one walk with three refusal points | `sed -n 243,247p docs/panel/177-reports/historian.md` for B |
| F6, a fourth case moves, and ten goldens pin the run-time stop | 00-shared § 1 item 3 says four; § 2 gains the ten goldens; § 4 gains Q8 | the critic's `git grep -l 'nothing has handed that address out since'` |
| F7, an arm changed one line and contradicted § 3 and § 11 | `spec-warden.md` item 2 asks each route's whole diff as a file; `llm-ergonomist.md` builds its arms from those files; 00-shared § 1 says the drafts are incomplete as diffs | `sed -n 114p`, `117p`, `393p spec/heroes-spec.md` |
| F8, task 1 had no trap | `blind/task1/task.md` rewritten: `total` of the counters still open, after the first is closed; `blind/reference/` holds two programs that fall in and one that does not, each run | `blind/reference/README.md`, the runs of 08:30 and 08:31, run again after `heroes fmt --in-place`: `w1` and `w2` `check` 0, `60`, exit 134; `r1` `check` 0, `60`, `52`, exit 0 |
| F9, task 2's score could not tell E from A | `llm-ergonomist.md` scores item 1 with the rule cited, item 2 and item 3 apart | |
| F10, the detector implements less than A's text | `build-affine.md` item 6; `llm-ergonomist.md` says an A arm's score names the reading that judged it | |
| F11, six an arm see only a gap of five | twelve an arm and a task; the arms decided once the seats have reported, two routes at most; 48 or 72 sessions; the ceiling asked becomes 20 USD | the critic's exact test and `python3 -I -c 'print(48*0.2375, 72*0.2375)'` |
| F12, `==` on a copy | 00-shared § 2: *three shapes*; `spec-warden.md` item 5 | the critic's `275-critic/task2/eq.hero` and `eq2.hero` |
| F13, the ffi seat's own predecessor | 00-shared § 3 quotes panel 177's ffi objection to A; `ffi-pragmatist.md` item 3 compiles it and reruns the eight programs | `sed -n 15,25p docs/panel/177-reports/ffi-pragmatist.md` |
| F14, the census's blind set | 00-shared § 5; `build-affine.md` item 4; `compiler-engineer.md` item 5; `rebel/examples/` named | the critic's four `check --brief` runs |
| F15, the negatives | 00-shared § 2 and § 4 name the grep each *none found* rests on; § 3 gains panel 177's historian approving A | the critic's greps, quoted there |
| F16, `blind/runner/` absent | `llm-ergonomist.md` says it is owed before the preflight and not there yet | |
| F17 minor | `moved.hero`'s list is lines 25 to 29 | |
| F18, the four questions | Q0, Q8, the question under route A, and Q6's *where it points* | |

**Not taken as the critic put it.** F11's smallest design is two arms. The arms are left to be decided
once the seats have reported, because which routes still stand is not known before, and a third arm is
kept possible within the ceiling asked.

**The four `.hero` files of `blind/`** were formatted with `heroes fmt --in-place` after the critic read
them (a blank line moved in each), since a commit holding one that is not canonical is refused; each was
checked and run again after it, and `blind/task2/main.hero` read `check` 0, `the new cell reads 2`,
`done`, exit 0.
