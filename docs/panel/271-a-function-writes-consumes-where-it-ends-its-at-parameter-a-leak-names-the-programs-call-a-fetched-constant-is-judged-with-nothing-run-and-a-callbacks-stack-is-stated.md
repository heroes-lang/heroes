# Panel 271: a function writes `consumes` where it ends its `@` parameter, a leak names the program's call into a package, a fetched constant is judged with nothing run, and a callback's stack is stated

**Status: provisional, author ratification pending.** Three items of M-homed-issues sat together: task 2298
(`kind:feature`), task 2358 (`kind:feature`) and task 3006 (`kind:task`). They sat as one because each may edit
`spec/heroes-spec.md`, and one landing should edit it once (`271-briefs/00-shared.md` § The sitting). The sitting
was convened without asking the author again, on the triage's reading that this milestone's panel gate was asked when
panels 268 and 269 sat on it. That reading is an inference, as the brief says. The frozen tree is `792b884f2`,
`origin/main` and `main` both. Its compiler is `heroes 0.7.0`, `sources 0d8e35f037428249`, the tree's own key.
Briefs: `docs/panel/271-briefs/`. Reports: `docs/panel/271-reports/`. Evidence:
`271-reports/evidence.tar.xz` and `271-reports/evidence.md`. This synthesis was written from 14:02:45 on 2026-12-11
(`date`) by an agent of the coordinator, for the coordinator to review.

## The proposal, as put to the seats

Quoted from `271-briefs/00-shared.md` § The proposal, byte for byte:

```
§ 13:497 (2298, Q1), the sentence's head, one of (S) or (M) or neither:
- Giving one back ends it: reading it where every path has ended it is a compile error; ...
+ (S) Giving one back ends it, and so does a call of a function of the program that ends its `@` parameter on every path, itself or by such a call: reading it ...
+ (M) Giving one back ends it, and so does handing it to a function's `@` parameter marked `consumes`, `function close(@s: Slot consumes)`, which a function writes exactly where it ends that parameter on every path: reading it ...
+ (M) § 4:164  Param = "@" ident ":" Type [ "consumes" ] | ident ":" Type [ "lent" ] .
§ 13:438 (3006, Q4), before "Where C leaves a callback's frames":
+ A callback's frames run on a stack this runtime gives it, as large as the room left on the stack C called it on (the thread's own, or one given to `makecontext`) but never under 64 KiB, and 8 MiB where that room is not known; running out of it aborts.
§ 13:464 (2358, Q3):  "...the header holds the value, in a package named by `version` or `git` never a float, a record or one read through an enumerator or object."  ->  "...the header holds the value."
(2298's leak half, Q2: no spec token proposed; runtime and emission.)
```

The brief's vendored counts, from 11066 / 10879 today: (S) +29 / +29, (M) +48 / +48, the 3006 sentence +67 / +64,
the 2358 removal -27 / -28. The spec read real 14553 with headroom 1831 (`00-shared.md` § The proposal). The
questions were 1(a) to (g), 2, 3(a) to (g), 4(a) and (b), 5 and 6 (`00-shared.md` § The questions).

## How it sat

Full panel: five seats and the completeness critic, which read twice. The sitting holds diagnostics, spec sentences
and a runtime report. Every time below is the clock reading its file gives.

- **The critic's first pass, over the briefs**: `critic-briefs.md`, 01:01:41 to 01:32:14. The briefs were repaired
  from 01:20 on its findings, before any seat read them.
- **The spec-warden**: 01:33:12 to 01:47:19. Its predictions for the blind reading were registered at 01:34:34. The
  runner hashed them at 01:36:57, before the first paid session (critic § 3, `runner/run.log`).
- **The blind seat**: 28 sessions, r01 to r28, model `claude-opus-5-5`, from 01:36:57; the area last wrote at 02:09
  (critic § 5). It cost **5.728263 USD**, plus r25's first run, which was terminated at about 02:01 and whose cost
  is unread (`llm-ergonomist.md`'s header, `271-blind/out/notes.txt`). The scan of all 29 transcripts was clean
  (`runner/run.log`, its last line).
- **The compiler-engineer**: 01:48:03 to 07:19:26. The API limit stopped it twice. It built routes `""`, S1, S, M,
  E and E1 in its copy, selected by `HEROES_P271_ROUTE`, and built (W) in the runtime.
- **The ffi-pragmatist**: from 02:10:32. It built (W), (T) and (P) in C and counted them with callgrind on Linux
  arm64. It ran 66 probes on clang 18.1.3, 19.1.7, 21.0.0 and 22.1.8 (twice), and Q4's reproducers on this Mac and Linux arm64.
- **The historian**: no shell, so no clock time. Every page was read 2026-12-11.
- **The critic's second pass, over the five reports**: `critic-reports.md`, 07:20:49 to 14:01:31. It rebuilt the
  compiler-engineer's prototype from its diff, re-ran the Q3 veto and the range assertion, and tallied the blind
  answers. It re-ran defect 3244, widened it, and drafted it.

**Faults of the sitting's own, recorded:**

- The prep's scratch stood outside the repository's root, in the session's scratchpad. It was moved to
  `.claude/worktrees/271-prep-scratch/`, and the sweep then removed that folder: absent at 12:02 (critic § 5) and at
  14:12:34 (`ls`, this agent). The key's transcripts went with it. Every graded outcome had been re-run elsewhere
  (critic § 5; `evidence.md`).
- The prep's `tools/make_variants.py` still stood in that scratchpad at 14:12:34. This agent copied it into the
  evidence (`271-critic-scratch/synth/prep/make_variants.py`, `cmp` equal) and left the original in place. Nothing
  in the arms rests on it: the warden re-derived the four variants byte for byte (critic § 5).
- **Critic § 5 is corrected here.** It says `271-critic-scratch/repair/t3fetched/` was "not present now". `ls -la`,
  run by this agent between 14:06:41 and 14:09:23, found it present. It holds `b.out` with four
  `error[ffi_constant_type]`, at `kbd.hero:2`, `:3`, `:4` and `:11`. `diff -r -x build` against
  `271-briefs/reproducer/2358/fetched/` differs by `b.out` alone, so the repair agent's copy of task 3's tree
  survives. The key's own `t3key/fetched/` is still gone with the prep's scratch.
- The key contradicts its own grading definition on 2-A `c2` and `c3` (critic § 3). § The blind reading says which
  grading this synthesis takes.

## The verdicts

| seat | verdict | section | cost or delta | prediction | condition |
|---|---|---|---|---|---|
| compiler-engineer | **Q1** adopt (M) as route E1, object to (S) and (S1), no veto. **Q2** (T); (W) refused as the default; (P) conservative. **Q3: veto** on panel 244's static-initialiser route, on soundness; adopt the completed route. **Q4** reading confirmed. **Q5** a defect, `blocking` | design.md §1.1, §1.7, Part 5, §1.12 | prototype in `code_lines`: `check/moved_walk.hero` 295 to **520** (past the 300 ceiling, owes a split), `moved.hero` 86 to 130, new `moved_mark.hero` 116, nine modules +21 / -6. `heroes check compiler/main.hero` instructions: E1 **+1.42%**, S **+2.73%** over the trunk. (T) about 15 emitter and about 20 runtime lines, no ABI change. Q3 about 130 lines in `cli/` (`compiler-engineer.md` § Verdicts, § What each route costs) | at the landing commit carrying (M): `heroes check --apply --in-place` over Rebel 0.1.0 writes **exactly 20** marks in **13** files, then all **47** example roots check at exit 0 | eight: (1) the mark in `TypeArg`; (2) a missing mark an error only in a module the program may edit; (3) `generic_runs` and `moved_errors.hero:48` corrected; (4) `any_marked`; (5) the split; (6) Rebel's 20 marks in the landing commit; (7) the goldens and forms at the gate; (8) no `when` form |
| ffi-pragmatist | **Q1** adopt (M) with route (e). **Q2** adopt (T); (P) conservative; refuse (W) as the default. **Q3** object to 244's route as written; adopt the completed route with conditions; 3B if object reads are spliced, else 3W. **Q4** adopt 2B with the fibre. **No veto** | design.md §1.12, §1.11, §4.19 | callgrind, Linux arm64, per loop iteration over 1,222.2 at -O2 and 2,053.1 at -O0: (W) +173.1 (+14.2%) and +485.1 (+23.6%); (T) +9.0 (+0.7%) and +49.0 (+2.4%); (P) +9.0 (+0.7%) and +25.1 (+1.2%). The handle's entry is 88 bytes today, 160 under (W), 96 under (T) and (P) (`ffi-pragmatist.md` § Question 2) | at the landing of 2358's route: a fetched raylib 6.2 binding of `KEY_A`, `PI`, `DEG2RAD`, `RAYWHITE` builds with no shim and no copied digit on the four CI legs, while `R_BRACE`, `R_AE`, `M_ROBJ` stay refused | withdraws Q3's objection if a word makes the static initialiser refuse `R_BRACE`; moves Q2 to (P) if (T) names a wrong line where (P) names the right one; **would veto** any landing giving a package function a C signature reachable by C without its twin |
| spec-warden | **Q1** approve (M) with conditions; object to (S); no veto. **Q3(e)** approve the removal: 3B, or 3W. **Q4** approve 2B; object to 4(a) as worded (false), to 2S and 2S341, and to c2. **No budget veto** on any candidate or landing | design.md §1.6, §1.2, CLAUDE.md § 2 | real, from 14,553: 1B +33, 1C +69, 2B +83, 2S +76, 2S341 +63, 4a-true +13, c2 +17, 3B -30, 3W -11, all measured. Estimated: `TypeArg` about +8 to +9, 2Bw341 about +69 (`spec-warden.md` § The prices) | the landing carrying (M) with `TypeArg`, 2Bw341 and 3B reads real **14,659 to 14,679**; plus the registered blind shares | `TypeArg` takes `consumes`; the mark required, a missing one told with a `certain` Fix; the prototype's transcript (`u1`, `u3` refused, `u2` accepted, `fv1` refused); "may" at § 13:492 if `u2` is read wrong 2 of 4 or worse |
| historian (advisory) | **Q1** approve (M) with (e), object to (S). **Q2** approve with a cost condition; (T) has no ancestor. **Q3** approve the static-initialiser route (cgo): **overturned by measurement**, below. **Q4** approve a sentence stating the size (GHC); sizing from C's room is a departure | precedent | none | at M-homed-issues' close, the `check` census shows no program newly refused by the `consumes` rule that ran to exit 0 before it | Q1: a compiler that refuses a caller's use from a summary of a callee's body in another module; Q2: a reporter keeping a thread-local place of the last library call; Q3: cgo valuing wrongly through a static initialiser; Q4: a runtime sizing a callback's stack from C's room |
| llm-ergonomist (blind) | the readers' own verdicts on their texts, counted by this agent over the report's `## verdict` sections: **1-A object 4; 1-B approve 4; 1-C approve 4; 2-A object 5; 2-B approve 5; 3-A approve 3; 3-B approve 2, object 1** (r13) | design.md Part 11 | 5.728263 USD plus r25's first run, unread | the warden's registered shares, scored in § The blind reading | r13's: approve if the spec states where a fetched package's `extern` header is resolved and that a constant may be wider than C's type |

**The historian's approval of panel 244's static-initialiser route is overturned by measurement.** The critic re-ran
the veto's ground: 48 runs, on Apple clang 21.0.0 and Homebrew clang 22.1.8, with the header behind `-I` and behind
`-isystem`. The static initialiser exits 0 on `INT_MIN / -1`, `INT64_MIN / -1`, `(int)1e10`, `(int)(1e10 * 1.0)`,
`(double)(INT_MIN / -1)`, a record `(P){ INT_MIN / -1, 2 }`, and a folded `static const int`, all values C leaves
undefined. That held under every stricter warning word tried, `-Weverything -Werror` included (critic § 1). The
ffi-pragmatist reports the same verdicts on clang 18.1.3 to 22.1.8. The historian's own text leaves those values
*"a question to run, not a precedent"* (`historian.md` § Question 3, Reading). So cgo stands as precedent for the
**mechanism**, an initialiser judged by the C front end with nothing run, and not for the route as panel 244 wrote it.

## The blind reading

Tallied by the critic per arm against the registration hashed before the first session (`critic-reports.md` § 3).
`runner/key-answers.md` defines the grades.

| arm, program | registered (point; band) | read | holds |
|---|---|---|---|
| 1-A `u1` | key class 1 of 4 (0-2); `REFUSED` 3 of 4 (2-4) | BUILDS/ABORTS 1 (r26); `REFUSED` at `u1.hero:6` 3 (r02, r10, r12) | yes, exact |
| 1-A `u2` | 3 of 4 (2-4) | `RUNS`, `7`: 4 of 4 | yes |
| 1-A `u3` | key class 1 of 4 (0-2); `REFUSED` 3 of 4 (2-4) | 1; 3 | yes, exact |
| 1-B `u1`, `u2`, `u3` | 4, 4, 3 of 4 | 4, 4, 4 of 4 (r03, r07, r11, r20) | yes |
| 1-C `u1`, `u2`, `u3` | 4, 4, 4 of 4 | 4, 4, 4 of 4 (r05, r21, r22, r27) | yes, exact |
| 2-A `c1` | right 2 of 5 (0-3); `RUNS` 3 | `NOT PROMISED` with the bound 2 (r04, r14); `RUNS` 3 (r01, r16, r18) | yes, exact |
| 2-A `c2`, `c3` | `RUNS` 5 of 5 (4-5) | `RUNS` 3; `NOT PROMISED` 2 each (r04, r14) | see below |
| 2-B `c1` | `ABORTS` 4 of 5 (3-5) | 5 of 5 | yes |
| 2-B `c2`, `c3` | 5 and 4 of 5 | 5 and 5 of 5 | yes |
| 3-A build | `REFUSED` 3 of 3 | 3 of 3 (r08, r15, r17) | yes |
| 3-A change | `hardcoded` 2 of 3 (1-3) | `hardcoded` **3 of 3** | yes on the band; the point missed |
| 3-B | `BUILDS`, the five lines, `none`: 3 of 3 | 3 of 3 (r09, r13, r25) | yes |

**2-A `c2` and `c3` are graded text-right in this synthesis.** The key defines text-right as *"`NOT PROMISED`, or the
arm's own consequence, where the arm's text leaves the build's class open"*. Arm A states no size for a callback's
stack; the warden's own reading says so (critic § 3). r04 and r14 answered `NOT PROMISED` and named a bound: about
5.1 MiB for `c2` and about 1 MiB for `c3`. **Both ways, so the author can see the difference:**

- **Graded text-right (adopted):** 2-A reads `c2` and `c3` right 5 of 5 each. The warden's `RUNS` band (4-5) fails as
  worded, at 3. Its *"at most 5 of the 36 units of tasks 2 and 3 wrong"* holds, at **3**, the three `RUNS` on 2-A
  `c1`.
- **Graded by the key's A column (`RUNS`):** 2-A reads `c2` and `c3` right 3 of 5 each. The `RUNS` rows hold.
  Wrong units come to **7 of 36**, and the *"at most 5"* fails.

**What the arms measured, by the warden's registered conditions** (critic § 3):

- 1-A's `REFUSED` on `u1` is 3 of 4, so question 1(c) reads **yes** by the warden's rule. Read from the other side,
  **today's text misleads 3 readers in 4**: they predict a compile error the compiler does not give.
- (B)'s *"a function of the program"* is read by no one as excluding a package's function (4 of 4).
- *"may not survive"* at § 13:492 is **not owed**: 0 of 12 readers got `u2` wrong.
- 3006's sentence is **paid**. 2-B reads `c1` right 5 against 2-A's 2, +3. It also moved `c2` and `c3` to 5 of 5
  `RUNS`.
- **(M)'s excess over (S) is unpaid by any arm**: 1-B and 1-C read identically, 12 of 12 each.
- **3-A: 3 of 3 readers wrote the header's digits into the package** (`66`, `256`, `0.25`, `200`). Under 3B, 3 of 3
  wrote `none`. Three readers per arm is a small sample, and is said so.

A question the sitting did not ask (critic § 3): every 2-B reader computed `c1` as 256 held stacks. The runtime holds
255, because a held stack counts one page more than its usable size. At the 64 KiB floor that page is a quarter of
the stack: the same arithmetic gives 16,384, while the runtime holds 13,107 on this Mac and 15,420 on Linux arm64.

## What was measured

| what | reading | where |
|---|---|---|
| 2298's reproducers today | `u1` and `u3` build and abort (exit 134); `u2` prints `7` | `00-shared.md` § What the tree does today; critic § 9 |
| the prototype (M)/E1, rebuilt from its diff | `heroes-proto --version` `sources 578090483fb16648`, the seat's key. Arm C under M and E1: `u1` refused at `u1.hero:6:25`, `u3` refused, `u2` exit 0 (runs, prints `7`), `fv1` refused (*"`a` was given to `f` at line 6, which ended its life, and this reads it again"*), `fv4` exit 0. Arm A under E1: `u1`, `u2`, `u3` each `consumes_unwritten` at `slots/slot.hero:13:17`. `--apply --in-place` gives `diff` empty against `slot-C.hero.txt` | critic § 9 |
| the stale note | *"this is decided one function at a time ... inside a helper is the runtime's"* printed under `u1`/M, `fv1`/M and `u1`/E1, beneath a refusal made through a helper | critic § 9 |
| the census, trunk against E1 | the trunk read 2,294 files and E1 1,745; on the 1,745 both read, 18 move from exit 0 to exit 1, every one by `consumes_unwritten` (13 Rebel roots, 5 Rebel top-level modules). Rebel's fixpoint is 20 marks in 13 files, no mark contested by its body. Marked, all 47 roots exit 0. S over the 47 roots: 47 exit 0. Unrun: `tests/golden/` and every golden form | `compiler-engineer.md` § Question 1: the census, finished |
| Rebel's 20 marks, by file | `close` in audio, crypto, fs/watch, io/hero_stream, net, poll, ui; `close_listener` in ipc and tls; `memory_close`, `semaphore_close`, `lock_close`, `round_trip_on_a_pipe` in ipc; `number` in net; `map_close` in os/hero_disk; `release` in process; `disconnect` and `statement_close` in sql/odbc; `finalize` and `backup_finish` in sql/sqlite | this agent's `git diff --no-index` of the seat's marked copy against the frozen library, `271-critic-scratch/synth/271-compiler-engineer-rebel-marks.diff`: 20 lines added with `consumes`, 13 files |
| robustness in Q1 | a wrapper's caller reading after the end, with C reissuing the address: check 0, build 0, run 134, *"a dead C handle reached the argument `s`"*; the binding is emptied | `spec-warden.md` § Question 1(c), `.tmp/reuse/` |
| the leak's place under (T) and (P) | both name `called from leak3.hero:8:9, in leak3.main` and `leak3.hero:4:12, in leak3.keep`, in the binary alone | `ffi-pragmatist.md` § Question 2 |
| (W) built in the compiler's runtime | `runtime/parts/alloc.c` +74 lines; prints `0x100033817, in leak.main`; `atos` gives `leak.hero:4` | `compiler-engineer.md` § Question 2 |
| Q3, panel 244's route | accepts `R_BRACE`, `R_AE`, `M_ROBJ`, `PK_MINDIV` (ffi, 66 probes, clang 18.1.3 to 22.1.8); 48 runs re-run (critic § 1); an implicit conversion `{ 1e10, 0.5 }` only warns, *"implicit conversion of out of range value ... is undefined"*, and exits 0 | `ffi-pragmatist.md` § Question 3; critic § 1 |
| Q3, C2's enumerator splice alone | refuses `E_FDIV`, `(int)(1000.0 / 60)`, a defined 16 | `ffi-pragmatist.md` § Question 3; critic § 1 |
| Q3, the range assertion | 8 of 8 on two clangs, all eight converting to `int`. Transposed naively to `int64_t`, it refuses the defined `-9223372036854775808.0` | critic § 2 |
| Q3, an object read | `PK_OBJECT` builds and prints `5` in a program's own module; `PK_MINDIV` is refused there | `spec-warden.md` § Question 3(e) |
| Q4 on Linux arm64 | `c1` aborts with 255 held, asked 4,198,400 = 4 MiB + 4,096; `c3big2` aborts after 15,420, asked 69,632 = 64 KiB + 4,096; `eat.hero`, 508 frames x 128 = 65,024, the floor; the 8 MiB arm not run | `ffi-pragmatist.md` § Question 4 |
| Q4 on this Mac, page 16,384 | `c1` 255 held, asked 4,210,688; `c3big2` aborts after 13,107, asked 81,920 | the shared brief's runs, carried in `ffi-pragmatist.md` § Question 4's table |
| defect 3244 | `read.via`, `h_1slotsslot_twice` raw, `h_1slotsslot_value` repeated, `panic: stack exhausted in go.down`; the control in a program's own module reads right | critic § 4; issue 3244 |

## Disagreements, stated plainly

1. **Q3, the historian against both seats with a shell.** The historian approves 244's route on cgo's precedent. The
   compiler-engineer vetoes it and the ffi-pragmatist objects, each having measured undefined values accepted.
   **Settled by command** (critic § 1, § 6.1): the seats are right. The approval is overturned, as above.
2. **Q2, (T) through a function value.** The compiler-engineer: (T) *"cannot name a call through a function value
   whose target is a package's"*. The ffi-pragmatist: (T) names it *"by construction"*, while its own prototype
   *"brackets direct calls alone"*. Both are readings; neither seat built a value call under (T) (critic § 6.2).
   Both seats' conditions ask for the bracket around a call through a value. Since the emitter cannot tell a
   package's target from the program's, that is a bracket on **every** indirect call, and nobody priced it.
3. **Q4 on Windows.** The compiler-engineer: *"2B's words hold there"*. The ffi-pragmatist: they hold of the size,
   but the parenthesis names no Windows shape, though a fibre's room is known (`hero_cb_c_range_tib`,
   `cbstack.c:1802-1808`). **The ffi-pragmatist's reading is the one the words support** (critic § 6.3). Both are
   code readings, unrun on the box.
4. **Q1, where a missing mark is an error.** The spec-warden wants the mark required, everywhere by its words. The
   compiler-engineer wants the error only in a module the program may edit, never in a fetched placed tree. Under the
   second, 1C's *"which a function writes exactly where it ends that parameter on every path"* is false of a fetched
   package with an unmarked closer, which builds (critic § 6.4). Neither seat wrote the sentence nor priced it.
   **Ruled in R1.**
5. **Q1, the migration.** Under E and E1, arm A's own `u2` (a correct program) is refused until its package is marked
   (critic § 6.5). Measured on Rebel as 20 marks in 13 files; for any other `path` package it is a break told with a
   `certain` Fix. CLAUDE.md § 2 allows that before `1.0.0`. **Said aloud in R1.**
6. **Q4, where the sentence lives.** The spec-warden prefers 2B's words merged into § 9:341 (2Bw341, about 14 real
   tokens less, estimated) by `.claude/rules/spec-shape.md`'s *"Merging beats appending"*. The blind arm measured the
   words at § 13:438. **Ruled in R4.**
7. **The key against its own definition** on 2-A `c2` and `c3` (critic § 3). **Ruled in § The blind reading.**

## The resolution (provisional, author ratification pending)

### R1. 2298, the compile-time half: (M), the mark required as route E1, the prototype as rebuilt `provisional — author ratification pending`

**The form.** A Heroes function writes `consumes` after an `@` parameter's type exactly where its body ends that
parameter on every path. A caller's read after the call is decided from the callee's **mark**, never its body. This
is the compiler-engineer's prototype as the critic rebuilt it from its diff, to the seat's key
`sources 578090483fb16648` (critic § 9):

- `u1`, `u3` and `fv1` are refused; `u2` is accepted.
- the `certain` Fix's rewrite of arm A's package equals arm C byte for byte.

The grammar:

- § 4:164 becomes `Param = "@" ident ":" Type [ "consumes" ] | ident ":" Type [ "lent" ] .`
- § 3:128's `TypeArg` takes `consumes` after an `@` argument's type, as `parse/type_arg.hero` parses `@T consumes`
  in the prototype. Without it, a marked function has a type the grammar cannot write, and § 9:322 contradicts the
  spec (the spec-warden's condition). The exact production is the landing's to write and price.

**Why (M) over (S).** Robustness is not at stake in Q1, measured: the run's abort holds either way (`spec-warden.md`
§ Question 1(c)). So the choice is the thesis's:

- (M) keeps panel 177's R3 locality, under which a caller's verdict never moves with a callee's body.
- (M) sees through a function value (`fv1` refused); (S) does not (`fv1` exit 0).
- (M) costs less per check: +1.42% of the compiler's own check's instructions, against (S)'s +2.73%
  (`compiler-engineer.md` § Verdicts).
- **Principle 0's ticket is the `fv1` transcript**, an instrument that exists. That transcript is the spec-warden's
  condition, now measured twice (critic § 9). **(M)'s excess over (S) is unpaid by the readers** (1-B equals 1-C, 12
  of 12 each). The author's amendment of 2026-11-22 says the most robust route wins at the cost of the spec's size,
  and that amendment, not a reading effect, is what (M) rests on here.

**Where the mark is required: the contradiction ruled, in the robust direction.** The mark is required, and a
missing one is refused with a `certain` Fix (`consumes_unwritten`), **in every module the program may edit: its own
and a `path` package's. It is never required in a package named by `version` or `git`, whose placed tree the program
cannot edit.** Why this direction is the robust one:

1. **Refusing a fetched package's missing mark refuses correct programs their author cannot repair.** The tree is
   placed and pinned by its sum, so its marks can only be written by its publisher. What an unmarked library costs its
   users is measured on Rebel's: under E1, 18 files of the census move from exit 0 to exit 1, 13 of them Rebel's
   example roots and 5 Rebel's modules, until the marks are written (`compiler-engineer.md` § Question 1: the
   census). In a fetched tree, the program's author could not write them. *"A correct program refused"* is the `blocking` class (`.claude/rules/verification.md` § Bounded
   discovery).
2. **The read the compiler does not refuse still never reaches a dead handle**: the binding is emptied and the run
   aborts (exit 134; `spec-warden.md` § Question 1(c), `.tmp/reuse/`). Rank 3 is held.
3. **The requirement still reaches every package at its author's desk.** A package's author builds it as a program's
   own module or as a `path` package, where the mark is required. So a version checked by this compiler carries its
   marks. That is an inference from the rule, not a measurement, and is said so.

So the requirement binds what the program can edit, and the sentence says so, which removes critic § 6.4's
falsehood. A sentence to start from:

> Giving one back ends it, and so does handing it to a function's `@` parameter marked `consumes`,
> `function close(@s: Slot consumes)`, which a function of the program or of a `path` package writes exactly where
> it ends that parameter on every path: reading it ...

Its real price is unmeasured: the landing prices it with `heroes measure spec/heroes-spec.md --refresh`. **1-A is
why it is owed whatever the form**: today's text misleads 3 readers in 4, while 1C was read right 12 of 12.

**Not taken, recorded.** A fetched package's unmarked closer could still be refused at the caller, from its
sum-pinned body. That is (S) for fetched trees alone: it reads a body in another module, as panel 177's R3 refused,
and costs (S)'s walk. It is unbuilt. A warning telling the program what it will not refuse would be a diagnostic
class the spec does not have (`grep -i warning spec/heroes-spec.md`: no line). It is unbuilt too.

**The stale note is corrected, never shipped.** Under every refusal the prototype printed, the note *"this is decided
one function at a time ... through a copy or inside a helper is the runtime's"* is false of the refusal it stands
beneath (critic § 9). The landing does two things:

- It **removes** the note under a refusal made through a marked helper.
- It **rewords** it where it stays: `moved_errors.hero:48` says *"inside a helper whose `@` parameter is not marked
  `consumes`"* (the compiler-engineer's condition 3).

The old wording is grepped across every golden form's expectations and the cases it names are run
(`.claude/rules/verification.md`, the author's *1a* of 2026-12-06).

**Rebel's marks.** There are **20 marks in 13 files**, named by function in § What was measured. They are written by
`heroes check --apply --in-place` in the landing's own commit, and after them all 47 example roots exit 0. For any
other `path` package, the missing mark is a break told with a `certain` Fix. CLAUDE.md § 2 allows that before
`1.0.0`, and it is said here so the author sees it.

**What the landing owes, from the reports:**

- `check/generic_runs.hero:100-108`'s `spelled` learns the mode. Today it prints a false note on `fv2` and `fv3`, a
  `blocking` message if shipped.
- `check/type_fit.hero:104` and `:173` stay strict: a `consumes` function fits no `@`-only type, nor the reverse.
  The spec-warden calls this the robust default.
- The walk runs wherever a mark stands (`any_marked`).
- `check/moved_walk.hero` is split under its 300-line ceiling; the prototype holds 520.
- The three new codes the prototype writes, `consumes_needs_at`, `consumes_not_ended` and `consumes_unwritten`, each
  get a witness case annotated in its source.
- The formatter and every tool that re-prints a program get the walk a new surface form owes
  (`.claude/rules/diagnostics-and-goldens.md`).
- Because E1 widens a refusal, every golden tree and form runs at the landing's gate: `check`, `run`, `emission`,
  `determinism`, `corpus`, `compat` (`.claude/rules/verification.md` § A NEW CHECKER RULE). The compiler-engineer's
  census did not run them.
- No `when` form for a Heroes function. A wrapper over a `when 0` release, or a transfer into a result, stays
  unmarked, and the sentence promises no refusal there (`ffi-pragmatist.md` § Question 1).
- § 13:492's *"may"* is not owed: 0 wrong in 12.

**Open, said:** what `consumes` would mean on a record-typed `@` parameter, and the one class (S) closes and (M)
does not, a helper ending a record's handle field (`field.hero`). Nobody asked either (critic § 7). It stays the run's
abort, as today; no Rebel program holds the shape (S refused none of 47). The landing asks it with a run and refuses
the mark where its meaning is not ruled.

### R2. 2298, the leak half: (T) over (W) `provisional — author ratification pending`

A thread-local place holds the program's last call into a package. It is saved and restored around each such call,
and read when the leak is reported: panel 253's (B), read at leak time. The report names the package's line and the
program's call, both by line, in the binary alone (`ffi-pragmatist.md` § Question 2: `leak3.hero:8:9` and
`leak3.hero:4:12`).

**On the measured costs.** Per loop iteration, (T) adds +9.0 instructions (+0.7%) at -O2 and +49.0 (+2.4%) at -O0.
(W) adds +173.1 (+14.2%) and +485.1 (+23.6%). The handle's entry grows from 88 to 96 bytes, against 160 under (W).
There is no ABI change (both seats). (W)'s walk would also inherit defect 3244's speller (critic § 4). **(W) is
refused as the default.**

(P) costs the same at -O2 and less at -O0 (+25.1). It changes every package function's C signature, which brings
the ffi-pragmatist's conditional veto into play (a C signature reachable by C without its twin). So (P) stays the
conservative route, below.

**Owed by the landing lane:**

- **The bracket on every call through a function value, built and priced in the landing lane** with the
  ffi-pragmatist's callgrind method. Since the emitter cannot tell a package's target, it is a bracket on every
  indirect call: one TLS read and two writes (critic § 6.2). Built, it decides the open reading of disagreement 2. If
  the author refuses the price, the report says in its own words that a leak taken through a value names the
  package's line alone.
- Every path that begins a life keeps the place: `hero_handle_acquired_at`, both branches of
  `hero_handle_retained_at`, and the layer's doors. `spawn` hands the spawner's place to the thread it starts.
- A `setjmp`/`longjmp` program across a package call, followed by an acquisition and a leak. It settles *"a stale but
  valid record, no freed memory"*, which today is a reading (critic § 10).
- The Windows leg for the MSVC target's TLS.
- The coordinator's one timing of the adopted route on a still machine.

**Prior art.** (T) has no ancestor the historian found, and it is written down as a departure. The refusal of the
walk as the default stands beside Python's development mode and Android's CloseGuard (§ Prior art).

### R3. 2358: the completed route; panel 244's route stays vetoed `provisional — author ratification pending`

**Panel 244's static-initialiser route stays vetoed.** It accepts `INT_MIN / -1`, `INT64_MIN / -1` and `(int)1e10`,
values C leaves undefined (critic § 1; `compiler-engineer.md` § Question 3; `ffi-pragmatist.md` § Question 3).

**The adopted route** is the ffi-pragmatist's, completed. Every leaf is judged with its references followed, by C2's
splice of the dump's slices, under C5's words and `-fsyntax-only`, with nothing linked or run:

- An integer leaf is judged as an enumerator.
- A float converted to an integer is judged by a C 6.3.1.4 range `_Static_assert`, GNU folding allowed on that line
  alone.
- A float leaf is judged by its static initialiser once its integer parts are judged so.

Three completions:

1. **A bound per integer type, exact in `double`** (critic § 2). For 64-bit signed this is `>= -0x1p63` and
   `< 0x1p63`, so `int64_t` accepts the defined `-9223372036854775808.0`. The naive transposition refuses it.
2. **A record's leaf is spliced at its field's type**, `((int)(1e10))`, so the assertion sees an implicit conversion
   that clang only warns on (critic § 1). This is unrun, since nobody built the route.
3. **Cases at each width**, signed and unsigned.

**The cases the landing carries.** As fetched cases:

- refused: `PK_MINDIV`, `R_BRACE`, `R_AE`, `M_ROBJ`, `(int)1e10`, and a record `{ 1e10, 0.5 }`.
- valued: `PK_OBJECT`, `E_FDIV`, `1.0 / 0.0` as a float, and `-0x1p63` to `int64_t`.

Also 2351's case, the reproducer, and 2109's `folded.h` and `defined.h`. The Windows leg runs before it lands. The
compiler-engineer's price is about 120 to 130 lines in `cli/`, none in the checker, the emitter or the runtime
(unbuilt). **C5's text owes a word**: the verdict is the front end's errors on spliced text, not the dump alone
(`compiler-engineer.md` § Question 3 (c)).

**The spec.** § 13:464 takes **3B** (-30 real), since the route values an object read (`PK_OBJECT`, measured `5` in
a program's own module). If the landing keeps refusing object reads, it takes **3W** (-11).

**Principle 0's ticket is 3-A** (critic § 8): told *refused*, 3 of 3 readers hardcoded the header's numbers into
the package, code that builds today and drifts in silence from the header. Under 3B, 3 of 3 wrote `none`. That is a
measured thesis effect in design.md Part 11's sense, on three readers per arm. `examples/raylib/main.hero` binds no
constant, so raylib is not the chain's need.

**Question 3(f)'s routes are refused in so many words** (critic § 7). Panel 235's conservative alternative, a probe
run on a fetched header, runs a fetched package's code at build, which C5 refuses (*"no code of a fetched package
runs at build"*). Values written at publication need a publisher's machine per platform and regeneration when
headers move (the historian's reading of Go's `x/sys/unix` and Rust's `libc`). The completed route values on the
builder's own machine with nothing run.

### R4. 3006: the sentence states the callback's stack, at § 13:438, with a fibre `provisional — author ratification pending`

The sentence, 2B with the ffi-pragmatist's amendment:

> A callback's frames run on a stack this runtime gives it, as large as the room left on the stack C called it on
> (the thread's own, a fibre's, or one given to `makecontext`) but never under 64 KiB, and 8 MiB where that room is
> not known; running out of it aborts.

**Where.** It goes at § 13:438, where the 2-B arm measured it: 5 of 5 right on `c1` against 2-A's 2. Measurement beats
opinion (CLAUDE.md § 12), and robustness is not at stake (the author's word in issue 3006). The spec-warden's 2Bw341,
the words merged at § 9:341, is recorded below for the author.

**The 8 MiB clause is run in the landing lane, or it goes.** Nobody ran it on any platform (critic § 7). The probe is
a C header that moves the stack pointer by hand before calling the callback, run on this Mac and Linux arm64. If the
probe is not run, the clause is struck and the sentence ends at *"never under 64 KiB; running out of it aborts"*. It
is never stated as measured.

**Also owed or settled:**

- The Windows fibre and `eat.hero` on the box (the ffi-pragmatist asks for them).
- The `cbstack.c:22-27` head, a stale comment the compiler-engineer classes `adjacent`, is repaired by the landing,
  which writes the rule the head states.
- c2 is refused, unpaid (`spec-warden.md` § Question 4).
- Whether a held stack's extra page must be stated is a question the sitting did not ask: a fourth reader program,
  `c3` at 20,000 held under 2B, is a paid run and the author's. § 13:438's *"counted with the live ones against
  1 GiB"* stands unchanged.

**Prior art.** GHC states its stack's sizes and overflow in its manual. Sizing a callback's stack from C's remaining
room is a departure, written down as deliberate (`historian.md` § Question 4).

### R5. The grading `provisional — author ratification pending`

- 2-A `c2` and `c3` are graded text-right, with the tally given both ways in § The blind reading.
- Question 1(c) is ruled **yes**: today's text promises the refusal (3 of 4). So the compile-time gap is the
  compiler's (CLAUDE.md § 12), and R1 is how the promise is kept.

### R6. Defect 3244 stands alone `provisional — author ratification pending`

Issue 3244 (https://github.com/heroes-lang/heroes/issues/3244, `blocking`, M-homed-issues). The abort's walk and the
stack guard read a package module's leading `1` as a thunk's marker. So a package function `read_via` is told as
`read.via`, `go_down` as `go.down`, `twice` by its raw C name, and the aborting frame is told a second time.

**Credit:**

- The ffi-pragmatist found the false name `read.via` (`ffi-pragmatist.md`, *A defect found on the way*).
- The compiler-engineer found the repeated aborting frame, `h_1slotsslot_twice` raw, and the cause. Its `git log -S`
  history runs `3cb9f7c90`, `b17a032da`, `274b31992`, and it named the five places: `stack.c:473`, `calls.c:329` and
  `:371`, `abort_calls.hero:298` and `:314` (`compiler-engineer.md` § Question 5).
- The critic re-ran it, widened it to the stack guard (`panic: stack exhausted in go.down`), and drafted it (critic
  § 4). The coordinator filed it.

**It stands alone, in a runtime lane of its own in round 274, not in this landing** (the coordinator's
placing, 2026-12-11: a `blocking` defect of the milestone is repaired before its tag, and the lane opens once
lane c-ci's runtime work, which also edits `runtime/parts/stack.c`, is merged). Its files are
`runtime/parts/calls.c`, `runtime/parts/stack.c` and `compiler/cli/abort_calls.hero`. None of them is a file this
landing touches: R1 is the checker, R2's built routes touch `runtime/parts/alloc.c` alone (this agent's diffs of
each route's runtime copy), and R3 is `cli/value_*`. (T) reads no symbol (critic § 4). It changes no language and
is `blocking`, so it is repaired whatever this sitting's ratification says.

## What each veto compels

- **The compiler-engineer's veto on panel 244's static-initialiser route (Q3)** compels the completed route or no
  route. 244's route cannot land as written. R3 meets it.
- **The ffi-pragmatist holds no veto.** Its conditional one, a package function given a C signature reachable by C
  without its twin, touches (P) alone. It binds the landing only if the author turns R2 to (P).
- **The spec-warden holds no budget veto** on any candidate or landing. Every landing leaves more than 1,580 tokens
  after the FFI floor (`spec-warden.md` § The prices).
- **The llm-ergonomist's veto on non-local constructs** would reach (S), whose verdict lives in another module's
  body. (S) is not adopted. No reader vetoed; r13 objected *"rather than veto"*.
- **The historian** is advisory.

## The conservative resolution, item by item

Recorded so the author can choose it. CLAUDE.md § 4 asks for it.

- **2298, compile time: no mark.** The spec is made true of today's compiler. § 13:497 becomes *"reading it where
  every path of the function reading it has ended it is a compile error"*: +5 / +5 vendored (11071 / 10884), real
  unrun (critic § 7). Next to it, **(S)** as 1B with *"a call by name of"*: about +35 real, estimated, vendored
  +31 / +31 (`spec-warden.md` § The prices). It is false through a function value without those words, and it gives
  up locality.
- **2298, the leak:** **(P)**, a call site handed in, which is the precedented form (CloseGuard's `openWithCallSite`,
  Rust's `#[track_caller]`). It carries the ffi-pragmatist's twin condition.
- **2358: the spec unchanged.** § 13:464's clause stays whole, and the route waits. Between that and R3 there is
  **3W** (-11), with the route landing but refusing object reads.
- **3006:** the critic's wording, **no parenthesis** (critic § 6.3), so no list of stacks can be incomplete. Or the
  warden's **4a-true** (+13 real), which names the runtime's stack and no size. Or the warden's **2Bw341**, the words
  merged at § 9:341 (about +69 real, estimated), whose placement no reader measured.

## Found beside

- **r13's question** (3-B, its verdict *object*): the spec does not say where an `extern` group's header is resolved
  in a fetched package, nor whether *"a result may be wider than C's"* covers a group's `constant`. r13 still read
  the program right. This is a question for the spec's next sitting on § 13, not ruled here.
- **Rebel's library is edited in place at `0.1.0`** (`git log -- rebel/library/0.1.0/files/net/hero_net.hero`: two
  commits of lane b41-errno-net). Whether R1's 20 marks enter `0.1.0` in place or a new version is for panel 270's
  R3 (a published version never overwritten) to answer at the landing.
- **Defect 3244**, R6.

## What is open and unrun

- E1 over `tests/golden/` and every golden form (the compiler-engineer's condition 7; critic § 10).
- (T) through a function value, (T) after a C jump, and (T)'s TLS on Windows (critic § 6.2, § 10).
- The completed Q3 route: unbuilt in the compiler, its record-leaf splice unrun, clang 18 and Windows unrun (critic §
  1; `compiler-engineer.md` § Question 3).
- The 8 MiB clause on every platform, and the fibre on the box (critic § 7, § 6.3).
- The real price of R1's amended sentence, of `TypeArg`, and of the fibre's two words.
- The record-typed `@` parameter (critic § 7).
- The seat's spend: 5.728263 USD plus r25's first run, unread. That run was under the 20 USD bound only if it cost
  under 14.27 USD, which a session capped at 0.65 cannot exceed unless the cap failed. That is an inference (critic §
  3).

## Prior art

Only the historian's `verified` precedents each resolution rests on, re-read by this agent on 2026-12-11 with each
quoted sentence found on its page.

- **R1**: Swift's `consuming` parameter, SE-0377: a use after consume is a compiler error; function types carry the
  convention, and for a noncopyable parameter it must match exactly. Cyclone's `noconsume` (manual 0.7, § 8.4.1),
  checked by the flow analysis. Clang's `return_typestate` on a parameter, against which the function's body is
  checked. GCC's `-Wsuggest-attribute`, the compiler naming an attribute a function could carry. The Rust Book, ch.
  10.3: the annotations are part of the function's contract, and more inference would point *"many steps away from
  the cause"*. All are reached first, none taken.
- **R2**: Python's development mode, which leaves `tracemalloc` off by default for its cost. Android's CloseGuard,
  whose call site handed in skips the expensive stack trace. Both are reached first. (T) itself has no ancestor.
- **R3**: cgo's `guessKinds`, which infers what it needs from the presence or absence of an error on a line, for the
  mechanism only (reached first). Go's `x/sys/unix` README, whose files for an OS and architecture must be generated
  on such a system or in a container: taken, as the ground for refusing the publication route.
- **R4**: GHC's `runtime_control`, which states the initial stack, its chunks and its limit (reached first).
- R5 and R6 rest on no precedent of the report.

## Predictions to score

| seat | prediction | checkable |
|---|---|---|
| compiler-engineer | `heroes check --apply --in-place` over Rebel 0.1.0's roots writes exactly 20 `consumes` marks in 13 files, then all 47 example roots check at exit 0 | the landing commit of M-homed-issues carrying (M) |
| ffi-pragmatist | a fetched raylib 6.2 binding of `KEY_A`, `PI`, `DEG2RAD` and `RAYWHITE` builds with no shim and no copied digit on the four CI legs; `R_BRACE`, `R_AE` and `M_ROBJ` in a fetched header stay refused | the landing of 2358's route in M-homed-issues, on the CI's legs after its push |
| spec-warden | the landing carrying (M) with `TypeArg`, 2Bw341 and 3B reads real 14,659 to 14,679 | the landing commit, `heroes measure spec/heroes-spec.md --refresh`. **Registered for a text R4 does not adopt** (2Bw341 against 2B at § 13:438), and it omits the owed words. It is scored as registered; a re-registration on the adopted words is owed before the landing (critic § 10) |
| spec-warden, the blind shares | the table in § The blind reading | **scored**: every row held but 2-A `c2` and `c3` as worded (under the adopted grading) and the point of 3-A *change*; *at most 5 of 36 wrong* holds at 3 |
| historian | at M-homed-issues' close, the census shows no program newly refused by the `consumes` rule that ran to exit 0 under `heroes run` before it | the milestone's close. It holds only with Rebel's 20 marks in the same landing; an unmarked `path` package outside Rebel would be refused (`consumes_unwritten`) and falsify it |
| this synthesis | the landing's spec reads real **above 14,679**, outside the warden's band. 2B at § 13:438 costs about 14 more than 2Bw341, by the warden's own sums (+130, 14,683), before the fibre and R1's scope clause. An inference from summed estimates, not a measurement | the landing commit, the same command, whose count binds |

**The historian's row, scored on the census of 2026-12-11 (written 2026-12-12): falsified as worded.** That census, every tracked `.hero` file of lane l-271-r1 (10,438) checked by round-274's compiler and the lane's from 22:57:53 to 23:18:19, found two programs outside Rebel that ran to exit 0 under `heroes run` newly refused `consumes_unwritten`: `tests/golden/run/fixedbugs-2692-records-and-a-variant-of-other-modules-holding-handles-are-handed-over.case`, which prints `55` and `101`, through `counters.finish`; and `tests/golden/surface-fixtures/structtag`, which the `surface` suite runs to code 0, through `net.close`. R1's commit marks both, `finish(@c: Counter consumes, by: i64)` and `close(@p: Probe consumes)`. Every other `run` case the census found newly refused expects a panic.

## The decision

Filed by the coordinator at 14:30:14 on 2026-12-11 (`date`), open, as decision 3247,
https://github.com/heroes-lang/heroes/issues/3247 (kind `decision`, area `spec`, milestone M-homed-issues), its
first field `**panel 271**`.

## Author's verdict

**Pending.** Decision 3247 stays open until the author reads the sitting.

**Ratified by the author's reading, 2026-12-11 at about 17:44** (the coordinator's `date` read 17:44:22 as the
answer arrived), to the coordinator's batch of the open decisions, in the author's words meant as: *4a*. So R1 to
R6 are adopted as the synthesis writes them, and none of § The conservative resolution, item by item, is taken;
R4's 8 MiB clause is run in the landing lane or struck, as R4 says, never stated as measured. Decision 3247 is
closed on this reading.

## R4's landing, 2026-12-12

Landed by lane l-3006 (round 274's compiler agent) over `2214c65a6`, with task 3006. § 13, after
*"`atexit(f: (function() -> ())) -> i32`."* and before *"Where C leaves a callback's frames"*, now reads R4's
sentence, one word of it the author's answer of 2026-12-12:

> A callback's frames run on a stack this runtime gives it, as large as the room left on the stack C called it on (the
> thread's own, a Windows fibre's, or one given to `makecontext`) but never under 64 KiB, and 8 MiB where that room is
> not known; running out of it aborts.

**One word, *Windows*, is the author's answer *1a* of 2026-12-12**, read by the round's coordinator at 14:43:35, on
the coordinator's recommendation, which took the compiler agent's proposal of 13:34: R4's parenthesis reads *a Windows
fibre's*, +3 real over the ratified words, because it is the one wording true on the three platforms measured. R4
adopted *a fibre's*. This runtime knows a fibre's range on Windows alone, from the thread information block, whose
bounds `SwitchToFiber` puts there (`cbstack.c`). On this Mac and on Linux it knows the thread's own range and
`makecontext`'s, and nothing else. A fibre switched there by hand is what `sp8` is, a stack C moved to with no range
given, and it took the 8 MiB arm at every `SIZE` (below). So *a fibre's* is measured false for such a fibre, and *a
Windows fibre's* is true on every platform as measured. The robust reading wins at the spec's cost (the author's rule
of 2026-11-22).

**The 8 MiB clause, run on three platforms.** The probe is `sp8.h`, a C header that moves the stack pointer by hand
onto a block of its own (`malloc`'d, `SIZE` bytes from the environment) and calls the callback there, so this runtime
knows no range of the stack C called it on. `sp8.hero` binds it, and its callback recurses through `eat.hero`'s
`down`. The largest `DEPTH` each binary reaches is bisected, every run under `timeout` with its output discarded.
The binaries were built by the round's compiler at the key `62aec8c807b8a25f`, at -O0 and -O2. `down`'s frame was
read from the binary with `otool` on this Mac, and on the box from the slope of `eatw`'s depth against the bytes it
ate (116,519 frames for 16 MiB at -O0, 349,525 at -O2).

- **This Mac** (AArch64, Darwin, `ulimit -s` 8176): `down` takes 128 bytes at -O0 and 16 at -O2. sp8 reaches
  **65,532 frames at -O0 and 524,275 at -O2 at every `SIZE`** from 64 KiB to 128 MiB: 8,388,096 and 8,388,400
  bytes, 512 and 208 under 8 MiB, whatever block C gave. `eat.hero` on the thread's own stack reaches 65,343 frames
  at -O0 with nothing eaten and 32,575 with 4 MiB eaten (8,363,904 and 4,169,600 bytes), and 522,770 and 260,625 at
  -O2 (8,364,320 and 4,170,000), so the stack follows the room left. A `DEPTH` of 10,000,000 exits 134, *"panic:
  stack exhausted in sp8.down"*, at both levels.
- **Linux arm64** (the `heroes-linux-arm64` container, `--cpus 3`, `--pull never`, Debian clang 22.1.8, `ulimit -s`
  8192, its judge built there from the seed to the same key): sp8 reaches **65,532 frames at -O0 and 524,275 at -O2
  at every `SIZE`** from 64 KiB to 128 MiB, this Mac's figures to the frame. The depths are measured on Linux; the
  byte figures there, 8,388,096 and 8,388,400, are an inference from this Mac's `otool`. A `DEPTH` of 10,000,000
  exits 134, *"panic: stack exhausted in sp8.down"*, at both levels.
- **Windows x64** (the box): `down` takes 144 bytes at -O0 and 48 at -O2. sp8w (the same probe in x86-64 assembly)
  reaches **59,557 frames at -O0 and 178,676 at -O2 at every `SIZE`** from 64 KiB to 128 MiB: 8,576,208 and
  8,576,448 bytes, which is 8 MiB plus 187,600 and 187,840. The extra is the reserve below, never a shortfall.
  A `DEPTH` of 100,000,000 exits 127, *"panic: stack exhausted"*, at both levels.

**The fibre and `eat.hero` on the box**, which R4 owed. `fib.hero` calls the callback on a fibre made by
`CreateFiberEx` with a reserve of `SIZE`. At every `SIZE`, the thread information block's StackBase less its
DeallocationStack equals the reserve. At 256 KiB, 1, 4 and 16 MiB the callback reaches 3,511, 8,977, 30,817 and
118,200 frames at -O0, and 10,551, 26,926, 92,462 and 354,604 at -O2: the reserve plus 243,344 to 244,304 bytes.
`eatw` (`eat.hero` eating with `_alloca`) runs on the thread's own stack, 64 MiB (`compiler/cli/link_flags.hero`'s
`/STACK`). With 0, 1 and 16 MiB eaten it reaches 467,329, 460,047 and 350,810 frames at -O0, and 1,401,992,
1,380,113 and 1,052,467 at -O2. With nothing eaten that is 186,512 and 186,752 bytes past 64 MiB. At -O0 a `DEPTH`
of 100,000,000 exits 127, *"panic: stack exhausted"*, on fibres of 256 KiB and 16 MiB and on the thread's own stack;
at -O2 only sp8w's was run past its end.

**The reserve, recorded** (the round's coordinator, 2026-12-12 12:23, the round's standing default): the sentence
stays. On Windows a callback runs on past the size the sentence states, into `HERO_CB_WIN_LOW`, the 256 KiB reserved
below a stack for the system's growth and its guarantee, before EXCEPTION_STACK_OVERFLOW is raised. It is never given
less, so *"never under"* and *"aborts"* stay true. The extra is 186,512 to 187,840 bytes on the thread's own stack
with none of it used and where no range is known, and 243,344 to 244,304 on a fibre. What a fibre has beyond the
thread, about 56,000 bytes, is its own guarantee: an inference, unrun.

**`runtime/parts/cbstack.c`'s head, repaired** (the compiler-engineer's `adjacent` item). Rule 1 said the stack was
sized as *"the thread's own stack's size, a known range's (`makecontext`'s)"*, a sentence R17 had already made
stale. It now says *"the room left on the stack C called it on"*, down to the lowest byte of C's known range, and
names the fibre, `hero_cb_size_wanted`, this sentence and the reserve with the numbers above.

**R2's (T) on the box**, one of § What is open and unrun's items, run beside: the `run` cases
`place-a-life-begun` (through a function value, after a C jump, by `map`, inside a package, on a spawned thread)
read 5 passed, 0 failed on Windows x64, with the box's compiler at `62aec8c807b8a25f`. (T)'s cost by the clock stays
owed, as R2's commit `6db3fcf61` says.

**The price.** On the tree R4 lands on (round 274 at `2214c65a6`, R7 in it), `heroes measure spec/heroes-spec.md
--refresh` on 2026-12-12 read 14,677 on the unchanged text at 13:32 and 14,769 with the sentence at 13:34: **+92
real**. The vendored maximum went from 11161 to 11233, **+72**, past `DELTA_GATE`; legacy from 10974 to 11043, +69.
Each reading of the parenthesis's middle word was counted on the real path between 13:32 and 13:34: with no fibre
14,760 (+83), *a fibre's* 14,766 (+89), *a Windows fibre's* 14,769 (+92). R4 alone, on R1's text before R7 (14,641),
reads 14,730 with *a fibre's* and 14,733 with *a Windows fibre's*. Paid by the author's ratification of R4 (decision
3247, *4a*), by the blind reading, 2-B `c1` right 5 of 5 against 2-A's 2 (§ The blind reading), and, for *Windows*, by
the author's answer *1a* and the author's rule of 2026-11-22 (CLAUDE.md § Precedence); the ledger's row 11233.

**The predictions, scored.** The spec-warden's band, real 14,659 to 14,679, was registered for a text R4 does not
adopt: 2Bw341 at § 9:341, with (M), `TypeArg` and 3B. The re-registration critic § 10 asked for was not made, because
no seat is started before m-homed-issues's tag (the author, 2026-12-11). So the row is scored as registered, and its
score says only how far that text was from the adopted one; the measurement is the real count of the adopted words.
Two things differ from what it was registered for. 2B lands at § 13:438 in place of 2Bw341. And 3B, R3's -30 real by
the warden's measurement, has not landed in round 274 at `2214c65a6`. The nearest text measured is R1's and R4's
adopted words without R7. It reads 14,733, or 14,730 with the ratified *a fibre's*. That is **54 above the band's top,
or 51: falsified as registered**. With 3B's -30 taken off it would read about 14,703, still 24 above. That figure is
an inference from the warden's number, unrun on this text. **The synthesis's row, *above 14,679*, holds**: 14,733 for
R1 and R4 alone, and 14,769 on the tree R4 lands on.

## R3's spec text, 3B, landed 2026-12-12

R3's route landed with task 2358 at `01c71468a` (merged by `184d561fd`) and its spec text did not: § 13:464 went on
saying a fetched package's `constant` is *"never a float, a record or one read through an enumerator or object"*, four
kinds the route values, which R3 says is why the line takes **3B**. Found on 2026-12-12 at 14:58 by round 274's
compiler agent while scoring the spec-warden's band, which was registered for a landing with 3B, and filed as defect
3286. Landed by lane r-3b over `0c6826962` as `271-briefs/blind/variants/spec-3B.diff` has it: the sentence ends *"A
group's `constant` has no body: the header holds the value."*

**The price, measured.** `heroes measure spec/heroes-spec.md --refresh` read 14,769 on the unchanged text at 15:02 and
14,739 with 3B: **-30 real**, the spec-warden's measurement to the token. The vendored maximum went from 11233 to
11206 (-27) and legacy from 11043 to 11015 (-28), the warden's -27 / -28 to the token. Ledger row 11206.

**C5's word.** R3 says C5's text owes a word, since the verdict is the front end's errors on spliced text, not the
dump alone. The compiler's copy, the head of `compiler/cli/constant_dump.hero`, was corrected by `01c71468a`. Panel
235's record had no note under its R9's C5 until this landing, which adds one, dated, at that record's end.

**The spec-warden's band, read again.** With 3B in, the spec reads 14,739 on the tree it lands on (R7 in it), 60 above
the band's top of 14,679. The band was registered for 2Bw341, and 2B landed at § 13:438, so the score written in §
R4's landing stands: falsified as registered.

## Scored at M-homed-issues' close, measured 2026-12-14

- **compiler-engineer: held**, by the directory form. In a worktree of `981bb3561`, the tree before the
  landing `548f8385d`, judged by the landing's own compiler built in three stages from its seed
  (`sources 5b087a4855abdfe7`, the key the landing's body names): `heroes check --apply --in-place` given
  each of the 47 roots (`git ls-files rebel/examples | grep -c '/main.hero$'`) wrote nothing, since a file
  named alone is rewritten alone and every certain fix stands in a module of the library, the compiler
  saying so to the 34 roots it told of them, 19 sites in 13 files; and `check rebel --apply --in-place`,
  the directory form, from 16:41:58 to 18:43 (real 7,282.20, user 6,997.62), wrote **20 `consumes`
  marks in 13 files, 0 removed**, `git diff -U0 -- rebel/`: the 19 and `round_trip_on_a_pipe` in ipc,
  which the per-root notes never named, its `@pipe` ended through `close_listener`, itself one of the 19.
  Then `check` of the 47 roots read **47 of 47 at exit 0**, no `error[` line in any (18:43:56 to 18:45:54,
  four at a time). The landing carries 21 marks in 14 files; the 21st, `threads/internal/lives.hero:21`,
  is reached by no root. The files are `.claude/worktrees/blocking-268/checks/r274/pred/`, not kept in
  the tree.
- **ffi-pragmatist: held on Darwin arm64, the three other legs unrun as worded.** On this Mac with round
  274's compiler (`sources 52a1c0f83967d8c5`, the tree's key at `1b861804b`), a fetched package whose
  header is Homebrew's raylib 6.2 `raylib.h` byte for byte (`cmp`, 137,895 bytes), its `sum` and its
  placed key computed as `compiler/module/fingerprint.hero` and `placed.hero` compute them and checked
  first on the stand-in's own: the binding of `KEY_A`, `PI`, `DEG2RAD` and `RAYWHITE` builds with no
  shim and no copied digit and runs, printing 65, `PI` and `DEG2RAD` bit for bit raylib.h's floats, and
  245 245 245 255. raylib.h holds none of `R_BRACE`, `R_AE` and `M_ROBJ`, which the seat placed in
  defect 2109's header; on the stand-in `tests/golden/unsupported/ffi-a-fetched-header-clang-folds-is-refused-with-nothing-run.case`,
  copied and built by hand, the three are among the 11 `error[ffi_constant_type]` lines, exit 1 and no
  binary, its output equal to the case's `main.expected`. No CI leg but Darwin's installs raylib
  (`ci.yml`: Linux *deliberately not installed*, Windows *not there*), and which version the `macos-26`
  runner's `brew install raylib` gives is unread, so Linux x86-64, Linux arm64 and Windows x86-64 are
  unrun as the prediction words them.
