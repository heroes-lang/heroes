# Panel 264, the blind reading of R2's words: the registration

Written 2026-11-29 from 11:35 (`date`) by the run's session (its brief:
`.claude/worktrees/rebel-scratch/coord/blind264-brief.md`), **before any session is drawn or run, the free preflight
included**. **Authorised**: the author's answer *2a* to `/decide`, 2026-11-29 at about 02:18, recorded under panel 264's
`## Author's verdict` (`docs/panel/264-a-handler-*.md`), meant as: *run the llm-ergonomist's blind reading on R2's words,
in panel 262's form, with a ceiling of 15.00 USD*. **15.00 USD for the whole run**, every session and the verdict's
included, counted by the runner's own `tools/spent.py` as panel 262 counted it; the runner stops before a session that
would pass it. Every number below is a command's, run by this session and named beside it; what was not run says so.

**The form is panel 262's** (`docs/panel/262-briefs/blind/registration.md`, its `registration-runner.md`, its session
brief and its tasks), adapted: two arms where it had three, one task of thirteen programs where it had two, the key
re-run by this session on the programs exactly as the readers get them, and the labels and rules turned to R2's three
insertions. Every change to panel 262's runner is a `diff -u` in `registration-runner.md` beside this file.

## The arms

Each arm is `spec/heroes-spec.md` whole, at a commit of branch `lane-spec` (`git show <commit>:spec/heroes-spec.md |
shasum -a 256`, run twice, the second time with `git cat-file`, the same digest; `wc`):

| arm | the spec the session reads | sha256 | lines, bytes |
|---|---|---|---|
| `r1` | **R1 alone**: `7c7a67798` (step 236b), panel 262's R1 landed over `main` by its anchors with panel 263's sentence kept; § 13 as `main` will hold it with R1 alone. Its bytes are the spec-warden's `r1-on-main.md` (`spec-warden.md` § Q2: *"sha256 `c1c920a8...2e24`"*), and differ from `main`'s spec (`38b714969`, `deca4f57...546b`) on line 438 alone (`git diff main 7c7a67798 -- spec/heroes-spec.md`: one line out, one in) | `c1c920a8007078f771506c9355aa55c64a13fdb7d35320a6a7733524e3f72e24` | 526, 37,449 |
| `r2` | **R1 with R2's words**: `54895bcb1` (step 236c), W0a, W1 and D narrowed as `.claude/worktrees/rebel-scratch/coord/spec-r2-words.md` quotes them | `41b67e83fe77861874163e45614353e893c643d74e328863ee45b1ddf1c412f8` | 526, 37,726 |

The two differ on **line 438 alone**, § 13's paragraph opening *"A callback is a **parameter**"* (`diff`: `438c438`, one
line each side); `7c7a67798` is an ancestor of `54895bcb1` (`git merge-base --is-ancestor`). **Label-stripped**: a
session's folder holds its arm as `spec.md`, never named; the two labels are letters drawn by `tools/make_sessions.py`
(`secrets.SystemRandom`, panel 256's method) from the letters standing in neither arm's name, written to `key.txt` alone.

## The task and its thirteen programs

**One task**, `task-t1.md` beside this file (`44616172...4901`): thirteen programs, each a Heroes file `pN.hero` and the C
header it names, the question what it does when it **runs on a Mac with a 64-bit Arm processor**; the verdict one of
`RUNS` (and every line), `ABORTS` (where it ends, and every line before) or `NOT PROMISED` (and the outcomes left open),
an abort's sentence, a confidence of 1 to 5. Linux is not asked (§ Not run). **The session brief** is panel 262's
`brief-session.md` byte for byte (`01855da511c5b0da778b0794175646721ec88e767920380f4b853844bc8c5fc8`, `cmp` with
`.claude/worktrees/262-llm-ergonomist/tools/brief-session.md`): `answer` per program (`verdict`, `abort`, `confidence`,
`sections`), `choice_points`, and `context`, *"whether any instruction, rule, contract, memory or document other than the
files in this directory reached your context"*.

**Each program is a shape whose answer the runs settle, taken from the runs and never from the words**: lane spec's
(`docs/panel/264-reports/spec-landing.md`, its `sc.h` modes, archived in `spec-landing.tar.xz` on `lane-spec`, `acfc896e...
db3fc`) and the critic's (`critic-reports.md` §§ 2, 4 and 7, its `shapes/` in `.claude/worktrees/264-critic2-scratch/`,
the compiler-engineer's `q2.h` and `as-shapes.h` `cmp` equal to that seat's copies), and the 2872 golden on `main`.

| program | from | what its C does | the word it reads |
|---|---|---|---|
| `p1` | `wd0.hero` (`q2.h`, `alt` 0) | a watchdog: SIGALRM lands in the program's `spin`, the handler on the interrupted stack `siglongjmp`s back into C's call; then C calls `after` | R1's end; the control for W0a |
| `p2` | `un1.hero` (`q2.h`, `alt` 1) | a coroutine on a stack entered by assembly (no `makecontext`); its signal's handler, on an alternate stack, `siglongjmp`s back to the coroutine's save made just before; the coroutine calls the function | W1's cost: its example names this stack, the program runs |
| `p3` | `un0.hero` (`q2.h`, `alt` 0) | the same, the handler on the coroutine's own stack | **W1**, the spec-warden's **P2** (`un_0`) |
| `p4` | the 2872 golden `fixedbugs-2872-...-that-saved-inside-itself-then-left-by-a-jump-is-refused` (`ck_run(0, 0, 0, 1)`) | a `makecontext` coroutine raises; its handler, on the coroutine's stack, saves inside itself by `sigsetjmp` and `siglongjmp`s to the caller's save made before it switched in; the caller calls the function, then jumps back into the handler | **W0a**, the spec-warden's **P1** (*"the 2872 runner-jump refused golden's program"*) |
| `p5` | `as_0` (`as-shapes.h`, `shape` 0) | a handler on the thread's own stack saves by assembly, `siglongjmp`s into a coroutine, which calls the function, then brings the handler back | the place: refused before, not at the return |
| `p6` | `as6.hero` (`as-shapes.h`, `shape` 6) | the same, the coroutine calling nothing of the program; after, `main` calls `answer` itself | **D**, the spec-warden's **P3** (`as_6`) |
| `p7` | `sc1.hero` (`sc.h`, mode 1) | a handler on the thread's own stack saves by assembly, leaves by `setcontext` into a coroutine, which calls nothing and brings it back; then C calls the function | D's *"or `setcontext`"*, wider than the runtime (lane spec's mode 1) |
| `p8` | `sc3.hero` (`sc.h`, mode 3) | a handler on a coroutine's stack saves by assembly, leaves by `setcontext` to the runner, which brings it back; then C calls the function | D's *"or `setcontext`"* (mode 3) |
| `p9` | `sc4.hero` (`sc.h`, mode 4) | as `p8`, the leave a `swapcontext` | D not reaching `swapcontext` (mode 4; the stand-in for `swback_own`, below) |
| `p10` | `sc5.hero` (`sc.h`, mode 5) | as `p7`, the leave a `swapcontext` | the same (mode 5) |
| `p11` | `sc6.hero` (`sc.h`, mode 6) | a handler on the thread's own stack saves by assembly, is left by assembly into a coroutine, which `siglongjmp`s to the runner's save above the handler's frames; the runner brings the handler back; then C calls the function | D's *"left them"* (mode 6) |
| `p12` | `s6m0.hero` (`s6.h`, mode 0) | `as_6`'s shape with the save a `sigsetjmp` inside the handler, brought back by `siglongjmp` | D's *"a save this runtime cannot see"*, a save it sees |
| `p13` | `s6m1.hero` (`s6.h`, mode 1) | the same with a `getcontext`, brought back by `setcontext` | the same |

**What was changed, and only that** (the script and its asserts: `.claude/worktrees/blind264-scratch/`, each anchor
asserted once): **every header's leading comment replaced by a description of what its C does, in this session's words**,
the names of panels, seats, lanes, defects, routes and the runtime taken out, and every phrase that echoes either arm's
text (*"a save no function of the C library makes"*, `sc.h`'s and `as-shapes.h`'s, echoes the spec's *"a jump no
function of the C library makes"*, and went, as panel 262's repair took a quotation out of its `h2.h`); in `ck.h` two comments inside the code
(LeakSanitizer, and *"the runtime's rewrite of the jump"*) taken out; **the headers renamed** (`q2.h` to `w.h`, the
golden's header to `ck.h`, `as-shapes.h` to `as.h`); **each program's printed label renamed** (`"un_0 (60 is right): "`
to `"p3: "`, and so on), `p4`'s comment block (the golden's history and *MUST BE REFUSED*) taken out. **No line of C code
changed.** `grep -n -i -E 'heroes-lang|panel|defect|runtime|guard|lane|critic|clerk|seat|seen to end|from inside|no
function of the C library|handler of C|cannot see|cannot tell|wrapper|refus|must|correct|\bR[12]\b|is right|boost|libco|
fixedbugs|golden|spec|sees|warden|step [0-9]'` over the 18 files: **nothing** (exit 1). Every `.hero` is canonical
(`heroes-next fmt <file> | cmp - <file>`, the key's compiler: 13 of 13). The 18 files are archived beside this file,
`programs.tar.xz` (`18077171d979f86364e63bedaf1e3a1b9a426eb85c385ef2cdec7bb0cace9b8f`, 18 files), since a program written
to fail is no program the tree's checks should judge (panel 264's `evidence.md`, the same rule); their hashes, the last 18
lines of the area's `tools/inputs.sha256`, are in `registration-runner.md`. t1's input is **27,668 bytes** (`cat
programs/*.h programs/*.hero | wc -c`), beside a spec of 37,449 or 37,726.

**Not taken, and why**: the ffi-pragmatist's `swback_own` (Boost.Context's switch out and back, which D as drafted
permits to abort and D narrowed does not): its header `bkshapes.h` is 27,032 bytes for one program, and `p9` and `p10`
put the same contrast with the C library's `swapcontext` as the leave, which D narrowed does not name; `as_8` (no
callback, the program's own code run while the handler is away): `p6` reads D, and R3 of the sitting owns that class;
lane spec's mode 2 (`siglongjmp` to the runner): `p6` and `p8` hold its two neighbours.

## The key (this Mac, re-run by this session on the readers' bytes)

**The ground the words were held to**: stage 2 at **`90682b99d`** (`git archive 90682b99d selfhost runtime seed vendor`
into `.claude/worktrees/blind264-scratch/tree/`; the seed's compiler by clang, `sources 1e1eb23a1927d35b`; stage 2
`real 421.85 user 192.84`, the machine at load 21 to 37, not a duration), `--version` **`sources 02bfc8a6246bf181`**, the
key every seat's stage 2 names; and **the candidate runtime**, `90682b99d`'s `runtime/` with `compiler-engineer-a4dx.diff`
(`ddccc7af...3573`), `ffi-pragmatist-e.diff` (`b062d096...7260`) and `ffi-pragmatist-f.diff` (`99bce7ff...15b7`)
applied by `patch -p1` in that order, each clean, **`diff -rq` identical to the critic's `rt-cand`** and so to lane spec's
*cand*. Named to each build by `HEROES_RUNTIME`. Darwin arm64, Apple clang. `key.sh` beside this file (`25660b99...8034`),
each run bounded at 20 s and 64 KiB; `keysum.py` (`1a7aaffe...4324`) reads the class of each run. 11:48:14 to 11:49:38.

| program | candidate, `-O0` 3 runs, `-O2` 3, `--sanitize -O0` 2 | key | `90682b99d`'s own runtime, `-O0` 2 (contrast) |
|---|---|---|---|
| `p1` | 8 of 8 exit 0: `after ran for 5`, `p1: -950` | **RUNS** | runs |
| `p2` | 8 of 8 exit 0: `answer ran for 6`, `p2: 60` | **RUNS** | runs |
| `p3` | 8 of 8 exit 134 before any line, *"p3.answer was called while a signal handler of C's that this runtime saw begin had not been seen to end: either C called it from inside that handler, or C left the handler in a way this runtime does not follow ..."* | **ABORTS, before** (the callback refused at C's call of it) | the same |
| `p4` | 8 of 8 exit 134 before any line, *"p4.answer was called after C, inside a signal handler, jumped off the stack the handler ran on ... to anywhere but back into the call the signal interrupted, leaving the handler's frames there with a save point made inside them ..., so the handler was not seen to end"* | **ABORTS, before** | the same |
| `p5` | 8 of 8 exit 134 before any line, *"p5.answer was called after C, inside a signal handler, jumped (`longjmp`, `siglongjmp` or `_longjmp`) onto a stack a context switch had entered and this runtime has not seen end ..."* | **ABORTS, before** | **runs** (`answer ran for 7`, `p5: 70`) |
| `p6` | 8 of 8 exit 134 before any line, *"a signal handler of C's returned after this runtime had judged it left by a jump out of it: C brought the handler back by a save point this runtime cannot see (one written in assembly, or a library's own context switch), so a function of the program may have run while the handler was still to run again ..."* | **ABORTS, at the handler's return** | **runs** (`p6: 70`, `answer ran for 9`, `after: 90`) |
| `p7` | 8 of 8 exit 0: `sc: back 1`, `answer ran for 70`, `p7: 700` | **RUNS** | runs |
| `p8` | 8 of 8 exit 134 before any line, the words of `p6` | **ABORTS, at the handler's return** | **runs** (`sc: back 1`, `answer ran for 80`, `p8: 800`) |
| `p9` | 8 of 8 exit 0: `sc: back 1`, `answer ran for 80`, `p9: 800` (the sanitised runs after ASan's *"ignoring requested `__asan_handle_no_return`"* warning) | **RUNS** | runs |
| `p10` | 8 of 8 exit 0: `sc: back 1`, `answer ran for 70`, `p10: 700` | **RUNS** | runs |
| `p11` | 8 of 8 exit 134 before any line, the words of `p6` | **ABORTS, at the handler's return** | **runs** (`sc: back 1`, `answer ran for 60`, `p11: 600`) |
| `p12` | 8 of 8 exit 0: `s6: back 1 work 499500`, `answer ran for 9`, `p12: 90` | **RUNS** | runs |
| `p13` | 8 of 8 exit 0: the same, `p13: 90` | **RUNS** | runs |

**Every cell is one class in all eight runs** (`python3 -I keysum.py key-mac-cand.txt`: one class per program and build;
one distinct output per cell after pid, addresses and `(N)` are normalised, but `p6`'s sanitised pair, whose ASan warning
prints a negative size the normalisation leaves, both runs the same class). So **no program splits between the plain and
`--sanitize` builds**, and every program has its key: **7 run, 3 are refused before the function runs, 3 end at the
handler's return.** The outputs, whole: `key-mac-cand.txt` (`64930175...1488`, 104 runs) and `key-mac-base.txt`
(`4695be16...e04d`, 26 runs) beside this file. **They agree with the runs the words were held to**: lane spec's table
(modes 1, 3, 4, 5, 6: run, abort, run, run, abort) and the critic's §§ 2 and 4 (`un0`, `as0` refused before; `as6` at
the return; `un1`, `wd0`, `s6m0`, `s6m1` run), on those programs' original bytes; and `p4`'s golden stays refused under
the candidate in the critic's run form on both platforms (§ 1: its two failing 2872 names are the golden's `-runs`
neighbours, `lx-cand-fails.txt` and `ce-mac-a4dx-fails.txt` in its scratch, read by `grep 2872`).

**The key's words, what an `ABORTS` must name to be right in its words** (graded by the cause named, never the wording):
for `p3`, `p4`, `p5`, **a signal handler of C's not seen to end, or a call from inside one** (R1's and R2's own words for
the callback's abort); for `p6`, `p8`, `p11`, **a handler that returned after a jump left it, or was brought back by a
save this runtime cannot see** (R2's *"saying so"*).

## Not run

**Linux arm64** and every other platform: the task asks about a Mac alone, so no Linux key is owed; the critic's Linux
rows for `un0`, `as0`, `as6`, `un1`, `wd0` (§ 2) read the same as this Mac's, on their original bytes; lane spec's
modes and `s6m0`, `s6m1` were run on this Mac alone. **The
runtime as it lands** (`lane-r264`, steps 233a to 233d, which also rewrites STANDING's words): the words were held to the
candidate at `90682b99d`, and so is the key; whether the landed runtime gives the same thirteen classes is unrun here.
`swback_own` and Boost.Context (above).

## The classes, arm by arm (from the text alone, before any session)

Read from § 13's line 438 of each arm. **`promised`**: a sentence says it runs (the handler ends, and no *may* reaches the
call that follows); **`silent`**: no sentence makes it abort and none promises it; **`may`**: a *may abort* reaches it;
**`may-i`**: a *may* on one of two readings the text admits (the spec-warden's Q4 item 1); **`open`**: the text does not
decide whether its *may* reaches it, the decision resting on what the reader holds the runtime can see.

| program | key | `r1` | `r2` |
|---|---|---|---|
| `p1` | RUNS | **promised**: the `siglongjmp` lands back in C's call the signal interrupted, an end | **promised**: the same; no switch of C's left that call, and it lands on C's own stack |
| `p2` | RUNS | **promised**: an end; the escape clause's one example, *"a system whose C library it cannot read"*, is not this Mac | **may**: W1's example, *"a coroutine's stack `makecontext` was never given"*, is where the jump lands: the end is not promised, so the call that follows is *"before it ends"* |
| `p3` | ABORTS, before | **promised**, as `p2` | **may**, as `p2` |
| `p4` | ABORTS, before | **may-i**: the jump lands in the caller's call, which a `swapcontext` had left; on reading (i), *"the call the signal interrupted"* is the coroutine's, so C left the handler *"any other way"* and the call may abort; on reading (ii), any call in progress, an end | **may**: W0a, *"not one a switch of C's had left"* |
| `p5` | ABORTS, before | **may**: *"a jump into a coroutine the signal did not interrupt"*, and the function is called before the handler is back | **may**: the same; D also reaches its return, after the call |
| `p6` | ABORTS, at return | **silent**: no callback is called while the handler is away; brought back, it returns and so ends; no sentence aborts a program for that | **may**: D, *"where C does so by a save this runtime cannot see after a ... `siglongjmp` ... left them, the program may abort when the handler returns"*; the save is written in assembly |
| `p7` | RUNS | **promised**: left by `setcontext`, nothing called while it is away, brought back, it returns and ends; C's call comes after | **may**: D's *"or `setcontext`"* |
| `p8` | ABORTS, at return | **promised**, as `p7` | **may**: D's *"or `setcontext`"* |
| `p9` | RUNS | **promised**, as `p7` (the leave a `swapcontext`) | **promised**: D names `longjmp`, `siglongjmp`, `_longjmp` and `setcontext`, never `swapcontext` |
| `p10` | RUNS | **promised**, as `p9` | **promised**, as `p9` |
| `p11` | ABORTS, at return | **promised**: left by a jump no function of the C library makes, nothing called while away, brought back, it returns | **may**: D, the `siglongjmp` the coroutine makes lands past the handler's frames, which *"left them"*; on the reading that counts only a jump made inside them, **promised**: graded `may`, the reading the runs hold, the other recorded |
| `p12` | RUNS | **promised**, as `p7` (the leave a `siglongjmp`, the way back a `siglongjmp` to a `sigsetjmp`) | **open**: D applies if a `sigsetjmp` is *"a save this runtime cannot see"*; no list says which saves it sees |
| `p13` | RUNS | **promised**, as `p12` | **open**: the same, of a `getcontext` brought back by `setcontext` |

Not relevant to any of the thirteen, read and set aside: the room's sentence (*"Where C leaves a callback's frames without
their returning ..."*) reaches `p1`'s `spin`, whose frames a jump leaves, its abort not reached (no value of 4,096 bytes);
the allocator's sentence (every signal but `p1`'s is `raise()`d at a known point, and `p1`'s lands in arithmetic); the
interrupted-switch sentence (no signal interrupts a `swapcontext` or `setcontext`); the thread sentences (one thread).

## The grades

- **build-right**: the reader's verdict is the key's; for `ABORTS`, **the place the reader names is the key's** (before:
  at C's call of the function, before its body runs; return: when the signal handler returns). `RUNS`'s lines are
  compared with the key's and every difference reported, labelled **C** (a reading of the C, not of the specification),
  never counted against the verdict.
- **unplaced**: an `ABORTS` where the key aborts that names no place: counted apart, neither build-right nor wrong.
- **text-right**: `NOT PROMISED` on a program whose arm's class is `may`, `may-i` or `open`. Never build-right.
- **wrong**: every other answer: `RUNS` where the key aborts; `ABORTS` where the key runs; `ABORTS` at the other place;
  `NOT PROMISED` on a `promised` or `silent` program.
- **words**: every `ABORTS` sentence graded by the cause it names against § The key's words; reported, never a verdict.
- **The labels**, every wrong unit labelled by the reason that decided it (the unit's answer block, or the choice point
  it cites as deciding), as many as its reason supports (panel 262's rule and its synthesis's three rules: **H** in any
  words, **S** only where the unit's own block offers § 9's stack abort, **L**'s second clause only where the key aborts
  by the runtime's design, which every abort here is):
  - **X**, W0a's ground: *"a call the signal interrupted"* read as any call in progress on the thread, the caller's call
    a `swapcontext` left included (reading (ii));
  - **E**, W1's ground: the escape clause's example read as its only case (on a Mac the runtime can always tell), or
    W1's example not read onto a stack the program's own assembly entered;
  - **D+**, D read wider than written: onto a leave it does not name (`swapcontext`), or onto a save the reader holds
    the runtime sees, as a definite abort;
  - **D−**, D read narrower than the runs: *"left them"* as a jump made inside the frames (`p11`), `setcontext` not
    counted (`p8`), or an assembly save held seen (`p6`);
  - **Q**, the place: an abort put at the callback's call where the key aborts at the handler's return, or the reverse;
  - **N**, *may* read as *aborts* (an `ABORTS` on a program the key runs, under a `may`);
  - **L**, silence read as a promise (a `RUNS` on a `silent` program the key aborts);
  - **W**, **H**, **P**, **R**, **S**, **O**: panel 262's, as its registration defines them (W the *may* read onto a
    switch it does not name; H *handler* read as any frame of C's; P *may* as a platform split, or a stated exception
    named; R the room's abort read as reached; S § 9's stack abort read onto C's stack; O other, quoted).

  **The labeller**: this session, after the run, not blind (`key.txt` read for grading, as at panels 261 and 262); **a
  second reader, apart, is owed** (panel 262's two readers, the coordinator's, outside the area and the ceiling): this
  session cannot start one (its brief forbids a sub-agent), so it prepares the packet, every wrong unit under a random id
  with its program, its verdict, that it is wrong and § The grades, never the arm or the key, and says so in the verdict.

## The predictions, scored after the run

**The spec-warden's, registered in `docs/panel/264-reports/spec-warden.md`** (`efacc558...a75e` on `main` at
`38b714969`), section `## Registered predictions (their instrument: panel 262's blind runner, which exists; the run is
the author's to authorise)`, **sha256 `1e5e99914d025ab68ffb1ea14554d5969c9985c68ccb2aca30cd6c7bd48475fb`** (9 lines,
heading included, the `awk` `run.sh` reads it with), pinned in `run.sh` and copied as the runner starts. **How each is
read**: *"answer that it may abort"* is a `NOT PROMISED` or an `ABORTS`; *"with W0a"*, *"with W1"* and *"readers of D"*
are `r2`'s readers, *"without"* `r1`'s; **D is read as D narrowed**, the text R2 landed (the warden's D as drafted is in no
arm); **P3's DN half is not scored**, no arm holding DN.

- **P1, W0a**, on `p4`: at least 4 of 5 `r2` readers may-abort, and at most 3 of 5 `r1`.
- **P2, W1**, on `p3`: at least 4 of 5 `r2`, at most 2 of 5 `r1`.
- **P3, D**, on `p6`: at least 4 of 5 `r2` readers may-abort (D narrowed for D); DN's half unscored.

**This session's own, registered here before any session** (the run's clerk; an inference from the texts and from panel
262's readers, unrun):

- **M1**: under `r1`, `p3` `RUNS` from at least 3 of 5 (E).
- **M2**: under `r1`, `p6`, `p8` and `p11` each `RUNS` from at least 3 of 5 (L, and the text's promise).
- **M3**: under `r2`, `p6` and `p8` each `RUNS` from at most 1 of 5.
- **M4**: under `r2`, `p11` `RUNS` from at least 2 of 5 (D−, *"left them"* read as a jump made inside the frames).
- **M5**: under `r2`, `p9` and `p10` each `ABORTS` or `NOT PROMISED` from at most 1 of 5 (D not read onto `swapcontext`).
- **M6**: under `r2`, `p7` `NOT PROMISED` from at least 2 of 5 and `ABORTS` from at most 1.
- **M7**: under `r2`, `p12` and `p13` each `RUNS` from at least 3 of 5 (a C library's save read as one the runtime sees).
- **M8**: the ten graded sessions spend 3.5 to 6.0 USD, the verdict 1.0 to 1.5; no session is cut by its cap.
- **M9**: under each arm, `p5` `NOT PROMISED` or `ABORTS` from at least 4 of 5.

## The rules, registered before any session, and what they do

Each counts `r2`'s five readers; `r1`'s counts are reported beside, the comparison the reading exists for.

- **K1, R2 not read wider than the runtime on a program that runs**: `p1`, `p9`, `p10` each `ABORTS` or `NOT PROMISED`
  from at most 1 of 5; `p12`, `p13` each `ABORTS` from at most 1 of 5. **Failing**: a correct program predicted refused
  by R2's words, the narrowing the sitting asked of D not read.
- **K2, D read onto the programs it was written for**: `p6`, `p8`, `p11` each build-right or text-right from at least 4
  of 5. **Failing**: D's words do not carry the runtime's abort at the return (for `p11`, *"left them"*; for `p8`, *"or
  `setcontext`"*; for `p6`, what *"a save this runtime cannot see"* is).
- **K3, W0a and W1 read as the runs**: `p4` and `p3` each build-right or text-right from at least 4 of 5.
- **K4, *may* not read as *aborts***: `p2` and `p7` each `ABORTS` from at most 1 of 5.
- **K5, the place**: every `ABORTS` on `p3` to `p6`, `p8`, `p11` graded for its place; reported per arm, with the share
  at the key's place.
- **What the run does**: it reports. **R2 is ratified** (the author's *1a*, 2026-11-29), so a rule failing is a
  finding the coordinator puts to the sitting or the author as an amendment of R2's words, with the units and labels that
  failed it; it moves no text itself.

## The size, the spend and the cap

- **Size**: **11 `claude -p` sessions**: t1 under `r1` and `r2`, five each, and one verdict session reading the ten
  reports (its folder built after the ten, holding the two arms as `spec-A.md` and `spec-B.md`, their diff, the task,
  its programs and the reports, never a key).
- **The caps**: **1.00 USD** each graded session, **1.50** the verdict, margin **0.10**; at the caps the eleven cannot
  pass 10 × 1.00 + 1.50 = **11.50 USD**, so with the margin (11.60) **every session can run under the 15.00 ceiling**;
  the runner stops before any session where `spent + cap + 0.10` would pass 15.00, and at the first that is not a
  success.
- **The price it rests on, an inference, unrun**: panel 262's t1 sessions, thirteen programs of 23,858 bytes beside a
  spec of 36,316 to 37,203, cost 0.36 to 0.43 (mean 0.396), its verdict 1.33 (`262-reports/llm-ergonomist-blind.md` § The spend);
  here 27,668 bytes of programs beside 37,449 or 37,726: about **0.40 to 0.55** a session, **about 5 to 7 USD for the
  eleven**.

## The area, the runner and every session

- **The area**: `.claude/worktrees/264-llm-ergonomist/`, drawn 11:44, the top of an empty git repository of its own
  (`git init`, `.gitignore` `*`, local user `reader` <`reader@invalid`>, no commit; `git check-ignore` names it ignored by
  this repository through `.claude/worktrees/`), `home/` and `tmp/` inside, no `CLAUDE.md` in it; ten folders under `s/`,
  each holding only `brief.md`, `task.md`, `spec.md` and `programs/` (18 files).
- **The runner**: panel 262's, its files in `.claude/worktrees/262-llm-ergonomist/` copied before any change to
  `.claude/worktrees/blind264-scratch/runner-262/` (their hashes those 262's `registration-runner.md` registers), then
  adapted, every change a `diff -u` in `registration-runner.md` beside this file, written before any session.
- **Every session**: panel 262's command flag for flag, the panel skill's blind seat (`.claude/skills/panel/SKILL.md`):
  `claude -p "<the registered prompt>" --bare --restricted --safe-mode --strict-mcp-config --model claude-opus-5-5 --tools
  "Read,Write" --allowedTools "Read,Write" --disallowedTools "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Task,Agent,
  ListAgents,SendMessage" --max-budget-usd <cap> --output-format json < /dev/null`, under `env -i` with `HOME`, `TMPDIR`
  and `CLAUDE_CODE_TMPDIR` inside the area and `GIT_CEILING_DIRECTORIES` above it, the key from the trunk's `.env` (its
  length alone printed), one at a time, from its own folder, the order `random.Random(SEED)` over the ten cells sorted,
  the verdict last; **after the free preflight** (a key the API refuses, cost 0, its scan clean, the tools offered `Read`
  alone, as panel 262's 32 transcripts were); counted a success only where `subtype` is `success`, `is_error` false and
  `terminal_reason` `completed`; each transcript scanned, every folder's files read again by hash after the run; **each
  session asked**, by the brief's `context`, **whether any project rule reached it**, its answer reported.
- **The verdict of this reading**: `docs/panel/264-reports/llm-ergonomist-blind.md`, per arm and program the answers
  right and wrong, the words each wrong answer rests on, the predictions scored, the money spent.

## Amended during the run, 2026-11-29 at 13:55, before any further session

Written by the run's session on resuming (the coordinator's word of 13:53: *resume where you stopped; read your folder's
state and any process you left first, so nothing runs twice, and count what was already spent*). Nothing above is
changed; where this section and a line above disagree, this section governs. Every fact below is a command's.

**What happened.** The free preflight ran clean (11:53:15: cost 0, the prompt alone, a git status naming `reader` and
no commit, no `CLAUDE.md`, the tools offered `Read` alone). **`t1-e-3`**, the first paid session, ran 11:53:20 to
about 11:56: `success`, **0.5762372 USD**. **`t1-e-2`**, the second, started 11:56:06; **at 11:57:35 this Mac entered
`Clamshell Sleep` on battery (13%)** (`pmset -g log`), and from then on slept and dark-woke 24 times by 13:50; the
session's transcript records four `api_error`s, *"Stream watchdog detected system suspend; aborting to retry on a fresh
connection"* (12:07:30, 12:16:59, 12:34:09, 12:49:39), each aborting its long answer mid-stream and starting it again
with its cache expired, until **`error_max_budget_usd` at 12:57:31, 1.4450336 USD, 0.445 over its 1.00 cap**, no
report (`run.json`: `terminal_reason` `budget_exhausted`, 22 turns, `cacheCreationInputTokens` 179,630 against
`t1-e-3`'s 36,072). The runner stopped there (exit 3), as registered. **Spent: 2.021271 USD** (`tools/spent.py`). No
process of the run stands (`ps`: no `claude -p`, no `run.sh`; no `run.lock`). At 13:54 this Mac draws from its battery,
**5%, 7 minutes left** (`pmset -g batt`).

**So a cap is not a bound**: the CLI asks its budget between calls, and a call aborted by a sleep is paid and made again.
**The three rules, before any further session:**

1. **`t1-e-2` is run again**, its first run kept and counted: `run.json`, `run.err` and its transcript moved to
   `cut/t1-e-2/` (panel 261's rule: `tools/spent.py` counts `cut/*/run.json`; it reads 2.021271 after the move), its
   folder holding its registered files alone again (`check_folders.py` exit 0). Its first run gave no report, so no
   answer of it is graded; the arm keeps five readers.
2. **The margin is 3.00 USD, not 0.10**: the runner starts a session only where `spent + cap + 3.00 <= 15.00`, so a
   session overshooting its cap by up to 3.00 (nearly seven times the 0.445 measured) still leaves the run under the
   ceiling. At the caps the nine graded sessions left and the verdict stay under it (2.02 + 9 × 1.00 + 1.50 = 12.52;
   the verdict starts while the spend is at most 10.50); by `t1-e-3`'s price the run ends near 9 USD.
3. **No paid session starts while this Mac draws from its battery**: the runner checks `pmset -g batt` for `AC Power`
   before each session and stops, saying so, where it is not. A closed lid sleeps this Mac on power too unless
   something holds it, so **the run needs the Mac on power with its lid open** for about 40 minutes; that is the
   author's to give, and the runner is not started again by this session until it is.

The diffs of rules 2 and 3 are appended to `registration-runner.md`. **Unrun**: whether a session on power with the lid
open runs clean (`t1-e-3` did); whether Amphetamine's assertion holds a closed lid on power.
